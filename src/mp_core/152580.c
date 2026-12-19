#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00152768(void);
/* --- end of declarations from other files --- */

typedef struct {
    u32 words[625];
    s32 index;
} RandomState;

extern RandomState D_001A1DF0;
extern u32 D_001A27B8;
extern u32 D_001A27BC;
extern u32 D_001A27C0;
extern void func_00152820(u32 seed);

/* localdecomp:start func_00152580 */
void func_00152580(const u32 *seed, u32 count) {
    u32 *dst = D_001A1DF0.words;
    u32 value = 0xFFFFFFFF;
    s32 i;

    D_001A1DF0.index = 623;
    if (count >= 624) {
        count = 623;
    }
    *dst++ = value;
    for (i = 624; i; i--) {
        if (count) {
            value ^= *seed++;
            count--;
        }
        value = (value << 5) | (value >> 27);
        value *= 69069;
        *dst++ = value;
    }
}
/* localdecomp:end func_00152580 */

/* localdecomp:start func_001525F0 */
void func_001525F0(void) {
    u32 *dst = D_001A1DF0.words;
    u32 *tap = dst + 397;
    u32 *src = dst + 2;
    u32 first;
    u32 second;
    u32 value;
    s32 i;

    if (D_001A1DF0.index > 624) {
        func_00152820(0x3579ABCD);
    }
    D_001A1DF0.index = 0;
    first = dst[0];
    second = dst[1];
    /* The tap wraps after 624 - 397 words. The last pair crosses the end. */
    for (i = 227; i; i--) {
        value = *tap++ ^ (((first & 0x80000000) | (second & 0x7FFFFFFF)) >> 1);
        *dst++ = (second & 1) ? value ^ 0x9908B0DF : value;
        first = second;
        second = *src++;
    }
    tap = D_001A1DF0.words;
    for (i = 396; i; i--) {
        value = *tap++ ^ (((first & 0x80000000) | (second & 0x7FFFFFFF)) >> 1);
        *dst++ = (second & 1) ? value ^ 0x9908B0DF : value;
        first = second;
        second = *src++;
    }
    second = D_001A1DF0.words[0];
    value = *tap ^ (((first & 0x80000000) | (second & 0x7FFFFFFF)) >> 1);
    *dst = (second & 1) ? value ^ 0x9908B0DF : value;
}
/* localdecomp:end func_001525F0 */

/* localdecomp:start func_00152768 */
s32 func_00152768(void) {
    u32 value;
    u32 first;
    u32 second;

    if (++D_001A1DF0.index >= 624) {
        func_001525F0();
    }
    value = D_001A27C0 ^ D_001A1DF0.words[D_001A1DF0.index];
    second = ((D_001A27B8 >> 7) | (D_001A27B8 << 25)) ^ value;
    first = ((value << 7) | (value >> 25)) ^ D_001A27BC;
    D_001A27B8 = second;
    D_001A27BC = first;
    D_001A27C0 = (second & value) | (first & ~value);
    return D_001A27C0;
}
/* localdecomp:end func_00152768 */
