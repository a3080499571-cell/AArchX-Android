/* Part of the Android port of AArchX (github.com/a3080499571-cell/AArchX-Android).
 * Changed for non-Apple targets; see THIRD_PARTY_NOTICES.md and docs/android.md.
 */
/*
 * Shared primitive types, error codes and logging.
 */
#ifndef OCERZ_TYPES_H
#define OCERZ_TYPES_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>

typedef struct Ocerz128 {
    uint64_t lo;
    uint64_t hi;
} Ocerz128;

enum {
    OCERZ_OK = 0,
    OCERZ_EUNDEF = -1,
    OCERZ_ETRUNC = -2,
    OCERZ_ETOOLONG = -3,
    OCERZ_EIO = -4,
    OCERZ_EFORMAT = -5,
    OCERZ_ENOMEM = -6,
    OCERZ_EUNSUP = -7,
};

extern int ocerz_verbose;
extern __thread int ocerz_critical_depth;

/* ocerz's own diagnostics go through a FILE of its own on descriptor 2, which
   ocerz_diag_init opens unbuffered as the real one is.  In native mode the
   guest's stdio is the host's: a program that points stderr's _write at its
   own x86 function (HandBrake) or holds its lock had ocerz's logging run that
   function, or wait on that lock, from inside the loader, the JIT or the
   bridge.  Before ocerz_diag_init, and in a test that never calls it, this is
   the process's stderr. */
extern FILE *ocerz_stderr;
#if defined(__APPLE__)
static inline FILE *ocerz_stderr_stream(void) { return ocerz_stderr ? ocerz_stderr : __stderrp; }
#else
static inline FILE *ocerz_stderr_stream(void) { return ocerz_stderr ? ocerz_stderr : stderr; }
#endif
#undef stderr
#define stderr ocerz_stderr_stream()

/* A host may take the core's own diagnostics through a callback instead of
   stderr: ocerez_log_hook(level, text, user).  level 1 = LOG, 2 = TRACE,
   3 = FATAL.  The text is already formatted (with the "ocerz: " prefix).
   NULL (the default) keeps the old behaviour: fprintf to ocerez_stderr. */
extern void (*ocerz_log_hook)(int level, const char *text, void *user);
extern void *ocerz_log_user;

void ocerz_log_emit(int level, const char *fmt, ...) __attribute__((format(printf, 2, 3)));

#define OCERZ_LOG(...) do { if (ocerz_verbose >= 1) ocerz_log_emit(1, "ocerz: " __VA_ARGS__); } while (0)
#define OCERZ_TRACE(...) do { if (ocerz_verbose >= 2) ocerz_log_emit(2, "ocerz: " __VA_ARGS__); } while (0)
#define OCERZ_FATAL(...) do { ocerz_log_emit(3, "ocerz: fatal: " __VA_ARGS__); } while (0)

#endif
