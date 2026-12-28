#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/effects/glow_update.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"

/* localdecomp:start func_L40_003DA9A0 */
#include "vu0.h"


typedef struct {
    f32 pulse_offset;
    f32 pulse_phase;
    s16 unk_08;
    s16 pad_A;
    f32 unk_0C;
    vu0_v4 pos;
    f32 dir[3];
    f32 unk_2C;
    u8 *sparkles[4];
    u8 pad_40[2];
    u8 unk_42;
    u8 unk_43;
    s16 unk_44[4];
    u8 pad_4C[4];
    f32 unk_50[4];
} GlowVars;

extern void *orb_direction_owner;
extern vu0_v4 glow_flare_directions[8] __attribute__((section(".sdata")));
extern const f32 glow_sparkle_pulse_steps[] __attribute__((section(".sdata")));
extern vu0_v4 mp_game_cameras;

extern void vec_set_length(void *, void *, f32);
extern f32 rand_range_mp(f32, f32);
extern s32 rand_below_mp(s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern void offset_down_gravity(void *, void *, void *, f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern void orb_trail_rotate_directions(void);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void draw_callback2_add(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void nanotech_l01_orb_position(void *, void *, s32);
extern void glow_sparkle_set(void *, void *, s32);
extern void orb_trail_update(void *);
extern void glow_draw(struct Moby *);

/*
 * Update of a glow (halo) moby that follows the moby and wears four sparkles: state 0 sets it up
 * (first one keeps a shared basis in `glow_flare_directions`), 1 and 2 follow the parent, bob the
 * sparkles and, when on screen (sphere_in_view_mp), queue its draw callback (`glow_draw`) and
 * place the sparkles (glow_sparkle_set); 3 ends it; 4 waits.
 * @param moby the glow moby.
 */
void glow_update(struct Moby *moby) {
    GlowVars *vars = moby->pvar;
    struct LaserRecord *parent;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    f32 zero;
    f32 yaw;
    vu0_v4 view_point;
    u8 sparkle_pos[16];

    switch (moby->state) {
    case 0:
        moby->state = 1;
        moby->mode_flags |= 0x41;
        moby->collision = 0;
        moby->class_byte = 0;
        moby->position = moby->parent->position;
        moby->rotation = moby->parent->rotation;
        vec_set_length(&vars->pos, &moby->matrix[2], 0.5f);
        vec_add_ab(&vars->pos, &vars->pos, &moby->position);
        *(s32 *)&vars->pulse_offset = 0;
        vars->unk_08 = 0;
        zero = vars->pulse_offset;
        vars->pulse_phase = rand_range_mp(zero, 3.1415927f);
        vars->unk_0C = zero;
        vars->unk_42 = 0;
        for (i = 0; i < 4; i++) {
            vars->unk_50[i] = rand_below_mp(0xFF);
            vars->unk_44[i] = 0x4B;
        }
        for (j = 3; j >= 0; j--) {
            vars->sparkles[j] = 0;
        }
        if (orb_direction_owner == 0) {
            mat3_from_euler_vu0(moby->matrix, &moby->rotation);
            orb_direction_owner = moby;
            moby->update_dist = 0xFF;
            vec_set_length(&glow_flare_directions[0], moby->matrix, 0.25f);
            glow_flare_directions[4] = moby->matrix[2];
            vec_set_length(&glow_flare_directions[1], &moby->matrix[1], 0.25f);
            glow_flare_directions[5] = moby->matrix[0];
            vec_set_length(&glow_flare_directions[2], &moby->matrix[2], 0.25f);
            glow_flare_directions[6] = moby->matrix[1];
            vec_add_ab(&glow_flare_directions[3], moby->matrix, &moby->matrix[2]);
            vec_set_length(&glow_flare_directions[3], &glow_flare_directions[3], 0.25f);
            vec3_cross(&glow_flare_directions[7], &glow_flare_directions[3], &moby->matrix[1]);
        }
        yaw = rand_range_mp(0.0f, 6.2831855f);
        dir_from_angles(vars->dir, 1.0f, yaw, rand_range_mp(-1.5707964f, 1.5707964f));
        vars->unk_2C = rand_range_signed_mp(0.785398f, 1.5707964f);
    case 1:
        parent = (struct LaserRecord *)moby->parent;
        moby->position = parent->position;
        *(vu0_q *)(&vars->pos) = *(vu0_q *)&parent->position;
        offset_down_gravity(&moby->position, &vars->pos, &vars->pos, -0.5f);
        moby->state = 2;
    case 2:
        *(vu0_q *)(&vars->pos) = *(vu0_q *)&moby->position;
        vars->pos.z += 0.5f;
        for (k = 0; k < 4; k++) {
            struct GlowSparkle *sparkle = (struct GlowSparkle *)vars->sparkles[k];
            if (sparkle != 0) {
                sparkle += 2;
                sparkle->unk_08 = fast_sin(sparkle->angle) * 0.15f + 0.25f;
                sparkle->angle = angle_add(sparkle->angle, glow_sparkle_pulse_steps[k]);
            }
        }
        vars->pulse_offset = fast_sin(vars->pulse_phase) * 0.06f;
        vars->pulse_phase = angle_add(vars->pulse_phase, 0.034906585f);
        if (orb_direction_owner == moby) {
            orb_trail_rotate_directions();
        }
        view_point = moby->position;
        offset_down_gravity(&moby->position, &view_point, &view_point, -0.5f);
        view_point.w = 1.0f;
        if (sphere_in_view_mp(&view_point, 0, 48.0f) >= 0) {
            draw_callback2_add(glow_draw, moby);
            vec_distance_xy(&moby->position, &mp_game_cameras);
            for (n = 0; n < 4; n++) {
                nanotech_l01_orb_position(moby, sparkle_pos, n);
                glow_sparkle_set(moby, sparkle_pos, n);
            }
        }
        do {
        } while (0); /* an empty macro: its loop note aligns the case 3 label (retail's nop) */
        break;
    case 3:
        orb_trail_update(moby);
        break;
    case 4:
        if (orb_direction_owner == moby) {
            orb_trail_rotate_directions();
        }
        break;
    }
}
/* localdecomp:end func_L40_003DA9A0 */

/* localdecomp:start func_L40_003DAE50 */
#include "vu0.h"


typedef struct {
    u8 pad_00[0x40];
    u32 col[4];
    u8 pad_50[0x20];
} GlowQuad;

typedef struct {
    unsigned long a;
    unsigned long b;
    unsigned long c;
    unsigned long d;
} GlowGsRegisters;

extern vu0_v4 camera_position;

extern long texture_tex0_get(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);

/*
 * Draw callback of a glow moby: sets the GS registers and draws a camera-facing billboard
 * (fx_billboard) coloured by the team byte at the parent's position.
 * @param moby the glow moby.
 */
void glow_draw(struct Moby *moby) {
    struct Glow2Vars *pvars;
    struct LaserRecord *parent;
    GlowQuad quad;
    GlowGsRegisters gs_regs;
    vu0_v4 to_camera;
    vu0_v4 side_axis;
    vu0_v4 up_axis;
    vu0_v4 pos;
    vu0_v4 camera_offset;
    u32 color;
    vu0_v4 *to_camera_ptr;
    f32 spin_degrees;

    pvars = moby->pvar;
    if (moby == 0 || pvars == 0) {
        return;
    }
    gs_regs.b = texture_tex0_get(0x15);
    gs_regs.c = 0xFF9000000260;
    gs_regs.d = 0x1000000044;
    gs_regs.a = 0;
    packet_set_gs_register(0x47, 0x53001);
    if (moby->state == 1) {
        parent = (struct LaserRecord *)moby->parent;
        moby->position = parent->position;
        pvars->position = parent->position;
        offset_down_gravity(&moby->position, &pvars->position, &pvars->position, -0.5f);
    }
    to_camera_ptr = &to_camera;
    pos.x = moby->position.x;
    pos.y = moby->position.y;
    pos.z = moby->position.z;
    offset_down_gravity(&moby->position, &pos, &pos, -0.5f - pvars->unk_00);
    pos.w = 1.0f;
    vec_sub_ba(&camera_offset, &camera_position, &pos);
    vec_set_length(to_camera_ptr, &camera_offset, 1.0f);
    vec3_cross(&side_axis, to_camera_ptr, &moby->parent->matrix[2]);
    vec_set_length(&side_axis, &side_axis, 1.0f);
    vec3_cross(&up_axis, &side_axis, to_camera_ptr);
    color = pvars->unk_43 ? 0x50804080 : 0x50804040;
    quad.col[3] = color;
    quad.col[2] = color;
    quad.col[1] = color;
    quad.col[0] = color;
    spin_degrees = rand_range_mp(-0.15f, -0.3f);
    pvars->angle = angle_add(pvars->angle, spin_degrees * DEG_TO_RAD(1.0f));
    fx_billboard(&pvars->position, 0x43, 0x4FFF4040, 1, 0.4f, 0.0f, pvars->angle);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L40_003DAE50 */
