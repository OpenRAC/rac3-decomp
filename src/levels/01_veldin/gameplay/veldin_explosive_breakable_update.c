#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_camera.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_003B8190 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ void *unk_64;
    /* 0x68 */ VeldinExplosiveBreakableUpdateView *unk_68;
} S_83C0_R;
extern struct CameraTransform camera_transform;
extern f32 veldin_piece_breakable_launch_speed, veldin_piece_breakable_gravity;
__asm__(".extern D_L01_001DE774, 4");
__asm__(".extern D_L01_001DE778, 4");
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void vec_set_length(f32 *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern S_83C0_R *debris_moby_spawn(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void burst_l01_effect_update(void);
extern void moby_remove(void *);
typedef struct {
    /* 0x00 */ vu0_v4 q;
    /* 0x10 */ void *a;
    /* 0x14 */ s32 b;
    /* 0x18 */ s32 c;
    /* 0x1C */ f32 d;
    /* 0x20 */ s32 e;
    /* 0x24 */ s32 pad[3];
} S_8190_X;
extern u8 zero_vector;
extern f32 veldin_explosive_piece_launch_speed, veldin_explosive_piece_gravity, veldin_explosive_debris_speed, veldin_explosive_debris_rise, veldin_explosive_blast_height;
__asm__(".extern D_L01_001DE760, 4");
__asm__(".extern D_L01_001DE764, 4");
__asm__(".extern D_L01_001DE768, 4");
__asm__(".extern D_L01_001DE76C, 4");
__asm__(".extern D_L01_001DE770, 4");
extern void crate_debris_spawn(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void ball_damage(f32 *, s32, f32, void *, void *);
/* Explosive breakable: on a hit it shakes the camera (probably), throws off a class 0x1A53 piece
   along the hit's push, scatters debris, damages everything around it and removes itself. */
void veldin_explosive_breakable_update(struct Moby *moby) {
    f32 launch_velocity[4];
    S_8190_X damage;
    vu0_v4 blast_pos;
    u8 *hit;
    f32 speed;
    S_83C0_R *piece;
    hit = (u8 *)damage_queue_get(moby, -1, 0);
    if (hit != 0) {
        moby_play_sound(0, 0, moby);
        camera_transform.shake = 0.2f;
        camera_transform.timer = 0x7D;
        camera_transform.timer_2C = 0;
        vec_set_length(launch_velocity, hit + 0x10, veldin_explosive_piece_launch_speed * 0.020000001f);
        speed = rand_range(8.0f, 12.0f);
        piece = debris_moby_spawn(moby, 2, 0x1A53, 0, (u8 *)moby + 0x10, (u8 *)moby + 0xF0, launch_velocity, 0xFF, speed, veldin_explosive_piece_gravity, rand_int(0x78, 0xB4), 0, 0x80);
        piece->unk_64 = burst_l01_effect_update;
        moby->bangles &= ~1;
        piece->unk_68->unk_5F = 8;
        speed = rand_range(10.0f, 20.0f);
        crate_debris_spawn(moby, 0x1FE, &zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, veldin_explosive_debris_speed * 0.6f, veldin_explosive_debris_speed, veldin_explosive_debris_rise * 0.5f, veldin_explosive_debris_rise, speed, -1.0f, 1.0f, 1.0f);
        damage.q = ((struct Moby *)moby)->matrix[0];
        damage.a = moby;
        damage.d = 2.0f;
        damage.e = 0;
        vec_set_length(&blast_pos.x, (u8 *)moby + 0xE0, 0.5f);
        blast_pos = moby->position;
        damage.b = 0x8000000;
        blast_pos.z += veldin_explosive_blast_height;
        ball_damage(&blast_pos.x, 0x10, 10.0f, moby, &damage);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_003B8190 */

/* localdecomp:start func_L01_003B83C0 */
/* Breakable: on a hit it shakes the camera (probably), throws off a class 0x1A54 piece along the
   hit's push and removes itself, without the blast damage of `veldin_explosive_breakable_update`. */
void veldin_piece_breakable_update(struct Moby *moby) {
    f32 launch_velocity[4];
    u8 *hit;
    f32 speed;
    S_83C0_R *piece;
    hit = (u8 *)damage_queue_get(moby, -1, 0);
    if (hit != 0) {
        moby_play_sound(0, 0, moby);
        camera_transform.shake = 0.2f;
        camera_transform.timer = 0x7D;
        camera_transform.timer_2C = 0;
        vec_set_length(launch_velocity, hit + 0x10, veldin_piece_breakable_launch_speed * 0.020000001f);
        speed = rand_range(12.0f, 16.0f);
        piece = debris_moby_spawn(moby, 2, 0x1A54, 0, (u8 *)moby + 0x10, (u8 *)moby + 0xF0, launch_velocity, 0xFF, speed, veldin_piece_breakable_gravity, rand_int(0x78, 0xB4), 0, 0x80);
        piece->unk_64 = burst_l01_effect_update;
        moby->bangles &= ~1;
        piece->unk_68->unk_5F = 5;
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_003B83C0 */
