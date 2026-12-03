_This project has been created as part of the 42 curriculum by ysalama._

# get_next_line

## Description

A C function that reads a file descriptor one line at a time.

## Mandatory Part

### Requirements

- Return one line per function call.
- Include the terminating `\n` character in the returned line, except when the final line reaches EOF without one.
- Return `NULL` when there is nothing left to read or when an error occurs.
- Support reading from regular files and standard input.
- Preserve unread data between successive calls.
- Read only as much data as necessary to obtain the next line.

### Buffer Size

The buffer size is configurable at compilation using `-D BUFFER_SIZE=n`. If `BUFFER_SIZE` is not specified it defaults to 42.

Example:

Specified BUFFER_SIZE of 512:
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=512 \
get_next_line.c get_next_line_utils.c main.c
```

BUFFER_SIZE defaults to 42:
```bash
cc -Wall -Wextra -Werror \
get_next_line.c get_next_line_utils.c main.c
```

### Usage:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int fd;
    char *line;

    fd = open("file.txt", O_RDONLY);
    if (fd < 0)
        return (1);

    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }

    close(fd);
    return (0);
}
```

### Utility functions:

| Function | Purpose |
| --- | --- |
| ft_strdup | Duplicates a string |
| ft_strchr | Locates a character in a string |
| ft_substr | Extracts a substring |
| ft_strjoin | Joins two strings |
| ft_memcpy | Copies memory |
| cleanup | Frees allocated memory |

## Bonus Part

The bonus restricts the workflow to the following:

- Use only one static variable.
- Support multiple file descriptors simultaneously.
- Preserve the reading state of each file descriptor independently.
- Allow calls to alternate between file descriptors without mixing up their returned lines.

For example, calls can alternate between file descriptors `3`, `4`, and `5` while preserving each descriptor's unread data.

### Bonus Files

```text
get_next_line_bonus.c
get_next_line_bonus.h
get_next_line_utils_bonus.c
```

## Other

### Project Files

```text
get_next_line/
├── get_next_line.c
├── get_next_line.h
├── get_next_line_utils.c
├── get_next_line_bonus.c
├── get_next_line_bonus.h
└── get_next_line_utils_bonus.c
```

### Notes

- Reading binary files is undefined behavior.
- Modifying a file while it is being read, before EOF has been reached, is undefined behavior.

### References

- [Linux `read(2)`](https://man7.org/linux/man-pages/man2/read.2.html): Reading data from file descriptors.
- [Linux `open(2)`](https://man7.org/linux/man-pages/man2/open.2.html): Opening files and obtaining file descriptors.
- [Linux `close(2)`](https://man7.org/linux/man-pages/man2/close.2.html): Closing file descriptors.
- [Linux `stdin(3)`](https://man7.org/linux/man-pages/man3/stdin.3.html): Standard input stream.
- [Static Variables in C](https://en.cppreference.com/w/c/language/storage_duration): Storage duration and static storage.
- [File Descriptors](https://man7.org/linux/man-pages/man2/fd.2.html): Understanding file descriptor concepts.

### AI usage

AI was used to understand file descriptors, find bugs, and helped with making this README.
