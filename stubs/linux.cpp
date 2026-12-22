#include "linux.h"
#include <fcntl.h>
#include <pthread.h>
#include <poll.h>
#include <sys/socket.h>

int msys_oflag_to_linux_oflag(int arg) {
    int flags = 0;
    if (arg & O_WRONLY)
        flags |= 1;
    if (arg & O_RDWR)
        flags |= 2;
    if (arg & O_CREAT)
        flags |= 64;
    if (arg & O_EXCL)
        flags |= 128;
    if (arg & O_NOCTTY)
        flags |= 256;
    if (arg & O_TRUNC)
        flags |= 512;
    if (arg & O_APPEND)
        flags |= 1024;
    if (arg & O_NONBLOCK)
        flags |= 2048;
    if (arg & O_SYNC)
        flags |= 4096;
    if (arg & FASYNC)
        flags |= 8192;
    if (arg & O_DIRECT)
        flags |= 16384;
    if (arg & O_DIRECTORY)
        flags |= 65536;
    if (arg & O_NOFOLLOW)
        flags |= 131072;
    if (arg & O_CLOEXEC)
        flags |= 524288;
    return flags;
}
int linux_oflag_to_msys_oflag(int arg) {
    int flags = 0;
    if (arg & 1)
        flags |= O_WRONLY;
    if (arg & 2)
        flags |= O_RDWR;
    if (arg & 64)
        flags |= O_CREAT;
    if (arg & 128)
        flags |= O_EXCL;
    if (arg & 256)
        flags |= O_NOCTTY;
    if (arg & 512)
        flags |= O_TRUNC;
    if (arg & 1024)
        flags |= O_APPEND;
    if (arg & 2048)
        flags |= O_NONBLOCK;
    if (arg & 4096)
        flags |= O_SYNC;
    if (arg & 8192)
        flags |= FASYNC;
    if (arg & 16384)
        flags |= O_DIRECT;
    if (arg & 65536)
        flags |= O_DIRECTORY;
    if (arg & 131072)
        flags |= O_NOFOLLOW;
    if (arg & 524288)
        flags |= O_CLOEXEC;
    return flags;
}

int msys_flktype_to_linux_flktype(int arg) {
    switch (arg) {
        case F_RDLCK:
            return 0;
        case F_WRLCK:
            return 1;
        case F_UNLCK:
            return 2;
        default:
            return arg;
    }
}
int linux_flktype_to_msys_flktype(int arg) {
    switch (arg) {
        case 0:
            return F_RDLCK;
        case 1:
            return F_WRLCK;
        case 2:
            return F_UNLCK;
        default:
            return arg;
    }
}

int msys_pthread_mutex_type_to_linux_pthread_mutex_type(int arg) {
    switch (arg) {
        case PTHREAD_MUTEX_NORMAL:
            return 0;
        case PTHREAD_MUTEX_RECURSIVE:
            return 1;
        case PTHREAD_MUTEX_ERRORCHECK:
            return 2;
        default:
            return arg;
    }
}
int linux_pthread_mutex_type_to_msys_pthread_mutex_type(int arg) {
    switch (arg) {
        case 0:
            return PTHREAD_MUTEX_NORMAL;
        case 1:
            return PTHREAD_MUTEX_RECURSIVE;
        case 2:
            return PTHREAD_MUTEX_ERRORCHECK;
        case 3:
            return PTHREAD_MUTEX_DEFAULT;
        default:
            return arg;
    }
}

int msys_sighow_to_linux_sighow(int arg) {
    switch (arg)
    {
    case SIG_BLOCK:
        return 0;
    case SIG_UNBLOCK:
        return 1;
    case SIG_SETMASK:
        return 2;
    default:
        return arg;
    }
}
int linux_sighow_to_msys_sighow(int arg) {
switch (arg)
    {
    case 0:
        return SIG_BLOCK;
    case 1:
        return SIG_UNBLOCK;
    case 2:
        return SIG_SETMASK;
    default:
        return arg;
    }
}

