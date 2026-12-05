*This project has been created as part of the 42 curriculum by aodeh, hkhashan.*

# Push_swap

## Description
**Push_swap** is an algorithmic C project from the 42 curriculum focused on sorting a stack of unique integers in ascending order using two stacks (`a` and `b`) and a restricted set of stack operations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`).

The program measures the initial **disorder metric** (normalized inversion ratio in $[0.0, 1.0]$) of the input before executing any moves and embeds four sorting strategies selectable at runtime:
* **Simple (`--simple`)**: $O(n^2)$ minimum-extraction selection sort with hardcoded 3-element sorting.
* **Medium (`--medium`)**: $O(n\sqrt{n})$ range-based chunk sort with butterfly distribution in stack `b`.
* **Complex (`--complex`)**: $O(n \log n)$ binary LSD radix sort over coordinate-compressed indices.
* **Adaptive (`--adaptive`, default)**: Dynamically selects the optimal strategy based on the measured disorder regime.

An optional `--bench` mode outputs detailed execution metrics (disorder percentage, selected strategy, complexity class, total operations, and per-operation counts) to `stderr` while keeping the instruction stream clean on `stdout`.

---

## Instructions

### Compilation
Compile the project using the provided `Makefile` (builds with `cc -Wall -Wextra -Werror` without relinking):
```bash
make
```

Additional `Makefile` rules:
* `make clean` — removes object files (`.o`).
* `make fclean` — removes object files and the `push_swap` binary.
* `make re` — recompiles the project from scratch.

### Execution
Run `push_swap` with a list of integers (as separate arguments or a single space-delimited string) and optional flags:
```bash
# Default adaptive mode
./push_swap 4 67 3 87 23
./push_swap "4 67 3 87 23"

# Force a specific strategy
./push_swap --simple 5 4 3 2 1
./push_swap --medium 4 67 3 87 23
./push_swap --complex 4 67 3 87 23

