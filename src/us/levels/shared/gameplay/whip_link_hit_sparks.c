#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003586F8 (src/levels/shared/L01_003586F8.c) */
/* localdecomp:start func_L01_00357B20 */
#include "vu0.h"

typedef struct {
    u8 pad[0x16C];
    u8 *tbl;
} WhipEmberTextureTable;

extern u8 D_L01_001E2A40_00357B20[];
extern u8 arcing_shot_weapon_row_us[];
extern u8 weapon_table_l01_us[];
extern WhipEmberTextureTable particle_type_textures_us;
extern f32 func_00388A28(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_00389380(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

void whip_link_hit_sparks_us(f32 *a0) {
    f32 d[4] __attribute__((aligned(16)));
    f32 vel[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 angle;
    f32 r;
    f32 p;
    f32 t;
    s32 n;
    s32 life;
    s32 i;
    s32 k;
    s32 v;
    u8 *row;
    f32 size;
    u8 *e;

    vec_sub_ab(d, D_L01_001E2A40_00357B20, a0);
    angle = func_00388A28(d[0], d[1]);
    k = 0;
    row = weapon_table_l01_us + arcing_shot_weapon_row_us[0] * 0xF0;
    v = row[1];
    if (v != 0 && v != 1) {
        if (v == 2 || v == 3) {
            k = 1;
        } else {
            k = v >= 4;
        }
    }
    for (i = 0; i < 3; i++) {
        r = func_0037E250(0.1f, 3.5f);
        life = func_0037E208(7, 15);
        n = rand_range_signed(1.0f, 2.0f);
        size = func_0037E250(0.01f, 0.1f) * 210000.0f;
        p = func_0037E250(0.0f, 1.3962634f);
        t = func_00389380(angle, rand_range_signed(0.0f, 1.3962634f));
        func_0037E4B8(vel, 0.016666668f * r, t, p);
        pos[0] = a0[0] + rand_range_signed(0.0f, 0.3f);
        pos[1] = a0[1] + rand_range_signed(0.0f, 0.3f);
        pos[2] = a0[2] + rand_range_signed(0.0f, 0.3f);
        e = particle_spawn_ember_us(pos, vel, life, 0x7F, 0x7F7F7F, n, size, 500.0f, 1.0f, 0.0f, 2.0f);
        if (e != 0) {
            e[2] = particle_type_textures_us.tbl[k];
        }
    }
}
/* localdecomp:end func_L01_00357B20 */
