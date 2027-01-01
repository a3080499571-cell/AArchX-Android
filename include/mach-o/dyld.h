#ifndef OCERZ_ANDROID_MACHO_SHIM
#define OCERZ_ANDROID_MACHO_SHIM
#include "ocerz/android_compat.h"
#endif

/* dyld's first API (mach-o/dyld.h): the constants nsmodule.c uses. */
#ifndef NSObjectFileImageSuccess
#define NSObjectFileImageSuccess        0
#define NSObjectFileImageFailure        2
#define NSObjectFileImageInappropriateFile 3
#endif
#ifndef NSLINKMODULE_OPTION_BINDNOW
#define NSLINKMODULE_OPTION_BINDNOW     0x1
#define NSLINKMODULE_OPTION_PRIVATE     0x2
#endif
#ifndef SEG_TEXT
#define SEG_TEXT "__TEXT"
#endif
#ifndef NSADDIMAGE_OPTION_MATCH_FILENAME_BY_INSTALLNAME
#define NSADDIMAGE_OPTION_MATCH_FILENAME_BY_INSTALLNAME 0x1
#define NSADDIMAGE_OPTION_RETURN_ONLY_IF_LOADED 0x2
#define NSADDIMAGE_OPTION_RETURN_ON_ERROR 0x4
#endif
#ifndef NSLinkEditOtherError
#define NSLinkEditOtherError 0
#endif
#ifndef MH_BUNDLE
#define MH_BUNDLE 0x8
#endif
