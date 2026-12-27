#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/effects/ribbon_glow_draw.h"
#include "pvars/shared_effects.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/sound.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/effects_types.h"
#include "structs/globals_gameplay.h"
#include "structs/enemy.h"

typedef union {
    vu0_q q;
    f32 f[4];
} ShieldMatrixRow;
extern void moby_remove(RibbonGlowDrawView *);


/* localdecomp:start func_L01_00340670 */
extern vu0_v4 camera_position;
extern s32 ribbon_glow_core_texture;
__asm__(".extern D_L01_001DD160, 4");
extern s32 ribbon_glow_halo_texture;
__asm__(".extern D_L01_001DD164, 4");
extern s32 ribbon_glow_core_color;
__asm__(".extern D_L01_001DD130, 4");
extern s32 ribbon_glow_halo_color;
__asm__(".extern D_L01_001DD134, 4");
typedef struct {
    vu0_v4 m[4];
    s32 col[4];
    f32 uv[8];
    long unk_70, tex0, unk_80, unk_88;
} __attribute__((aligned(16))) Q_00340670;

extern void vec_scale(void *, void *, f32);
extern void fx_quad_draw(void *, void *, s32);
extern long fx_tex0(s32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec_length(void *);
extern void packet_set_gs_register(s32, unsigned long);

/* Draws a ribbon through a list of points as two camera-facing strips: a continuous core of
   half-width w0 and, over it, one separate glow quad per segment of half-width w1, stretched
   past both ends by the fraction k. a1 and a2 are their alphas; both fade out at the ends. */
void ribbon_glow_draw(void *points, s32 core_alpha, s32 glow_alpha, s32 count, f32 core_half_width, f32 glow_half_width, f32 stretch) {
    Q_00340670 core_quad;
    Q_00340670 glow_quad;
    vu0_v4 side;
    vu0_v4 glow_side;
    vu0_v4 from_camera;
    vu0_v4 segment;
    vu0_v4 v;
    vu0_v4 w;
    vu0_v4 t;
    vu0_v4 u;
    vu0_v4 to_camera;
    vu0_v4 overlap;
    vu0_v4 *p = points;
    s32 core_color;
    s32 glow_color;
    f32 len;
    f32 m0;
    f32 m1;
    f32 l0;
    f32 l1;
    s32 i;

    core_quad.tex0 = fx_tex0(ribbon_glow_core_texture);
    core_color = ribbon_glow_core_color | (core_alpha << 24);
    core_quad.unk_88 = 0x8000000048L;
    core_quad.unk_80 = 0xFF9000000260L;
    core_quad.unk_70 = 0;
    core_quad.col[0] = core_quad.col[1] = core_quad.col[2] = core_quad.col[3] = core_color;
    glow_quad.tex0 = fx_tex0(ribbon_glow_halo_texture);
    glow_quad.unk_88 = core_quad.unk_88;
    glow_quad.unk_80 = core_quad.unk_80;
    glow_quad.unk_70 = core_quad.unk_70;
    glow_color = ribbon_glow_halo_color | (glow_alpha << 24);
    glow_quad.col[0] = glow_quad.col[1] = glow_quad.col[2] = glow_quad.col[3] = glow_color;
    glow_quad.uv[0] = 0.0f;
    glow_quad.uv[1] = 0.0f;
    glow_quad.uv[2] = 0.0f;
    glow_quad.uv[3] = 1.0f;
    glow_quad.uv[4] = 1.0f;
    glow_quad.uv[5] = 0.0f;
    glow_quad.uv[6] = 1.0f;
    glow_quad.uv[7] = 1.0f;
    core_quad.uv[0] = 0.0f;
    core_quad.uv[1] = 0.0f;
    core_quad.uv[2] = 0.0f;
    core_quad.uv[3] = 1.0f;
    core_quad.uv[4] = 1.0f;
    core_quad.uv[5] = 0.0f;
    core_quad.uv[6] = 1.0f;
    core_quad.uv[7] = 1.0f;

    vec_sub_ab(&from_camera, &p[0], &camera_position);
    vec_sub_ab(&segment, &p[1], &p[0]);
    vec3_cross(&side, &segment, &from_camera);
    m0 = vec_length(&side);
    if (m0 != 0.0f) {
        m0 = 1.0f / m0;
    }
    vec_scale(&side, &side, core_half_width * m0);
    vec_add_ba(&core_quad.m[0], &p[0], &side);
    vec_sub_ab(&core_quad.m[1], &p[0], &side);

    for (i = 1; i < count - 1; i++) {
        vec_sub_ab(&from_camera, &p[i], &camera_position);
        vec_sub_ab(&segment, &p[i + 1], &p[i]);
        vec3_cross(&side, &segment, &from_camera);
        m1 = vec_length(&side);
        if (m1 != 0.0f) {
            m1 = 1.0f / m1;
        }
        vec_scale(&side, &side, core_half_width * m1);
        vec_add_ba(&core_quad.m[2], &p[i], &side);
        vec_sub_ab(&core_quad.m[3], &p[i], &side);
        if (i == 1) {
            core_quad.col[0] = core_quad.col[1] = ribbon_glow_core_color;
        } else if (i == count - 2) {
            core_quad.col[2] = core_quad.col[3] = ribbon_glow_core_color;
        } else if (i == 2) {
            core_quad.col[0] = core_quad.col[1] = core_color;
        }
        fx_quad_draw(&core_quad, 0, 0);
        core_quad.m[0] = core_quad.m[2];
        core_quad.m[1] = core_quad.m[3];
    }

    for (i = 0; i < count - 1; i++) {
        vec_sub_ab(&t, &p[i], &camera_position);
        vec_sub_ab(&u, &p[i + 1], &camera_position);
        l0 = vec_length(&t);
        l1 = vec_length(&u);
        if (l1 < l0) {
            if (l1 == 0.0f) {
                u = t;
            } else {
                vec_scale(&u, &u, l0 / l1);
            }
        } else {
            if (l0 == 0.0f) {
                t = u;
            } else {
                vec_scale(&t, &t, l1 / l0);
            }
        }
        vec_add_ba(&v, &camera_position, &t);
        vec_add_ab(&w, &camera_position, &u);
        vec_sub_ba(&segment, &w, &v);
        vec_scale(&overlap, &segment, stretch);
        vec_sub_ab(&v, &v, &overlap);
        vec_add_ab(&w, &w, &overlap);
        vec_sub_ab(&to_camera, &camera_position, &v);
        vec3_cross(&side, &to_camera, &segment);
        len = vec_length(&side);
        if (len != 0.0f) {
            len = 1.0f / len;
        }
        vec_scale(&glow_side, &side, glow_half_width * len);
        vec_add_ba(&glow_quad.m[0], &v, &glow_side);
        vec_sub_ab(&glow_quad.m[1], &v, &glow_side);
        vec_add_ba(&glow_quad.m[2], &w, &glow_side);
        vec_sub_ab(&glow_quad.m[3], &w, &glow_side);
        if (i == 0) {
            glow_quad.col[0] = glow_quad.col[1] = ribbon_glow_halo_color;
        } else if (i == count - 2) {
            glow_quad.col[2] = glow_quad.col[3] = ribbon_glow_halo_color;
        } else if (i == 1) {
            glow_quad.col[0] = glow_quad.col[1] = glow_color;
        }
        fx_quad_draw(&glow_quad, 0, 0);
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L01_00340670 */

/* localdecomp:start func_L01_00340C48 */
extern u8 D_L01_001DD180[8];
__asm__(".extern D_L01_001DD180, 8");
/* When a1 is 0, stores 4 in *a2 and returns the table at D_L01_001DD180; otherwise returns null. */
u8 *func_L01_00340C48(void *a0, s32 a1, s32 *count_out) {
    if (a1 == 0) {
        *count_out = 4;
        return D_L01_001DD180;
    }
    return 0;
}
/* localdecomp:end func_L01_00340C48 */

/* localdecomp:start func_L01_00340C68 */
extern f32 materialize_glow_grow_rate;
extern f32 materialize_moby_scale_rate;
extern void moby_set_state(char *, s32, s32);
extern f32 approach_float(f32 *, f32, f32);
extern void materialize_burst(struct Moby *);
extern void materialize_mobys_update(struct Moby *);
extern void draw_effect_quad(char *);
extern void draw_callback2_add(void (*)(void), char *);
extern void moby_set_colour_packed(char *, s32);

/* Update of a materialize effect. A glow quad grows first; then a burst of particles is thrown
   and the hidden mobys scale and fade into view. When done it restores their mode flags and
   colors and removes itself. */
void UpdateTimedChildEffects(struct Moby *effect)
{
    struct UpdateTimedChildEffectsVars2 *vars = effect->pvar;
    char **mobys;
    int count;
    float one;
    switch (effect->state) {
    case 0:
        moby_set_state(effect, 1, -1);
        break;
    case 1:
        one = 1.0f;
        if (vars->width < one) {
            approach_float((float *)&vars->width, one, materialize_glow_grow_rate * 0.020000001f);
        } else {
            mobys = (char **)((s8 *)vars + 0x10);
            if (!(vars->unk_0C < one))
                goto cleanup;
            if (vars->unk_04 == 0) {
                vars->unk_04 = 1;
                materialize_burst(effect);
            }
            materialize_mobys_update(effect);
            approach_float((float *)&vars->unk_0C, one, materialize_moby_scale_rate * 0.020000001f);
        }
        goto update;
    cleanup:
        count = 3;
        vars += 3;
        do {
            if (*mobys) {
                ((struct Moby *)*mobys)->mode_flags = ((unsigned short *)vars)[-8];
                moby_set_colour_packed(*mobys, *(int *)vars);
            }
            vars = (struct UpdateTimedChildEffectsVars2 *)&vars->unk_04;
            count--;
            mobys++;
        } while (count >= 0);
        moby_remove((RibbonGlowDrawView *)effect);
        break;
    update:
        draw_callback2_add(draw_effect_quad, effect);
        break;
    }
}
/* localdecomp:end func_L01_00340C68 */

/* localdecomp:start func_L01_00340DC0 */
typedef struct {
    u8 pad0[0xC];
    f32 scale;
    u8 *moby[4];
    u8 pad20[0x10];
    s32 color[4];
    u8 offset[3][4];
    u8 angle[3][4];
} MaterializeVars;
/* Updates the effect's mobys: moby[0] is scaled by vars->scale and coloured, mobys 1..3 are
   placed at their packed offsets and angles in moby[0]'s frame and coloured the same way. */
void materialize_mobys_update(struct Moby *self) {
    extern void mat3_from_euler_vu0(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern s32 colour_lerp(u32, s32, f32);
    extern void moby_set_colour_packed(char *, s32);
    extern void refresh_moby_spatial_bounds_from_basis(void *);
    extern void vec_unpack_biased_bytes(void *, void *);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void matrix_multiply(void *, void *, void *);
    vu0_v4 offset;
    vu0_v4 angles;
    MaterializeVars *vars = self->pvar;
    s32 i;
    if (((struct Moby *)vars->moby[0])->pclass) {
        ((struct Moby *)vars->moby[0])->mode_flags &= 0xFFFE;
        vars->moby[0][0x31] = 1;
        ((struct Moby *)vars->moby[0])->collision = ((struct MobyClass *)((struct Moby *)vars->moby[0])->pclass)->collision;
    }
    mat3_from_euler_vu0(vars->moby[0] + 0xC0, vars->moby[0] + 0xF0);
    vec_scale(vars->moby[0] + 0xC0, vars->moby[0] + 0xC0, vars->scale);
    vec_scale(vars->moby[0] + 0xD0, vars->moby[0] + 0xD0, vars->scale);
    moby_set_colour_packed(vars->moby[0], colour_lerp(0x80FF8000, vars->color[0], vars->scale));
    refresh_moby_spatial_bounds_from_basis(vars->moby[0]);
    for (i = 1; i < 4; i++) {
        if (vars->moby[i]) {
            if (((struct Moby *)vars->moby[i])->pclass) {
                ((struct Moby *)vars->moby[i])->mode_flags &= 0xFFFE;
                vars->moby[i][0x31] = 1;
                ((struct Moby *)vars->moby[i])->collision = ((struct MobyClass *)((struct Moby *)vars->moby[i])->pclass)->collision;
            }
            vec_unpack_biased_bytes(&offset, vars->offset[i - 1]);
            vec_rotate_by_matrix(&offset, &offset, vars->moby[0] + 0xC0);
            vec_add_ba(vars->moby[i] + 0x10, vars->moby[0] + 0x10, &offset);
            vec_unpack_biased_bytes(&angles, vars->angle[i - 1]);
            mat3_from_euler_vu0(vars->moby[i] + 0xC0, &angles);
            matrix_multiply(vars->moby[i] + 0xC0, vars->moby[0] + 0xC0, vars->moby[i] + 0xC0);
            moby_set_colour_packed(vars->moby[i], colour_lerp(0x80FF8000, vars->color[i], vars->scale));
            refresh_moby_spatial_bounds_from_basis(vars->moby[i]);
        }
    }
}
/* localdecomp:end func_L01_00340DC0 */

/* localdecomp:start func_L01_00340FB0 */
#include "vu0.h"
__asm__(".extern D_L01_001DD188, 8");
__asm__(".extern D_L01_001DD190, 8");
__asm__(".extern D_L01_001DD198, 8");
__asm__(".extern D_L01_001DD1A0, 8");
extern MaterializeFloatRange materialize_burst_speed_range;
extern MaterializeIntRange materialize_burst_life_range;
extern MaterializeIntRange materialize_burst_color_range;
extern MaterializeFloatRange materialize_burst_sizes;
extern MaterializeFloatRange materialize_burst_angle_step_range[];
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern s32 rand_below(s32);
extern void particle_spawn_drift(void *, void *, s32, s32, u8, s32, s32, s32, f32);
/* Throws 32 pairs of drifting particles outward in a ring from half a unit above the moby, with
   random speed, color and lifetime. */
void materialize_burst(struct Moby *effect) {
    vu0_v4 pos;
    s32 i;
    s32 lifetime, color;
    f32 angle = 0.0f;
    f32 r;
    pos = effect->position;
    pos.z += 0.5f;
    {
    MaterializeFloatRange radius = { materialize_burst_speed_range.world_size * 0.020000001f, materialize_burst_speed_range.world_size2 * 0.020000001f };
    MaterializeFloatRange angleRange = materialize_burst_angle_step_range[0];
    vu0_v4 vel;
    i = 31;
    do {
        i--;
        lifetime = (rand_int(materialize_burst_life_range.lo, materialize_burst_life_range.hi) * 5 + 2) / 6;
        color = colour_lerp(materialize_burst_color_range.lo, materialize_burst_color_range.hi, rand_range(0.0f, 1.0f));
        r = rand_range(radius.world_size, radius.world_size2);
        vel.x = fast_cos(angle) * r;
        vel.y = fast_sin(angle) * r;
        vel.z = 0.0f;
        angle = angle_add(angle, rand_range(angleRange.world_size, angleRange.world_size2));
        particle_spawn_drift(&pos, &vel, color, lifetime, rand_below(255), 0, 64, 0, materialize_burst_sizes.world_size);
        vec_scale(&vel, &vel, 0.8f);
        particle_spawn_drift(&pos, &vel, color, lifetime, rand_below(255), 0, 64, 0, materialize_burst_sizes.world_size2);
    } while (i >= 0);
    }
}
/* localdecomp:end func_L01_00340FB0 */

/* localdecomp:start func_L01_003411A8 */
#include "vu0.h"
typedef struct {
    vu0_q vertex[4];
    s32 color[4];
    f32 uv[4][2];
    long mode, texture, alpha, bits;
} MaterializeGlowPacket;
extern f32 camera_position_yaw[];
extern f32 materialize_glow_start_height_extra, materialize_glow_pulse_size;
extern s32 materialize_glow_colors[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DD22C, 4");
__asm__(".extern D_L01_001DD230, 4");
__asm__(".extern D_L01_001DD220, 4");
__asm__(".extern D_L01_001DD1B4, 4");
__asm__(".extern D_L01_001DD1B8_003411A8, 4");
__asm__(".extern D_L01_001DD1C0, 4");
__asm__(".extern D_L01_001DD1E0, 4");
extern f32 materialize_glow_uv_u[] __attribute__((section(".sdata")));
extern f32 materialize_glow_uv_v[2];
extern vu0_q materialize_glow_corners[] __attribute__((section(".sdata")));
extern s32 materialize_glow_texture, D_L01_001DD1B4, D_L01_001DD1B8_003411A8;
/* DrawEffectQuad: the shield charger's glow quad, scaled by its charge (vars+8) and pulse (vars+12),
   drawn twice. The colour pair is `materialize_glow_colors`[0..1] while charging and [1..2] when full: the
   [1] and [2] accesses are symbol+offset loads, which gcc never puts in a delay slot.
   Defined under an alias because block 00340C68 declares it as a void(void) callback. */
void draw_effect_quad_003411A8(u8 *obj) __asm__("func_L01_003411A8");
/* Draws the glow of a moby that appears: a quad that turns with the camera, grows and pulses. */
void draw_effect_quad_003411A8(u8 *obj)
{
    extern void matrix_from_angles(f32 *, f32 *);
    extern void vec_scale(void *, void *, f32);
    extern s32 colour_lerp(s32, s32, f32);
    extern long fx_tex0(s32);
    extern void fx_quad_draw(void *, void *, s32);
    MaterializeGlowPacket packet;
    f32 matrix[4][4];
    vu0_v4 angles, zero;
    struct UpdateTimedChildEffectsVars2 *vars;
    f32 width, height, extra;
    s32 color, i;
    *(vu0_q *)&zero = 0;
    vars = ((struct Moby *)obj)->pvar;
    zero.z = camera_position_yaw[0];
    angles = zero;
    matrix_from_angles(matrix[0], (f32 *)&angles);
    width = vars->width;
    height = (1.0f-width)*materialize_glow_start_height_extra+1.0f;
    extra = materialize_glow_pulse_size * vars->unk_0C;
    width += extra;
    height += extra;
    vec_scale(matrix[0],matrix[0],width);
    vec_scale(matrix[1],matrix[1],width);
    vec_scale(matrix[2],matrix[2],height);
    *(vu0_q *)matrix[3] = *(vu0_q *)&((struct Moby *)obj)->position;
    matrix[3][2] -= materialize_glow_pulse_size * vars->unk_0C * 0.5f;
    matrix[3][3] = 1.0f;
    {
        f32 w = vars->width;
        if (w < 1.0f)
            color = colour_lerp(materialize_glow_colors[0],materialize_glow_colors[1],w);
        else color = colour_lerp(materialize_glow_colors[1],materialize_glow_colors[2],vars->unk_0C);
    }
    for (i=0;i<4;i++) {
        packet.color[i] = color;
        packet.uv[i][0] = materialize_glow_uv_u[i*2];
        packet.uv[i][1] = materialize_glow_uv_v[i*2];
        packet.vertex[i] = materialize_glow_corners[i];
    }
    packet.texture = fx_tex0(materialize_glow_texture);
    packet.bits = ((long)D_L01_001DD1B4 << 2) | ((long)D_L01_001DD1B8_003411A8 << 6) | 0x8000000000L;
    packet.alpha = 0xFF9000000260L;
    packet.mode = 5;
    fx_quad_draw(&packet,matrix,1);
    fx_quad_draw(&packet,matrix,1);
}
/* localdecomp:end func_L01_003411A8 */

/* localdecomp:start func_L01_003413D0 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ u8 *mobys[4];
    /* 0x20 */ s32 flags[4];
    /* 0x30 */ s32 colors[4];
} MaterializeSpawnVars;
/* Spawns a materialize effect (class 0x9BB) for a moby and up to three attached ones: records
   their mode flags, colors and offsets from the first, moves the first to the given position and
   rotation and hides them all. Returns 1, or 0 if no moby slot was free. */
s32 materialize_effect_spawn(struct MaterializeEffectTarget *target, vu0_q *pos, vu0_q *rot, u8 **attachments, s32 count) {
    extern struct Moby *moby_spawn(s32, s32);
    extern s32 moby_get_colour_packed(void *);
    extern void matrix_transpose_rotation(void *, void *);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void vec_pack_scaled_bytes(void *, void *);
    extern void matrix_multiply(void *, void *, void *);
    extern void matrix_to_angles(void *, void *);
    extern void mat3_from_euler_vu0(void *, void *);
    vu0_q matrix[4];
    vu0_q delta[1];
    vu0_q transform[3];
    vu0_q angles;
    struct Moby *effect = moby_spawn(0x9BB, 0x80);
    MaterializeSpawnVars *vars;
    s32 i;
    if (effect) {
    effect->parent = target;
    effect->update_dist = 0xFF;
    vars = effect->pvar;
    *(vu0_q *)&effect->position = *pos;
    vars->mobys[0] = target;
    vars->flags[0] = target->unk_34;
    vars->colors[0] = moby_get_colour_packed(target);
    matrix_transpose_rotation(matrix, target->unk_C0);
    for (i = 0; i < count && i < 3; i++) {
        if (attachments[i]) {
            vars->mobys[i + 1] = attachments[i];
            vars->flags[i + 1] = ((struct MaterializeEffectSpawnRecord *)attachments[i])->unk_34;
            vars->colors[i + 1] = moby_get_colour_packed(attachments[i]);
            vec_sub_ba(&delta, attachments[i] + 0x10, &target->unk_10);
            vec_rotate_by_matrix(&delta, &delta, matrix);
            vec_pack_scaled_bytes(&delta, (u8 *)vars + 0x40 + (i << 2));
            matrix_multiply(transform, matrix, attachments[i] + 0xC0);
            matrix_to_angles(transform, &angles);
            vec_pack_scaled_bytes(&angles, (u8 *)vars + 0x4C + (i << 2));
            ((struct MaterializeEffectSpawnRecord *)attachments[i])->unk_34 |= 0x102;
            ((struct MaterializeEffectSpawnRecord *)attachments[i])->unk_34 |= 1;
            attachments[i][0x31] = 0;
            ((struct MaterializeEffectSpawnRecord *)attachments[i])->unk_98 = 0;
        }
    }
    *(vu0_q *)&target->unk_10 = *pos;
    *(vu0_q *)&target->unk_F0 = *rot;
    mat3_from_euler_vu0(target->unk_C0, &target->unk_F0);
    target->unk_98 = 0;
    target->unk_31 = 0;
    target->unk_34 |= 0x103;
    return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003413D0 */

/* localdecomp:start func_L01_003415F8 */
__asm__(".extern D_L01_001DD298, 4");
extern s32 shield_moby;
__asm__(".extern D_L01_001DD260, 4");
extern f32 shield_trail_radius;
__asm__(".extern D_L01_001E19D4, 4");
extern f32 shield_arc_alpha_scale;
extern u8 D_L01_001FE62C[];
extern s32 moby_class_table[];
extern vu0_q hero_position;
extern s32 shield_trail_point_counts[] __attribute__((section(".sdata")));
extern s32 shield_sparkle_particles[] __attribute__((section(".sdata")));
extern s16 shield_arc_frames_left[] __attribute__((section(".sdata")));
extern vu0_v4 shield_trail_offsets[][20];
extern vu0_v4 shield_trail_axes[] __attribute__((section(".sdata")));
/* Raises the shield: if none is up and a round of ammo can be taken, spawns the shield moby
   (class 0x1192 from level 4, else 0xA5C), initializes its arcs, trails and points, and returns
   it. With a shield already up, or no ammo, plays a refusal sound and returns 0. */
struct Moby *shield_charger_fire(s32 level) {
    extern s32 ammo_use(s32, s32);
    extern void sound_start(void *, s32, s32, void *, s32);
    extern struct Moby *moby_spawn(s32, s32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void shield_charger_points(s32);
    extern f32 shield_charger_points_get_003415F8(void);
    extern void moby_play_sound(s32, s32, void *);
    struct Moby *shield;
    struct ShieldChargerFireVars *vars;
    s32 i;
    s32 j, k, n, t;
    void *y, *z;
    vu0_v4 *vectors, *sum;
    s16 *short_timers;
    s32 *counts;
    s32 shield_class;
    if (shield_moby) {
        sound_start(*(u8 **)&((struct Moby *)moby_class_table[D_L01_001FE62C[0]])->next + 0x80, 0, 0, &hero_position, 0x400);
        return 0;
    } else if (!ammo_use(0x16, 1)) {
        sound_start(((struct Moby *)moby_class_table[D_L01_001FE62C[0]])->next, 0, 0, &hero_position, 0x400);
        return 0;
    }
    shield_class = (level >= 4) ? 0x1192 : 0xA5C;
    shield = moby_spawn(shield_class, 0x80);
    if (shield) {
        vu0_v4 *dst = &shield_trail_axes[1];

        vars = shield->pvar;
        shield_moby = (s32)shield;
        shield->mode_flags |= 0x41;
        shield->update_dist = 0xFF;
        shield->state = 1;
        mat3_from_euler_vu0(shield->matrix, &shield->rotation);
        z = &shield->matrix[2];
        y = &shield->matrix[1];
        for (i = 3; i >= 0; i--) shield_trail_point_counts[i] = 0;
        vectors = &shield_trail_offsets[0][0];
        sum = vectors + 60;
        short_timers = (s16 *)(vars->unk_18);
        vec_set_length(vectors, shield->matrix, shield_trail_radius);
        counts = (s32 *)(vars->unk_20);
        shield_trail_axes[0] = shield->matrix[2];
        vec_set_length(vectors + 20, y, shield_trail_radius);
        *(vu0_q *)dst = *(vu0_q *)&shield->matrix[0];
        vec_set_length(vectors + 40, z, shield_trail_radius);
        shield_trail_axes[2] = shield->matrix[1];
        vec_add_ba(sum, shield->matrix, &shield->matrix[2]);
        vec_set_length(sum, sum, shield_trail_radius);
        vec3_cross(&shield_trail_axes[3], sum, y);
        for (j=7; j>=0; j--) shield_sparkle_particles[j] = 0;
        for (k=4; k>=0; k--) shield_arc_frames_left[k] = 0;
        shield_arc_alpha_scale = 1.0f;
        shield_charger_points(level);
        vars->unk_00 = shield_charger_points_get_003415F8();
        *(vu0_q *)&shield->position = hero_position;
        vars->unk_0C = -1;
        vars->unk_10 = 0;
        vars->unk_14 = 0x19;
        for (n=3; n>=0; n--) short_timers[n] = 0;
        for (t=3; t>=0; t--) counts[t] = 0;
        moby_play_sound(1, 0, shield);
    }
    return shield;
}
/* localdecomp:end func_L01_003415F8 */

/* localdecomp:start func_L01_00341910 */
typedef struct {
    f32 last_points;
    s16 flash_frames;
    s16 pad6;
    s32 color;
    s32 sound_slot;
    f32 zap_cooldown;
    s32 bolt_cooldown;
    s16 target_timers[4];
    u8 *targets[4];
} ShieldVars;
__asm__(".extern D_L01_001DD240, 4");
__asm__(".extern D_L01_001DD248, 4");
__asm__(".extern D_L01_001DD258, 4");
__asm__(".extern D_L01_001DD25C, 4");
__asm__(".extern D_L01_001DD260, 4");
__asm__(".extern D_L01_001DD278, 4");
__asm__(".extern D_L01_001DD27C, 4");
__asm__(".extern D_L01_001DD280, 4");
__asm__(".extern D_L01_001DD284, 4");
__asm__(".extern D_L01_001DD288, 4");
__asm__(".extern D_L01_001DD28C, 4");
__asm__(".extern D_L01_001DD294, 4");
__asm__(".extern D_L01_001DD298, 4");
extern s32 game_mode_current;
extern s32 D_L01_001DD240;
extern f32 shield_shell_scale;
extern f32 shield_bolt_range;
extern s32 shield_bolts_fired;
extern s32 shield_sparkle_life_min;
extern s32 shield_sparkle_life_max;
extern f32 shield_sparkle_size;
extern u32 shield_sparkle_alpha_bits;
extern s32 shield_sparkle_texture_type;
extern f32 shield_arc_step_length;
extern s32 shield_flash_frames;
extern struct Hero hero;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern u8 sound_slots_base[];
extern u8 item_xp[];
/* .sdata: rac2's MACRO_ADDR (retail's unsplit la), as this file's `shield_sparkle_particles`. */
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 *ball_touched_mobys[];
extern s32 shield_sparkle_timers[] __attribute__((section(".sdata")));
extern s16 shield_arc_alphas[] __attribute__((section(".sdata")));
extern s16 shield_arc_lifetimes[] __attribute__((section(".sdata")));
extern vu0_v4 shield_arc_points[][10];


/* the head copy as an inline helper, as the matched L39 sibling's vcopy_005635D0. */
static __inline__ void vcopy_00341910(vu0_v4 *d, vu0_v4 *v)
{
    *d = *v;
}
void shield_draw(struct Moby *self);
/* Stops the shield's looping sound if its slot still belongs to the shield and is in use, and
   forgets the slot. */
static __inline__ void stop_00341910(u8 *self, ShieldVars *vars) {
    extern void sound_stop(s32);
    if (vars->sound_slot != -1) {
        struct SoundSlot *slot_record = sound_slots_base + (vars->sound_slot << 7);
        if (slot_record->owner == self && slot_record->state != 0)
            sound_stop(vars->sound_slot);
    }
    vars->sound_slot = -1;
}
/* Update of the shield: keeps it on the hero, runs its hum, turns lost shield points into weapon
   XP and a color flash, and removes it when it runs out. It damages enemies that touch it below
   level 4 and fires lightning bolts at nearby ones from level 4, and refreshes its sparkles and
   arcs. */
void shield_update(struct Moby *self) {
    extern s32 moby_play_sound(s32, s32, void *);
    extern void shield_charger_tick(void);
    extern void shield_charger_clear(void);
    extern s32 sound_slot_active_for_moby(struct Moby *, s32);
    extern f32 shield_charger_points_get(void);
    extern s32 shield_holds(f32 t);
    extern s32 timer_tick_short(void *);
    extern s32 timer_tick(void *);
    extern void moby_point_position(s32 a, s32 b, void *c);
    extern f32 rand_angle(void);
    extern void dir_from_angles(f32 *out, f32 length, f32 a, f32 b);
    extern ShieldSparkle *particle_spawn_follow_sparkle(void *, s32, s32, s32);
    extern s32 timer_tick_seconds(void *);
    extern s32 ball_damage(f32, void *, s32, void *, s32);
    extern struct DamageRecord *moby_damage_record(void *);
    extern void vec_set_length(void *out, void *in, f32 s);
    extern void damage_queue(void *, void *);
    extern void shield_zap_sparkles(vu0_q *at, s32 colour);
    extern s32 lightning_bolt_spawn(void *, s32, void *, s32, s32);
    extern void rand_direction(void *, f32, f32);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern u8 *particle_type_textures[];
    vu0_v4 tmp, v10, p;
    ShieldVars *vars;
    s32 gun_level, j, free_timer, sparkle_color;
    f32 t;
    struct Hero *hero_base;

    vars = self->pvar;
    if (game_mode_current != 0) return;
    *(vu0_q *)&self->position = hero_position;
    shield_charger_tick();
    if (game_mode_current == 0 && ((struct HeroPosition *)&hero_position)->state != 0x74) {
        if (sound_slot_active_for_moby(self, vars->sound_slot) == 0)
            vars->sound_slot = moby_play_sound(3, 4, self);
    } else if (sound_slot_active_for_moby(self, vars->sound_slot) != 0) {
        stop_00341910(self, vars);
    }
    gun_level = (weapon_table_l01 + item_weapon_rows[0x16])->level;
    if (gun_level >= 4 && self->oclass == 0xA5C && shield_charger_points_get() == 0.0f) {
        s32 saved_shield = shield_moby;
        shield_moby = 0;
        if (shield_charger_fire(gun_level)) {
            stop_00341910(self, vars);
            moby_play_sound(2, 0, self);
            shield_moby = 0;
            moby_remove((RibbonGlowDrawView *)self);
            return;
        }
        shield_moby = saved_shield;
    }
    t = shield_charger_points_get();
    if (shield_holds(t) == 0 || shield_bolts_fired == 0x28) {
        stop_00341910(self, vars);
        shield_bolts_fired = 0;
        shield_charger_clear();
        moby_play_sound(2, 0, self);
        shield_moby = 0;
        moby_remove((RibbonGlowDrawView *)self);
        return;
    }
    if (t != vars->last_points) {
        struct ItemXpRecord *pd = item_xp;
        pd->unk_58 += (s32)fabs_asm(vars->last_points - t) << 5;
        vars->last_points = t;
        vars->flash_frames = (shield_flash_frames * 5 + 2) / 6;
    }
    {
        f32 ratio = (f32)vars->flash_frames / (f32)((shield_flash_frames * 5 + 2) / 6);
        /* one `colour_lerp` call per arm, as rac2's ctx->colour = FastTweenColor(...) in each arm; cross-jumping
           merges them into retail's single call. */
        if (gun_level >= 4) {
            vars->color = colour_lerp(0xA06565, 0x3030A0, ratio);
        } else if (gun_level == 3) {
            vars->color = colour_lerp(0x905020, 0x2040A0, ratio);
        } else if (gun_level == 2) {
            vars->color = colour_lerp(0x205020, 0x3030A0, ratio);
        } else if (gun_level == 1) {
            vars->color = colour_lerp(0x204090, 0xA04020, ratio);
        } else {
            vars->color = colour_lerp(0x202090, 0xA02020, ratio);
        }
    }
    timer_tick_short(&vars->flash_frames);
    sparkle_color = 0x4080FF;
    {
        hero_base = &hero;
        vec_scale(&tmp, &hero_base->body_moby->matrix[2], 0.75f);
        vec_add_ab(&self->position, &hero_base->pos, &tmp);
        moby_point_position((s32)hero_base->body_moby, 10, &v10);
    }
    if (gun_level >= 2) sparkle_color = 0xFF8040;
    for (j = 0; j < 8; j++) {
        if (shield_sparkle_particles[j] == 0) {
            s32 life;
            ShieldSparkle *o;
            life = (rand_int(shield_sparkle_life_min, shield_sparkle_life_max) * 5 + 2) / 6;
            dir_from_angles((f32 *)&p, shield_trail_radius, rand_angle(), rand_angle());
            vec_add_ab(&p, &p, &v10);
            o = (ShieldSparkle *)(shield_sparkle_particles[j] = (s32)particle_spawn_follow_sparkle(&p, life, 2, 1));
            if (o) {
                ShieldSparkleFollow *hit_pos = &o->hit_pos;
                hit_pos->off[0] = o->pos[0] - self->position.x;
                hit_pos->off[1] = o->pos[1] - self->position.y;
                hit_pos->off[2] = o->pos[2] - self->position.z;
                hit_pos->unk_04 = self;
                o->unk_04 = shield_sparkle_alpha_bits | sparkle_color;
                o->unk_0C = shield_sparkle_size * 210000.0f;
                o->unk_02 = particle_type_textures[shield_sparkle_texture_type][1];
                shield_sparkle_timers[j] = life;
            }
            o = particle_spawn_follow_sparkle(&p, life, 2, 1);
            if (o) {
                ShieldSparkleFollow *hit_pos = &o->hit_pos;
                hit_pos->off[0] = o->pos[0] - self->position.x;
                hit_pos->off[1] = o->pos[1] - self->position.y;
                hit_pos->off[2] = o->pos[2] - self->position.z;
                hit_pos->unk_04 = self;
                o->unk_04 = 0x307F7F7F;
                o->unk_0C = shield_sparkle_size * 210000.0f * 0.3f;
                o->unk_02 = particle_type_textures[shield_sparkle_texture_type][1];
            }
        } else if (timer_tick(&shield_sparkle_timers[j])) {
            shield_sparkle_particles[j] = 0;
        }
    }
    timer_tick(&vars->bolt_cooldown);
    free_timer = 0;
    {
        s32 i;
        for (i = 0; i < 4; i++) {
            if (timer_tick_short(&vars->target_timers[i])) {
                vars->targets[i] = 0;
                free_timer = i;
            }
        }
    }
    if (timer_tick_seconds(&vars->zap_cooldown) && gun_level < 4) {
        ShieldZapHit dmg;
        vu0_v4 tmp2, hit_pos;
        s32 i, n;
        struct Moby *target;
        struct DamageRecord *damage_record;
        struct Hero *cam = &hero;
        n = ball_damage(shield_shell_scale * 0.3f, &self->position, 1, cam->body_moby, 0);
        if (n) {
            dmg.flags = 0x10000;
            dmg.one = 1;
            dmg.dir.w = 5627.9248f;
            dmg.kind = 3;
            dmg.damage = ((ShieldWeaponDamageRow *)(weapon_table_l01 + item_weapon_rows[0x16]))->damage;
            dmg.sub = 2;
            dmg.oclass = self->oclass;
            dmg.source = self;
            for (i = 0; i < n; i++) {
                target = ball_touched_mobys[i];
                if (target->in_view == 0 || target == 0 || target->state == 0xFE || target->state == 0xFD
                    || target->pclass == 0 || target->pclass->kind != 5)
                    continue;
                damage_record = moby_damage_record(target);
                if (damage_record != 0) {
                    if (damage_record->health <= 0.0f) continue;
                    vec_scale(&tmp2, &self->matrix[2], damage_record->aim_height);
                    vec_add_ab(&p, &target->position, &tmp2);
                } else {
                    p = target->position;
                }
                vec_sub_ab(&dmg, &p, &self->position);
                vec_set_length(&dmg, &dmg, 1.0f);
                damage_queue(target, &dmg);
                vec_scale(&tmp2, &dmg, shield_shell_scale * 0.3f);
                vec_add_ba(&hit_pos, &self->position, &tmp2);
                shield_zap_sparkles((vu0_q *)&hit_pos, vars->color);
                vars->zap_cooldown = 0.5f;
            }
        }
    }
    if (game_mode_current == 0 && gun_level >= 4 && vars->bolt_cooldown == 0) {
      hero_base = &hero;
      if (hero_base->no_firing == 0 && hero_base->item_slots[0].ticks >= 0x13) {
        s32 i, n;
        struct Moby *target;
        struct DamageRecord *damage_record;
        n = ball_damage(shield_bolt_range, &self->position, 1, hero_base->body_moby, 0);
        if (n)
        for (i = 0; i < n; i++) {
            s32 free_index;
            s32 k;
            target = ball_touched_mobys[i];
            if (target->in_view == 0 || target == 0 || target->state == 0xFE || target->state == 0xFD
                || target->pclass == 0 || target->pclass->kind != 5)
                continue;
            damage_record = moby_damage_record(target);
            if (damage_record != 0 && damage_record->health <= 0.0f) continue;
            free_index = -1;
            /* v->targets[k] through the byte offset k << 2, as rac2's func_PAL_L00_003C7B10 (retail forms v + (k << 2) first). */
            for (k = 0; k < 4 && ball_touched_mobys[i] != ((u8 **)((char *)vars + (k << 2)))[8]; k++) {
                if (((u8 **)((char *)vars + (k << 2)))[8] == 0) free_index = k;
            }
            if (k != 4) continue;
            if (free_index < 0) break;
            vars->targets[free_index] = ball_touched_mobys[i];
            if (lightning_bolt_spawn(vars->targets[free_index], D_L01_001DD240, zero_vector, 0, 0)) {
                shield_bolts_fired++;
                moby_play_sound(5, 0, self);
                vars->target_timers[free_timer] = (rand_int(0x14, 0x3C) * 5 + 2) / 6;
            }
            break;
        }
    }
    }
    p = v10;
    {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (timer_tick_short(&shield_arc_frames_left[i])) shield_arc_frames_left[i] = 0;
        if (shield_arc_frames_left[i] == 0) {
            vu0_v4 dir, rel;
            s32 j, life;
            f32 sign;
            life = (rand_int(3, 0x2D) * 5 + 2) / 6;
            sign = 1.0f;
            shield_arc_frames_left[i] = life;
            shield_arc_lifetimes[i] = life;
            shield_arc_alphas[i] = 0x40;
            rand_direction(&dir, shield_arc_step_length, shield_arc_step_length);
            vcopy_00341910(&shield_arc_points[i][0], &p);
            shield_arc_points[i][0].w = 0.04f;
            for (j = 1; j < 10; j++) {
                vec_sub_ab(&rel, &shield_arc_points[i][j - 1], &camera_position);
                vec_rotate_axis(&dir, &dir, &rel, rand_range(0.08726646f, 1.3089969f) * sign);
                sign = -sign;
                vec_add_ab(&shield_arc_points[i][j], &shield_arc_points[i][j - 1], &dir);
                shield_arc_points[i][j].w = 0.04f;
            }
        }
    }
    }
    draw_callback2_add(shield_draw, (char *)self);
}
/* localdecomp:end func_L01_00341910 */

/* `shield_update` as levels 13, 16, 18, 22 and 26 have it: it calls their own copy of `shield_charger_points_get`,
   `shield_charger_points_get_alt` (config/levels/split_places.tsv). */
/* localdecomp:start func_L13_0033A4A8 */
__asm__(".extern D_L01_001DD240, 4");
__asm__(".extern D_L01_001DD248, 4");
__asm__(".extern D_L01_001DD258, 4");
__asm__(".extern D_L01_001DD25C, 4");
__asm__(".extern D_L01_001DD260, 4");
__asm__(".extern D_L01_001DD278, 4");
__asm__(".extern D_L01_001DD27C, 4");
__asm__(".extern D_L01_001DD280, 4");
__asm__(".extern D_L01_001DD284, 4");
__asm__(".extern D_L01_001DD288, 4");
__asm__(".extern D_L01_001DD28C, 4");
__asm__(".extern D_L01_001DD294, 4");
__asm__(".extern D_L01_001DD298, 4");
/* this block's own copies of `shield_update`'s inline helpers: the two functions never share a
   level, so a level's generated unit holds only one of the two blocks (tools/level_tree.py) */
static __inline__ void vcopy_0033A4A8(vu0_v4 *d, vu0_v4 *v)
{
    *d = *v;
}
static __inline__ void stop_0033A4A8(u8 *self, ShieldVars *v) {
    extern void sound_stop(s32);
    if (v->sound_slot != -1) {
        struct SoundSlot *rec = sound_slots_base + (v->sound_slot << 7);
        if (rec->owner == self && rec->state != 0)
            sound_stop(v->sound_slot);
    }
    v->sound_slot = -1;
}
/* Update of the shield: it follows its owner, takes hits, and flickers out when its strength is
   used up. */
void shield_update_l13(struct Moby *self) {
    extern s32 moby_play_sound(s32, s32, void *);
    extern void shield_charger_tick(void);
    extern void shield_charger_clear(void);
    extern s32 sound_slot_active_for_moby(struct Moby *, s32);
    extern f32 shield_charger_points_get_alt(void);
    extern s32 shield_holds(f32 t);
    extern s32 timer_tick_short(void *);
    extern s32 timer_tick(void *);
    extern void moby_point_position(s32 a, s32 b, void *c);
    extern f32 rand_angle(void);
    extern void dir_from_angles(f32 *out, f32 length, f32 a, f32 b);
    extern ShieldSparkle *particle_spawn_follow_sparkle(void *, s32, s32, s32);
    extern s32 timer_tick_seconds(void *);
    extern s32 ball_damage(f32, void *, s32, void *, s32);
    extern struct DamageRecord *moby_damage_record(void *);
    extern void vec_set_length(void *out, void *in, f32 s);
    extern void damage_queue(void *, void *);
    extern void shield_zap_sparkles(vu0_q *at, s32 colour);
    extern s32 lightning_bolt_spawn(void *, s32, void *, s32, s32);
    extern void rand_direction(void *, f32, f32);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern u8 *particle_type_textures[];
    vu0_v4 tmp, v10, p;
    ShieldVars *vars;
    s32 gun_level, j, free_timer, sparkle_color;
    f32 t;
    struct Hero *hero_base;

    vars = self->pvar;
    if (game_mode_current != 0) return;
    *(vu0_q *)&self->position = hero_position;
    shield_charger_tick();
    if (game_mode_current == 0 && ((struct HeroPosition *)&hero_position)->state != 0x74) {
        if (sound_slot_active_for_moby(self, vars->sound_slot) == 0)
            vars->sound_slot = moby_play_sound(3, 4, self);
    } else if (sound_slot_active_for_moby(self, vars->sound_slot) != 0) {
        stop_0033A4A8(self, vars);
    }
    gun_level = (weapon_table_l01 + item_weapon_rows[0x16])->level;
    if (gun_level >= 4 && self->oclass == 0xA5C && shield_charger_points_get_alt() == 0.0f) {
        s32 saved_shield = shield_moby;
        shield_moby = 0;
        if (shield_charger_fire(gun_level)) {
            stop_0033A4A8(self, vars);
            moby_play_sound(2, 0, self);
            shield_moby = 0;
            moby_remove((RibbonGlowDrawView *)self);
            return;
        }
        shield_moby = saved_shield;
    }
    t = shield_charger_points_get_alt();
    if (shield_holds(t) == 0 || shield_bolts_fired == 0x28) {
        stop_0033A4A8(self, vars);
        shield_bolts_fired = 0;
        shield_charger_clear();
        moby_play_sound(2, 0, self);
        shield_moby = 0;
        moby_remove((RibbonGlowDrawView *)self);
        return;
    }
    if (t != vars->last_points) {
        struct ItemXpRecord *pd = item_xp;
        pd->unk_58 += (s32)fabs_asm(vars->last_points - t) << 5;
        vars->last_points = t;
        vars->flash_frames = (shield_flash_frames * 5 + 2) / 6;
    }
    {
        f32 ratio = (f32)vars->flash_frames / (f32)((shield_flash_frames * 5 + 2) / 6);
        /* one `colour_lerp` call per arm, as rac2's ctx->colour = FastTweenColor(...) in each arm; cross-jumping
           merges them into retail's single call. */
        if (gun_level >= 4) {
            vars->color = colour_lerp(0xA06565, 0x3030A0, ratio);
        } else if (gun_level == 3) {
            vars->color = colour_lerp(0x905020, 0x2040A0, ratio);
        } else if (gun_level == 2) {
            vars->color = colour_lerp(0x205020, 0x3030A0, ratio);
        } else if (gun_level == 1) {
            vars->color = colour_lerp(0x204090, 0xA04020, ratio);
        } else {
            vars->color = colour_lerp(0x202090, 0xA02020, ratio);
        }
    }
    timer_tick_short(&vars->flash_frames);
    sparkle_color = 0x4080FF;
    {
        hero_base = &hero;
        vec_scale(&tmp, &hero_base->body_moby->matrix[2], 0.75f);
        vec_add_ab(&self->position, &hero_base->pos, &tmp);
        moby_point_position((s32)hero_base->body_moby, 10, &v10);
    }
    if (gun_level >= 2) sparkle_color = 0xFF8040;
    for (j = 0; j < 8; j++) {
        if (shield_sparkle_particles[j] == 0) {
            s32 life;
            ShieldSparkle *o;
            life = (rand_int(shield_sparkle_life_min, shield_sparkle_life_max) * 5 + 2) / 6;
            dir_from_angles((f32 *)&p, shield_trail_radius, rand_angle(), rand_angle());
            vec_add_ab(&p, &p, &v10);
            o = (ShieldSparkle *)(shield_sparkle_particles[j] = (s32)particle_spawn_follow_sparkle(&p, life, 2, 1));
            if (o) {
                ShieldSparkleFollow *hit_pos = &o->hit_pos;
                hit_pos->off[0] = o->pos[0] - self->position.x;
                hit_pos->off[1] = o->pos[1] - self->position.y;
                hit_pos->off[2] = o->pos[2] - self->position.z;
                hit_pos->unk_04 = self;
                o->unk_04 = shield_sparkle_alpha_bits | sparkle_color;
                o->unk_0C = shield_sparkle_size * 210000.0f;
                o->unk_02 = particle_type_textures[shield_sparkle_texture_type][1];
                shield_sparkle_timers[j] = life;
            }
            o = particle_spawn_follow_sparkle(&p, life, 2, 1);
            if (o) {
                ShieldSparkleFollow *hit_pos = &o->hit_pos;
                hit_pos->off[0] = o->pos[0] - self->position.x;
                hit_pos->off[1] = o->pos[1] - self->position.y;
                hit_pos->off[2] = o->pos[2] - self->position.z;
                hit_pos->unk_04 = self;
                o->unk_04 = 0x307F7F7F;
                o->unk_0C = shield_sparkle_size * 210000.0f * 0.3f;
                o->unk_02 = particle_type_textures[shield_sparkle_texture_type][1];
            }
        } else if (timer_tick(&shield_sparkle_timers[j])) {
            shield_sparkle_particles[j] = 0;
        }
    }
    timer_tick(&vars->bolt_cooldown);
    free_timer = 0;
    {
        s32 i;
        for (i = 0; i < 4; i++) {
            if (timer_tick_short(&vars->target_timers[i])) {
                vars->targets[i] = 0;
                free_timer = i;
            }
        }
    }
    if (timer_tick_seconds(&vars->zap_cooldown) && gun_level < 4) {
        ShieldZapHit dmg;
        vu0_v4 tmp2, hit_pos;
        s32 i, n;
        struct Moby *target;
        struct DamageRecord *damage_record;
        struct Hero *cam = &hero;
        n = ball_damage(shield_shell_scale * 0.3f, &self->position, 1, cam->body_moby, 0);
        if (n) {
            dmg.flags = 0x10000;
            dmg.one = 1;
            dmg.dir.w = 5627.9248f;
            dmg.kind = 3;
            dmg.damage = ((ShieldWeaponDamageRow *)(weapon_table_l01 + item_weapon_rows[0x16]))->damage;
            dmg.sub = 2;
            dmg.oclass = self->oclass;
            dmg.source = self;
            for (i = 0; i < n; i++) {
                target = ball_touched_mobys[i];
                if (target->in_view == 0 || target == 0 || target->state == 0xFE || target->state == 0xFD
                    || target->pclass == 0 || target->pclass->kind != 5)
                    continue;
                damage_record = moby_damage_record(target);
                if (damage_record != 0) {
                    if (damage_record->health <= 0.0f) continue;
                    vec_scale(&tmp2, &self->matrix[2], damage_record->aim_height);
                    vec_add_ab(&p, &target->position, &tmp2);
                } else {
                    p = target->position;
                }
                vec_sub_ab(&dmg, &p, &self->position);
                vec_set_length(&dmg, &dmg, 1.0f);
                damage_queue(target, &dmg);
                vec_scale(&tmp2, &dmg, shield_shell_scale * 0.3f);
                vec_add_ba(&hit_pos, &self->position, &tmp2);
                shield_zap_sparkles((vu0_q *)&hit_pos, vars->color);
                vars->zap_cooldown = 0.5f;
            }
        }
    }
    if (game_mode_current == 0 && gun_level >= 4 && vars->bolt_cooldown == 0) {
      hero_base = &hero;
      if (hero_base->no_firing == 0 && hero_base->item_slots[0].ticks >= 0x13) {
        s32 i, n;
        struct Moby *target;
        struct DamageRecord *damage_record;
        n = ball_damage(shield_bolt_range, &self->position, 1, hero_base->body_moby, 0);
        if (n)
        for (i = 0; i < n; i++) {
            s32 free_index;
            s32 k;
            target = ball_touched_mobys[i];
            if (target->in_view == 0 || target == 0 || target->state == 0xFE || target->state == 0xFD
                || target->pclass == 0 || target->pclass->kind != 5)
                continue;
            damage_record = moby_damage_record(target);
            if (damage_record != 0 && damage_record->health <= 0.0f) continue;
            free_index = -1;
            /* v->targets[k] through the byte offset k << 2, as rac2's func_PAL_L00_003C7B10 (retail forms v + (k << 2) first). */
            for (k = 0; k < 4 && ball_touched_mobys[i] != ((u8 **)((char *)vars + (k << 2)))[8]; k++) {
                if (((u8 **)((char *)vars + (k << 2)))[8] == 0) free_index = k;
            }
            if (k != 4) continue;
            if (free_index < 0) break;
            vars->targets[free_index] = ball_touched_mobys[i];
            if (lightning_bolt_spawn(vars->targets[free_index], D_L01_001DD240, zero_vector, 0, 0)) {
                shield_bolts_fired++;
                moby_play_sound(5, 0, self);
                vars->target_timers[free_timer] = (rand_int(0x14, 0x3C) * 5 + 2) / 6;
            }
            break;
        }
    }
    }
    p = v10;
    {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (timer_tick_short(&shield_arc_frames_left[i])) shield_arc_frames_left[i] = 0;
        if (shield_arc_frames_left[i] == 0) {
            vu0_v4 dir, rel;
            s32 j, life;
            f32 sign;
            life = (rand_int(3, 0x2D) * 5 + 2) / 6;
            sign = 1.0f;
            shield_arc_frames_left[i] = life;
            shield_arc_lifetimes[i] = life;
            shield_arc_alphas[i] = 0x40;
            rand_direction(&dir, shield_arc_step_length, shield_arc_step_length);
            vcopy_0033A4A8(&shield_arc_points[i][0], &p);
            shield_arc_points[i][0].w = 0.04f;
            for (j = 1; j < 10; j++) {
                vec_sub_ab(&rel, &shield_arc_points[i][j - 1], &camera_position);
                vec_rotate_axis(&dir, &dir, &rel, rand_range(0.08726646f, 1.3089969f) * sign);
                sign = -sign;
                vec_add_ab(&shield_arc_points[i][j], &shield_arc_points[i][j - 1], &dir);
                shield_arc_points[i][j].w = 0.04f;
            }
        }
    }
    }
    draw_callback2_add(shield_draw, (char *)self);
}
/* localdecomp:end func_L13_0033A4A8 */


/* localdecomp:start func_L01_003424B0 */


extern u8 shield_charger_weapon_row[];
extern f32 shield_charger_points_get_003424B0(void);
extern s32 shield_holds(f32 t);
extern void moby_point_position(s32 a, s32 b, void *c);
extern void shield_arcs_draw(struct Moby *self);
extern void shield_shell_draw(struct Moby *self);
extern void shield_trails_draw(struct Moby *self);
extern void vec_scale(void *out, void *in, f32 s);
extern void vec3_cross(void *out, void *a, void *b);
extern void vec_set_length(void *out, void *in, f32 s);
extern void fx_ring_fan(void *v, s32 a, s32 b, s32 c, s32 d, f32 e);

/* Draw callback of the shield: draws its arcs, shell and trails, and from level 2 a scrolling
   ring fan around it. */
void shield_draw(struct Moby *self) {
    ShieldMatrixRow matrix[4];
    ShieldMatrixRow down;
    struct ShieldVars *vars;
    struct Hero *hero_base;
    f32 scroll;

    if (game_mode_current != 0) {
        return;
    }
    vars = self->pvar;
    if (shield_holds(shield_charger_points_get_003424B0()) == 0) {
        return;
    }
    if (shield_bolts_fired == 40) {
        return;
    }
    hero_base = &hero;
    moby_point_position((s32)hero_base->body_moby, 10, &vars->center);
    shield_arcs_draw(self);
    shield_shell_draw(self);
    shield_trails_draw(self);
    if ((shield_charger_weapon_row[0] + weapon_table_l01)->level < 2) {
        return;
    }
    scroll = vars->scroll + 0.1f;
    vars->scroll = scroll;
    if (7.0f <= scroll) {
        vars->scroll = scroll - 7.0f;
    }
    matrix[3].q = *(vu0_q *)&vars->center;
    matrix[3].f[3] = 1.0f;
    matrix[0].q = *(vu0_q *)&hero_base->body_moby->matrix[0];
    vec_scale(&down, &hero_base->down, -1.0f);
    vec3_cross(&matrix[1], &matrix[0], &down);
    vec_set_length(&matrix[1], &matrix[1], 1.0f);
    vec3_cross(&matrix[2], &matrix[1], &matrix[0]);
    fx_ring_fan(matrix, 23, vars->color | 0x1F000000, 10, 1, vars->scroll);
}
/* localdecomp:end func_L01_003424B0 */
