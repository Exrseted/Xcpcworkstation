**Legendre 公式（勒让德公式）**

对于正整数 $n$，阶乘 $n!$ 中含有的素数 $p$ 的幂次 $\nu_p(n!)$ 为：

$$\nu_p(n!) = \sum_{i=1}^{\infty} \left\lfloor \frac{n}{p^i} \right\rfloor = \frac{n - S_p(n)}{p - 1}$$

其中 $S_p(n)$ 表示 $n$ 在 $p$ 进制下的各位数字之和。

**Kummer 定理**

素数 $p$ 在组合数 $\binom{m}{n}$ 中的幂次，恰好是 $p$ 进制下 $m$ 减掉 $n$ 需要借位的次数（亦即 $n + (m - n)$ 的进位次数）：

$$\nu_p \left( \binom{m}{n} \right) = \frac{S_p(n) + S_p(m-n) - S_p(m)}{p - 1}$$

特别地，组合数中 $2$ 的幂次为：

$$\nu_2 \left( \binom{m}{n} \right) = S_2(n) + S_2(m-n) - S_2(m)$$
