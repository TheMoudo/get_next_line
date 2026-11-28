*This project has been created as part of the 42 curriculum by mzbair.*

# Get Next Line

## Description

**Get Next Line** is a 42 curriculum project that focuses on implementing a C function, `get_next_line()`, capable of reading and returning one line at a time from a given file descriptor.

The primary goal of this project is to introduce and master **static variables** in C, along with dynamic memory management (`malloc` and `free`) and low-level file I/O using the `read()` system call.

### Features
- **Mandatory part:** Reads a file or standard input (`stdin`) line by line, returning each line including the terminating `\n` character (except at EOF if no newline is present), and returns `NULL` when there is nothing left to read or if an error occurs.
- **Bonus part:** Manages multiple file descriptors simultaneously using a single static variable, preserving the reading state of each file descriptor independently.

### Project Files
- **Mandatory:** `get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h`
- **Bonus:** `get_next_line_bonus.c`, `get_next_line_utils_bonus.c`, `get_next_line_bonus.h`

---

## Instructions

### Compilation

Just compile it directly with `cc` alongside your test file (e.g., `main.c`). You can define the buffer size at compile time using the `-D BUFFER_SIZE=n` flag, or omit it to use the default value defined in the header file.

**Mandatory part:**
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

**Bonus part (multiple file descriptors):**
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
```

**Without `-D BUFFER_SIZE` (uses default buffer size):**
```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -o gnl
```

Then run the compiled executable:
```bash
./gnl
```

---

## Algorithm Explanation and Justification

### Selected Algorithm: Static Stash Buffer

Because `read()` reads a fixed number of bytes (`BUFFER_SIZE`) rather than stopping at newline characters, a single `read()` call may return a partial line, an exact line, or multiple lines at once. To handle this efficiently without reading the entire file into memory, the implementation uses a **static variable (saved_buffer)** approach:

1. **Input Validation:** Check if `fd < 0` or `BUFFER_SIZE <= 0`. If invalid, return `NULL`.
2. **Reading & Accumulating:** Allocate a temporary buffer of size `BUFFER_SIZE + 1`. Repeatedly call `read(fd, buffer, BUFFER_SIZE)` and append the newly read bytes to the `static` variable until either a newline character (`\n`) is found in the stash or `read()` reaches EOF or encounters an error (`-1`).
3. **Line Extraction:** Once a `\n` or EOF is reached, extract the substring from the beginning of the static variable up to and including the `\n` (or EOF) to return as the current line.
4. **Updating the saved_buffer:** Save any remaining characters after the `\n` back into the `static` for the next function call, and free the old memory to prevent leaks. If no characters remain, free it and set it to `NULL`.
5. **Bonus (Multiple File Descriptors):** Instead of a single `static char *stash`, the bonus version uses a single static array of pointers (`static char *stash[OPEN_MAX]` or a fixed limit like `1024`), indexing directly by the file descriptor `fd`. This allows switching between different file descriptors on every call without losing track of each descriptor's reading state.

### Justification
- **Minimal Reading:** Reading stops as soon as a newline is detected, avoiding unnecessary `read()` calls and preventing the entire file from being loaded into memory at once.
- **Handles Any `BUFFER_SIZE`:** Works reliably whether `BUFFER_SIZE` is `1`, `42`, or `10000000`, because the buffer is heap-allocated rather than stack-allocated (preventing stack overflow on large buffer sizes).

---

## Resources

### References
- `man 2 read` — Linux Programmer's Manual for the `read()` system call.
- [Static Variables in C (GeeksforGeeks)](https://www.geeksforgeeks.org/static-variables-in-c/) — Overview of lifetime and scope of static variables.
- [File Descriptors in Unix/Linux](https://www.codequoi.com/en/handling-a-file-by-its-descriptor-in-c/) — File descriptor

### AI Usage
AI was used purely as an explanatory learning tool in this project, in accordance with the 42 AI Instructions. It was consulted to clarify foundational concepts. all reasoning and implementation were developed independently to build strong programming foundations.