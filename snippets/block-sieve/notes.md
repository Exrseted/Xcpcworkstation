- **Dirichlet 双曲线法**：令 $a = \lfloor \sqrt{m} \rfloor$，因 $i, j \le a \implies ij \le a^2 \le m$，交集恰好被计算 $1$ 次：

$$H(m) = \sum_{ij \le m} f(i) g(j) = \sum_{i=1}^{a} f(i)\,G\!\left(\left\lfloor \frac{m}{i} \right\rfloor\right) + \sum_{j=1}^{a} g(j)\,F\!\left(\left\lfloor \frac{m}{j} \right\rfloor\right) - F(a)\,G(a)$$

- **杜教筛（双曲线形式）**：将上式右侧第二项的 $j = 1$ 拆出，得：

$$g(1)\,F(m) = H(m) - \sum_{i=1}^{a} f(i)\,G\!\left(\left\lfloor \frac{m}{i} \right\rfloor\right) - \sum_{j=2}^{a} g(j)\,F\!\left(\left\lfloor \frac{m}{j} \right\rfloor\right) + F(a)\,G(a)$$

- **注意**：预处理前 $B \approx n^{2/3}$ 项前缀和（`pre[0] = 0`）时 $O(n^{2/3})$，否则 $O(n^{3/4})$；`BS::get(x)` 仅支持 $1 \le x \le \lfloor\sqrt{n}\rfloor$；`du_s` 末尾 `/ G1` 仅适用于不取模（整除且不溢出）或 `modint`，手动取模时须改为乘逆元。
