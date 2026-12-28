#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/levels/single/d_l03_001dfa80.h"
#include "pvars/starship_phoenix.h"
#include "structs/starship_phoenix_records.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L03_00395808 */
#include "vu0.h"
extern u8 *moby_array;
__asm__(".extern D_L03_001DF99C, 16");
extern u8 sound_slots_base[];
extern s16 D_001A4DBC[];
extern u8 coll_hit_point_starship_phoenix[];
extern s32 *map_path_table[];
__asm__(".extern D_L03_0021D8C0, 16");
extern void beam_emitter_init(struct Moby *);
extern void beam_draw_strands(struct Moby *);
extern void beam_draw_arc(void *);
extern void beam_hit_sparks(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_add(f32, f32);
extern s32 coll_line_damage(void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void draw_callback2_add(void *, void *);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern void spline_sample_map_path(s32, s32, void *, void *, s32, f32);
extern void vec_scale(void *, void *, f32);

/* Update of a moving beam emitter: aims at its target moby and fires or draws its beam, then
   moves itself along a spline or towards a cuboid, either looping or easing back and forth. */
void beam_emitter_update(void *moby_arg) {
    struct Moby *moby = moby_arg;
    BeamEmitterVars *pvars = moby->pvar;
    vu0_v4 offset;
    int linked;
    f32 progress;
    beam_emitter_init(moby);
    if (moby->state != 1) return;
    if (pvars->moby_index != -1) {
        struct Moby *target;
        int idx = pvars->sound;
        struct SoundSlot *e;
        if (idx == -1 || (e = (struct SoundSlot *)(sound_slots_base + (idx << 7)), e->owner != moby) || e->state == 0) {
            pvars->sound = moby_play_sound(0, 4, moby);
        }
        target = moby_array + (pvars->moby_index << 8);
        if (target != 0) {
            vec_sub_ba(&offset, &target->position, &moby->position);
            moby->rotation.z = fast_atan2(target->position.x - moby->position.x, target->position.y - moby->position.y);
            moby->rotation.y = -fast_atan2(vec_distance_xy(&moby->position, &target->position), target->position.z - moby->position.z);
            if (pvars->unk_63 == 0) {
                if (pvars->unk_62 != 0) {
                    pvars->angle = angle_add(pvars->angle, pvars->unk_34 * 0.017453292f * 0.020000001f);
                    pvars->unk_58 = pvars->unk_58 + 0.11f;
                    if (pvars->unk_58 >= 1.0f) pvars->unk_58 = pvars->unk_58 - 1.0f;
                    if (coll_line_damage(moby, &moby->position, &target->position, 1, pvars->damage, 1.0f, 0, 1, 0) != 0 && D_001A4DBC[0] == 0) {
                        beam_hit_sparks(coll_hit_point_starship_phoenix);
                    }
                    draw_callback2_add(beam_draw_strands, moby);
                }
            } else if (pvars->unk_63 == 1) {
                pvars->unk_58 = pvars->unk_58 + 0.1f;
                if (pvars->unk_58 >= 1.0f) pvars->unk_58 = pvars->unk_58 - 1.0f;
                if (pvars->unk_62 != 0) draw_callback2_add(beam_draw_arc, moby);
            }
        }
    }
    linked = 0;
    if (pvars->moby_index2 != -1) {
        struct Moby *m = (struct Moby *)(moby_array + (pvars->moby_index2 << 8));
        if (m != 0 && m->oclass == 0x18C0) {
            linked = 1;
            pvars->unk_48 = (*(BeamEmitterLinkVars **)&m->pvar)->unk_48 + pvars->unk_28;
        }
    }
    if (linked == 0) pvars->unk_48 = pvars->unk_48 + pvars->unk_4C * 1.2f;
    if (pvars->unk_60 != 0) {
        if (pvars->unk_48 > 1.0f) pvars->unk_48 = pvars->unk_48 - 1.0f;
        progress = pvars->unk_48;
    } else {
        if (pvars->unk_48 > 2.0f) pvars->unk_48 = pvars->unk_48 - 2.0f;
        progress = (1.0f - fast_cos(angle_wrap_front(pvars->unk_48 * 3.1415927f))) * 0.5f;
    }
    if (pvars->map_path_index != -1) {
        if (pvars->unk_64 != 0) progress = 1.0f - progress;
        spline_sample_map_path(pvars->map_path_index, pvars->unk_60, &moby->position, &moby->rotation.x, 1, progress * (f32)*map_path_table[pvars->map_path_index]);
    } else if (pvars->unk_2C != -1) {
        vec_scale(&offset, &pvars->unk_10, progress);
        vec_add_ab(&moby->position, &pvars->unk_00, &offset);
    }
}
/* localdecomp:end func_L03_00395808 */

/* localdecomp:start func_L03_00395BF0 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ vu0_v4 start_position;
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 pad20[0xC];
    /* 0x2C */ s32 cuboid_index;
    /* 0x30 */ u8 pad30[8];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ u8 pad3C[4];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ u8 pad48[4];
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ u8 pad54[4];
    /* 0x58 */ s32 unk_58;
} P_00395BF0;
extern struct Cuboids *cuboids;
extern void moby_set_state(void *, s32, s32);
/* On the first frame stores the start position, the offset to the end cuboid, the twist per
   segment and the movement speed. */
void beam_emitter_init(struct Moby *moby_arg) {
    struct Moby *moby = moby_arg;
    P_00395BF0 *pvars;
    if (moby_arg->state == 0) {
        pvars = (P_00395BF0 *)moby->pvar;
        pvars->unk_58 = 0;
        pvars->start_position = moby->position;
        if (pvars->cuboid_index != -1) {
            vec_sub_ba(&pvars->unk_10, cuboids[pvars->cuboid_index].unk_00 + 0x30, &moby->position);
        }
        pvars->unk_44 = pvars->unk_38 / (f32)pvars->unk_40 * DEG_TO_RAD(1.0f);
        pvars->unk_4C = 1.0f / (f32)pvars->unk_50;
        moby_set_state(moby_arg, 1, -1);
    }
}
/* localdecomp:end func_L03_00395BF0 */

/* localdecomp:start func_L03_00395CA8 */
extern void beam_draw_core(void *, f32);
extern void beam_draw_twisted_strand(void *, f32);
/* Draws the beam: a straight core and pvars+0x3C twisted strands spaced evenly around it. */
void beam_draw_strands(struct Moby *moby) {
    struct BeamDrawStrandsVars *pvars;
    s32 i;
    f32 angle;
    f32 angle_step;
    pvars = moby->pvar;
    i = 0;
    beam_draw_core(moby, 0.15f);
    angle_step = 6.2831855f / (f32)pvars->unk_3C;
    angle = pvars->angle;
    for (; i < pvars->unk_3C; i++) {
        beam_draw_twisted_strand(moby, angle);
        angle = angle_add(angle, angle_step);
    }
}
/* localdecomp:end func_L03_00395CA8 */

/* localdecomp:start func_L03_00395D60 */
/* localdecomp:start func_L03_00395D60 */
#include "vu0.h"
typedef struct {
    vu0_v4 v[4];
    s32 color[4];
    f32 uv[4][2];
    long unk_70, tex0, unk_80, unk_88;
} BeamEmitterQuad;
typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ s32 moby_index;
    /* 0x24 */ u8 pad24[0x40 - 0x24];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ f32 angle;
} S_00395D60;
__asm__(".extern D_L03_001DF99C, 16");
extern u8 D_L03_001E2840[];
extern f32 rand_range(f32, f32);
extern f32 fast_sin(f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern long fx_tex0(s32);
extern void fx_quad_draw(void *, s32, s32);

/* Draws one twisted strand from the moby to its target as a chain of textured quads, starting at
   the given angle: a white layer and a wider green one. */
void beam_draw_twisted_strand(void *moby_arg, f32 angle) {
    struct Moby *moby = moby_arg;
    S_00395D60 *pvars = moby->pvar;
    struct Moby *target = (struct Moby *)(moby_array + (pvars->moby_index << 8));
    if (target != 0) {
        f32 ang = angle;
        vu0_v4 edges[4];
        vu0_v4 to_target;
        vu0_v4 point;
        vu0_v4 twist;
        vu0_v4 side;
        vu0_v4 wobble;
        BeamEmitterQuad quad;
        f32 t_step = 1.0f / (f32)pvars->unk_40;
        f32 t = 0.0f;
        f32 scroll = rand_range(0.0f, 1.0f);
        f32 glow_scroll = rand_range(0.0f, 1.0f);
        int i;
        vec_sub_ab(&to_target, &target->position, &moby->position);
        for (i = 0; i <= pvars->unk_40; i++) {
            int k;
            if (t == 0.0f) {
                point = moby->position;
            } else if (t == 1.0f) {
                point = target->position;
            } else {
                vec_scale(&point, &to_target, t);
                vec_add_ba(&point, &moby->position, &point);
            }
            {
                f32 sy = fast_cos(ang);
                f32 cz = fast_sin(ang);
                *(vu0_q *)&twist = 0;
                twist.y = sy * 0.3f;
                twist.z = cz * 0.3f;
            }
            vec_rotate_by_matrix(&twist, &twist, moby->matrix);
            vec3_cross(&side, &to_target, D_L03_001E2840);
            vec_set_length(&side, &side, 0.1f);
            vec_add_ab(&point, &point, &twist);
            vec_add_ba(&edges[0], &point, &side);
            vec_sub_ab(&edges[1], &point, &side);
            vec_set_length(&wobble, &side, rand_range(-0.1f, 0.1f));
            vec_add_ba(&edges[0], &edges[0], &wobble);
            vec_add_ab(&edges[1], &edges[1], &wobble);
            if (i != 0) {
                f32 u;
                quad.tex0 = fx_tex0(0x17);
                quad.unk_80 = 0xFF9000000260L;
                quad.unk_88 = 0x8000000048L;
                quad.v[0] = edges[2];
                quad.v[1] = edges[3];
                quad.v[2] = edges[0];
                quad.v[3] = edges[1];
                quad.unk_70 = 0;
                quad.color[3] = 0x7FFFFFFF;
                quad.color[2] = 0x7FFFFFFF;
                quad.color[1] = 0x7FFFFFFF;
                quad.color[0] = 0x7FFFFFFF;
                quad.uv[0][0] = scroll;
                quad.uv[1][0] = scroll;
                quad.uv[0][1] = 0.0f;
                quad.uv[1][1] = 1.0f;
                quad.uv[2][0] = scroll + 1.0f;
                quad.uv[3][0] = scroll + 1.0f;
                quad.uv[2][1] = 0.0f;
                quad.uv[3][1] = 1.0f;
                fx_quad_draw(&quad, 0, 0);
                vec_scale(&side, &side, 4.0f);
                vec_add_ba(&quad.v[0], &quad.v[0], &side);
                vec_sub_ba(&quad.v[1], &quad.v[1], &side);
                vec_add_ab(&quad.v[2], &quad.v[2], &side);
                vec_sub_ab(&quad.v[3], &quad.v[3], &side);
                u = glow_scroll + 0.3f;
                quad.uv[1][0] = glow_scroll;
                quad.uv[0][0] = glow_scroll;
                quad.color[3] = 0x4010FF10;
                quad.color[2] = 0x4010FF10;
                quad.color[1] = 0x4010FF10;
                quad.color[0] = 0x4010FF10;
                quad.uv[2][0] = u;
                quad.uv[3][0] = u;
                glow_scroll = u;
                if (u >= 1.0f) glow_scroll = u - 1.0f;
                fx_quad_draw(&quad, 0, 0);
            }
            ang = angle_add(ang, pvars->angle);
            t += t_step;
            for (k = 2; k < 4; k++) edges[k] = edges[k - 2];
        }
    }
}
/* localdecomp:end func_L03_00395D60 */
/* localdecomp:end func_L03_00395D60 */

/* localdecomp:start func_L03_00396190 */
typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ s32 moby_index;
    /* 0x24 */ u8 pad24[0x58 - 0x24];
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ u8 pad5C[0x61 - 0x5C];
    /* 0x61 */ u8 unk_61;
} S_00396190;
__asm__(".extern D_L03_001DF99C, 16");
extern f32 D_001DE2E0_sda;
__asm__(".extern D_001DE2E0_sda, 4");

