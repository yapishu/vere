#!/usr/bin/env python3
"""SMT checks of the addition loop's arithmetic and output coverage.

Run with Python and z3-solver. Assumptions are natural-valued Hoon atoms,
canonical input limbs, valid disjoint output storage, and the documented
add-with-carry, slab and memcpy contracts. This models the source by hand.
"""

from z3 import And, If, Implies, Ints, Not, Or, Solver, unsat


def prove(label, assumptions, claim):
    solver = Solver()
    solver.set(timeout=10000)
    solver.add(*assumptions)
    solver.add(Not(claim))
    result = solver.check()
    if result != unsat:
        raise AssertionError(f"{label} fails or is inconclusive ({result})")
    print("proved", label)


# ++add on [a=@ b=@] returns b at a=0 and recurs on [a-1 b+1].
a, b = Ints("a b")
prove("Hoon base", [a == 0, b >= 0], a + b == b)
prove("Hoon step and decreasing measure", [a > 0, b >= 0],
      And(a - 1 + (b + 1) == a + b, a - 1 >= 0, a - 1 < a, b + 1 >= 0))


def check(bits):
    radix = 1 << bits
    half = radix // 2
    x, y, c = Ints("x y c")
    limbs = [0 <= x, x < radix, 0 <= y, y < radix, Or(c == 0, c == 1)]
    total = x + y + c
    lo = total % radix
    hi = total / radix
    prove(f"{bits} direct inputs fit one word", [*limbs, x < half, y < half],
          x + y < radix)
    prove(f"{bits} carry and decomposition", limbs,
          And(0 <= lo, lo < radix, Or(hi == 0, hi == 1),
              total == lo + radix * hi))
    prove(f"{bits} top word capacity", limbs,
          Implies(hi == 1, Or(x >= half, y >= half)))

    # With i words emitted, scale = radix**i. The mathematical sum is
    # prefix + scale*(unread_a + unread_b + carry). A missing word
    # contributes zero in the unequal-length tail loop.
    p, scale, ax, by, digit, carry = Ints("p scale ax by digit carry")
    before = p + scale * ((x + radix * ax) + (y + radix * by) + c)
    after = (p + scale * digit) + scale * radix * (ax + by + carry)
    prove(f"{bits} one step preserves sum",
          [total == digit + radix * carry], before == after)
    prove(f"{bits} normalized prefix",
          [scale > 0, 0 <= p, p < scale, 0 <= digit, digit < radix],
          And(p + scale * digit >= 0, p + scale * digit < scale * radix))
    prove(f"{bits} copy the remaining operand",
          [y == 0, by == 0, c == 0], before == p + scale * (x + radix * ax))
    prove(f"{bits} finish with carry", [ax == 0, by == 0],
          after == p + scale * digit + scale * radix * carry)


for width in (32, 64):
    check(width)

# The first loop writes [0,short), the second [short,i), then either
# memcpy writes [i,long) or i=long. A bare slab zeros its last word.
short, long, i, j, extra, final = Ints("short long i j extra final")
prove("every allocated word has a defined value",
      [0 < short, short <= i, i <= long, 0 <= j, j < long + extra,
       Or(extra == 0, extra == 1), Or(final == 0, final == 1),
       Implies(final == 1, And(i == long, extra == 1))],
      Or(j < short, And(short <= j, j < i),
         And(final == 0, i <= j, j < long),
         And(final == 1, j == long),
         And(final == 0, j == long + extra - 1)))
