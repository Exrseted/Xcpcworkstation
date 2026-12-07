# Min_25 筛（Extended Eratosthenes Sieve）详解

> 参考：[OI Wiki - Min_25 筛](https://oiwiki.com/math/number-theory/min-25/)

## 1. 它解决什么问题？为什么还要学它？

我们已经学过**块筛（`BS`）**、**杜教筛**和 **Powerful Number 筛（PN 筛）**，它们都在解决同一类问题：给定 $n$（通常 $10^{10} \sim 10^{12}$），求积性函数 $f$ 的前缀和

$$F(n) = \sum_{i=1}^{n} f(i)$$

回忆前两种筛法的适用前提：
- **杜教筛**：要能配出卷积 $f * u = h$，使得 $u$ 和 $h$ 都好求前缀和。
- **PN 筛**：放宽到只需找一个好求前缀和的积性函数 $g$，满足在质数处 $g(p) = f(p)$。

但在很多题目里，连这样的 $g$ 都很难凑，或者需求本身就不一样：
1. $f(p)$ 是任意低次多项式（例如 $f(p) = p^3 - 2p^2 + 5p - 1$），用常见积性函数拼 $g$ 很麻烦；
2. 题目**直接只问质数处的求和**，例如求 $\pi(n) = \sum_{p \le n} 1$（$n$ 以内质数个数）或 $\sum_{p \le n} p^k$，杜教筛和 PN 筛根本做不了；
3. 需要顺带求出 $F$ 在**所有整除分块点** $m = \lfloor n / k \rfloor$ 处的前缀和（形成一整张块筛 `BS`）。

**Min_25 筛**把适用条件进一步放宽到几乎“无脑套模板”的程度，只需要两条：
1. 在**质数处**，$f(p)$ 可以写成若干个**完全积性函数**的线性组合（最常见就是关于 $p$ 的低次多项式 $f(p) = \sum a_j p^{c_j}$），且每个完全积性函数的前缀和都能 $O(1)$ 计算；
2. 在**质数幂处**，$f(p^c)$ 可以快速计算（通常 $O(1)$）。

只要满足这两条，就能在 $O\!\left(\dfrac{n^{3/4}}{\log n}\right)$ 的时间和 $O(\sqrt{n})$ 的空间内算出 $F(n)$——而且你模板库里已经写好的**块筛 `BS`**，正是 Min_25 筛最核心的底层数据结构！

---

## 2. 核心思想：两步走（“正向筛质数” + “反向拼合数”）

最终目标是 $\sum_{i=1}^{n} f(i) = f(1) + \sum_{i=2}^{n} f(i)$（非零积性函数必有 $f(1) = 1$，最后单独加回来即可）。

Min_25 筛把求解过程干净地拆成两步：

1. **第一步：只算质数的贡献 $F_{\mathrm{prime}}(m) = \sum_{2 \le p \le m} f(p)$**
   - 把 $f(p)$ 拆成几个简单的**完全积性函数** $g(x)$（比如 $1, x, x^2$）。
   - 对每个 $g(x)$，**正向模拟埃氏筛**做 DP：从所有 $[2, m]$ 的数开始，一轮一轮把最小质因子为 $2, 3, 5, \dots, p_{\text{pcnt}}$（不超过 $\sqrt{n}$ 的所有质数）的**合数**扣掉，最后活下来的就全是质数！
   - 把各个 $g$ 筛出的结果按 $f(p)$ 的系数线性合并，就得到所有块筛点 $m = \lfloor n/k \rfloor$ 上的质数前缀和 $F_{\mathrm{prime}}(m)$。

2. **第二步：把合数的贡献拼回去，算出完整的 $\sum_{i=2}^{n} f(i)$**
   - 这一步相当于**反向还原埃氏筛**：按**最小质因子**从小到大把所有合数不重不漏地拼回来。
   - 质数部分直接查第一步算好的 $F_{\mathrm{prime}}$；
   - 合数部分枚举最小质因子 $p_i$ 及其次数 $c$，利用 $f$ 本身的**积性**把 $f(p_i^c \cdot y)$ 拆成 $f(p_i^c) \cdot f(y)$，递归或倒序 DP 合并即可。

这也是为什么 Min_25 筛又被称为 **Extended Eratosthenes Sieve（扩展埃氏筛）**：第一步顺着埃氏筛“做减法”留下质数，第二步逆着埃氏筛“做加法”补回合数。

---

## 3. 记号约定（与 OI Wiki 对齐）

为方便对照 OI Wiki 原文阅读，本文沿用完全一致的记号：

| 记号 | 含义 |
| :--- | :--- |
| $p$ | 若无特别说明，始终表示质数 |
| $x / y$ | 整数下取整除法 $\lfloor x / y \rfloor$；记 $s = \lfloor \sqrt{n} \rfloor$ |
| $p_k$ | 第 $k$ 小的质数（$p_1 = 2, p_2 = 3, p_3 = 5, \dots$），**特别约定 $p_0 = 1$** |
| $\text{pcnt}$ | 不超过 $s = \lfloor \sqrt{n} \rfloor$ 的质数个数（即满足 $p_k^2 \le n$ 的最大 $k$） |
| $\operatorname{lpf}(x)$ | $x$ 的最小质因子（least prime factor），特别约定 $\operatorname{lpf}(1) = 1$ |
| $\operatorname{isprime}(x)$ | $x$ 是质数时为 $1$，否则为 $0$ |
| $F_{\mathrm{prime}}(m)$ | $\displaystyle \sum_{2 \le p \le m} f(p)$，不超过 $m$ 的所有质数的 $f$ 之和 |
| $F_k(m)$ | $\displaystyle \sum_{i=2}^{m} \big[\operatorname{lpf}(i) \ge p_k\big]\, f(i)$，$[2, m]$ 中最小质因子 $\ge p_k$ 的所有数的 $f$ 之和 |

由定义立刻看出：因为任何 $\ge 2$ 的整数最小质因子都 $\ge 2 = p_1$，所以

$$\sum_{i=1}^{n} f(i) = F_1(n) + f(1) = F_1(n) + 1$$

---

## 4. 第一步详解：模拟埃氏筛求 $F_{\mathrm{prime}}(m)$

### 4.1 为什么要把 $f(p)$ 拆成完全积性函数 $g$？

原函数 $f$ 只是**积性函数**（要求 $\gcd(a, b) = 1$ 才有 $f(ab) = f(a)f(b)$）。

但在埃氏筛第 $k$ 轮中，我们要筛掉所有以 $p_k$ 为最小质因子的合数 $x = p_k \cdot y$。这里的 $y$ **依然可能含有质因子 $p_k$**（比如 $p_k = 2$ 时，合数 $4 = 2 \times 2$、$8 = 2 \times 4$、$12 = 2 \times 6$ 中，$y$ 都是偶数，与 $2$ 不互质）。

如果 $g$ 不是完全积性函数，就不能把 $g(p_k \cdot y)$ 统一写成 $g(p_k) \cdot g(y)$！

**破局办法非常巧妙**：既然第一步最后只要质数处的值，合数都会被筛光，那我们干脆**不管 $f$ 在合数处长什么样**，直接构造几个**完全积性函数** $g(x)$，让它们的线性组合在**质数处**等于 $f(p)$！

- 最常见的就是幂函数 $g(x) = x^c$（$c = 0, 1, 2, \dots$），它显然完全积性，且前缀和 $\sum_{i=1}^m i^c$ 有 $O(1)$ 公式。
- 例如若 $f(p) = p^2 - p$，就分别拿 $g^{(2)}(x) = x^2$ 和 $g^{(1)}(x) = x$ 各自跑一遍第一步，最后相减：
  $$F_{\mathrm{prime}}(m) = \sum_{2 \le p \le m} p^2 - \sum_{2 \le p \le m} p$$

### 4.2 状态定义与初值、终值

固定一个完全积性函数 $g(x)$，定义状态：

$$G_k(m) := \sum_{i=2}^{m} \big[\operatorname{lpf}(i) > p_k \;\lor\; \operatorname{isprime}(i)\big]\, g(i)$$

用大白话理解：**拿前 $k$ 个质数 $p_1, p_2, \dots, p_k$ 做完 $k$ 轮埃氏筛后，$[2, m]$ 中所有还活着的数的 $g$ 值之和**（包括所有质数，以及最小质因子 $> p_k$ 的合数）。

- **初值（$k = 0$，一轮都没筛）**：
  因为约定 $p_0 = 1$，所有 $i \in [2, m]$ 都满足 $\operatorname{lpf}(i) > 1$，全都活着：
  $$G_0(m) = \sum_{i=2}^{m} g(i) = \left(\sum_{i=1}^{m} g(i)\right) - g(1)$$
  > **特别注意**：求 $G_0(m)$ 时是从 $i = 2$ 开始加，**一定别忘了减掉 $g(1) = 1$**！

- **终值（$k = \text{pcnt}$，筛完所有 $\le \sqrt{n}$ 的质数）**：
  任何合数 $x \le m \le n$，其最小质因子必然满足 $\operatorname{lpf}(x) \le \sqrt{x} \le \sqrt{n}$，因此一定会在前 $\text{pcnt}$ 轮中被筛掉。筛完之后合数全军覆没，只剩质数：
  $$G_{\text{pcnt}}(m) = \sum_{2 \le p \le m} g(p)$$

### 4.3 状态转移推导（核心公式）

现在考虑从 $G_{k-1}(m)$ 转移到 $G_k(m)$：我们需要从第 $k-1$ 轮活着的数中，**扣掉所有最小质因子恰好等于 $p_k$ 的合数**。

分两种情况讨论：

1. **当 $m < p_k^2$ 时**：
   最小的“最小质因子等于 $p_k$ 的合数”就是 $p_k^2$。既然 $m < p_k^2$，区间 $[2, m]$ 里根本没有这类合数，所以什么也不用扣：
   $$G_k(m) = G_{k-1}(m)$$

2. **当 $m \ge p_k^2$ 时**：
   任何不超过 $m$ 且最小质因子恰好为 $p_k$ 的合数，都可以唯一写成 $x = p_k \cdot y$，其中 $y$ 满足：
   - $2 \le y \le \lfloor m / p_k \rfloor$；
   - $\operatorname{lpf}(y) \ge p_k$（等价于 $\operatorname{lpf}(y) > p_{k-1}$）。

   因为 $g$ 是**完全积性函数**，所以 $g(p_k \cdot y) = g(p_k) g(y)$，被筛掉的合数总贡献就是：
   $$g(p_k) \sum_{\substack{2 \le y \le \lfloor m / p_k \rfloor \\ \operatorname{lpf}(y) > p_{k-1}}} g(y)$$

   怎么用已有的 $G_{k-1}$ 表达后面的求和？对比 $G_{k-1}(\lfloor m / p_k \rfloor)$ 的定义：
   $$G_{k-1}\!\left(\left\lfloor \frac{m}{p_k} \right\rfloor\right) = \sum_{\substack{2 \le y \le \lfloor m / p_k \rfloor \\ \operatorname{lpf}(y) > p_{k-1}}} g(y) \;+\; \sum_{\substack{2 \le p \le \lfloor m / p_k \rfloor \\ p \le p_{k-1}}} g(p)$$
   它比我们想要的恰好**多算了所有 $\le p_{k-1}$ 的质数**！
   又因为 $m \ge p_k^2 \implies \lfloor m / p_k \rfloor \ge p_k > p_{k-1}$，前 $k - 1$ 个质数 $p_1, p_2, \dots, p_{k-1}$ 一个不落全在 $[2, \lfloor m / p_k \rfloor]$ 中，它们的和就是 $\sum_{j=1}^{k-1} g(p_j) = G_{k-1}(p_{k-1})$（线性筛预处理出的质数前缀和）。

   把它减掉再代入，就得到第一步的完整转移方程：

   $$G_k(m) = G_{k-1}(m) - \big[p_k^2 \le m\big]\, g(p_k)\left(G_{k-1}\!\left(\left\lfloor \frac{m}{p_k} \right\rfloor\right) - \sum_{j=1}^{k-1} g(p_j)\right)$$

### 4.4 用一个小例子手算一遍（$n = 16,\; g(x) = 1$）

取 $g(x) = 1$ 时，$G_{\text{pcnt}}(m)$ 算的就是**质数个数 $\pi(m)$**。

令 $n = 16$，则 $s = \lfloor \sqrt{16} \rfloor = 4$，不超过 $4$ 的质数有 $p_1 = 2,\; p_2 = 3$（$\text{pcnt} = 2$）。
所有整除分块点 $\lfloor 16 / i \rfloor$ 从大到小为：$16, 8, 5, 4, 3, 2, 1$。

- **初值 $G_0(m) = m - 1$**（$[2, m]$ 的个数）。
- **第 1 轮（$p_1 = 2,\; p_1^2 = 4,\; \sum_{j<1} g(p_j) = 0$）**：只更新 $m \ge 4$ 的点，把偶数合数扣掉：
  - $G_1(16) = G_0(16) - (G_0(8) - 0) = 15 - 7 = 8$（删掉了 $4, 6, 8, 10, 12, 14, 16$ 这 $7$ 个数）
  - $G_1(8) = G_0(8) - (G_0(4) - 0) = 7 - 3 = 4$（删掉了 $4, 6, 8$）
  - $G_1(5) = G_0(5) - (G_0(2) - 0) = 4 - 1 = 3$（删掉了 $4$）
  - $G_1(4) = G_0(4) - (G_0(2) - 0) = 3 - 1 = 2$（删掉了 $4$）
  - $m = 3, 2, 1 < 4$ 不变。
- **第 2 轮（$p_2 = 3,\; p_2^2 = 9,\; \sum_{j<2} g(p_j) = g(2) = 1$）**：只更新 $m \ge 9$ 的点（这里只有 $m = 16$）：
  - $G_2(16) = G_1(16) - (G_1(5) - 1) = 8 - (3 - 1) = 6$（注意 $G_1(5) = 3$ 包含 $\{2, 3, 5\}$，减掉 $g(2) = 1$ 剩下 $\{3, 5\}$，乘以 $3$ 恰好扣掉 $9, 15$ 这两个最小质因子为 $3$ 的合数，$6$ 和 $12$ 不会重复扣！）

把三轮的结果排成一张表：

| $m$ | $16$ | $8$ | $5$ | $4$ | $3$ | $2$ | $1$ |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| $G_0(m)$（初值 $m-1$） | $15$ | $7$ | $4$ | $3$ | $2$ | $1$ | $0$ |
| $G_1(m)$（筛完 $p_1 = 2$） | $8$ | $4$ | $3$ | $2$ | $2$ | $1$ | $0$ |
| $G_2(m)$（筛完 $p_2 = 3$） | $6$ | $4$ | $3$ | $2$ | $2$ | $1$ | $0$ |
| 真实 $\pi(m)$ 核对 | $6$ | $4$ | $3$ | $2$ | $2$ | $1$ | $0$ |

每个分块点上的质数个数全部精准吻合！

### 4.5 为什么只需 $O(\sqrt{n})$ 个点，以及如何直接复用模板库的块筛 `BS`？

1. **整除封闭性**：对任意正整数 $a, b$，恒有
   $$\left\lfloor \frac{\lfloor n / a \rfloor}{b} \right\rfloor = \left\lfloor \frac{n}{ab} \right\rfloor$$
   因此从 $n$ 出发，无论不断整除多少个质数 $p_k$，遇到的所有 $m$ 永远都属于集合 $\mathcal{D}(n) = \left\{\lfloor n / i \rfloor \;\middle|\; 1 \le i \le n\right\}$，总数至多 $2\sqrt{n}$ 个。

2. **直接用模板库里的 `BS` 替代 OI Wiki 的 `lis / le / ge / idx`**：
   读 OI Wiki 代码时，会看到它专门写了 `lis[]`、`le[]`、`ge[]`、`idx(v)` 来把 $O(\sqrt{n})$ 个整除分块点映射成数组下标——这其实就是在手动实现你模板库 `xcpcwork/snippets/block-sieve/code.hpp` 里的 **`BS` 结构体**！
   - `G.sm[m]` 存所有 $1 \le m \le s$ 的点；
   - `G.lr[i]` 存所有 $m = \lfloor n / i \rfloor > s$ 的点（$1 \le i \le s$）；
   - 初始化 $G_0$ 一行 `BS::pref(n, ...)` 就写完，查询直接 `G(x)` $O(1)$ 完成。

3. **原地滚动更新的遍历顺序（极其关键！）**：
   代码实现时会省去第一维 $k$，把 $G$ 当作滚动数组原地更新。
   因为更新 $G(m)$ 时要用到**更小的点** $G(\lfloor m / p_k \rfloor)$ 的上一轮旧值 $G_{k-1}$，所以必须像 0-1 背包一样**按 $m$ 从大到小遍历**：
   - **先扫大端 `lr`**：$i$ 从 $1$ 到 $s$（此时 $m = \lfloor n / i \rfloor$ 严格递减），遇到 `m <= s || m < p * p` 立刻 `break`；
   - **再扫小端 `sm`**：$m$ 从 $s$ 倒序降到 $p^2$。

   > **为什么要写 `m <= s` 就 `break`？**
   > 当 $\lfloor n / s \rfloor = s$（例如 $n = 16, s = 4, 16 / 4 = 4$）时，$m = s$ 同时对应 `lr[s]` 和 `sm[s]`，而 `BS::operator()(s)` 读取的是 `sm[s]`。
   > 让大端循环只处理严格满足 $m > s$ 的点，小端循环处理 $m \le s$ 的点，就保证每个分块点只更新一次且与 `BS::operator()` 完全一致。
   > 顺带可以验证：对任意 $1 \le i \le s$，只要 $m = \lfloor n / i \rfloor > s$，就有 $i \le n / m < i + i / m < i + 1$，故 $\lfloor n / m \rfloor = i$ 恒成立，大端 `lr[i]` 不会冲突也不会遗漏！

---

## 5. 第二步详解：由 $F_{\mathrm{prime}}$ 算出 $F_1(n)$

现在我们已经拿到了 $F_{\mathrm{prime}}$ 的完整块筛 `BS`（对每个 $m \in \mathcal{D}(n)$ 都已知 $F_{\mathrm{prime}}(m) = \sum_{2 \le p \le m} f(p)$），同时线性筛也已经预处理好了前 $\text{pcnt}$ 个质数的前缀和 $\text{spf}[k] = \sum_{j=1}^{k} f(p_j)$。

回顾定义：

$$F_k(m) = \sum_{i=2}^{m} \big[\operatorname{lpf}(i) \ge p_k\big]\, f(i)$$

把 $[2, m]$ 中满足 $\operatorname{lpf}(i) \ge p_k$ 的数分成**质数**和**合数**两部分（假设 $m \ge p_k$，否则直接触发边界返回 $0$）：

1. **质数部分**：满足 $p_k \le p \le m$ 的所有质数。
   因为 $m \ge p_k > p_{k-1}$，前 $k - 1$ 个质数全都在 $[2, m]$ 中，用总质数和扣掉它们即可：
   $$F_{\mathrm{prime}}(m) - F_{\mathrm{prime}}(p_{k-1}) = F_{\mathrm{prime}}(m) - \text{spf}[k - 1]$$

2. **合数部分**：任意一个满足 $\operatorname{lpf}(x) \ge p_k$ 的合数 $x \in [2, m]$，把它的**最小质因子** $p_i$ 全部提出来，都可以**唯一**写成
   $$x = p_i^c \cdot y \qquad (i \ge k,\; c \ge 1,\; p_i \nmid y)$$
   - **为什么只需枚举 $p_i^2 \le m$？** 合数至少有两个质因子，最小质因子为 $p_i$ 的最小合数就是 $p_i^2$；若 $p_i^2 > m$，区间 $[2, m]$ 中根本没有这类合数。
   - **为什么必须把 $p_i$ 一次性提完（$p_i \nmid y$）？** 提完之后一定有 $\gcd(p_i^c, y) = 1$，所以可以直接用 $f$ 的**普通积性** $f(p_i^c \cdot y) = f(p_i^c) f(y)$（注意：第二步不再需要完全积性！），并且保证剩下的 $y$ 不会再含 $p_i$，从而避免重复计数。
   - 接下来按剩下的 $y$ 分两种情况：
     - **$y = 1$（纯质数幂 $x = p_i^c$）**：要求 $c \ge 2$（因为 $c = 1$ 时 $x = p_i$ 是质数，已经在上面的质数部分算过），贡献为 $f(p_i^c)$，用艾弗森括号统一写作 $[c > 1]\,f(p_i^c)$。
     - **$y \ge 2$（还含有更大的质因子）**：由于 $p_i$ 是 $x$ 的最小质因子且已提完，必有 $\operatorname{lpf}(y) \ge p_{i+1}$，且 $2 \le y \le \lfloor m / p_i^c \rfloor$。把所有合法 $y$ 的 $f(y)$ 加起来，**恰好就是子问题 $F_{i+1}(\lfloor m / p_i^c \rfloor)$ 的定义**，再乘上 $f(p_i^c)$，这部分总贡献为 $f(p_i^c) \cdot F_{i+1}(\lfloor m / p_i^c \rfloor)$。

把质数部分和合数部分合在一起，得到原始递推式：

$$F_k(m) = \big(F_{\mathrm{prime}}(m) - \text{spf}[k - 1]\big) + \sum_{\substack{i \ge k \\ p_i^2 \le m}} \sum_{\substack{c \ge 1 \\ p_i^c \le m}} f(p_i^c)\left([c > 1] + F_{i+1}\!\left(\left\lfloor \frac{m}{p_i^c} \right\rfloor\right)\right)$$

#### 详细推导：如何把内层求和化简为 $p_i^{c+1} \le m$（与 OI Wiki 对齐）？

固定一个满足 $p_i^2 \le m$ 的质数 $p_i$，记 $C$ 为满足 $p_i^C \le m$ 的**最大正整数**（因为 $p_i^2 \le m$，必有 $C \ge 2$）。先把内层求和拆成两部分：

$$\sum_{c=1}^{C} f(p_i^c)\left([c > 1] + F_{i+1}\!\left(\left\lfloor \frac{m}{p_i^c} \right\rfloor\right)\right) = \underbrace{\sum_{c=2}^{C} f(p_i^c)}_{(1)} \;+\; \underbrace{\sum_{c=1}^{C} f(p_i^c)\, F_{i+1}\!\left(\left\lfloor \frac{m}{p_i^c} \right\rfloor\right)}_{(2)}$$

- **对 $(1)$ 做下标平移**：令 $c' = c - 1$，当 $c$ 从 $2$ 取到 $C$ 时，$c'$ 从 $1$ 取到 $C - 1$；再把哑变量 $c'$ 重新记回 $c$：
  $$\sum_{c=2}^{C} f(p_i^c) = \sum_{c=1}^{C-1} f(p_i^{c+1})$$
- **对 $(2)$ 去掉恒为 $0$ 的最后一项 $c = C$**：由 $C$ 的最大性可知 $p_i^{C+1} > m$，两边同除以 $p_i^C$ 得
  $$\left\lfloor \frac{m}{p_i^C} \right\rfloor < p_i < p_{i+1}$$
  这说明区间 $\big[2,\, \lfloor m / p_i^C \rfloor\big]$ 里没有任何数的最小质因子能 $\ge p_{i+1}$，因此 $F_{i+1}\!\left(\lfloor m / p_i^C \rfloor\right) = 0$。把 $c = C$ 这项丢掉后，上界同样变成 $C - 1$：
  $$\sum_{c=1}^{C} f(p_i^c)\, F_{i+1}\!\left(\left\lfloor \frac{m}{p_i^c} \right\rfloor\right) = \sum_{c=1}^{C-1} f(p_i^c)\, F_{i+1}\!\left(\left\lfloor \frac{m}{p_i^c} \right\rfloor\right)$$
- **把 $(1)$ 和 $(2)$ 合并回同一个循环**：现在两者的枚举范围完全相同，都是 $1 \le c \le C - 1$。而 $c \le C - 1 \iff c + 1 \le C \iff p_i^{c+1} \le m$，于是合并得到最终化简式：

$$F_k(m) = \big(F_{\mathrm{prime}}(m) - \text{spf}[k - 1]\big) + \sum_{\substack{i \ge k \\ p_i^2 \le m}} \sum_{\substack{c \ge 1 \\ p_i^{c+1} \le m}} \left(f(p_i^c)\, F_{i+1}\!\left(\left\lfloor \frac{m}{p_i^c} \right\rfloor\right) + f(p_i^{c+1})\right)$$

> **用具体例子一眼看懂（取 $m = 20,\; p_i = 2$，此时 $p_{i+1} = 3,\; C = 4$）**：
> $[2, 20]$ 中以 $2$ 为最小质因子的合数共有 $9$ 个：$\{4, 6, 8, 10, 12, 14, 16, 18, 20\}$。
>
> - **化简前**（按 $c = 1, 2, 3, 4$ 展开）：
>   - $c = 1$：$f(2) F_2(10)$（对应 $2 \times \{3, 5, 7, 9\} = \{6, 10, 14, 18\}$；无纯质数幂）
>   - $c = 2$：$f(4) F_2(5) + f(4)$（对应 $4 \times \{3, 5\} = \{12, 20\}$ 和纯质数幂 $4$）
>   - $c = 3$：$f(8) F_2(2) + f(8)$（$F_2(2) = 0$，只剩纯质数幂 $8$）
>   - $c = 4$：$f(16) F_2(1) + f(16)$（$F_2(1) = 0$，只剩纯质数幂 $16$）
> - **错位配对后**（按 $c = 1, 2, 3$，即 $2^{c+1} \le 20$ 展开）：
>   - $c = 1$：$f(2) F_2(10) + f(4)$
>   - $c = 2$：$f(4) F_2(5) + f(8)$
>   - $c = 3$：$f(8) F_2(2) + f(16)$
>
> 两边只是把 $f(4), f(8), f(16)$ 往前挪了一格，同时省掉了必为 $0$ 的 $f(16)F_2(1)$，涵盖的 $9$ 个合数完全一致！
> 在代码里写 `for (int c = 1; pw <= m / p; ++c)` 既少做一次无意义的递归，又能保证 `pw * p` 永不大于 $m$、天然防溢出。

边界条件：当 $m < p_k$ 或 $m \le 1$ 时，$F_k(m) = 0$。

根据这个式子，代码实现有**两种主流写法**（对应 OI Wiki 中的两种方法）：

### 方式一：直接 DFS 递归（不记忆化，实战最常用）

直接把上面的公式翻译成一个 10 行的递归函数 `S(m, k)`，**不需要记忆化**！

- **优点**：代码极短，几乎不占额外内存，而且在 $n \le 10^{11}$ 范围内实际常数比方式二更小，经常跑得飞快。
- **缺点**：单次只求出 $F_1(n)$ 这一个点的值；理论上渐近复杂度略弱于 $O(n^{3/4}/\log n)$。

### 方式二：倒序 DP（递推，直接算出完整的 `BS` 块筛！）

如果我们想要**严格的 $O(n^{3/4}/\log n)$ 上界**，或者需要求出 **$F$ 在所有块筛点 $\lfloor n / k \rfloor$ 处的前缀和**（例如后续要套数论分块，或者送进模板库的 `bs_cov` 做块筛卷积），就用倒序 DP：

仿照第一步 $G_k$ 的定义，设

$$H_k(m) := \sum_{i=2}^{m} \big[\operatorname{lpf}(i) > p_k \;\lor\; \operatorname{isprime}(i)\big]\, f(i)$$

- **初值（$k = \text{pcnt}$）**：此时没有任何合数的最小质因子 $> p_{\text{pcnt}}$，所以 $H_{\text{pcnt}}(m) = F_{\mathrm{prime}}(m)$（直接把第一步算好的 `BS` 拿过来用！）。
- **倒序转移（$k$ 从 $\text{pcnt}$ 降到 $1$）**：
  从 $H_k$ 到 $H_{k-1}$，就是要把所有最小质因子恰好等于 $p_k$ 的合数加进来。同样按 $m$ **从大到小**更新所有 $m \ge p_k^2$ 的块筛点：
  $$H_{k-1}(m) = H_k(m) + \sum_{\substack{c \ge 1 \\ p_k^{c+1} \le m}} \left(f(p_k^c)\Big(H_k\!\left(\left\lfloor \frac{m}{p_k^c} \right\rfloor\right) - \text{spf}[k]\Big) + f(p_k^{c+1})\right)$$
  **为什么减 $\text{spf}[k]$ 永远不会出错？**
  因为循环条件保证了 $p_k^{c+1} \le m \implies \lfloor m / p_k^c \rfloor \ge p_k$，所以 $H_k(\lfloor m / p_k^c \rfloor)$ 里恰好包含了全部前 $k$ 个质数 $p_1, \dots, p_k$，减掉 $\text{spf}[k] = \sum_{j=1}^k f(p_j)$ 剩下的正好就是所有 $\operatorname{lpf}(y) > p_k$ 的数（质数和合数全在里面）！
  而且因为 $\lfloor m / p_k^c \rfloor < m$，按 $m$ **从大到小**原地更新依然完全合法！
- **终值（$k = 0$）**：所有合数全部还原完毕，$H_0(m) = \sum_{i=2}^m f(i)$。最后给每个块筛点加上 $f(1) = 1$，就得到了完整的前缀和块筛 `F(m)`！

> 仔细对比第一步和第二步（方式二）：
> - 第一步：$k$ 从 $1$ 到 $\text{pcnt}$，从大到小扫块筛点，**减掉**最小质因子为 $p_k$ 的合数；
> - 第二步：$k$ 从 $\text{pcnt}$ 到 $1$，从大到小扫块筛点，**加回**最小质因子为 $p_k$ 的合数。
>
> 两步简直像照镜子一样完全对称！

---

## 6. 时间与空间复杂度分析

### 6.1 空间复杂度：$O(\sqrt{n})$

- 线性筛只需要筛到 $s = \lfloor \sqrt{n} \rfloor$；
- 每个块筛 `BS` 的 `sm` 和 `lr` 各开 $s + 1$ 个元素；
- 因此整体空间严格为 **$O(\sqrt{n})$**（当 $n = 10^{10}$ 时，$s = 10^5$，内存不到几 MB，远远小于杜教筛需要开到 $n^{2/3} \approx 5 \times 10^6$ 的预处理数组）。

### 6.2 第一步时间复杂度：$O\!\left(\dfrac{n^{3/4}}{\log n}\right)$

对每个分块点 $m \in \mathcal{D}(n)$，只有满足 $p_k \le \sqrt{m}$ 的质数才会更新它，所以点 $m$ 被更新的次数是 $\pi(\sqrt{m}) = O\!\left(\dfrac{\sqrt{m}}{\ln \sqrt{m}}\right)$。

把 $m \le \sqrt{n}$ 和 $m = \lfloor n / i \rfloor$（$1 \le i \le \sqrt{n}$）两部分加起来，主导项是后半部分：

$$T_1(n) = \sum_{i=1}^{\sqrt{n}} O\!\left(\frac{\sqrt{n / i}}{\ln \sqrt{n / i}}\right) = O\!\left(\int_{1}^{\sqrt{n}} \frac{\sqrt{n / x}}{\ln \sqrt{n / x}}\,\mathrm{d}x\right)$$

在积分区间 $x \in [1, \sqrt{n}]$ 上，有 $\sqrt{n / x} \ge n^{1/4}$，所以分母 $\ln \sqrt{n / x} \ge \frac{1}{4}\ln n = \Omega(\log n)$；分子的积分是

$$\int_{1}^{\sqrt{n}} \sqrt{n}\, x^{-1/2}\,\mathrm{d}x = 2\sqrt{n} \cdot \left[x^{1/2}\right]_1^{\sqrt{n}} = O(n^{3/4})$$

两项一除，立刻得到第一步时间复杂度为

$$O\!\left(\frac{n^{3/4}}{\log n}\right)$$

### 6.3 第二步时间复杂度

- **方式一（直接 DFS 递归）**：在朱震霆 2018 年集训队论文《一些特殊的数论函数求和问题》中证明，其渐近复杂度为 $O(n^{1 - \epsilon})$；在竞赛常见的 $n \le 10^{11}$ 范围内，由于分支极其稀疏，实际运行速度往往快于第一步。
- **方式二（倒序 DP）**：对每个块筛点 $m$，枚举的 $(p_k, c)$ 满足 $p_k^{c+1} \le m$，其中 $c = 1$ 的部分恰好是 $p_k \le \sqrt{m}$（与第一步同阶），$c \ge 2$ 的部分数量更少（不超过 $m^{1/3}$），因此严格为 **$O\!\left(\dfrac{n^{3/4}}{\log n}\right)$**。

---

## 7. 经典例题精讲（基于模板库 `BS`）

### 热身：素数计数 $\pi(n)$ 与洛谷 P4213【模板】杜教筛

不用写完整代码，先练一下“拆 $f(p)$”的手感：

1. **求 $\pi(n)$（不超过 $n$ 的质数个数）**：
   只需跑第一步！取完全积性函数 $g(x) = 1$，$G_0(m) = m - 1$，筛完后 `G(n)` 就是 $\pi(n)$。
2. **求 $\sum_{i=1}^n \varphi(i)$**：
   质数处 $\varphi(p) = p - 1$，拆成 $g^{(1)}(x) = x$ 和 $g^{(0)}(x) = 1$ 跑第一步，合并得 $F_{\mathrm{prime}}(m) = G^{(1)}(m) - G^{(0)}(m)$；第二步代入 $\varphi(p^c) = p^{c-1}(p - 1)$。
3. **求 $\sum_{i=1}^n \mu(i)$**：
   质数处 $\mu(p) = -1$，只需用 $g^{(0)}(x) = 1$ 跑一遍第一步，得 $F_{\mathrm{prime}}(m) = -G^{(0)}(m)$；第二步里 $c \ge 2$ 时 $\mu(p^c) = 0$，只剩 $c = 1$ 处 $\mu(p) = -1$。

---

### 例题 1：洛谷 P5325【模板】Min_25 筛

> 与《PN 筛详解》例题 1 为同一道题，可以直接对比两种筛法的写法与思路。

**题意**：定义积性函数 $f(x)$ 满足 $f(p^k) = p^k(p^k - 1)$（$p$ 为质数，$k \ge 1$），求
$$\sum_{i=1}^{n} f(i) \bmod (10^9 + 7)$$
数据范围：$1 \le n \le 10^{10}$。

#### 推导步骤

1. **看质数处取值**：
   $$f(p) = p(p - 1) = p^2 - p$$
   拆成两个完全积性函数：$g^{(2)}(x) = x^2$ 和 $g^{(1)}(x) = x$。
2. **准备初值与质数前缀和**：
   - $G^{(1)}_0(m) = \dfrac{m(m+1)}{2} - 1$；
   - $G^{(2)}_0(m) = \dfrac{m(m+1)(2m+1)}{6} - 1$；
   - 线性筛出不超过 $s = \lfloor \sqrt{n} \rfloor$ 的质数表 `pri`（$0$-indexed 或 $1$-indexed，下面为了对齐数学记号 $p_1, p_2, \dots, p_{\text{pcnt}}$，采用 **$1$-indexed** 存质数），同时预处理质数一次方前缀和 `sp1[k]`、二次方前缀和 `sp2[k]`，以及 `spf[k] = sp2[k] - sp1[k]`。
3. **第一步**：用通用辅助函数 `min25_prime_sum`（直接操作模板库的 `BS`）分别筛出 $G^{(1)}$ 和 $G^{(2)}$，合并得到 $F_{\mathrm{prime}}$ 的块筛：`Fprime = G2 - G1`。
4. **第二步**：代入 $f(p^c) = p^c(p^c - 1)$，跑方式一（递归）或方式二（倒序 DP），最后 $+ 1$ 输出。

#### 完整代码（C++17，复用模板库 `xcpcwork/snippets/block-sieve/code.hpp` 的 `BS`）

下面的代码同时给出了**方式一（递归）**和**方式二（倒序 DP 返回完整 `BS`）**两个标准函数，竞赛时按需选用其一即可：

```cpp
#include <cmath>
#include <iostream>
#include <vector>
using namespace std;

#define int long long
#define fu(i, l, r) for (int i = (l); i <= (r); ++i)
#define fd(i, r, l) for (int i = (r); i >= (l); --i)

constexpr int MOD = 1'000'000'007;
constexpr int INV2 = (MOD + 1) / 2;
constexpr int INV6 = (MOD + 1) / 6;

inline int addm(int a, int b) { a += b; return a >= MOD ? a - MOD : a; }
inline int subm(int a, int b) { a -= b; return a < 0 ? a + MOD : a; }

inline int isqrt(int x) {
    if (x <= 0) return 0;
    int s = sqrtl(x);
    while (s + 1 <= x / (s + 1)) s++;
    while (s > 0 && s > x / s) s--;
    return s;
}

// 复用算法库 block-sieve 的块筛结构体 BS（取模版）
struct BS {
    int n, s;
    vector<int> sm, lr;
    BS(int _ = 0) : n(_), s(isqrt(_)) {
        sm.assign(s + 1, 0);
        lr.assign(s + 1, 0);
    }
    int operator()(int x) const {
        if (x == 0) return 0;
        return x <= s ? sm[x] : lr[n / x];
    }
    template <class Func>
    static BS pref(int n, Func F) {
        BS bs(n);
        fu(i, 1, bs.s) bs.sm[i] = (F(i) % MOD + MOD) % MOD;
        fu(i, 1, bs.s) bs.lr[i] = (F(n / i) % MOD + MOD) % MOD;
        return bs;
    }
};

// Min_25 第一步通用模板（直接操作块筛 BS）：
//   G     : 初始传入 G_0(m) = sum_{i=2}^m g(i) mod MOD，原地筛完变为 sum_{2 <= p <= m} g(p)
//   pri   : 1-indexed 质数表，包含所有 <= sqrt(n) 的质数（pri[0] = 1 占位）
//   g_p   : 完全积性函数在质数处的取值 g(p) mod MOD
//   sp    : 1-indexed 质数前缀和，sp[k] = sum_{j=1}^k g(pri[j]) mod MOD（sp[0] = 0）
template <class FuncG>
void min25_prime_sum(BS &G, const vector<int> &pri, FuncG g_p, const vector<int> &sp) {
    int n = G.n, s = G.s;
    int pcnt = (int)pri.size() - 1;
    fu(k, 1, pcnt) {
        int p = pri[k], p2 = p * p;
        int gp = g_p(p), sp_prev = sp[k - 1];
        // 1. 大端 m > s：i 从小到大即 m = n / i 从大到小
        fu(i, 1, s) {
            int m = n / i;
            if (m <= s || m < p2) break;
            int sub = subm(G(m / p), sp_prev);
            G.lr[i] = subm(G.lr[i], gp * sub % MOD);
        }
        // 2. 小端 m <= s：m 从 s 倒序降到 p^2
        fd(m, s, p2) {
            int sub = subm(G.sm[m / p], sp_prev);
            G.sm[m] = subm(G.sm[m], gp * sub % MOD);
        }
    }
}

// Min_25 第二步（方式一：直接 DFS 递归，求 F_1(n) + 1）
//   Fp   : 质数前缀和块筛 F_prime(m) = sum_{2 <= p <= m} f(p)
//   spf  : spf[k] = sum_{j=1}^k f(pri[j]) mod MOD（spf[0] = 0）
//   f_pe : 计算 f(p^c) mod MOD，参数为 (p, c, p^c)
template <class FuncF>
int min25_solve_dfs(const BS &Fp, const vector<int> &pri,
                    const vector<int> &spf, FuncF f_pe) {
    int n = Fp.n;
    if (n <= 0) return 0;
    int pcnt = (int)pri.size() - 1;
    auto dfs = [&](auto &&self, int m, int k) -> int {
        if (m <= 1 || (k <= pcnt && m < pri[k])) return 0;
        int ans = subm(Fp(m), spf[k - 1]);
        fu(i, k, pcnt) {
            int p = pri[i];
            if (p > m / p) break; // 等价于 p * p > m，防溢出
            int pw = p;
            for (int c = 1; pw <= m / p; ++c) { // 循环条件等价于 p^{c+1} <= m
                int nxt_pw = pw * p;
                ans = (ans + f_pe(p, c, pw) * self(self, m / pw, i + 1)
                           + f_pe(p, c + 1, nxt_pw)) % MOD;
                pw = nxt_pw;
            }
        }
        return ans;
    };
    return addm(dfs(dfs, n, 1), 1); // 补上 f(1) = 1
}

// Min_25 第二步（方式二：倒序 DP，严格 O(n^(3/4)/log n)，直接产出完整前缀和块筛 BS）
template <class FuncF>
BS min25_solve_dp(BS H, const vector<int> &pri,
                  const vector<int> &spf, FuncF f_pe) {
    int n = H.n, s = H.s;
    if (n <= 0) return BS(0);
    int pcnt = (int)pri.size() - 1;
    fd(k, pcnt, 1) {
        int p = pri[k], p2 = p * p;
        int sp_k = spf[k];
        auto calc_add = [&](int m) -> int {
            int add = 0, pw = p;
            for (int c = 1; pw <= m / p; ++c) {
                int nxt_pw = pw * p;
                int sub = subm(H(m / pw), sp_k);
                add = (add + f_pe(p, c, pw) * sub + f_pe(p, c + 1, nxt_pw)) % MOD;
                pw = nxt_pw;
            }
            return add;
        };
        // 同样按 m 从大到小原地更新
        fu(i, 1, s) {
            int m = n / i;
            if (m <= s || m < p2) break;
            H.lr[i] = addm(H.lr[i], calc_add(m));
        }
        fd(m, s, p2) {
            H.sm[m] = addm(H.sm[m], calc_add(m));
        }
    }
    // 补上 f(1) = 1
    fu(i, 1, s) H.sm[i] = addm(H.sm[i], 1);
    fu(i, 1, s) if (n / i > s) H.lr[i] = addm(H.lr[i], 1);
    return H;
}

inline int sum1(int n) {
    n %= MOD;
    return n * (n + 1) % MOD * INV2 % MOD;
}

inline int sum2(int n) {
    n %= MOD;
    return n * (n + 1) % MOD * (2 * n + 1) % MOD * INV6 % MOD;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    int s = isqrt(n);

    // 1. 线性筛求出所有 <= sqrt(n) 的质数（1-indexed）及质数幂前缀和
    vector<bool> vis(s + 1, false);
    vector<int> pri = {1}, sp1 = {0}, sp2 = {0}, spf = {0};
    fu(i, 2, s) {
        if (!vis[i]) {
            pri.push_back(i);
            int p = i % MOD;
            int p2 = p * p % MOD;
            sp1.push_back(addm(sp1.back(), p));
            sp2.push_back(addm(sp2.back(), p2));
            spf.push_back(subm(sp2.back(), sp1.back()));
        }
        for (int j = 1; j < (int)pri.size() && pri[j] * i <= s; ++j) {
            vis[pri[j] * i] = true;
            if (i % pri[j] == 0) break;
        }
    }

    // 2. 第一步：分别对 g1(x) = x 和 g2(x) = x^2 跑块筛版埃氏筛 DP
    BS G1 = BS::pref(n, [](int m) { return subm(sum1(m), 1); });
    BS G2 = BS::pref(n, [](int m) { return subm(sum2(m), 1); });
    min25_prime_sum(G1, pri, [](int p) { return p % MOD; }, sp1);
    min25_prime_sum(G2, pri, [](int p) { p %= MOD; return p * p % MOD; }, sp2);

    // 合并得到 F_prime(m) = G2(m) - G1(m)
    BS Fp(n);
    fu(i, 1, s) Fp.sm[i] = subm(G2.sm[i], G1.sm[i]);
    fu(i, 1, s) if (n / i > s) Fp.lr[i] = subm(G2.lr[i], G1.lr[i]);

    // 3. 第二步：f(p^c) = p^c * (p^c - 1)
    auto f_pe = [](int /*p*/, int /*c*/, int pw) {
        int v = pw % MOD;
        return v * subm(v, 1) % MOD;
    };

    // 方式一（递归）：
    int ans = min25_solve_dfs(Fp, pri, spf, f_pe);
    // 若需要所有块筛点前缀和或严格 O(n^(3/4)/log n)，改用方式二：
    // BS F_all = min25_solve_dp(Fp, pri, spf, f_pe);
    // int ans = F_all(n);

    cout << ans << '\n';
    return 0;
}
```

> **实测数据核对**：输入 `10` 输出 `263`，输入 `10000000000`（$10^{10}$）输出 `214492138`，与 PN 筛的结果完全一致！

---

### 例题 2：LOJ #6053 简单的函数（处理“个别质数例外”）

> 与 OI Wiki 原例题、以及《PN 筛详解》例题 2 为同一道题！

**题意**：定义积性函数 $f(x)$ 满足 $f(1) = 1$，$f(p^c) = p \oplus c$（按位异或），求
$$\sum_{i=1}^{n} f(i) \bmod (10^9 + 7)$$
数据范围：$1 \le n \le 10^{10}$。

#### 难点与通用处理技巧

观察质数处取值：
- 当 $p$ 是**奇质数**时，$f(p) = p \oplus 1 = p - 1$；
- 当 $p = 2$ 时，$f(2) = 2 \oplus 1 = 3$，比 $p - 1 = 1$ **多出了 $2$**。

也就是：
$$f(p) = p - 1 + 2[p = 2]$$

如何处理这种**有限个小质数不符合多项式**的情况？

**最推荐的通用写法（模板一行不改！）**：
- 第一步照常对 $g^{(1)}(x) = x$ 和 $g^{(0)}(x) = 1$ 筛出 $G^{(1)}$ 和 $G^{(0)}$；
- 合并生成 $F_{\mathrm{prime}}$ 时，**直接把 $p = 2$ 多出来的 $+2$ 补进去**：
  - 对所有 $m \ge 2$，令 $F_{\mathrm{prime}}(m) = G^{(1)}(m) - G^{(0)}(m) + 2$（注意 $m = 1$ 保持为 $0$！）；
  - 预处理质数前缀和 `spf[k]` 时，直接按真实 $f(p_j)$ 累加（即 `spf[1] = f(2) = 3`，之后每项加 $p_j - 1$）。
- 这样一来，$F_{\mathrm{prime}}(m)$ 和 `spf[k]` 严格满足原始数学定义，**第二步无论是 `min25_solve_dfs` 还是 `min25_solve_dp`，一行代码都不用改！**

> **对照 OI Wiki 的写法**：
> OI Wiki 没有在 `Fprime` 和 `spri` 里加 $+2$，而是在递归函数 `F(k, m)` 里特判了一句 `if (k == 1) ans += 2;`。
> 为什么两者完全等价？因为当 $k = 1$（且 $m \ge 2$）时，需要补上 $p = 2$ 的差值 $+2$；当 $k \ge 2$ 时，$F_{\mathrm{prime}}(m)$ 和 $\text{spf}[k-1]$ 里各多一个 $+2$，相减正好抵消！
> 把差值直接修进 `Fprime` 和 `spf` 里更干净，也同时兼容倒序 DP（方式二）。

#### 核心代码（C++17，直接复用上面 `BS` / `min25_prime_sum` / `min25_solve_dfs`）

只需替换 `main()` 中的逻辑即可（`BS`、`min25_prime_sum`、`min25_solve_dfs`、`min25_solve_dp`、`sum1` 与例题 1 完全相同）：

```cpp
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    int s = isqrt(n);

    // 1. 线性筛 <= sqrt(n) 的质数，预处理 sp0, sp1 以及真实的 spf
    vector<bool> vis(s + 1, false);
    vector<int> pri = {1}, sp0 = {0}, sp1 = {0}, spf = {0};
    fu(i, 2, s) {
        if (!vis[i]) {
            pri.push_back(i);
            sp0.push_back(addm(sp0.back(), 1));
            sp1.push_back(addm(sp1.back(), i % MOD));
            spf.push_back(addm(spf.back(), (i ^ 1) % MOD)); // 真实 f(p) = p xor 1
        }
        for (int j = 1; j < (int)pri.size() && pri[j] * i <= s; ++j) {
            vis[pri[j] * i] = true;
            if (i % pri[j] == 0) break;
        }
    }

    // 2. 第一步：对 g0(x) = 1 和 g1(x) = x 跑块筛版埃氏筛 DP
    BS G0 = BS::pref(n, [](int m) { return subm(m % MOD, 1); });
    BS G1 = BS::pref(n, [](int m) { return subm(sum1(m), 1); });
    min25_prime_sum(G0, pri, [](int /*p*/) { return 1LL; }, sp0);
    min25_prime_sum(G1, pri, [](int p) { return p % MOD; }, sp1);

    // 合并真实的 F_prime(m) = G1(m) - G0(m) + 2 * [m >= 2]
    BS Fp(n);
    fu(i, 1, s) {
        Fp.sm[i] = subm(G1.sm[i], G0.sm[i]);
        if (i >= 2) Fp.sm[i] = addm(Fp.sm[i], 2);
    }
    fu(i, 1, s) {
        int m = n / i;
        if (m > s) {
            Fp.lr[i] = subm(G1.lr[i], G0.lr[i]);
            if (m >= 2) Fp.lr[i] = addm(Fp.lr[i], 2);
        }
    }

    // 3. 第二步：直接套模板，f(p^c) = p xor c
    auto f_pe = [](int p, int c, int /*pw*/) { return (p ^ c) % MOD; };
    cout << min25_solve_dfs(Fp, pri, spf, f_pe) << '\n';
    return 0;
}
```

---

## 8. 常见变形与拓展思路

1. **按质数模数分类（例如分别统计 $p \equiv 1 \pmod 4$ 和 $p \equiv 3 \pmod 4$ 的质数）**：
   - 构造两个**完全积性函数**：
     - $g_a(x) = [2 \nmid x]$（奇数取 $1$，偶数取 $0$）；
     - $g_b(x) = \chi_4(x)$（$x \equiv 1 \pmod 4$ 取 $1$，$x \equiv 3 \pmod 4$ 取 $-1$，偶数取 $0$）。
   - 它们的前缀和都是 $O(1)$ 的！分别跑一遍第一步，就能得到所有块筛点上的 $\pi_{4,1}(m) + \pi_{4,3}(m)$ 和 $\pi_{4,1}(m) - \pi_{4,3}(m)$，相加减再除以 $2$ 就分别拿到了两类质数的个数！
2. **求所有块筛点前缀和并接入块筛 `BS` 体系**：
   - 使用方式二 `min25_solve_dp` 得到的就是标准的 `BS` 对象，可以直接与模板库里的 `bs_cov`（块筛卷积）、`du_s`（杜教筛）或数论分块无缝对接。
3. **只求非积性但与“最小/最大质因子”有关的和式**：
   - 例如求最小质因子之和 $\sum_{i=2}^{n} \operatorname{lpf}(i)$ 或次大质因子之和 $\sum_{i=2}^{n} f(i)$（其中 $f(i)$ 为 $i$ 的次大质因子）：可以在第一步筛出 $G$ 的同时顺便累加贡献，或者在第二步枚举最小质因子 $p_i$ 时直接把对应贡献统计进答案，完全不局限于纯积性函数。

---

## 9. 实现细节与常见坑点

1. **初值 $G_0(m)$ 一定不要包含 $i = 1$**：
   $G_0(m) = \sum_{i=2}^{m} g(i) = \left(\sum_{i=1}^{m} g(i)\right) - 1$。算完第二步后再统一加上 $f(1) = 1$。
2. **特判边界 $n = 1$**：
   当 $n = 1$ 时，$s = 1$，质数表为空（$\text{pcnt} = 0$）。在例题 2 那样对 $p = 2$ 做 $+2$ 修正时，必须判断 `m >= 2` 才加 $2$，否则 $n = 1$ 会误算成 $3$。
3. **防止 `long long` 溢出**：
   - 第二步枚举质数幂时，不要写 `pw * p <= m`（比如 $m = 10^{10}, p \approx 10^5$，前一步 $pw \approx 10^{10}$，再乘一次 $p$ 会达到 $10^{15}$，若 $m = 10^{12}$ 甚至会溢出 `long long`），统一改用除法判断 **`pw <= m / p`** 和 **`p <= m / p`**！
   - 算 `sum1(m)`、`sum2(m)` 之前必须先 `m %= MOD`，否则 `m * (m + 1)` 直接溢出。
4. **`BS` 原地更新的“大端→小端”顺序与 `m <= s` 截断**：
   - 必须先扫 `lr`（$i = 1 \dots s$，遇到 `m <= s || m < p * p` 立刻 `break`），再倒序扫 `sm`（$m = s$ down to $p^2$）；
   - 绝不能把 `lr` 和 `sm` 的顺序反过来，否则更新大端时会读到小端已经被本轮覆盖的新值！
5. **递归终止条件注意 `k <= pcnt` 越界**：
   当 $m$ 足够大而递归到 `k = pcnt + 1` 时，`pri[k]` 会数组越界！写成 `if (m <= 1 || (k <= pcnt && m < pri[k])) return 0;` 就安全了——此时 $k = \text{pcnt} + 1$ 仍会返回质数部分 `Fp(m) - spf[pcnt]`（所有大于 $\sqrt{n}$ 的质数），而后面的 `fu(i, k, pcnt)` 循环自然不执行。
6. **线筛上界与 `isqrt`**：
   模板库的 `isqrt(n)` 用 `while` 修正了 `sqrtl` 浮点精度误差，直接筛到 $s = \text{isqrt}(n)$ 就严格包含所有 $p^2 \le n$ 的质数，无需像 OI Wiki 那样额外多筛 `+ 1000`。

---

## 10. 块筛、杜教筛、PN 筛、Min_25 筛全景对比

| 筛法 | 核心要求 | 常见时间复杂度 | 空间复杂度 | 能否求所有 $\lfloor n/k \rfloor$ 点值 | 典型适用场景 |
| :--- | :--- | :--- | :--- | :---: | :--- |
| **块筛卷积 `bs_cov`** | 已知 $F, G$ 的块筛，求 $f * g$ 的块筛 | $O(n^{3/4})$（预处理 $n^{2/3}$ 后 $O(n^{2/3})$） | $O(\sqrt{n})$ 或 $O(n^{2/3})$ | 能 | 已知两个子函数的前缀和块筛，合并求卷积前缀和 |
| **杜教筛 `du_s`** | 构造 $u$ 使 $u$ 和 $f * u$ 易求前缀和 | $O(n^{2/3})$ | $O(n^{2/3})$ | 能 | 一眼能配出卷积的经典积性函数（$\mu, \varphi, \text{id}\cdot\varphi$ 等），最快最短 |
| **PN 筛 `pn_sieve`** | 构造易求前缀和的积性函数 $g$，使 $g(p) = f(p)$（允许有限例外） | $O(\sqrt{n})$ 或 $O(n^{2/3})$ | $O(\sqrt{n})$ 或 $O(n^{2/3})$ | 单点方便，全点较麻烦 | 配不出杜教筛，但 $f(p)$ 容易用已知积性函数凑出 $g$ 且只需单点 $F(n)$ |
| **Min_25 筛** | $f(p)$ 为若干完全积性函数之和，且 $f(p^c)$ 易算 | $O\!\left(\dfrac{n^{3/4}}{\log n}\right)$ | $O(\sqrt{n})$ | 方式二可直接产出完整 `BS` | **质数求和**（$\pi(n)$ 等）、高次/分段多项式 $f(p)$、不想费心构造 $g$ 的通解 |

**实战选型口诀**：
- 要算**质数处求和**或**与最小/最大质因子有关** $\to$ 必选 **Min_25 筛**；
- 能一眼配出杜教筛 $\to$ **杜教筛**；
- 配不出杜教筛，但能轻松凑出 $g(p) = f(p)$（且只要 $F(n)$）$\to$ **PN 筛**；
- $f(p)$ 复杂、懒得凑 $g$，或者想要 $O(\sqrt{n})$ 极低空间 / 完整块筛 `BS` $\to$ **Min_25 筛**。
