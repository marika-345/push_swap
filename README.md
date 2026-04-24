*This project has been created as part of the 42 curriculum by mgumberi.*

# push_swap

## Description

push_swap is a sorting algorithm project where the goal is to sort a stack of integers using a limited set of operations, with the fewest moves possible.

The program receives a list of integers as arguments (representing stack `a`), and outputs a sequence of instructions to sort them in ascending order. A second stack `b` is used as auxiliary storage. The only allowed operations are:

| Operation | Effect |
|-----------|--------|
| `sa` | Swap the first two elements of stack `a` |
| `sb` | Swap the first two elements of stack `b` |
| `ss` | `sa` and `sb` simultaneously |
| `pa` | Push the top element of `b` onto `a` |
| `pb` | Push the top element of `a` onto `b` |
| `ra` | Rotate stack `a` upward (first element becomes last) |
| `rb` | Rotate stack `b` upward (first element becomes last) |
| `rr` | `ra` and `rb` simultaneously |
| `rra` | Reverse rotate stack `a` (last element becomes first) |
| `rrb` | Reverse rotate stack `b` (last element becomes first) |
| `rrr` | `rra` and `rrb` simultaneously |

### Algorithm choices

- **2 elements**: a single `sa` if not sorted.
- **3 elements**: move the maximum to the bottom with rotate, then swap if needed.
- **4-5 elements**: push the smallest elements to `b`, sort the remaining 3 in `a`, then push back.
- **6+ elements (Turkish algorithm)**:
  1. Assign each value a rank index (0 to n-1).
  2. Push elements from `a` to `b` in a smart order: elements with index below the median go first; among those, elements in the lowest quarter get rotated to the bottom of `b` to keep it roughly sorted in descending order.
  3. Sort the 3 remaining elements in `a`.
  4. For each element in `b`, calculate the cost (number of rotations) to insert it at its correct position in `a`. Pick the cheapest move each time. When both stacks need to rotate in the same direction, use `rr` or `rrr` to save operations.
  5. After all elements are back in `a`, rotate the stack so the minimum is on top.

### Performance

| Input size | Operations (average) | Target |
|------------|---------------------|--------|
| 100 | ~550-590 | < 700 |
| 500 | ~4200-4700 | <= 5500 |

## Instructions

### Compilation

```bash
make
```

This compiles the `libft` library first, then the project with `-Wall -Wextra -Werror`.

The Makefile supports the following rules:
- `make` / `make all` - build the project
- `make clean` - remove object files
- `make fclean` - remove object files and the binary
- `make re` - full rebuild

### Execution

```bash
./push_swap 4 67 3 87 23
```

Or with a quoted string:

```bash
./push_swap "4 67 3 87 23"
```

### Verify the output

You can count the number of operations:

```bash
ARG="4 67 3 87 23"; ./push_swap $ARG | wc -l
```

And verify correctness with the checker:

```bash
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_OS $ARG
```

### Error handling

The program prints `Error` to stderr and exits with code 1 for:
- Non-integer arguments (e.g. `./push_swap 1 two 3`)
- Values outside INT_MIN..INT_MAX range
- Duplicate values
- Empty string arguments

If no arguments are given, the program outputs nothing and returns 0.

## Project structure

```
push_swap/
├── Makefile
├── includes/push_swap.h
├── libft/
└── src/
    ├── main.c              Entry point, selects sort by size
    ├── parse.c             Argument parsing, duplicate check
    ├── parse_utils.c       ft_atol, is_valid_int_str
    ├── stack_init.c        stack_new, stack_add_bottom
    ├── stack_utils.c       stack_size, is_sorted, get_last, get_min_pos
    ├── swap.c              sa, sb, ss
    ├── push.c              pa, pb
    ├── rotate.c            ra, rb, rr
    ├── reverse_rotate.c    rra, rrb, rrr
    ├── sort_small.c        Sort for 2, 3, 4, 5 elements
    ├── sort_big.c          Turkish algorithm for 6+ elements
    ├── index.c             Assign rank indices 0..n-1
    ├── target.c            Find target positions in A for B elements
    ├── cost.c              Calculate rotation costs, find cheapest
    ├── move.c              Execute moves with rr/rrr optimization
    └── free.c              free_stack, error_exit
```

## Resources

### References

- [Push_swap tutorial (medium)](https://medium.com/@ayogun/push-swap-c1f5d2d41e97) - Overview of the Turkish algorithm approach
- [Sorting algorithm - Wikipedia](https://en.wikipedia.org/wiki/Sorting_algorithm) - General background on sorting and complexity
- [Stack (abstract data type) - Wikipedia](https://en.wikipedia.org/wiki/Stack_(abstract_data_type)) - Understanding the stack data structure
- [Linked list implementation in C](https://www.learn-c.org/en/Linked_lists) - Singly linked list fundamentals

### AI usage

AI tools were used as a support resource during development:
- **Research**: Understanding the Turkish algorithm approach and sorting complexity concepts.
- **Debugging**: Identifying edge cases and fixing bugs.
- **Documentation**: Assistance with structuring this README file.

All code was reviewed, tested, and is fully understood by the author.
