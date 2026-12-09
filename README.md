# myheap —— 从零实现的堆分配器

> 不调用 `malloc`，自己向内核要内存、自己切块、自己合并空闲块。
> 附带堆状态可视化与越界探测。核心约 **【920】 行 C**（+ 可选 GUI **【420】 行 C++**）。

| 项 | 实现 |
|---|---|
| 分配接口 | `my_malloc` / `my_free` / `my_calloc` / `my_realloc` |
| 块头 | **32 字节**（`size` 低 3 位存"已用/空闲"标记） |
| 分配策略 | **首次适配** + 分裂 + 相邻空闲块合并 |
| 自检 | 4 条不变量，每次操作后可校验 |
| 可视化 | 终端 ASCII 堆图（+ 可选 GUI 彩色堆图） |
| 越界探测 | 守护页（`mprotect`）+ `fork` 隔离演示 |

## 环境

- Linux（Ubuntu 【20.04】+ 实测）
- `gcc` ≥ 9、`make`
- 可选：`valgrind`（测试）、`libglfw3-dev` + OpenGL（仅 GUI）

## 构建与运行

```bash
make            # 编译核心 → build/myheap
make demo       # 跑 d1→d5 演示
make test       # 自检：4 条不变量（1 万次随机操作）
make diff       # 与 glibc 对拍：10 个程序逐字节 diff
make gui        # 可选，GUI 观察器（需 libglfw3-dev）
```

## 30 秒看效果

```bash
make && ./build/myheap
```

```
heap: 1024 B | used 2 (224 B) | free 2 (848 B) | frag 0.0% | split 3 merge 1
[ 80U][144U][800F]
```

## 项目架构

```text
myheap/
├── Makefile                      构建入口  make / make demo / make test / make diff
├── README.md                     环境要求 · 怎么构建 · 怎么演示（交付礼貌，见设计文档 §〇）
├── .gitignore                    build/  *.o  *.so  *.cast
│
├── include/                      ══ 接口层：外部只 include 这一个目录 ══
│   ├── myheap.h          (~35)   公开 API：my_malloc / my_free / my_calloc / my_realloc
│   │                                  + heap_check / heap_dump / heap_stats
│   ├── block.h           (~25)   块头布局 + 掩码宏 + 对齐宏
│   │                                  ALIGN_UP(n)   SIZE_MASK   IN_USE_BIT   MIN_BLOCK
│   └── os_alloc.h        (~15)   平台缝隙：os_alloc / os_free / os_protect
│                                      唯一允许出现"平台"字样的地方
│
├── src/                          ══ 实现层：L1–L3 全部在这里 ══
│   ├── arena.c           (~50)   arena_init()：向 OS 要一块地，建一个"整块空闲"的首块
│   ├── malloc.c          (~80)   对齐 → 找块 → 分裂 → 返回 p
│   ├── free.c            (~70)   由 p 反推块头 → 标记空闲 → 前后合并
│   ├── list.c            (~55)   空闲链表：插入 / 摘除 / 遍历（就是你会的链式前向星）
│   ├── calloc_realloc.c  (~45)   语义补全（NULL / 0 / 原地扩容）
│   ├── check.c           (~85)   heap_check()：4 条不变量 ← 先写它，再写 malloc
│   ├── dump.c            (~90)   heap_dump()：ASCII 堆图 + 碎片率 + 计数器
│   └── os_linux.c        (~70)   mmap / munmap / mprotect 的真实实现
│
├── guard/                        ══ L4：越界探测 ══
│   ├── guard.c           (~65)   守护页安装 + "块登记表"（谁在哪个地址、多大）
│   └── segv.c            (~55)   SIGSEGV handler：查登记表 → 报"哪块越界、超几字节"
│                                  ⚠️ 这里只许 write(2,...) + _exit(1)
│
├── preload/                      ══ L5：注入真实程序 ══
│   └── preload.c         (~40)   导出 malloc / free / calloc / realloc 的 .so 包装
│
├── demo/                         演示程序（也是"可执行程序"这项要求的证据）
│   ├── d1_basic.c        (~30)   分配 3 块，打印地址与对齐
│   ├── d2_fragment.c     (~30)   碎片实验：交错 alloc/free，看碎片率
│   ├── d3_merge.c        (~30)   合并前后对照：两次 dump 的差异
│   ├── d4_overflow.c     (~25)   故意越界写 1 字节 → 被精确抓住
│   └── d5_preload.sh     (~15)   LD_PRELOAD=./libmyheap.so ls -l
│
├── tests/                        三把尺子
│   ├── test_align.c      (~40)   ① my_malloc(1..1000) 全部 16 对齐？
│   ├── test_random.c     (~60)   ② 1 万次随机 alloc/free，4 条不变量全绿？
│   ├── bench.c           (~40)   ③ ops/sec vs glibc（诚实地说慢多少）
│   └── run_diff.sh       (~40)   ④ 10 个程序 × 两种分配器 × 逐字节 diff
│
├── build/                        （产物，不入 git）
│   ├── myheap                    主程序
│   ├── libmyheap.so              L5 用
│   └── *.o
│
└── report/
    ├── 报告.md                    
    └── img/                       堆图截图、碎片率曲线、越界报告截图
```

## 进度

- [X] L1 顶针分配器 —— 判据：分配 3 次，地址递增且都 16 对齐
- [X] L2 能 free —— 判据：1 万次随机操作，4 条不变量全绿
- [ ] L3 合并 + 堆图 —— 判据：图上看见"两块合成一块"，块数减少
- [ ] L4 越界探测 —— 判据：越界 1 字节被精确报出是哪一块
- [ ] L5 LD_PRELOAD —— 判据：`LD_PRELOAD=./libmyheap.so ls -l` 正常跑完
