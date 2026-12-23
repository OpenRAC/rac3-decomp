#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003D42D0 (src/levels/shared/L01_003D0D48.c). */
#include "common.h"
#include "vu0.h"
typedef int s128_3D41E8 __attribute__((mode(TI)));
typedef struct {
    u8 p0[0x3C4];
    s16 x3C4;
    s16 x3C6;
    u8 p3C8[8];
    u8 x3D0;
    u8 x3D1;
    u8 x3D2;
    u8 p3D3;
    f32 x3D4;
    f32 x3D8;
    f32 x3DC;
    u8 p3E0[0xC];
    s32 x3EC;
} FlutterPiecesVarsFields;
typedef struct {
    u8 p0[0x10];
    s128_3D41E8 x10;
    u8 p20[3];
    u8 x23;
    u8 p24[0xC];
    u8 x30;
    u8 x31;
    u16 x32;
    u16 x34;
    u8 p36[0x32];
    FlutterPiecesVarsFields *x68;
    u8 p6C[0x10];
    u16 x7C;
    u8 p7E[0x42];
    u8 xC0[1];
} FlutterPiecesMoby;
#include "structs/hero.h"
extern void qwack_duck_end_us(void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0039FE80(s32, s32, void *);
extern f32 func_00389380(f32, f32);
extern s32 func_0037E208(s32, s32);

/* localdecomp:start func_L01_003D2870 */
#include "vu0.h"
extern s32 qwack_duck_v4_count_us;
extern vu0_v4 game_camera_us[];
void qwack_duck_end_us(void *arg) {
    extern f32 func_0037E250(f32, f32);
    extern f32 func_0037E2A8(void);
    extern void func_0037E4B8(void *, f32, f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern void particle_spawn_growing_puff(void *, void *, s32, s32, s32, f32);
    extern f32 func_00388A28(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern void particle_spawn_fluttering_scrap(void *, void *, s32);
    extern void func_L01_003D46A8(FlutterPiecesMoby *, s32, s32, s32, s32, f32, f32);
    extern void flutter_piece_spawn(void *, void *, void *);
    extern void duck_list_remove(void *);
    extern void func_003BD360(u8 *);
    vu0_v4 v, pos;
    s32 i, j, k;
    f32 a, r, b;
    f32 a_0, r_1;
    u8 *obj = arg;
    if (obj) func_0039FE80(1, 0, obj);
    for (i = 0; i < 25 - qwack_duck_v4_count_us; i++) {
        r = func_0037E250(0.0f, 0.37f);
        a = func_0037E2A8();
        b = func_0037E2A8();
        func_0037E4B8(&pos, r, a, b);
        pos.z += func_0037E250(0.35f, 0.6f);
        vec_add_ba(&pos, &pos, obj + 0x10);
        r = func_0037E250(0.00250000018f, 0.0200000014f);
        a = func_0037E2A8();
        b = func_0037E2A8();
        func_0037E4B8(&v, r, a, b);
        particle_spawn_growing_puff(&pos, &v, 0x4F7F7F7F, 0x202020, func_0037E208(30, 57), 150000.0f);
    }
    for (j = 0; j < 30 - qwack_duck_v4_count_us; j++) {
        a = func_00388A28(game_camera_us[20].x - *(f32 *)(obj + 0x10), game_camera_us[20].y - *(f32 *)(obj + 0x14));
        rand_range_signed(1.0f, 2.0f);
        v.x = *(f32 *)(obj + 0x10) + rand_range_signed(0.0f, 0.15f);
        v.y = *(f32 *)(obj + 0x14) + rand_range_signed(0.0f, 0.15f);
        v.z = *(f32 *)(obj + 0x18) + rand_range_signed(0.0f, 0.15f);
        r = func_0037E250(3.0f, 7.0f);
        b = rand_range_signed(0.0f, 2.6179938316345215f);
        r *= 0.0166666675f;
        a = func_00389380(a, b);
        pos.x = func_00388960(a) * r;
        pos.y = func_00388978(a) * r;
        pos.z = 0.0f;
        pos.z = func_0037E250(5.0f, 10.0f) * 0.0166666675f;
        particle_spawn_fluttering_scrap(&v, &pos, 170);
    }
    func_L01_003D46A8((FlutterPiecesMoby *)obj, 78, 79, 10, 1, 1.5f, 1.2f);
    for (k = 9; k >= 0; k--) {
        r = func_0037E250(0.0f, 0.35f);
        a_0 = func_0037E2A8();
        b = func_0037E2A8();
        func_0037E4B8(&pos, r, a_0, b);
        pos.z += 0.25f;
        vec_add_ba(&pos, &pos, obj + 0x10);
        r_1 = func_0037E250(0.0500000045f, 0.100000009f);
        a = func_0037E2A8();
        func_0037E4B8(&v, r_1, a, 1.2217304706573486f);
        v.z = func_0037E250(3.0f, 5.0f) * 0.0166666675f;
        flutter_piece_spawn(obj, &pos, &v);
    }
    qwack_duck_v4_count_us--;
    duck_list_remove(obj);
    func_003BD360(obj);
}
/* localdecomp:end func_L01_003D2870 */
