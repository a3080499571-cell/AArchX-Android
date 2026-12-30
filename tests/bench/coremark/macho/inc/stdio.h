/* Minimal stdio shim for the x86_64 Mach-O CoreMark build (the runtime bridge
   supplies printf).  CoreMark only needs printf and a FILE-less stderr. */
#pragma once
#include <stddef.h>
extern int printf(const char *, ...);
#define stderr 0
