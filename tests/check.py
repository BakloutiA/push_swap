#!/usr/bin/env python3
"""Run push_swap on random inputs, check the result is sorted and count moves."""
import random
import subprocess
import sys

PROG = sys.argv[1] if len(sys.argv) > 1 else "./push_swap"
RUNS = 20
LIMITS = {3: 3, 5: 12, 100: 700, 500: 5500}


def run(nums):
    out = subprocess.run([PROG] + [str(n) for n in nums],
                         capture_output=True, text=True).stdout.split()
    return out


def simulate(ops, nums):
    a, b = list(nums), []
    for op in ops:
        if op in ("sa", "ss") and len(a) > 1:
            a[0], a[1] = a[1], a[0]
        if op in ("sb", "ss") and len(b) > 1:
            b[0], b[1] = b[1], b[0]
        if op == "pa" and b:
            a.insert(0, b.pop(0))
        if op == "pb" and a:
            b.insert(0, a.pop(0))
        if op in ("ra", "rr") and a:
            a.append(a.pop(0))
        if op in ("rb", "rr") and b:
            b.append(b.pop(0))
        if op in ("rra", "rrr") and a:
            a.insert(0, a.pop())
        if op in ("rrb", "rrr") and b:
            b.insert(0, b.pop())
    return a, b


def main():
    failed = 0
    for size, limit in LIMITS.items():
        worst = 0
        for _ in range(RUNS):
            nums = random.sample(range(-10000, 10000), size)
            ops = run(nums)
            a, b = simulate(ops, nums)
            if a != sorted(nums) or b:
                failed += 1
            worst = max(worst, len(ops))
        verdict = "ok" if worst < limit else "over the limit"
        print(f"{size:>4} numbers: worst {worst:>5} moves (limit {limit}) {verdict}")
    print("unsorted results:", failed)
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
