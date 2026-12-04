- **吸收恒等式与单位根反演**：

$$\binom{n}{m} m = \binom{n-1}{m-1} n, \qquad [n \mid a] = \frac{1}{n} \sum_{i=0}^{n-1} \omega_n^{ai}$$

- **拉马努金和（Ramanujan's Sum）**：对 $q \ge 1,\ n \in \mathbb{Z}$，令 $\omega_q = e^{2\pi i / q}$，

$$c_q(n) = \sum_{\substack{1 \le a \le q \\ \gcd(a, q) = 1}} \omega_q^{an} = \sum_{\substack{1 \le a \le q \\ \gcd(a, q) = 1}} \cos \frac{2\pi an}{q}$$

  - **闭合公式**（记 $g = \gcd(q, n)$）：

$$c_q(n) = \sum_{d \mid g} d\,\mu\!\left(\frac{q}{d}\right) = \frac{\varphi(q)\,\mu(q/g)}{\varphi(q/g)}$$

  - **基本性质**：$c_q(n) \in \mathbb{Z}$，$c_q(-n) = c_q(n)$；$c_q(0) = c_q(q) = \varphi(q)$，$c_q(1) = \mu(q)$。
  - **积性与素数幂**：固定 $n$，$c_q(n)$ 关于 $q$ 为**积性函数**；对素数幂 $p^k$（$k \ge 1$）：

$$c_{p^k}(n) = \begin{cases} p^{k-1}(p-1), & p^k \mid n \\ -p^{k-1}, & p^{k-1} \parallel n \\ 0, & p^{k-1} \nmid n \end{cases}$$

  - **求和与正交性**（正交性中要求 $q_1, q_2 \mid N$，如取 $N = \operatorname{lcm}(q_1, q_2)$）：

$$\sum_{d \mid q} c_d(n) = q\,[q \mid n], \qquad \sum_{k=1}^{q} c_q(k) = [q = 1]$$

$$\sum_{k=1}^{N} c_{q_1}(k) c_{q_2}(k) = [q_1 = q_2]\, N \varphi(q_1)$$

  - **互素指示函数的 DFT** 与 **Dirichlet 级数**（$n \ge 1,\ \operatorname{Re}(s) > 1$）：

$$[\gcd(a, q) = 1] = \frac{1}{q} \sum_{n=0}^{q-1} c_q(n)\,\omega_q^{-an}, \qquad \sum_{q=1}^{\infty} \frac{c_q(n)}{q^s} = \frac{\sigma_{1-s}(n)}{\zeta(s)}$$
