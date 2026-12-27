#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/effects_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_003E32F8 */
typedef struct {
    /* 0x000 */ f32 x, y;
    /* 0x008 */ char p[0x460 - 8];
} E;

extern s32 current_view_index;
__asm__(".extern D_001D52F0, 16");
extern E camera_views_debris[];
extern Vec4f debris_chunk_tint;
extern f32 frame_load_veldin_debris;
extern f32 D_001DF5F8_sda;
__asm__(".extern D_001DF5F8_sda, 4");
extern f32 D_001DF5FC_sda;
__asm__(".extern D_001DF5FC_sda, 4");
extern f32 D_001DF600_sda;
__asm__(".extern D_001DF600_sda, 4");

extern f32 func_0040E9C0(f32 a, f32 b);
extern f32 func_0040F3F8(f32 a, f32 b);
extern f32 func_004439C0(f32 a, f32 b);
extern f32 func_00443A18(f32 a, f32 b);
extern void func_00443E10(vu0_v4 *v, f32 a, f32 b, f32 c);
extern s32 func_00443948(s32 a);
extern s32 func_00443978(s32 a, s32 b);
extern void debris_spawn(vu0_v4 *a, vu0_v4 *b, s32 c, s32 d, s32 e, s32 f, Vec4f *g, s32 h, s32 i, s32 j, f32 k, f32 l);

/* Throws one chunk of debris from the given point with a random speed, pitch, color (one of two)
   and lifetime, its yaw within 90 degrees either side of the direction from the moby to the
   camera. */
void debris_throw_towards_camera(struct Moby *moby, vu0_v4 *point) {
    vu0_v4 velocity;
    vu0_v4 position;
    Vec4f v3;
    f32 camera_yaw, speed, pitch, yaw_spread;
    s32 color, variant, lifetime, t;

    E *camera;
    camera = &camera_views_debris[current_view_index];
    position = *point;
    camera_yaw = func_0040E9C0(camera->x - moby->position.x, camera->y - moby->position.y);
    speed = func_004439C0(D_001DF5F8_sda * 0.300000011921f, D_001DF5F8_sda);
    speed = speed * 0.0200000014156f;
    pitch = func_00443A18(0.0f, 1.39626336098f);
    yaw_spread = func_00443A18(0.0f, 1.57079637051f);
    func_00443E10(&velocity, speed, func_0040F3F8(camera_yaw, yaw_spread), pitch);
    color = 0x7F3F81A3;
    if (func_00443948(3)) color = 0x7F519DC5;
    v3 = debris_chunk_tint;
    if (frame_load_veldin_debris < 0.800000011920929f && func_00443948(4) == 0) {
        variant = 1;
    } else {
        variant = 0;
    }
    lifetime = (func_00443978(100, 250) * 5 + 2) / 6;
    t = (s16)func_00443978(250, 300);
    debris_spawn(&position, &velocity, lifetime, variant, 0, color, &v3, 0, t, 400, D_001DF600_sda, D_001DF5FC_sda);
}
/* localdecomp:end func_L01_003E32F8 */

/* localdecomp:start func_L01_003E34F0 */


extern f32 D_001DF620_sda;
__asm__(".extern D_001DF620_sda, 4");
extern f32 D_001DF628_sda;
__asm__(".extern D_001DF628_sda, 4");
extern f32 D_001DF62C_sda;
__asm__(".extern D_001DF62C_sda, 4");
extern s32 D_001DF630_sda;
__asm__(".extern D_001DF630_sda, 4");
extern f32 D_001DF634_sda;
__asm__(".extern D_001DF634_sda, 4");
extern s32 D_001DF638_sda;
__asm__(".extern D_001DF638_sda, 4");
extern s32 D_001DF63C_sda;
__asm__(".extern D_001DF63C_sda, 4");
typedef struct {
    /* 0x000 */ char unk_00[0x10];
    /* 0x010 */ u8 *a;
    /* 0x014 */ char p1[0x170];
    /* 0x184 */ u8 *b;
} DebrisTextureLists;
extern DebrisTextureLists particle_type_textures_debris;

extern void func_00443C30(vu0_v4 *v, f32 a, f32 b);
extern struct Particle *particle_spawn_spinning_sprite(void *a0, vu0_v4 *v, s32 d, s32 e, s32 f, s32 g, s32 h, f32 a, f32 b, f32 c);

/* Spawns n spinning sprite particles at the position, each with a random velocity, spin,
   gravity, color pair and one of two textures; sc scales their start and end sizes. The last
   argument is unused. */
