# 题意

给定积性函数 $f$，满足 $\forall p\in\mathbb P$ 和 $e\in\mathbb N$，有 $f\left(p^e\right)=p^e\left(p^e-1\right)$，求
$$

\sum_{i=1}^nf(i)\bmod (10^9+7)

$$

数据范围： $1\leq n\leq 10^{10}$。

# 题解

Min-25 筛板子。

若一个函数 $f$ 满足以下四个条件，则可以用 Min-25 筛在 $\mathcal O\left(\dfrac {n^{\frac 34}}{\log n}\right)$ 的时间复杂度内求解它的前缀和：
1. $f$ 是积性函数；
2. $f$ 在质数幂次处的值可以表示为若干个完全积性函数的线性组合（一般为多项式），即 $f(p^e)=\sum_{k}a_kg_k(p^e)$；
3. $g_k$ 的前缀和可快速求解；
4. $f$ 在质数幂次处的值可以快速求解。

为了下文表述方便，定义 $p_i$ 为从小到大排列的第 $i$ 个质数（若 $i=0$ 则 $p_i=1$），$\text{low}(i)$ 为 $i$ 最小的质因子，特别的，$\text{low}(1)=\infty$。再定义 $V=\left\{\left\lfloor\dfrac ni\right\rfloor\middle|i\leq n\right\}$

把题目中的式子拆开。令

$$
\begin{aligned}
\text{part1}=\sum_{i\leq n\land i\in \mathbb P}f(i)\\
\text{part2}=\sum_{i\leq n\land i\not \in \mathbb P}f(i)\\
\end{aligned}
$$

则 

$$

\sum_{i=1}^n f(i)=f(1)+\text{part1}+\text{part2}

$$

$f(1)$ 易求，考虑分别求解 $\text{part1}$ 与 $\text{part2}$。

## $\text{part1}$ 的求解

因为 $f$ 为完全积性函数的线性组合，所以可以对每一个完全积性函数分别求解。所以 $\text{part1}$ 只要考虑 $f$ 是完全积性函数的情况即可。

考虑类似埃氏筛的思想，按 $\text{low}$ 从小到大去除各个合数的贡献。
令 $G_j(x)$ 为筛去了 $\text{low}(x)\leq p_j$ 的合数的贡献后，剩余的在 $[2,x]$ 范围内的 $f(x)$ 的和。即 

$$

G_j(x)=\sum_{\substack{i\in [2,x]\\i\in\mathbb{P}\lor \text{low}(i)>p_j}}f(i)

$$

初始时未删去任何数，有 $G_0(x)=\displaystyle\sum_{i=2}^xf(i)$，由条件 $3$，这可以快速求解。

考虑转移，即如何从 $G_{j-1}$ 转移至 $G_j$，即删去所有 $\text{low}(i)=p_j$ 的合数的贡献。因为 $\text{low}(i)=p_j$ 且 $i\neq p_j$，所以 $i$ 可以被表示为 $p_j\times m(m\geq 2)$ 的形式。于是有以下推论：

 - $p_j\times m\leq x$，所以 $m\leq \left\lfloor\dfrac x{p_j}\right\rfloor$；
 - $\text{low}(m)\geq p_j$；

所以有    
   
$$

G_j(x)=G_{j-1}(x)-\sum_{\substack{2\leq m\leq \lfloor\frac x{p_j}\rfloor\\\text{low}(m)\geq p_j}}f(p_j\times m)

$$

因为 $f$ 是完全积性函数，所以有 $f(p_j\times m)=f(p_j)\times f(m)$，代入上式：

$$

G_j(x)=G_{j-1}(x)-f(p_j)\times \sum_{\substack{2\leq m\leq \lfloor\frac x{p_j}\rfloor\\\text{low}(m)\geq p_j}}f(m)

$$

