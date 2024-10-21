// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>

off_t lseek(int fd, off_t offset, int whence)
{
	/* TODO: Implement lseek(). */
	int poz = syscall(__NR_lseek, fd, offset, whence);
	if(poz < 0){
		errno = -poz;
		return -1;
	}
	return poz;
}
