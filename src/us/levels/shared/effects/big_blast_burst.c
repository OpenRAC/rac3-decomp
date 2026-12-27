#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 angle_add_us(f32, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/effects_types.h"
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));


/* localdecomp:start func_L01_003499E8 */
#include "vu0.h"


extern BigBlastCameraShake D_L01_001E2A40_0034A3C8[] __asm__("D_L01_001E2AC0");
extern u8 *particle_type_textures_us[];
extern s32 sphere_in_view(void *, s32, f32);
extern f32 vec_distance_us(void *, void *);
extern void blast_fog_flash_start_us(u8 *, f32);
extern void blast_pieces_spawn_us(void *, void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern struct BigBlastBurstRecord2 *particle_spawn_smoke_us(void *, f32, f32, f32, s32, f32, void *, u32, s32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern struct BigBlastBurstRecord2 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 hero_gravity_down_us[];
extern void vec_scale_us(f32 *, f32 *, f32);

/* The big blast's opening burst: starts a fog flash and camera shake if the point is in view,
   throws blast pieces, pulls the moby half a unit toward the camera and scatters sparks, fire and
   dark smoke around it. detail_level 2 to 4 cuts the particle counts. */
void big_blast_burst_us(struct Moby *a0, f32 *a1, s32 a2) {
    vu0_v4 sphere;
    vu0_v4 d;
    vu0_v4 mid;
    vu0_v4 p50;
    vu0_v4 v60;
    vu0_v4 p70;
    f32 heading;
    s32 n;
    s32 i;
    s32 j;
    s32 m;
    s32 s;
    vu0_v4 *pos = &a0->position;

    sphere = *pos;
    sphere.w = 2.0f;
    if (sphere_in_view(&sphere, 0, 48.0f) == 1) {
        blast_fog_flash_start_us(a0->pvar, vec_distance_us(pos, D_L01_001E2A40_0034A3C8));
        D_L01_001E2A40_0034A3C8[0].unk_28 = 0x28;
        D_L01_001E2A40_0034A3C8[0].unk_20 = 0.1f;
        D_L01_001E2A40_0034A3C8[0].unk_2C = 0;
    }
    blast_pieces_spawn_us(a0, zero_vector_us_l01, pos, 0, 0, 0, -1, 0,
                      0.0f, 0.0f, 0.0f, 0.0f, 9.0f, 0.0f, 20.0f, 0, -1, 0, 0x1010001);
    vec_sub_ba(&d, D_L01_001E2A40_0034A3C8, pos);
    vec_set_length_us(&d, &d, 0.5f);
    vec_add_ab(&mid, pos, &d);
    *pos = mid;
    heading = fast_atan2_us(D_L01_001E2A40_0034A3C8[0].pos.x - a0->position.x,
                            D_L01_001E2A40_0034A3C8[0].pos.y - a0->position.y);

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
        struct BigBlastBurstRecord2 *q;
        p50.x = mid.x + rand_range_signed_us(0.0f, 1.0f);
        s = -s;
        p50.y = mid.y + rand_range_signed_us(0.0f, 1.0f);
        p50.z = mid.z + rand_range_signed_us(0.0f, 1.0f);
        a = rand_range_us(0.0166666675f, 0.0333333351f);
        b = rand_range_signed_us(0.0f, 1.3962634f);
        dir_from_angles_us(&v60, a, angle_add_us(heading, rand_range_signed_us(0.0f, 1.5707964f)), b);
        q = particle_spawn_smoke_us(&p50, 0.0f, 1.0f, 1.01f, s, 315000.0f, &v60, 0x7F60A0FF, 1);
        if (q != 0) {
            s32 r;
            struct BigBlastBurstRecord *data;
            r = rand_int_us(0x28, 0x46);
            q->unk_09 = 0x44;
            q->unk_0A = (r);
            data = (u8 *)q + 0x20;
            data->unk_04 = 3;
            r = rand_int_us(1, 10);
            data->unk_0A = 0x40;
            data->unk_1C = (r);
            data->unk_0B = q->unk_0A;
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
        struct BigBlastBurstRecord2 *q;
        k = rand_range_signed_us(2.0f, 5.0f);
        r = rand_int_us(0x32, 0x50);
        p50.x = mid.x + rand_range_signed_us(0.0f, 0.1f);
        p50.y = mid.y + rand_range_signed_us(0.0f, 0.1f);
        p50.z = mid.z + rand_range_signed_us(0.0f, 0.1f);
        sz = rand_range_us(0.35f, 0.75f);
        sp = rand_range_us(4.0f, 8.0f);
        yaw = angle_add_us(heading, rand_range_signed_us(0.0f, 1.3962634f));
        sp *= 0.0166666675f;
        big = sz * 210000.0f;
        v60.x = fast_cos_us(yaw) * sp;
        v60.y = fast_sin_us(yaw) * sp;
        v60.z = 0.0f;
        v60.z = rand_range_us(0.0f, 12.0f) * 0.0166666675f;
        col = (r);
        particle_spawn_flame(&p50, &v60, col, 0x7F7F7F, k, 0x7F, 0x7F, big, 2100.0f, 0.00405555591f, 1);
        p70.x = p50.x + rand_range_signed_us(0.0f, 0.01f);
        p70.y = p50.y + rand_range_signed_us(0.0f, 0.01f);
        p70.z = p50.z + rand_range_signed_us(0.0f, 0.01f);
        particle_spawn_flame(&p70, &v60, col, 0x7F7F7F, -k, 0x7F, 0x7F, big, 2100.0f, 0.00405555591f, 1);
        k *= 2;
        sz *= 6.0f;
        q = particle_spawn_flame(&p50, &v60, col, 0x202080, -k, 0x30, 0x30, sz * 210000.0f, 4200.0f, 0.00405555591f, 1);
        if (q != 0) {
            q->unk_02 = *particle_type_textures_us[0x35];
        }
    }

    vec_sub_ba(&p50, D_L01_001E2A40_0034A3C8, &mid);
    vec_set_length_us(&p50, &p50, 1.0f);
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
        struct BigBlastBurstRecord2 *q;
        vec_scale_us(&v60.x, hero_gravity_down_us, -(rand_range_us(0.2f, 3.0f) * 0.0166666675f));
        r = (rand_int_us(0x5A, 0xB4));
        k = rand_range_signed_us(1.0f, 2.0f);
        sz = rand_range_us(0.5f, 1.5f) * 210000.0f;
        p70.x = mid.x + rand_range_signed_us(0.0f, 0.75f);
        p70.y = mid.y + rand_range_signed_us(0.0f, 0.75f);
        p70.z = mid.z + rand_range_signed_us(0.0f, 0.75f);
        q = particle_spawn_smoke_us(&p70, 0.0f, 1.0f, 1.01f, k, sz, &v60, 0x7F202020, 1);
        if (q != 0) {
            struct BigBlastBurstRecord *data;
            q->unk_0A = r;
            q->unk_03 = 0x44;
            q->unk_09 = 0x44;
            data = (u8 *)q + 0x20;
            k = rand_int_us(7, 0xF);
            data->unk_04 = 3;
            data->unk_0A = 0x7F;
            data->unk_1C = (k);
            data->unk_0B = q->unk_0A;
        }
    }
}
/* localdecomp:end func_L01_003499E8 */