/* Draws a straight scrolling beam quad of half-width r from the moby to its target. */
void beam_draw_core(void *moby_arg, f32 half_width) {
    struct Moby *moby = moby_arg;
    S_00396190 *pvars = moby->pvar;
    u8 *target = moby_array + (pvars->moby_index << 8);
    vu0_v4 to_target;
    vu0_v4 side;
    BeamEmitterQuad quad;
    vu0_q c;
    if (target != 0) {
        vec_sub_ba(&to_target, target + 0x10, &moby->position);
        vec3_cross(&side, &to_target, D_L03_001E2840);
        vec_set_length(&side, &side, half_width);
        quad.tex0 = fx_tex0(pvars->unk_61 + 0x64);
        quad.unk_80 = 0xFF9000000260L;
        quad.unk_88 = 0x6000000062L;
        quad.unk_70 = 0;
        quad.color[3] = 0x60408040;
        quad.color[2] = 0x60408040;
        quad.color[1] = 0x60408040;
        quad.color[0] = 0x60408040;
        __asm__("lqc2 %0, %1" : "=j"(c) : "m"(moby->position));
        vec_add_ab(&quad.v[0], &moby->position, &side);
        {
            vu0_q qd, qr;
            __asm__("lqc2 %0, %1" : "=j"(qd) : "m"(side));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(c), "j"(qd));
            __asm__("sqc2 %1, %0" : "=m"(quad.v[1]) : "j"(qr));
        }
        vec_add_ba(&quad.v[2], target + 0x10, &side);
        vec_sub_ab(&quad.v[3], target + 0x10, &side);
        quad.uv[0][0] = -D_001DE2E0_sda + pvars->unk_58;
        quad.uv[0][1] = 0.0f;
        quad.uv[1][0] = -D_001DE2E0_sda + pvars->unk_58;
        quad.uv[1][1] = 1.0f;
        quad.uv[2][0] = pvars->unk_58 + D_001DE2E0_sda;
        quad.uv[2][1] = 0.0f;
        quad.uv[3][0] = pvars->unk_58 + D_001DE2E0_sda;
        quad.uv[3][1] = 1.0f;
        fx_quad_draw(&quad, 0, 0);
    }
}
/* localdecomp:end func_L03_00396190 */

