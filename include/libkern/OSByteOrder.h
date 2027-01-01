#ifndef OCERZ_ANDROID_BYTEORDER_SHIM
#define OCERZ_ANDROID_BYTEORDER_SHIM
#include <stdint.h>
#include <sys/endian.h>
#ifndef OSSwapHostToBigInt32
#define OSSwapHostToBigInt32(x) __builtin_bswap32((uint32_t)(x))
#endif
#ifndef OSSwapBigToHostInt32
#define OSSwapBigToHostInt32(x) __builtin_bswap32((uint32_t)(x))
#endif
#ifndef OSSwapHostToBigInt16
#define OSSwapHostToBigInt16(x) __builtin_bswap16((uint16_t)(x))
#endif
#ifndef OSSwapBigToHostInt16
#define OSSwapBigToHostInt16(x) __builtin_bswap16((uint16_t)(x))
#endif
#ifndef OSSwapHostToLittleInt32
#define OSSwapHostToLittleInt32(x) ((uint32_t)(x))
#endif
#ifndef OSSwapLittleToHostInt32
#define OSSwapLittleToHostInt32(x) ((uint32_t)(x))
#endif
#endif
