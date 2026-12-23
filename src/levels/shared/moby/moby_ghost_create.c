#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_003AA3C0 */
extern u8 *moby_spawn(s32, s32);
extern s32 moby_set_class(void *, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void mat3_from_euler_vu0(void *, void *);
extern void refresh_moby_spatial_bounds_from_basis(void *);
extern void moby_anim_keys(u8 *);
extern void moby_anim_advance(u8 *);

/* Creates a ghost copy of a moby for the dissolve effect: same class, relative scale and
   animation pose, attached to the original and with no collision. Returns the copy, or 0 if none
   could be spawned. */
u8 *moby_ghost_create(u8 *moby) {
    u8 *ghost;
    u16 mode_bits;
    ghost = moby_spawn(0x1A94, 0x80);
    if (ghost == 0) {
        return 0;
    }
    moby_set_class(ghost, *(s16 *)(moby + 0xAA));
    moby_follow_parent(ghost, moby);
    mat3_from_euler_vu0(ghost + 0xC0, ghost + 0xF0);
    *(f32 *)(ghost + 0x2C) = *(f32 *)(*(u8 **)(ghost + 0x24) + 0x24) * (*(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24));
    refresh_moby_spatial_bounds_from_basis(ghost);
    mode_bits = *(u16 *)(ghost + 0x34);
    *(s32 *)(ghost + 0x98) = 0;
    mode_bits |= 0x100;
    mode_bits &= 0xFFDE;
    *(u16 *)(ghost + 0x34) = mode_bits;
    ghost[0x42] = ghost[0x43] = moby[0x43];
    ghost[0x40] = moby[0x40];
    ghost[0x41] = moby[0x41];
    moby_anim_keys(ghost);
    *(s32 *)(ghost + 0x48) = 0;
    *(s32 *)(ghost + 0x44) = 0;
    moby_anim_advance(ghost);
    *(s32 *)(*(u8 **)(ghost + 0x68) + 0x44) = 0;
    return ghost;
}
/* localdecomp:end func_L24_003AA3C0 */
