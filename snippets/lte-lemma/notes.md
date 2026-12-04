设 $v_p(n)$ 表示 $n$ 中素数 $p$ 的最高幂次（$p$-adic valuation）。

**前提条件**：$x, y \in \mathbb{Z}$，$p \nmid x$ 且 $p \nmid y$。

**1. 奇素数 ($p > 2$)**
- 若 $p \mid (x - y)$，对任意 $n \ge 1$：

$$v_p(x^n - y^n) = v_p(x - y) + v_p(n)$$

- 若 $p \mid (x + y)$ 且 **$n$ 为奇数**：

$$v_p(x^n + y^n) = v_p(x + y) + v_p(n)$$

**2. 偶素数 ($p = 2$，$x, y$ 均为奇数)**
- **$n$ 为奇数**：

$$v_2(x^n - y^n) = v_2(x - y), \quad v_2(x^n + y^n) = v_2(x + y)$$

- **$n$ 为偶数**：

$$v_2(x^n - y^n) = v_2(x - y) + v_2(x + y) + v_2(n) - 1$$

（若 $4 \mid (x - y)$，简化为 $v_2(x - y) + v_2(n)$；若 $4 \mid (x + y)$，同理。）

**注意事项**：
1. 使用前必须检查 $p \nmid xy$ 且 $p \mid (x \pm y)$。若不整除，通常先求阶 $\operatorname{ord}_p(x/y)$ 转化。
2. 处理 $x^n + y^n$ 时，若 $n$ 为偶数不可直接套用，需提取公因次或拆平方处理。
