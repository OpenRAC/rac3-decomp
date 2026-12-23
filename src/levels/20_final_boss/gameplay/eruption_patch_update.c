#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* types of `eruption_patch_update`, from upstream's L20_003F45B8.c */
typedef struct EruptionPatchVars {
    u8 pad0[0x10];
    u8 slot[2][0x10];
    u8 pad30[0xA0 - 0x30];
    s32 wA0;
} EruptionPatchVars;

/* localdecomp:start func_L20_003F4A78 */
/* PAL port of the NTSC-U match src/us/levels/func_L20_003F2928.c */

extern s32 eruption_point_burst_frames;
__asm__(".extern D_L20_001DF464, 4");
extern s32 eruption_center_burst_frames;
__asm__(".extern D_L20_001DF468, 4");
extern s32 eruption_rock_odds;
__asm__(".extern D_L20_001DF46C, 4");
extern s32 eruption_point_burst_odds;
__asm__(".extern D_L20_001DF470, 4");
extern s32 eruption_point_burst_life;
__asm__(".extern D_L20_001DF474, 4");
extern f32 eruption_point_burst_speed;
__asm__(".extern D_L20_001DF478, 4");
extern f32 eruption_point_burst_start_size;
__asm__(".extern D_L20_001DF47C, 4");
extern f32 eruption_point_burst_end_size;
__asm__(".extern D_L20_001DF480, 4");
extern f32 eruption_point_burst_height;
__asm__(".extern D_L20_001DF484, 4");
extern f32 eruption_point_burst_gravity;
__asm__(".extern D_L20_001DF488, 4");
extern f32 eruption_point_burst_jitter;
__asm__(".extern D_L20_001DF48C, 4");
extern s32 eruption_center_burst_odds;
__asm__(".extern D_L20_001DF490, 4");
extern s32 eruption_center_burst_life;
__asm__(".extern D_L20_001DF494, 4");
extern f32 eruption_center_burst_speed;
__asm__(".extern D_L20_001DF498, 4");
extern f32 eruption_center_burst_start_size;
__asm__(".extern D_L20_001DF49C, 4");
extern f32 eruption_center_burst_end_size;
__asm__(".extern D_L20_001DF4A0, 4");
extern f32 eruption_center_burst_height;
__asm__(".extern D_L20_001DF4A4, 4");
extern f32 eruption_center_burst_gravity;
__asm__(".extern D_L20_001DF4A8, 4");
extern f32 eruption_center_burst_jitter;
__asm__(".extern D_L20_001DF4AC, 4");
extern void eruption_patch_init(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 rand_below(s32);
extern void eruption_rock_spawn(void *);
extern void sprite_burst_spawn_scattered(void *, s32, s32, s32, void *, f32, f32, f32, f32, f32, f32, f32);
extern s32 timer_tick(void *);
extern void moby_remove(void *);

/* Update for an eruption patch on the ground. State 0 picks its points and starts a timer; state
   1 bursts from the first two points until it runs out; state 2 bursts from the center; state 4
   removes the moby. */
void eruption_patch_update(void *arg) {
    u8 *moby = (u8 *)arg;
    EruptionPatchVars *pvars = *(EruptionPatchVars **)(moby + 0x68);
    s32 i;
    s32 j;
    f32 height_scale;
    s32 *timer;

    switch (moby[0x20]) {
    case 0:
        eruption_patch_init(moby);
        moby_set_state(moby, 1, -1);
        pvars->wA0 = (eruption_point_burst_frames * 5 + 2) / 6;
        break;
    case 1:
        i = 0;
        timer = &pvars->wA0;
        for (; i < 2; i++) {
            if (i <= 0) {
                if (rand_below(eruption_rock_odds) == 0) {
                    eruption_rock_spawn(pvars->slot[i]);
                }
            }
            if (rand_below(eruption_point_burst_odds) == 0) {
                sprite_burst_spawn_scattered(pvars->slot[i], eruption_point_burst_life, 2, 3, pvars, eruption_point_burst_speed, eruption_point_burst_start_size, eruption_point_burst_end_size, 2.0f, eruption_point_burst_height, eruption_point_burst_gravity, eruption_point_burst_jitter);
            }
        }
        if (timer_tick(timer) != 0) {
            moby_set_state(moby, 2, -1);
            pvars->wA0 = (eruption_center_burst_frames * 5 + 2) / 6;
        }
        break;
    case 2:
        height_scale = 0.75f;
        timer = &pvars->wA0;
        for (j = 1; j >= 0; j--) {
            if (rand_below(eruption_center_burst_odds) == 0) {
                if (rand_below(2) != 0) {
                    sprite_burst_spawn_scattered(moby + 0x10, eruption_center_burst_life, 2, 3, pvars, eruption_center_burst_speed, eruption_center_burst_start_size, eruption_center_burst_end_size, 0.25f, eruption_center_burst_height, eruption_center_burst_gravity, eruption_center_burst_jitter);
                } else {
                    sprite_burst_spawn_scattered(moby + 0x10, eruption_center_burst_life, 2, 3, pvars, eruption_center_burst_speed, eruption_center_burst_start_size, eruption_center_burst_end_size, 0.5f, eruption_center_burst_height * height_scale, eruption_center_burst_gravity, eruption_center_burst_jitter);
                }
            }
        }
        if (timer_tick(timer) != 0) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 3:
        break;
    case 4:
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L20_003F4A78 */
