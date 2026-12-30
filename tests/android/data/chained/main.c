/* Chained-fixups executable: its __DATA pointers are chained rebases, the call
   to host_add goes through a chained bind, and hp is a chained bind to the
   host's data symbol host_global (the test driver registers that name as the
   guest address of g).  Exits with host_add(2,3) = 5 when everything is right,
   else with 100/200/400 added. */
extern int host_add(int a, int b);
extern int host_global;
int g = 7;
int *gp = &g;
const char *gs = "hello";
int *hp = &host_global;

int main(void)
{
    int r = host_add(2, 3);
    return r + (*gp == 7 ? 0 : 100) + (gs[0] == 'h' ? 0 : 200) + (hp == &g ? 0 : 400);
}
