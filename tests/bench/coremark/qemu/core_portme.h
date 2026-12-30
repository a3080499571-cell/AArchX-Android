/* CoreMark port for a freestanding x86_64 Linux ELF under qemu-x86_64:
   clock_gettime and exit are raw syscalls, output is CoreMark's own ee_printf
   writing to fd 1.  Same algorithms and same seeds as the Mach-O guest build. */
#pragma once
#include <stdint.h>
#include <stddef.h>

#define HAS_FLOAT 1
#define HAS_TIME_H 0
#define USE_CLOCK 0
#define HAS_STDIO 0
#define HAS_PRINTF 0
#define COMPILER_VERSION "clang"
#define COMPILER_FLAGS "-O2"
#define MEM_LOCATION "STATIC"
#define MEM_METHOD MEM_STATIC
#define SEED_METHOD SEED_VOLATILE
#define MAIN_HAS_NOARGC 1
#define MAIN_HAS_NORETURN 0
#define MULTITHREAD 1
#define USE_PTHREAD 0
#define USE_FORK 0
#define USE_SOCKET 0
#define PROFILE_RUN 0
#define PERFORMANCE_RUN 1
#define VALIDATION_RUN 1
#ifndef ITERATIONS
#define ITERATIONS 1000
#endif

typedef int16_t ee_s16;
typedef int32_t ee_s32;
typedef int64_t ee_s64;
typedef uint16_t ee_u16;
typedef uint32_t ee_u32;
typedef uint64_t ee_u64;
typedef int8_t ee_s8;
typedef uint8_t ee_u8;
typedef unsigned long ee_ptr_int;
typedef size_t ee_size_t;
#define NULL ((void *)0)
#define align_mem(x) (void *)(4 + (((ee_ptr_int)(x)-1) & ~3))

typedef uint64_t CORE_TICKS;
typedef struct CORE_PORTABLE_S { ee_u8 portable_id; } core_portable;
void portable_init(core_portable *p, int *argc, char *argv[]);
void portable_fini(core_portable *p);
extern ee_u32 default_num_contexts;
extern int ee_printf(const char *, ...);
