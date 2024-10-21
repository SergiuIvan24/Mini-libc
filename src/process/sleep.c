
#include <unistd.h>
#include <internal/syscall.h>
#include <time.h>
#include <errno.h>

unsigned int sleep(unsigned int seconds) {
    struct timespec cerut;
    struct timespec ramas;

    cerut.tv_sec = seconds;
    cerut.tv_nsec = 0;

    if (nanosleep(&cerut, &ramas) == -1) {
        if (errno == EINTR) {
            if (ramas.tv_nsec > 0){
                return ramas.tv_sec + ramas.tv_nsec;
            }else{
                return ramas.tv_sec;
            }
        } else {
            return 0;
        }
    }
    return 0;
}
