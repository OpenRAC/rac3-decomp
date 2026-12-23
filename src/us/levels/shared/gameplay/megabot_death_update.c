#include "common.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L06_00357FB8 (src/levels/shared/L06_00356C80.c): w28 = 30 against PAL's 25 (60 Hz) */
/* localdecomp:start func_L06_003572B8 */
#include "vu0.h"

extern int moby_state_entered(u8 *);
extern void moby_anim_blend_with_part(u8 *, u8 *, int, int, int);
extern s32 megabot_turret_center_us(u8 *, u8 *);
extern void megabot_reset_volley(s32, u8 *);
extern s32 anim_frame_reached_us(void *, f32);
extern void megabot_destroy(u8 *, u8 *);
typedef struct { u8 pad[0x20]; f32 f20; u8 pad24[4]; s32 w28; s32 w2C; } S_003572B8;
extern S_003572B8 camera_transform_megabot_us;
s32 megabot_death_update(u8 *a0) {
    u8 *v = *(u8 **)(a0 + 0x68);
    if (moby_state_entered(a0)) {
        moby_anim_blend_with_part(a0, v, 0x13, 0, 10);
        megabot_reset_volley((s32)a0, v);
        *(s32 *)(v + 0x384) = 0;
        qzero(v + 0x110);
    }
    megabot_turret_center_us(a0, v);
    if (anim_frame_reached_us(a0, 21.0f) || anim_frame_reached_us(a0, 53.0f)) {
        camera_transform_megabot_us.f20 = 0.1f;
        camera_transform_megabot_us.w28 = 30;
        camera_transform_megabot_us.w2C = 0;
    }
    if (a0[0x60] & 2) {
        megabot_destroy(a0, v);
        return 5;
    }
    return 0;
}
/* localdecomp:end func_L06_003572B8 */
