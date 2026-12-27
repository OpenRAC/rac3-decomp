#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L40_0042D4C8 */
extern u8 shock_bolt_strand_points[];
__asm__(".extern D_L40_00247940, 4");
__asm__(".extern D_L40_00247944, 4");
__asm__(".extern D_L40_00247948, 4");
extern s32 shock_bolt_inner_color;
extern s32 shock_bolt_main_outer_color;
extern s32 shock_bolt_side_outer_color;
extern void lightning_strand_draw(void *, s32, s32, s32, f32, f32, f32, s32, s32);

/*
 * Draw callback for the Shock Droid bolt: draws four glow strips (one of 50 by 50 and three of 15
 * by 15 samples) from the points table `shock_bolt_strand_points` with `lightning_strand_draw`.
 */
void shock_bolt_draw_callback(void) {
    lightning_strand_draw(shock_bolt_strand_points, 0x32, 0x32, 10, 0.07f, 0.15f, 0.2f, shock_bolt_inner_color, shock_bolt_main_outer_color);
    lightning_strand_draw(shock_bolt_strand_points + 0xA0, 15, 15, 10, 0.03f, 0.09f, 0.2f, shock_bolt_inner_color, shock_bolt_side_outer_color);
    lightning_strand_draw(shock_bolt_strand_points + 0x140, 15, 15, 10, 0.03f, 0.09f, 0.2f, shock_bolt_inner_color, shock_bolt_side_outer_color);
    lightning_strand_draw(shock_bolt_strand_points + 0x1E0, 15, 15, 10, 0.03f, 0.09f, 0.2f, shock_bolt_inner_color, shock_bolt_side_outer_color);
}
/* localdecomp:end func_L40_0042D4C8 */

/* localdecomp:start func_L40_0042D5D8 */
#include "vu0.h"

extern vu0_v4 camera_position;
extern u8 particle_texture_table[];
extern f32 fast_atan2(f32, f32);
extern f32 rand_range_mp(f32, f32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern struct ShockBoltImpactRecord *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern struct ShockBoltImpactRecord *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x184];
    /* 0x184 */ u8 *unk_184;
} ShockBoltDrawCallbackParticleTable;


/*
 * Bursts 20 puffs of dark smoke and 20 sparks (orange embers) at position, the sparks thrown
 * towards the camera within 80 degrees (the two extra arguments of the callers are not declared).
 * @param position the impact point.
 */
void shock_bolt_impact_effects(vu0_v4 *position) {
    vu0_v4 dir;
    vu0_v4 vel;
    vu0_v4 at;
    vu0_v4 pt;
    f32 heading;
    f32 speed;
    f32 size;
    f32 tilt;
    f32 yaw;
    s32 n;
    s32 i;
    struct ShockBoltImpactRecord *q;
    struct ShockBoltImpactRecord2 *data;
    s32 alpha_value = 0x7F;
    s32 col;

    vec_sub_ab(&dir, &camera_position, position);
    heading = fast_atan2(dir.x, dir.y);
    for (i = 0; i < 20; i++) {
        ShockBoltDrawCallbackParticleTable *particle_table = particle_texture_table;
        col = (alpha_value << 24) | 0xFF8040;
        speed = rand_range_mp(0.2f, 3.0f);
        qzero(&at);
        at.z = -1.0f;
        vec_scale(&vel, &at, -(speed * 0.020000001f));  /* 0x3CA3D70B: PAL's 50 Hz frame step (NTSC-U's twin has 1/60) */
        n = rand_range_signed_mp(1.0f, 2.0f);
        size = rand_range_mp(0.3f, 0.75f) * 210000.0f;
        pt.x = position->x + rand_range_signed_mp(0.0f, 0.2f);
        pt.y = position->y + rand_range_signed_mp(0.0f, 0.2f);
        pt.z = position->z + rand_range_signed_mp(0.0f, 0.2f);
        q = particle_spawn_smoke(&pt, 0.0f, 1.0f, 1.01f, size, n, &vel, 0x7F202020, 0);
        if (q != 0) {
            q->unk_03 = 0x44;
            q->unk_0A = 0x4B;
            q->unk_09 = 0x44;
            data = (u8 *)q + 0x20;
            data->unk_1C = 4.0f;
            data->unk_04 = 3;
            data->unk_0A = 0x30;
            data->unk_0B = q->unk_0A;
        }
        speed = rand_range_mp(1.0f, 2.0f);
        tilt = rand_range_mp(0.0f, 1.3962634f);
        yaw = angle_add(heading, rand_range_signed_mp(0.0f, 1.3962634f));
        dir_from_angles(&vel, speed * 0.020000001f, yaw, tilt);  /* 0x3CA3D70B: PAL's 50 Hz frame step (NTSC-U's twin has 1/60) */
        pt.x = position->x + rand_range_signed_mp(0.0f, 0.1f);
        pt.y = position->y + rand_range_signed_mp(0.0f, 0.1f);
        pt.z = position->z + rand_range_signed_mp(0.0f, 0.1f);
        q = particle_spawn_ember(&pt, &vel, 0x19, alpha_value, col, n, rand_range_mp(0.25f, 0.7f) * 210000.0f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (q != 0) {
            q->unk_02 = (particle_table->unk_184)[6];
        }
    }
}
/* localdecomp:end func_L40_0042D5D8 */