/* localdecomp:start func_L03_00396320 */
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
__asm__(".extern D_L03_001D66B0, 16");
extern u8 zero_vector;
extern struct PhoenixParticleTextures phoenix_particle_textures;
static __inline__ f32 size_00396320(f32 x)
{
    return x * 210000.0f;
}
/* Spawns the particles where the beam hits: two flashes and twenty pairs of sparks. */
void beam_hit_sparks(void *position) {
    f32 velocity[4];
    f32 t;
    s32 frame = 0;
    s32 i;
    struct Particle *particle;
    particle = particle_spawn_flame(position, &zero_vector, 15, 0xFFFFFF, 1, 127, 127, size_00396320(4.0f), size_00396320(2.0f), 0.0f, 0);
    if (particle) {
        particle->texture = *phoenix_particle_textures.sounds;
        frame = particle->spin + 0x20;
    }
    particle = particle_spawn_flame(position, &zero_vector, 15, 0x40FF40, 1, 64, 32, size_00396320(6.0f), size_00396320(6.0f), 0.0f, 0);
    if (particle) {
        particle->texture = *phoenix_particle_textures.sounds;
        particle->spin = frame;
    }
    for (i = 0; i < 20; i++) {
        s32 n;
        f32 a, b, u;
        u = (rand_range(-1.0f, 1.0f) + 4.0f) * 0.020000001f;
        a = rand_angle();
        b = rand_angle();
        dir_from_angles(velocity, u, a, b);
        n = rand_int(-10, 10) + 30;
        t = rand_range(-0.4f, 0.4f) + 0.8f;
        particle = particle_spawn_flame(position, velocity, n, 0x40FF40, rand_below(2) ? -1 : 1, 64, 32, size_00396320(t), size_00396320(t), 0.00392f, 0);
        if (particle) {
            particle->texture = *phoenix_particle_textures.sounds;
            frame = particle->spin + 0x20;
        }
        particle = particle_spawn_flame(position, velocity, n, 0xF7F7F7, rand_below(2) ? -1 : 1, 48, 48, size_00396320(t * 0.6f), size_00396320(t * 0.6f), 0.00392f, 0);
        if (particle) {
            particle->texture = *phoenix_particle_textures.sounds;
            particle->spin = frame;
        }
    }
}
/* localdecomp:end func_L03_00396320 */

