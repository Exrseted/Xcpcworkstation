# Powerful Number 筛（PN 筛）详解

> 参考：[OI Wiki - Powerful Number 筛](https://oi-wiki.org/math/number-theory/powerful-number/)

## 1. 它解决什么问题？

在数论题中，我们经常需要求一个**积性函数** $f$ 的前缀和：

$$F(n) = \sum_{i=1}^{n} f(i)$$

其中 $n$ 通常在 $10^{10} \sim 10^{12}$ 级别，无法用 $O(n)$ 的线性筛直接算完。

如果 $f$ 很容易找到另一个函数 $u$ 使得 $f * u$ 和 $u$ 都好求前缀和，可以直接用**杜教筛**。但在很多题目中，$f(p^e)$ 的表达式比较奇怪（比如 $f(p^e) = p^e(p^e - 1)$ 或 $f(p^e) = p \oplus e$），很难直接配出合适的杜教筛卷积。

**Powerful Number 筛（简称 PN 筛）** 提供了另一种思路：
不需要强行去配 $f * u$，只需要找一个**容易求前缀和的积性函数 $g$**，让它在**所有质数处和 $f$ 取值相同**，即：

$$\forall \text{ 质数 } p,\quad g(p) = f(p)$$

只要能找到这样的 $g$，就能在 $O(\sqrt{n})$ 或 $O(n^{2/3})$ 的时间内算出 $F(n)$。

---

## 2. 前置知识速览

阅读后续推导只需要用到以下 3 条基础性质：

1. **积性函数**：若对任意 $\gcd(a, b) = 1$ 都有 $f(ab) = f(a)f(b)$，则称 $f$ 为积性函数。非零积性函数必满足 $f(1) = 1$。确定一个积性函数，等价于确定它在所有质数幂 $p^e$ 处的取值。
2. **狄利克雷卷积**：两个数论函数 $g, h$ 的狄利克雷卷积定义为
   $$(g * h)(n) = \sum_{d \mid n} g(d) h\left(\frac{n}{d}\right)$$
   - 若 $g, h$ 是积性函数，则 $g * h$ 也是积性函数。
   - 若 $f, g$ 是积性函数（且 $g(1) = 1 \neq 0$），则**唯一存在**一个积性函数 $h$，满足 $f = g * h$（即 $h = f * g^{-1}$）。
3. **数论分块与杜教筛**：用于快速计算辅助函数 $g$ 的前缀和 $G(m) = \sum_{i=1}^m g(i)$。

---

## 3. 什么是 Powerful Number（PN）？

### 3.1 定义

对于正整数 $n$，设其唯一分解为 $n = \prod_{i=1}^{k} p_i^{e_i}$。如果对所有质因子都有 $e_i \ge 2$，就称 $n$ 是一个 **Powerful Number**（简称 **PN**，中文常译作“幂数”）。

换句话说：只要质数 $p$ 整除 $n$，那么 $p^2$ 也必须整除 $n$。

- **特别地，$1$ 是 PN**（它没有质因子，条件自然成立）。
- 较小的 PN 依次是：$1, 4, 8, 9, 16, 25, 27, 32, 36, 49, 64, 72, 81, 100, \dots$
- 像 $6 = 2^1 \cdot 3^1$、$12 = 2^2 \cdot 3^1$ 都**不是** PN，因为它们含有指数为 $1$ 的质因子。

### 3.2 性质 1：所有 PN 都可以写成 $a^2 b^3$ 的形式

**证明**：对任意 PN $n = \prod p_i^{e_i}$（每个 $e_i \ge 2$）：
- 如果 $e_i$ 是偶数，直接把 $p_i^{e_i}$ 放进 $a^2$；
- 如果 $e_i$ 是奇数，因为 $e_i \ge 3$，可以拆成 $p_i^3 \cdot p_i^{e_i - 3}$，其中 $p_i^3$ 放进 $b^3$，剩下的 $e_i - 3$ 是偶数，放进 $a^2$。

因此任何 PN 都能表示成 $a^2 b^3$（且还可以进一步要求 $b$ 不含平方因子）。

### 3.3 性质 2：$n$ 以内的 PN 只有 $O(\sqrt{n})$ 个

这是整个 PN 筛复杂度的根基。利用性质 1 可以直接算出上界：

枚举 $b$（显然 $b^3 \le n \implies b \le n^{1/3}$），对于固定的 $b$，满足 $a^2 b^3 \le n$ 的正整数 $a$ 的个数为 $\left\lfloor \sqrt{\dfrac{n}{b^3}} \right\rfloor$。因此 $n$ 以内的 PN 个数不超过：

$$\sum_{b=1}^{\lfloor n^{1/3} \rfloor} \sqrt{\frac{n}{b^3}} = \sqrt{n} \sum_{b=1}^{\lfloor n^{1/3} \rfloor} b^{-3/2}$$

由于级数 $\sum_{b=1}^{\infty} b^{-3/2}$ 收敛（可以用积分放缩）：

$$\sum_{b=1}^{\infty} b^{-3/2} \le 1 + \int_{1}^{\infty} x^{-3/2}\,\mathrm{d}x = 1 + \left[-2x^{-1/2}\right]_1^{\infty} = 3$$

所以 $n$ 以内的 PN 个数不超过 $3\sqrt{n}$，即 **$O(\sqrt{n})$** 级别。

> 实际上更精确的渐近个数为 $\dfrac{\zeta(3/2)}{\zeta(3)} \sqrt{n} \approx 2.173\sqrt{n}$。
> 例如当 $n = 10^{10}$ 时，$\sqrt{n} = 10^5$，$10^{10}$ 以内的 PN 总共大约只有 $2.17 \times 10^5$ 个，完全可以直接 DFS 全部搜出来。

### 3.4 如何找出 $n$ 以内的所有 PN？

注意：如果 $d \le n$ 是一个 PN，那么它的任意质因子 $p$ 必然满足 $p^2 \le d \le n$，即 **$p \le \sqrt{n}$**。

因此只需：
1. 先用线性筛求出 $\lfloor \sqrt{n} \rfloor$ 以内的所有质数。
2. 用 DFS 从小到大枚举质数 $p$，对每个质数枚举其指数 $e \ge 2$（只要当前乘积不超过 $n$），即可不重不漏地生成 $[1, n]$ 内的每一个 PN。

---

## 4. PN 筛的核心推导

现在回到目标：求 $F(n) = \sum_{i=1}^{n} f(i)$。

### 第一步：构造辅助函数 $g$ 和差值函数 $h$

按照前提，我们找一个好求前缀和的积性函数 $g$，满足对所有质数 $p$ 有：

$$g(p) = f(p)$$

因为 $f$ 和 $g$ 都是积性函数，唯一存在一个积性函数 $h$，使得：

$$f = g * h$$

### 第二步：看 $h$ 在哪些地方不为 $0$

把 $f = g * h$ 代入 $1$ 和任意质数 $p$：

- 代入 $1$：
  $$f(1) = g(1)h(1) \implies h(1) = 1$$
- 代入质数 $p$（$p$ 的因数只有 $1$ 和 $p$）：
  $$f(p) = (g * h)(p) = g(1)h(p) + g(p)h(1) = h(p) + g(p)$$
  因为我们特意构造了 $g(p) = f(p)$，移项立刻得到：
  $$h(p) = f(p) - g(p) = 0$$

关键就在这里！由于 $h$ 是积性函数，对任意正整数 $d = \prod p_i^{e_i}$ 都有：

$$h(d) = \prod h(p_i^{e_i})$$

只要 $d$ 中存在**哪怕一个**指数 $e_i = 1$ 的质因子，乘积里就会出现 $h(p_i) = 0$，导致整个 $h(d) = 0$。

例如 $d = 12 = 2^2 \cdot 3^1$，就有 $h(12) = h(2^2) \cdot h(3) = h(4) \cdot 0 = 0$。

因此：**只有当 $d$ 是 Powerful Number 时，$h(d)$ 才可能不为 $0$！**

### 第三步：把 $F(n)$ 改写成对 PN 的求和

把 $f = g * h$ 代入前缀和 $F(n)$，然后交换求和顺序：

$$\begin{aligned}
F(n) &= \sum_{i=1}^{n} f(i) \\
&= \sum_{i=1}^{n} \sum_{d \mid i} h(d)\, g\left(\frac{i}{d}\right) \\
&= \sum_{d=1}^{n} h(d) \sum_{k=1}^{\lfloor n/d \rfloor} g(k) \\
&= \sum_{\substack{d \le n \\ d \in \text{PN}}} h(d)\, G\left(\left\lfloor \frac{n}{d} \right\rfloor\right)
\end{aligned}$$

其中 $G(m) = \sum_{k=1}^{m} g(k)$ 是 $g$ 的前缀和。

### 用一个小例子走一遍

假设 $n = 10$，那么 $10$ 以内的 PN 只有 $d \in \{1, 4, 8, 9\}$ 这 $4$ 个数。
于是无论 $f$ 本身多复杂，只要配好了满足 $g(p) = f(p)$ 的 $g$，就有：

$$F(10) = h(1)G(10) + h(4)G(2) + h(8)G(1) + h(9)G(1)$$

整个算法到这里就完全清晰了，只剩下两个具体问题要解决：
1. 怎么算每个 PN 处的 $h(d)$？
2. 怎么算每个 $G(\lfloor n/d \rfloor)$，总复杂度是多少？

---

## 5. 如何计算 $h(d)$？

因为 $h$ 是积性函数，在 DFS 生成 PN 的过程中，当我们把当前数 $d$ 乘上 $p^e$ 时，只需要把当前的 $h(d)$ 乘上 $h(p^e)$ 即可。

所以问题归结为：**如何计算每个质数幂处的 $h(p^e)$（其中 $p^e \le n$）**？

常用有两种方法：

### 方法一：直接按定义递推（最通用，推荐首选）

因为 $f = g * h$，展开质数幂 $p^e$ 处的卷积（$p^e$ 的因数只有 $1, p, p^2, \dots, p^e$）：

$$f(p^e) = \sum_{i=0}^{e} g(p^i)\, h(p^{e-i})$$

把 $i = 0$ 那一项 $g(1)h(p^e) = h(p^e)$ 单独拿出来移项，就得到递推式：

$$h(p^e) = f(p^e) - \sum_{i=1}^{e} g(p^i)\, h(p^{e-i})$$

边界为 $h(1) = 1$（且 $h(p) = 0$）。

#### 这个递推慢不慢？

对于单个质数 $p$，最大只需要算到 $e_{\max} = \lfloor \log_p n \rfloor$，用上面的双层循环算完 $h(p^2), \dots, h(p^{e_{\max}})$ 需要 $O(e_{\max}^2)$ 次运算。

把所有 $p \le \sqrt{n}$ 加起来，总运算量是：

$$\sum_{p \le \sqrt{n}} \lfloor \log_p n \rfloor^2$$

可以按 $p$ 的大小分成两段来估：
- 当 $p > n^{1/4}$ 时，$e_{\max} \le 3$，每个质数只做 $O(1)$ 次运算。而 $\sqrt{n}$ 以内的质数共有 $O\!\left(\dfrac{\sqrt{n}}{\log n}\right)$ 个，这部分总耗时 $O\!\left(\dfrac{\sqrt{n}}{\log n}\right)$。
- 当 $p \le n^{1/4}$ 时，质数个数不超过 $n^{1/4}$，每个质数最多 $O(\log^2 n)$ 次运算，这部分总耗时 $O(n^{1/4}\log^2 n)$，远小于 $\sqrt{n}$。

因此，**直接暴力递推算出所有需要的 $h(p^e)$，总时间复杂度仅为 $O\!\left(\dfrac{\sqrt{n}}{\log n}\right)$**，完全不会成为瓶颈！

> 实现时可以对 `h[pid][e]` 做记忆化，这样在 DFS 中同一个 $(p, e)$ 就算被访问多次，也只会递推计算一次。

### 方法二：手推闭式公式（贝尔级数）

如果 $f(p^e)$ 和 $g(p^e)$ 的表达式很规整，可以用**贝尔级数（Bell Series）**把 $h(p^e)$ 的通项直接算出来，省去递推和记忆化数组。

#### 1. 贝尔级数是什么？

固定一个质数 $p$，积性函数 $f$ 在 $p$ 的各次幂处的取值组成一个数列：$f(1), f(p), f(p^2), f(p^3), \dots$。把这个数列写成**普通生成函数（形式幂级数）**，就是 $f$ 在质数 $p$ 处的贝尔级数：

$$f_p(x) = \sum_{e=0}^{\infty} f(p^e) x^e = f(1) + f(p)x + f(p^2)x^2 + f(p^3)x^3 + \cdots$$

这里的 $x$ 只是一个用来对齐指数 $e$ 的占位符号，不需要考虑级数收敛性。

#### 2. 为什么它能把狄利克雷卷积变成多项式乘法？

先看两个普通幂级数 $g_p(x)$ 和 $h_p(x)$ 相乘后，$x^e$ 的系数：

$$[x^e]\big(g_p(x) \cdot h_p(x)\big) = \sum_{i=0}^{e} g(p^i)\, h(p^{e-i})$$

再看狄利克雷卷积 $g * h$ 在 $p^e$ 处的定义（$p^e$ 的因数恰好只有 $p^0, p^1, \dots, p^e$）：

$$(g * h)(p^e) = \sum_{d \mid p^e} g(d)\, h\!\left(\frac{p^e}{d}\right) = \sum_{i=0}^{e} g(p^i)\, h(p^{e-i})$$

两边逐项完全一样！也就是说，**限制在单个质数 $p$ 的幂次上，狄利克雷卷积就是普通多项式乘法**。因此：

$$f = g * h \iff f_p(x) = g_p(x) \cdot h_p(x) \iff h_p(x) = \frac{f_p(x)}{g_p(x)}$$

这样一来，求 $h(p^e)$ 就从“处理带求和号的递推式”变成了**分式化简 + 展开读 $x^e$ 系数**。

#### 3. 只需要记住的 2 个展开式和常见函数表

做展开时，90% 的题目只用到下面两个基础公式：

1. **等比级数**：
   $$\frac{1}{1 - cx} = 1 + cx + c^2 x^2 + c^3 x^3 + \cdots = \sum_{e=0}^{\infty} c^e x^e$$
2. **等比级数的平方**（把两个 $\frac{1}{1 - cx}$ 相乘，凑出 $x^e$ 有 $e + 1$ 种拆法）：
   $$\frac{1}{(1 - cx)^2} = 1 + 2cx + 3c^2 x^2 + 4c^3 x^3 + \cdots = \sum_{e=0}^{\infty} (e + 1) c^e x^e$$

利用等比级数和已知卷积关系，常见积性函数的贝尔级数可以直接写出：

| 积性函数 | 在 $p^e$ 处的取值 | 贝尔级数 |
| :--- | :--- | :--- |
| $\varepsilon(n) = [n = 1]$ | $e = 0$ 为 $1$，其余为 $0$ | $\varepsilon_p(x) = 1$ |
| $1(n) = 1$ | 全为 $1$ | $1_p(x) = \sum_{e \ge 0} x^e = \dfrac{1}{1 - x}$ |
| $\text{id}_k(n) = n^k$ | $p^{ke} = (p^k)^e$ | $(\text{id}_k)_p(x) = \sum_{e \ge 0} (p^k x)^e = \dfrac{1}{1 - p^k x}$ |
| $\mu(n)$ | $1, -1, 0, 0, \dots$ | $\mu_p(x) = 1 - x$（与 $1_p(x)$ 互为倒数，对应 $\mu * 1 = \varepsilon$） |
| $\varphi(n)$ | 由 $\varphi * 1 = \text{id}$ 得 | $\varphi_p(x) = \dfrac{\text{id}_p(x)}{1_p(x)} = \dfrac{1 - x}{1 - px}$ |
| $\text{id}_k \cdot \varphi$ | $p^{ke}\varphi(p^e)$ | $\dfrac{1 - p^k x}{1 - p^{k+1} x}$ |

> **实用技巧（点乘 $n^k$ 等价于替换 $x \to p^k x$）**：
> 若 $g(n) = n^k \cdot u(n)$，则 $g(p^e)x^e = p^{ke}u(p^e)x^e = u(p^e)(p^k x)^e$，因此直接把 $u_p(x)$ 里的 $x$ 换成 $p^k x$ 就得到 $g_p(x) = u_p(p^k x)$。表中最后一行就是把 $\varphi_p(x)$ 的 $x$ 换成 $p^k x$ 得到的。

#### 4. 手推 $h(p^e)$ 的通用 4 步

1. 把 $f_p(x)$ 拆成若干等比级数相加减，化成分式（**注意单独检查 $e = 0$ 处 $f(1) = 1$，别误把 $e \ge 1$ 的公式代到 $e = 0$**）；
2. 写出 $g_p(x)$ 的分式（优先利用已有卷积关系直接做除法，比展开求和更快）；
3. 计算 $h_p(x) = \dfrac{f_p(x)}{g_p(x)}$，化简成“分子是关于 $x$ 的低次多项式、分母是 $(1 - cx)^m$”的形式；
4. 用上面的公式展开分母，和分子各项相乘，读出 $x^e$ 的系数即为 $h(p^e)$。

下面的例题 1 会按这 4 步完整演示一遍。

---

## 6. 如何计算 $G(\lfloor n/d \rfloor)$ 与总时间复杂度

枚举完所有 PN 的框架本身是 $O(\sqrt{n})$ 的，最终总时间复杂度取决于**怎么求 $G(\lfloor n/d \rfloor)$**。常见有三种情况：

### 情况 1：$G(m)$ 有 $O(1)$ 闭式公式

例如 $g(x) = 1$（$G(m) = m$）、$g(x) = x$（$G(m) = \frac{m(m+1)}{2}$）或 $g(x) = x^k$。

每次到达一个 PN $d$，直接 $O(1)$ 累加 $h(d) G(\lfloor n/d \rfloor)$。
- **总时间复杂度**：$O(\sqrt{n})$。

### 情况 2：$G(m)$ 需要用杜教筛求（最常见）

例如 $g(x) = \varphi(x)$ 或 $g(x) = x\varphi(x)$。

**初学者最容易担心的问题**：DFS 会遍历 $O(\sqrt{n})$ 个 PN，每个 PN 都要调用一次杜教筛求 $G(\lfloor n/d \rfloor)$，复杂度会不会退化成 $O(\sqrt{n} \cdot n^{2/3})$？

**答案是不会，总复杂度依然是 $O(n^{2/3})$！** 原因如下：

1. 杜教筛配合线性筛预处理前 $B = n^{2/3}$ 项，并对所有 $m > B$ 的状态做记忆化。
2. 所有形如 $m = \lfloor n/d \rfloor$（$m > B$）的查询值，本质上全都是集合 $\left\{ \lfloor n/k \rfloor \;\middle|\; 1 \le k \le n/B \right\}$ 中的元素——**这和单次调用杜教筛求 $G(n)$ 时所要访问的状态集合完全一致**。
3. 因为做了记忆化，每个 $> B$ 的状态 $\lfloor n/k \rfloor$ 至多被完整计算一次（其余查询全部 $O(1)$ 命中缓存）。把所有 $> B$ 的状态都算一遍的总开销为：
   $$\sum_{k=1}^{n/B} O\!\left(\sqrt{\frac{n}{k}}\right) = O\!\left(\sqrt{n} \cdot \sqrt{\frac{n}{B}}\right) = O\!\left(\frac{n}{\sqrt{B}}\right)$$
4. 加上预处理 $O(B)$，取 $B = n^{2/3}$ 时，杜教筛部分总复杂度为 **$O(n^{2/3})$**。再加上搜索 PN 的 $O(\sqrt{n})$，整体仍然是 **$O(n^{2/3})$**。

### 情况 3：单次求 $G(m)$ 需要 $O(\sqrt{m})$（且无法跨询问复用）

比如每次算 $G(m)$ 都要单独跑一次 $O(\sqrt{m})$ 的数论分块。这时总耗时为：

$$\sum_{\substack{d \le n \\ d \in \text{PN}}} O\!\left(\sqrt{\frac{n}{d}}\right) = O\!\left(\sqrt{n} \sum_{\substack{d \le n \\ d \in \text{PN}}} \frac{1}{\sqrt{d}}\right)$$

再利用 $d = a^2 b^3$ 放缩：

$$\sum_{\substack{d \le n \\ d \in \text{PN}}} \frac{1}{\sqrt{d}} \le \sum_{a \le \sqrt{n}} \sum_{b \le n^{1/3}} \frac{1}{a b^{3/2}} = \left(\sum_{a \le \sqrt{n}} \frac{1}{a}\right) \left(\sum_{b \le n^{1/3}} \frac{1}{b^{3/2}}\right) = O(\log n) \cdot O(1) = O(\log n)$$

因此总时间复杂度是 **$O(\sqrt{n} \log n)$**，依然非常优秀。

---

## 7. 经典例题精讲

### 例题 1：洛谷 P5325【模板】Min_25 筛

**题意**：定义积性函数 $f(x)$ 满足 $f(p^k) = p^k(p^k - 1)$（$p$ 为质数，$k \ge 1$），求
$$\sum_{i=1}^{n} f(i) \bmod (10^9 + 7)$$
数据范围：$1 \le n \le 10^{10}$。

#### 推导步骤

1. **看质数处取值**：
   $$f(p) = p(p - 1)$$

2. **构造辅助积性函数 $g$**：
   我们需要一个好求前缀和的积性函数 $g$，满足 $g(p) = p(p - 1)$。
   我们知道 $\text{id}(p) = p$，$\varphi(p) = p - 1$，两个积性函数的点乘仍是积性函数，因此令：
   $$g(x) = x\varphi(x)$$
   验证：$g(p) = p\varphi(p) = p(p - 1) = f(p)$，完全匹配！

3. **用杜教筛求 $G(n) = \sum_{i=1}^{n} i\varphi(i)$**：
   将 $g$ 卷上 $\text{id}(x) = x$：
   $$(g * \text{id})(n) = \sum_{d \mid n} d\varphi(d) \cdot \frac{n}{d} = n \sum_{d \mid n} \varphi(d) = n^2$$
   套杜教筛公式（注意 $\text{id}(1) = 1$）：
   $$G(n) = \sum_{i=1}^{n} i^2 - \sum_{d=2}^{n} d \cdot G\left(\left\lfloor \frac{n}{d} \right\rfloor\right) = \frac{n(n+1)(2n+1)}{6} - \sum_{d=2}^{n} d \cdot G\left(\left\lfloor \frac{n}{d} \right\rfloor\right)$$
   线性筛预处理前 $B = 5 \times 10^6 \approx n^{2/3}$ 项的 $G(m)$，更大时数论分块 + 记忆化即可 $O(n^{2/3})$ 求解。

4. **求 $h(p^e)$**：
   直接使用**普通递推**（最省心，不需要推导闭式）：
   已知 $f(p^e) = p^e(p^e - 1)$，$g(p^i) = p^i \varphi(p^i) = p^{2i-1}(p - 1)$（$i \ge 1$），于是
   $$h(p^e) = f(p^e) - \sum_{i=1}^{e} g(p^i)\, h(p^{e-i})$$
   其中 $g(p^1) = p(p - 1)$，每一步递推只需乘以 $p^2$ 即可得到下一项 $g(p^{i+1}) = g(p^i) \cdot p^2$。

   > **附：用贝尔级数手推 $h(p^e)$ 闭式（完整步骤演示）**
   >
   > 按照第 5 节的 4 步来推本题的 $h(p^e)$：
   >
   > 1. **写出 $f_p(x)$**：
   >    注意 $e = 0$ 时 $f(1) = 1$（不能把 $e \ge 1$ 的式子 $p^e(p^e - 1)$ 代进 $e = 0$，否则会错算成 $0$），$e \ge 1$ 时 $f(p^e) = p^{2e} - p^e$：
   >    $$f_p(x) = 1 + \sum_{e=1}^{\infty} (p^{2e} - p^e) x^e = 1 + \sum_{e=1}^{\infty} (p^2 x)^e - \sum_{e=1}^{\infty} (px)^e$$
   >    用等比级数 $\sum_{e=1}^{\infty} r^e = \dfrac{r}{1 - r}$ 化简，并把前两项合并（$1 + \dfrac{p^2 x}{1 - p^2 x} = \dfrac{1}{1 - p^2 x}$）：
   >    $$f_p(x) = 1 + \frac{p^2 x}{1 - p^2 x} - \frac{px}{1 - px} = \frac{1}{1 - p^2 x} - \frac{px}{1 - px}$$
   >
   > 2. **写出 $g_p(x)$**：
   >    前面做杜教筛时已经得到 $g * \text{id} = \text{id}_2$，两边直接取贝尔级数：
   >    $$g_p(x) \cdot \frac{1}{1 - px} = \frac{1}{1 - p^2 x} \implies g_p(x) = \frac{1 - px}{1 - p^2 x}$$
   >    （也可以直接用点乘技巧：把 $\varphi_p(x) = \dfrac{1 - x}{1 - px}$ 中的 $x$ 换成 $px$，得到同样的结果。）
   >
   > 3. **相除并化简 $h_p(x) = \dfrac{f_p(x)}{g_p(x)}$**：
   >    $$h_p(x) = \left(\frac{1}{1 - p^2 x} - \frac{px}{1 - px}\right) \cdot \frac{1 - p^2 x}{1 - px} = \frac{1}{1 - px} - \frac{px(1 - p^2 x)}{(1 - px)^2}$$
   >    通分到公分母 $(1 - px)^2$（第一项分子分母同乘 $1 - px$）：
   >    $$h_p(x) = \frac{(1 - px) - px(1 - p^2 x)}{(1 - px)^2} = \frac{1 - 2px + p^3 x^2}{(1 - px)^2}$$
   >
   > 4. **展开分母，直接读出 $x^e$ 的系数**：
   >    记 $A(x) = \dfrac{1}{(1 - px)^2} = \sum_{k=0}^{\infty} (k + 1) p^k x^k$，即 $A(x)$ 中 $x^k$ 的系数为 $(k + 1) p^k$。
   >    现在 $h_p(x) = (1 - 2px + p^3 x^2) \cdot A(x)$。对 $e \ge 2$，要凑出 $x^e$，分子的三项分别配 $A(x)$ 中的 $x^e, x^{e-1}, x^{e-2}$：
   >    - 常数项 $1$ 配 $[x^e]A(x)$：贡献 $1 \cdot (e + 1) p^e$；
   >    - 一次项 $-2px$ 配 $[x^{e-1}]A(x)$：贡献 $-2p \cdot e p^{e-1} = -2e p^e$；
   >    - 二次项 $+p^3 x^2$ 配 $[x^{e-2}]A(x)$：贡献 $p^3 \cdot (e - 1) p^{e-2} = (e - 1) p^{e+1}$。
   >
   >    三项相加合并同类项：
   >    $$h(p^e) = (e + 1)p^e - 2ep^e + (e - 1)p^{e+1} = (1 - e)p^e + (e - 1)p^{e+1} = (e - 1)p^e(p - 1)$$
   >
   >    **小值验算**：$e = 1$ 时只涉及分子前两项，$(1+1)p - 2p \cdot 1 = 0$（确实 $h(p) = 0$）；$e = 2$ 时公式得 $p^2(p - 1)$，与定义 $f(p^2) - g(p^2) = p^2(p^2 - 1) - p^3(p - 1) = p^2(p - 1)$ 完全一致。实际做题用普通递推已经足够快，手推闭式可在式子很规整时进一步简化代码。

#### 完整代码（C++17，普通递推 + 块筛/杜教筛模板 `BS` / `du_s`）

> 复用 `xcpcwork/snippets/block-sieve/code.hpp` 中的 `BS` 与 `du_s`（按取模需求补上 `% MOD` 和乘逆元）。
> 因为 `du_s` 一次性算出了 $G$ 在所有整除分块点 $\lfloor N / k \rfloor$ 处的前缀和，PN 筛的 `dfs` 中直接 $O(1)$ 调用 `G(N / d)` 即可，无需再手写递归记忆化。

```cpp
#include <algorithm>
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

int qpow(int a, int b) {
    int r = 1;
    a %= MOD;
    while (b > 0) {
        if (b & 1) r = r * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return r;
}

inline int isqrt(int x) {
    if (x <= 0) return 0;
    int s = sqrtl(x);
    while (s + 1 <= x / (s + 1)) s++;
    while (s > 0 && s > x / s) s--;
    return s;
}

// 块筛（取模版）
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
    int get(int x) const {
        int res = sm[x] - sm[x - 1];
        return res < 0 ? res + MOD : res;
    }
};

// 杜教筛：已知 H = f * g 的块筛、G 的块筛（g(1) != 0）、
// 线性筛预处理的 F(1..B) 前缀和 F_pre[0..B]（需 B >= isqrt(n)），反求 F 的块筛
BS du_s(const BS &H, const BS &G, const vector<int> &F_pre) {
    int n = H.n, s = H.s;
    if (n == 0) return BS(0);
    int B = (int)F_pre.size() - 1;
    BS F(n);
    fu(i, 1, s) F.sm[i] = F_pre[i];
    auto get_F = [&](int x) -> int {
        return x <= B ? F_pre[x] : F.lr[n / x];
    };
    int invG1 = qpow(G.get(1), MOD - 2);
    fd(k, s, 1) {
        int m = n / k;
        if (m <= B) {
            F.lr[k] = F_pre[m];
            continue;
        }
        int a = isqrt(m);
        int s1 = 0, s2 = 0;
        fu(i, 1, a) {
            int fi = F_pre[i] - F_pre[i - 1];
            if (fi < 0) fi += MOD;
            s1 = (s1 + fi * G(m / i)) % MOD;
        }
        fu(i, 2, a) {
            s2 = (s2 + G.get(i) * get_F(m / i)) % MOD;
        }
        int cur = (H(m) - s1 - s2 + F_pre[a] * G(a)) % MOD;
        if (cur < 0) cur += MOD;
        F.lr[k] = cur * invG1 % MOD;
    }
    return F;
}

inline int sum1(int n) {
    n %= MOD;
    return n * (n + 1) % MOD * INV2 % MOD;
}

inline int sum2(int n) {
    n %= MOD;
    return n * (n + 1) % MOD * (2 * n + 1) % MOD * INV6 % MOD;
}

int N, pcnt, ans;
vector<int> pri;
vector<vector<int>> h_val;
BS G;

// 普通递推 + 记忆化计算 h(p^e) = f(p^e) - sum_{i=1}^e g(p^i) * h(p^{e-i})
int getH(int pid, int e) {
    if (e == 0) return 1;
    if ((int)h_val[pid].size() <= e) h_val[pid].resize(e + 1, -1);
    if (h_val[pid][e] != -1) return h_val[pid][e];

    int p = pri[pid] % MOD;
    int p2 = p * p % MOD;
    int pe = qpow(p, e);
    int res = pe * (pe - 1 + MOD) % MOD; // f(p^e) = p^e(p^e - 1)
    int gpi = p * (p - 1 + MOD) % MOD;   // g(p^1) = p(p - 1)
    fu(i, 1, e) {
        res = (res - gpi * getH(pid, e - i)) % MOD;
        gpi = gpi * p2 % MOD;            // g(p^{i+1}) = g(p^i) * p^2
    }
    if (res < 0) res += MOD;
    return h_val[pid][e] = res;
}

// DFS 枚举所有 <= N 的 PN，同时维护对应的 h(d)
void dfs(int idx, int d, int hd) {
    ans = (ans + hd * G(N / d)) % MOD;
    fu(i, idx, pcnt - 1) {
        int p = pri[i];
        if (p > N / d / p) break; // 等价于 d * p * p > N，防止溢出
        int pe = p * p;
        for (int e = 2; ; ++e) {
            int hpe = getH(i, e);
            if (hpe) dfs(i + 1, d * pe, hd * hpe % MOD);
            if (pe > N / d / p) break; // 下一步 d * pe * p > N
            pe *= p;
        }
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N;
    int B = min(N, 5'000'000LL); // 约 N^(2/3)，且保证 B >= isqrt(N)

    // 1. 线性筛预处理 phi 和 G_pre(1..B)
    vector<bool> vis(B + 1, false);
    vector<int> phi(B + 1, 0), G_pre(B + 1, 0);
    phi[1] = 1;
    fu(i, 2, B) {
        if (!vis[i]) pri.push_back(i), phi[i] = i - 1;
        for (int p : pri) {
            if (p * i > B) break;
            vis[p * i] = true;
            if (i % p == 0) {
                phi[p * i] = phi[i] * p;
                break;
            }
            phi[p * i] = phi[p] * phi[i];
        }
    }
    fu(i, 1, B) G_pre[i] = (G_pre[i - 1] + (i % MOD) * (phi[i] % MOD)) % MOD;

    // 2. 用杜教筛模板一次性求出 G 的块筛（g * id = id_2）
    BS H_bs = BS::pref(N, sum2);
    BS U_bs = BS::pref(N, sum1);
    G = du_s(H_bs, U_bs, G_pre);

    // 3. 只保留 <= sqrt(N) 的质数，DFS 搜所有 PN 累加贡献
    pcnt = (int)(upper_bound(pri.begin(), pri.end(), isqrt(N)) - pri.begin());
    h_val.assign(pcnt, {});
    ans = 0;
    dfs(0, 1, 1);
    cout << ans << '\n';
    return 0;
}
```

---

### 例题 2：LOJ #6053 简单的函数（处理“个别质数不匹配”与通用递推）

**题意**：定义积性函数 $f(x)$ 满足 $f(1) = 1$，$f(p^c) = p \oplus c$（按位异或），求
$$\sum_{i=1}^{n} f(i) \bmod (10^9 + 7)$$
数据范围：$1 \le n \le 10^{10}$。

#### 难点与处理技巧

看 $f$ 在质数处的取值：
- 当 $p$ 是**奇质数**时，$p$ 二进制最低位为 $1$，所以 $f(p) = p \oplus 1 = p - 1 = \varphi(p)$。
- 当 $p = 2$ 时，$f(2) = 2 \oplus 1 = 3$，但 $\varphi(2) = 1 \neq 3$。

这在实战中很常见：**绝大多数质数都匹配，只有极少数质数（这里是 $p = 2$）例外**。

处理起来非常简单——**直接取 $g(x) = \varphi(x)$，不需要强求 $h(2) = 0$！**

看看会发生什么：
- 对所有奇质数 $p > 2$，仍然有 $h(p) = f(p) - g(p) = 0$；
- 只在 $p = 2$ 时，$h(2) = f(2) - g(2) = 3 - 1 = 2 \neq 0$。

那么哪些 $d$ 可能满足 $h(d) \neq 0$？
就是“所有奇质因子指数都 $\ge 2$，而质因子 $2$ 的指数任意（$\ge 0$）”的数——它们要么是 PN，要么是 $2 \times \text{PN}$。

这种数的总个数至多是原来 PN 个数的 $2$ 倍，**依然是 $O(\sqrt{n})$ 个**！

代码上只需改动一行：DFS 枚举到 $p = 2$ 时指数从 $e = 1$ 开始，其余奇质数依然从 $e = 2$ 开始。同时由于 $f(p^c) = p \oplus c$ 含异或运算没有好看的闭式，直接采用**方法一的递推 + 记忆化**求 $h(p^e)$ 即可。

> 补充：另一种等价思路是手动修正 $g$ 在 $2$ 的幂处的取值（把含因子 $2$ 的项放大 $3$ 倍），使 $g(2) = 3$，此时 $G(n) = \Phi(n) + 2 G(\lfloor n/2 \rfloor)$。不过直接放宽 $p = 2$ 的搜索下界更通用，也更不容易推错。

#### 核心代码（C++17，复用同上 `BS` / `du_s` 模板）

> `qpow`、`isqrt`、`BS`、`du_s` 与例题 1 完全相同，下面只列出与本题相关的部分：

```cpp
inline int sum1(int n) {
    n %= MOD;
    return n * (n + 1) % MOD * INV2 % MOD;
}

int N, pcnt, ans;
vector<int> pri;
vector<vector<int>> h_val;
BS G;

// 普通递推 + 记忆化计算 h(p^e)
int getH(int pid, int e) {
    if (e == 0) return 1;
    if ((int)h_val[pid].size() <= e) h_val[pid].resize(e + 1, -1);
    if (h_val[pid][e] != -1) return h_val[pid][e];

    int p = pri[pid];
    int res = (p ^ e) % MOD;       // f(p^e) = p xor e
    int gpi = (p - 1) % MOD;       // g(p^1) = phi(p) = p - 1
    fu(i, 1, e) {
        res = (res - gpi * getH(pid, e - i)) % MOD;
        gpi = gpi * (p % MOD) % MOD; // g(p^{i+1}) = g(p^i) * p
    }
    if (res < 0) res += MOD;
    return h_val[pid][e] = res;
}

void dfs(int idx, int d, int hd) {
    ans = (ans + hd * G(N / d)) % MOD;
    fu(i, idx, pcnt - 1) {
        int p = pri[i];
        int min_e = (p == 2 ? 1 : 2); // 仅 p = 2 允许指数为 1
        if (min_e == 1) {
            if (p > N / d) break;
        } else {
            if (p > N / d / p) break;
        }
        int pe = (min_e == 1 ? p : p * p);
        for (int e = min_e; ; ++e) {
            int hpe = getH(i, e);
            if (hpe) dfs(i + 1, d * pe, hd * hpe % MOD);
            if (pe > N / d / p) break;
            pe *= p;
        }
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N;
    int B = min(N, 5'000'000LL);

    // 1. 线性筛预处理 phi 和 G_pre(1..B)
    vector<bool> vis(B + 1, false);
    vector<int> phi(B + 1, 0), G_pre(B + 1, 0);
    phi[1] = 1;
    fu(i, 2, B) {
        if (!vis[i]) pri.push_back(i), phi[i] = i - 1;
        for (int p : pri) {
            if (p * i > B) break;
            vis[p * i] = true;
            if (i % p == 0) {
                phi[p * i] = phi[i] * p;
                break;
            }
            phi[p * i] = phi[p] * phi[i];
        }
    }
    fu(i, 1, B) G_pre[i] = (G_pre[i - 1] + phi[i]) % MOD;

    // 2. 用杜教筛模板求出 phi 的块筛（phi * 1 = id）
    BS H_bs = BS::pref(N, sum1);
    BS U_bs = BS::pref(N, [](int m) { return m % MOD; });
    G = du_s(H_bs, U_bs, G_pre);

    // 3. 质数上界取 max(isqrt(N), 2)，确保 N = 2, 3 时 p = 2 也能进入搜索
    pcnt = (int)(upper_bound(pri.begin(), pri.end(), max(isqrt(N), 2LL)) - pri.begin());
    h_val.assign(pcnt, {});
    ans = 0;
    dfs(0, 1, 1);
    cout << ans << '\n';
    return 0;
}
```

---

## 8. 实现细节与常见坑点

1. **防止 `long long` 溢出**：
   在 DFS 中，千万不要直接写 `d * p * p <= N` 或 `pe * p <= N`，因为 $d \cdot p^2$ 可能达到 $10^{15}$ 甚至溢出 `long long`（$9.2 \times 10^{18}$）。正确写法是用除法判断：`p > N / d / p` 以及 `pe > N / d / p`。
2. **使用块筛/杜教筛模板 `BS` / `du_s` 的注意点**：
   - `du_s` 会直接算出 $G$ 在所有整除分块点 $\lfloor N / k \rfloor$ 处的值，PN 筛的 `dfs` 中直接 `G(N / d)` 即可 $O(1)$ 查询，不需要 `unordered_map` 或额外记忆化。
   - 预处理上界 $B$ 须满足 $B \ge \lfloor \sqrt{N} \rfloor$（取 $B = \min(N, 5 \times 10^6)$ 对 $N \le 10^{12}$ 均满足）；在取模场景下，注意 `BS::get` 和 `du_s` 的中间乘加都要取模，并将 `/ G1` 改为乘 `G1` 的逆元。
3. **取模别漏掉 `n %= MOD`**：
   当 $n \le 10^{10}$ 时，在算 $\frac{n(n+1)}{2}$ 或 $\frac{n(n+1)(2n+1)}{6}$ 之前必须先 `n %= MOD`，否则 `n * (n + 1)` 直接溢出 `long long`。
4. **剪枝**：
   如果算出来 $h(p^e) = 0$，直接跳过不要往下递归（因为后面的乘积全是 $0$）。
5. **如何选好辅助函数 $g$**：
   通常先看 $f(p)$ 是关于 $p$ 的什么多项式，然后用常见积性函数拼出来：
   - $f(p) = 1 \implies g = 1$（或 $\mu^2$ 等）
   - $f(p) = p \implies g = \text{id}$
   - $f(p) = p - 1 \implies g = \varphi$
   - $f(p) = p^k \implies g = \text{id}_k$
   - $f(p) = p^k(p - 1) \implies g = \text{id}_k \cdot \varphi$
   - $f(p) = k$（常数）$\implies g = d_k$（$k$ 元除数函数，即 $k$ 个 $1$ 的狄利克雷卷积，满足 $d_k(p) = k$）
   - 若出现常数倍或线性组合（如 $f(p) = 2p - 1$），可以考虑把多个容易求前缀和的积性函数做狄利克雷卷积来凑（例如 $(1 * \varphi)(p) = 1 + (p - 1) = p$，$(\text{id} * \varphi)(p) = 2p - 1$）。

---

## 9. PN 筛、杜教筛、Min_25 筛对比

| 筛法 | 核心要求 | 常见时间复杂度 | 特点与适用场景 |
| :--- | :--- | :--- | :--- |
| **杜教筛** | 能构造 $u$ 使得 $u$ 和 $f * u$ 都易求前缀和 | $O(n^{2/3})$ | 代码最短、常数极小；但依赖直接构造卷积，适用范围相对窄 |
| **PN 筛** | 能构造易求前缀和的积性函数 $g$，使 $g(p) = f(p)$（允许有限个质数例外） | $O(\sqrt{n})$ 或 $O(n^{2/3})$ | 只需匹配质数处取值，比杜教筛灵活得多；代码较短、常数小；可求所有 $\lfloor n/k \rfloor$ 处前缀和较麻烦（需对每个位置重跑或离线） |
| **Min_25 筛** | $f(p)$ 是关于 $p$ 的低次多项式，且 $f(p^e)$ 可快速计算 | $O\!\left(\dfrac{n^{3/4}}{\log n}\right)$ | 几乎不需要动脑构造函数 $g$，通用性最强；但代码和推导稍长，常数通常略大于 $O(n^{2/3})$ 的 PN 筛 |

**实战选型建议**：
- 一眼能配出杜教筛 $\to$ 直接**杜教筛**；
- 配不出杜教筛，但 $f(p)$ 很容易用常见积性函数凑出 $g(p) = f(p)$（且只需单点求 $F(n)$）$\to$ 优先 **PN 筛**（好写且跑得快）；
- 连 $g$ 都不好凑，或者 $f(p)$ 是分段的/高次多项式且需要顺带用到所有 $\lfloor n/k \rfloor$ 处的质数前缀和 $\to$ 上 **Min_25 筛**。
