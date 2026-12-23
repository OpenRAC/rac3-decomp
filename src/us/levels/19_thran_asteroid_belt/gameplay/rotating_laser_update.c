#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L19_003CF440 (src/levels/19_thran_asteroid_belt/L19_003CDD90.c). */
#include "common.h"
#include "vu0.h"

typedef struct LaserCurveSettings {
    u8 pad_000[0x300];
    s32 f300;
    f32 f304;
    f32 f308;
    f32 f30C;
    f32 f310;
    f32 f314;
    f32 f318;
    f32 f31C;
    f32 f320;
    f32 f324;
    f32 f328;
    f32 f32C;
    f32 f330;
    s32 f334;
    s32 f338;
} LaserCurveSettings;
typedef struct RotatingLaserMoby {
    u8 pad_000[0x68];
    LaserCurveSettings *f68;
} RotatingLaserMoby;

extern f32 func_L19_003CDD90(f32, f32, f32, f32, f32);
typedef struct { f32 x, y, z, w; } V_3CDEC0 __attribute__((aligned(16)));
extern s32 D_001D66D4;
extern s32 D_001D66D0;
extern s32 level_current_us;
extern u8 progress_flags_us[];
extern u8 *moby_array_base_thran_us;
extern u8 *D_L19_001DF800_003CDEC0_b;
extern u8 *D_L19_001DF800_003CDEC0;
extern f32 screen_fade_level_thran_us;
extern s32 D_L19_002D4030[];
extern u8 *hero_pad_us;
extern u16 D_001A7464[];
extern u8 hero_position_us[];
extern u8 hero_us[];
extern u8 camera_position_thran_us[];
typedef struct { u8 pad0[0x20]; f32 f20; u8 pad24[4]; s32 f28; s32 f2C; } SequenceCameraShake;
extern SequenceCameraShake D_L19_001E2100;
extern s32 func_L01_0044C108(void *);
extern void func_L01_00456230(void *, s32);
extern void moby_set_state(u8 *, s32, s32);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern s32 fe_func_00382380(void *, s32, s32);
extern s32 func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void fe_func_0038A238(s32);
extern void func_L01_0042B068(s32, s32);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern s32 func_L01_004561B8(u8 *);
extern void func_L01_003EB438(s32, void *, void *, s32, s32, s32);
extern void func_L19_004F32A0(s32, s32);
extern void func_L01_003EB350(s32, void *);
extern void func_L01_003EB3C0(s32, void *);
extern void func_L01_003EB5E0(s32, s32);
extern f32 fe_func_0038CF38(void *, void *);
extern f32 fe_func_0038D160(f32, f32);
extern void fe_func_003C4098(void *, void *, void *, f32);
extern void fe_func_0038CE20(void *, void *, f32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_L19_003CDE10(f32 *, f32 *, f32 *, f32 *, f32 *, f32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CE990;
extern u8 *moby_array_base_thran_us;
extern s32 frame_counter_thran_us;
extern s32 func_L01_0044C108(void *);
extern void func_L19_003CEEF8(u8 *);
extern void func_L19_003CF090(u8 *);
extern void func_L19_003CF280(u8 *);
extern s32 func_L01_004561B8(u8 *);
extern void fe_func_003C3938(void *, s32, s32);
extern s32 fe_func_0038CAD0(void *);
extern void moby_set_state(u8 *, s32, s32);
extern void fe_func_003C3A10(u8 *, s32, s32, s32);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void fe_func_003C2880(u8 *);
extern u8 *func_L01_00447490(u8 *, s32, s32);
extern void fe_func_003C4A40(void *, void *);
extern f32 func_0037E250(f32, f32);
extern f32 fe_func_00382538(void);
extern f32 fe_func_0038D098(f32);
extern f32 fe_func_0038D0B0(f32);
extern s32 fe_func_00382498(s32, s32);
extern void func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_L01_0044ABD0(void *, void *);
extern void func_L01_00456BD0(void *, s32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CEEF8;
extern V4_3CEEF8 coll_hit_point_thran_us;
extern s32 fe_func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 fe_func_0038CE68(void *, void *);
extern void fe_func_0038CE20(void *, void *, f32);
extern void fe_func_003C2F58(void *, s32, void *);
extern void func_L01_0043A430(void *, s32, void *);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CF090;
typedef struct { u8 pad[0x30]; V4_3CF090 v; u8 pad2[0x40]; } TurretSweepCuboid;
extern s32 frame_counter_thran_us;
extern TurretSweepCuboid *cuboid_array_thran_us;
extern f32 D_L19_001DEB30;
extern void fe_func_0038CE20(void *, void *, f32);
extern void fe_func_0038D890(void *, void *, void *, f32);
extern f32 fe_func_0038D0B0(f32);
extern void fe_func_003C4098(void *, void *, void *, f32);
extern void fe_func_003C5060(void *, void *, void *, s32);
extern f32 fe_func_0038D160(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 fe_func_0038CED8(void *);
extern void fe_func_0038D750(void *, s32, f32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CF280;
extern s32 D_L19_001DEB38;
extern f32 D_L19_001DEB34;
extern void fe_func_003C2EC0(void *, s32, void *);
extern f32 fe_func_0038CF38(void *, void *);
extern void func_L01_00456230(void *, s32);


/* localdecomp:start func_L19_003CD2B8 */
typedef struct {
    V4_3CF090 pos;
    V4_3CF090 x10;
    s32 x20;
    s32 x24;
    s32 x28;
    s32 x2C;
    u8 pad30[0x80];
} RotatingLaserBeam;
typedef struct {
    f32 x0;
    s32 x4;
    s32 x8;
    u8 padC[4];
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    u8 pad28[0x18];
    RotatingLaserBeam e[4];
    s32 x300;
} RotatingLaserVars;
typedef struct { u8 pad[8]; s32 x8; } HeroHealthView;
typedef struct { u8 pad[0x18]; u8 *x18; } CollisionHitMobyView;
__asm__(".extern D_L19_001DEB7C, 4");
extern f32 rotating_laser_detail_falloff_us;
extern HeroHealthView player_bolts_us;
extern CollisionHitMobyView coll_hit_result_thran_us;
extern u8 sound_slots_base_us[];
extern u8 hero_position_us[];
extern u8 zero_vector_thran_us[8];
extern s32 func_0037E1D8(s32);
extern void rotating_laser_init_curve(RotatingLaserMoby *);
extern void rotating_laser_cast_beams(u8 *);
extern void fx_curve_wobble_init_us(void *, void *);
extern void moby_set_state(u8 *, s32, s32);
extern f32 func_003887C8(void *, void *);
extern f32 func_0037E250(f32, f32);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern void curve_handles_wobble(void *, void *);
extern void draw_callback_add(void *, void *);
extern void rotating_laser_draw(u8 *obj);
extern s32 damage_scale_for_armor(s32 a);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern void func_00388BD0(void *, void *);

void rotating_laser_update(u8 *obj) {
    RotatingLaserVars *v = *(RotatingLaserVars **)(obj + 0x68);
    RotatingLaserBeam *e;
    u8 *rot;
    u8 *s;
    s32 i;
    s32 k;
    s32 j;
    f32 f;
    f32 y;

    switch (obj[0x20]) {
    case 0:
        obj[0x31] = 0;
        *(u16 *)(obj + 0x34) |= 1;
        if (v->x8 > 4)
            v->x8 = 4;
        else if (v->x8 <= 0)
            v->x8 = 1;
        rotating_laser_init_curve((RotatingLaserMoby *)obj);
        v->x4 = (v->x1C << 24) | (v->x18 << 16) | (v->x14 << 8) | v->x10;
        if (v->x4 <= 0) {
            k = 0xFF;
            k = (k << (func_0037E1D8(3) * 8)) | 0xDD000000;
            v->x4 = k;
        }
        rotating_laser_cast_beams(obj);
        for (i = 0; i < v->x8; i++) {
            e = &v->e[i];
            e->pos = *(V4_3CF090 *)(obj + 0x10);
            e->x20 = -1;
            e->x24 = -1;
            e->x28 = v->x4;
            e->x2C = v->x4;
            fx_curve_wobble_init_us(e, &v->x300);
        }
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (v->x20 == -1 || (s = sound_slots_base_us + (v->x20 << 7), *(u8 **)(s + 0xDC) != obj) || s[0xD0] == 0)
            v->x20 = func_0039FE80(0, 4, obj);
        k = 12;
        k -= (s32)(func_003887C8(obj + 0x10, hero_position_us) * rotating_laser_detail_falloff_us);
        if (k > 12)
            k = 12;
        else if (k < 4)
            k = 4;
        v->x300 = k;
        rotating_laser_cast_beams(obj);
        f = func_0037E250(1.0f, 2.0f);
        particle_spawn_sparkle(obj + 0x10, 2, f, f, v->x4, 0, 0, zero_vector_thran_us, 0.0f, 0);
        for (j = 0; j < v->x8; j++) {
            curve_handles_wobble(&v->e[j], &v->x300);
            draw_callback_add(rotating_laser_draw, obj);
            if (coll_line_damage(obj, obj + 0x10, &v->e[j].x10, 0x410001, 0, 1, 0,
                                  (f32)damage_scale_for_armor(player_bolts_us.x8 / 5 + 1), 1.0f) != 0
                && coll_hit_result_thran_us.x18 != 0 && v->x24 <= 0) {
                func_0039FE80(1, 0, obj);
                v->x24 = 0x14;
            }
        }
        rot = obj + 0xF0;
        y = *(f32 *)(obj + 0xF4);
        *(f32 *)(obj + 0xF4) = func_00389380(y, v->x0 * 0.0166666675f);
        func_00388BD0(obj + 0xC0, rot);
        break;
    }
}
/* localdecomp:end func_L19_003CD2B8 */
