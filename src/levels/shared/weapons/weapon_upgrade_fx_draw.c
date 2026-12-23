#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/weapons/weapon_upgrade_fx_draw.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} GsBufferAddresses;
typedef struct {
    u8 pad0[336];
    s16 unk150;
    s16 unk152;
} ScreenDrawSize;
typedef struct {
    u8 pad0[36];
    s32 unk24;
} DreadFlashVars;
typedef struct {
    u8 pad0[104];
    DreadFlashVars *pVars;
} DreadFlashMoby;
typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    f32 f[4];
} QuadwordVector;
typedef struct { u8 pad0[48]; s32 id; u8 pad1[28]; } ExplosionEmitterEntry;
typedef struct {
    u8 pad0[52];
    f32 angle;
    u8 pad38[72 - 56];
    f32 size;
    u8 pad4C[96 - 76];
    s32 alpha;
    u8 pad64[104 - 100];
    s32 color;
    u8 pad6C[112 - 108];
    s32 blend;
    u8 pad74[124 - 116];
    s32 owner;
} ExplosionSpriteParticle;

/* localdecomp:start func_L01_00391F98 */
extern ScreenDrawSize screen_state;
extern void fx_screen_rect(s32, s32, s32, s32, s32);
extern f32 quad_ease_out(f32);
extern void weapon_upgrade_fx_glows_draw(void *);
/* Draw callback of the held-weapon effect: during its first 12 frames or so lays a fading white
   quad over the screen, then draws the glows. */
void weapon_upgrade_fx_draw(u8 *moby) {
    s32 frames_left = *(s32 *)(*(u8 **)(moby + 0x68) + 4);

    if (frames_left >= 0x58) {
        f32 ease = quad_ease_out((f32)(frames_left - 0x57) / 12.0f);
        s32 colour = ease * 128.0f;

        colour = (colour << 24) | 0xFFFFFF;
        ((void (*)(s32, s32, s32, s32, unsigned long))fx_screen_rect)(0, screen_state.unk152, 0, screen_state.unk150, colour);
    }
    weapon_upgrade_fx_glows_draw(moby);
}
/* localdecomp:end func_L01_00391F98 */

/* localdecomp:start func_L01_00392040 */
/* Fills a quad draw packet with a unit square standing in the y-z plane, its texture coordinates
   and the default render settings. */
void billboard_packet_init(u8 *packet)
{
    *(unsigned long *)(packet + 128) = 0xFF9000000260;
    *(unsigned long *)(packet + 112) = 0;
    *(f32 *)(packet + 80) = 0.0f;
    *(f32 *)(packet + 84) = 0.0f;
    *(f32 *)(packet + 88) = 1.0f;
    *(f32 *)(packet + 92) = 0.0f;
    *(f32 *)(packet + 96) = 0.0f;
    *(f32 *)(packet + 100) = 1.0f;
    *(f32 *)(packet + 104) = 1.0f;
    *(f32 *)(packet + 108) = 1.0f;
    *(f32 *)(packet + 8) = -1.0f;
    *(f32 *)(packet + 24) = 1.0f;
    *(f32 *)(packet + 40) = -1.0f;
    *(f32 *)(packet + 56) = 1.0f;
    *(f32 *)(packet + 4) = -1.0f;
    *(f32 *)(packet + 36) = 1.0f;
    *(f32 *)(packet + 52) = 1.0f;
    *(f32 *)(packet + 0) = 0.0f;
    *(f32 *)(packet + 16) = 0.0f;
    *(f32 *)(packet + 32) = 0.0f;
    *(f32 *)(packet + 48) = 0.0f;
    *(f32 *)(packet + 12) = 1.0f;
    *(f32 *)(packet + 28) = 1.0f;
    *(f32 *)(packet + 20) = -1.0f;
    *(f32 *)(packet + 44) = 1.0f;
    *(f32 *)(packet + 60) = 1.0f;
}
/* localdecomp:end func_L01_00392040 */

/* localdecomp:start func_L01_003920C8 */
extern void vec_scale(f32 *, f32 *, f32);
/* Scales the four vectors of a quad (16 floats) by s. */
void quad_scale(f32 *corners, f32 scale) {
    vec_scale(corners, corners, scale);
    vec_scale(corners + 4, corners + 4, scale);
    vec_scale(corners + 8, corners + 8, scale);
    vec_scale(corners + 12, corners + 12, scale);
}
/* localdecomp:end func_L01_003920C8 */

/* localdecomp:start func_L01_00392130 */
#include "vu0.h"
typedef struct { u8 pad[0x140]; f32 x_140, y_144, z_148, w_14C; } BillboardCameraView;

extern BillboardCameraView game_camera;
extern void billboard_packet_init_00392130(u8 *pkt);
extern unsigned long fx_tex0(s32);
extern float fast_atan2(float a, float b);
extern f32 vec_distance_xy(void *, void *);
extern void matrix_from_angles(float *matrix, float *quat);
extern void vec_set_length(void *dst, void *src, f32 scale);
extern void fx_quad_draw(void *pkt, f32 *matrix, s32 mode);
extern void quad_scale(f32 *m, f32 s);

/* Draws a textured quad at pos turned to face the camera: color rgb with the given alpha, effect
   texture and blend mode, scaled by size, rolled by angle and pulled toward the camera by
   camera_pull. */
void billboard_l01_draw(char *pos, int colour, int alpha, s32 texture, int blend,
                       float size, float angle, float camera_pull)
{
    char packet[144];
    float matrix[16];
    float angles[4];
    float toward_camera[4];
    long tex0;
    billboard_packet_init_00392130((u8 *)packet);
    tex0 = fx_tex0(texture);
    *(long *)(packet + 136) = ((long)blend << 2) | 0x8000000040L;
    *(long *)(packet + 128) = 0xFF9000000260L;
    *(int *)(packet + 76) = colour + (alpha << 24);
    *(int *)(packet + 72) = colour + (alpha << 24);
    *(int *)(packet + 68) = colour + (alpha << 24);
    *(int *)(packet + 64) = colour + (alpha << 24);
    *(long *)(packet + 112) = 0L;
    *(long *)(packet + 120) = tex0;
    angles[3] = 0.0f;
    angles[2] = fast_atan2(game_camera.x_140 - *(float *)(pos + 0),
                           game_camera.y_144 - *(float *)(pos + 4));
    angles[1] = -fast_atan2(vec_distance_xy(pos, &game_camera.x_140),
                             game_camera.z_148 - *(float *)(pos + 8));
    angles[0] = angle;
    matrix_from_angles(matrix, angles);
    vec_sub_ba(toward_camera, &game_camera.x_140, pos);
    vec_set_length(toward_camera, toward_camera, camera_pull);
    matrix[12] = *(float *)(pos + 0) + toward_camera[0];
    matrix[13] = *(float *)(pos + 4) + toward_camera[1];
    matrix[14] = *(float *)(pos + 8) + toward_camera[2];
    matrix[15] = 1.0f;
    quad_scale((f32 *)packet, size);
    fx_quad_draw(packet, matrix, 0);
}
/* localdecomp:end func_L01_00392130 */

/* localdecomp:start func_L01_003922E0 */
/* Rounds n up to a multiple of 16. */
s32 dread_buffer_align16(s32 value) {
    s32 alignment = 16;
    if (value % alignment != 0) {
        value = ((s32)((f32)value / (f32)alignment) + 1) * alignment;
    }
    return value;
}
/* localdecomp:end func_L01_003922E0 */

/* localdecomp:start func_L01_00392328 */
typedef struct {
    u8 p0[0x10];
    f32 radius;
    s32 timer;
    f32 grow_speed;
    s32 column_alpha;
    u8 p20[4];
    s32 flash_alpha;
    s32 slot;
} DreadBlastVars;

typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 p21[0x34 - 0x21];
    u16 h34;
    u8 p36[0x68 - 0x36];
    DreadBlastVars *s;
    u8 p6C[0xAA - 0x6C];
    s16 hAA;
} Mb_392328;

typedef struct {
    u8 p0[0x30];
    s32 f30;
    u8 p34[4];
    s32 f38;
} G_392328;

typedef struct {
    u8 p0[0x7C];
    s32 f7C;
} Pt_392328;

typedef struct {
    vu0_v4 v;
    u8 p10[8];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 p1C[4];
    s32 f20;
} DreadBlastHitRecord;

typedef struct {
    u8 p0[0x25C0];
    Mb_392328 *f25C0;
} H_392328;

typedef struct {
    u8 p0[0x20];
    f32 f20;
    u8 p24[4];
    s32 f28;
    s32 f2C;
} T_392328;

