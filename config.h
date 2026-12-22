#pragma once

// whether to base address later
//#define ALLOC_LATER

#define MEMORY_ALIGN 0x1000

// FIXME: this is a hacky fix for mt4
#define CUSTOM_STACK
#define CUSTOM_STACK_SIZE 8388608

// Shit slow epoll implementation
#define SHIT_EPOLL

#define MUTEX_CHECK

// enable dlopen implemntation
//#define DLOPEN

// File whitelisting/sandboxing
#define AGGRESIVE_FILE_CHECK
#define AGGRESIVE_FILE_CHECK_ERRNO ENOENT

// Debug
#define SOCKET_DEBUG

// Redirects /tmp to a folder in local directory, useful for 3dx+
#define ENV_REDIRECTION

//#define USE_MSYS_JMPBUF