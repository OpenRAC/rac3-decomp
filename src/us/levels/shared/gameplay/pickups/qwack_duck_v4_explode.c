#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0039FEB0 (src/levels/shared/L01_0039E1B0.c). */
#include "common.h"
#include "vu0.h"
extern s32 carry_platform_us;
extern void qwack_duck_v4_explode_us(u8 *);
extern f32 func_00388A28(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern void func_00388830(void *, void *, f32);
extern void func_0039FE80(s32, s32, u8 *);
extern f32 func_00389380(f32, f32);
extern f32 func_0037E250(f32, f32);
extern f32 func_00388A28(f32, f32);
extern s32 func_0037E208(s32, s32);
extern void func_003BD360(void *);

/* localdecomp:start func_L01_0039E8A0 */
extern s32 qwack_duck_v4_count_us;
extern s32 carry_platform_us;
__asm__(".extern D_L01_001DDBCC, 16");
__asm__(".extern D_L01_001DB02C, 4");
typedef struct { u8 pad0[0x140]; f32 position[4]; } GameCamera;
extern GameCamera game_camera_us;
extern u8 item_weapon_rows_us[];
typedef struct { u8 pad0[0x6C]; f32 f6C; u8 pad70[0xF0 - 0x70]; } W_0039FEB0;
extern W_0039FEB0 weapon_table_l01_us[];
extern u8 *ball_touched_mobys_us[];
extern void func_0039FE80(s32, s32, u8 *);
extern f32 func_0037E250(f32, f32);
extern f32 func_0037E2A8(void);
extern void func_0037E4B8(void *, f32, f32, f32);
extern s32 func_0037E208(s32, s32);
extern void particle_spawn_growing_puff(void *, void *, s32, s32, f32, s32);
extern f32 func_00388A28(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void particle_spawn_fluttering_scrap(void *, void *, s32);
extern void func_L01_003D46A8(void *, s32, s32, s32, s32, f32, f32);
extern void flutter_piece_spawn(void *, void *, void *);
extern u8 *func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003CF790(void *, s32, void *, s32, f32);
extern void func_00388830(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern void duck_list_remove(void *);
extern void func_003BD360(void *);
void qwack_duck_v4_explode_us(u8 *m) {
    vu0_v4 v90, va0;
    struct { vu0_v4 v; u8 pad10[8]; u8 b18, b19; u16 h1a; u8 pad1c[4]; s32 w20; } hit;
    s32 i, j, k, l, n;
    u8 *spawn;
    f32 a, b, angle, speed, dir;
    if (m) func_0039FE80(1, 0, m);
    for (i = 0; i < 25 - qwack_duck_v4_count_us; i++) {
        a = func_0037E250(0.0f, 0.37f);
        func_0037E4B8(&va0, a, func_0037E2A8(), func_0037E2A8());
        va0.z += func_0037E250(0.35f, 0.6f);
        vec_add_ba(&va0, &va0, m + 0x10);
        a = func_0037E250(0.00250000018f, 0.0200000014f);
        func_0037E4B8(&v90, a, func_0037E2A8(), func_0037E2A8());
        particle_spawn_growing_puff(&va0, &v90, 0x4F7F7F7F, 0x202020, 150000.0f, func_0037E208(30, 57));
    }
    for (j = 0; j < 30 - qwack_duck_v4_count_us; j++) {
        dir = func_00388A28(game_camera_us.position[0] - *(f32 *)(m + 0x10), game_camera_us.position[1] - *(f32 *)(m + 0x14));
        rand_range_signed(1.0f, 2.0f);
        v90.x = *(f32 *)(m + 0x10) + rand_range_signed(0.0f, 0.15f);
        v90.y = *(f32 *)(m + 0x14) + rand_range_signed(0.0f, 0.15f);
        v90.z = *(f32 *)(m + 0x18) + rand_range_signed(0.0f, 0.15f);
        speed = func_0037E250(3.0f, 7.0f);
        angle = func_00389380(dir, rand_range_signed(0.0f, 2.61799383f));
        va0.x = func_00388960(angle) * (speed * 0.0166666675f);
        va0.y = func_00388978(angle) * (speed * 0.0166666675f);
        va0.z = 0.0f;
        va0.z = func_0037E250(5.0f, 10.0f) * 0.0166666675f;
        particle_spawn_fluttering_scrap(&v90, &va0, 170);
    }
    func_L01_003D46A8(m, 78, 79, 10, 1, 1.5f, 1.2f);
    for (k = 9; k >= 0; k--) {
        a = func_0037E250(0.0f, 0.35f);
        func_0037E4B8(&va0, a, func_0037E2A8(), func_0037E2A8());
        va0.z += 0.25f;
        vec_add_ba(&va0, &va0, m + 0x10);
        b = func_0037E250(0.0500000045f, 0.100000009f);
        func_0037E4B8(&v90, b, func_0037E2A8(), 1.22173047f);
        v90.z = func_0037E250(3.0f, 5.0f) * 0.0166666675f;
        flutter_piece_spawn(m, &va0, &v90);
    }
    spawn = func_L01_0032FE90(m + 0x10, 1, 25, 20, 20, 20, 45, 2, 0.8f, 0.0f, 0.0f, 0.0f,
                              0, 1, 1, 0, 0, 0, 0x10000, carry_platform_us, 0x388EF7, 0x63F7, 0x407FFF,
                              0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    if (spawn) *(s32 *)(spawn + 0xB8) = *(s32 *)(m + 0xB8);
    n = func_003CF790(m + 0x10, 0, m, 0, 3.0f);
    for (l = 0; l < n; l++) {
        u8 *o = ball_touched_mobys_us[l];
        if ((*(u8 **)(o + 0x24))[0x46] == 5 || (*(u16 *)(o + 0x34) & 0x4000)) {
            vec_sub_ba(&v90, o + 0x10, m + 0x10);
            func_00388830(&v90, &v90, 1.0f);
            func_00388830(&hit, &hit, 1.0f); /* as retail: scales the hit record before anything is written to it */
            damage_info_fill(&hit, m, 0x1010000, (weapon_table_l01_us + item_weapon_rows_us[0x8F])->f6C * 0.2f, &v90);
            hit.v = v90;
            hit.v.w = 5627.9248f;
            hit.w20 = 1;
            hit.b18 = 5;
            hit.b19 = 3;
            hit.h1a = *(u16 *)(o + 0xAA);
            damage_queue(o, &hit);
        }
    }
    qwack_duck_v4_count_us--;
    duck_list_remove(m);
    func_003BD360(m);
}
/* localdecomp:end func_L01_0039E8A0 */
