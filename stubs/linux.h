#pragma once
#include <cstdint>

#pragma pack(push, 4)

typedef unsigned long long linux_dev_t;
typedef unsigned long linux_ino_t;
typedef unsigned int linux_mode_t;
typedef unsigned int linux_nlink_t;
typedef unsigned int linux_uid_t;
typedef unsigned int linux_gid_t;

typedef long linux_off_t;
typedef long linux_blksize_t;
typedef long linux_blkcnt_t;
typedef long linux_time_t;

typedef unsigned long long linux_ino64_t;
typedef signed long long linux_blkcnt64_t;
typedef signed long long linux_off64_t;

typedef int linux_pid_t;

typedef unsigned int linux_socklen_t;

struct linux_timespec {
    linux_time_t tv_sec;
    unsigned long int tv_nsec;
};
static_assert(sizeof(linux_timespec) == 8, "size mismatch");

struct linux_stat
{
    linux_dev_t st_dev;
    unsigned short int __pad1;
    linux_ino_t st_ino;
    linux_mode_t st_mode;
    linux_nlink_t st_nlink;
    linux_uid_t st_uid;
    linux_gid_t st_gid;
    linux_dev_t st_rdev;
    unsigned short int __pad2;
    linux_off_t st_size;
    linux_blksize_t st_blksize;
    linux_blkcnt_t st_blocks;
    linux_timespec st_atim;
    linux_timespec st_mtim;
    linux_timespec st_ctim;
#ifndef __USE_FILE_OFFSET64
    unsigned long int __glibc_reserved4;
    unsigned long int __glibc_reserved5;
#else
    __ino64_t st_ino;			/* File serial number.	*/
#endif
};
static_assert(sizeof(linux_stat) == 88, "size mismatch");

struct linux_stat64
{
    linux_dev_t st_dev;
    unsigned int __pad1;
    linux_ino_t __st_ino;
    linux_mode_t st_mode;
    linux_nlink_t st_nlink;
    linux_uid_t st_uid;	
    linux_gid_t st_gid;
    linux_dev_t st_rdev;
    unsigned int __pad2;
    linux_off64_t st_size;
    linux_blksize_t st_blksize;
    linux_blkcnt64_t st_blocks;
    linux_timespec st_atim;
    linux_timespec st_mtim;
    linux_timespec st_ctim;
    linux_ino64_t st_ino;
};
static_assert(sizeof(linux_stat64) == 96, "size mismatch");

struct linux_dirent
{
    linux_ino_t d_ino;
    linux_off_t d_off;
    unsigned short int d_reclen;
    unsigned char d_type;
    char d_name[256];
};
static_assert(sizeof(linux_dirent) == 268, "size mismatch");

struct linux_dirent64
{
    linux_ino64_t d_ino;
    linux_off64_t d_offset;
    unsigned short int d_reclen;
    unsigned char d_type;
    char d_name[256];
};
static_assert(sizeof(linux_dirent64) == 276, "size mismatch");

struct linux_flock
{
    short l_type;
    short l_whence;
    long l_start;
    long l_len;
    int l_pid;
};

struct linux_flock64
{
    short int l_type;
    short int l_whence;
    linux_off64_t l_start;
    linux_off64_t l_len;
    linux_pid_t l_pid;
};

static_assert(sizeof(struct linux_flock) == 16, "size mismatch");
static_assert(sizeof(struct linux_flock64) == 24, "size mismatch");

struct linux_pollfd
{
    int fd;
    short events;
    short revents;
};
static_assert(sizeof(linux_pollfd) == 8, "size mismatch");

struct linux_epoll_event
{
    uint32_t events;
    char data[8];
};
static_assert(sizeof(linux_epoll_event) == 12, "size mismatch");

struct linux_tls_index
{
    unsigned long int ti_module;
    unsigned long int ti_offset;
};
static_assert(sizeof(linux_tls_index) == 8, "size mismatch");

struct linux_addrinfo
{
    int ai_flags;
    int ai_family;
    int ai_socktype;
    int ai_protocol;
    linux_socklen_t ai_addrlen;
    struct sockaddr *ai_addr;
    char *ai_canonname;
    linux_addrinfo *ai_next;
};
static_assert(sizeof(linux_addrinfo) == 32, "size mismatch");

struct linux_hostent
{
    char *h_name;
    char **h_aliases;
    int h_addrtype;
    int h_length;
    char **h_addr_list;
};
static_assert(sizeof(linux_hostent) == 20, "size mismatch");

struct linux_servent
{
    char *s_name;
    char **s_aliases;
    int s_port;
    char *s_proto;
};
static_assert(sizeof(linux_servent) == 16, "size mismatch");

struct linux_sigset_t {
    unsigned long int data[32];
};

struct linux_sigaction
{
    union {
        void (*sa_handler)(int);
        void (*sa_sigaction) (int, void *, void *);
    };
    linux_sigset_t sa_mask;
    int sa_flags;
    void (*sa_restorer) (void);
};
static_assert(sizeof(linux_sigaction) == 140, "size mismatch");

#pragma pack(pop)

int msys_oflag_to_linux_oflag(int arg);
int linux_oflag_to_msys_oflag(int arg);

int msys_flktype_to_linux_flktype(int arg);
int linux_flktype_to_msys_flktype(int arg);

int msys_pthread_mutex_type_to_linux_pthread_mutex_type(int arg);
int linux_pthread_mutex_type_to_msys_pthread_mutex_type(int arg);

int msys_sighow_to_linux_sighow(int arg);
int linux_sighow_to_msys_sighow(int arg);

int msys_poll_events_to_linux_poll_events(int arg);
int linux_poll_events_to_msys_poll_events(int arg);

int msys_send_recv_flags_to_linux_send_recv_flags(int arg);
int linux_send_recv_flags_to_msys_send_recv_flags(int arg);

int msys_sigaction_flags_to_linux_sigaction_flags(int arg);
int linux_sigaction_flags_to_msys_sigaction_flags(int arg);