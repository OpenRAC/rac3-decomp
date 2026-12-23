#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* declared by functions of L40_00420998.c, which this file was cut from */
extern s32 moby_play_sound_mp(s32, s32, u8 *);

/* declared by functions of L40_00421920.c, which this file was cut from */
extern void *trail_effect_spawn(void *, void *, void *, void *, void *, void *, s32, s32, s32);

/* localdecomp:start func_L40_00421FE0 */
typedef int u128_00421FE0 __attribute__((mode(TI)));

extern u8 *moby_spawn(s32, s32);
extern void get_moby_color(u8 *, s32 *, s32 *, s32 *);

/* trail_effect_spawn: spawns a trail effect moby (class 0x1C5E) tied to the parent moby: copies the parent's position, four corner vectors (start0, start1, end0, end1), 1/steps as its step (+0x5C) and the parent's packed colour (+0x54).
 * @return the new moby, or 0 */
void *trail_effect_spawn(void *parent, void *start0, void *start1, void *end0, void *end1, void *p5, s32 steps, s32 x7, s32 x8) {
    u8 *parent_moby = parent;
    u8 *trail = moby_spawn(0x1C5E, 0x80);
    u8 *pvar;
    s32 r, g, b;

    if (trail != 0) {
        *(u8 **)(trail + 0xB8) = parent_moby;
        trail[0x30] = 0xFF;
        pvar = *(u8 **)(trail + 0x68);
        *(u128_00421FE0 *)(trail + 0x10) = *(u128_00421FE0 *)(parent_moby + 0x10);
        *(u8 **)(pvar + 0x48) = parent_moby;
        *(u128_00421FE0 *)(pvar + 0x00) = *(u128_00421FE0 *)start0;
        *(u128_00421FE0 *)(pvar + 0x20) = *(u128_00421FE0 *)end0;
        *(u128_00421FE0 *)(pvar + 0x10) = *(u128_00421FE0 *)start1;
        *(u128_00421FE0 *)(pvar + 0x30) = *(u128_00421FE0 *)end1;
        *(u8 **)(pvar + 0x40) = parent_moby;
        *(f32 *)(pvar + 0x5C) = 1.0f / (f32)steps;
        get_moby_color(parent_moby, &r, &g, &b);
        *(s32 *)(pvar + 0x54) = 0x80000000 + (b << 16) + (g << 8) + r;
    }
    return trail;
}
/* localdecomp:end func_L40_00421FE0 */
