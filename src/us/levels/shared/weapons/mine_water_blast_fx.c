#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L39_0053C300 (src/levels/shared/L39_0053C300.c). */
#include "common.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern void func_L39_005FE358(u8 *, u8 *, void *, s32, f32);
extern u8 *mp_moby_instances_us_l39;
extern void func_00388830(void *, void *, f32);

/* declared by functions of L39_0053C2A0.c, which this file was cut from */
extern void func_00388830(void *, void *, f32);


/* localdecomp:start func_L39_0053BB68 */
#include "vu0.h"

extern u8 *particle_texture_table_mp_us[];

extern f32 func_003BE7F0(void *, s32, s32, f32);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 func_L39_005B25C8_0053BB68(void);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void *particle_type_64_spawn_mp(void *, void *, s32, f32, f32, f32, u32, u32, s32);
extern u32 func_L01_00444338(u32, u32, f32);
extern void func_00388830(void *, void *, f32);
extern u32 colour_swap_channels(u32, s32);
extern s32 rand_int_mp_us(s32, s32);
extern void func_L39_005C5838(void *, void *, u32, u32, f32, s32, s32, s32, s32, s32);

/* from rac1-decomp's mine detonation effect (mine_bomb_and_debris.c): cr/cg/cb colour locals, loop order */
void mine_water_blast_fx(u8 *a0) {
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 hit;
    f32 ground;
    f32 r;
    f32 ang;
    f32 size;
    s32 n1;
    s32 n2;
    s32 i;
    s32 j;
    u32 c1;
    u32 c2;
    s32 t;
    s32 cr;
    s32 cg;
    s32 cb;

    v10 = *(vu0_v4 *)(a0 + 0x10);
    v10.z += 3.5f;
    ground = func_003BE7F0(&v10, 0, 0, 0.5f);
    v20 = *(vu0_v4 *)(a0 + 0x10);
    v20.w = 1.0f;
    if (sphere_in_view_mp(&v20, (s32)&hit, 64.0f) < 0) {
        return;
    }
    n1 = 100;
    n2 = 20;
    if (1024.0f <= hit.x) {
        n1 = 50;
        n2 = 5;
    }
    cr = 0x60;
    cg = 0x60;
    cb = 0x7F;
    for (i = 0; i < n1; i++) {
        *(vu0_q *)&v40 = 0;
        v40.x = rand_range_mp_us(-0.0125000011f, 0.0125000011f);
        v40.y = rand_range_mp_us(-0.0125000011f, 0.0125000011f);
        v40.z = rand_range_mp_us(0.0666666701f, 0.266666681f);
        v30 = v40;
        r = rand_range_mp_us(0.0f, 0.35f);
        ang = func_L39_005B25C8_0053BB68();
        v40.x = func_00388960(ang) * r;
        v40.y = func_00388978(ang) * r;
        v40.z = 0.0f;
        vec_add_ba(&v40, &v40, a0 + 0x10);
        v40.z = ground + 0.5f;
        v30.z -= r * 0.0166666675f * 8.0f;
        particle_type_64_spawn_mp(&v40, &v30, 0, rand_range_mp_us(0.35f, 1.25f), ground, 0.00555555569f, (0x16 << 24) | (cb << 16) | (cg << 8) | cr, (cb << 16) | (cg << 8) | cr, 1);
    }
    for (j = 0; j < n2; j++) {
        c1 = func_L01_00444338(0x7F000000, (0x7F << 24) | (cb << 16) | (cg << 8) | cr, rand_range_mp_us(0.25f, 1.0f));
        c2 = func_L01_00444338(0, ((cb / 2) << 16) | ((cg / 2) << 8) | (cr / 2), rand_range_mp_us(0.5f, 1.0f));
        v40.x = rand_range_mp_us(-3.0f, 3.0f);
        v40.y = rand_range_mp_us(-3.0f, 3.0f);
        v40.z = rand_range_mp_us(0.0666666701f, 0.233333349f);
        func_00388830(&v40, &v40, rand_range_mp_us(1.5f, 3.0f) * 0.0166666675f);
        v40.z = rand_range_mp_us(3.0f, 6.0f) * 0.0166666675f;
        v30 = *(vu0_v4 *)(a0 + 0x10);
        v30.z = ground;
        c1 = colour_swap_channels(c1, 0);
        c2 = colour_swap_channels(c2, 0);
        size = rand_range_mp_us(31500.002f, 52500.0f);
        t = rand_int_mp_us(0x5a, 0x96);
        func_L39_005C5838(&v30, &v40, c1, c2, size, t, 1, *particle_texture_table_mp_us[11], -1, 0);
    }
}
/* localdecomp:end func_L39_0053BB68 */
