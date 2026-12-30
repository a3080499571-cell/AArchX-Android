/* A dylib with both an Objective-C +load and a C++-style static constructor,
   each setting one half of the answer.  dinit_get() returns 42 only when the
   dylib's +load (20) and constructor (22) both ran before main. */
__attribute__((objc_root_class))
@interface DinitLoad {
    Class isa;
}
+ (void)load;
@end
static volatile long g_load;
static volatile long g_ctor;
@implementation DinitLoad
+ (void)load { g_load = 20; }
@end
__attribute__((constructor)) static void dinit_ctor(void) { g_ctor = 22; }
long dinit_get(void) { return g_load + g_ctor; }
