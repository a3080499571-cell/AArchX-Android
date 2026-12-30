/* modf for the freestanding QEMU-compare ELF (CoreMark's cvt.c only uses it to
   split a double into integer and fraction). */
double modf(double x, double *ip)
{
    double i;
    if (x >= 0) { i = (double)(long long)x; if (i > x) i -= 1.0; }
    else { i = (double)(long long)x; if (i > x) i -= 1.0; }
    *ip = i;
    return x - i;
}