# Enable benchmark metrics on stderr while piping instructions to checker
ARG="4 67 3 87 23"; ./push_swap --bench --adaptive $ARG 2> bench.txt | ./checker_linux $ARG
cat bench.txt
```

---

## Team Contributions
* **`hkhashan`**: Designed the core linked-list data structures (`t_list`, `t_data`, `t_bench`), implemented input parsing and validation (`ft_split`, `ft_atoi`, duplicate and overflow checks), built all 11 stack primitive and wrapper operations, and implemented the initial sorting routines (`sort_three`, `sort_five`, `simple_sort`, `chunk_sort`, `radix_sort`) and disorder calculation.
* **`aodeh`**: Refactored and modularized the codebase to comply strictly with 42 Norminette standards ($\le 5$ functions per file, $\le 25$ lines per function), integrated CLI flag parsing (`--simple`, `--medium`, `--complex`, `--adaptive`, `--bench`), implemented the `stderr` benchmark reporting module (`bench.c`), resolved edge-case bugs in double-stack operations and small-input radix routing, and authored project documentation.

---

## Algorithms & Complexity Analysis

### 1. Coordinate Compression (`assign_index`)
Before running `chunk_sort` or `radix_sort`, each integer in stack `a` is mapped to its zero-based sorted rank (`0` to $n - 1$) in $O(n^2)$ comparisons and $O(1)$ extra space (stored directly in `t_list.index`). This allows range partitioning and bitwise operations to work uniformly across negative numbers and arbitrary 32-bit integer gaps.

### 2. Simple Strategy — Selection Sort ($O(n^2)$)
* **Technique:** Repeatedly locates the minimum element in stack `a` (`get_min_pos`), rotates it to the top via the shorter direction (`ra` if `pos <= size_a / 2`, otherwise `rra`), and pushes it to stack `b` (`pb`) until 3 elements remain. The final 3 elements are sorted in at most 2 operations via `sort_three`, and all elements in `b` are pushed back to `a` (`pa`).
* **Push_swap Operation Complexity:** Each of the $n - 3$ extractions takes at most $\lfloor n / 2 \rfloor$ rotations plus 1 `pb`, followed by $n - 3$ `pa` operations, yielding an upper bound of $\approx \frac{n^2}{4} + 2n \in O(n^2)$ operations and $O(n)$ auxiliary stack space.

### 3. Medium Strategy — Chunk Sort ($O(n\sqrt{n})$)
* **Technique:** Divides indexed elements into sliding windows of width $w$ (`15` for $n \le 100$, `35` for $n > 100$, scaling as $\Theta(\sqrt{n})$). Elements with `index <= i` are pushed to `b` and rotated (`pb` + `rb`), while elements in $(i, i + w]$ are pushed to the top of `b` (`pb`), forming a butterfly/hourglass distribution where maximum elements remain near either end of `b`. Stack `b` is then emptied back into `a` by greedily rotating the current maximum index (`size_b - 1`) to the top via the shorter path (`rb` or `rrb`).
* **Push_swap Operation Complexity:** With window width $w \approx c\sqrt{n}$, pushing all elements to `b` takes $O(n\sqrt{n})$ rotations, and retrieving each maximum from `b` searches within a bounded distance from the ends, resulting in $O(n\sqrt{n})$ total operations and $O(n)$ space.

### 4. Complex Strategy — Binary LSD Radix Sort ($O(n \log n)$)
* **Technique:** Processes the zero-based indices bit-by-bit from the least significant bit (`bit = 0`) up to $\lceil \log_2 n \rceil - 1$. In each pass over the $n$ elements in stack `a`, elements with bit `0` are pushed to stack `b` (`pb`), while elements with bit `1` remain in `a` via `ra`. At the end of each pass, all elements in `b` are pushed back to `a` (`pa`).
* **Push_swap Operation Complexity:** Each bit pass performs exactly $n$ inspections (`ra` or `pb`) plus at most $n$ `pa` operations ($\le 2n$ operations per bit). Across $\lceil \log_2 n \rceil$ bits, total operations are bounded by $2n \lceil \log_2 n \rceil \in O(n \log n)$ with $O(n)$ auxiliary space.

### 5. Adaptive Strategy & Disorder Thresholds
Disorder $D \in [0.0, 1.0]$ is computed prior to any stack moves as the ratio of inverted pairs $(i < j \text{ with } a_i > a_j)$ to total pairs $\frac{n(n-1)}{2}$:
* **Low Disorder ($D < 0.2$) $\rightarrow$ Simple ($O(n^2)$):** When fewer than 20% of pairs are inverted, elements are already close to their target positions; simple min-extraction with early `is_sorted` exits avoids full-stack indexing and multi-pass overhead.
* **Medium Disorder ($0.2 \le D < 0.5$) $\rightarrow$ Medium ($O(n\sqrt{n})$):** Partial ordering benefits from range-based chunking, keeping operation counts well below quadratic growth without paying full logarithmic bit-pass overhead.
* **High Disorder ($D \ge 0.5$) $\rightarrow$ Complex ($O(n \log n)$):** Heavily scrambled or near-reversed inputs cause quadratic and range-scanning methods to degrade, whereas LSD radix sort guarantees deterministic $O(n \log n)$ scaling regardless of initial permutation.

---

## Resources

### References
* Donald E. Knuth, *The Art of Computer Programming, Volume 3: Sorting and Searching* — asymptotic complexity and inversion analysis.
* 42 School `Push_swap` Subject Specification (Version 1.2) & 42 Norminette v3/v4 coding standards.
* Visualizer & testing tools: `checker_linux` (42-provided binary) and `valgrind` for heap memory verification.

### AI Usage Disclosure
AI assistance (Gemini) was used during development for the following specific tasks:
* **Code Structure & Norminette Refactoring:** Splitting oversized source files and functions (`main.c`, `creat_list.c`, `sort_small.c`, `split.c`) into modular helper functions adhering to the 42 Norm ($\le 5$ functions per file, $\le 25$ lines per function).
* **Code Review & Debugging:** Identifying edge-case bugs in double-stack operation guards (`op_ss`, `op_rr`, `op_rrr`), small-input handling in `radix_sort`, and `stdout` cleanliness.
* **CLI Integration & Documentation:** Designing the `stderr` benchmark formatter (`bench.c`), strategy flag parser (`parse_args.c`), and structuring this `README.md`.

All generated suggestions were reviewed, tested, and verified by both team members (`aodeh` and `hkhashan`).