发现 $\displaystyle\sum_{\substack{2\leq m\leq \lfloor\frac x{p_j}\rfloor\\\text{low}(m)\geq p_j}}f(m)$ 和 $G_{j-1}\left(\left\lfloor\dfrac x{p_j}\right\rfloor\right)$ 有点相似，考虑做差：

$$
\begin{aligned}
G_{j-1}\left(\left\lfloor\dfrac x{p_j}\right\rfloor\right)-\sum_{\substack{2\leq m\leq \lfloor\frac x{p_j}\rfloor\\\text{low}(m)\geq p_j}}f(m)&=\sum_{\substack{2\leq m\leq \lfloor\frac x{p_j}\rfloor\\\text{low}(m)\geq p_j\lor m\in\mathbb P}}f(m)-\sum_{\substack{2\leq m\leq \lfloor\frac x{p_j}\rfloor\\\text{low}(m)\geq p_j}}f(m)\\
&=\sum_{i=1}^{j-1}f(p_i)
\end{aligned}
$$

所以有转移方程为

$$
G_j(x)=G_{j-1}(x)-f(p_j)\times\left(G_{j-1}\left(\left\lfloor\dfrac{x}{p_j}\right\rfloor\right)-\sum_{i=1}^{j-1}f(p_i)\right)
$$

当 $x<p_j^2$ 时，没有任何数要更新，此时 $G_j(x)=G_{j-1}(x)$。

当更新至 $j=\pi(\sqrt n)$ 时，所有的合数都被删掉了，此时

$$

G_{\pi(\sqrt n)}(n)=\sum_{p\leq n}f(p)

$$

这正是 $\text{part1}$。由于转移中出现的自变量形如 $\lfloor x/a\rfloor\in V$，且 $\left\lfloor\dfrac{\lfloor n/a\rfloor}{b}\right\rfloor=\left\lfloor\dfrac n{ab}\right\rfloor\in V$ 对于整数封闭，所以只需要维护集合 $V$ 的 $G$ 值即可。

<details>
    <summary>复杂度</summary>
主要分为三个部分：

### 部分 $1$

部分 $1$ 需要计算 $f(p_1),f(p_2),\cdots f(p_{\pi(\sqrt n)})$，用线性筛筛出 $\sqrt n$ 以内的所有 $f$ 计算即可，时空复杂度均为 $\mathcal O(\sqrt n)$。

### 部分 $2$

部分 $2$ 需要筛去所有满足 $p_i^2\leq\sqrt n$ 的质数的贡献，由经典结论，这样的 $p$ 有 $\mathcal O\left(\dfrac{n^{0.25}}{\log n}\right)$ 个，每次更新 $\mathcal O(\sqrt n)$ 个 $G$ 的值，这里复杂度为 $\mathcal O\left(\dfrac{n^{0.75}}{\log n}\right)$。

### 部分 $3$

部分 $3$ 需要筛去所有满足 $p_i^2>\sqrt n$ 的质数的贡献。只有 $\left\lfloor\dfrac ni\right\rfloor\geq p^2$ 的数会被更新，共 $\mathcal O\left(\left\lfloor\dfrac n{p^2}\right\rfloor\right)$ 个。

故部分 $3$ 总复杂度为

$$
\begin{aligned}
T(n)&=\mathcal O\left(\sum_{n^{0.25}\leq p\leq n^{0.5}}\left\lfloor\dfrac n{p^2}\right\rfloor\right)\\
&\leq \mathcal O\left(n\sum_{n^{0.25}\leq p}\dfrac 1{p^2}\right)\\
&\approx\mathcal O\left(n\times\dfrac 1{n^{0.25}\log n^{0.25}}\right)\\
&\approx\mathcal O\left(\dfrac{n^{0.75}}{\log n}\right)
\end{aligned}
$$
第三行用到了经典结论 $\displaystyle\sum_{p>x}\dfrac 1{p^2}\sim\dfrac 1{x\log x}$。

