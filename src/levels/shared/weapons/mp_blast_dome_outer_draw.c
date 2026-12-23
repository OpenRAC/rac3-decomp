#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "names/variants/levels/shared/weapons/mp_blast_dome_outer_draw.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t v0, v1, v2;
    u128_t matrix[3];
} Local_51FC18;

typedef struct __attribute__((packed)) { s32 values[2]; } Pair;

/* declared by functions of L39_0051F740.c, which this file was cut from */
extern void gravity_up_at_mp(void *, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void mp_blast_dome_outer_draw(char *);
extern void mp_blast_dome_inner_draw(char *);

/* localdecomp:start func_L39_005203E0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } V_005203E0 __attribute__((aligned(16)));
typedef struct {
    V_005203E0 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long x70, x78, x80, x88;
} BlastDomeQuad;
extern s32 blast_dome_alpha_a;
extern s32 blast_dome_alpha_b;
extern s32 blast_dome_alpha_c;
extern s32 blast_dome_alpha_d;
extern s32 blast_dome_alpha_fix;
extern s32 blast_dome_texture_id;
extern s32 blast_dome_color;
extern f32 blast_dome_vertex_scale;
__asm__(".extern D_L39_0024A978, 4");
__asm__(".extern D_L39_0024A97C, 4");
__asm__(".extern D_L39_0024A980, 4");
__asm__(".extern D_L39_0024A984, 4");
__asm__(".extern D_L39_0024A988, 4");
__asm__(".extern D_L39_0024A98C, 4");
__asm__(".extern D_L39_0024A990, 4");
__asm__(".extern D_L39_0024A994, 4");
extern s16 blast_dome_face_indices[][4][2];
extern V_005203E0 blast_dome_vertices_005203E0[];
extern f32 blast_dome_uvs[][2];
extern unsigned long texture_tex0_get(int);
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void fx_quad_draw(void *, void *, s32);
extern void gravity_up_at_mp(void *, void *, s32);

/* Draws the outer shock dome of an explosion: 64 textured quads, scaled to twice the pvars
   radius, faded by the pvars alpha and aligned to the moby and the local up direction. */
void mp_blast_dome_outer_draw(char *moby)
{
    BlastDomeQuad quad;
    V_005203E0 scale[3];
    V_005203E0 lift;
    char *pvars = *(char **)(moby + 0x68);
    s32 i;
    s32 j;
    s32 color;
    s32 k;

    quad.x78 = texture_tex0_get(blast_dome_texture_id);
    quad.x88 = blast_dome_alpha_a | ((long)blast_dome_alpha_b << 2) | ((long)blast_dome_alpha_c << 4)
          | ((long)blast_dome_alpha_d << 6) | ((long)blast_dome_alpha_fix << 32);
    quad.x80 = 0xFF9000000260L;
    quad.x70 = 0;
    qzero(&scale[0]);
    qzero(&scale[1]);
    qzero(&scale[2]);
    scale[0].x = *(f32 *)(pvars + 0x10) * 2.0f;
    scale[1].y = *(f32 *)(pvars + 0x10) * 2.0f;
    scale[2].z = *(f32 *)(pvars + 0x10) * 0.25f;
    color = blast_dome_color + (*(s32 *)(pvars + 0x24) << 24);
    quad.c4C = color;
    quad.c48 = color;
    quad.c44 = color;
    quad.c40 = color;
    gravity_up_at_mp(moby + 0x10, &lift, 1);
    vec_scale(&lift, &lift, 0.25f);
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 4; j++) {
            k = blast_dome_face_indices[i][j][1];
            vec_scale(&quad.m[j], &blast_dome_vertices_005203E0[blast_dome_face_indices[i][j][0]], blast_dome_vertex_scale);
            quad.uv[j][0] = blast_dome_uvs[k][0];
            quad.uv[j][1] = blast_dome_uvs[k][1];
            vec_rotate_by_matrix(&quad.m[j], &quad.m[j], scale);
            vec_rotate_by_matrix(&quad.m[j], &quad.m[j], moby + 0xC0);
            vec_add_ab(&quad.m[j], &quad.m[j], moby + 0x10);
            vec_add_ab(&quad.m[j], &quad.m[j], &lift);
        }
        fx_quad_draw(&quad, 0, 0);
    }
}
/* localdecomp:end func_L39_005203E0 */

/* localdecomp:start func_L39_00520630 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } V_00520630 __attribute__((aligned(16)));
typedef struct {
    V_00520630 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long x70, x78, x80, x88;
} S_00520630;
extern s32 blast_dome_alpha_a;
extern s32 blast_dome_alpha_b;
extern s32 blast_dome_alpha_c;
extern s32 blast_dome_alpha_d;
extern s32 blast_dome_alpha_fix;
extern s32 blast_dome_texture_id;
extern s32 blast_dome_color;
extern f32 blast_dome_vertex_scale;
__asm__(".extern D_L39_0024A978, 4");
__asm__(".extern D_L39_0024A97C, 4");
__asm__(".extern D_L39_0024A980, 4");
__asm__(".extern D_L39_0024A984, 4");
__asm__(".extern D_L39_0024A988, 4");
__asm__(".extern D_L39_0024A98C, 4");
__asm__(".extern D_L39_0024A990, 4");
__asm__(".extern D_L39_0024A994, 4");
extern s16 blast_dome_face_indices[][4][2];
extern V_00520630 blast_dome_vertices[];
extern f32 blast_dome_uvs[][2];
extern unsigned long texture_tex0_get(int);
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void fx_quad_draw(void *, void *, s32);
extern void gravity_up_at_mp(void *, void *, s32);

/* Draws the inner shock dome: like `mp_blast_dome_outer_draw`, at half that width and a quarter of that
   height ratio. */
