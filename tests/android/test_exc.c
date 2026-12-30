/* C++ exceptions (Itanium ABI) and the minimal Objective-C exception path.
 * exc1: throw E{7} through 3 frames, catch (const E&) reads e.code = 7.
 * exc2: a destructor runs in a cleanup landing pad during unwinding (exit 5).
 * exc3: catch type mismatch (A then B), rethrow, catch (...) = exit 30.
 * exc_objc: objc_exception_throw(0x1234) caught by @catch (id) = exit 0x34.
 * exc5: throw Derived, caught as its base (Base) via __si_class_type_info = 6.
 * exc6: throw out of a throw() function -> std::terminate -> the runtime's
 *       fatal stop (125; native would abort).
 * exc_unexp: __cxa_call_unexpected with nothing active -> same fatal stop.
 *
 * Each image runs in its own child process (fork before the run): the runtime
 * takes a process for one image -- its memory arena and the translation cache
 * are set up once -- and the host runs one game per process as well. */
#include <stdio.h>
#include <stdint.h>
#include <dlfcn.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

static int (*g_run)(const char*, int, char**, char**);

/* The library is loaded once in the parent and never closed. */
static int load_so(const char *so)
{
    setenv("OCERZ_JIT_CODE_KB", "65536", 1);
    void *h = dlopen(so, RTLD_NOW | RTLD_LOCAL);
    if (!h) { printf("dlopen FAIL: %s\n", dlerror()); return -1; }
    g_run = (int (*)(const char*, int, char**, char**))dlsym(h, "ocerz_android_run");
    return g_run ? 0 : -1;
}

static int run_one(const char *img)
{
    char *av[] = { (char*)img, NULL }; char *ev[] = { NULL };
    return g_run(img, 1, av, ev);
}

int main(int argc, char **argv) {
    const char *so = argc > 1 ? argv[1] : "/tmp/libocerz_exc.so";
    const char *dir = argc > 2 ? argv[2] : "/tmp/exc";
    struct { const char *name; int want; } t[] = {
        { "exc", 7 }, { "exc2", 5 }, { "exc3", 30 }, { "exc_objc", 0x34 },
        { "exc5", 6 }, { "exc6", 125 }, { "exc_unexp", 125 },
    };
    if (load_so(so) != 0)
        return 1;
    int fail = 0;
    for (size_t i = 0; i < sizeof t / sizeof t[0]; i++) {
        char p[1024];
        snprintf(p, sizeof p, "%s/x86_%s", dir, t[i].name);
        fflush(NULL);
        pid_t pid = fork();
        if (pid == 0) {
            int rc = run_one(p);
            _exit(rc < 0 ? 128 - rc : rc);
        }
        int st = 0;
        waitpid(pid, &st, 0);
        int rc = WIFEXITED(st) ? WEXITSTATUS(st) : -WTERMSIG(st);
        printf("[%s] exit %d want %d\n", t[i].name, rc, t[i].want);
        if (rc != t[i].want) fail = 1;
    }
    if (!fail) printf("EXC OK\n");
    return fail;
}
