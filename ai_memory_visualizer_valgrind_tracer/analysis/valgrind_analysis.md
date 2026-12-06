# Valgrind Analysis

## aliasing_example.c

Command used:
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./aliasing_example

Valgrind found 3 errors. All of them are use-after-free. There are no memory leaks.

### Error 1
**Valgrind said:** Invalid read of size 4 at line 42. 8 bytes inside a block of size 20 free'd.
**Type:** Invalid read (use-after-free)
**Memory involved:** The heap block made by malloc on line 12. It holds 5 ints (20 bytes). 8 bytes in is b[2].
**Why it happened:** The block gets freed on line 38. b still has the old address, so line 42 reads from memory we already gave back.

### Error 2
**Valgrind said:** Invalid write of size 4 at line 44. 12 bytes inside a block of size 20 free'd.
**Type:** Invalid write (use-after-free)
**Memory involved:** The same heap block. 12 bytes in is b[3].
**Why it happened:** Line 44 puts 1234 into b[3] after the block was freed. This is the worst one, because it changes memory we don't own any more.

### Error 3
**Valgrind said:** Invalid read of size 4 at line 45. 12 bytes inside a block of size 20 free'd.
**Type:** Invalid read (use-after-free)
**Memory involved:** The same heap block, b[3].
**Why it happened:** Line 45 reads b[3] to print it, but the block is already freed.

## AI Corrections

**What the AI said:**
It showed the heap block as [10] [20] [22] [40] [50].

**Why it was wrong:**
The AI only saw a[2]=22 in the output and guessed the other values.
It never checked the code.

**Correction:**
The code sets arr[i] = i * 11, so the block holds [0, 11, 22, 33, 44].
This matches my memory map from Task 1.

---

## heap_example.c

Command used:
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./heap_example

Valgrind found 1 error: a memory leak. There are no invalid reads or writes.

### Error 1
**Valgrind said:** 6 bytes in 1 blocks are definitely lost. Made by malloc at line 21, called from line 51.
**Type:** Memory leak, definitely lost (leak due to lost ownership)
**Memory involved:** alice's name, the string "Alice" (5 letters + '\0' = 6 bytes), made by malloc on line 21.
**Why it happened:** person_free_partial (line 69 → line 41) only frees the Person struct. It never
frees p->name first. The only pointer to the name was stored inside the struct, so once the struct
is freed, nothing points to the name any more. The program can never free it.

## AI Corrections

**What the AI said:**
"The stack trace points to person_new() on line 21 as the place to investigate."

**Why it was wrong:**
Line 21 is where the memory was made, not where the bug is. Valgrind shows where
leaked memory was allocated, not where it was lost. The malloc on line 21 works fine.

**Correction:**
The bug is in person_free_partial (line 41, called from line 69). It frees alice's
struct but not alice->name. The only pointer to the name was inside the struct, so
once the struct is freed, the name can never be freed. The fix is to free p->name
before free(p), the same way bob is freed on lines 66–67.