extern void vec_copy_unless_flag(void *, void *);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern char *entity_slot_data(s32, s32);
extern void gravity_direction(void *, void *, s32);
extern void small_blast_spawn(void *, void *, f32, f32, s32);
extern void func_L01_00392A90_00392328(void *, void *);
extern s32 ball_damage(void *, s32, void *, void *, f32);
extern s32 timer_tick(void *);
extern void *moby_damage_record(void *);
extern void vec_set_length(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void func_L01_0031B090(void *, s32, s32);
typedef struct { u8 pad[0x6C]; f32 damage; u8 pad70[0x80]; } Gun_392328;
extern Gun_392328 weapon_table_l01_00392328[];
extern u8 item_weapon_rows_00392328[];
extern void damage_queue(void *, void *);
extern void draw_callback_add_00392328(void *, void *);
extern void dread_flame_emitter_update(s32);
extern s32 entity_slot_is_held(s32, s32);
extern void dread_blast_reset_all(void);
extern void moby_remove(u8 *);
extern s32 sphere_in_view(QuadwordVector *, s32, f32);
extern void dread_blast_draw(u8 *);
extern void dread_flame_emitter_start(u8 *, s32, QuadwordVector *, QuadwordVector *, f32);

extern u8 *dread_flame_emitter_00392328_b;
extern G_392328 *dread_flame_emitter_00392328;
extern Pt_392328 *dread_flame_particles_00392328;
extern s32 *D_L01_001E2020_00392328;
__asm__(".extern D_L01_001E2018_00392328_b, 4");
__asm__(".extern D_L01_001E2018_00392328, 16");
__asm__(".extern D_L01_001E201C_00392328, 16");
__asm__(".extern D_L01_001E2020_00392328, 16");
extern T_392328 camera_transform_00392328;
extern Mb_392328 *ball_touched_mobys[];
extern u8 hero[];
extern f32 D_L01_001DDFFC_00392328;
extern f32 D_L01_001DDFF8_00392328;
__asm__(".extern D_L01_001DDFFC_00392328, 4");
__asm__(".extern D_L01_001DDFF8_00392328, 4");

/* Update of the Dread blast. It takes a shared particle buffer, then grows while damaging what
   is inside its expanding radius, fades for 33 frames, and waits for its flame particles to
   finish before deleting itself. */
void dread_blast_update(Mb_392328 *self) {
    DreadBlastVars *vars;
    u8 *point;
    u8 *position;
    u8 *hit_ptr;
    vu0_v4 burst_position;
    vu0_v4 up;
    vu0_v4 view_sphere;
    vu0_v4 push;
    DreadBlastHitRecord hit;
    s32 out;
    s32 *timer;
    s32 hit_count;
    s32 remaining;
    u16 t;
    s32 i;
    char *slot_data;
    Mb_392328 **hit_list;
    Pt_392328 *flames;

    vars = self->s;
    if (self->b20 != 0) {
        if (entity_slot_is_held(self->hAA, vars->slot) == 0) {
            dread_blast_reset_all();
            moby_remove(self);
            return;
        }
    }
    point = (u8 *)self + 0x10;
    vec_copy_unless_flag(point, point);
    position = point;
    switch (self->b20) {
    case 0:
        self->b20 = 1;
        vars->radius = 0.0f;
        vars->timer = 0x11;
        vars->grow_speed = 0.8000001f;
        vars->column_alpha = 0x7F;
        vars->flash_alpha = 0x6F;
        vars->slot = AcquireEntitySlot(self, 0, &out);
        slot_data = entity_slot_data(self->hAA, vars->slot);
        dread_flame_emitter_00392328_b = (u8 *)slot_data;
        dread_flame_particles_00392328 = (Pt_392328 *)dread_buffer_align16((s32)(slot_data + 0x50));
        D_L01_001E2020_00392328 = (s32 *)dread_buffer_align16((s32)dread_flame_particles_00392328 + 0x9600);
        point = (u8 *)&view_sphere;
        for (i = 0; i < 0x90; i++) {
            D_L01_001E2020_00392328[i] = 0;
        }
        flames = dread_flame_particles_00392328;
        for (i = 299; i >= 0; i--) {
            flames[i].f7C = 0;
        }
        dread_flame_emitter_00392328->f30 = 0;
        burst_position = self->pos;
        gravity_direction(position, &up, 1);
        vec_add_ba(&burst_position, &self->pos, &up);
        small_blast_spawn(self, &burst_position, 2.0f, 20.0f, -1);
        dread_flame_emitter_start(self, 0x11, position, vars, 0.20000002f);
        func_L01_00392A90_00392328(self, position);
        view_sphere = burst_position;
        view_sphere.w = 2.0f;
        if (sphere_in_view((QuadwordVector *)point, 0, 100.0f) != -1) {
            camera_transform_00392328.f20 = 0.45f;
            camera_transform_00392328.f28 = 0x21;
            camera_transform_00392328.f2C = 0;
        }
        /* fall through */
    case 1:
        vars->flash_alpha -= 5;
        if (vars->flash_alpha < 0) {
            vars->flash_alpha = 0;
        }
        timer = &vars->timer;
        vars->radius = vars->radius + vars->grow_speed;
        hit_count = ball_damage(position, 0, self, 0, (1.0f - (f32)vars->timer / 17.0f) * 8.0f + 0.001f);
        if (hit_count > 0) {
            hit_list = ball_touched_mobys;
            remaining = hit_count;
            do {
                if ((moby_damage_record(*hit_list) != 0 || ((*hit_list)->h34 & 0x4000) != 0)
                    && *hit_list != ((H_392328 *)hero)->f25C0
                    && (*hit_list)->hAA != 0xA5A) {
                    vec_sub_ab(&push, &(*hit_list)->pos, &self->pos);
                    vec_set_length(&push, &push, 1.0f);
                    hit_ptr = (u8 *)&hit;
                    vec_set_length(hit_ptr, hit_ptr, 2.0f);
                    damage_info_fill(hit_ptr, self, 0x01030000, ((Gun_392328 *)((s32)weapon_table_l01_00392328 + item_weapon_rows_00392328[0x57] * 240))->damage, &push);
                    hit.v = push;
                    hit.f20 = 1;
                    t = 3;
                    hit.b19 = t;
                    hit.v.w = 5627.925f;
                    hit.b18 = 5;
                    t = (*hit_list)->hAA;
                    hit.h1A = t;
                    damage_queue(*hit_list, hit_ptr);
                    func_L01_0031B090(*hit_list, 0x57, *(s32 *)((u8 *)self + 0xB8));
                }
                hit_list++;
                remaining--;
            } while (remaining != 0);
        }
        if (timer_tick(timer) != 0) {
            self->b20 = 2;
            vars->timer = 0x21;
        }
        break;
    case 2:
        vars->radius = vars->radius + vars->grow_speed;
        {
            s32 cur = vars->timer;
            f32 ratio = (f32)cur / 40.0f;
            if (cur == 0x14) {
                func_L01_00392A90_00392328(self, point);
            }
            if (timer_tick(&vars->timer) != 0) {
                if (vars->column_alpha != 0) {
                    vars->column_alpha = vars->column_alpha - 1;
                } else {
                    vars->column_alpha = 0;
                    self->b20 = 6;
                }
            } else {
                vars->column_alpha = (s32)(ratio * 127.0f);
            }
        }
        break;
    case 6:
        vars->grow_speed = vars->grow_speed - 0.020000001f;
        if (vars->grow_speed < 0.10000001f) {
            vars->grow_speed = 0.10000001f;
        }
        vars->radius = vars->radius + vars->grow_speed;
        if (dread_flame_emitter_00392328->f38 == 0) {
            dread_blast_reset_all();
            moby_remove(self);
            return;
        }
        break;
    }
    D_L01_001DDFFC_00392328 = D_L01_001DDFFC_00392328 - 0.04f;
    if (D_L01_001DDFF8_00392328 < -8.0f) {
        D_L01_001DDFF8_00392328 = D_L01_001DDFF8_00392328 + 8.0f;
    }
    if (D_L01_001DDFFC_00392328 < -8.0f) {
        D_L01_001DDFFC_00392328 = D_L01_001DDFFC_00392328 + 8.0f;
    }
    dread_flame_emitter_update((s32)self);
    draw_callback_add_00392328((void *)dread_blast_draw, self);
}
/* localdecomp:end func_L01_00392328 */

/* localdecomp:start func_L01_00392908 */
typedef int u128_392908 __attribute__((mode(TI)));
typedef struct {
    u128_392908 origin;        /* 0x00 */
} DreadVars_392908;
typedef struct {
    u8 pad_0[0x10];
    u128_392908 position;      /* 0x10 */
    s8 state;                  /* 0x20 */
    u8 pad_21[0x30 - 0x21];
    u8 update_dist;            /* 0x30-0x32: names from Horizon Private Server's libuya */
    u8 drawn;
    u16 draw_dist;
    u16 mode_flags;            /* 0x34: 0x100 draw the matrix at +0xC0 as set */
    u8 pad_36[0x68 - 0x36];
    DreadVars_392908 *vars;    /* 0x68 */
    u8 pad_6C[0xC0 - 0x6C];
    u128_392908 matrix[3];     /* 0xC0 */
    u128_392908 rotation;      /* 0xF0 */
} DreadBlastMoby;

/* The Dread blast now out; a new one removes it */
__asm__(".extern D_L01_001DE000, 4");
extern s32 dread_blast_active;
extern u8 *hero_moby[];
extern void *moby_spawn(s32 class_id, s32 flags);
extern void mat3_from_euler_vu0(u8 *, u8 *);
extern void gravity_direction(void *position, void *normal, s32 flags);
extern void vec_set_length(void *out, void *in, f32 length);
extern void vec3_cross(f32 *, f32 *, f32 *);
extern f32 vec3_dot(f32 *, f32 *);
extern f32 fast_sin(f32 angle);
extern void vec_scale(f32 *, f32 *, f32);
extern f32 fast_cos(f32);
extern void front_mat3_from_quat(void *quat, void *matrix);
extern void matrix_multiply(void *a0, void *a1, void *a2);
extern void moby_remove(u8 *);

/* dread_blast_spawn: spawns the Dread blast (class 0x188F), the Agents of Dread's end at V5,
   turned so its up lies along the ground's normal under it */
DreadBlastMoby *dread_blast_spawn(u128_392908 *position, u128_392908 *origin) {
    f32 turn[4];
    f32 axis[4];
    f32 normal[4];
    u128_392908 rot[3];
    f32 half;
    DreadBlastMoby *blast = moby_spawn(0x188F, 0x80);
    DreadVars_392908 *vars = blast->vars;

    if (blast != 0) {
        u128_392908 *centre = &blast->position;

        blast->mode_flags |= 0x100;
        blast->state = 0;
        blast->draw_dist = 0xFF;
        blast->update_dist = 0xFF;
        blast->position = *position;
        vars->origin = *origin;
        mat3_from_euler_vu0((u8 *)blast->matrix, hero_moby[0] + 0xF0);
        gravity_direction(centre, normal, 1);
        vec_set_length(normal, normal, 1.0f);
        /* turn its z row toward the ground's normal: a quaternion about their cross product,
           from half their dot product through the two VU0 trig helpers */
        vec3_cross(axis, (f32 *)&blast->matrix[2], normal);
        half = vec3_dot((f32 *)&blast->matrix[2], normal) * 0.5f;
        vec_scale(turn, axis, fast_sin(half));
        turn[3] = fast_cos(half);
        front_mat3_from_quat(turn, rot);
        matrix_multiply(blast->matrix, rot, blast->matrix);
        if (dread_blast_active != 0) {
            moby_remove((u8 *)dread_blast_active);
        }
        dread_blast_active = (s32)blast;
    }
    return blast;
}
/* localdecomp:end func_L01_00392908 */

/* localdecomp:start func_L01_00392A78 */
extern s32 dread_blast_active;

/* Forgets the active Dread blast. */
void dread_blast_reset(void) { dread_blast_active = 0; }
/* localdecomp:end func_L01_00392A78 */

/* localdecomp:start func_L01_00392A80 */
extern u8 *dread_flame_emitter;

/* Forgets the active Dread blast and its particle buffer. */
void dread_blast_reset_all(void) {
    dread_flame_emitter = 0;
    dread_blast_active = 0;
}
/* localdecomp:end func_L01_00392A80 */

/* localdecomp:start func_L01_00392A90 */
#include "vu0.h"
extern vu0_v4 camera_transform;
/* Throws one large piece of debris from position toward the camera and seven small ones in
   random upward directions, turned by the blast's matrix. */
void func_L01_00392A90(u8 *blast, vu0_v4 *position) {
    extern f32 vec_length_00392A90(void *);
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void clamp_vector_length(void *, void *, f32);
    extern s32 rand_int(s32, s32);
    extern void debris_spawn(void *, void *, s32, s32, s32, u32, s32, s32, s32, s32, f32, f32);
    extern f32 rand_angle(void);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern s32 func_0013D3E0(void);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    vu0_v4 to_camera, velocity, random;
    f32 distance;
    s32 i;
    s32 kind;
    f32 pitch, yaw;
    vu0_v4 *d = &to_camera;
    vec_sub_ab(&to_camera, &camera_transform, position);
    distance = vec_length_00392A90(d);
    *(vu0_q *)&random = 0;
    random.x = rand_range(-1.0f, 1.0f);
    random.y = rand_range(-1.0f, 1.0f);
    random.z = rand_range(-1.0f, 1.0f);
    to_camera.z += distance * 0.5f;
    velocity = random;
    vec_set_length(&velocity, &velocity, distance / 5.0f * 0.020000001415610313f);
    vec_set_length(d, d, distance * 2.0f * 0.020000001415610313f);
    vec_add_ab(&velocity, &velocity, &to_camera);
    clamp_vector_length(&velocity, &velocity, 0.20000001788139343f);
    debris_spawn(position, &velocity, rand_int(50,75), 3, 0, 0x80808080, 0, 1, 50, 120, 1.6f, 14.6f);
    for (i = 6; i >= 0; --i) {
        pitch = rand_range(0.2617993950843811f, 1.3089969158172607f);
        yaw = rand_angle();
        dir_from_angles(&random, rand_range(8.0f, 12.0f) * 0.020000001415610313f, yaw, pitch);
        random.z += 0.06000000238418579f;
        if (func_0013D3E0() % 3 == 0) {
            kind = 1;
        } else {
            kind = 0;
        }
        vec_rotate_by_matrix(&random, &random, blast + 0xC0);
        debris_spawn(position, &random, rand_int(50,75), kind, 0, 0x80808080, 0, 1, 50, 120, 1.6f, 14.6f);
    }
}
/* localdecomp:end func_L01_00392A90 */

/* localdecomp:start func_L01_00392D80 */




extern GsBufferAddresses gs_buffer_addresses;
extern ScreenDrawSize screen_state;
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_screen_rect(s32, s32, s32, s32, s32);

/* Covers the screen in white at the blast's flash opacity, with depth writes turned off while it
   draws. */
void dread_blast_flash_draw(DreadFlashMoby *moby) {
    DreadFlashVars *vars = moby->pVars;

    if (vars->unk24 != 0) {
        packet_set_gs_register(78, (long)((gs_buffer_addresses.unk8 >> 13) | 0x1000000) | 0x100000000);
        fx_screen_rect(0, screen_state.unk152, 0, screen_state.unk150, (vars->unk24 << 24) | 0xFFFFFF);
        packet_set_gs_register(78, 0x1000000 | (gs_buffer_addresses.unk8 >> 13));
    }
}
/* localdecomp:end func_L01_00392D80 */

/* localdecomp:start func_L01_00392E28 */
extern void dread_blast_flames_draw(s32 id);
extern void dread_blast_flash_draw(DreadFlashMoby *m);


extern s32 entity_slot_is_held(s32, s32);
extern void dread_blast_reset_all(void);
extern void moby_remove(u8 *);
extern s32 sphere_in_view(QuadwordVector *, s32, f32);
extern void dread_blast_ring_draw(u8 *);
extern void dread_blast_ring_small_draw(u8 *);
extern void dread_blast_column_draw(u8 *);
extern void dread_blast_ball_draw(u8 *);

/* Draw callback of the Dread blast: deletes it if its shared slot was taken away; otherwise,
   when it is in view, draws its flash and two rings (until state 6), column, ball and flames. */
void dread_blast_draw(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    QuadwordVector sphere;
    if (moby == 0) {
        return;
    }
    if (moby[32] == 254) {
        return;
    }
    if (moby[32] == 253) {
        return;
    }
    if (vars == 0) {
        return;
    }
    if (entity_slot_is_held(*(s16 *)(moby + 170), *(s32 *)(vars + 40)) == 0) {
        dread_blast_reset_all();
        moby_remove(moby);
        return;
    }
    sphere.q = *(s128 *)(moby + 16);
    sphere.f[3] = 2.0f;
    if (sphere_in_view(&sphere, 0, 100.0f) == -1) {
        return;
    }
    if (moby[32] != 6) {
        dread_blast_ring_draw(moby);
        dread_blast_ring_small_draw(moby);
        ((void (*)(u8 *))dread_blast_flash_draw)(moby);
    }
    dread_blast_column_draw(moby);
    dread_blast_ball_draw(moby);
    ((void (*)(u8 *))dread_blast_flames_draw)(moby);
}
/* localdecomp:end func_L01_00392E28 */

/* localdecomp:start func_L01_00392F08 */
#include "vu0.h"

typedef struct {
    vu0_v4 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long x70, x78, x80, x88;
} DreadRingQuadPacket;
extern unsigned long fx_tex0(s32);
extern void gravity_direction(void *, void *, s32);
extern void vec_scale_00392F08(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_quad_draw(void *, f32 *, s32);
extern s32 D_L01_001DE004_00392F08, D_L01_001DE008_00392F08, D_L01_001DE00C_00392F08, D_L01_001DE010_00392F08, D_L01_001DE014_00392F08, D_L01_001DE018_00392F08, D_L01_001DE01C_00392F08;
extern f32 D_L01_001DE020_00392F08;
__asm__(".extern D_L01_001DE004_00392F08, 4");
__asm__(".extern D_L01_001DE008_00392F08, 4");
__asm__(".extern D_L01_001DE00C_00392F08, 4");
__asm__(".extern D_L01_001DE010_00392F08, 4");
__asm__(".extern D_L01_001DE014_00392F08, 4");
__asm__(".extern D_L01_001DE018_00392F08, 4");
__asm__(".extern D_L01_001DE01C_00392F08, 4");
__asm__(".extern D_L01_001DE020_00392F08, 4");
extern s16 D_L01_002B7070_00392F08[][4][2];
extern vu0_v4 D_L01_002B6B70_00392F08[];
extern f32 D_L01_002B7470_00392F08[][2];

/* Draws the blast's large ring: 64 textured quads scaled to (2r, 2r, r/4) and turned by the
   moby's matrix, faded by the flash opacity. */
void dread_blast_ring_draw(u8 *moby) {
    DreadRingQuadPacket packet;
    vu0_v4 scale_matrix[3];
    vu0_v4 up;
    u8 *vars;
    s32 colour;
    s32 i;
    s32 j;
    s32 vertex_index;
    s32 uv_index;

    vars = *(u8 **)(moby + 0x68);
    packet.x78 = fx_tex0(D_L01_001DE018_00392F08);
    packet.x88 = (long)D_L01_001DE004_00392F08 | ((long)D_L01_001DE008_00392F08 << 2) | ((long)D_L01_001DE00C_00392F08 << 4) |
            ((long)D_L01_001DE010_00392F08 << 6) | ((long)D_L01_001DE014_00392F08 << 32);
    packet.x80 = 0xFF9000000260L;
    qzero(&scale_matrix[0]);
    qzero(&scale_matrix[1]);
    qzero(&scale_matrix[2]);
    packet.x70 = 0;
    scale_matrix[0].x = *(f32 *)(vars + 0x10) + *(f32 *)(vars + 0x10);
    scale_matrix[1].y = *(f32 *)(vars + 0x10) + *(f32 *)(vars + 0x10);
    scale_matrix[2].z = *(f32 *)(vars + 0x10) * 0.25f;
    colour = D_L01_001DE01C_00392F08 + (*(s32 *)(vars + 0x24) << 24);
    packet.c4C = colour;
    packet.c48 = colour;
    packet.c44 = colour;
    packet.c40 = colour;
    gravity_direction((moby + 0x10), &up, 1);
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 4; j++) {
            vertex_index = D_L01_002B7070_00392F08[i][j][0];
            uv_index = D_L01_002B7070_00392F08[i][j][1];
            vec_scale_00392F08(&packet.m[j], &D_L01_002B6B70_00392F08[vertex_index], D_L01_001DE020_00392F08);
            packet.uv[j][0] = D_L01_002B7470_00392F08[uv_index][0];
            packet.uv[j][1] = D_L01_002B7470_00392F08[uv_index][1];
            vec_rotate_by_matrix(&packet.m[j], &packet.m[j], scale_matrix);
            vec_rotate_by_matrix(&packet.m[j], &packet.m[j], (u8 *)moby + 0xC0);
            vec_add_ab(&packet.m[j], &packet.m[j], (moby + 0x10));
            /* This halves the up offset at every vertex, so it is only visible on the first few. */
            vec_set_length(&up, &up, 0.5f);
            vec_add_ab(&packet.m[j], &packet.m[j], &up);
        }
        fx_quad_draw(&packet, 0, 0);
    }
}
/* localdecomp:end func_L01_00392F08 */

