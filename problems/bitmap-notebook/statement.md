```typst
#show raw.where(block: true): it => block(
  width: 100%,
  fill: luma(248),
  stroke: 0.6pt + luma(195),
  inset: (x: 9pt, y: 5.5pt),
  above: 0.5em,
  below: 0.55em,
  radius: 3pt,
  breakable: false,
)[
  #set text(size: 9pt)
  #set par(leading: 0.5em)
  #it
]
```

Alice 和 Bob 正在合作完成一项零额外空间的二进制数据索引任务。整个任务分为两个阶段：

- **第一阶段：编码阶段（Alice）**

  Alice 得到了一个长度为 $n$ 的非负整数序列 $a_0, a_1, \dots, a_{n-1}$，其中每个元素均为 $B$ 位二进制非负整数（满足 $0 \le a_i < 2^B$）。Alice 需要将这组数据重新编排并存入一张 **$B$ 行 $n$ 列的 `0/1` 矩阵 $M$** 中（行下标为 $0 \sim B - 1$，列下标为 $0 \sim n - 1$），每个格子只能填写 `0` 或 `1`。填写完成后，矩阵 $M$ 将交由评测系统托管。

- **第二阶段：查询阶段（Bob）**

  Bob 无法看到原始序列 $a$，也不能直接读取整张矩阵 $M$。他会收到 $q$ 次独立的询问。在每次询问中，Bob 会拿到 $n, B$ 以及三个整数 $l, r, k$（$0 \le l \le r < n$，$1 \le k \le r - l + 1$）。

  Bob 需要回答：将子数组 $a_l, a_{l+1}, \dots, a_r$ 按从小到大排序后，第 $k$ 个位置的数值是多少（相同数值重复计次，即 $k = 1$ 表示最小值，$k = r - l + 1$ 表示最大值）。

  在回答每次询问时，Bob 只能调用系统提供的硬件前缀计数接口 `count0(row, pos)`，用于查询矩阵第 `row` 行的前 `pos + 1` 个位置（即 `M[row][0 .. pos]`）中 `0` 的个数；且**单次询问中最多只能调用 $4B$ 次 `count0`**。

请你帮助 Alice 和 Bob 设计一套位图编码与查询方案，使 Bob 能够正确回答所有询问。

## 实现细节

本题为 C++ 函数交互通信题，你无需（也不应）编写 `main` 函数。请在代码开头包含头文件 `bitmap_notebook.h`，并实现以下两个函数。

### 1. 你需要实现的函数

```cpp
#include <vector>
std::vector<std::vector<int>> encode(int n, int B, const std::vector<int>& a);
```

- 由 Alice 调用，每组测试数据仅调用一次；`n` 为序列长度，`B` 为二进制位数，`a` 为长度为 $n$ 的数组（$0 \le a_i < 2^B$）。
- 返回一个 $B$ 行 $n$ 列的矩阵 $M$（恰好包含 $B$ 个长度均为 $n$ 的 `std::vector<int>`），且所有元素均须为 `0` 或 `1`，否则直接判为 `Wrong Answer`。

```cpp
int query(int n, int B, int l, int r, int k);
```

- 由 Bob 调用，每组测试数据会调用 $q$ 次；参数 `n, B` 含义同上，`l, r, k` 表示本次询问。
- 返回子数组 $a[l \dots r]$ 中第 $k$ 小的整数。

### 2. 你可以调用的交互库函数

```cpp
int count0(int row, int pos);
```

- **仅允许在 `query` 中调用**；须满足 $0 \le \texttt{row} < B$ 且 $0 \le \texttt{pos} < n$，否则判为 `Wrong Answer`。
- 返回满足 $0 \le j \le \texttt{pos}$ 且 `M[row][j] == 0` 的下标 $j$ 的个数。
- **单次** `query` 调用中，`count0` 调用次数不得超过 $3B$ 次，否则判为 `Wrong Answer`。

### 3. 评测机制说明

- `encode`（Alice）与 `query`（Bob）运行在**相互独立的进程**中，任何在 `encode` 中修改的全局变量、静态变量或文件均无法被 `query` 读取。
- 每次 `query` 调用相互独立，评测机不保证两次 `query` 之间的全局变量状态会被保留；程序不得依赖跨询问缓存来规避单次 $3B$ 次的调用限制。
- 评测机是**非自适应**的，即原始序列 $a$ 和全部 $q$ 次询问在程序运行前均已固定。

## 数据范围

对于所有测试数据，保证：

- $1 \le n, q \le 10^5$，$1 \le B \le 20$；
- $0 \le a_i < 2^B$（对所有 $0 \le i < n$），$0 \le l \le r < n$，$1 \le k \le r - l + 1$。

## 样例交互过程

假设测试数据为 $n = 4$，$B = 2$，序列 $a = [3, 1, 2, 0]$，共有 $q = 3$ 次询问。

1. 评测机在进程 1 中调用 `encode(4, 2, {3, 1, 2, 0})`。Alice 返回合法的 $2 \times 4$ `0/1` 矩阵 $M$。
2. 评测机关闭进程 1，随后在进程 2 中依次发起 $3$ 次询问（每次最多调用 $3B = 6$ 次 `count0`）：
   - `query(4, 2, 0, 2, 2)`：调用不超过 $6$ 次 `count0` 后返回 `2`（$[3, 1, 2]$ 第 $2$ 小）。
   - `query(4, 2, 1, 3, 1)`：调用不超过 $6$ 次 `count0` 后返回 `0`（$[1, 2, 0]$ 第 $1$ 小）。
   - `query(4, 2, 0, 3, 4)`：调用不超过 $6$ 次 `count0` 后返回 `3`（$[3, 1, 2, 0]$ 第 $4$ 小）。
