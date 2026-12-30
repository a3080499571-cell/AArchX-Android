/* x86_64 guest that throws an Objective-C object through @try / @catch: the
   minimal Objective-C exception path (objc_exception_throw -> @catch (id)).
   r = 0x1234 when the id arrives in the catch (exit code 0x34 = 52). */
typedef struct objc_object { void *isa; } *id;
extern void objc_exception_throw(id) __attribute__((noreturn));
extern id objc_begin_catch(void *);
extern void objc_end_catch(void);
void _start(void) {
    int r = 0;
    @try { objc_exception_throw((id)0x1234); }
    @catch (id e) { r = (int)(long)e; }
    asm volatile("movq $0x2000001, %%rax\nmovq %0, %%rdi\nsyscall\nhlt" :: "r"((long)r) : "rax", "rdi");
    __builtin_unreachable();
}
