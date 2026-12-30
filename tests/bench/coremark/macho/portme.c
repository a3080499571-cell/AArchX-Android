/* CoreMark port for the x86_64 Mach-O guest: time via the bridge's clock_gettime,
   output via printf; memory via a static 2 KB+ buffer (CoreMark's own MEM_STATIC
   default is fine).  HAS_TIME_H=0, so this file owns the clock. */
#include "coremark.h"
#include <time.h>

#define NSECS_PER_SEC 1000000000
#define EE_TIMER_TICKER_RATE 1000
#define CORETIMETYPE struct timespec
#define GETMYTIME(_t) clock_gettime(CLOCK_REALTIME, _t)
#define MYTIMEDIFF(fin, ini) \
    ((fin.tv_sec - ini.tv_sec) * (NSECS_PER_SEC / TIMER_RES_DIVIDER) + \
     (fin.tv_nsec - ini.tv_nsec) / TIMER_RES_DIVIDER)
#define TIMER_RES_DIVIDER 1000000
#define EE_TICKS_PER_SEC (NSECS_PER_SEC / TIMER_RES_DIVIDER)

volatile ee_s32 seed1_volatile = 0x0;
volatile ee_s32 seed2_volatile = 0x0;
volatile ee_s32 seed3_volatile = 0x66;
volatile ee_s32 seed4_volatile = ITERATIONS;
volatile ee_s32 seed5_volatile = 0;
static CORETIMETYPE start_time_val, stop_time_val;

ee_u32 default_num_contexts = MULTITHREAD;
void start_time(void) { GETMYTIME(&start_time_val); }
void stop_time(void) { GETMYTIME(&stop_time_val); }
CORE_TICKS get_time(void)
{
    CORE_TICKS r = (CORE_TICKS)((stop_time_val.tv_sec - start_time_val.tv_sec) * (NSECS_PER_SEC / TIMER_RES_DIVIDER) +
                                (stop_time_val.tv_nsec - start_time_val.tv_nsec) / TIMER_RES_DIVIDER);
    return r;
}
secs_ret time_in_secs(CORE_TICKS ticks) { return ((secs_ret)ticks) / (secs_ret)EE_TICKS_PER_SEC; }
void portable_init(core_portable *p, int *argc, char *argv[]) { (void)p; (void)argc; (void)argv; }
void portable_fini(core_portable *p) { (void)p; }