综上，$\text{part}1$ 的总复杂度为 $\mathcal O(\sqrt n)+\mathcal O\left(\dfrac{n^{0.75}}{\log n}\right)+\mathcal O\left(\dfrac{n^{0.75}}{\log n}\right)=\mathcal O\left(\dfrac{n^{0.75}}{\log n}\right)$。
</details>

## $\text{part2}$ 的求解

注意：这里不要求 $f$ 是完全积性函数，只要求是完全积性函数的线性组合。这里仅用到 $f$ 是积性函数且条件 $f(p^e)$ 可快速求出。

令 $G(x)$ 为 $\text{part1}$ 中的 $G_{\pi(\sqrt n)}(x)$，即 $\displaystyle\sum_{p\leq x}f(p)$，已经在形如 $V$ 中元素的点值处求出。

再定义 $S_j(x)$ 为 $[2,x]$ 中 $\text{low}(i)>p_j$ 的所有数的贡献和，即

$$
S_j(x)=\sum_{\substack{2\leq i\leq x\\\text{low}(i)>p_j}}f(i)
$$

则有以下推论：

 - 最终答案即为 $f(1)+S_0(n)$；
 - 当 $x\leq p_j$ 时 $S_j(x)=0$。

因为 $[2,x]$ 中的数不是质数就是合数，考虑分开考虑贡献。

### 质数部分

不难发现此时对 $S_j(x)$ 的贡献就是满足 $p_j<p\leq x$ 的 $f(p)$ 之和，即为 $\displaystyle G(x)-\sum_{i=1}^{j}f(p_i)$。

### 合数部分

对于合数 $m$，设 $\text{low}(m)=p_k$，则 $m$ 可以表达为 $p_k^e\times r$ 的形式，且有 $r=1$ 或 $\text{low}(r)>p_k$，且 $r\leq \left\lfloor\dfrac x{p_k^e}\right\rfloor$，且因为 $m$ 是合数，所以 $p_k^2\leq x$。考虑对 $r$ 分讨：

1. $r=1$，贡献即为 $f(p_k^e)$；
2. $r>1$，因为 $\gcd(p_k,r)=1$， 所以贡献为 $f(m)=f(p_k^e)\times f(r)$。

考虑枚举 $k$ 和 $e$，所以有

$$
\begin{aligned}
S_j(x)&=G(x)-\sum_{i=1}^{j}f(p_i)+\sum_{\substack{p_k^2\leq x\\ k>j}}\left(\sum_{\substack{e\geq 1\\p_k^e\leq x}}\sum_{\substack{2\leq r\leq \lfloor\frac x{p_k^e}\rfloor\\\text{low}(r)>p_k}}f(p_k^e)f(r)+\sum_{\substack{e\geq 2\\p_k^e\leq x}}f(p_k^e)\right)\\
&=G(x)-\sum_{i=1}^{j}f(p_i)+\sum_{\substack{p_k^2\leq x\\ k>j}}\left(\sum_{\substack{e\geq 1\\p_k^e\leq x}}f(p_k^e)\sum_{\substack{2\leq r\leq \lfloor\frac x{p_k^e}\rfloor\\\text{low}(r)>p_k}}f(r)+\sum_{\substack{e\geq 2\\p_k^e\leq x}}f(p_k^e)\right)\\
&=G(x)-\sum_{i=1}^{j}f(p_i)+\sum_{\substack{p_k^2\leq x\\ k>j}}\left(\sum_{\substack{e\geq 1\\p_k^e\leq x}}f(p_k^e)S_k\left(\left\lfloor\dfrac x{p_k^e}\right\rfloor\right)+\sum_{\substack{e\geq 2\\p_k^e\leq x}}f(p_k^e)\right)\\
\end{aligned}
$$

考察满足 $p_k^e<x$ 的最大的 $e$，则有 $x\leq p_k^{e+1}$。此时有 $\left\lfloor\dfrac{x}{p_k^e}\right\rfloor\leq p_k$，由推论 $2$ 可知 $S_k\left(\left\lfloor\dfrac x{p_k^e}\right\rfloor\right)=0$，所以当 $p_k^e<x\leq p_k^{e+1}$ 时无贡献，所以把左边的求和式条件缩紧为 $p_k^{e+1}\leq x$，则有

