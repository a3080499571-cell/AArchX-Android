/* x86_64 guest: a tight xorshift loop (50,000,000 iterations).  The hot loop
   body is one translated block, run by the JIT; the exit code is the low
   seven bits of the final state (deterministic).  Used by test_cache.c for
   the steady-state loop benchmark. */
int main(void)
{
    unsigned long long x = 0x9e3779b97f4a7c15ull;
    for (unsigned i = 0; i < 50000000u; i++) {
        x ^= x << 13;
        x ^= x >> 7;
        x ^= x << 17;
    }
    return (int)(x & 0x7f);
}
