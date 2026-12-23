#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L13_003AF6F8 */
void moby_anim_blend(s32, s32, s32, s32);
/* Copies a Tyhrranoid's settings (zones, radii, paths, areas and flags) from the pvars of source
   into those of moby, probably when a spawner creates it, and switches to animation 0. */
void tyhrranoid_copy_settings(void *moby, void *source) {
    f32 radius;
    f32 radius_2;
    void *pvars;
    void *settings;

    settings = *(void **)((u8 *)source + 0x68);
    pvars = *(void **)((u8 *)moby + 0x68);
    *(u8 *)((u8 *)pvars + 0x26D) = (u8) (*(u8 *)((u8 *)settings + 0x80));
    *(s32 *)((u8 *)pvars + 0x370) = (s32) (*(s32 *)settings);
    radius = *(f32 *)((u8 *)settings + 4);
    if (radius > 0.0f) {
        *(f32 *)((u8 *)pvars + 0x374) = radius;
    }
    *(s32 *)((u8 *)pvars + 0x378) = (s32) (*(s32 *)((u8 *)settings + 8));
    radius_2 = *(f32 *)((u8 *)settings + 0xC);
    if (radius_2 > 0.0f) {
        *(f32 *)((u8 *)pvars + 0x37C) = radius_2;
    }
    *(s32 *)((u8 *)pvars + 0x380) = (s32) (*(s32 *)((u8 *)settings + 0x10));
    *(s32 *)((u8 *)pvars + 0x384) = (s32) (*(s32 *)((u8 *)settings + 0x14));
    *(s32 *)((u8 *)pvars + 0x388) = (s32) (*(s32 *)((u8 *)settings + 0x38));
    *(s32 *)((u8 *)pvars + 0x394) = (s32) (*(s32 *)((u8 *)settings + 0x68));
    *(s32 *)((u8 *)pvars + 0x390) = (s32) (*(s32 *)((u8 *)settings + 0x78));
    *(s32 *)((u8 *)pvars + 0x398) = (s32) (*(s32 *)((u8 *)settings + 0x2C));
    *(s32 *)((u8 *)pvars + 0x39C) = (s32) (*(s32 *)((u8 *)settings + 0x28));
    *(u8 *)((u8 *)pvars + 0x3AB) = (u8) (*(u8 *)((u8 *)settings + 0x30));
    *(f32 *)((u8 *)pvars + 0x3C4) = (f32) (*(f32 *)((u8 *)settings + 0x84));
    *(s32 *)((u8 *)pvars + 0x3D0) = (s32) (*(s32 *)((u8 *)settings + 0x88));
    *(u16 *)((u8 *)pvars + 0x3A8) = (u16) (*(u16 *)((u8 *)settings + 0x8C));
    if ((*(u8 *)((u8 *)moby + 0x43)) != 0) {
        moby_anim_blend((s32) moby, 0, 0, 0);
    }
}
/* localdecomp:end func_L13_003AF6F8 */
