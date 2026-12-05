# Erdős Problem #942: how often many powerful numbers lie between consecutive squares

**Iulian Robert Andrei**, Independent researcher, Bucharest, Romania · 5 December 2026

## Question and notation

A number m is *powerful* if every prime divisor of m occurs at least squared (1 is powerful). We use the following
counts:

* h(n) = #{powerful m ∈ [n², (n+1)²)}, the convention of [erdosproblems.com/942](https://www.erdosproblems.com/942).
  Since n² is powerful, h(n) = h°(n) + 1.
* h°(n) = #{powerful m : n² < m < (n+1)²}, the open interval.
* H(V; x) = #{1 ≤ n < x : h(n) ≥ V}.

Erdős asked whether there is a c with h(n) < (log n)^{c+o(1)} for all n and h(n) > (log n)^{c−o(1)} infinitely often.
That question is open and is **not** answered here. This note is about the frequency H(V; x).

**Known before.** Hughes (Theorem 1 of *Powerful numbers between consecutive squares*, June 2026,
github.com/scottdhughes/erdos942) proves H(V; x) ≥ x·exp(−C V log(2V) log log(3V)) when
V² log(2V) log log(3V) ≤ c log x. This gives x^{1−o(1)} only for V ≤ (log x)^{1/2−ε}. Separately, h(n) ≥
(1/3 − o(1)) log n / log log n holds infinitely often (rickyc, #942 forum, Aug 2026).

## Result

**Theorem A.** Let b₁, …, b_ℓ be distinct squarefree integers > 1 and M = ∏_j (⌊b_j^{3/2}⌋ + 1). For every integer
N ≥ 1,

    #{1 ≤ n < N : h(n) ≥ ⌈ℓ/2⌉ + 1}  ≥  (N/M − 1)/4.

**Corollary A1 (explicit).** For every integer V ≥ 2 and every integer x ≥ 1,

    H(V; x)  ≥  ( x · exp(−3V log V − 5.55 V) − 1 ) / 4 .

**Corollary A2.**
1. If V log V ≤ η log x with 0 < η < 1/3, then H(V; x) ≥ x^{1−3η−o(1)}.
2. If V log V = o(log x), then H(V; x) ≥ x^{1−o(1)}. In particular this holds uniformly for 2 ≤ V ≤ (log x)^{1−ε}.
   Hughes's bound gives this only for V ≤ (log x)^{1/2−ε}.
3. The least n with h(n) ≥ V is < 5·exp(3V log V + 5.55V). This recovers rickyc's bound
   h(n) ≥ (1/3 − o(1)) log n / log log n infinitely often, with explicit constants.

The method is elementary and unconditional, with explicit constants. The bound exp(−3V log V − O(V)) beats
exp(−C V log(2V) log log(3V)) for all large V, whatever the constant C. No discrepancy estimate and no Liouville bound
is used.

## Proofs

**Lemma 1 (classical box principle, counting form).** Let α₁, …, α_ℓ ∈ ℝ, let M₁, …, M_ℓ be positive integers,
M = M₁⋯M_ℓ, and N ≥ 1 an integer. Then #{d ∈ ℤ : |d| < N, ‖dα_j‖ < 1/M_j for all j} ≥ N/M.

*Proof.* Cut [0,1)^ℓ into the M boxes ∏_j [k_j/M_j, (k_j+1)/M_j). For 0 ≤ q < N put P_q = ({qα₁}, …, {qα_ℓ}), and let
n_β be the number of P_q in box β.
* The number of ordered pairs (q, q′) with P_q, P_{q′} in the same box is Σ_β n_β² ≥ (Σ_β n_β)²/M = N²/M, by
  Cauchy–Schwarz.
* For such a pair, ‖(q − q′)α_j‖ < 1/M_j for every j.
* Each d = q − q′ ∈ (−N, N) comes from at most N pairs. ∎

**Lemma 2 (window criterion).** Let b > 1 be squarefree, λ = b^{3/2}, and d ≥ 1 an integer with ‖d/λ‖ < 1/λ. Let a
be the integer nearest to d/λ. Then a ≥ 1, the number m = a²b³ is powerful, its squarefree part is b, and
m ∈ ((d−1)², d²) ∪ (d², (d+1)²).

*Proof.*
* |d − aλ| = λ·|d/λ − a| < 1, and aλ ≠ d because λ is irrational.
* So aλ ∈ (d−1, d) ∪ (d, d+1) with d − 1 ≥ 0, and a ≥ 1. Squaring keeps the order.
* A prime dividing m divides a (then p² | m) or b (then p³ | m).
* Finally m = (ab)²·b with b squarefree. ∎

*Proof of Theorem A.*
* **Good d.** Apply Lemma 1 with α_j = b_j^{−3/2} and M_j = ⌊b_j^{3/2}⌋ + 1 > b_j^{3/2}. The set of good d is
  symmetric and contains 0, so G = {1 ≤ d < N : ‖d·b_j^{−3/2}‖ < 1/M_j for all j} has #G ≥ (N/M − 1)/2.
* **Each good d gives ℓ powerful numbers.** For d ∈ G, Lemma 2 gives ℓ powerful numbers m_j = a_j²b_j³ with pairwise
  different squarefree parts, hence pairwise different. All lie in ((d−1)², d²) ∪ (d², (d+1)²). The case d = 1 is
  impossible, since then m_j < 4 < 8 ≤ b_j³.
* **Pigeonhole.** Hence h°(d−1) + h°(d) ≥ ℓ. So one of n ∈ {d−1, d} ⊂ [1, N) has h°(n) ≥ ⌈ℓ/2⌉, that is,
  h(n) ≥ ⌈ℓ/2⌉ + 1.
* **Counting.** Each n arises from at most two d (d = n or n + 1). ∎

*Proof of Corollary A1.* Take ℓ = 2V − 2, and let b_j be the j-th squarefree integer > 1.
* **Size of b_j.** Since Σ_p p^{−2} = 0.45224… < 0.453, there are at least 0.547X squarefree integers ≤ X. Hence
  b_j ≤ 2j + 4. This was also checked directly for j ≤ 10⁶.
* **Size of M.** With ⌊λ⌋ + 1 ≤ 2λ: log M ≤ ℓ log 2 + (3/2) ℓ log(2ℓ + 4) ≤ 3V log V + 8 log 2 · V, and
  8 log 2 = 5.545…
* Apply Theorem A with N = x. ∎

Parts 1–3 of Corollary A2 follow directly.

**Variant A3 (κ-full numbers, same proof).** For κ ≥ 2 let h_κ°(n) = #{κ-full m : n^κ < m < (n+1)^κ}. Use
m_j = a_j^κ b_j^{κ+1} and λ_j = b_j^{1+1/κ}. Then #{n < x : h_κ°(n) ≥ V} ≥ x·exp(−2(1 + 1/κ) V log V − O_κ(V)), and
h_κ°(n) ≥ (κ/(2κ+2) − o(1)) log n / log log n infinitely often.

**Variant A4 (double window, same proof).** Let h^{(2)}(n) = #{powerful m ≠ n² : (n−1)² < m < (n+1)²}. Then
#{n < x : h^{(2)}(n) ≥ V} ≥ (x·exp(−(3/2)V log V − O(V)) − 1)/2. For fixed V, Shiu's density formula (1980) gives
density exp(−(3/2)V log V + O(V)) for {h°(n) ≥ V}. So the factor 2 lost in Theorem A comes only from not knowing on
which side of d the numbers a_jλ_j fall.

## Verification

| Check | Programs (in `code/`) |
|---|---|
| Theorem A counts for ℓ = 2, 4, 6 (218, 492, 102 good d) | `bohr.c` (exact, 128-bit), `bohr.gp` (60-digit reals), `thmA_verify.py` (Python integers). For every good d, the ℓ numbers are checked to be distinct, powerful (trial division) and in the two windows, and h°(d−1) + h°(d) ≥ ℓ is checked with an independent h°. 0 failures. |
| h°(n) for every n < 10⁶ | `hdump.c` (a²b³ enumeration) and `hcheck.py` (another parametrisation): identical outputs; `hbrute.gp` agrees for n ≤ 3000 |
| distribution of h°(n), n < 10¹¹ | `hcount.c` reproduces OEIS A119242 a(0)–a(12). The record values were recomputed by `hpoint.gp`. Outputs are in `data/`. |
| constants (Σ_p p^{−2}, b_j ≤ 2j + 4 for j ≤ 10⁶) | `consts.gp` |

**Lean.** `WindowCore.lean` proves the integer core of Lemma 2: the box-principle inequalities force
(d−1)² < a²b³ < (d+1)², and a²b³ is powerful. Theorem A itself is not formalized.
* Versions: Lean 4.33.1, Mathlib `0df444a`.
* `#print axioms` gives `[propext, Classical.choice, Quot.sound]`. There is no `sorry` and no `native_decide`
  (`lean.log`).
* The GitHub Actions workflow builds the file.

The `code/` folder also contains programs for the related problem #943 (sums of two powerful numbers: `rcount.c`,
`r*.gp`). They are not used here.

## References

* P. Erdős, Problem #942, https://www.erdosproblems.com/942, and its forum thread.
* S. D. Hughes, *Powerful numbers between consecutive squares* (June 2026), github.com/scottdhughes/erdos942.
* P. Shiu, *On the number of square-full integers between successive squares*, Mathematika 27 (1980) 171–178.
* OEIS A119241, A119242.

## Author

Iulian Robert Andrei. Claude (Anthropic) assisted with the proofs, the programs and the Lean file.
