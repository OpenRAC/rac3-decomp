#include "common.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u8 *mp_volume_table;
extern void mp_transform_direction_0027BBB8(void *, void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
} MiscVolume;


/* localdecomp:start mp_point_in_volume */
/*
 * Transform point into the indexed volume's local space and optionally store it in localOut.
 * Return 1 inside the unit box including its faces, or 0 outside or for index -1.
 */
s32 mp_point_in_volume(void *point, s32 index, vu0_q *localOut) {
    vu0_v4 offset;
    vu0_v4 local;
    u8 *volume;
    vu0_q worldPoint, center, difference;
    if (index == -1) {
        return 0;
    }
    volume = mp_volume_table + index * 0x80;
    __asm__("lqc2 %0, %1" : "=j"(worldPoint) : "m"(*(vu0_v4 *)point));
    __asm__("lqc2 %0, %1" : "=j"(center) : "m"(((MiscVolume *)volume)->unk_30));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(difference) : "j"(worldPoint), "j"(center));
    __asm__("sqc2 %1, %0" : "=m"(offset) : "j"(difference));
    offset.w = 0.0f;
    mp_transform_direction_0027BBB8(&local, &offset, volume + 0x40);
    if (localOut != 0) {
        *localOut = *(vu0_q *)&local;
    }
    if (local.x >= -1.0f && local.x <= 1.0f && local.y >= -1.0f && local.y <= 1.0f && local.z >= -1.0f && local.z <= 1.0f) {
        return 1;
    }
    return 0;
}
/* localdecomp:end mp_point_in_volume */

/* localdecomp:start mp_random_below */
extern s32 func_0019D510(void);
/* Return the random generator's remainder modulo limit for a zero-based selection. */
s32 mp_random_below(s32 limit) {
    return func_0019D510() % limit;
}
/* localdecomp:end mp_random_below */

/* localdecomp:start mp_random_integer */
/* Return a random integer from low through high, inclusive. */
s32 mp_random_integer(s32 low, s32 high) {
    return func_0019D510() % (high - low + 1) + low;
}
/* localdecomp:end mp_random_integer */

/* localdecomp:start mp_random_float */
/* Return a 15-bit random sample scaled to the interval from low up to but excluding high. */
f32 mp_random_float(f32 low, f32 high) {
    return low + (f32)func_0019D510() * (high - low) * (1.0f / 32768.0f);
}
/* localdecomp:end mp_random_float */
