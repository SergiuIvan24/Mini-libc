// SPDX-License-Identifier: BSD-3-Clause

#include <sys/stat.h>
#include <internal/types.h>
#include <unistd.h>
#include <internal/syscall.h>
#include <fcntl.h>
#include <errno.h>

#define makedev(x, y) ( \
		(((x)&0xfffff000ULL) << 32) | \
	(((x)&0x00000fffULL) << 8) | \
		(((y)&0xffffff00ULL) << 12) | \
	(((y)&0x000000ffULL)) \
	)

/* Structure describing file characteristics as defined in linux/stat.h */
struct statx {
	uint32_t stx_mask;
	uint32_t stx_blksize;
	uint64_t stx_attributes;
	uint32_t stx_nlink;
	uint32_t stx_uid;
	uint32_t stx_gid;
	uint16_t stx_mode;
	uint16_t pad1;
	uint64_t stx_ino;
	uint64_t stx_size;
	uint64_t stx_blocks;
	uint64_t stx_attributes_mask;
	struct {
		int64_t tv_sec;
		uint32_t tv_nsec;
		int32_t pad;
	} stx_atime, stx_btime, stx_ctime, stx_mtime;
	uint32_t stx_rdev_major;
	uint32_t stx_rdev_minor;
	uint32_t stx_dev_major;
	uint32_t stx_dev_minor;
	uint64_t spare[14];
};

int fstatat_statx(int fd, const char *restrict path, struct stat *restrict st, int flag)
{
	/* TODO: Implement fstatat_statx(). Use statx and makedev above. */
	struct statx statx_buf;
    int ret = syscall(__NR_statx, fd, path, flag, 0, &statx_buf);
    if (ret < 0) {
        return -1;
    }
    st->st_dev = makedev(statx_buf.stx_dev_major, statx_buf.stx_dev_minor);
    st->st_ino = statx_buf.stx_ino;
    st->st_mode = statx_buf.stx_mode;
    st->st_nlink = statx_buf.stx_nlink;
    st->st_uid = statx_buf.stx_uid;
    st->st_gid = statx_buf.stx_gid;
    st->st_size = statx_buf.stx_size;
    st->st_atime = statx_buf.stx_atime.tv_sec;
    st->st_mtime = statx_buf.stx_mtime.tv_sec;
    st->st_ctime = statx_buf.stx_ctime.tv_sec;
    return 0;
}

int fstatat(int fd, const char *restrict path, struct stat *restrict st, int flag)
{
	return fstatat_statx(fd, path, st, flag);
}
