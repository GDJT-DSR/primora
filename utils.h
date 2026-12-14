#ifndef UTILS_H_
#define UTILS_H_

#if defined(_MSC_VER)
#include <intrin.h>
#define PRIMORA_INLINE static __inline
#else
#define PRIMORA_INLINE static inline
#endif

#ifndef PRIMORA_UMUL_NATIVE
#define PRIMORA_UMUL_NATIVE 0
#endif

typedef unsigned long long u64;
typedef unsigned int u32;

typedef char is_u64_correct[sizeof(u64) == 8 ? 1 : -1];
typedef char is_u32_correct[sizeof(u32) == 4 ? 1 : -1];

// 计算 a * b，返回低 64 位，高 64 位写入 *hi。
// PRIMORA_UMUL_NATIVE=1 时：GCC/Clang 用 unsigned __int128，MSVC x64 用 _umul128。
PRIMORA_INLINE u64 umul(u64 a, u64 b, u64 *hi)
{
#if PRIMORA_UMUL_NATIVE
#if defined(_MSC_VER)
#if defined(_M_X64)
    return _umul128((unsigned __int64)a, (unsigned __int64)b, (unsigned __int64 *)hi);
#else
#error "PRIMORA_UMUL_NATIVE on MSVC requires x64"
#endif
#elif defined(__SIZEOF_INT128__)
    unsigned __int128 p = (unsigned __int128)a * b;
    *hi = (u64)(p >> 64);
    return (u64)p;
#else
#error "PRIMORA_UMUL_NATIVE requires __int128 (GCC/Clang) or MSVC x64"
#endif
#else
    u64 a0 = (unsigned)a;
    u64 a1 = (unsigned)(a >> 32);
    u64 b0 = (unsigned)b;
    u64 b1 = (unsigned)(b >> 32);

    u64 p0 = a0 * b0;
    u64 p1 = a0 * b1;
    u64 p2 = a1 * b0;
    u64 p3 = a1 * b1;

    u64 cy = (p0 >> 32) + (unsigned)p1 + (unsigned)p2;

    *hi = p3 + (p1 >> 32) + (p2 >> 32) + (cy >> 32);
    return (p0 & 0xffffffffu) | ((cy & 0xffffffffull) << 32);
#endif
}

// 计算 a * b + c + *carry，返回低 64 位，高 64 位写回 *carry。
PRIMORA_INLINE u64 umul_add(u64 a, u64 b, u64 c, u64 *carry)
{
    u64 h;
    u64 lo = umul(a, b, &h);

    u64 t = lo + c;
    h += (t < lo);

    lo = t + *carry;
    h += (lo < t);

    *carry = h;
    return lo;
}

int str_eq(const char *l, const char *r);
unsigned str_len(const char *s);

#define MAX2(a, b) ((a) > (b) ? (a) : (b))
#define MIN2(a, b) ((a) < (b) ? (a) : (b))
#endif
