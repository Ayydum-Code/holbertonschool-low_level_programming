# Crash Report: crash_example.c

## 1. Description of the crash
The program prints:

crash_example: deterministic NULL dereference (segmentation fault)
  requesting n=0
Segmentation fault

It crashes every time it runs. The line "nums[0]=..." (line 34) is never printed,
so the crash happens before that.

## 2. Root cause
1. Line 25: n is set to 0.
2. Line 30: allocate_numbers(0) is called.
3. Lines 9–10: n <= 0 is true, so the function returns NULL. malloc is never called.
4. Line 30: nums is set to NULL.
5. Line 32: nums[0] = 42 tries to write to address 0.
6. The operating system blocks this and stops the program (segmentation fault).

main never checks whether nums is NULL before using it.

## 3. Why the memory access is invalid
- Line 32 tries to write one int (4 bytes) to address 0. That's the access that crashes.
- nums lives on the stack, inside main. Using nums itself is fine.
- The problem is what nums holds: NULL (address 0).
- Address 0 isn't on the stack or the heap. It's memory no program is allowed to use.
- There's no heap memory involved at all, because allocate_numbers returned before malloc was called.

## 4. AI suggestions

**What the AI said:**
n = 0 causes a NULL pointer, maybe because malloc failed.
Fix: check n == 0 in main, call malloc, then check for NULL.

**Correct:**
- It's a NULL pointer crash caused by n = 0.
- Checking for NULL before using a pointer is the right fix.

**Wrong:**
- malloc never runs. The function returns NULL on line 10, before malloc.
- Its example code was made up.
- Its fix wouldn't compile with our Makefile.
- Only a NULL check after line 30 is needed, not a rewrite.
