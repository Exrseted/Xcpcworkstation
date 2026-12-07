- **适用条件**：求积性函数 $f$ 的前缀和 $\sum_{i=1}^n f(i)$（$n \sim 10^{10} \sim 10^{12}$）。要求质数处 $f(p)$ 可拆成若干易求前缀和的**完全积性函数** $g$ 的线性组合（常见为低次多项式），质数幂处 $f(p^c)$ 可快速计算。
- **第一步（正向模拟埃氏筛 `pri_sum`）**：对每个完全积性函数 $g$，以 $G_0(m) = \sum_{i=2}^m g(i)$ 为初值，按 $k = 1 \to \text{pcnt}$ 从大到小原地更新所有 $m \ge p_k^2$ 的块筛点：

$$G_k(m) = G_{k-1}(m) - \big[p_k^2 \le m\big]\,g(p_k)\Big(G_{k-1}\!\left(\left\lfloor\frac{m}{p_k}\right\rfloor\right) - \text{sp}_g[k-1]\Big)$$

  筛完线性合并得 $F_{\mathrm{prime}}(m) = \sum_{2 \le p \le m} f(p)$。若极少数小质数不符合多项式（如 LOJ 6053 的 $p = 2$），在合并 $F_{\mathrm{prime}}$ 时对所有 $m \ge 2$ 补差并按真实 $f(p)$ 累加 `spf`，第二步代码无需改动。
- **第二步（反向还原合数 `sol_dfs` / `sol_dp`）**：设 $F_k(m) = \sum_{i=2}^m [\operatorname{lpf}(i) \ge p_k]\,f(i)$，则答案为 $F_1(n) + 1$，递推式为：

$$F_k(m) = \big(F_{\mathrm{prime}}(m) - \text{spf}[k-1]\big) + \sum_{\substack{i \ge k \\ p_i^2 \le m}} \sum_{\substack{c \ge 1 \\ p_i^{c+1} \le m}} \left(f(p_i^c)\,F_{i+1}\!\left(\left\lfloor\frac{m}{p_i^c}\right\rfloor\right) + f(p_i^{c+1})\right)$$

  - `sol_dfs`：直接不记忆化递归，单点求值常数更小；
  - `sol_dp`：按 $k = \text{pcnt} \to 1$ 倒序原地更新块筛，严格 $O(n^{3/4}/\log n)$，可直接产出完整前缀和块筛 `BS`（可接 `bs_cov` 或数论分块）。
- **注意**：`pri` 为 $1$-indexed（`pri[0] = 1`），`sp[0] = spf[0] = 0`；循环条件用 `p <= m / p` 与 `pw <= m / p` 防止 `long long` 溢出；依赖全局 `mod`（与 `block-sieve` 配合使用）。
