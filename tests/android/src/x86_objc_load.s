# Entry for x86_objc_load: _start is in the ObjC translation unit above, so
# this file only keeps an entry symbol the linker accepts.
    .text
    .globl _unused_entry
_unused_entry:
    ret
