/* x86_64 guest: a category on TagusCat adding -extra: and +classExtra:,
   adopting TagusProto (kept alive by using @protocol(TagusProto) below, as a
   real program does), and a second category overriding -base: (the host
   class's own method) to prove class_replaceMethod overrides it. */
@protocol TagusProto
- (long)protoValue;
@end

__attribute__((objc_root_class))
@interface TagusCat {
    Class isa;
    long value;
}
- (long)base:(long)x;
@end

@interface TagusCat (Extra) <TagusProto>
- (long)extra:(long)x;
+ (long)classExtra:(long)x;
@end
@implementation TagusCat (Extra)
- (long)extra:(long)x { return x + 10; }
+ (long)classExtra:(long)x { return x + 20; }
@end

@interface TagusCat (Override)
- (long)base:(long)x;
@end
@implementation TagusCat (Override)
- (long)base:(long)x { return x + 2; }
@end

/* referenced from the test entry so the linker keeps the protocol object and
   the category's protocol list */
void *tagus_proto_keepalive(void) { return @protocol(TagusProto); }