$$
\begin{aligned}
S_j(x)&=G(x)-\sum_{i=1}^{j}f(p_i)+\sum_{\substack{p_k^2\leq x\\ k>j}}\left(\sum_{\substack{e\geq 1\\p_k^{e+1}\leq x}}f(p_k^e)S_k\left(\left\lfloor\dfrac x{p_k^e}\right\rfloor\right)+\sum_{\substack{e\geq 2\\p_k^e\leq x}}f(p_k^e)\right)\\
S_j(x)&=G(x)-\sum_{i=1}^{j}f(p_i)+\sum_{\substack{p_k^2\leq x\\ k>j}}\left(\sum_{\substack{e\geq 1\\p_k^{e+1}\leq x}}f(p_k^e)S_k\left(\left\lfloor\dfrac x{p_k^e}\right\rfloor\right)+\sum_{\substack{e\geq 1\\p_k^{e+1}\leq x}}f(p_k^{e+1})\right)\\
S_j(x)&=G(x)-\sum_{i=1}^{j}f(p_i)+\sum_{\substack{p_k^2\leq x\\ k>j}}\sum_{\substack{e\geq 1\\p_k^{e+1}\leq x}}\left(f(p_k^e)S_k\left(\left\lfloor\dfrac x{p_k^e}\right\rfloor\right)+f(p_k^{e+1})\right)\\

\end{aligned}
$$

递归实现即可。边界上，当 $x\leq p_j$ 时，$S_j(x)=0$。$k$ 只需要枚举至 $\pi(\sqrt x)\leq \pi(\sqrt n)$，故 $\displaystyle\sum_{i=1}^{j}f(p_i)$ 复用 $\text{part1}$ 中线性筛的结果即可。

最终答案即为 $f(1)+S_0(n)$。

<details>
    <summary>复杂度</summary>

在函数 $S_j(x)$ 中，$x\in V$ 只有 $\mathcal O(\sqrt n)$ 个取值。

对于每个取值 $x$，只有当 $p_k^2\leq x$ 时会产生函数调用，即枚举的质数 $p_k\leq \sqrt x$，因此对于每个状态 $x$ 的转移次数约为 $\pi(\sqrt x)$ 次。

总复杂度即为 

$$
\begin{aligned}
T(n)&=\sum_{v\in V}\mathcal O\left(\pi\left(\sqrt{v}\right)\right)\\
&=\mathcal O\left(\sum_{i=1}^{\sqrt n}\pi(\sqrt i)+\sum_{i=1}^{\sqrt n}\pi(\sqrt {\lfloor n/i\rfloor})\right)\\
&=\mathcal O\left(\sum_{i=1}^{\sqrt n}\pi(\sqrt i)\right)+\mathcal O\left(\sum_{i=1}^{\sqrt n}\pi(\sqrt {\lfloor n/i\rfloor})\right)\\
&=\mathcal O\left(\sum_{i=1}^{\sqrt n}\dfrac{\sqrt i}{\log i}\right)+\mathcal O\left(\sum_{i=1}^{\sqrt n}\dfrac{\sqrt{\lfloor n/i\rfloor}}{\log{\lfloor n/i\rfloor}}\right)\\
\end{aligned}
$$

因为左右两项同阶，故可合并，所以

$$
\begin{aligned}
T(n)&=\mathcal O\left(\int_{1}^{\sqrt n}\dfrac{\sqrt{n/x}}{\log{(n/x)}}\text dx \right)\\
&=\mathcal O\left(\dfrac{n^{0.75}}{\log n}\right)
\end{aligned}
$$

</details>

故总复杂度为 $\mathcal O\left(\dfrac{n^{0.75}}{\log n}\right)$。