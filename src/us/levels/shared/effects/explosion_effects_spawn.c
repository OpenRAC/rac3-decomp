#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0053FC50 (src/levels/shared/L39_0053FC50.c) */
/* localdecomp:start func_L39_0053F478 */
#include "vu0.h"

typedef struct {
    vu0_v4 pos;
    u8 pad10[0x10];
    f32 f20;
    u8 pad24[4];
    s32 w28;
    s32 w2C;
} ExplosionSpawnMpCamera;

extern ExplosionSpawnMpCamera mp_game_cameras_us[];
extern u8 zero_vector_mp_us[] __attribute__((section(".sdata")));
extern u8 *particle_texture_table_mp_us[];
extern s32 sphere_in_view_mp(void *, s32, f32);
extern f32 func_003887C8(void *, void *);
extern void blast_fog_flash_start(void *, f32);
extern void func_L39_005B69C0(void *, void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388A28(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 func_00389380(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, s32, f32, void *, u32, s32);
extern s32 rand_int_mp_us(s32, s32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void gravity_up_at_mp(void *, void *, s32);
extern void func_003886E8(void *, void *, f32);

void explosion_effects_spawn(u8 *a0, s32 a1, s32 a2) {
    vu0_v4 sphere;
    vu0_v4 d;
    vu0_v4 mid;
    vu0_v4 p50;
    vu0_v4 v60;
    vu0_v4 p70;
    vu0_v4 p80;
    f32 heading;
    s32 n;
    s32 i;
    s32 j;
    s32 m;
    s32 s;
    vu0_v4 *pos = (vu0_v4 *)(a0 + 0x10);

    sphere = *pos;
    sphere.w = 2.0f;
    if (sphere_in_view_mp(&sphere, 0, 48.0f) == 1) {
        blast_fog_flash_start(*(void **)(a0 + 0x68), func_003887C8(pos, mp_game_cameras_us));
        mp_game_cameras_us[0].w28 = 0x28;
        mp_game_cameras_us[0].f20 = 0.1f;
        mp_game_cameras_us[0].w2C = 0;
    }
    func_L39_005B69C0(a0, zero_vector_mp_us, pos, 0, 0, 0, -1, 0,
                      0.0f, 0.0f, 0.0f, 0.0f, 9.0f, 0.0f, 20.0f, 0, -1, 0, 0x1010001);
    vec_sub_ba(&d, mp_game_cameras_us, pos);
    func_00388830(&d, &d, 0.5f);
    vec_add_ab(&mid, pos, &d);
    *pos = mid;
    heading = func_00388A28(mp_game_cameras_us[0].pos.x - *(f32 *)(a0 + 0x10),
                            mp_game_cameras_us[0].pos.y - *(f32 *)(a0 + 0x14));

    n = 20;
    switch (a2) {
    case 2:
        n = 10;
        break;
    case 3:
        n = 5;
        break;
    case 4:
        n = 1;
        break;
    }
    s = 1;
    for (i = 0; i < n; i++) {
        f32 a;
        f32 b;
        u8 *q;
        p50.x = mid.x + rand_range_signed_mp_us(0.0f, 1.0f);
        s = -s;
        p50.y = mid.y + rand_range_signed_mp_us(0.0f, 1.0f);
        p50.z = mid.z + rand_range_signed_mp_us(0.0f, 1.0f);
        a = rand_range_mp_us(0.016666668f, 0.033333335f);
        b = rand_range_signed_mp_us(0.0f, 1.3962634f);
        func_0037E4B8(&v60, a, func_00389380(heading, rand_range_signed_mp_us(0.0f, 1.5707964f)), b);
        q = particle_spawn_smoke_us(&p50, 0.0f, 1.0f, 1.01f, s, 315000.0f, &v60, 0x7F60A0FF, 1);
        if (q != 0) {
            s32 r;
            u8 *data;
            r = rand_int_mp_us(0x28, 0x46);
            q[9] = 0x44;
            *(s16 *)(q + 0xA) = r;
            data = q + 0x20;
            *(s32 *)(data + 4) = 3;
            r = rand_int_mp_us(1, 10);
            data[0xA] = 0x40;
            *(f32 *)(data + 0x1C) = r;
            data[0xB] = q[0xA];
        }
    }

    n = 32;
    switch (a2) {
    case 2:
        n = 16;
        break;
    case 3:
        n = 8;
        break;
    case 4:
        n = 2;
        break;
    }
    for (j = 0; j < n; j++) {
        s32 k;
        s32 col;
        s32 r;
        f32 sz;
        f32 big;
        f32 sp;
        f32 yaw;
        u8 *q;
        k = rand_range_signed_mp_us(2.0f, 5.0f);
        r = rand_int_mp_us(0x32, 0x50);
        p50.x = mid.x + rand_range_signed_mp_us(0.0f, 0.1f);
        p50.y = mid.y + rand_range_signed_mp_us(0.0f, 0.1f);
        p50.z = mid.z + rand_range_signed_mp_us(0.0f, 0.1f);
        sz = rand_range_mp_us(0.35f, 0.75f);
        sp = rand_range_mp_us(4.0f, 8.0f);
        yaw = func_00389380(heading, rand_range_signed_mp_us(0.0f, 1.3962634f));
        sp *= 0.016666668f;
        big = sz * 210000.0f;
        v60.x = func_00388960(yaw) * sp;
        v60.y = func_00388978(yaw) * sp;
        v60.z = 0.0f;
        v60.z = rand_range_mp_us(0.0f, 12.0f) * 0.016666668f;
        col = r;
        particle_spawn_flame(&p50, &v60, col, 0x7F7F7F, k, 0x7F, 0x7F, big, 2100.0f, 0.004055555909872055f, 1);
        p70.x = p50.x + rand_range_signed_mp_us(0.0f, 0.01f);
        p70.y = p50.y + rand_range_signed_mp_us(0.0f, 0.01f);
        p70.z = p50.z + rand_range_signed_mp_us(0.0f, 0.01f);
        particle_spawn_flame(&p70, &v60, col, 0x7F7F7F, -k, 0x7F, 0x7F, big, 2100.0f, 0.004055555909872055f, 1);
        k *= 2;
        sz *= 6.0f;
        q = particle_spawn_flame(&p50, &v60, col, 0x202080, -k, 0x30, 0x30, sz * 210000.0f, 4200.0f, 0.004055555909872055f, 1);
        if (q != 0) {
            q[2] = *particle_texture_table_mp_us[0x35];
        }
    }

    vec_sub_ba(&p50, mp_game_cameras_us, &mid);
    func_00388830(&p50, &p50, 1.0f);
    vec_add_ab(&mid, &mid, &p50);

    n = 20;
    switch (a2) {
    case 2:
        n = 10;
        break;
    case 3:
        n = 5;
        break;
    case 4:
        n = 1;
        break;
    }
    for (m = 0; m < n; m++) {
        s32 k;
        s32 r;
        f32 sz;
        u8 *q;
        gravity_up_at_mp(&p70, &p70, 0);
        func_003886E8(&v60, &p70, -(rand_range_mp_us(0.2f, 3.0f) * 0.016666668f));
        r = rand_int_mp_us(0x5A, 0xB4);
        k = rand_range_signed_mp_us(1.0f, 2.0f);
        sz = rand_range_mp_us(0.5f, 1.5f) * 210000.0f;
        p80.x = mid.x + rand_range_signed_mp_us(0.0f, 0.75f);
        p80.y = mid.y + rand_range_signed_mp_us(0.0f, 0.75f);
        p80.z = mid.z + rand_range_signed_mp_us(0.0f, 0.75f);
        q = particle_spawn_smoke_us(&p80, 0.0f, 1.0f, 1.01f, k, sz, &v60, 0x7F202020, 1);
        if (q != 0) {
            u8 *data;
            *(s16 *)(q + 0xA) = r;
            q[3] = 0x44;
            q[9] = 0x44;
            data = q + 0x20;
            k = rand_int_mp_us(7, 0xF);
            *(s32 *)(data + 4) = 3;
            data[0xA] = 0x7F;
            *(f32 *)(data + 0x1C) = k;
            data[0xB] = q[0xA];
        }
    }
}
/* localdecomp:end func_L39_0053F478 */