void spinning_sprite_burst(void *position, f32 scale, s32 count, s32 unused) {
    vu0_v4 velocity;
    s32 i;
    s32 lifetime;
    s32 spin;
    s32 start_color;
    s32 other_color;
    s32 end_color;
    f32 start_size;
    f32 end_size;
    f32 gravity;
    struct Particle *particle;
    u8 *textures;

    func_00443C30(&velocity, D_001DF620_sda * 0.5f * 0.0200000014156f, D_001DF620_sda * 0.0200000014156f);
    for (i = 0; i < count; i++) {
        func_00443C30(&velocity, D_001DF628_sda * 0.5f * 0.0200000014156f, D_001DF628_sda * 0.0200000014156f);
        lifetime = (D_001DF630_sda * 5 + 2) / 6;
        spin = func_00443978(-1, 1);
        if (func_00443948(2) != 0) {
            start_color = D_001DF638_sda;
            other_color = D_001DF63C_sda;
        } else {
            start_color = D_001DF63C_sda;
            other_color = start_color;
        }
        end_color = other_color & 0xFFFFFF;
        start_size = D_001DF62C_sda * scale;
        end_size = start_size * 0.34999999404f;
        start_size = start_size * 210000.0f;
        end_size = end_size * 210000.0f;
        gravity = func_004439C0(D_001DF634_sda * 0.600000023842f, D_001DF634_sda);
        particle = particle_spawn_spinning_sprite(position, &velocity, lifetime, spin, start_color, end_color, 0, start_size, end_size, gravity);
        if (particle != 0) {
            particle->draw_range = 0xF2;
            particle->blend = 0x44;
            if (func_00443948(6) != 0) {
                textures = particle_type_textures_debris.a;
                particle->texture = textures[0];
            } else {
                textures = particle_type_textures_debris.b;
                particle->texture = textures[3];
            }
        }
    }
}
/* localdecomp:end func_L01_003E34F0 */

/* localdecomp:start func_L01_003E36E8 */
typedef struct {
    /* 0x00 */ char p[0x5F];
    /* 0x5F */ u8 cnt;
} S68;

extern f32 D_001DF61C_sda;
__asm__(".extern D_001DF61C_sda, 4");
extern s32 D_001DF624_sda;
__asm__(".extern D_001DF624_sda, 4");
extern s32 D_001DF640_sda;
__asm__(".extern D_001DF640_sda, 4");

extern s32 moby_state_entered(void *);
extern void func_0043A778(struct Moby *o, s32 i, void *out);
extern void spinning_sprite_burst(void *a0, f32 sc, s32 n, s32 x);

/* Sprays sprite particles from each of the moby's points (the count is the byte at pvars+0x5F);
   on the first frame of a state it also throws several chunks of debris from each point. */
void moby_points_burst(void *arg) {
    struct Moby *moby = arg;
    S68 *pvars = moby->pvar;
    u8 points[pvars->cnt * 16];
    s32 first_frame;
    s32 i;
    s32 j;

    first_frame = moby_state_entered(moby) != 0;
    for (i = 0; i < pvars->cnt; i++) {
        func_0043A778(moby, i, points + i * 16);
        spinning_sprite_burst(points + i * 16, D_001DF61C_sda, D_001DF624_sda, 255);
        for (j = 0; first_frame && j < D_001DF640_sda; j++) {
            debris_throw_towards_camera((struct Moby *)moby, (vu0_v4 *)(points + i * 16));
        }
    }
}
/* localdecomp:end func_L01_003E36E8 */

/* localdecomp:start func_L01_003E37F0 */
extern void func_00450F00(void *, void *);
extern void func_003F8550(void *);
extern void func_0040E800(void *, void *, void *);
extern s32 func_0040DFF0(void *);
extern s32 func_00443948(s32);
extern void moby_points_burst(void *);
extern void func_004450F0(void *, s32, s32);
extern void func_00439300(void *);

/* Update of a moby that sheds particles from its points. In state 0 it takes its parent's alpha
   and bursts until the timer at pvars+0x34 ends (or at random when `frame_load_veldin_debris` is above 0.95),
   then in state 1 fades its alpha by 2 a frame and calls func_00439300 (probably removal). */
void burst_l01_effect_update(struct Moby *moby) {
    vu0_v4 v0;
    vu0_v4 offset_position;
    struct VarsRecord *pvars = moby->pvar;
    func_00450F00(moby, &v0);
    func_003F8550(moby);
    func_0040E800(&offset_position, pvars->unk_20, moby->matrix);
    vec_add_ab(&offset_position, &offset_position, &moby->position);
    switch (moby->state) {
    case 0:
        if (moby->parent != 0) {
            moby->opacity = moby->parent->opacity;
        }
        if (moby->parent->oclass != 0x1A54 || func_00443948(4) == 0) {
            moby_points_burst(moby);
        }
        if (func_0040DFF0(pvars->unk_34) != 0 || (0.95f < frame_load_veldin_debris && func_00443948(10) == 0)) {
            func_004450F0(moby, 1, -1);
            moby->mode_flags |= 0x2800;
        }
        break;
    case 1:
        if (moby->opacity < 2) {
            func_00439300(moby);
        } else {
            moby->opacity = moby->opacity - 2;
        }
        break;
    }
}
/* localdecomp:end func_L01_003E37F0 */
