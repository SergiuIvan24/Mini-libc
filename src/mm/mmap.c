// SPDX-License-Identifier: BSD-3-Clause

#include <sys/mman.h>
#include <errno.h>
#include <internal/syscall.h>

void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset)
{
    /* Perform the mmap syscall */
    long result = syscall(__NR_mmap, addr, length, prot, flags, fd, offset);

    if (result < 0) {
        errno = -result;
        return MAP_FAILED;
    }

    return (void *)result;
}


void *mremap(void *old_address, size_t old_size, size_t new_size, int flags)
{
	/* TODO: Implement mremap(). */
	void *ptr = (void*)syscall(__NR_mremap, old_address, old_size, new_size, flags);
	return ptr;
}

int munmap(void *addr, size_t length)
{
	/* TODO: Implement munmap(). */
	int res = syscall(__NR_munmap, addr, length);
	return res;
}