int msys_poll_events_to_linux_poll_events(int arg) {
    int events = 0;
    if (arg & POLLIN)
        events |= 1;
    if (arg & POLLPRI)
        events |= 2;
    if (arg & POLLOUT)
        events |= 4;
    if (arg & POLLERR)
        events |= 8;
    if (arg & POLLHUP)
        events |= 16;
    if (arg & POLLNVAL)
        events |= 32;
    if (arg & POLLRDNORM)
        events |= 64;
    if (arg & POLLRDBAND)
        events |= 128;
    if (arg & POLLWRNORM)
        events |= 256;
    if (arg & POLLWRBAND)
        events |= 512;
    return events;
}
int linux_poll_events_to_msys_poll_events(int arg) {
    int events = 0;
    if (arg & 1)
        events |= POLLIN;
    if (arg & 2)
        events |= POLLPRI;
    if (arg & 4)
        events |= POLLOUT;
    if (arg & 8)
        events |= POLLERR;
    if (arg & 16)
        events |= POLLHUP;
    if (arg & 32)
        events |= POLLNVAL;
    if (arg & 64)
        events |= POLLRDNORM;
    if (arg & 128)
        events |= POLLRDBAND;
    if (arg & 256)
        events |= POLLWRNORM;
    if (arg & 512)
        events |= POLLWRBAND;
    return events;
}

int msys_send_recv_flags_to_linux_send_recv_flags(int arg) {
    int flags = 0;
    if (arg & MSG_OOB)
        flags |= 1;
    if (arg & MSG_PEEK)
        flags |= 2;
    if (arg & MSG_DONTROUTE)
        flags |= 4;
    if (arg & MSG_CTRUNC)
        flags |= 8;
    if (arg & MSG_TRUNC)
        flags |= 32;
    if (arg & MSG_DONTWAIT)
        flags |= 64;
    if (arg & MSG_EOR)
        flags |= 128;
    if (arg & MSG_WAITALL)
        flags |= 256;
    if (arg & MSG_NOSIGNAL)
        flags |= 16384;
    return flags;
}
int linux_send_recv_flags_to_msys_send_recv_flags(int arg) {
    int flags = 0;
    if (arg & 1)
        flags |= MSG_OOB;
    if (arg & 2)
        flags |= MSG_PEEK;
    if (arg & 4)
        flags |= MSG_DONTROUTE;
    if (arg & 8)
        flags |= MSG_CTRUNC;
    if (arg & 32)
        flags |= MSG_TRUNC;
    if (arg & 64)
        flags |= MSG_DONTWAIT;
    if (arg & 128)
        flags |= MSG_EOR;
    if (arg & 256)
        flags |= MSG_WAITALL;
    if (arg & 16384)
        flags |= MSG_NOSIGNAL;
    return flags;
}

int msys_sigaction_flags_to_linux_sigaction_flags(int arg) {
    int flags = 0;
    if (arg & SA_NOCLDSTOP)
        flags |= 1;
    // if (arg & SA_NOCLDWAIT)
    //   flags |= 2;
    if (arg & SA_SIGINFO)
        flags |= 4;
    if (arg & SA_ONSTACK)
        flags |= 134217728;
    if (arg & SA_RESTART)
        flags |= 268435456;
    if (arg & SA_NODEFER)
        flags |= 1073741824;
    if (arg & SA_RESETHAND)
        flags |= 2147483648;
    // if (arg & SA_INTERRUPT)
    //    flags |= 536870912;
    return flags;
}
int linux_sigaction_flags_to_msys_sigaction_flags(int arg) {
    int flags = 0;
    if (arg & 1)
        flags |= SA_NOCLDSTOP;
    // if (arg & 2)
    //   flags |= SA_NOCLDWAIT;
    if (arg & 4)
        flags |= SA_SIGINFO;
    if (arg & 134217728)
        flags |= SA_ONSTACK;
    if (arg & 268435456)
        flags |= SA_RESTART;
    if (arg & 1073741824)
        flags |= SA_NODEFER;
    if (arg & 2147483648)
        flags |= SA_RESETHAND;
    // if (arg & 536870912)
    //    flags |= SA_INTERRUPT;
    return flags;
}