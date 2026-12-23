#include "common.h"
#include "names/us/levels/level_07.h"

/* NTSC-U counterpart of func_L07_003D9548 (src/levels/07_annihilation_nation/L07_003D8B18.c) */
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L07_003D78E8 */
extern u8 *enemy_group_block(void *);
extern void arena_call_moby_callback(void *, void *);
extern void arena_track_moby(void *, void *);

/* Creates a linked effect object for obj: fills a record from `enemy_group_block`, copies its
 * position raised by 1.5 (shifted in x by f*3 when f is non-zero), copies the angle and stores out
 * in the obj's slot idx. */
void enemy_hatch_place_member_us(u8 *obj, u8 *out, s32 a2, u8 idx, f32 f)
{
    u8 *p = *(u8 **)(obj + 0x68);
    u8 *q = enemy_group_block(out);

    *(s16 *)(q + 0xE) = 0x4B;
    if (p[0x3C] != 0) {
        *(s16 *)(q + 0xE) = 0xAF;
    }
    q[0x1E] = 0;
    *(u128_t *)(out + 0x10) = *(u128_t *)(obj + 0x10);
    *(f32 *)(out + 0x18) = *(f32 *)(out + 0x18) + 1.5f;
    if (f != 0.0f) {
        *(f32 *)(out + 0x10) = *(f32 *)(out + 0x10) + f * 3.0f;
    }
    arena_call_moby_callback(*(void **)(q + 4), out);
    *(f32 *)(out + 0xF8) = *(f32 *)(obj + 0xF8);
    arena_track_moby(*(void **)p, out);
    *(u8 **)(p + (idx << 2) + 0x20) = out;
}
/* localdecomp:end func_L07_003D78E8 */
