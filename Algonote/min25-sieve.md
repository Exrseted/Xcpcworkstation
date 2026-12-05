# Min_25 筛：直观版笔记

> 前置：你已经会 **整除分块**、**杜教筛**、**PN 筛**。
> 参考：[OI Wiki · Min_25 筛](https://oiwiki.com/math/number-theory/min-25/)（CC BY-SA 4.0）。
> 配套代码（已和暴力对拍验证）：
> - [min25_prime_count.cpp](min25/min25_prime_count.cpp)：只用第一部分求 $\pi(n)$，最小可运行例子
> - [min25_p5325.cpp](min25/min25_p5325.cpp)：完整模板（Luogu P5325），$n=10^{10}$ 约 0.2 s

---

## 0. 一句话版本

> **合数一定有一个 $\le\sqrt n$ 的最小质因子；质数部分的和用"模拟埃氏筛"一次性算出来，合数部分就枚举最小质因子 DFS 下去。**

要求 $\sum_{i=1}^n f(i)$，$f$ 积性，$n\sim 10^{10}$。把 $2..n$ 分成两类：

$$
\sum_{i=1}^{n} f(i)=1+\underbrace{\sum_{p\le n} f(p)}_{\text{第一部分：质数}}+\underbrace{\sum_{\substack{i\le n\\ i\text{ 合数}}} f(i)}_{\text{第二部分：合数}}
$$

- **第一部分**：$n$ 以内质数的 $f$ 之和。质数是"没法拆"的，只能靠筛 → 用 **模拟埃氏筛**，只在 $O(\sqrt n)$ 个关键点 $\lfloor n/i\rfloor$ 上做。
- **第二部分**：合数 $i=p^e\cdot m$（$p$ 是最小质因子），$p\le\sqrt n$ → **枚举最小质因子和次数，递归**，递归到底时又用到第一部分的质数表。

---

## 1. 和杜教筛 / PN 筛对比：什么时候用 Min_25

| | 杜教筛 | PN 筛 | **Min_25 筛** |
|---|---|---|---|
| 需要什么 | 找到 $g$ 使 $g$、$f*g$ 前缀和都好求 | 找到 $g$ 使 $g(p)=f(p)$ 且 $g$ 前缀和好求 | **$f(p)$ 是关于 $p$ 的低次多项式**，$f(p^e)$ 能快速算 |
| 复杂度 | $O(n^{2/3})$ | $O(\sqrt n)\times$ 求 $g$ 前缀和 | $O\!\left(\frac{n^{3/4}}{\log n}\right)$ |
| 构造难度 | 要"凑卷积" | 要"凑 $g$" | **基本不用凑**，几乎是填空 |
| 典型 $n$ | $10^{10}\sim10^{11}$ | $10^{10}\sim10^{13}$ | $10^{10}\sim10^{11}$ |

> [!TIP]
> 看到 "积性函数 + $f(p^k)$ 给了个奇怪的式子 + $n\le 10^{10}$"，而卷积凑不出来时，第一反应就是 Min_25。
> 例如 $f(p^k)=p\oplus k$（LOJ 6053）、$f(p^k)=p^k(p^k-1)$（P5325）、$\sum\sigma_0(i^3)$（SPOJ DIVCNT3）。

**和 PN 筛的联系（帮你快速建立直觉）**：

- PN 筛：构造 $g$ 让 $g(p)=f(p)$，"在质数上一致"即可，剩下的修正只发生在 powerful number 上。
- Min_25 第一部分 **也是同一个思想**：我们只关心 $f$ 在质数处的值，于是把 $f(p)$ 拆成若干单项式 $p^s$，**假装**整个函数是完全积性的 $h(i)=i^s$，用筛法把 $h$ 在质数处的和"抠"出来。合数处 $h$ 和 $f$ 不一样也无所谓，反正会被筛掉。

---

## 2. 记号

- $p_1=2,p_2=3,\dots$ 为第 $j$ 个质数；约定 $p_0=1$。
- $\operatorname{lpf}(i)$：$i$ 的最小质因子。
- **关键点集合** $W=\{\lfloor n/i\rfloor : 1\le i\le n\}$，大小约 $2\sqrt n$（和杜教筛一样）。
- 一个熟悉的事实：$\lfloor\lfloor n/a\rfloor/b\rfloor=\lfloor n/(ab)\rfloor$，所以**关键点除以任何数还是关键点**。整个算法只碰关键点。

---

## 3. 第一部分：模拟埃氏筛，求 $\sum_{p\le v} p^s$（对所有 $v\in W$）

### 3.1 先回忆埃氏筛

对 $2..13$ 做埃氏筛：

```text
初始      : 2 3 4 5 6 7 8 9 10 11 12 13        (12 个)
筛 p=2 后 : 2 3   5   7   9    11    13        (删掉 4 6 8 10 12)
筛 p=3 后 : 2 3   5   7        11    13        (删掉 9)
p=5: 25 > 13，停。剩下的全是质数，pi(13) = 6
```

两个关键观察：

1. **第 $j$ 轮删掉的数 = 最小质因子恰好是 $p_j$ 的合数**。
2. **筛到 $p_j^2>v$ 就可以停**：最小质因子为 $p_j$ 的最小合数是 $p_j^2$。所以只需要 $\le\sqrt n$ 的质数。

### 3.2 定义 DP 状态

取一个**完全积性**函数 $h(i)=i^s$（$s=0$ 就是计数）。定义

$$
G(v,j)=\sum_{i=2}^{v} h(i)\cdot\big[\ i\text{ 是质数 或 }\operatorname{lpf}(i)>p_j\ \big]
$$

人话：**埃氏筛跑完前 $j$ 轮后，$2..v$ 中幸存者的 $h$ 值之和**。

- 初值：$G(v,0)=\sum_{i=2}^v i^s$（一个都没删），有公式直接算。
- 终值：当 $p_j^2>v$ 时幸存者全是质数，$G(v,j)=\sum_{p\le v}p^s$，这就是我们要的。

### 3.3 转移：第 $j$ 轮删掉了谁？

删掉的是 $2..v$ 中最小质因子恰为 $p_j$ 的合数，它们都长成 $p_j\cdot m$：

- $m\in[2,\ \lfloor v/p_j\rfloor]$，且 $\operatorname{lpf}(m)\ge p_j$。

而 $G(\lfloor v/p_j\rfloor,\,j-1)$ 统计的是 $[2,\lfloor v/p_j\rfloor]$ 中"质数 或 $\operatorname{lpf}>p_{j-1}$"的数，比我们想要的 **多了比 $p_j$ 小的那些质数** $p_1,\dots,p_{j-1}$，减掉即可：

$$
\boxed{\,G(v,j)=G(v,j-1)-h(p_j)\Big(G\big(\lfloor v/p_j\rfloor,\,j-1\big)-\underbrace{G(p_{j-1},j-1)}_{=\sum_{i<j}h(p_i)}\Big)\quad(p_j^2\le v)\,}
$$

$p_j^2>v$ 时 $G(v,j)=G(v,j-1)$ 不变。

> [!IMPORTANT]
> **为什么必须完全积性？** 因为要把 $\sum h(p_j m)$ 提成 $h(p_j)\sum h(m)$，而 $m$ 可能还含有 $p_j$（比如 $m=p_j$ 时 $p_j m=p_j^2$）。只有完全积性才能无脑提。
> 这就是为什么要把 $f(p)$ 拆成 $\sum a_s p^s$：每个 $p^s$ 单独筛一次，最后线性组合。

**$G(p_{j-1},j-1)$ 为什么就是前 $j-1$ 个质数的和？** $\le p_{j-1}$ 的合数最小质因子都 $<p_{j-1}$，早被筛光了，剩下的正好是 $p_1..p_{j-1}$。所以用线性筛预处理 $\le\sqrt n$ 的质数的前缀和 `sp[j-1]` 即可。

### 3.4 手算一遍：$n=13$，求 $\pi(v)$（$s=0$）

关键点 $W=\{13,6,4,3,2,1\}$，初值 $G(v,0)=v-1$：

| $v$ | 13 | 6 | 4 | 3 | 2 | 1 |
|---|---|---|---|---|---|---|
| 初值 $v-1$ | 12 | 5 | 3 | 2 | 1 | 0 |
| 筛 $p=2$（$v\ge4$ 才变） | $12-(G(6)-0)=7$ | $5-(G(3)-0)=3$ | $3-(G(2)-0)=2$ | 2 | 1 | 0 |
| 筛 $p=3$（$v\ge9$ 才变） | $7-(G(4)-G(2))=7-(2-1)=6$ | 3 | 2 | 2 | 1 | 0 |
| **结果 = $\pi(v)$** | **6** | **3** | **2** | **2** | **1** | **0** |

对照 3.1 的图：

- 筛 $p=2$、$v=13$ 时减掉 $G(6)-G(1)=5$：就是 $m\in\{2,3,4,5,6\}$ → 删 $\{4,6,8,10,12\}$。✓
- 筛 $p=3$、$v=13$ 时：$[2,4]$ 的幸存者是 $\{2,3\}$，但 $m=2$ 给出的 $6$ **上一轮已经删过了**（这就是要减 $G(p_{j-1})$ 的原因），所以只删 $m=3$ → $\{9\}$。✓

### 3.5 实现要点

```cpp
// w[] 是所有关键点，按从大到小存；g[k] 对应 w[k]
for (int j = 1; j <= cnt; j++) {               // 枚举质数 p_j <= sqrt(n)
    ll p = pr[j];
    for (int k = 0; k < (int)w.size() && p * p <= w[k]; k++) {
        int t = getid(w[k] / p);               // w[k]/p 更小 => 下标更大 => 本轮还没更新，仍是旧值
        g[k] -= h(p) * (g[t] - sp[j - 1]);
    }
}
```

- **滚动数组**：$w$ 从大到小枚举，$w[k]/p$ 下标更大、本轮还没被改，正好是 $G(\cdot,j-1)$。这和 01 背包倒序枚举是同一个道理。
- **下标映射**（同杜教筛）：$v\le\sqrt n$ 存 `id1[v]`，否则存 `id2[n/v]`。
- 复杂度 $O\!\left(\frac{n^{3/4}}{\log n}\right)$：$n=10^{11}$ 求 $\pi(n)$ 约 0.2 s，见 [min25_prime_count.cpp](min25/min25_prime_count.cpp)。

做完这一步，对每个关键点 $v$ 我们都拿到了 $F_{\text{prime}}(v)=\sum_{p\le v}f(p)$（把各单项式的 $g$ 线性组合）。

---

## 4. 第二部分：枚举最小质因子，DFS 求全部和

### 4.1 定义

$$
S(x,j)=\sum_{i=2}^{x} f(i)\cdot\big[\operatorname{lpf}(i)>p_j\big]
$$

人话：**$2..x$ 中所有质因子都比 $p_j$ 大的数的 $f$ 之和**。答案 $=S(n,0)+1$（$+1$ 是 $f(1)$）。

### 4.2 递推：质数一把抓，合数拆最小质因子

$2..x$ 中 $\operatorname{lpf}>p_j$ 的数分两类：

1. **质数** $p\in(p_j,x]$：直接查第一部分的表
   $$F_{\text{prime}}(x)-\sum_{i\le j}f(p_i)$$
2. **合数** $i=p_k^{e}\cdot m$，其中 $p_k$ 是最小质因子（$k>j$，且合数要求 $p_k^2\le x$）：
   - $m=1$：$i=p_k^e$，需要 $e\ge2$（$e=1$ 是质数，已在第 1 类）。
   - $m>1$：$m$ 的质因子都 $>p_k$，$m\le x/p_k^e$ → 正是 $S(\lfloor x/p_k^e\rfloor,\,k)$；积性 + 互质 ⇒ $f(i)=f(p_k^e)f(m)$。

$$
\boxed{\,S(x,j)=\Big(F_{\text{prime}}(x)-\sum_{i\le j}f(p_i)\Big)+\sum_{\substack{k>j\\p_k^2\le x}}\ \sum_{\substack{e\ge1\\p_k^e\le x}} f(p_k^e)\Big(S\big(\lfloor x/p_k^e\rfloor,\,k\big)+[e>1]\Big)\,}
$$

边界：$p_j\ge x$ 时 $S(x,j)=0$。

> [!NOTE]
> 注意这里 $f$ **只需要积性**，不需要完全积性：拆出来的 $p_k^e$ 和 $m$ 一定互质。完全积性只是第一部分的要求。

### 4.3 直观图：每个数是在哪里被数到的（$n=12$）

把 $i$ 按质因子从小到大剥开，最后剩下的**最大那个质因子**一定在某层的"质数部分"被批量统计：

```text
S(12,0)
├─ 质数部分: 2 3 5 7 11
├─ p=2, e=1 : f(2) * S(6,1)
│              └─ 质数部分 (2,6]: 3 5            -> 2·3=6, 2·5=10
├─ p=2, e=2 : f(4) * (S(3,1) + 1)
│              ├─ "+1"                            -> 4
│              └─ 质数部分 (2,3]: 3              -> 4·3=12
├─ p=2, e=3 : f(8) * (S(1,1) + 1)                 -> 8
├─ p=3, e=1 : f(3) * S(4,2)  = 0   ((3,4] 中没有质数)
└─ p=3, e=2 : f(9) * (S(1,2) + 1)                 -> 9
（p=5: 25 > 12，不用枚举）
```

$2..12$ 每个数恰好出现一次：$2,3,5,7,11 \mid 6,10 \mid 4,12 \mid 8 \mid 9$。再加 $f(1)$ 就是答案。

> [!TIP]
> **和 PN 筛的另一个类比**：PN 筛 DFS 枚举 powerful number，剩下部分交给 $g$ 的前缀和；
> Min_25 第二部分 DFS 枚举"去掉最大质因子后的部分"，最大质因子交给质数表 $F_{\text{prime}}$。
> 两者都是"DFS 枚举少量结构 + 查表批量处理大的部分"。

### 4.4 为什么不用记忆化也够快？

- 递归里的 $x$ 一定是关键点（关键点除以数还是关键点），所以 $F_{\text{prime}}(x)$ 能 $O(1)$ 查。
- DFS 的节点数大约等于"$\le n$ 且去掉最大质因子后仍满足 $p_k^2\le x$ 的数"的个数，远小于 $n$。实测 $n=10^{10}$ 只要零点几秒（$n\le10^{13}$ 时可以认为是 $O\!\left(\frac{n^{3/4}}{\log n}\right)$）。
- 直接写递归就行，**不要记忆化**（状态 $(x,j)$ 很多，几乎不重复，记了反而慢）。

### 4.5 实现

```cpp
// S(x, j) = sum f(i)，2 <= i <= x，lpf(i) > p_j
ll S(ll x, int j) {
    if (pr[j] >= x) return 0;                       // pr[0] = 1 作为哨兵
    int k = getid(x);
    ll res = Fprime[k] - spf[j];                    // 质数部分；spf[j] = sum_{i<=j} f(p_i)
    for (int i = j + 1; i <= cnt && pr[i] * pr[i] <= x; i++) {
        ll pe = pr[i];
        for (int e = 1; pe <= x; e++, pe *= pr[i])  // 合数部分：最小质因子 p_i，次数 e
            res += f_pe(pr[i], e, pe) * (S(x / pe, i) + (e > 1));
    }
    return res;                                     // 记得取模
}
// 答案 = S(n, 0) + 1
```

---

## 5. 完整流程（套模板时只改 ★ 的地方）

```mermaid
flowchart LR
    A["线性筛 ≤√n 的质数 + 质数处前缀和 sp"] --> B["整除分块取关键点 w ★ g 初值 = i^s 从 2 加到 v"]
    B --> C["模拟埃氏筛 得到 v 以内质数的 p^s 之和"]
    C --> D["★ 线性组合成 F_prime(v)"]
    D --> E["★ DFS 求 S(n,0) 用到 f(p^e)"]
    E --> F["答案 = S(n,0)+1"]
```

套新题只需回答三个问题：

1. **$f(p)$ 拆成哪些单项式？** 例如 $f(p)=p^2-p$ → 需要 $s=1,2$ 两个 $g$。
2. **每个单项式的初值** $\sum_{i=2}^{v}i^s$：
   - $s=0$：$v-1$
   - $s=1$：$\frac{v(v+1)}2-1$
   - $s=2$：$\frac{v(v+1)(2v+1)}6-1$
3. **$f(p^e)$ 怎么算？**

### 常见函数速查

| 函数 | $f(p)$ | 要筛的 $s$ | $F_{\text{prime}}$ | $f(p^e)$ |
|---|---|---|---|---|
| 质数个数 $\pi$ | 1 | 0 | $g_0$ | —（只用第一部分）|
| 质数和 | $p$ | 1 | $g_1$ | — |
| $\mu$ | $-1$ | 0 | $-g_0$ | $e\ge2$ 时为 0（可直接跳过） |
| $\varphi$ | $p-1$ | 0, 1 | $g_1-g_0$ | $p^e-p^{e-1}$ |
| $\sigma_0$（约数个数） | 2 | 0 | $2g_0$ | $e+1$ |
| $\sigma_1$（约数和） | $p+1$ | 0, 1 | $g_1+g_0$ | $1+p+\dots+p^e$ |
| P5325 | $p^2-p$ | 1, 2 | $g_2-g_1$ | $p^e(p^e-1)$ |
| LOJ 6053 $p\oplus e$ | $p-1$（$p$ 奇），$f(2)=3$ | 0, 1 | $g_1-g_0$，再在 $j=0$ 且 $x\ge2$ 时 $+2$ | $p\oplus e$ |

> [!NOTE]
> LOJ 6053 的技巧值得记住：**$f(p)$ 只在有限个小质数上"不是多项式"时，先按多项式筛，再手动补差**。

---

## 6. 易错点清单

1. **取模前先把 $v$ 模掉**：$v$ 可达 $10^{10}$，$v(v+1)(2v+1)$ 会爆 `long long`。写成 `t = v % MOD` 再算。
2. **第一部分 $w$ 必须从大到小更新**（滚动数组），并在 $p^2>w[k]$ 时 `break`（因为 $w$ 降序，后面都更小）。
3. **$\sqrt n$ 要精确**：`sq = sqrtl(n)` 后再 `while` 调整，否则可能漏掉最后一个质数。
4. **哨兵**：`pr[0]=1`，`sp[0]=0`，这样 $S(x,0)$ 和 $j-1=0$ 的情况不用特判。
5. **别忘 $+1$**（$f(1)$），也别把 $p^1$ 在合数部分重复算（$[e>1]$）。
6. **减法后补 MOD**，单项式系数为负（如 $\varphi$ 的 $-1$）时尤其注意。
7. `pe *= pr[i]` 会不会溢出：$pe\le x\le n$，$pr\le\sqrt n$，乘完 $\le n^{1.5}$，$n=10^{10}$ 时 $10^{15}$ 安全；$n$ 更大时要先判 `pe <= x / pr[i]`。
8. 第一部分只需要 $\le\sqrt n$ 的质数；第二部分循环条件 `i <= cnt && pr[i]*pr[i] <= x` 两个都要写。

---

## 7. 完整模板（Luogu P5325）

$f$ 积性，$f(p^k)=p^k(p^k-1)$，求 $\sum_{i=1}^n f(i)\bmod (10^9+7)$，$n\le10^{10}$。

完整可编译版见 [min25_p5325.cpp](min25/min25_p5325.cpp)（与 $O(n)$ 暴力在 $n\le 3\times10^6$ 的 25 组数据上对拍一致）。核心结构：

```cpp
// 1. 线性筛 <= sq 的质数，sp1[j] = sum p_i，sp2[j] = sum p_i^2
// 2. 整除分块：w[k] = n / l，g1[k] = sum_{i=2}^{w} i，g2[k] = sum_{i=2}^{w} i^2
// 3. 模拟埃氏筛
for (int i = 1; i <= cnt; i++) {
    ll p = pr[i];
    for (int k = 0; k < (int)w.size() && p * p <= w[k]; k++) {
        int t = getid(w[k] / p);
        g1[k] = (g1[k] - p * (g1[t] - sp1[i-1] + MOD) % MOD + MOD) % MOD;
        g2[k] = (g2[k] - p * p % MOD * ((g2[t] - sp2[i-1] + MOD) % MOD) % MOD + MOD) % MOD;
    }
}
// 4. DFS：F_prime(x) = g2 - g1
ll S(ll x, int j) {
    if (pr[j] >= x) return 0;
    int k = getid(x);
    ll res = ((g2[k] - g1[k]) - (sp2[j] - sp1[j])) % MOD;
    for (int i = j + 1; i <= cnt && pr[i] * pr[i] <= x; i++) {
        ll pe = pr[i];
        for (int e = 1; pe <= x; e++, pe *= pr[i]) {
            ll t = pe % MOD, fpe = t * ((t - 1 + MOD) % MOD) % MOD;
            res = (res + fpe * (S(x / pe, i) + (e > 1))) % MOD;
        }
    }
    return (res + MOD) % MOD;
}
// 答案：(S(n, 0) + 1) % MOD
```

---

## 8. 进阶：非递归版本（了解即可）

递归版只能求出 $S(n,0)$ 一个值。如果题目需要**所有关键点** $v$ 处的前缀和 $\sum_{i\le v}f(i)$（比如外面还套了一层整除分块），可以像第一部分一样**从大质数到小质数倒着"反筛"**：

- 初值 $S(v)=F_{\text{prime}}(v)$（只含质数）；
- 按 $p_j$ **从大到小**，对所有 $p_j^2\le v$ 的 $v$（$v$ 也**从大到小**，保证查到的 $S(\lfloor v/p_j^e\rfloor)$ 还没被本轮更新），加上最小质因子为 $p_j$ 的合数贡献：
  $S(v)\mathrel{+}=\sum_{e\ge1,\ p_j^{e+1}\le v} f(p_j^e)\big(S(\lfloor v/p_j^e\rfloor)-\sum_{i\le j}f(p_i)\big)+f(p_j^{e+1})$。

这里 $S(\cdot)$ 在处理 $p_j$ 时表示"$\operatorname{lpf}\ge p_{j+1}$ 的数 + 所有质数"，所以要减掉 $\le p_j$ 的质数。（这个版本已在 P5325 上与递归版对拍一致。）复杂度同为 $O\!\left(\frac{n^{3/4}}{\log n}\right)$，常数稍大，但一次拿到全部 $O(\sqrt n)$ 个值。

---

## 9. 自测题

<details>
<summary>Q1：第一部分为什么要求 h 完全积性，而第二部分 f 只要积性？</summary>

第一部分删除的是 $p_j\cdot m$，$m$ 可能含 $p_j$，要把 $h(p_jm)$ 拆成 $h(p_j)h(m)$ 必须完全积性。第二部分拆的是 $p_k^e\cdot m$，$m$ 的质因子都 $>p_k$，两者互质，积性就够。
</details>

<details>
<summary>Q2：第一部分转移里为什么要减去 G(p_{j-1}, j-1)？</summary>

$G(\lfloor v/p_j\rfloor,j-1)$ 里包含了比 $p_j$ 小的质数 $m$，对应的 $p_j\cdot m$ 最小质因子是 $m<p_j$，在更早的轮次已经被删过，不能再删一次。
</details>

<details>
<summary>Q3：只求 π(n)，需要第二部分吗？</summary>

不需要。第一部分取 $s=0$，$G(n)$ 就是 $\pi(n)$。见 [min25_prime_count.cpp](min25/min25_prime_count.cpp)。
</details>

<details>
<summary>Q4：求 ∑ μ(i)，f(p^e) 的循环怎么优化？</summary>

$e\ge2$ 时 $\mu(p^e)=0$，那一项整体为 0，所以只需 $e=1$：`res += -S(x/p, i)`。
</details>

<details>
<summary>Q5：如果 f(p) 不是多项式（比如 f(p)= p mod 4 的某个函数）怎么办？</summary>

按 $p\bmod 4$ 分类：把"$\le v$ 中 $\equiv1\pmod4$ 的质数个数"和"$\equiv3$ 的质数个数"分别筛出来。技巧是用完全积性函数 $\chi(i)$（$i$ 奇数时 $\chi(i)=(-1)^{(i-1)/2}$，偶数为 0）配合 $s=0$ 的计数，两式相加减即可分离。核心原则不变：**把 $f(p)$ 写成若干完全积性函数在质数处的线性组合**。
</details>

---

## 10. 练习题

| 题目 | 要点 |
|---|---|
| [Luogu P5325【模板】Min_25 筛](https://www.luogu.com.cn/problem/P5325) | 标准模板，$s=1,2$ |
| [LOJ 6053 简单的函数](https://loj.ac/p/6053) | $f(p)$ 在 $p=2$ 处补差 |
| [Luogu P4213【模板】杜教筛](https://www.luogu.com.cn/problem/P4213) | 用 Min_25 求 $\sum\varphi,\sum\mu$ |
| [LOJ 6235 区间素数个数](https://loj.ac/p/6235) | 只用第一部分，$n\le10^{11}$ |
| [LOJ 6202 叶氏筛法](https://loj.ac/p/6202) | 质数和，只用第一部分，注意 `__int128` |
| [SPOJ DIVCNT3](https://www.spoj.com/problems/DIVCNT3/) | $f(p^e)=3e+1$，$f(p)=4$ |
| [UOJ 188 Sanrd](https://uoj.ac/problem/188) | 求次大质因子之和，改造第二部分 DFS |

---

## 11. 一页速记

```text
目标：sum_{i<=n} f(i)，f 积性，f(p) = 多项式，n ~ 1e10

① 线性筛 <= sqrt(n) 的质数，预处理质数处前缀和 sp
② 整除分块拿到 ~2sqrt(n) 个关键点 w（降序），g(v) = sum_{i=2}^{v} i^s
③ 模拟埃氏筛（每个 s 一遍）：
     for p in primes:  for v in w (降序) while p*p <= v:
         g(v) -= p^s * (g(v/p) - sp_{<p})
   => g(v) = sum_{p<=v} p^s，线性组合得 F_prime(v)
④ DFS：S(x,j) = [F_prime(x) - spf_j]
               + sum_{k>j, p_k^2<=x} sum_{e>=1, p_k^e<=x} f(p_k^e) * (S(x/p_k^e, k) + [e>1])
⑤ 答案 = S(n,0) + 1

一句话：质数靠筛（完全积性拆单项式），合数靠拆（枚举最小质因子 DFS）。
```
