/* A bundled dylib whose data holds internal pointers (rebase entries): the
   loader must add the dylib's slide to them.  rebase_check() returns 42 when
   both pointers were rebased correctly. */
int x = 5;
int *p = &x;
const char *s = "hello";

int rebase_check(void)
{
    return (*p == 5 && s[0] == 'h' && s[4] == 'o') ? 42 : 7;
}
