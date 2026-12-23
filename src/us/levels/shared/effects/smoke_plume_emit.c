#include "names/us/levels/level_41.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L41_0041BAF8 (src/levels/shared/L41_0041B9C8.c). */
#include "common.h"
#include "vu0.h"
extern s32 *local_player_count_ptr_us;
extern s32 sphere_in_view_mp(void *, s32, f32);


/* localdecomp:start func_L41_0041B230 */
extern f32 camera_shake_record_l41_us[];
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern s32 rand_int_mp_us(s32, s32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);

void smoke_plume_emit(f32 *pos, s32 count, u32 arg2, f32 scale) {
    vu0_v4 probe;
    vu0_v4 p2;
    vu0_v4 dir;
    s32 sign = 1;
    s32 i;
    f32 ang;
    f32 r;
    f32 a;
    f32 b;
    u8 *p;
    u8 *q;
    *(vu0_q *)&probe = *(vu0_q *)pos;
    probe.w = 5.0f;
    if (sphere_in_view_mp(&probe, 0, 128.0f) != -1) {
        ang = func_00388A28(camera_shake_record_l41_us[0] - pos[0], camera_shake_record_l41_us[1] - pos[1]);
        if (!(*local_player_count_ptr_us < 3)) {
            count /= 3;
        }
        for (i = 0; i < count; i++) {
            sign = -sign;
            p2.x = pos[0] + rand_range_signed_mp_us(0.0f, 1.0f) * scale;
            p2.y = pos[1] + rand_range_signed_mp_us(0.0f, 1.0f) * scale;
            p2.z = pos[2] + rand_range_signed_mp_us(0.0f, 1.0f) * scale;
            r = rand_range_mp_us(0.0166666675f, 0.0333333351f) * scale;
            a = rand_range_signed_mp_us(0.0f, 1.3962634f);
            b = func_00389380(ang, rand_range_signed_mp_us(0.0f, 1.5707964f));
            func_0037E4B8(&dir, r, b, a);
            p = particle_spawn_smoke_us(&p2, 0.0f, 1.0f, 1.05f, scale * 1.5f * 210000.0f, sign, &dir, arg2, 0);
            if (p != 0) {
                q = p + 0x20;
                *(s16 *)(p + 0xA) = (rand_int_mp_us(40, 70));
                p[9] = 0x44;
                *(s32 *)(q + 4) = 3;
                *(f32 *)(q + 0x1C) = (f32)((rand_int_mp_us(1, 10)));
                q[0xA] = 0x40;
                p[3] = 0x44;
                q[0xB] = p[0xA];
            }
        }
    }
}
/* localdecomp:end func_L41_0041B230 */
