/* Thread-local variables through the loader's TLV setup: __thread data (with
   initial values), __thread bss, and read/write through the accessor.
   Exits 42 when the initial values are the template's and writes stick. */
__thread int t = 7;
__thread long u = 0x1122334455667788L;
__thread int z;

int main(void)
{
    if (t != 7 || u != 0x1122334455667788L || z != 0) return 1;
    t = 3;
    z = 4;
    u += 1;
    if (t != 3 || z != 4 || u != 0x1122334455667789L) return 2;
    return 42;
}
