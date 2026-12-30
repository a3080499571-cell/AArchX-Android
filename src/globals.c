/*
 * Process-wide definitions that no single module should own.
 *
 * The guest argv tail kept here for the exit diagnostics is defined in this
 * file rather than in main.c so that the unit tests, which link CORE_OBJS
 * without main.o, still resolve it.
 */
#include "ocerz/types.h"
#include "ocerz/mode.h"

int ocerz_verbose;
FILE *ocerz_stderr;
__thread int ocerz_critical_depth;

int ocerz_mode;

char ocerz_cmdline_summary[256];

/* ---- the core's log hook (types.h) -------------------------------------------------------------- */
#include <stdarg.h>

void (*ocerz_log_hook)(int level, const char *text, void *user);
void *ocerz_log_user;

void ocerz_log_emit(int level, const char *fmt, ...)
{
    if (ocerz_log_hook) {
        char buf[1024];
        va_list ap;
        va_start(ap, fmt);
        vsnprintf(buf, sizeof buf, fmt, ap);
        va_end(ap);
        ocerz_log_hook(level, buf, ocerz_log_user);
        return;
    }
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
}
