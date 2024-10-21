// SPDX-License-Identifier: BSD-3-Clause

#include <fcntl.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>

int open(const char *filename, int flags, ...)
{
	/* TODO: Implement open system call. */
	int ret = syscall(__NR_open, filename, flags);

    if (ret < 0 && ((flags & O_CREAT) != 0)) {
        va_list args;
        va_start(args, flags);
        mode_t mode = va_arg(args, mode_t);
        va_end(args);
        ret = syscall(__NR_open, filename, flags, mode);
    }

    if (ret < 0) {
        errno = -ret;
        return -1;
    }

    return ret;
}
