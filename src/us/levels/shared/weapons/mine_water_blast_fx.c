#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern void vec_set_length_us(void *, void *, f32);

/* declared by functions of L39_0053C2A0.c, which this file was cut from */


/* localdecomp:start func_L39_0053BB68 */
#include "vu0.h"

extern u8 *particle_texture_table_mp_us[];

extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 func_L39_005B25C8_0053BB68(void);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void *particle_type_64_spawn_mp(void *, void *, s32, f32, f32, f32, u32, u32, s32);
extern u32 colour_lerp_forward(u32, u32, f32);
extern u32 colour_swap_channels(u32, s32);
extern s32 rand_int_mp_us(s32, s32);
extern void particle_spawn_fire_smoke_us(void *, void *, u32, u32, f32, s32, s32, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
} MineWaterBlastFxData;


/* from rac1-decomp's mine detonation effect (mine_bomb_and_debris.c): cr/cg/cb colour locals, loop order */
void mine_water_blast_fx_us(u8 *a0) {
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

    v10 = ((MineWaterBlastFxData *)a0)->unk_10;
    v10.z += 3.5f;
    ground = raycast_down_height_us(&v10, 0, 0, 0.5f);
    v20 = ((MineWaterBlastFxData *)a0)->unk_10;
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
        v40.x = fast_cos_us(ang) * r;
        v40.y = fast_sin_us(ang) * r;
        v40.z = 0.0f;
        vec_add_ba(&v40, &v40, a0 + 0x10);
        v40.z = ground + 0.5f;
        v30.z -= r * 0.0166666675f * 8.0f;
        particle_type_64_spawn_mp(&v40, &v30, 0, rand_range_mp_us(0.35f, 1.25f), ground, 0.00555555569f, (0x16 << 24) | (cb << 16) | (cg << 8) | cr, (cb << 16) | (cg << 8) | cr, 1);
    }
    for (j = 0; j < n2; j++) {
        c1 = colour_lerp_forward(0x7F000000, (0x7F << 24) | (cb << 16) | (cg << 8) | cr, rand_range_mp_us(0.25f, 1.0f));
        c2 = colour_lerp_forward(0, ((cb / 2) << 16) | ((cg / 2) << 8) | (cr / 2), rand_range_mp_us(0.5f, 1.0f));
        v40.x = rand_range_mp_us(-3.0f, 3.0f);
        v40.y = rand_range_mp_us(-3.0f, 3.0f);
        v40.z = rand_range_mp_us(0.0666666701f, 0.233333349f);
        vec_set_length_us(&v40, &v40, rand_range_mp_us(1.5f, 3.0f) * 0.0166666675f);
        v40.z = rand_range_mp_us(3.0f, 6.0f) * 0.0166666675f;
        v30 = ((MineWaterBlastFxData *)a0)->unk_10;
        v30.z = ground;
        c1 = colour_swap_channels(c1, 0);
        c2 = colour_swap_channels(c2, 0);
        size = rand_range_mp_us(31500.002f, 52500.0f);
        t = rand_int_mp_us(0x5a, 0x96);
        particle_spawn_fire_smoke_us(&v30, &v40, c1, c2, size, t, 1, *particle_texture_table_mp_us[11], -1, 0);
    }
}
/* localdecomp:end func_L39_0053BB68 */
