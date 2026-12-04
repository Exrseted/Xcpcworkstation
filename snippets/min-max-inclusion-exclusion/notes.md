$$\max(S) = \sum_{T \subseteq S,\ T \neq \emptyset} (-1)^{|T|-1} \min(T)$$

$$\min(S) = \sum_{T \subseteq S,\ T \neq \emptyset} (-1)^{|T|-1} \max(T)$$

$$E(\max(S)) = \sum_{T \subseteq S,\ T \neq \emptyset} (-1)^{|T|-1} E(\min(T))$$

$$E(\min(S)) = \sum_{T \subseteq S,\ T \neq \emptyset} (-1)^{|T|-1} E(\max(T))$$

$$\operatorname{kth-max}(S) = \sum_{T \subseteq S,\ |T| \ge k} (-1)^{|T|-k} \binom{|T|-1}{k-1} \min(T)$$

$$\operatorname{kth-min}(S) = \sum_{T \subseteq S,\ |T| \ge k} (-1)^{|T|-k} \binom{|T|-1}{k-1} \max(T)$$

*注：期望形式下直接在两边加 $E()$ 即可，常用于求第 $k$ 个到达状态的期望时间。*

$$\operatorname{lcm}(S) = \prod_{T \subseteq S,\ T \neq \emptyset} \gcd(T)^{(-1)^{|T|-1}}$$

$$\gcd(S) = \prod_{T \subseteq S,\ T \neq \emptyset} \operatorname{lcm}(T)^{(-1)^{|T|-1}}$$
