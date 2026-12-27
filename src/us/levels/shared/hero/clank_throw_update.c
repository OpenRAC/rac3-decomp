#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "structs/hero_types.h"

/*
 * NTSC-U version of `clank_throw_update`. Constants changed from PAL to NTSC-U: 0.0004 ->
 * 0.000277778; 33 -> 40.
 */
/* localdecomp:start func_L19_003AD580 */
extern struct Hero hero_us;
extern f32 clank_throw_max_elevation_us;
__asm__(".extern D_L19_001DE608, 4");
extern f32 clank_throw_elevation_us;
__asm__(".extern D_L19_001DE60C, 4");
extern f32 clank_throw_speed_us;
__asm__(".extern D_L19_001DE610, 4");
extern f32 clank_throw_gravity_us;
__asm__(".extern D_L19_001DE614, 16");
extern f32 D_L19_001E2098_003AD580[];
__asm__(".extern D_L19_001E2098_003AD580, 16");
extern f32 D_L19_001E2114_003AD580[];
__asm__(".extern D_L19_001E2114_003AD580, 16");
extern struct Pad *hero_pad_us;
extern void hero_point_local_us(void *, s32, f32, f32, f32);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 throw_landing_find_us(f32, void *, void *, void *, void *, void *, s32, s32);
extern s32 timer_tick_us(void *);
extern s32 hero_play_sound(s32, s32);
extern void hero_change_state_thran_us(s32, s32);
extern void moby_reenter_state(void *);
extern ClankThrowShot *clank_throw_spawn_us(void *, void *, void *);

/* When the hero's body kind is 1, previews a throw: aims from the hero's facing (or the camera in
   action 1) and traces where it would land. On a fire button press with the cooldown over,
   replaces the previous projectile with a new one. */
void clank_throw_update_us(void) {
    Vec4f va;
    Vec4f vb;
    Vec4f vc;
    f32 yaw;
    f32 pitch;
    f32 roll;
    f32 scale;
    ClankThrowShot *eff;
    s32 k;

    if (hero_us.body_kind == 1) {
        scale = clank_throw_gravity_us * 0.000277777785f;
        yaw = clank_throw_elevation_us;
        pitch = hero_us.rot.z;
        roll = clank_throw_speed_us;
        if (hero_us.hand_history[13][3].w != 0.0f) {
            yaw = hero_us.hand_history[13][3].w;
        }
        hero_point_local_us(&va, 1, 0.4f, -0.2f, 0.45f);
        if (hero_us.state == 1) {
            f32 lim;

            pitch = D_L19_001E2098_003AD580[0];
            yaw = angle_add_us(-D_L19_001E2114_003AD580[0], yaw);
            yaw = angle_add_us(yaw, 0.32f);
            lim = clank_throw_max_elevation_us;
            if (lim < yaw) {
                yaw = lim;
            }
            if (yaw < -lim) {
                yaw = -lim;
            }
        }
        dir_from_angles_us(&vb, roll, pitch, yaw);
        throw_landing_find_us(scale, &va, &vb, &hero_us.hand_history[13][1], &hero_us.hand_history[13][2], hero_us.body_moby, 0, (s32)&vc);
        hero_us.unk_1A54 = 1;
        k = hero_us.state_type;
        if (k == 0 || k == 4 || k == 1) {
            if (timer_tick_us(hero_us.hand_history[14]) != 0 && (hero_pad_us->pressed & 0x28) != 0) {
                hero_play_sound(0x19, 0);
                if (hero_us.state != 1 && hero_us.state != 0x1D && hero_us.state_type != 4) {
                    hero_change_state_thran_us(0x4F, 1);
                }
                if (hero_us.charge_shot_moby != 0) {
                    moby_reenter_state(hero_us.charge_shot_moby);
                    hero_us.charge_shot_moby = 0;
                }
                hero_us.unk_1A60 = 0x28;
                eff = clank_throw_spawn_us(hero_us.body_moby, &va, &vb);
                hero_us.charge_shot_moby = eff;
                eff->unk_2C = eff->unk_2C * 1.7f;
            }
        }
    }
}
/* localdecomp:end func_L19_003AD580 */
