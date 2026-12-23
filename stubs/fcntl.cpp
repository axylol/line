#include "fcntl.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdarg.h>
#include <errno.h>
#include <unistd.h>
#include <string.h>
#include <mqueue.h>
#include "../config.h"
#include "../whitelist.h"
#include <limits.h>

#include "linux.h"

int jmp_fcntl(int fd, int op, ...)
{
    switch (op)
    {
    case 1:
        return fcntl(fd, F_GETFD);
    case 2:
    {
        va_list arg;
        va_start(arg, op);
        int flags = va_arg(arg, int);
        va_end(arg);

        return fcntl(fd, F_SETFD, flags);
    }
    case 3:
    {
        int ret = fcntl(fd, F_GETFL);
        if (ret < 0)
        {
            printf("fcntl F_GETFL error fd=%d errno=%d\n", fd, errno);
            return ret;
        }
        return msys_oflag_to_linux_oflag(ret);
    }
    case 4:
    {
        va_list arg;
        va_start(arg, op);
        int flags = va_arg(arg, int);
        va_end(arg);

        int ret = fcntl(fd, F_SETFL, linux_oflag_to_msys_oflag(flags));
        if (ret < 0)
            printf("fcntl F_SETFL error fd=%d errno=%d\n", fd, errno);
        return ret;
    }
    case 5: // F_GETLK
    {
        va_list arg;
        va_start(arg, op);
        linux_flock *fl = va_arg(arg, linux_flock *);
        va_end(arg);

        struct flock temp;
        memset(&temp, 0, sizeof(temp));
        temp.l_type = linux_flktype_to_msys_flktype(fl->l_type);
        temp.l_whence = fl->l_whence;

        int ret = fcntl(fd, F_GETLK, &temp);
        if (ret < 0)
            return ret;

        fl->l_type = msys_flktype_to_linux_flktype(temp.l_type);
        fl->l_whence = temp.l_whence;
        fl->l_start = temp.l_start;
        fl->l_len = temp.l_len;
        fl->l_pid = temp.l_pid;

        return ret;
    }
    case 6:
    {
        va_list arg;
        va_start(arg, op);
        linux_flock *fl = va_arg(arg, linux_flock *);
        va_end(arg);

        struct flock temp;
        memset(&temp, 0, sizeof(temp));
        temp.l_type = linux_flktype_to_msys_flktype(fl->l_type);
        temp.l_whence = fl->l_whence;
        temp.l_start = fl->l_start;
        temp.l_len = fl->l_len;
        temp.l_pid = fl->l_pid;

        return fcntl(fd, F_SETLK, &temp);
    }
    case 8:
    {
        va_list arg;
        va_start(arg, op);
        int id = va_arg(arg, int);
        va_end(arg);
        return fcntl(fd, F_SETOWN, id);
    }
    case 9:
        return fcntl(fd, F_GETOWN);
    case 12: // F_GETLK64
    {
        va_list arg;
        va_start(arg, op);
        linux_flock64 *fl = va_arg(arg, linux_flock64 *);
        va_end(arg);

        struct flock temp;
        memset(&temp, 0, sizeof(temp));
        temp.l_type = linux_flktype_to_msys_flktype(fl->l_type);
        temp.l_whence = fl->l_whence;

        int ret = fcntl(fd, F_GETLK, &temp);
        if (ret < 0)
            return ret;

        fl->l_type = msys_flktype_to_linux_flktype(temp.l_type);
        fl->l_whence = temp.l_whence;
        fl->l_start = temp.l_start;
        fl->l_len = temp.l_len;
        fl->l_pid = temp.l_pid;

        return ret;
    }
    case 13: // F_SETLK64
    {
        va_list arg;
        va_start(arg, op);
        linux_flock64 *fl = va_arg(arg, linux_flock64 *);
        va_end(arg);

        struct flock temp;
        memset(&temp, 0, sizeof(temp));
        temp.l_type = linux_flktype_to_msys_flktype(fl->l_type);
        temp.l_whence = fl->l_whence;
        temp.l_start = fl->l_start;
        temp.l_len = fl->l_len;
        temp.l_pid = fl->l_pid;

        return fcntl(fd, F_SETLK, &temp);
    }
    default:
    {
        printf("Untranslated fcntl %d\n", op);

        int ret = fcntl(fd, op);
        if (ret == -1)
            printf("fcntl error %d %d\n", op, errno);
        return ret;
    }
    }
}

int jmp_open(const char *_file, int oflag, ...)
{
#ifdef ENV_REDIRECTION
    char file[PATH_MAX];
    fixPathIfNeeded(file, _file);
#else
    const char *file = _file;
#endif
#ifdef AGGRESIVE_FILE_CHECK
    if (!isPathWhitelisted(file))
    {
        errno = AGGRESIVE_FILE_CHECK_ERRNO;
        return -1;
    }
#endif

    int flags = linux_oflag_to_msys_oflag(oflag);
    if (flags & O_CREAT)
    {
        // O_CREAT is broken, returns fd 0 for some reason
        // hacky ass fix

        va_list arg;
        va_start(arg, oflag);
        int mode = va_arg(arg, int);
        va_end(arg);

        FILE *f = fopen(file, "r");
        if (!f)
        {
            creat(file, mode);
        }
        else
        {
            fclose(f);
        }

        flags &= ~O_CREAT;
    }

    return open(file, flags);
}

int jmp_open64(const char *_file, int oflag, ...)
{
#ifdef ENV_REDIRECTION
    char file[PATH_MAX];
    fixPathIfNeeded(file, _file);
#else
    const char *file = _file;
#endif
#ifdef AGGRESIVE_FILE_CHECK
    if (!isPathWhitelisted(file))
    {
        errno = AGGRESIVE_FILE_CHECK_ERRNO;
        return -1;
    }
#endif

    int flags = linux_oflag_to_msys_oflag(oflag);
    if (flags & O_CREAT)
    {
        // O_CREAT is broken, returns fd 0 for some reason
        // hacky ass fix

        va_list arg;
        va_start(arg, oflag);
        int mode = va_arg(arg, int);
        va_end(arg);

        FILE *f = fopen(file, "r");
        if (!f)
        {
            creat(file, mode);
        }
        else
        {
            fclose(f);
        }

        flags &= ~O_CREAT;
    }

    return open(file, flags);
}

int jmp___open_2(const char *file, int oflag)
{
    return jmp_open(file, oflag);
}

int jmp_creat(const char *_name, mode_t mode)
{
#ifdef ENV_REDIRECTION
    char name[PATH_MAX];
    fixPathIfNeeded(name, _name);
#else
    const char *name = _name;
#endif
#ifdef AGGRESIVE_FILE_CHECK
    if (!isPathWhitelisted(name))
    {
        errno = AGGRESIVE_FILE_CHECK_ERRNO;
        return -1;
    }
#endif
    return creat(name, mode);
}

Stubs GetFcntlStubs()
{
    return {
        DEF_STUB(fcntl),

        DEF_STUB(open),
        DEF_STUB(open64),
        DEF_STUB(__open_2),

        DEF_STUB(creat),
    };
}