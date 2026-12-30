/* x86_64 guest calling a host function with six integer arguments:
   host_sum6(1,2,3,4,5,6) = 21 (exit code).
   The bridge stub is entered with `syscall`, which puts the return address in
   rcx -- the 4th argument register.  Before the stub saved rcx in r10 and the
   bridge read it back, arguments 4..6 arrived as a code address. */
extern long host_sum6(long a, long b, long c, long d, long e, long f);
int main(void) { return (int)host_sum6(1, 2, 3, 4, 5, 6); }
