/* mid dylib: calls a symbol the leaf dylib defines (mid is loaded through the
   main image, leaf only through mid's own LC_LOAD_DYLIB) */
extern long leaf_add(long, long);
long mid_compute(long a, long b) { return leaf_add(a, b) + 1; }
