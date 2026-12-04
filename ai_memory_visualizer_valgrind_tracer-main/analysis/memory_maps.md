# Memory Maps

## stack_example.c

Key points: walk_stack goes down depth 0 → 1 → 2 → 3, then comes back up 3 → 2 → 1 → 0.
At each depth, dump_frame is called twice: once at [enter] and once at [exit].

### Stack
There are two functions, and each one gets its own stack frame when it's called.

**walk_stack frames (one per depth)**
| depth | marker | address of marker |
|-------|--------|-------------------|
| 0 | 0  | 0x7fffdcf68fb4 |
| 1 | 10 | 0x7fffdcf68f84 |
| 2 | 20 | 0x7fffdcf68f54 |
| 3 | 30 | 0x7fffdcf68f24 |

**dump_frame frames (a new one each time it's called)**
| depth | local_int | address of local_int | local_buf[0] |
|-------|-----------|----------------------|--------------|
| 0 | 100 | 0x7fffdcf68f64 | A |
| 1 | 101 | 0x7fffdcf68f34 | B |
| 2 | 102 | 0x7fffdcf68f04 | C |
| 3 | 103 | 0x7fffdcf68ed4 | D |

Each deeper call is 48 bytes lower in memory, so the stack grows downward.

### Heap
- No heap memory. There's no malloc, so everything is on the stack.

### Pointers
- p_local holds the address of local_int (the addresses match every time)
- Both are in the same dump_frame call

### Lifetimes
- **marker** lives in walk_stack. It's kept until that depth's [exit].
- **local_int, local_buf, p_local** live in dump_frame. They're deleted as soon as dump_frame finishes printing.
- At [exit], dump_frame is called again and makes new copies. The values match because they're worked out from depth again.
- The addresses match too, because the new call uses the same spot on the stack.
- Frames finish in reverse order (3 → 2 → 1 → 0): last in, first out.


**What the AI said:**
All the variables (local_int, p_local, local_buf, marker) are in one stack frame per depth.
The values are the same at [exit] as at [enter] because they were kept the whole time.

**Why it was wrong:**
The variables are in two different functions:
- marker is in walk_stack
- local_int, local_buf and p_local are in dump_frame

dump_frame finishes and its variables are deleted straight after it prints.
At [exit], dump_frame is called again and makes new variables.
They have the same values because they're worked out from depth again, not because they were kept.

**Correction:**
- walk_stack: holds marker. Stays alive until that depth exits.
- dump_frame: holds local_int, local_buf, p_local. Made new each time it's called, deleted when it finishes.
- Only marker is kept the whole time. The others are made twice (once at [enter], once at [exit]).
---

## aliasing_example.c

### Stack
variable a: 0x64cf295f6420 (points to heap block)
variable b: 0x64cf295f6420 (points to heap block)

### Heap
- Block created at line 12 by malloc
- Size: 5 ints (20 bytes)
- Contents: 5 ints, each set to i * 11 → [0, 11, 22, 33, 44]
- Pointed to by: arr initially then a then b
- Freed at line 38

### Aliasing
- a and b both hold 0x64cf295f6420, so they point to the same heap block
- free(a) at line 38 frees the block, but doesn't change a or b
- After line 38, b is dangling: it still holds the address, but the memory is no longer valid
- Lines 42 onwards use b after the free (use-after-free)

### Lifetimes
- i, arr: born in make_numbers, die in make_numbers
- the heap block: born line 12 (malloc), dies 38 (free)
- a, b, n: born line 24-26, die line 47
- Problem: between line 38 - 46, the block (a) is free'd which leaves the b variable with the address, but its not valid memory.
  when b is used again, as the memory is no longer valid - it uses garbage memory instead hence "reading b[2]=1403084999"

**What the AI said:**
ChatGPT wrote:

1. Program starts
a = NULL, b = NULL, n = 5

2. make_numbers() called
New stack frame created with i and arr.

3. malloc() allocates memory
20 bytes reserved on heap.

4. Array initialized
Heap: [0, 11, 22, 33, 44]

5. Function returns
a receives the heap address.

6. b = a
Aliasing: a and b point to the same array.

7. free(a)
Heap allocation released. Both pointers become dangling.

8. Read b[2]
Use-after-free: invalid read.

9. Write b[3]
Use-after-free: invalid write.

**Why it was wrong:**
although identfying the main problem with dangling pointers, it didnt address that i and arr are destroyed upon return.

**Correction:**
Step 5: make_numbers returns. i and arr no longer exist.
The heap block is unaffected, and its address is copied into a
in main before arr disappears.
---