/* localdecomp:start func_L01_00393150 */
#include "vu0.h"

typedef struct {
    vu0_v4 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long x70, x78, x80, x88;
} DreadSmallRingQuadPacket;
extern unsigned long fx_tex0(s32);
extern void gravity_direction(void *, void *, s32);
extern void vec_scale_00393150(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_quad_draw(void *, f32 *, s32);
extern s32 D_L01_001DE004_00393150, D_L01_001DE008_00393150, D_L01_001DE00C_00393150, D_L01_001DE010_00393150, D_L01_001DE014_00393150, D_L01_001DE018_00393150, D_L01_001DE01C_00393150;
extern f32 D_L01_001DE020_00393150;
__asm__(".extern D_L01_001DE004_00393150, 4");
__asm__(".extern D_L01_001DE008_00393150, 4");
__asm__(".extern D_L01_001DE00C_00393150, 4");
__asm__(".extern D_L01_001DE010_00393150, 4");
__asm__(".extern D_L01_001DE014_00393150, 4");
__asm__(".extern D_L01_001DE018_00393150, 4");
__asm__(".extern D_L01_001DE01C_00393150, 4");
__asm__(".extern D_L01_001DE020_00393150, 4");
extern s16 D_L01_002B7070_00393150[][4][2];
extern vu0_v4 D_L01_002B6B70_00393150[];
extern f32 D_L01_002B7470_00393150[][2];

/* Draws the blast's second ring, like the large one but scaled to (r, r, r/8). */
void dread_blast_ring_small_draw(u8 *moby) {
    DreadSmallRingQuadPacket packet;
    vu0_v4 scale_matrix[3];
    vu0_v4 up;
    u8 *vars;
    s32 colour;
    s32 i;
    s32 j;
    s32 vertex_index;
    s32 uv_index;

    vars = *(u8 **)(moby + 0x68);
    packet.x78 = fx_tex0(D_L01_001DE018_00393150);
    packet.x88 = (long)D_L01_001DE004_00393150 | ((long)D_L01_001DE008_00393150 << 2) | ((long)D_L01_001DE00C_00393150 << 4) |
            ((long)D_L01_001DE010_00393150 << 6) | ((long)D_L01_001DE014_00393150 << 32);
    packet.x80 = 0xFF9000000260L;
    qzero(&scale_matrix[0]);
    qzero(&scale_matrix[1]);
    qzero(&scale_matrix[2]);
    packet.x70 = 0;
    scale_matrix[0].x = *(f32 *)(vars + 0x10);
    scale_matrix[1].y = *(f32 *)(vars + 0x10);
    scale_matrix[2].z = *(f32 *)(vars + 0x10) * 0.125f;
    colour = D_L01_001DE01C_00393150 + (*(s32 *)(vars + 0x24) << 24);
    packet.c4C = colour;
    packet.c48 = colour;
    packet.c44 = colour;
    packet.c40 = colour;
    gravity_direction((moby + 0x10), &up, 1);
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 4; j++) {
            vertex_index = D_L01_002B7070_00393150[i][j][0];
            uv_index = D_L01_002B7070_00393150[i][j][1];
            vec_scale_00393150(&packet.m[j], &D_L01_002B6B70_00393150[vertex_index], D_L01_001DE020_00393150);
            packet.uv[j][0] = D_L01_002B7470_00393150[uv_index][0];
            packet.uv[j][1] = D_L01_002B7470_00393150[uv_index][1];
            vec_rotate_by_matrix(&packet.m[j], &packet.m[j], scale_matrix);
            vec_rotate_by_matrix(&packet.m[j], &packet.m[j], (u8 *)moby + 0xC0);
            vec_add_ab(&packet.m[j], &packet.m[j], (moby + 0x10));
            vec_set_length(&up, &up, 0.5f);
            vec_add_ab(&packet.m[j], &packet.m[j], &up);
        }
        fx_quad_draw(&packet, 0, 0);
    }
}
/* localdecomp:end func_L01_00393150 */

/* localdecomp:start func_L01_00393390 */
#include "vu0.h"

typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 uv[4][2];
    long x70, x78, x80, x88;
} DreadColumnQuadPacket;
extern unsigned long fx_tex0(s32);
extern void vec_scale_00393390(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_quad_draw(void *, f32 *, s32);
extern f32 fast_cos(f32);
extern void vec3_cross_00393390(void *, void *, void *);
extern f32 vec3_dot_00393390(void *, void *);
extern s32 D_L01_001DE024_00393390, D_L01_001DE028_00393390, D_L01_001DE02C_00393390, D_L01_001DE030_00393390, D_L01_001DE034_00393390, D_L01_001DE038_00393390, D_L01_001DE03C_00393390;
extern f32 D_L01_001DE040_00393390, D_L01_001DDFF8_00393390, D_L01_001DDFFC_00393390;
__asm__(".extern D_L01_001DE024_00393390, 4");
__asm__(".extern D_L01_001DE028_00393390, 4");
__asm__(".extern D_L01_001DE02C_00393390, 4");
__asm__(".extern D_L01_001DE030_00393390, 4");
__asm__(".extern D_L01_001DE034_00393390, 4");
__asm__(".extern D_L01_001DE038_00393390, 4");
__asm__(".extern D_L01_001DE03C_00393390, 4");
__asm__(".extern D_L01_001DE040_00393390, 4");
__asm__(".extern D_L01_001DDFF8_00393390, 4");
__asm__(".extern D_L01_001DDFFC_00393390, 4");
extern s16 D_L01_002B8400_00393390[][4][2];
extern vu0_v4 D_L01_002B7720_00393390[];
extern f32 D_L01_002B9180_00393390[][2];
extern vu0_v4 camera_transform_00393390;

/* Draws the blast's column: 215 quads with scrolling texture, flared by a sine of their height,
   turned by the moby's matrix; only quads facing the camera are drawn. */
void dread_blast_column_draw(u8 *moby) {
    DreadColumnQuadPacket packet;
    vu0_v4 scale_matrix[3];
    vu0_v4 view_dir;
    vu0_v4 centre;
    vu0_v4 edge_a;
    vu0_v4 edge_b;
    vu0_v4 *vertex;
    u8 *vars;
    s32 colour;
    s32 i;
    s32 j;
    s32 vertex_index;
    s32 uv_index;

    vars = *(u8 **)(moby + 0x68);
    packet.x78 = fx_tex0(D_L01_001DE038_00393390);
    packet.x88 = (long)D_L01_001DE024_00393390 | ((long)D_L01_001DE028_00393390 << 2) | ((long)D_L01_001DE02C_00393390 << 4) |
            ((long)D_L01_001DE030_00393390 << 6) | ((long)D_L01_001DE034_00393390 << 32);
    packet.x80 = 0xFF9000000260L;
    packet.x70 = 0;
    colour = D_L01_001DE03C_00393390 + (*(s32 *)(vars + 0x1C) << 24);
    qzero(&scale_matrix[0]);
    qzero(&scale_matrix[1]);
    qzero(&scale_matrix[2]);
    scale_matrix[0].x = 1.0f;
    packet.c[3] = colour;
    packet.c[2] = colour;
    packet.c[1] = colour;
    packet.c[0] = colour;
    scale_matrix[1].y = 1.0f;
    scale_matrix[2].z = *(f32 *)(vars + 0x10) * 0.865f;
    for (i = 0; i < 215; i++) {
        for (j = 0; j < 4; j++) {
            vertex_index = D_L01_002B8400_00393390[i][j][0];
            uv_index = D_L01_002B8400_00393390[i][j][1];
            vertex = &D_L01_002B7720_00393390[vertex_index];
            vec_scale_00393390(&packet.m[j], vertex, D_L01_001DE040_00393390);
            packet.uv[j][0] = D_L01_002B9180_00393390[uv_index][0] + D_L01_001DDFF8_00393390;
            packet.uv[j][1] = D_L01_002B9180_00393390[uv_index][1] + D_L01_001DDFFC_00393390;
            if (vertex->z == -0.001052f) {
                packet.c[j] = D_L01_001DE03C_00393390;
            } else {
                packet.c[j] = D_L01_001DE03C_00393390 | (*(s32 *)(vars + 0x1C) << 24);
            }
        }
        vec_rotate_by_matrix(&packet.m[0], &packet.m[0], scale_matrix);
        vec_rotate_by_matrix(&packet.m[1], &packet.m[1], scale_matrix);
        vec_rotate_by_matrix(&packet.m[2], &packet.m[2], scale_matrix);
        vec_rotate_by_matrix(&packet.m[3], &packet.m[3], scale_matrix);
        qzero(&centre);
        for (j = 0; j < 4; j++) {
            packet.uv[j][0] -= packet.m[j].z * 0.125f;
            packet.m[j].x *= fast_cos(packet.m[j].z) + 2.0f;
            packet.m[j].y *= fast_cos(packet.m[j].z) + 2.0f;
            vec_rotate_by_matrix(&packet.m[j], &packet.m[j], (u8 *)moby + 0xC0);
            packet.m[j].x += ((f32 *)(moby + 0x10))[0];
            packet.m[j].y += ((f32 *)(moby + 0x10))[1];
            packet.m[j].z += ((f32 *)(moby + 0x10))[2];
            vec_add_ba(&centre, &centre, &packet.m[j]);
        }
        vec_scale_00393390(&centre, &centre, 0.25f);
        vec_sub_ab(&view_dir, &centre, &camera_transform_00393390);
        vec_set_length(&view_dir, &view_dir, 1.0f);
        vec_sub_ab(&edge_a, &packet.m[2], &packet.m[0]);
        vec_sub_ab(&edge_b, &packet.m[2], &packet.m[1]);
        vec3_cross_00393390(&centre, &edge_a, &edge_b);
        vec_set_length(&centre, &centre, 1.0f);
        if (0.0f < vec3_dot_00393390(&view_dir, &centre)) {
            fx_quad_draw(&packet, 0, 0);
        }
    }
}
/* localdecomp:end func_L01_00393390 */

/* localdecomp:start func_L01_003937E8 */
#include "vu0.h"

typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 uv[4][2];
    long x70, x78, x80, x88;
} DreadBallQuadPacket;
extern unsigned long fx_tex0(s32);
extern void vec_scale_003937E8(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_quad_draw(void *, f32 *, s32);
extern f32 vec_length_xy(void *);
extern f32 quad_ease_out_003937E8(f32);
extern void vec3_cross_003937E8(void *, void *, void *);
extern f32 vec3_dot_003937E8(void *, void *);
extern u8 *flame_particle_allocate_003937E8(s32, s32, f32, f32, void *);
extern s32 D_L01_001DE044_003937E8, D_L01_001DE048_003937E8, D_L01_001DE04C_003937E8, D_L01_001DE050_003937E8, D_L01_001DE054_003937E8, D_L01_001DE058_003937E8, D_L01_001DE05C_003937E8;
extern f32 D_L01_001DE060_003937E8, D_L01_001DDFFC_003937E8;
__asm__(".extern D_L01_001DE044_003937E8, 4");
__asm__(".extern D_L01_001DE048_003937E8, 4");
__asm__(".extern D_L01_001DE04C_003937E8, 4");
__asm__(".extern D_L01_001DE050_003937E8, 4");
__asm__(".extern D_L01_001DE054_003937E8, 4");
__asm__(".extern D_L01_001DE058_003937E8, 4");
__asm__(".extern D_L01_001DE05C_003937E8, 4");
__asm__(".extern D_L01_001DE060_003937E8, 4");
__asm__(".extern D_L01_001DDFFC_003937E8, 4");
extern s16 D_L01_002BA0E0_003937E8[][4][2];
extern vu0_v4 D_L01_002B9880_003937E8[];
extern f32 D_L01_002BA9E0_003937E8[][2];
extern vu0_v4 camera_transform_003937E8;
extern s32 dread_flame_emitter_003937E8;
extern u8 **D_L01_001E2020_003937E8;

/* Draws the blast's ball: 143 quads with a ripple near the axis, drawing only those facing the
   camera, and keeps a flame particle at the center of each of those (not once the blast is in
   state 6). */
void dread_blast_ball_draw(u8 *moby) {
    DreadBallQuadPacket packet;
    vu0_v4 scale_matrix[3];
    vu0_v4 view_dir;
    vu0_v4 centre;
    vu0_v4 quad_centre;
    vu0_v4 edge_a;
    vu0_v4 edge_b;
    u8 *vars;
    u8 *flame;
    f32 ripple;
    s32 colour;
    s32 i;
    s32 j;
    s32 vertex_index;
    s32 uv_index;

    vars = *(u8 **)(moby + 0x68);
    packet.x78 = fx_tex0(D_L01_001DE058_003937E8);
    qzero(&scale_matrix[0]);
    qzero(&scale_matrix[1]);
    qzero(&scale_matrix[2]);
    packet.x80 = 0xFF9000000260L;
    packet.x88 = (long)D_L01_001DE044_003937E8 | ((long)D_L01_001DE048_003937E8 << 2) | ((long)D_L01_001DE04C_003937E8 << 4) |
            ((long)D_L01_001DE050_003937E8 << 6) | ((long)D_L01_001DE054_003937E8 << 32);
    packet.x70 = 0;
    scale_matrix[0].x = *(f32 *)(vars + 0x10) * 0.0625f + 1.0f;
    scale_matrix[1].y = *(f32 *)(vars + 0x10) * 0.0625f + 1.0f;
    scale_matrix[2].z = 1.0f;
    colour = D_L01_001DE05C_003937E8 + (*(s32 *)(vars + 0x1C) << 24);
    packet.c[3] = colour;
    packet.c[2] = colour;
    packet.c[1] = colour;
    packet.c[0] = colour;
    for (i = 0; i < 143; i++) {
        for (j = 0; j < 4; j++) {
            vertex_index = D_L01_002BA0E0_003937E8[i][j][0];
            uv_index = D_L01_002BA0E0_003937E8[i][j][1];
            vec_scale_003937E8(&packet.m[j], &D_L01_002B9880_003937E8[vertex_index], D_L01_001DE060_003937E8);
            packet.uv[j][0] = D_L01_002BA9E0_003937E8[uv_index][0];
            packet.uv[j][1] = D_L01_002BA9E0_003937E8[uv_index][1] - D_L01_001DDFFC_003937E8;
        }
        qzero(&centre);
        for (j = 0; j < 4; j++) {
            vec_rotate_by_matrix(&packet.m[j], &packet.m[j], scale_matrix);
            ripple = 1.5f - vec_length_xy(&packet.m[j]) / 1.5f;
            ripple = 0.0f < ripple ? ripple : 0.0f;
            packet.m[j].z += quad_ease_out_003937E8(ripple / 1.5f) * 1.5f * *(f32 *)(vars + 0x10) * 0.00825f;
            packet.m[j].z += *(f32 *)(vars + 0x10) * 0.15f;
            vec_rotate_by_matrix(&packet.m[j], &packet.m[j], (u8 *)moby + 0xC0);
            packet.m[j].x += ((f32 *)(moby + 0x10))[0];
            packet.m[j].y += ((f32 *)(moby + 0x10))[1];
            packet.m[j].z += ((f32 *)(moby + 0x10))[2];
            vec_add_ba(&centre, &centre, &packet.m[j]);
        }
        vec_scale_003937E8(&centre, &centre, 0.25f);
        quad_centre = centre;
        vec_sub_ba(&view_dir, &centre, &camera_transform_003937E8);
        vec_set_length(&view_dir, &view_dir, 1.0f);
        vec_sub_ab(&edge_a, &packet.m[2], &packet.m[0]);
        vec_sub_ab(&edge_b, &packet.m[2], &packet.m[1]);
        vec3_cross_003937E8(&centre, &edge_a, &edge_b);
        vec_set_length(&centre, &centre, 1.0f);
        if (0.0f < vec3_dot_003937E8(&view_dir, &centre)) {
            flame = D_L01_001E2020_003937E8[i];
            if (flame == 0) {
                if (moby[0x20] != 6) {
                    D_L01_001E2020_003937E8[i] = flame_particle_allocate_003937E8(dread_flame_emitter_003937E8, 1, 0.0f, 0.0f, &quad_centre);
                }
            } else if (*(s32 *)(flame + 0x7C) == 0) {
                if (moby[0x20] != 6) {
                    D_L01_001E2020_003937E8[i] = flame_particle_allocate_003937E8(dread_flame_emitter_003937E8, 1, 0.0f, 0.0f, &quad_centre);
                } else {
                    D_L01_001E2020_003937E8[i] = 0;
                }
            }
            if (D_L01_001E2020_003937E8[i] != 0) {
                *(vu0_v4 *)D_L01_001E2020_003937E8[i] = quad_centre;
            }
            fx_quad_draw(&packet, 0, 0);
        }
    }
}
/* localdecomp:end func_L01_003937E8 */

/* localdecomp:start func_L01_00393C80 */
#include "vu0.h"
extern u8 *dread_flame_emitter;
/* Claims the free shared effect record for owner with the given lifetime, position, axis and
   radius, then spawns 48 flames spread evenly in a circle around the axis. */
void dread_flame_emitter_start(u8 *owner, s32 duration, QuadwordVector *position, QuadwordVector *axis, f32 radius) {
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(f32 *, f32 *, f32 *);
    extern f32 rand_angle(void);
    extern u8 *flame_particle_allocate(void *, s32, f32, f32, void *);
    extern f32 angle_add(f32, f32);
    QuadwordVector ahead;
    u8 *records = dread_flame_emitter;
    s32 i = 0, j;
    f32 angle;
    for (i = 0; i <= 0; i++) {
        u8 *record = records + i * 0x50;
        if (*(u8 **)(record + 0x30) == 0) {
            *(u8 **)(record + 0x30) = owner;
            *(s32 *)(record + 0x34) = duration;
            *(f32 *)(record + 0x3C) = radius;
            *(s32 *)(record + 0x38) = 0;
            *(s128 *)record = axis->q;
            *(s128 *)(record + 0x20) = position->q;
            *(f32 *)(record + 0x28) = *(f32 *)(owner + 0x18);
            vec_set_length(&ahead, axis, 2.0f);
            vec_add_ab(&ahead, &ahead, record + 0x20);
            vec3_cross((f32 *)(record + 0x10), (f32 *)(record + 0x20), ahead.f);
            angle = rand_angle();
            for (j = 47; j >= 0; j--) {
                flame_particle_allocate(record, 2, angle, 0.0f, 0);
                angle = angle_add(angle, 0.13368479907512665f);
            }
            *(s32 *)(record + 0x40) = 0;
            *(s32 *)(record + 0x44) = 0;
            return;
        }
    }
}
/* localdecomp:end func_L01_00393C80 */

/* localdecomp:start func_L01_00393DA8 */
extern u8 *dread_flame_emitter;
extern s32 timer_tick(void *);
extern s32 func_0013D3E0(void);
extern u8 *flame_particle_allocate(void *, s32, f32, f32, void *);
extern void dread_flame_particles_update(void *);

/* Per-frame update of the flame emitter owned by the moby: spawns two flames every other frame
   on average until its timer ends, frees it once no particles remain, and updates the particles. */
void dread_flame_emitter_update(s32 moby) {
    s32 i;
    for (i = 0; i < 1; i++) {
        u8 *record = (u8 *)(i * 80 + (s32)dread_flame_emitter);
        if (*(s32 *)(record + 48) == moby) {
            if (timer_tick(record + 52) != 0) {
                if (*(s32 *)(record + 56) == 0) {
                    *(s32 *)(record + 48) = 0;
                }
            } else if (!(func_0013D3E0() & 1)) {
                flame_particle_allocate(record, 0, 0.0f, 0.0f, 0);
                flame_particle_allocate(record, 0, 0.0f, 0.0f, 0);
            }
            dread_flame_particles_update(record);
        }
    }
}
/* localdecomp:end func_L01_00393DA8 */

/* localdecomp:start func_L01_00393E90 */
extern void func_L01_003946B8(s32 id);
extern u8 *dread_flame_emitter;
/* Draws the flames of the shared effect record owned by the moby. */
void dread_blast_flames_draw(s32 moby) {
    s32 i;
    for (i = 0; i < 1; i++) {
        if ((*(ExplosionEmitterEntry * *)&dread_flame_emitter)[i].id == moby) ((void (*)(ExplosionEmitterEntry *))func_L01_003946B8)(&(*(ExplosionEmitterEntry * *)&dread_flame_emitter)[i]);
    }
}
/* localdecomp:end func_L01_00393E90 */

/* localdecomp:start func_L01_00393EF8 */
#include "vu0.h"
typedef vu0_v4 V_00393EF8;
typedef vu0_q Q_00393EF8;
typedef struct { V_00393EF8 axis,side,pos; char p30[8]; int particle_count; float radius; int circle_count,point_count; } FlameEmitter;
typedef struct { V_00393EF8 pos,dir; float f20,speed,f28,f2c,spin_end,angle,rise_start,rise,rise_end,size_start,size,size_end; int f50,timer,duration,alpha_start,alpha,color_start,color,color_end,blend,state,kind; FlameEmitter *owner; } FlameParticle;
extern FlameParticle *dread_flame_particles_00393EF8;
__asm__(".extern D_L01_001E201C_00393EF8, 16");
extern int rand_int(int,int);
extern float rand_angle(void),rand_range(float,float),rand_range_signed(float,float);
extern void vec_rotate_axis(void *,void *,void *,float),vec_set_length(void *,void *,float);

/* Takes the first free of 300 flame particles for an emitter and initializes it: kind 0 on a
   random point of the circle, kind 1 at the given point, kind 2 at the given angle on the
   circle. Returns it, or 0 when none is free or the emitter has 139 of that kind. */
u8 *flame_particle_allocate(void *emitter_ptr,s32 kind,f32 angle,f32 unused,void *point_ptr) {
    FlameEmitter *emitter=emitter_ptr;
    V_00393EF8 *point=point_ptr;
    V_00393EF8 offset,side_offset;
    int i,c0,c1,c2;
    FlameParticle *particle;
    for(i=0;i<300;i++) {
        if(dread_flame_particles_00393EF8[i].owner)continue;
        switch(kind) {
        case 0:
            if(++emitter->circle_count==140) {emitter->circle_count--;return 0;}
            break;
        case 1:
            if(++emitter->point_count==140) {emitter->point_count--;return 0;}
            break;
        }
        particle=&dread_flame_particles_00393EF8[i];
        particle->owner=emitter;
        emitter->particle_count++;
        particle->alpha_start=particle->alpha=rand_int(95,127);particle->kind=kind;
        if(kind==0) {
            vec_rotate_axis(&particle->dir,&emitter->side,&emitter->axis,rand_angle());
            particle->rise=particle->rise_start=emitter->radius*rand_range(0,1.25f);
            particle->rise_end=0;
            c0=rand_int(0,13);
            particle->color_end=(c0<<16)+(c0<<8)+c0;
            particle->size=particle->size_start=rand_range(0.25f,0.35f);
            particle->size_end=rand_range(0.75f,1);
            particle->speed=0;
            particle->duration=particle->timer=rand_int(83,100);
            *(Q_00393EF8*)&particle->pos=*(Q_00393EF8*)&particle->owner->pos;
            vec_set_length(&offset,&particle->dir,rand_range(0.15f,0.75f));
            vec_add_ab(&particle->pos,&offset,&particle->pos);
            particle->blend=2;particle->spin_end=0;
        } else if(kind==1) {
            vec_rotate_axis(&particle->dir,&emitter->side,&emitter->axis,rand_angle());
            particle->rise_end=particle->rise=particle->rise_start=0.0f;
            c1=rand_int(0,13);
            particle->color_end=(c1<<16)+(c1<<8)+c1;
            particle->size=particle->size_start=rand_range(0.25f,0.5f);
            particle->size_end=rand_range(1,1.5f);
            particle->speed=rand_range(0.080000006f,0.10000001f);
            particle->duration=particle->timer=rand_int(83,100);
            *(Q_00393EF8*)&particle->pos=*(Q_00393EF8*)point;particle->blend=2;particle->spin_end=0;
        } else if(kind==2) {
            vec_rotate_axis(&particle->dir,&emitter->side,&emitter->axis,angle);
            particle->rise_end=particle->rise=particle->rise_start=0.0f;
            c2=rand_int(1,10);
            particle->color_end=(c2<<16)+(c2<<8)+c2;
            particle->size=particle->size_start=rand_range(0.15f,0.25f)*0.5f;
            particle->size_end=rand_range(0.5f,0.8f)*1.15f;
            particle->speed=0.07000001f;
            particle->duration=particle->timer=75;
            vec_set_length(&offset,particle->owner,0.2f);
            vec_add_ba(&particle->pos,&particle->owner->pos,&offset);
            vec_set_length(&side_offset,&particle->dir,0.75f);
            vec_add_ab(&particle->pos,&side_offset,&particle->pos);
            particle->spin_end=rand_range_signed(0.06283186f,0.12566371f);
            particle->blend=kind;
        }
        particle->color=particle->color_start=0x103080;
        particle->f20=0.00080000004f;
        particle->f2c=particle->f28=rand_range_signed(0.37699115f,0.4276057f);
        particle->angle=rand_angle();
        particle->state=0;
        return (u8 *)particle;
    }
    return 0;
}
/* localdecomp:end func_L01_00393EF8 */

/* localdecomp:start func_L01_00394390 */
#include "vu0.h"
typedef struct {
    vu0_v4 pos, velocity;
    f32 f20,scale,spin_start,spin,spin_end,angle,rise_start,rise,rise_end,size_start,size,size_end;
    s32 f50,timer,duration,alpha_start,alpha,color_start,color,color_end,blend,state,kind;
    u8 *owner;
} Particle_00394390;
extern ExplosionSpriteParticle *dread_flame_particles;
/* Updates the flame particles of one emitter: interpolates color, spin, rise and size over each
   phase, moves them along their velocity and the gravity up axis, switches them to fading when
   the blast is ending, and frees the finished ones. */
void dread_flame_particles_update(void *emitter) {
    extern f32 float_squared(f32);
    extern f32 quad_ease_out(f32);
    extern void vec_set_length(void *,void *,f32);
    extern s32 colour_lerp(s32,s32,f32);
    extern void gravity_direction(void *,void *,s32);
    extern f32 angle_add(f32,f32);
    extern s32 rand_int(s32,s32);
    extern s32 timer_tick(void *);
    vu0_v4 travel,up,rise_step;
    s32 i;

    qzero(&travel);
    for(i=0;i<300;i++) {
        Particle_00394390 *particle=(Particle_00394390 *)((i<<7)+(s32)dread_flame_particles);
        u8 *blast,*blast_vars;
        f32 progress;
        s32 active;
        s32 one=1;
        if(particle->owner!=emitter) continue;
        progress=1.0f-(f32)particle->timer/(f32)particle->duration;
        if(particle->state==0) goto interpolate;
        else if(particle->state==one) {
            particle->alpha=(s32)((f32)particle->alpha_start-(f32)particle->alpha_start*float_squared(progress));
            if(particle->kind==2) goto plain_scale;
interpolate:
            particle->color=colour_lerp(particle->color_start,particle->color_end,progress);
            particle->spin=particle->spin_start+(particle->spin_end-particle->spin_start)*progress;
            particle->rise=particle->rise_start+(particle->rise_end-particle->rise_start)*progress;
            particle->size=particle->size_start+(particle->size_end-particle->size_start)*progress;
            { void *velocity=&particle->velocity; f32 factor=quad_ease_out(progress); vec_set_length(&travel,velocity,particle->scale*factor); }
            goto update;
plain_scale:
            vec_set_length(&travel,&particle->velocity,particle->scale);
        }
update:
        gravity_direction(*(u8 **)((u8 *)emitter+0x30)+0x10,&up,1);
        active=1;
        vec_set_length(&rise_step,&up,particle->rise);
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(particle->pos) : "m"(particle->pos),"m"(rise_step) : "vf1","vf2");
        if(particle->kind!=1) {
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(particle->pos) : "m"(travel),"m"(particle->pos) : "vf1","vf2");
        }
        blast=*(u8 **)(particle->owner+0x30);
        blast_vars=*(u8 **)(blast+0x68);
        particle->angle=angle_add(particle->angle,particle->spin);
        if(blast[0x20]==2 && *(s32 *)(blast_vars+0x14)<32 && particle->kind!=2) {
            s32 n;
            particle->state=active;
            n=(rand_int(30,45)*5+2)/6;
            particle->size_start=particle->size;
            particle->color_start=particle->color;
            particle->rise_start=particle->rise;
            particle->alpha_start=particle->alpha;
            particle->spin_start=particle->spin;
            particle->timer=n; particle->duration=n;
        }
        if(timer_tick(&particle->timer)) {
            if(particle->state==0) {
                s32 n;
                particle->state=one;
                if(particle->kind==one) { particle->duration=25;particle->timer=25; }
                else { particle->duration=46;particle->timer=46; }
            } else if(particle->alpha>0) {
                particle->state=2;particle->alpha--;
            } else {
                (*(s32 *)(particle->owner+0x38))--;
                if(particle->kind==0) goto dec0;
                if(particle->kind==one) goto dec1;
                goto clear;
dec0:
                (*(s32 *)(particle->owner+0x40))--;
                goto clear;
dec1:
                (*(s32 *)(particle->owner+0x44))--;
clear:
                particle->owner=0;
            }
        }
    }
}
/* localdecomp:end func_L01_00394390 */

