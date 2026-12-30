/* x86_64 guest: a block of its own passed to a host function, and a host block
   called from guest code.
     - blk captures base = 10; host_apply(blk, 7) calls it on the host side -> 17
     - host_make_block() returns a native global block x*3; hb(5) -> 15
   The guest exits with 17 + 15 = 32 (0x20). */
extern int host_apply(int (^block)(int), int x);
extern int (^host_make_block(void))(int);

int main(void)
{
    int base = 10;
    int (^blk)(int) = ^(int x) { return x + base; };
    int r1 = host_apply(blk, 7);
    int (^hb)(int) = host_make_block();
    int r2 = hb(5);
    return r1 + r2;
}
