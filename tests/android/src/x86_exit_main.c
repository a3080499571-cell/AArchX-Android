/* x86_64 guest with an LC_MAIN entry: main returns 7.  On macOS main returns
   into libSystem's start, which calls exit(7) -- that runs the __cxa_atexit
   handlers.  The Android port's LC_MAIN stub must call the host bridge's
   `_exit` entry when there is one (Machlator's exit() shim), not the raw exit
   syscall. */
int main(void)
{
    return 7;
}