/* localdecomp:start func_L01_003946B8 */

extern ExplosionSpriteParticle *dread_flame_particles;
extern void func_L01_00394828(ExplosionSpriteParticle *a0, f32 f12, s32 a1, s32 a2, f32 f13, s32 a3, s32 t0, f32 f14);

/* Draws every flame particle belonging to the emitter, using texture 46. */
void func_L01_003946B8(s32 emitter) {
    s32 i;
    ExplosionSpriteParticle *particle;
    for (i = 0; i < 300; i++) {
        if (dread_flame_particles[i].owner == emitter) {
            particle = &dread_flame_particles[i];
            func_L01_00394828(particle, particle->size, particle->color, particle->alpha, particle->angle, 46, particle->blend, 0.25f);
        }
    }
}
/* localdecomp:end func_L01_003946B8 */

/* localdecomp:start func_L01_00394738 */
/* Fills a quad draw packet with a unit square standing in the y-z plane, its texture coordinates
   and the default render settings. */
void flame_quad_packet_init(u8 *packet)
{
    *(unsigned long *)(packet + 128) = 0xFF9000000260;
    *(unsigned long *)(packet + 112) = 0;
    *(f32 *)(packet + 80) = 0.0f;
    *(f32 *)(packet + 84) = 0.0f;
    *(f32 *)(packet + 88) = 1.0f;
    *(f32 *)(packet + 92) = 0.0f;
    *(f32 *)(packet + 96) = 0.0f;
    *(f32 *)(packet + 100) = 1.0f;
    *(f32 *)(packet + 104) = 1.0f;
    *(f32 *)(packet + 108) = 1.0f;
    *(f32 *)(packet + 8) = -1.0f;
    *(f32 *)(packet + 24) = 1.0f;
    *(f32 *)(packet + 40) = -1.0f;
    *(f32 *)(packet + 56) = 1.0f;
    *(f32 *)(packet + 4) = -1.0f;
    *(f32 *)(packet + 36) = 1.0f;
    *(f32 *)(packet + 52) = 1.0f;
    *(f32 *)(packet + 0) = 0.0f;
    *(f32 *)(packet + 16) = 0.0f;
    *(f32 *)(packet + 32) = 0.0f;
    *(f32 *)(packet + 48) = 0.0f;
    *(f32 *)(packet + 12) = 1.0f;
    *(f32 *)(packet + 28) = 1.0f;
    *(f32 *)(packet + 20) = -1.0f;
    *(f32 *)(packet + 44) = 1.0f;
    *(f32 *)(packet + 60) = 1.0f;
}
/* localdecomp:end func_L01_00394738 */

/* localdecomp:start func_L01_003947C0 */
extern void vec_scale(f32 *, f32 *, f32);
/* Scales the four vectors of a quad (16 floats) by s. */
void flame_quad_scale(f32 *corners, f32 scale) {
    vec_scale(corners, corners, scale);
    vec_scale(corners + 4, corners + 4, scale);
    vec_scale(corners + 8, corners + 8, scale);
    vec_scale(corners + 12, corners + 12, scale);
}
/* localdecomp:end func_L01_003947C0 */