/* localdecomp:start func_L03_003965E8 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ s32 moby_index;
    /* 0x24 */ u8 pad24[0x58 - 0x24];
    /* 0x58 */ f32 count;
} S_003965E8;
__asm__(".extern D_L03_001DF99C, 16");
extern void vec_jitter(f32 *v, f32 r);
extern void fx_loop_strip(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32);

/* Draws the other beam style: a jagged eight-point strip from the moby to its target. */
void beam_draw_arc(void *moby_arg) {
    struct Moby *moby = moby_arg;
    S_003965E8 *pvars = moby->pvar;
    vu0_v4 point;
    vu0_v4 step;
    f32 points[24][4];
    int i;
    vec_sub_ba(&step, moby_array + (pvars->moby_index << 8) + 0x10, &moby->position);
    vec_scale(&step, &step, 0.14285715f);
    point = moby->position;
    for (i = 0; i < 8; i++) {
        *(vu0_v4 *)points[i] = point;
        if (i != 0 && i != 7) {
            vec_jitter(points[i], 0.5f);
        }
        points[i][3] = 0.15f;
        vec_add_ab(&point, &point, &step);
    }
    fx_loop_strip(points, 0.15f, 8.0f, pvars->count, 0x17, 0x17, 9, -1, 0x60600000, 0);
}
/* localdecomp:end func_L03_003965E8 */
