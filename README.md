*This activity has been created as part of the 42 curriculum by vgaury, l'autre.*

# push_swap

## Description

**push_swap** is a sorting algorithm project from the 42 curriculum. The goal is to sort a stack of integers using two stacks (`a` and `b`) and a limited set of operations, while minimizing the total number of operations used.

The program receives a list of integers as arguments, and outputs the shortest sequence of operations that sorts stack `a` in ascending order (smallest at the top).

Available operations: `sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`.

---

## Instructions

### Compilation

```bash
make
```

This will produce the `push_swap` executable.

### Cleanup

```bash
make clean    # removes object files
make fclean   # removes object files and executable
make re       # fclean + compile
```

### Usage

```bash
./push_swap [--simple | --medium | --complex | --adaptive] <integers>
```

| Flag | Algorithm | Complexity |
|---|---|---|
| `--simple` | Selection sort adaptation | O(n²) |
| `--medium` | Chunk-based sorting | O(n√n) |
| `--complex` | Radix sort | O(n log n) |
| `--adaptive` | Auto-select based on disorder | O(n) / O(n√n) / O(n log n) |

If no flag is provided, `--adaptive` is used by default.

The optional `--bench` flag can be combined with any strategy to display performance metrics on stderr:

```bash
./push_swap --bench --adaptive 4 67 3 87 23 2> bench.txt
```

### Examples

```bash
# Basic usage
./push_swap 2 1 3 6 5 8

# Force a specific algorithm
./push_swap --simple 5 4 3 2 1

# Count operations
ARG="4 67 3 87 23"; ./push_swap --adaptive $ARG | wc -l

# Verify correctness with the checker
ARG="4 67 3 87 23"; ./push_swap --complex $ARG | ./checker_linux $ARG

# Large input test
shuf -i 0-9999 -n 500 > args.txt; ./push_swap $(cat args.txt) | wc -l
```

### Error handling

The program prints `Error` on stderr and exits if:
- An argument is not a valid integer
- An integer is out of the `INT_MIN` / `INT_MAX` range
- There are duplicate values
- An unknown flag is provided

```bash
./push_swap 0 one 2 3     # → Error
./push_swap 3 2 3         # → Error
```

---

## Algorithms

### Disorder metric

Before sorting, the program computes a **disorder score** between `0` and `1`:
- `0` = already sorted
- `1` = worst possible order (reverse sorted)

It counts every pair `(i, j)` where `i < j` but `a[i] > a[j]`, then divides by the total number of pairs.

### Simple — O(n²)

Selection sort adaptation. At each step, the minimum of stack `a` is found, rotated to the top via the shortest path (`ra` or `rra`), then pushed to `b`. Once `a` is only 1 element left, everything is pushed back to `a`. Stack `b` fills up in descending order, so pushing back to `a` yields ascending order.

Chosen for: small inputs (≤ 5 elements) and as the baseline algorithm.

**Time complexity:** O(n²) push_swap operations — for each of the n elements, up to n/2 rotations are needed.
**Space complexity:** O(n) — one auxiliary stack of size n.

### Medium — O(n√n)

Chunk-based sorting. The integer range is divided into √n chunks of equal size. Elements belonging to each chunk are pushed to `b` in order (largest chunks first). Stack `b` is then emptied back into `a` by always picking the largest element at minimum rotation cost.

Chosen for: medium disorder inputs (0.2 ≤ disorder < 0.5) and medium-sized inputs.

**Time complexity:** O(n√n) push_swap operations — √n passes of n rotations each.
**Space complexity:** O(n) — one auxiliary stack of size n.

### Complex — O(n log n)

LSD Radix sort adaptation. Integers are normalized to their rank (0 to n-1) before sorting. Each pass sorts by one bit (from least significant to most significant). Elements with bit = 0 stay in `a`, elements with bit = 1 are pushed to `b`, then everything is pushed back to `a`. After log₂(n) passes, the stack is sorted.

Chosen for: highly disordered inputs (disorder ≥ 0.5) and large inputs (≥ 100 elements).

**Time complexity:** O(n log n) push_swap operations — log₂(n) passes of n operations each.
**Space complexity:** O(n) — one auxiliary stack of size n.

### Adaptive — auto-select

Computes the disorder score first, then selects the most efficient strategy:

| Disorder | Strategy | Complexity |
|---|---|---|
| < 0.2 | Insertion-based (fix inversions) | O(n) |
| 0.2 ≤ d < 0.5 | Chunk-based | O(n√n) |
| ≥ 0.5 | Radix sort | O(n log n) |

**Rationale for thresholds:**
- Below 0.2, the stack is nearly sorted — only a few swaps and rotations are needed to fix the remaining inversions, achievable in O(n).
- Between 0.2 and 0.5, the stack is partially disordered — chunk-based sorting exploits existing partial order efficiently.
- Above 0.5, the stack is heavily disordered — a full O(n log n) sort is necessary for good performance.

---

## Performance Benchmarks

| Input size | Minimum (pass) | Good | Excellent |
|---|---|---|---|
| 100 numbers | < 2000 ops | < 1500 ops | < 700 ops |
| 500 numbers | < 12000 ops | < 8000 ops | < 5500 ops |

---

## Resources

### References
- [Big-O Notation — Wikipedia](https://en.wikipedia.org/wiki/Big_O_notation)
- [Sorting Algorithms Visualizer](https://visualgo.net/en/sorting)
- [Push_swap — Medium article by Jamie Dawson](https://medium.com/@jamierobertdawson/push-swap-the-least-number-of-moves-with-two-stacks-d1e76a71789a)

### AI usage
AI (Claude) was used during this project for the following tasks:
- Understanding and explaining the subject requirements
- Clarifying algorithmic complexity concepts (Big-O, disorder metric)
- Reviewing code structure and discussing edge cases
- Helping draft this README

All generated content was reviewed, tested, and fully understood by both learners before being included in the project.

---

## Contributors

| Login | Contributions |
|---|---|
| `vgaury` | Simple algorithm (O(n2)), Complex algorithm (O(n log n)), Gestion des arguments, Flags, Operations de base |
| `ajlidi` | Medium algoritm (O(n√n), Benchmark, Flags, Disorder |
