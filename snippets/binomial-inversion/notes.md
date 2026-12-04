**1. 形式一（至多 $\to$ 恰好）**

$$g(n) = \sum_{i=0}^{n} \binom{n}{i} f(i) \iff f(n) = \sum_{i=0}^{n} (-1)^{n-i} \binom{n}{i} g(i)$$

$$g(n) = \sum_{i=0}^n (-1)^i \binom{n}{i} f(i) \iff f(n) = \sum_{i=0}^n (-1)^i \binom{n}{i} g(i)$$

**2. 形式二（至少 $\to$ 恰好）**

$$g(k) = \sum_{i=k}^{n} \binom{i}{k} f(i) \iff f(k) = \sum_{i=k}^{n} (-1)^{i-k} \binom{i}{k} g(i)$$

**组合意义辨析**：
- $f(k)$：**恰好**满足 $k$ 个条件的方案数（通常难以直接计算）。
- $g(k)$：**钦定**选出 $k$ 个条件强制满足，其余任意的方案数，即 $g(k) = \binom{n}{k} \times \text{其余自由方案}$。

**3. 卷积优化（$O(n \log n)$ 求解全套 $f$）**

展开形式二的组合数：

$$k! f(k) = \sum_{i=k}^n \frac{(-1)^{i-k}}{(i-k)!} \cdot \left( i! g(i) \right)$$

设 $A(x) = \sum_{i=0}^n (i! g(i)) x^i$，$B(x) = \sum_{i=0}^n \frac{(-1)^i}{i!} x^i$。令 $A^R$ 为 $A$ 系数翻转后的多项式，即 $A^R_x = (n-x)! g(n-x)$，则卷积后：

$$k! f(k) = [x^{n-k}] \left( A^R * B \right)$$
