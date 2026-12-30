/* portme for the freestanding x86_64 Linux ELF: raw syscalls only. */
#include "coremark.h"

static long sc1(long n, long a) { long r; __asm__ volatile("syscall" : "=a"(r) : "a"(n), "D"(a) : "rcx", "r11", "memory"); return r; }
static long sc3(long n, long a, long b, long c) { long r; __asm__ volatile("syscall" : "=a"(r) : "a"(n), "D"(a), "S"(b), "d"(c) : "rcx", "r11", "memory"); return r; }

void uart_send_char(char c) { sc3(1, 1, (long)&c, 1); }

#define NSECS_PER_SEC 1000000000
#define TIMER_RES_DIVIDER 1000000

volatile ee_s32 seed1_volatile = 0x0;
volatile ee_s32 seed2_volatile = 0x0;
volatile ee_s32 seed3_volatile = 0x66;
volatile ee_s32 seed4_volatile = ITERATIONS;
volatile ee_s32 seed5_volatile = 0;
ee_u32 default_num_contexts = MULTITHREAD;
static struct { long tv_sec, tv_nsec; } start_time_val, stop_time_val;
static void gettime(struct { long tv_sec, tv_nsec; } *t) { sc3(228, 0, (long)t, 0); }  /* clock_gettime(CLOCK_REALTIME) */

void start_time(void) { gettime(&start_time_val); }
void stop_time(void) { gettime(&stop_time_val); }
CORE_TICKS get_time(void)
{
    return (CORE_TICKS)((stop_time_val.tv_sec - start_time_val.tv_sec) * (NSECS_PER_SEC / TIMER_RES_DIVIDER) +
                        (stop_time_val.tv_nsec - start_time_val.tv_nsec) / TIMER_RES_DIVIDER);
}
secs_ret time_in_secs(CORE_TICKS ticks) { return ((secs_ret)ticks) / (secs_ret)(NSECS_PER_SEC / TIMER_RES_DIVIDER); }
void portable_init(core_portable *p, int *argc, char *argv[]) { (void)p; (void)argc; (void)argv; }
void portable_fini(core_portable *p) { (void)p; }

int main(void);