void mp_blast_dome_inner_draw(char *moby)
{
    S_00520630 quad;
    V_00520630 scale[3];
    V_00520630 lift;
    char *pvars = *(char **)(moby + 0x68);
    s32 i;
    s32 j;
    s32 color;
    s32 k;

    quad.x78 = texture_tex0_get(blast_dome_texture_id);
    quad.x88 = blast_dome_alpha_a | ((long)blast_dome_alpha_b << 2) | ((long)blast_dome_alpha_c << 4)
          | ((long)blast_dome_alpha_d << 6) | ((long)blast_dome_alpha_fix << 32);
    quad.x80 = 0xFF9000000260L;
    quad.x70 = 0;
    qzero(&scale[0]);
    qzero(&scale[1]);
    qzero(&scale[2]);
    scale[0].x = *(f32 *)(pvars + 0x10);
    scale[1].y = *(f32 *)(pvars + 0x10);
    scale[2].z = *(f32 *)(pvars + 0x10) * 0.125f;
    color = blast_dome_color + (*(s32 *)(pvars + 0x24) << 24);
    quad.c4C = color;
    quad.c48 = color;
    quad.c44 = color;
    quad.c40 = color;
    gravity_up_at_mp(moby + 0x10, &lift, 1);
    vec_scale(&lift, &lift, 0.25f);
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 4; j++) {
            k = blast_dome_face_indices[i][j][1];
            vec_scale(&quad.m[j], &blast_dome_vertices[blast_dome_face_indices[i][j][0]], blast_dome_vertex_scale);
            quad.uv[j][0] = blast_dome_uvs[k][0];
            quad.uv[j][1] = blast_dome_uvs[k][1];
            vec_rotate_by_matrix(&quad.m[j], &quad.m[j], scale);
            vec_rotate_by_matrix(&quad.m[j], &quad.m[j], moby + 0xC0);
            vec_add_ab(&quad.m[j], &quad.m[j], moby + 0x10);
            vec_add_ab(&quad.m[j], &quad.m[j], &lift);
        }
        fx_quad_draw(&quad, 0, 0);
    }
}
/* localdecomp:end func_L39_00520630 */

/* localdecomp:start func_L39_00520870 */
#include "vu0.h"

typedef struct {
    u8 p0[0x18];
    u8 *hit;
    s32 n1C;
    vu0_v4 pos;
    u8 p30[0x10];
    vu0_v4 nrm;
} CorkscrewCollResult;

typedef struct {
    vu0_v4 dir;
    void *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 oclass;
    f32 f1C;
    s32 w20;
    u8 p24[4];
    s32 w28;
} CorkscrewDamageRecord;

extern CorkscrewCollResult coll_result;

