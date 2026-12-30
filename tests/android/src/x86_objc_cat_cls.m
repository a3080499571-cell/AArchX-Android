/* x86_64 guest: a class in its own translation unit so the linker keeps the
   category below out of its method list (__objc_catlist). */
__attribute__((objc_root_class))
@interface TagusCat {
    Class isa;
    long value;
}
- (long)base:(long)x;
@end
@implementation TagusCat
- (long)base:(long)x { return x + 1; }
@end
