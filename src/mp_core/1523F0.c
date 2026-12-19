#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00152440(u8 *src, u16 *value);
extern s32 func_00152418(u8 *dst, u16 value);
/* --- end of declarations from other files --- */

/* localdecomp:start func_001523F0 */
s32 func_001523F0(u8 *src, u8 *value) {
    if (!src) {
        return 2;
    }
    if (!value) {
        return 2;
    }
    *value = *src;
    return 0;
}
/* localdecomp:end func_001523F0 */

/* localdecomp:start func_00152418 */
s32 func_00152418(u8 *dst, u16 value) {
    if (!dst) {
        return 2;
    }
    *dst++ = value;
    *dst = value >> 8;
    return 0;
}
/* localdecomp:end func_00152418 */

/* localdecomp:start func_00152440 */
s32 func_00152440(u8 *src, u16 *value) {
    if (!src) {
        return 2;
    }
    if (!value) {
        return 2;
    }
    *value = *src++;
    *value |= *src << 8;
    return 0;
}
/* localdecomp:end func_00152440 */

/* localdecomp:start func_00152478 */
s32 func_00152478(u8 *dst, u32 value) {
    if (!dst) {
        return 2;
    }
    *dst++ = value;
    *dst++ = value >> 8;
    *dst++ = value >> 16;
    *dst = value >> 24;
    return 0;
}
/* localdecomp:end func_00152478 */

/* localdecomp:start func_001524B0 */
s32 func_001524B0(u8 *src, u32 *value) {
    if (!src) {
        return 2;
    }
    if (!value) {
        return 2;
    }
    *value = *src++;
    *value |= (u32)*src++ << 8;
    *value |= (u32)*src++ << 16;
    *value |= (u32)*src << 24;
    return 0;
}
/* localdecomp:end func_001524B0 */
TEXT_PADDING(2);

/* localdecomp:start func_00152518 */
s32 func_00152518(u8 *dst, u16 value) {
    if (!dst) {
        return 2;
    }
    *dst++ = value >> 8;
    *dst = value;
    return 0;
}
/* localdecomp:end func_00152518 */

/* localdecomp:start func_00152540 */
s32 func_00152540(u8 *src, u16 *value) {
    if (!src) {
        return 2;
    }
    if (!value) {
        return 2;
    }
    *value = *src++ << 8;
    *value |= *src;
    return 0;
}
/* localdecomp:end func_00152540 */
TEXT_PADDING(2);
