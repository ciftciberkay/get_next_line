*This project has been created as part of the 42 curriculum by beciftci.*

# Get Next Line

## Description

`get_next_line(int fd)` reads one line from an open file descriptor per call. It keeps unread bytes for the next call, includes the newline when present, and returns `NULL` at end of file or on error. Free each returned line when you finish using it. Read one descriptor at a time with this implementation.

## Instructions

Include [get_next_line.h](./get_next_line.h) in your own `main.c`. Compile the driver with both source files.

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o demo
```

The header defaults to a `BUFFER_SIZE` of 42 bytes. Set a different positive size with the compiler flag above.

## Algorithm

A zero-byte `read` checks the descriptor. A fixed static array holds one input block. An index and a count track the unread bytes. When the block runs out, `read` refills it with up to `BUFFER_SIZE` bytes.

The function appends each byte to the result and checks it for a newline. It returns immediately after appending a newline. Unread bytes stay in the input array for the next call. At EOF, any accumulated bytes form the final line.

The result capacity doubles when needed. This keeps total copying linear in the line length, even with `BUFFER_SIZE=1`. On a read or allocation error, the function frees the partial line, discards buffered bytes, and returns `NULL`.

## Resources

- Linux manual pages for [reading file descriptors](https://man7.org/linux/man-pages/man2/read.2.html) and [allocating and freeing memory](https://man7.org/linux/man-pages/man3/malloc.3.html).
- Codex reviewed and revised the mandatory implementation and README. It also ran Ubuntu tests for line handling, allocation failures, and memory cleanup.