extern f32 fast_atan2(f32, f32);
extern f32 angle_spring_step(f32, f32, f32 *, f32, f32, f32);
extern f32 vec_length_xy(void *);
extern f32 vec_length(void *);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 rand_range_mp(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int_mp(s32, s32);
extern void *func_L39_005C5FC8(void *, void *, s32, s32, s32, s32, s32, s32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void matrix_from_angles(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void set_vector_length_xy(void *, void *, f32);
extern void vec_reflect(void *, void *, void *);
extern void spawn_explosion_effects_mp(void *, void *, void *, f32, f32, s32, s32, s32, f32, f32, f32, f32, s32, f32, s32, s32, s32, s32, s32);
extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern s32 mp_rand(void);

/* Update of a homing projectile: steers its yaw and pitch towards the target point, flies with a
   random wobble and a smoke trail, and slides closer along its path when blocked. It explodes on
   a moby or surface and is removed when its time runs out or it leaves the world. Port of
   `corkscrew_shot_l18_update` (src/levels/shared/L18_00320C30.c), the same code in level 18. */
void corkscrew_shot_update_mp(u8 *moby) {
    u8 *pvars;
    vu0_v4 prev_pos;
    vu0_v4 bounce;
    vu0_v4 tmp;
    vu0_v4 forward;
    vu0_v4 to_target;
    s32 blocked;
    f32 dist;

    if (moby == 0) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    if (pvars == 0) {
        return;
    }
    bounce = (vu0_v4){0};
    bounce.z = 0.16000001f;
    *(f32 *)(moby + 0x2C) += (*(f32 *)(*(u8 **)(moby + 0x24) + 0x24) - *(f32 *)(moby + 0x2C)) * 0.060000002f;
    *(f32 *)(pvars + 0x38) += (1.2f - *(f32 *)(pvars + 0x38)) * 0.120000005f * 1.44f;
    vec_sub_ab(&to_target, pvars + 0x10, moby + 0x10);
    if (*(s32 *)(pvars + 0x34) < 0xCC) {
        f32 len;

        *(f32 *)(moby + 0xF8) = angle_spring_step(*(f32 *)(moby + 0xF8), fast_atan2(to_target.x, to_target.y), (f32 *)(pvars + 0x3C),
                                               0.037699115f, 0.0f, 0.0f);
        len = vec_length_xy(&to_target);
        *(f32 *)(moby + 0xF4) = angle_spring_step(*(f32 *)(moby + 0xF4), -fast_atan2(len, to_target.z), (f32 *)(pvars + 0x40),
                                               0.037699115f, 0.0f, 0.0f);
        vec_sub_ab(&to_target, pvars + 0x10, pvars + 0x20);
        len = vec_length(&to_target);
        if (len < 6.0f) {
            *(f32 *)(pvars + 0x44) *= len / 6.0f;
        } else {
            *(f32 *)(pvars + 0x44) += 0.120000005f;
        }
    }
    {
        {
            vu0_v4 q;
            vu0_v4 r;
            f32 h[16];

            dir_from_angles(&forward, *(f32 *)(pvars + 0x38), *(f32 *)(moby + 0xF8), -*(f32 *)(moby + 0xF4));
            r = (vu0_v4){0};
            r.x = rand_range_mp(-1.0f, 1.0f);
            r.y = rand_range_mp(-1.0f, 1.0f);
            r.z = rand_range_mp(-1.0f, 1.0f);
            q = r;
            vec_set_length(&q, &q, rand_range_mp(0.1f, 0.2f) * 0.020000001f);
            vec_set_length(&tmp, &forward, -rand_range_mp(0.002f, 0.020000001f));
            vec_add_ba(&q, &q, &tmp);
            vec_set_length(&tmp, &forward, rand_range_mp(0.0f, 1.0f) * *(f32 *)(pvars + 0x38));
            vec_add_ab(&tmp, &tmp, moby + 0x10);
            {
                s32 life = (rand_int_mp(0x1C, 0x28) * 5 + 2) / 6;

                func_L39_005C5FC8(&tmp, &q, 0x6F00AFFF, 0x100000FF, life, 0x28, rand_int_mp(0x28, 0x46), 1);
            }
            prev_pos = *(vu0_v4 *)(moby + 0x10);
            vec_add_ba(pvars + 0x20, pvars + 0x20, &forward);
            *(f32 *)(pvars + 0x48) = angle_add(*(f32 *)(pvars + 0x48), *(f32 *)(pvars + 0x50));
            *(f32 *)(pvars + 0x4C) = angle_add(*(f32 *)(pvars + 0x4C), *(f32 *)(pvars + 0x54));
            *(f32 *)(pvars + 0x48) = angle_add(*(f32 *)(pvars + 0x48), fast_sin(*(f32 *)(pvars + 0x4C)) * 0.075f);
            if (0.7f < *(f32 *)(pvars + 0x44)) {
                *(f32 *)(pvars + 0x44) = 0.7f;
            }
            blocked = 0;
            for (;;) {
                q.y = *(f32 *)(pvars + 0x44) * fast_sin(*(f32 *)(pvars + 0x48)) * fast_cos(*(f32 *)(pvars + 0x4C));
                q.z = *(f32 *)(pvars + 0x44) * fast_cos(*(f32 *)(pvars + 0x48)) * fast_cos(*(f32 *)(pvars + 0x4C));
                q.x = q.w = 0.0f;
                matrix_from_angles(h, moby + 0xF0);
                vec4_transform(&q, &q, h);
                vec_add_ba(moby + 0x10, pvars + 0x20, &q);
                if (coll_line(&prev_pos, moby + 0x10, 6, *(void **)(pvars + 0x30), 0) != 0) {
                    dist = *(f32 *)(pvars + 0x44) * 0.7f;
                    *(f32 *)(pvars + 0x44) = dist;
                    blocked = 1;
                } else {
                    break;
                }
                if (!(0.1f < dist)) {
                    break;
                }
            }
            if (blocked) {
                *(f32 *)(moby + 0xF8) = fast_atan2(*(f32 *)(moby + 0x10) - prev_pos.x, *(f32 *)(moby + 0x14) - prev_pos.y);
                *(f32 *)(moby + 0xF4) = -fast_atan2(vec_distance_xy(&prev_pos, moby + 0x10), *(f32 *)(moby + 0x18) - prev_pos.z);
                *(s32 *)(pvars + 0x3C) = 0;
                *(s32 *)(pvars + 0x40) = 0;
            }
        }
    }
    if (*(f32 *)(moby + 0x10) < 0.0f || *(f32 *)(moby + 0x14) < 0.0f || *(f32 *)(moby + 0x18) < 0.0f) {
        moby_remove(moby);
        return;
    }
    {
        CorkscrewDamageRecord rec;

        rec.owner = *(void **)(pvars + 0x30);
        rec.flags = 0x1030001;
        rec.f1C = *(f32 *)(pvars + 0x5C);
        rec.dir = forward;
        rec.w20 = 1;
        set_vector_length_xy(&rec, &rec, 1.0f);
        rec.dir.z = 1.0f;
        rec.dir.w = 5627.9248f;
        rec.b18 = 3;
        rec.b19 = 3;
        rec.oclass = *(u16 *)(moby + 0xAA);
        rec.w28 = *(s32 *)(pvars + 0x60);
        if (coll_line(&prev_pos, moby + 0x10, 0, *(void **)(pvars + 0x30), &rec) != 0) {
            CorkscrewCollResult *cr = &coll_result;

            if (cr->hit != 0) {
                if (cr->hit != *(u8 **)(pvars + 0x30) && *(s16 *)(cr->hit + 0xAA) != 0x1092) {
                    moby[0xBC] = 2;
                    *(vu0_v4 *)(moby + 0x10) = cr->pos;
                    vec_reflect(&bounce, &forward, &cr->nrm);
                    vec_set_length(&bounce, &bounce, 0.040000003f);
                    spawn_explosion_effects_mp(moby, &bounce, 0, 0.0f, 0.0f, 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 0, 15.0f, 1, 1, -1, 0,
                                      0x1010001);
                    moby_remove(moby);
                    return;
                }
            } else if (cr->n1C > 0) {
                moby[0xBC] = 1;
                *(vu0_v4 *)(moby + 0x10) = cr->pos;
                vec_reflect(&bounce, &forward, &cr->nrm);
                vec_set_length(&bounce, &bounce, 0.040000003f);
                spawn_explosion_effects_mp(moby, &bounce, 0, 0.0f, *(f32 *)(pvars + 0x5C), 10, 3, 9, 4.0f, 2.0f, 9.0f, 1.0f, 0, 15.0f, 1, 1,
                                  -1, 0, 0x1010001);
                moby_remove(moby);
                return;
            }
        } else if (timer_tick(pvars + 0x34) != 0) {
            moby_remove(moby);
            return;
        }
    }
    if (*(s32 *)(pvars + 0x34) % 0x1B == 0) {
        if (mp_rand() & 1) {
            *(f32 *)(pvars + 0x50) *= rand_range_mp(-0.7f, -1.5f);
        }
        if (mp_rand() & 1) {
            *(f32 *)(pvars + 0x54) *= rand_range_mp(-0.6f, -1.6f);
        }
    }
}
/* localdecomp:end func_L39_00520870 */

#include "structs/moby.h"
/* localdecomp:start func_L39_005210A0 */
typedef struct TwinGunPlayer TwinGunPlayer;
typedef union { vu0_v4 v; u32 w[4]; u8 b[16]; } TwinGunScratchBuf;
typedef struct {
    u8 pad0[0x10];
    struct Moby *(*object)(void *);
    u8 pad14[0x20];
    void (*set)(void *,s32,s32,s32,s32);
} TwinGunObjectVTable;
struct TwinGunPlayer {
    u8 pad0[0x14];
    TwinGunObjectVTable *vtable;
    u8 pad18[0x2F4];
    s32 f30C;
    u8 pad310[0xA0];
    vu0_v4 v3B0;
    u8 pad3C0[0x64];
    s32 f424;
    u8 pad428[0x48];
    s32 f470;
    u8 pad474[0xDB8];
    struct Moby *target;
    u8 pad1230[0x10];
    vu0_v4 v1240;
    f32 f1250;
    u8 pad1254[0x5C];
    vu0_v4 v12B0;
    u8 pad12C0[0x50];
    s32 f1310;
    u8 pad1314[0x24];
    s32 f1338, f133C;
    u8 pad1340[0x6A4];
    u8 key;
    u8 pad19E5[0x22];
    u8 b1A07, b1A08;
    u8 pad1A09[0xB];
    u8 b1A14;
    u8 pad1A15[0x2B];
    u8 a1A40[0x10];
    u8 pad1A50[0xA79];
    u8 b24C9;
    u8 pad24CA[0x66];
    u8 *camera; void *sound;
};
typedef struct {
    vu0_v4 origin[2], direction;
    u8 pad30[0x10];
    vu0_v4 target_pos;
    s16 h50,h52;
    s32 sound;
    TwinGunPlayer *player;
    u32 target_id;
    s16 h60,h62,h64,h66;
    s32 f68,counter;
    struct Moby *target;
} TwinGunVars;
typedef struct {
    u8 pad0[0x2C];
    u32 target_id;
    f32 point[3], normal[3];
    u8 pad48[8];
} TwinGunShotEvent;
typedef struct { u8 pad0[0x21]; s8 b21; u8 pad22[0x30 - 0x22]; f32 f30; u8 pad34[0x80 - 0x34]; } TwinGunWeaponRow;
extern u8 hero_value_decode_table[];
extern u8 mp_twin_gun_rumble[];
extern TwinGunWeaponRow mp_weapon_table[];
extern vu0_v4 coll_hit_point_mp;
extern f32 mp_twin_gun_muzzle_offset_0,mp_twin_gun_muzzle_offset_1;
__asm__(".extern D_L39_0024A9A0, 4");
__asm__(".extern D_L39_0024A9B0, 4");
extern void mp_player_find_by_moby(void *,void *);
extern void moby_anim_blend_flags(void *,s32,s32,s32,s32);
extern void vec_rotate_by_matrix(void *,void *,void *);
extern void vec_set_length(void *,void *,f32);
extern void vec_scale(void *,void *,f32);
extern void copy_memory_aligned(void *,void *,s32);
extern s32 pulse_color_step(void *,void *,s32,f32);
extern void reticle_marker_add(s32,void *,u32,void *,s32,s32,s32,f32,f32,f32,f32,f32,f32,f32);
extern f32 vec3_dot(void *,void *);
extern struct Moby *hero_aim_target_mp(void *,void *,void *,f32,f32,f32,f32,f32,s32);
extern u8 *moby_damage_record(void *);
extern s32 hero_camera_option_active_mp(void *);
extern u32 colour_lerp(u32,u32,f32);
extern f32 vec_distance(void *,void *);
extern u32 moby_guber_uid(void *);
extern s32 gadget_event_take(void *,s32,s32,void *);
extern s32 gadget_event_firing_active(void *,s32);
extern void hero_fire_anim_start_mp(void *,s32);
extern void moby_anim_blend(void *,s32,s32,s32);
extern s32 rumble_start(void *,void *);
extern void *guber_find(u32);
extern void moby_play_sound_mp(s32,s32,void *);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern f32 vec_length(void *);
extern s32 hero_weapon_upgraded_mp(void *,s32);
extern void vehicle_shot_spawn(void *,void *,void *,void *,s32,s32,f32);
extern void muzzle_l39_flash_draw(void *);
extern void draw_callback_add(void (*)(void *),void *);
extern void mp_twin_gun_muzzle_flash();
extern void hero_fire_anim_stop_mp(void *);
extern void rumble_stop(s32,void *);
extern s32 rumble_step_active(s32,void *);
#define DECODE_005210A0(out, keyp, buf) DECODE_TO_005210A0(out, keyp, buf, (buf).b)
#define DECODE_TO_005210A0(out, keyp, buf, dst) { \
    u8 *key = (keyp); u8 *dst_; s32 n_, k_, m_, i_; \
    if (*(key) == 0) out = 0; \
    else { \
        n_ = *(key); m_ = n_ + 1; k_ = ((s32)(key) - n_) & 7; \
        dst_ = (dst); \
        for (i_ = 0; i_ < 40; i_ += 5) *dst_++ = D_L39_004997E0[m_ + ((k_ + i_) & 7) * 255]; \
        (buf).w[0] ^= (u32)(key); \
        (buf).w[1] ^= (buf).w[0]; \
        out = (buf).w[1]; \
    } }

/* Returns the table entry for weapon id, or the entry it links to when the player has that
   weapon upgraded. */
static __inline__ TwinGunWeaponRow *cfg_005210A0(void *player, s32 id) {
    return hero_weapon_upgraded_mp(player, id) ? &mp_weapon_table[mp_weapon_table[id].b21] : &mp_weapon_table[id];
}

/* Adds a reticle marker for the player, if he is local. */
static __inline__ void sprite_005210A0(TwinGunPlayer *player, void *self, u32 color, void *pos, s32 id, f32 scale) {
    if (player->b1A14) reticle_marker_add(player->b24C9, self, color, pos, id, -1, 4, scale, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
}

/* Update of a twin-barreled multiplayer gun held by a player: aims from the stick or the lock-on
   target, draws the reticle, and on the fire input shoots from alternate barrels with rumble,
   sound and muzzle flash. */
void mp_twin_barrel_gun_update(struct Moby *moby) {
    TwinGunScratchBuf a;
    vu0_v4 muzzle_b;
    TwinGunScratchBuf c;
    TwinGunShotEvent hit;
    vu0_v4 muzzle_pos, aim;
    struct Moby *target;
    struct Moby *hit_moby;
    u8 *target_data;
    void *handle;
    s32 fire_state;
    s32 locked;
    s32 eight;
    vu0_v4 *direction;
    vu0_v4 *direction2;
    u8 *cb;
    vu0_v4 *second;
    Vec4f *right;
    TwinGunVars *pvars = moby->pvar;
    TwinGunPlayer *player;
    u32 decoded;
    f32 lock_blend;
    f32 f;
    f32 d;
    if ((u8)moby->state == 0) {
        moby->pad_30[0] = 0xFF;
        pvars->sound = -1;
        pvars->h52 = 0;
        moby->state = 1;
        mp_player_find_by_moby(moby, &pvars->player);
        pvars->h66 = 1;
    }
    player = pvars->player;
    DECODE_005210A0(decoded, &player->key, a);
    second = &pvars->origin[1];
    right = &moby->matrix[1];
    if ((decoded ^ 1) == 0) player->vtable->set(player, 0x1D, 1, 0, 1);
    if (moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2)) moby_anim_blend_flags(moby, 1, 0, 2, 0);
    target = 0;
    vec_rotate_by_matrix(&a.v, &mp_twin_gun_muzzle_offset_0, moby->matrix);
    vec_add_ab(&a.v, &a.v, &moby->position);
    pvars->origin[0] = a.v;
    vec_rotate_by_matrix(&muzzle_b, &mp_twin_gun_muzzle_offset_1, moby->matrix);
    eight = 8; /* FAKEMATCH: stand-in operand for the constant 8 in the status and counter tests (permuter) */
    vec_add_ab(&muzzle_b, &muzzle_b, &moby->position);
    pvars->origin[1] = muzzle_b;
    direction = &pvars->direction;
    vec_set_length(direction, right, -1.0f);
    if (player->f1310) {
        copy_memory_aligned(&c.v, pvars->h64 ? second : &pvars->origin[0], 0x10);
        vec_sub_ab(&pvars->direction, &player->v12B0, &c.v);
        if (player->f1250 > 0.8f) {
            sprite_005210A0(player, moby, pulse_color_step(&player->f1338, &player->f133C, 1, 150.0f), 0, 0x56, 0.7f);
            target = player->target;
        } else {
            sprite_005210A0(player, moby, pulse_color_step(&player->f1338, &player->f133C, 0, 150.0f), 0, 0x56, 0.7f);
            if (vec3_dot(direction, right) > 0.0f) vec_set_length(direction, player->camera + 0x200, 20.0f);
            else vec_set_length(direction, direction, 20.0f);
        }
    } else {
        direction2 = direction; /* FAKEMATCH: second name for direction, read before the store (permuter) */
        pvars->direction = player->v3B0;
        vec_set_length(direction2, direction, 20.0f);
        target = hero_aim_target_mp(player, pvars, direction, 0.05235988f, 0.05235988f, 35.0f, 0.7853982f, 0.6108652353286743f, 1);
    }
    if (player->b1A08) {
        vec_set_length(direction, right, -20.0f);
        target = 0;
    }
    if (target) {
        pvars->target_pos = *(vu0_v4 *)&target->position;
        target_data = moby_damage_record(target);
        cb = c.b; /* FAKEMATCH: decode destination taken before the target_data test (permuter) */
        if (target_data) {
            vec_scale(&c.v, &target->matrix[2], *(f32 *)(target_data + 0x10));
            vec_add_ab(&pvars->target_pos, &pvars->target_pos, &c.v);
        }
        DECODE_TO_005210A0(decoded, &player->key, c, cb);
        if ((decoded ^ 0x1D) != 0) {
            lock_blend = (player->f1250 - 0.8f) / 0.19999999f;
            if (lock_blend > 1.0f) lock_blend = 1.0f;
            else if (lock_blend < 0.0f) lock_blend = 0.0f;
            locked = hero_camera_option_active_mp(player);
            {
            register s32 col __asm__("$16");
            register void *tpos __asm__("$22");
            register void *arg __asm__("$5");
            if (locked) col = colour_lerp(0xFF0FFFFF, 0xFF0F0FFF, lock_blend);
            else col = 0xFF0F0FFF;
            arg = &pvars->target_pos;
            tpos = arg;
            /* FAKEMATCH: tpos (not arg) as the argument: arg is already $5, so passing it emits a dead $5 = $5 copy;
             * that one extra insn grows gcse's expression hash table (371 -> 373 buckets) and rotates the spill slots */
            f = vec_distance(player->camera, tpos) / 150.0f;
            sprite_005210A0(player, moby, col, tpos, 0x26, fabs_asm(0.9f - f * 0.65f));
            }
            if (locked) {
                if (target_data) {
                d = vec_distance(pvars, &pvars->target_pos);
                vec_scale(&c.v, &player->v1240, (d / 1.4000001f) * 0.8f);
                vec_add_ab(&pvars->target_pos, &pvars->target_pos, &c.v);
            }
                copy_memory_aligned(&c.v, pvars->h64 ? second : &pvars->origin[0], 0x10);
                vec_sub_ba(&pvars->direction, &pvars->target_pos, &c.v);
                vec_set_length(&pvars->direction, &pvars->direction, 20.0f);
                pvars->target_id = moby_guber_uid(target);
                pvars->target = target;
            } else {
                if (target_data) {
                d = vec_distance(pvars, &pvars->target_pos);
                vec_scale(&c.v, &player->v1240, (d / 1.4000001f) * 0.8f);
                vec_add_ab(&pvars->target_pos, &pvars->target_pos, &c.v);
            }
                copy_memory_aligned(&c.v, pvars->h64 ? second : &pvars->origin[0], 0x10);
                vec_sub_ba(&pvars->direction, &pvars->target_pos, &c.v);
                vec_set_length(&pvars->direction, &pvars->direction, 20.0f);
                pvars->target_id = moby_guber_uid(target);
                pvars->target = target;
            }
        } else {
            copy_memory_aligned(&c.v, pvars->h64 ? second : &pvars->origin[0], 0x10);
            vec_sub_ba(&pvars->direction, &pvars->target_pos, &c.v);
            vec_set_length(&pvars->direction, &pvars->direction, 20.0f);
            pvars->target_id = moby_guber_uid(target);
            pvars->target = target;
        }
    } else {
        pvars->target = 0;
        pvars->target_id = 0xFFFFFFFF;
    }
    /* FAKEMATCH: colour (dead here) reused for the status result, a stand-in for a separate local (permuter) */
    fire_state = gadget_event_take(player->a1A40, 0, 1, &hit);
    if (((u8)gadget_event_firing_active(player->a1A40, 0) && player->f470 >= 19) || fire_state == eight || fire_state == 4) {
        /* FAKEMATCH: 17 pinned to $a0 (statement-expression pin), as in retail */
        pvars->h50 = ({ register s32 k __asm__("$4") = 17; k; });
        /* FAKEMATCH: h52 loaded into a $v1 pin (block scope; costs no extra insn) */
        { register s16 t __asm__("$3") = pvars->h52; pvars->h52 = t + 1; }
        /* FAKEMATCH: barrier keeps sh 0x52 before sw 0x6c, so the 0x6c store goes into the bne delay slot */
        __asm__ volatile("");
        pvars->counter = 0;
        if (fire_state == eight) {
            hero_fire_anim_start_mp(player, -1);
            moby->anim_speed = 3.0f;
            if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 0);
            moby->anim_speed = 3.0f;
            pvars->h66 = 1;
            pvars->sound = rumble_start(mp_twin_gun_rumble, player->sound);
            hit_moby = 0;
            if (hit.target_id != 0xFFFFFFFF) {
                handle = guber_find(hit.target_id);
                if (handle) hit_moby = (*(TwinGunObjectVTable **)((u8 *)handle + 0x14))->object(handle);
            }
            copy_memory_aligned(&muzzle_pos, pvars->h64 ? second : &pvars->origin[0], 0x10);
            pvars->h64 = !pvars->h64;
            if (hit_moby) {
                aim.x = hit.point[0]; aim.y = hit.point[1]; aim.z = hit.point[2]; aim.w = 0.0f;
                vec_add_ab(&aim, &aim, &hit_moby->position);
                vec_sub_ab(&c.v, &aim, &muzzle_pos);
                vec_set_length(&c.v, &c.v, 1.4000001f);
            } else {
                c.v.x = hit.normal[0]; c.v.y = hit.normal[1]; c.v.z = hit.normal[2]; c.v.w = 0.0f;
                vec_scale(&aim, right, -1.0f);
                vec_set_length(&c.v, &c.v, 1.0f);
                if (vec3_dot(&c.v, &aim) < 0.866f) c.v = aim;
                vec_scale(&c.v, &c.v, 1.4000001f);
            }
            moby_play_sound_mp(3, 0, moby);
            if (coll_line(&moby->position, &muzzle_pos, 0, (void *)({ register TwinGunPlayer *pl __asm__("$3") = pvars->player; pl->f424; }), 0)) {
                vec_sub_ba(&aim, &coll_hit_point_mp, &moby->position);
                f = vec_length(&aim);
                vec_set_length(&aim, &aim, f - 0.05f);
                vec_add_ab(&muzzle_pos, &aim, &moby->position);
                vec_set_length(&c.v, right, -1.4000001f);
            }
            vehicle_shot_spawn(moby, player, &muzzle_pos, &c.v, 0x10001, 1, cfg_005210A0(player, 1)->f30);
            draw_callback_add(muzzle_l39_flash_draw, moby);
            mp_twin_gun_muzzle_flash(moby);
        } else if (fire_state == 4 && pvars->h66 == 1) {
            moby_play_sound_mp(4, 0, moby);
            pvars->h66 = 0;
        }
    } else {
        pvars->counter++;
        if (player->f30C >= 13 && pvars->counter >= eight) hero_fire_anim_stop_mp(player);
        if (pvars->counter >= 18) pvars->h66 = 1;
        if (pvars->h50 <= 0) pvars->h52 = 0;
    }
    if (fire_state != eight || !player->b1A07) {
        if (pvars->sound >= 0) {
            rumble_stop(pvars->sound, player->sound);
            pvars->sound = -1;
        }
    }
    if (pvars->sound > 0 && !rumble_step_active(pvars->sound - 1, player->sound)) pvars->sound = -1;
}
/* localdecomp:end func_L39_005210A0 */

/* localdecomp:start func_L39_00521BC0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00521BC0;
typedef struct {
    V4_00521BC0 v0;
    V4_00521BC0 v10;
    u8 pad20[0x44];
    s16 s64;
} TwinGunFlashVars;
typedef struct {
    u8 pad0[0x68];
    TwinGunFlashVars *p68;
    u8 pad6C[0x64];
    V4_00521BC0 vD0;
    V4_00521BC0 vE0;
} TwinGunFlashMoby;
typedef struct {
    u8 pad0[0xD4];
    u8 *pD4;
} FlashParticleTextures;
extern f32 rand_range_signed_mp(f32, f32);
extern s32 rand_below_mp(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern FlashParticleTextures particle_texture_table;
extern u8 zero_vector[] __attribute__((section(".sdata")));

/* Sets d to s plus a random offset on each axis, between lo and 0.15. */
static __inline__ void jitter_00521BC0(V4_00521BC0 *out, V4_00521BC0 *base, f32 low) {
    out->x = base->x + rand_range_signed_mp(low, 0.15f);
    out->y = base->y + rand_range_signed_mp(low, 0.15f);
    out->z = base->z + rand_range_signed_mp(low, 0.15f);
}

/* Spawns the muzzle flash of the twin gun: nine pairs of flame particles stepping along the
   barrel that fired. */
void mp_twin_gun_muzzle_flash(TwinGunFlashMoby *moby) {
    TwinGunFlashVars *pvars = moby->p68;
    V4_00521BC0 pos;
    V4_00521BC0 offset;
    V4_00521BC0 step;
    V4_00521BC0 pt;
    f32 size;
    f32 big;
    f32 glow;
    f32 zero;
    s32 i;
    s32 c;
    u8 *particle;

    if (pvars->s64 != 0) {
        pos = pvars->v0;
    } else {
        pos = pvars->v10;
    }
    size = 0.2f;
    vec_scale(&offset, &moby->vD0, -0.1f);
    vec_add_ab(&pos, &pos, &offset);
    vec_scale(&step, &moby->vE0, 0.15f);
    vec_add_ab(&pos, &pos, &step);
    vec_scale(&step, &moby->vE0, -0.033333335f);
    for (i = 8; i >= 0; i--) {
        zero = 0.0f;
        glow = 262500.0f;
        big = 210000.0f;
        jitter_00521BC0(&pt, &pos, zero);
        c = rand_below_mp(0xFF);
        particle_spawn_flame(&pt, zero_vector, 3, 0x808080, c, 0x7F, 0x7F, size * big, size * big, zero, 1);
        particle = particle_spawn_flame(&pos, zero_vector, 3, 0x203080, c, 0x10, 0x10, glow, glow, zero, 1);
        if (particle != 0) {
            particle[2] = *particle_texture_table.pD4;
        }
        vec_add_ab(&pos, &pos, &step);
    }
}
/* localdecomp:end func_L39_00521BC0 */

/* localdecomp:start func_L39_00521DE8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00521DE8;
typedef struct {
    u8 pad0[0x23A0];
    V4_00521DE8 v23A0;
} TwinGunQuadViewer;
typedef struct {
    V4_00521DE8 v0;
    V4_00521DE8 v10;
    u8 pad20[0x38];
    TwinGunQuadViewer *p58;
    u8 pad5C[8];
    s16 s64;
} TwinGunQuadVars;
typedef struct {
    u8 pad0[0x10];
    V4_00521DE8 v10;
    u8 pad20[0x48];
    TwinGunQuadVars *p68;
    u8 pad6C[0x54];
    V4_00521DE8 mC0;
    V4_00521DE8 vD0;
} TwinGunQuadMoby;
typedef struct {
    V4_00521DE8 v[4];
    s32 c[4];
    s32 f50;
    s32 f54;
    s32 f58;
    f32 f5C;
    f32 f60;
    s32 f64;
    f32 f68;
    f32 f6C;
    u8 pad70[0x20];
    V4_00521DE8 v90;
} TwinGunFlashQuad;
extern f32 rand_range_mp(f32, f32);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void fx_quad_draw(void *, void *, s32);

/* Draws a flash quad at the barrel that fired, facing the player's point at +0x23A0 (probably
   the camera) with a random size. */
void mp_twin_gun_flash_quad_draw(void *moby_ptr) {
    TwinGunQuadMoby *moby = moby_ptr;
    TwinGunQuadVars *pvars = moby->p68;
    TwinGunQuadViewer *player = pvars->p58;
    V4_00521DE8 matrix[4];
    TwinGunFlashQuad quad;
    f32 width, length;
    s32 i;
    vu0_q qa, qb;

    width = rand_range_mp(0.75f, 0.95f);
    length = rand_range_mp(2.0f, 2.5f);
    matrix[0] = moby->vD0;
    vec_sub_ba(&matrix[1], &player->v23A0, &moby->v10);
    vec3_cross(&matrix[2], &matrix[1], &matrix[0]);
    vec_set_length(&matrix[2], &matrix[2], width);
    vec_set_length(&matrix[0], &matrix[0], length);
    matrix[0].w = 0.0f;
    matrix[1].w = 0.0f;
    matrix[2].w = 0.0f;
    fx_quad_setup(&quad, 0x3F, 1, 0x80);
    quad.f50 = 0;
    quad.f54 = 0;
    quad.f58 = 0;
    quad.f5C = 1.0f;
    quad.f60 = 1.0f;
    quad.f64 = 0;
    quad.f68 = 1.0f;
    quad.f6C = 1.0f;
    for (i = 0; i < 4; i++) {
        qzero(&quad.v[i]);
        if (i < 2) {
            quad.v[i].x = 0.0f;
        } else {
            quad.v[i].x = 1.0f;
        }
        quad.v[i].y = 0.0f;
        if (i & 1) {
            quad.v[i].z = 1.0f;
        } else {
            quad.v[i].z = -1.0f;
        }
        quad.v[i].w = 1.0f;
        quad.c[i] = 0x7FFFFFFF;
    }
    *(u128_t *)&quad.v90 = 0;
    quad.v90.y = -2.0f;
    vec_rotate_by_matrix(&matrix[3], &quad.v90, &moby->mC0);
    if (pvars->s64 != 0) {
        __asm__ __volatile__("lqc2 $vf2, %0" : : "m"(pvars->v0));
    } else {
        __asm__ __volatile__("lqc2 $vf2, %0" : : "m"(pvars->v10));
    }
    __asm__ __volatile__(
        "lqc2 $vf1, %0\n"
        "vadd.xyz $vf1, $vf1, $vf2\n"
        "sqc2 $vf1, %0\n"
        : : "m"(matrix[3]) : "memory");
    matrix[3].w = 1.0f;
    fx_quad_draw(&quad, matrix, 0);
}
/* localdecomp:end func_L39_00521DE8 */