/* localdecomp:start func_L01_00394828 */
#include "vu0.h"

typedef struct {
    f32 m[16];
    u32 c40[4];
    u8 pad50[0x70 - 0x50];
    unsigned long d70;
    unsigned long d78;
    unsigned long d80;
    unsigned long d88;
} FlameQuadPacket;

extern f32 camera_transform_00394828[];
extern void flame_quad_packet_init_00394828(u8 *);
extern unsigned long fx_tex0(s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void matrix_from_angles(f32 *, f32 *);
extern void vec_set_length(void *dst, void *src, f32 s);
extern void flame_quad_scale_00394828(f32 *m, f32 s);
extern void fx_quad_draw(void *, f32 *, s32);

/* Draws one flame particle as a camera-facing textured quad with the given size, color, alpha,
   roll angle, texture and blend mode, pulled toward the camera by camera_pull. */
void func_L01_00394828(ExplosionSpriteParticle *particle, f32 size, s32 colour, s32 alpha, f32 angle, s32 texture, s32 blend, f32 camera_pull) {
    FlameQuadPacket packet;
    f32 matrix[16];
    f32 angles[4];
    vu0_v4 toward_camera;
    u32 rgba;
    f32 *position = (f32 *)particle;

    flame_quad_packet_init_00394828((u8 *)&packet);
    packet.d78 = fx_tex0(texture);
    packet.d80 = 0xFF9000000260L;
    packet.d88 = ((long)blend << 2) | 0x8000000040L;
    packet.d70 = 0;
    rgba = colour + (alpha << 24);
    packet.c40[3] = rgba;
    packet.c40[2] = rgba;
    packet.c40[1] = rgba;
    packet.c40[0] = rgba;
    angles[3] = 0.0f;
    angles[2] = fast_atan2(camera_transform_00394828[0] - position[0], camera_transform_00394828[1] - position[1]);
    angles[1] = -fast_atan2(vec_distance_xy(particle, camera_transform_00394828), camera_transform_00394828[2] - position[2]);
    angles[0] = angle;
    matrix_from_angles(matrix, angles);
    vec_sub_ba(&toward_camera, camera_transform_00394828, particle);
    vec_set_length(&toward_camera, &toward_camera, camera_pull);
    matrix[12] = position[0] + toward_camera.x;
    matrix[13] = position[1] + toward_camera.y;
    matrix[14] = position[2] + toward_camera.z;
    matrix[15] = 1.0f;
    flame_quad_scale_00394828(packet.m, size);
    fx_quad_draw(&packet, matrix, 0);
}
/* localdecomp:end func_L01_00394828 */

/* localdecomp:start func_L01_003949E8 */
typedef struct { s128 direction; s128 origin; u8 pad20[0x10]; f32 random; s32 timer; s32 owner; f32 value; s32 kind; s32 zero44; s32 zero48; s32 effect; } WhipShockWaveVars;
typedef struct { u8 pad0[0x10]; s128 position; u8 state; u8 pad21[0xf]; u8 update; u8 pad31; u16 distance; u16 flags; u8 pad36[0x32]; WhipShockWaveVars *vars; u8 pad6c[0x2c]; s32 zero98; } WhipShockWaveMoby;
extern void *moby_spawn(s32 class_id, s32 flags);
extern f32 rand_angle(void);
extern s32 projectile_curve_acquire(void *moby, void *a1, f32 a2, f32 a3, f32 a4);
extern void moby_sounds_stop(void *, s32);
/* Spawns the Plasma Whip's V4 shock wave (class 0x1890) at position, heading along direction,
   and stores its owner, damage and kind. */
WhipShockWaveMoby *whip_shock_wave_spawn(s32 owner, s128 *position, s128 *direction, f32 damage, s32 kind, s32 unused) {
    WhipShockWaveMoby *wave = moby_spawn(0x1890, 0x80);

    if (wave) {
        WhipShockWaveVars *vars;

        wave->state = 0;
        wave->distance = 255;
        wave->update = 255;
        vars = wave->vars;
        wave->position = *position;
        vars->direction = *direction;
        vars->kind = kind;
        vars->owner = owner;
        vars->random = rand_angle();
        vars->value = damage;
        vars->timer = 0;
        vars->zero44 = 0;
        vars->zero48 = 0;
        vars->origin = *position;
        vars->effect = projectile_curve_acquire(wave, 0, 1.0f, 1.0f, 1.0f);
        wave->zero98 = 0;
        wave->flags |= 0x41;
        wave->flags &= 0xefff;
        moby_sounds_stop(wave, 1);
    }
    return wave;
}
/* localdecomp:end func_L01_003949E8 */

/* localdecomp:start func_L01_00394AF0 */
#include "vu0.h"
extern s32 frame_counter;
extern u8 arcing_shot_weapon_row[];
extern u8 weapon_table_l01_00394AF0[][240];
typedef struct { u8 pad[0x20]; f32 strength; s32 pad24; s32 frames, timer; } CameraShakeRecord;
extern CameraShakeRecord camera_transform_00394AF0;
extern s32 level_custom_gravity;
extern vu0_q coll_hit_point_l01;
/* Update of the Plasma Whip's V4 shock wave: it flies forward and, every third frame after the
   first eight, casts downward and sets off an explosion where it hits; it ends after 34 frames
   or outside the level. */
void whip_shock_wave_update(u8 *moby) {
    extern s32 hero_ground_carry_check(void *);
    extern void vec_copy_unless_flag(void *, void *);
    extern void projectile_curve_update(s32, void *, s32);
    extern void projectile_curve_release(s32);
    extern void vec_set_length(void *, void *, f32);
    extern void gravity_up(void *, void *);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern void whip_wave_dark_puffs(void *);
    extern void explosion_spawn_00394AF0(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern void ball_damage_pushed_00394AF0(void *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern s32 collision_hit_material(void);
    extern void whip_wave_rocks(void *, s32);
    extern f32 rand_range(f32, f32);
    extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
    extern void moby_set_colour(void *, s32, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    extern void moby_remove(u8 *);
    vu0_v4 ray, delta, origin;
    vu0_q impact;
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 old_frames, weapon_type, cheap, small, surface, frame_phase, frames;
    u8 (*weapon_rows)[0xF0];
    vu0_v4 *position;
    u8 *spawned;
    if (hero_ground_carry_check(moby)) vec_copy_unless_flag(moby + 0x10, moby + 0x10);
    switch (moby[0x20]) {
    case 0:
        projectile_curve_update(*(s32 *)(vars + 0x4C), vars, 0);
        vec_add_ab((vu0_v4 *)(moby + 0x10), vars, moby + 0x10);
        frame_phase = frame_counter % 3;
        position = (vu0_v4 *)(moby + 0x10);
        old_frames = *(s32 *)(vars + 0x34);
        frames = old_frames + 1;
        *(s32 *)(vars + 0x34) = frames;
        if (frame_phase == 0 && frames >= 9) {
            if ((u32)(old_frames - 9) < 2) {
                camera_transform_00394AF0.strength = 0.45f;
                camera_transform_00394AF0.frames = 21;
                camera_transform_00394AF0.timer = 0;
            }
            weapon_rows = weapon_table_l01_00394AF0;
            weapon_type = weapon_rows[arcing_shot_weapon_row[0]][1];
            gravity_up(position, &ray);
            vec_set_length(&ray, &ray, -10.0f);
            vec_set_length(&delta, vars, -6.0f);
            vec_add_ba(&origin, &delta, moby + 0x10);
            vec_add_ab(&ray, &ray, &origin);
            if (coll_line(&origin, &ray, 0, moby, 0)) {
                impact = coll_hit_point_l01;
                small = weapon_type < 4;
                cheap = level_custom_gravity == 0;
                if (!small) {
                    whip_wave_dark_puffs(&impact);
                    explosion_spawn_00394AF0(&impact, 0.5f, 0, 2, 2, 2, 5, 2, 0, 0.0f, 0.0f, 2.0f, cheap, 0, 0, 0, 0, 0, 0x10000, 0, 0x00FF2E10, 0x00FF8020, 0x00FF7F40, 0x00FF3020, 0x00FF8F5F, 0x00FF8020, 0x7FFF3030, 0x28FF8020, 0x00FF8040, 0);
                    ball_damage_pushed_00394AF0(moby, &impact, 0x210000, 0, 1, 0, 2.0f, *(f32 *)(vars + 0x3C) * 0.5f, 0.5f);
                } else {
                    explosion_spawn_00394AF0(&impact, 0.5f, 0, 2, 2, 2, 5, 2, 0, 0.0f, 0.0f, 2.0f, cheap, 0, 0, 0, 0, 0, 0x10000, 0, 0x00FF2E10, 0x00FF8020, 0x00FF7F40, 0x00FF3020, 0x00FF8F5F, 0x00FF8020, 0x7FFF3030, 0x28FF8020, 0x00FF8040, 0);
                    ball_damage_pushed_00394AF0(moby, &impact, 0x210000, 0, 1, 0, 2.0f, *(f32 *)(vars + 0x3C) * 0.5f, 0.5f);
                }
                surface = collision_hit_material();
                if ((u32)surface >= 2 && surface != 11) whip_wave_rocks(&impact, !small);
                spawned = fx_ring_spawn_level(&impact, 5, rand_range(3.5f, 4.5f), 1.04f);
                if (spawned) {
                    if (!small) moby_set_colour(spawned, 64, 16, 255);
                    else moby_set_colour(spawned, 16, 16, 255);
                }
            }
        }
        if (*(s32 *)(vars + 0x34) >= 34 || *(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f ||
            *(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f ||
            *(f32 *)(moby + 0x18) < 2.0f || *(f32 *)(moby + 0x18) > 1021.0f) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        projectile_curve_release(*(s32 *)(vars + 0x4C));
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L01_00394AF0 */

/* localdecomp:start func_L01_00395020 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_395020;
typedef struct { u8 pad0[0xD4]; u8 *puff_tex; u8 pad1[0x184 - 0xD8]; u8 *rock_tex; } ParticleTextureView;
extern f32 whip_wave_puff_size_min;
__asm__(".extern D_L01_001DE088, 4");
extern f32 whip_wave_puff_size_max;
__asm__(".extern D_L01_001DE08C, 4");
extern ParticleTextureView particle_type_textures_00395020;
extern s32 level_current;
extern void vec_random_direction_length(V4_395020 *v, f32 a, f32 b);
extern f32 rand_range(f32 a, f32 b);
extern f32 rand_range_signed(f32 a, f32 b);
extern s32 rand_below(s32 a);
extern u8 *particle_spawn_sprite(void *pos, V4_395020 *vel, s32 life, s32 col, s32 d, s32 e, s32 f, f32 a, f32 b, f32 c, s32 g);

/* whip_wave_dark_puffs: four casts of black then violet puffs from the V5 shock wave */
void whip_wave_dark_puffs(void *pos) {
    V4_395020 velocity;
    f32 up, size, scale;
    s32 i, d;
    u8 *puff;

    for (i = 3; i >= 0; i--) {
        vec_random_direction_length(&velocity, 0.0300000012f, 0.0800000057f);
        up = velocity.z;
        up = fabs_asm(up);
        up += rand_range(1.0f, 3.0f) * 0.0200000014156f;
        velocity.z = up;
        size = rand_range(whip_wave_puff_size_min, whip_wave_puff_size_max);
        rand_below(3);
        switch (level_current) {
        case 0x29: rand_below(3); break;
        case 0x2A: rand_below(3); break;
        }
        scale = 1.25f;
        d = (s32)rand_range_signed(2.0f, 3.0f);
        puff = particle_spawn_sprite(pos, &velocity, 0x32, 0, d, 0x7F, 0x7F,
                              rand_range(0.800000011921f, scale) * 210000.0f * size, size * 2100.0f, 0.00624000048f, 6);
        if (puff != 0) {
            puff[3] = 0x44;
            puff[2] = particle_type_textures_00395020.puff_tex[0];
        }
        d = (s32)rand_range_signed(2.0f, 3.0f);
        puff = particle_spawn_sprite(pos, &velocity, 0x32, 0x7C0030, d, 0x30, 0x30,
                              rand_range(0.800000011921f, scale) * 210000.0f * scale * size, size * 4200.0f, 0.00624000048f, 0);
        if (puff != 0) {
            puff[3] = 0x44;
            puff[2] = particle_type_textures_00395020.puff_tex[0];
        }
    }
}
/* localdecomp:end func_L01_00395020 */

/* localdecomp:start func_L01_00395288 */
extern ParticleTextureView particle_type_textures_00395288;
extern s32 whip_wave_rock_count;
__asm__(".extern D_L01_001DE090, 4");
extern f32 whip_wave_rock_speed_max;
__asm__(".extern D_L01_001DE094, 4");
extern f32 whip_wave_rock_rise_min;
__asm__(".extern D_L01_001DE098, 4");
extern f32 whip_wave_rock_rise_max;
__asm__(".extern D_L01_001DE09C, 4");
extern s32 rand_int(s32 a, s32 b);

/* whip_wave_rocks: two 0x61 rocks thrown up where the whip's V4 shock wave casts onto some ground materials */
void whip_wave_rocks(void *pos, s32 high) {
    V4_395020 velocity;
    f32 size;
    s32 i, col_a, col_b, pick;
    u8 *rock;

    for (i = 0; i < whip_wave_rock_count; i++) {
        if (high == 0) {
            vec_random_direction_length(&velocity, 0.0200000014156f, whip_wave_rock_speed_max * 0.0200000014156f);
            velocity.z = fabs_asm(velocity.z) + rand_range(whip_wave_rock_rise_min, whip_wave_rock_rise_max) * 0.0200000014156f;
        } else {
            vec_random_direction_length(&velocity, 0.0200000014156f, 0.0500000044703f);
            velocity.z = fabs_asm(velocity.z) + rand_range(7.0f, 10.5f) * 0.0200000014156f;
        }
        size = rand_range(0.0599999986589f, 0.219999998808f);
        rand_below(3);
        if (level_current == 0x29) {
            pick = rand_below(3);
            col_a = 0x5A523E; col_b = 0x605129;
        } else {
            pick = rand_below(3);
            col_a = 0x273538; col_b = 0x263438;
        }
        if (pick != 0) col_a = col_b;
        rock = particle_spawn_sprite(pos, &velocity, (rand_int(90, 150) * 5 + 2) / 6, col_a, -2, 0x7F, 0x7F, size * 210000.0f, size * 210000.0f, 0.00624000048f, 0);
        if (rock != 0) {
            u8 tex = particle_type_textures_00395288.rock_tex[rand_below(3) + 10];
            rock[3] = 0x44;
            rock[2] = tex;
        }
    }
}
/* localdecomp:end func_L01_00395288 */

LINKER_REMNANT("asm/levels", func_L01_00395480);

/* localdecomp:start func_L01_00395498 */
/* Rounds n up to a multiple of 16. */
s32 comet_buffer_align16(s32 value) {
    s32 alignment = 16;
    if (value % alignment != 0) {
        value = ((s32)((f32)value / (f32)alignment) + 1) * alignment;
    }
    return value;
}
/* localdecomp:end func_L01_00395498 */

/* localdecomp:start func_L01_003954E0 */
#include "vu0.h"
typedef struct {
    vu0_v4 vel;                 /* 0x00 */
    vu0_v4 trail[3];            /* 0x10 */
    vu0_v4 normal;              /* 0x40 */
    s32 timer;                  /* 0x50 */
    f32 angle;                  /* 0x54 */
    f32 angle_step;             /* 0x58 */
    s32 f5C;
    s32 slot;                   /* 0x60 */
    s32 owner_class;            /* 0x64 */
    s32 curve_slot;             /* 0x68 */
    s32 stuck;                  /* 0x6C */
    s32 mode;                   /* 0x70 */
    void *target;               /* 0x74 */
} AgentCometVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;                 /* 0x10 */
    u8 state;                   /* 0x20 */
    u8 pad21[0x2C - 0x21];
    f32 f2C;                    /* 0x2C */
    u8 pad30[4];
    u16 flags;                  /* 0x34 */
    u8 pad36[0x68 - 0x36];
    AgentCometVars *vars;            /* 0x68 */
    u8 pad6C[0x78 - 0x6C];
    s32 color;                  /* 0x78 */
    u8 pad7C[0xB8 - 0x7C];
    s32 fB8;                    /* 0xB8 */
    u8 padBC[4];
    u8 fC0[0x10];               /* 0xC0 */
} AgentCometMoby;
typedef struct {
    u8 pad0[0x18];
    u8 *obj;                    /* 0x18 */
    u8 pad1C[4];
    vu0_v4 pos;                 /* 0x20 */
    u8 pad30[0x10];
    vu0_v4 normal;              /* 0x40 */
} Hit_3954E0;
typedef struct { u8 pad0[0x6C]; f32 damage; u8 pad70[0xF0 - 0x70]; } WeaponDamageRow;
typedef struct {
    vu0_v4 dir;                 /* 0x00 */
    u8 f10[0x18 - 0x10];
    s8 kind;                    /* 0x18 */
    u8 one;                     /* 0x19 */
    u16 type;                   /* 0x1A */
    u8 pad1C[4];
    s32 f20;                    /* 0x20 */
} CometHitRecord;
extern Hit_3954E0 coll_result;
extern WeaponDamageRow weapon_table_l01[];
extern u8 item_weapon_rows[];
extern u8 zero_vector;
extern f32 agent_comet_gravity;
__asm__(".extern D_L01_001DE0C4, 4");
extern void agent_comet_draw_callback(void *);
extern void projectile_curve_update(s32, void *, s32);
extern void target_mark_draw(void *, void *, s32);
extern void projectile_gravity(void *, void *, f32);
extern void aim_bend_to_point(void *, void *, f32, f32, f32);
extern void projectile_curve_release(s32);
extern void draw_callback_add(void *, void *);
extern f32 vec_length();
extern void vec3_lerp(void *, void *, void *, f32);
extern f32 angle_add(f32, f32);
typedef struct { u8 pad0[0x16B0]; s32 f16B0; } G_3954E0;
extern G_3954E0 hero_003954E0;
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void ball_damage_pushed(void *, void *, f32, f32, f32, s32, s32, s32, s32);
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void particle_spawn_spark(void *, void *, s32, f32, f32);
extern void comet_end_fx(void *, s32, void *, void *, f32);
extern u8 *particle_spawn_smoke(void *, s32, void *, u32, f32, f32, f32, f32, s32);
extern void particle_spawn_packed_frames(void *, void *, void *, s32, s32, s32, s32, s32, f32, s32, s32);
extern void agent_comet_glow_draw(void *, u32, f32, s32, f32, s32, s32, void *);

/* Update of the agents' comet. In flight it falls, homes on its target and trails smoke and
   sparks; on hitting something or a moby it deals damage and explodes, then lingers as a glow
   for 12 frames before it is deleted. */
void agent_comet_update(AgentCometMoby *self) {
    AgentCometVars *vars = self->vars;
    u8 *hit_moby;
    vu0_v4 *position;
    vu0_v4 old_position;         /* 0x90 */
    vu0_v4 to_target;          /* 0xA0 */
    vu0_v4 step;        /* 0xB0 */
    union { vu0_v4 v; s32 i[4]; } c0;  /* 0xC0 */
    vu0_v4 d0;          /* 0xD0 */
    CometHitRecord info;/* 0xE0 */
    vu0_v4 v110;        /* 0x110 */
    s32 i, k, n, shade, hit;
    f32 f;
    u8 *particle, *particle_data;

    if (self->state != 0) {
        vec_copy_unless_flag(&self->pos, &self->pos);
        for (i = 0; i < 3; i++) {
            vec_copy_unless_flag(&vars->trail[i], &vars->trail[i]);
        }
    }

    switch (self->state) {
    case 0:
        for (i = 0; i < 3; i++) {
            *(vu0_q *)&vars->trail[i] = *(vu0_q *)&self->pos;
        }
        self->state = 1;
        if (hero_003954E0.f16B0 != 0) {
            aim_bend_to_point(vars, &self->pos, vec_length(vars), 30.0f, 1.39626336f);
        }
    case 1:

        {
            vu0_v4 *pos = &self->pos;
            old_position = *pos;
        }
        projectile_curve_update(vars->curve_slot, vars, 0);
        vec_add_ab(&self->pos, &self->pos, &vars->vel);
        if (vars->target != 0) {
            target_mark_draw(&c0.v, vars->target, 0);
            vec_sub_ba(&to_target, &c0.v, &self->pos);
            vec_set_length(&step, &to_target, 0.300000012f);
            vec_add_ab(&self->pos, &self->pos, &step);
        }
        vec_copy_unless_flag(&self->pos, &self->pos);
        projectile_gravity(&self->pos, vars, agent_comet_gravity * 0.000400000019f);
        for (i = 2; i > 0; i--) {
            vec3_lerp(&vars->trail[i], &vars->trail[i], &vars->trail[i - 1], 0.200000003f);
        }
        *(vu0_q *)&vars->trail[0] = *(vu0_q *)&self->pos;
        vars->angle = angle_add(vars->angle, vars->angle_step);
        qzero(&to_target);
        to_target.y = vars->angle * 0.5f;
        to_target.x = vars->angle * 0.25f;
        to_target.z = vars->angle * 0.375f;
        mat3_from_euler_vu0(self->fC0, (u8 *)&to_target);
        shade = rand_int(0x7F, 0xFF);
        self->color = ((shade << 16) + (shade << 8) + shade) | 0x7F000000;
        vec_scale((f32 *)&step, (f32 *)vars, -0.125f);
        if (func_0013D3E0() % 10 == 0) {
            qzero(&d0);
            c0.v.x = self->pos.x + rand_range(-0.150000006f, 0.150000006f);
            c0.v.y = self->pos.y + rand_range(-0.150000006f, 0.150000006f);
            c0.v.z = self->pos.z + rand_range(-0.150000006f, 0.150000006f);
            d0.x = rand_range(-0.0250000004f, 0.0250000004f);
            d0.y = rand_range(-0.0250000004f, 0.0250000004f);
            d0.z = rand_range(0.0f, 0.0250000004f);
            vec_set_length(&d0, &d0, 0.0500000007f);
            particle_spawn_spark(&c0.v, &d0, 0, -1.0f, 0.0f);
        }
        if (timer_tick(&vars->timer) != 0) {
            goto destroy;
        }
        if (coll_line(&old_position, &self->pos, 0, self, 0) != 0) {
            hit = 1;
        } else {
            hit = coll_sphere_push(&self->pos, 0, self, 0.0500000007f) != 0;
        }
        if (hit) {
            hit_moby = coll_result.obj;
            if (hit_moby != 0) {
                if ((*(unsigned long *)(hit_moby + 0x30) & 0x500000000000UL) && hit_moby != hero_moby[0]
                    && *(s16 *)(hit_moby + 0xAA) != 0x5C9) {
                    vec_sub_ba(&c0.v, hit_moby + 0x10, hero_moby[0] + 0x10);
                    vec_set_length(&c0.v, &c0.v, 1.0f);
                    vec_set_length(&info, &info, 1.0f);
                    damage_info_fill(&info, self, 0x1110000, (weapon_table_l01 + item_weapon_rows[0x87])->damage, &c0.v);
                    *(vu0_q *)&info.dir = *(vu0_q *)&c0.v;
                    info.dir.w = 5627.9248f;
                    info.kind = 5;
                    info.f20 = 1;
                    info.one = 1;
                    info.type = *(u16 *)(coll_result.obj + 0xAA);
                    damage_queue(coll_result.obj, &info);
                    func_L01_0031B090(coll_result.obj, 0x87, self->fB8);
                    *(vu0_q *)&d0 = *(vu0_q *)(coll_result.obj + 0x10);
                    *(vu0_q *)&self->pos = *(vu0_q *)&coll_result.pos;
                    self->state = 2;
                    d0.z += 5.0f;
                    *(vu0_q *)&c0.v = *(vu0_q *)&d0;
                    c0.v.z -= 10.0f;
                    if (vars->mode != 0) {
                        ball_damage_pushed(self, &self->pos, 2.0f, (weapon_table_l01 + item_weapon_rows[0x57])->damage, 1.0f, 0x10000, 0, 1, 0);
                        explosion_spawn(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, 0.0f, 2.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    } else {
                        explosion_spawn(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, (weapon_table_l01 + item_weapon_rows[0x87])->damage, 3.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    }
                    self->flags |= 0x41;
                    *(vu0_q *)&vars->normal = *(vu0_q *)&coll_result.normal;
                    vars->stuck = 1;
                    for (i = 0; i < 3; i++) {
                        vec_set_length(&v110, &coll_result.normal, rand_range(0.200000018f, 0.400000036f));
                        v110.x += rand_range(-0.150000006f, 0.150000006f);
                        v110.y += rand_range(-0.150000006f, 0.150000006f);
                        v110.z += rand_range(-0.150000006f, 0.150000006f);
                        vec_set_length(&v110, &v110, rand_range(0.0400000028f, 0.120000005f));
                        particle_spawn_spark(&self->pos, &v110, 0, -1.0f, 0.0f);
                    }
                } else {
                    *(vu0_q *)&self->pos = *(vu0_q *)&coll_result.pos;
                    self->state = 2;
                    if (vars->mode != 0) {
                        ball_damage_pushed(self, &self->pos, 2.0f, (weapon_table_l01 + item_weapon_rows[0x57])->damage, 1.0f, 0x10000, 0, 1, 0);
                        explosion_spawn(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, 0.0f, 2.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    } else {
                        explosion_spawn(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, (weapon_table_l01 + item_weapon_rows[0x8B])->damage, 3.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    }
                    self->flags |= 0x41;
                    *(vu0_q *)&vars->normal = *(vu0_q *)&coll_result.normal;
                    for (i = 0; i < 6; i++) {
                        vec_set_length(&c0.v, &coll_result.normal, rand_range(0.200000018f, 0.400000036f));
                        c0.v.x += rand_range(-0.150000006f, 0.150000006f);
                        c0.v.y += rand_range(-0.150000006f, 0.150000006f);
                        c0.v.z += rand_range(-0.150000006f, 0.150000006f);
                        vec_set_length(&c0.v, &c0.v, rand_range(0.0400000028f, 0.120000005f));
                        particle_spawn_spark(&self->pos, &c0.v, 0, -1.0f, 0.0f);
                    }
                }
            } else {
                *(vu0_q *)&self->pos = *(vu0_q *)&coll_result.pos;
                self->state = 2;
                if (vars->mode != 0) {
                    ball_damage_pushed(self, &self->pos, 2.0f, (weapon_table_l01 + item_weapon_rows[0x57])->damage, 1.0f, 0x10000, 0, 1, 0);
                    explosion_spawn(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, 0.0f, 2.0f,
                        1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                } else {
                    explosion_spawn(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, (weapon_table_l01 + item_weapon_rows[0x8B])->damage, 3.0f,
                        1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                }
                self->flags |= 0x41;
                *(vu0_q *)&vars->normal = *(vu0_q *)&coll_result.normal;
                for (i = 0; i < 6; i++) {
                    vec_set_length(&c0.v, &coll_result.normal, rand_range(0.200000018f, 0.400000036f));
                    c0.v.x += rand_range(-0.150000006f, 0.150000006f);
                    c0.v.y += rand_range(-0.150000006f, 0.150000006f);
                    c0.v.z += rand_range(-0.150000006f, 0.150000006f);
                    vec_set_length(&c0.v, &c0.v, rand_range(0.0400000028f, 0.120000005f));
                    particle_spawn_spark(&self->pos, &c0.v, 0, -1.0f, 0.0f);
                }
            }
            vars->timer = 12;
            comet_end_fx(self, 12, &self->pos, &coll_result.normal, 0.100000009f);
        }
        break;
    case 2: {
        f32 f1, large_size, medium_size, small_size;
        c0.i[0] = 0x44;
        c0.i[1] = 0x48;
        vec_set_length(&d0, vars, 3.0f);
        position = &self->pos;
        vec_add_ab(&d0, &d0, position);
        vec3_cross((f32 *)&info, (f32 *)position, (f32 *)&d0);
        vec_set_length(&info, &info, 2.0f);
        vec_rotate_axis(&info, &info, vars, rand_angle());
        f1 = rand_range(0.0100000007f, 0.0600000024f);
        particle_spawn_packed_frames(position, vars, &info, c0.i[func_0013D3E0() % 2], rand_int(0x19, 0x2A), 0, 0, 0, f1, 0, 0);
        large_size = rand_range(0.75f, 1.20000005f);
        agent_comet_glow_draw(position, 0x103080, large_size, rand_int(0x3F, 0x5F), rand_angle(), 11, 2, vars);
        medium_size = rand_range(0.75f, 1.20000005f) * 0.75f;
        agent_comet_glow_draw(position, 0x103080, medium_size, rand_int(0x4F, 0x6F), rand_angle(), 11, 2, vars);
        small_size = rand_range(0.75f, 1.20000005f) * 0.5f;
        agent_comet_glow_draw(position, 0x103080, small_size, rand_int(0x5F, 0x7F), rand_angle(), 11, 2, vars);
        if (timer_tick(&vars->timer) != 0) {
            goto destroy;
        }
        if (vars->stuck == 0) {
            for (i = 2; i > 0; i--) {
                vec3_lerp(&vars->trail[i], &vars->trail[i], &vars->trail[i - 1], 0.200000003f);
            }
        } else {
            for (i = 2; i > 0; i--) {
                vec3_lerp(&vars->trail[i], &vars->trail[i], &vars->trail[i - 1], 0.5f);
            }
        }
        *(vu0_q *)&vars->trail[0] = *(vu0_q *)&self->pos;
        self->f2C += 0.000500000024f;
        }
        break;
    case 5:
        goto destroy;
    }

    if (self->state == 1) {
        for (k = 0; k < 4; k++) {
            n = rand_below(5);
            particle = particle_spawn_smoke(&self->pos, rand_below(2) == 0 ? n : -n, &zero_vector, 0x7F204080, 0.200000003f, 1.0f, 0.899999976f, 210000.0f, 1);
            particle_data = particle + 0x20;
            if (particle != 0) {
                *(s16 *)(particle + 0xA) = 4;
                particle[9] = 0x44;
                *(s32 *)(particle_data + 4) = 2;
                particle_data[0xA] = 0x30;
                particle_data[0xB] = particle[0xA];
            }
        }
        for (k = 0; k < 3; k++) {
            n = rand_below(3);
            particle = particle_spawn_smoke(&self->pos, rand_below(2) == 0 ? n : -n, &zero_vector, 0x7F4080FF, 0.0500000007f, 1.0f, 0.899999976f, 157500.0f, 1);
            particle_data = particle + 0x20;
            if (particle != 0) {
                *(s16 *)(particle + 0xA) = 2;
                particle[9] = 0x44;
                *(s32 *)(particle_data + 4) = 2;
                particle_data[0xA] = 0x40;
                particle_data[0xB] = particle[0xA];
            }
        }
        for (k = 0; k < 2; k++) {
            n = rand_below(3);
            particle = particle_spawn_smoke(&self->pos, rand_below(2) == 0 ? n : -n, &zero_vector, 0x7FFFFFFF, 0.0500000007f, 1.0f, 0.899999976f, 105000.0f, 1);
            particle_data = particle + 0x20;
            if (particle != 0) {
                *(s16 *)(particle + 0xA) = 2;
                particle[9] = 0x44;
                *(s32 *)(particle_data + 4) = 2;
                particle_data[0xA] = 0x60;
                particle_data[0xB] = particle[0xA];
            }
        }
    }
    if (entity_slot_is_held(vars->owner_class, vars->slot) == 0) {
destroy:
        projectile_curve_release(vars->curve_slot);
        moby_remove((u8 *)self);
    } else {
        draw_callback_add(agent_comet_draw_callback, self);
    }
}
/* localdecomp:end func_L01_003954E0 */

/* localdecomp:start func_L01_003968E8 */
/* Sets the moby's state to 5, in which the agents' comet is deleted. */
void agent_comet_destroy(u8 *moby) {
    moby[0x20] = 5;
}
/* localdecomp:end func_L01_003968E8 */

/* localdecomp:start func_L01_003968F8 */
typedef int u128_t_396 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3968F8;
typedef struct {
    u8 pad0[0x10];
    u128_t_396 pos;                /* 0x10 */
    s8 state;                      /* 0x20 */
    u8 pad21[2];
    u8 opacity;                    /* 0x23 */
    u8 pad24[8];
    f32 scale;                     /* 0x2C */
    u8 x30;
    u8 pad31;
    s16 draw_dist;                 /* 0x32 */
    u16 flags;                     /* 0x34 */
    u8 pad36[0x68 - 0x36];
    u8 *pvar;                      /* 0x68 */
    u8 pad6c[0x78 - 0x6c];
    u32 colour;                    /* 0x78 */
} M_3968F8;
typedef struct { u8 pad0[0xBD8]; void *locked_target; } HeroLockTargetView;
extern s32 agent_comet_buffers_ready;
__asm__(".extern D_L01_001DE0B0, 4");
extern f32 D_L01_001DE0B4;
__asm__(".extern D_L01_001DE0B4, 4");
extern f32 D_L01_001DE0B8;
__asm__(".extern D_L01_001DE0B8, 4");
extern s32 D_L01_001E2030;
__asm__(".extern D_L01_001E2030, 4");
extern s32 D_L01_001E2034;
__asm__(".extern D_L01_001E2034, 4");
extern s32 D_L01_001E2038;
__asm__(".extern D_L01_001E2038, 4");
extern HeroLockTargetView hero_003968F8;
extern void *moby_spawn(s32 class_id, s32 flags);
extern f32 rand_angle(void);
extern f32 rand_range(f32 a, f32 b);
extern f32 vec_length(V4_3968F8 *v);
extern void aim_at_target(void *target, void *from, f32 s, V4_3968F8 *v);
extern void vec_set_length(void *dst, void *src, f32 s);
extern s32 comet_buffer_align16(s32 n);
extern s32 projectile_curve_acquire(void *moby, void *a1, f32 a2, f32 a3, f32 a4);

/* from rac2-decomp's func_L00_003DBF50 */
/* agent_comet_spawn: the agents' comet (class 0x1893), scale 0.025 */
M_3968F8 *agent_comet_spawn(M_3968F8 *owner, s32 slot, u128_t_396 *pos, V4_3968F8 *dir, s32 variant, s32 target) {
    M_3968F8 *comet;
    u8 *vars;
    V4_3968F8 v;
    f32 speed;
    s32 s, a, b;

    comet = (M_3968F8 *)moby_spawn(0x1893, 0x80);
    if (comet != 0) {
        comet->state = 0;
        vars = comet->pvar;
        comet->x30 = 0xFF;
        comet->draw_dist = 0xFF;
        *(f32 *)(vars + 0x54) = rand_angle();
        *(f32 *)(vars + 0x58) = rand_range(0.446804314852f, 0.753982305527f);
        *(s32 *)(vars + 0x64) = *(s16 *)((u8 *)owner + 0xAA);
        *(s32 *)(vars + 0x6C) = 0;
        *(s32 *)(vars + 0x74) = target;
        *(u128_t_396 *)((u8 *)comet + 0x10) = *pos;
        comet->opacity = 0x50;
        comet->flags |= 0x100;
        comet->scale = 0.0250000003725f;
        comet->colour = 0x7F4080FF;
        *(s32 *)(vars + 0x70) = variant;
        *(s32 *)(vars + 0x60) = slot;
        {
            u8 *ps = owner->pvar;

            if (agent_comet_buffers_ready == 0) {
                s = *(s32 *)(ps + 8);
                D_L01_001E2030 = s;
                a = comet_buffer_align16(s + 0x100);
                D_L01_001E2034 = a;
                b = comet_buffer_align16(a + 0x4B00);
                D_L01_001E2038 = b;
                comet_buffer_align16(b + 0xA0);
                agent_comet_buffers_ready = 1;
            }
        }
        if (hero_003968F8.locked_target != 0) {
            speed = vec_length(dir);
            if (speed == 0.0f) speed = 1.0f;
            aim_at_target(hero_003968F8.locked_target, pos, speed, dir);
            *(u128_t_396 *)vars = *(u128_t_396 *)dir;
        } else {
            *(u128_t_396 *)vars = *(u128_t_396 *)dir;
        }
        v = *dir;
        v.x += rand_range(-0.150000005960f, 0.150000005960f);
        v.y += rand_range(-0.150000005960f, 0.150000005960f);
        vec_set_length(&v, &v, rand_range(D_L01_001DE0B8 * 0.0200000014156f, D_L01_001DE0B4 * 0.0200000014156f) * 0.5f);
        *(s32 *)(vars + 0x5C) = 0x60;
        *(s32 *)(vars + 0x50) = 0x237;
        *(s32 *)(vars + 0x68) = ((s32 (*)(void *, f32, f32, f32, s32))projectile_curve_acquire)(comet, 1.0f, 1.0f, 1.0f, 0);
    }
    return comet;
}
/* localdecomp:end func_L01_003968F8 */

LINKER_REMNANT("asm/levels", func_L01_00396B68);
