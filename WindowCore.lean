import Mathlib

/-!
# Erdős #942, Theorem A: the arithmetic core (window criterion), in exact integers

For integers `a ≥ 0`, `b > 0`, `d ≥ 1`, `M > 0` with `b^3 < M^2` (i.e. `M > b^{3/2}`), the box-principle condition
`‖d / b^{3/2}‖ < 1/M`, witnessed by the integer `a`, reads
`(a M - 1)^2 b^3 < d^2 M^2` (or `a M - 1 < 0`) and `d^2 M^2 < (a M + 1)^2 b^3`.
It forces `(d-1)^2 < a^2 b^3 < (d+1)^2`, and `a^2 b^3` is powerful.
-/

namespace Erdos942Core

theorem window (a b d M : ℤ) (hd : 1 ≤ d) (ha : 0 ≤ a) (hb : 0 < b) (hM0 : 0 < M)
    (hM : b ^ 3 < M ^ 2)
    (h1 : a * M - 1 < 0 ∨ (a * M - 1) ^ 2 * b ^ 3 < d ^ 2 * M ^ 2)
    (h2 : d ^ 2 * M ^ 2 < (a * M + 1) ^ 2 * b ^ 3) :
    (d - 1) ^ 2 < a ^ 2 * b ^ 3 ∧ a ^ 2 * b ^ 3 < (d + 1) ^ 2 := by
  have hb3 : 0 < b ^ 3 := by positivity
  constructor
  · -- lower side
    by_contra hlow
    push_neg at hlow
    -- hlow : a^2 b^3 ≤ (d-1)^2
    rcases eq_or_lt_of_le hd with hd1 | hd2
    · -- d = 1 : then a = 0, contradicting h2 and hM
      subst hd1
      have ha0 : a ^ 2 * b ^ 3 ≤ 0 := by simpa using hlow
      have : a ^ 2 = 0 := by
        have h' : a ^ 2 * b ^ 3 = 0 := le_antisymm ha0 (by positivity)
        rcases mul_eq_zero.mp h' with h | h
        · exact h
        · exact absurd h (ne_of_gt hb3)
      have ha' : a = 0 := by simpa using this
      subst ha'
      nlinarith
    · -- d ≥ 2
      have hd2' : 2 ≤ d := by omega
      -- (a b^3)^2 = (a^2 b^3) b^3 ≤ (d-1)^2 b^3 < (d-1)^2 M^2, hence a b^3 < (d-1) M
      have hsq : (a * b ^ 3) ^ 2 < ((d - 1) * M) ^ 2 := by
        have e1 : (a * b ^ 3) ^ 2 = (a ^ 2 * b ^ 3) * b ^ 3 := by ring
        have e2 : ((d - 1) * M) ^ 2 = (d - 1) ^ 2 * M ^ 2 := by ring
        rw [e1, e2]
        have hpos : 0 < (d - 1) ^ 2 := by nlinarith
        calc a ^ 2 * b ^ 3 * b ^ 3 ≤ (d - 1) ^ 2 * b ^ 3 :=
              mul_le_mul_of_nonneg_right hlow (le_of_lt hb3)
          _ < (d - 1) ^ 2 * M ^ 2 := mul_lt_mul_of_pos_left hM hpos
      have hlin : a * b ^ 3 < (d - 1) * M := by
        have h0 : 0 ≤ (d - 1) * M := by nlinarith
        have := abs_lt.mp (abs_lt_of_sq_lt_sq hsq h0); exact this.2
      nlinarith
  · -- upper side
    by_contra hup
    push_neg at hup
    -- hup : (d+1)^2 ≤ a^2 b^3 ; then a ≥ 1, so a M - 1 ≥ 0 and h1 gives the strict inequality
    have hapos : 1 ≤ a := by
      by_contra h
      push_neg at h
      have : a = 0 := by omega
      subst this
      nlinarith
    have haM : 0 ≤ a * M - 1 := by nlinarith
    have h1' : (a * M - 1) ^ 2 * b ^ 3 < d ^ 2 * M ^ 2 := by
      rcases h1 with h | h
      · exact absurd haM (not_le.mpr h)
      · exact h
    -- ((aM-1) b^3)^2 < d^2 M^2 b^3 < (d M^2)^2, hence (aM-1) b^3 < d M^2
    have hsq : ((a * M - 1) * b ^ 3) ^ 2 < (d * M ^ 2) ^ 2 := by
      have e1 : ((a * M - 1) * b ^ 3) ^ 2 = ((a * M - 1) ^ 2 * b ^ 3) * b ^ 3 := by ring
      have e2 : (d * M ^ 2) ^ 2 = (d ^ 2 * M ^ 2) * M ^ 2 := by ring
      rw [e1, e2]
      have hpos : 0 < d ^ 2 * M ^ 2 := by positivity
      calc (a * M - 1) ^ 2 * b ^ 3 * b ^ 3 ≤ d ^ 2 * M ^ 2 * b ^ 3 :=
            mul_le_mul_of_nonneg_right (le_of_lt h1') (le_of_lt hb3)
        _ < d ^ 2 * M ^ 2 * M ^ 2 := mul_lt_mul_of_pos_left hM hpos
    have hlin : (a * M - 1) * b ^ 3 < d * M ^ 2 := by
      have h0 : 0 ≤ d * M ^ 2 := by positivity
      have := abs_lt.mp (abs_lt_of_sq_lt_sq hsq h0); exact this.2
    nlinarith

/-- `a^2 b^3` is powerful: every prime divisor occurs at least squared. -/
theorem powerful (a b : ℕ) (p : ℕ) (hp : p.Prime) (hdiv : p ∣ a ^ 2 * b ^ 3) : p ^ 2 ∣ a ^ 2 * b ^ 3 := by
  rcases (Nat.Prime.dvd_mul hp).mp hdiv with h | h
  · have hpa : p ∣ a := hp.dvd_of_dvd_pow h
    exact Dvd.dvd.mul_right (pow_dvd_pow_of_dvd hpa 2) _
  · have hpb : p ∣ b := hp.dvd_of_dvd_pow h
    have : p ^ 2 ∣ b ^ 3 := (pow_dvd_pow_of_dvd hpb 3) |> fun h3 =>
      dvd_trans (pow_dvd_pow p (by norm_num : 2 ≤ 3)) h3
    exact Dvd.dvd.mul_left this _

end Erdos942Core

#print axioms Erdos942Core.window
#print axioms Erdos942Core.powerful
