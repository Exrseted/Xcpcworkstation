- **原理**：求积性函数 $f$ 的前缀和 $\sum_{i=1}^n f(i)$。构造易于求块筛前缀和的积性函数 $g$，使对所有素数 $p$ 满足 $g(p) = f(p)$。令 $f = g * h$，则 $h$ 为积性函数且 $h(1) = 1,\ h(p) = 0$，故 $h(d) \ne 0$ 仅当 $d$ 为 **Powerful Number**（每个素因子指数均 $\ge 2$，总数 $O(\sqrt{n})$）：

$$\sum_{i=1}^n f(i) = \sum_{\substack{d \le n \\ d \text{ is PN}}} h(d)\, G\!\left(\left\lfloor\frac{n}{d}\right\rfloor\right)$$

- **素数幂递推**（由 $f(p^e) = \sum_{i=0}^e g(p^i) h(p^{e-i})$ 且 $g(1)=1$）：

$$h(p^e) = f(p^e) - \sum_{i=1}^e g(p^i)\, h(p^{e-i}), \qquad h(1)=1,\ h(p)=0$$

- **典型示例（$f(p^e) = p^e(p^e - 1)$，洛谷 P5325）**：
  - 取拟合函数 $g(n) = n\varphi(n)$，满足 $g(p) = p(p-1) = f(p)$，$g(p^e) = p^{2e-1}(p-1)$，且 $g * \mathrm{id} = \mathrm{id}_2$。
  - 线性筛 $g$ 的前 $B \approx n^{2/3}$ 项前缀和，配合杜教筛 `du_s` 求块筛 $G$ 后调用 `pn_sieve(n, pri, G, f_pe, g_pe)`，总复杂度 $O(n^{2/3})$（若 $G$ 可 $O(1)$ 计算则总复杂度 $O(\sqrt{n})$）。
