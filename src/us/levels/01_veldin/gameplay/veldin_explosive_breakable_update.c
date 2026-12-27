#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `veldin_explosive_breakable_update`. Constants changed from PAL to NTSC-U:
 * 0.02 -> 0.0166667; 125 -> 150.
 */
/* localdecomp:start func_L01_003B6990 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x64];
    /* 0x64 */ void *unk_64;
    /* 0x68 */ VeldinExplosiveBreakableUpdateView *unk_68;
} S_83C0_R;
typedef struct {
    u8 pad_00[0x10];
    vu0_v4 unk_10;
    u8 pad_20[0x5c];
    u16 unk_7C;
} S_83C0_O;
extern struct CameraTransform camera_transform_us;
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void vec_set_length_us(f32 *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 func_00382498(s32, s32);
extern S_83C0_R *debris_moby_spawn_us(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void burst_l01_effect_update(void);
extern void moby_remove_us(void *);
typedef struct {
    /* 0x00 */ vu0_v4 q;
    /* 0x10 */ void *a;
    /* 0x14 */ s32 b;
    /* 0x18 */ s32 c;
    /* 0x1C */ f32 d;
    /* 0x20 */ s32 e;
    /* 0x24 */ s32 pad[3];
} S_8190_X;
extern u8 D_L01_001D66B0_003B6990;
extern f32 veldin_explosive_piece_launch_speed_us, veldin_explosive_piece_gravity_us, veldin_explosive_debris_speed_us, veldin_explosive_debris_rise_us, veldin_explosive_blast_height_us;
__asm__(".extern D_L01_001DE7A0, 4");
__asm__(".extern D_L01_001DE7A4, 4");
__asm__(".extern D_L01_001DE7A8, 4");
__asm__(".extern D_L01_001DE7AC, 4");
__asm__(".extern D_L01_001DE7B0, 4");
extern void crate_debris_spawn_us(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void ball_damage_us(f32 *, s32, f32, void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC0];
    /* 0xC0 */ vu0_v4 unk_C0;
} VeldinExplosiveBreakableUpdateData;


/* Fires a projectile moby (class 0x1A53) with a random speed, plus a debris burst and a spark
 * effect at the moby, then clears the moby's flag bit 1 and calls the moby end function; only when
 * the lookup of the target object succeeds. */
void veldin_explosive_breakable_update_us(S_83C0_O *a0) {
    f32 vec[4];
    S_8190_X x;
    vu0_v4 vec2;
    u8 *o;
    f32 s;
    S_83C0_R *r;
    o = (u8 *)damage_queue_get(a0, -1, 0);
    if (o != 0) {
        moby_play_sound_us(0, 0, a0);
        camera_transform_us.shake = 0.2f;
        camera_transform_us.timer = 0x96;
        camera_transform_us.timer_2C = 0;
        vec_set_length_us(vec, o + 0x10, veldin_explosive_piece_launch_speed_us * 0.0166666675f);
        s = rand_range_us(8.0f, 12.0f);
        r = debris_moby_spawn_us(a0, 2, 0x1A53, 0, (u8 *)a0 + 0x10, (u8 *)a0 + 0xF0, vec, 0xFF, s, veldin_explosive_piece_gravity_us, func_00382498(0x78, 0xB4), 0, 0x80);
        r->unk_64 = burst_l01_effect_update;
        a0->unk_7C &= ~1;
        r->unk_68->unk_5F = 8;
        s = rand_range_us(10.0f, 20.0f);
        crate_debris_spawn_us(a0, 0x1FE, &D_L01_001D66B0_003B6990, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, veldin_explosive_debris_speed_us * 0.6f, veldin_explosive_debris_speed_us, veldin_explosive_debris_rise_us * 0.5f, veldin_explosive_debris_rise_us, s, -1.0f, 1.0f, 1.0f);
        x.q = ((VeldinExplosiveBreakableUpdateData *)a0)->unk_C0;
        x.a = a0;
        x.d = 2.0f;
        x.e = 0;
        vec_set_length_us(&vec2.x, (u8 *)a0 + 0xE0, 0.5f);
        vec2 = a0->unk_10;
        x.b = 0x8000000;
        vec2.z += veldin_explosive_blast_height_us;
        ball_damage_us(&vec2.x, 0x10, 10.0f, a0, &x);
        moby_remove_us(a0);
    }
}
/* localdecomp:end func_L01_003B6990 */
