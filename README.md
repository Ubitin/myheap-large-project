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
| 作者 | 计算机学院 张梵罡 |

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

## 进度

- [X] L1 顶针分配器 —— 判据：分配 3 次，地址递增且都 16 对齐
- [ ] L2 能 free —— 判据：1 万次随机操作，4 条不变量全绿
- [ ] L3 合并 + 堆图 —— 判据：图上看见"两块合成一块"，块数减少
- [ ] L4 越界探测 —— 判据：越界 1 字节被精确报出是哪一块
- [ ] L5 LD_PRELOAD —— 判据：`LD_PRELOAD=./libmyheap.so ls -l` 正常跑完
