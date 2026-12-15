*This project has been created as part of the 42 curriculum by abaklout.*

## Description

Push_swap is a sorting algorithm project from the 42 curriculum. The goal is to sort
a stack of unique integers using two stacks (A and B) and a limited set of operations,
using the fewest possible moves.

The program receives a list of integers as arguments, and outputs the sequence of
instructions needed to sort them in ascending order with the smallest number on top.

### Available operations

| Operation | Description |
|-----------|-------------|
| `sa` | Swap the top 2 elements of stack A |
| `sb` | Swap the top 2 elements of stack B |
| `ss` | `sa` and `sb` at the same time |
| `pa` | Push top of B to top of A |
| `pb` | Push top of A to top of B |
| `ra` | Rotate A upward (top becomes bottom) |
| `rb` | Rotate B upward (top becomes bottom) |
| `rr` | `ra` and `rb` at the same time |
| `rra` | Reverse rotate A (bottom becomes top) |
| `rrb` | Reverse rotate B (bottom becomes top) |
| `rrr` | `rra` and `rrb` at the same time |

### Algorithm

- **2 numbers**: single swap if needed
- **3 numbers**: hardcoded optimal logic (max 2 moves)
- **4-5 numbers**: push minimums to B, sort 3 in A, push back
- **100-500 numbers**: Turk algorithm — calculates the cheapest node to push
  to B each round based on position cost + target cost, uses combined rotations
  (`rr`/`rrr`) to save moves, then pushes everything back to A in sorted order.

### Benchmark targets

| Numbers | Max moves (100%) |
|---------|-----------------|
| 100 | < 700 |
| 500 | < 5500 |

---

## Instructions

### Requirements

- GCC compiler
- Make
- Linux or macOS

### Compilation

```bash
make        # build push_swap
make clean  # remove object files
make fclean # remove object files and binary
make re     # full recompile
```

### Usage

```bash
# Multiple arguments
./push_swap 5 3 1 4 2

# Single quoted string
./push_swap "5 3 1 4 2"

# No output if already sorted
./push_swap 1 2 3 4 5

# Error cases
./push_swap 1 2 2        # duplicate → Error
./push_swap 1 abc 3      # non-integer → Error
./push_swap 9999999999   # overflow → Error
```

### Testing move count

```bash
# Test with 100 random numbers
python3 -c "import random; n=random.sample(range(-500,500),100); print(' '.join(map(str,n)))" | xargs ./push_swap | wc -l

# Test with 500 random numbers
python3 -c "import random; n=random.sample(range(-500,500),500); print(' '.join(map(str,n)))" | xargs ./push_swap | wc -l
```

### Automated check

```bash
python3 tests/check.py ./push_swap
```

Runs random inputs of 3, 5, 100 and 500 numbers, checks that the result is sorted
and prints the worst move count for each size.

### Verifying correctness with the official checker

```bash
ARG="4 67 3 87 23"
./push_swap $ARG | ./checker_OS $ARG
# Should print: OK
```

---

## Resources

- [Push_swap visualizer](https://github.com/o-reo/push_swap_visualizer) — visualize your stack operations in real time
- [Turk Algorithm explanation](https://medium.com/@ayogun/push-swap-c1f5d2d41e97) — the algorithm used for big sort
- [Big-O Cheat Sheet](https://www.bigocheatsheet.com/) — sorting algorithm complexity reference
- [42 Norm](https://github.com/42School/norminette) — coding style enforced at 42
