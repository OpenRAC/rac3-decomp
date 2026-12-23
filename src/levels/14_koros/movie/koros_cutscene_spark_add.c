#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L14_0040E918 */
extern vu0_v4 D_L14_001E20C0;
extern void func_003C4098(void *, void *, void *, f32);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);
/* Draw callback: draws a glow billboard halfway between the camera and a point above the given
   moby. */
void func_L14_0040E918(u8 *moby) {
    vu0_v4 offset;
    vu0_v4 position;
    vu0_v4 camera;
    vu0_v4 moby_pos;
    *(vu0_q *)&offset = 0;
    offset.y = 2.0f;
    offset.z = 6.0f;
    if (moby != 0) {
        camera = D_L14_001E20C0;
        moby_pos = *(vu0_v4 *)(moby + 0x10);
        func_003C4098(&position, &camera, &moby_pos, 0.5f);
        vec_add_ab(&position, &position, &offset);
        func_003D9508(&position, 0xB, 0x30406080, 1, 15.0f, 0.08f, 0.0f);
    }
}
/* localdecomp:end func_L14_0040E918 */

/* localdecomp:start func_L14_0040E9D0 */
extern int D_L14_001EEC50[];

/* Returns the index of the first free spark record of 40 (life at or below zero), or -1 if all
   are busy. */
int func_L14_0040E9D0(void)
{
    int i;
    int *sparks = D_L14_001EEC50;
    int *life = sparks + 4;
    for (i = 0; i < 0x28; i++) {
        if (*life <= 0)
            return i;
        life += 8;
    }
    return -1;
}
/* localdecomp:end func_L14_0040E9D0 */

/* localdecomp:start func_L14_0040EA08 */
extern s32 D_L14_001E64B4[];
extern u8 D_L14_001EF150[];
/* On scene frame 1, clears the 40 spark records and the 14 debris streak records. */
void func_L14_0040EA08(void) {
    s32 i;
    u8 *record;
    u8 *streaks;
    if (D_L14_001E64B4[0] == 1) {
        record = (u8 *)D_L14_001EEC50;
        for (i = 39; i >= 0; i--) {
            qzero(record);
            *(s32 *)(record + 0x10) = 0;
            record += 0x20;
        }
        streaks = D_L14_001EF150;
        for (i = 0; i < 14; i++) {
            record = streaks + i * 0x30;
            qzero(record);
            qzero(record + 0x10);
            *(s32 *)(record + 0x24) = 0;
        }
    }
}
/* localdecomp:end func_L14_0040EA08 */

/* localdecomp:start func_L14_0040EA78 */
typedef struct {
    u8 pad[0x34];
    s32 f34;
} S_40EA78;
extern S_40EA78 D_L14_001E6480;
extern vu0_v4 D_L14_001D66B0 __attribute__((section(".sdata")));
extern vu0_v4 D_L14_001E20E0;
__asm__(".extern D_L14_001D6BC0, 4");
__asm__(".extern D_L14_001D6BC4, 4");
__asm__(".extern D_L14_001D6BC8, 4");
__asm__(".extern D_L14_001D6BD0, 4");
__asm__(".extern D_L14_001D6C18, 4");
extern s32 D_L14_001D6BC0;
extern s32 D_L14_001D6BC4;
extern s32 D_L14_001D6BC8;
extern f32 D_L14_001D6BD0;
extern s32 D_L14_001D6C18;
extern void func_0038D570(void *, void *);
extern void func_L14_003F9A10(void *, void *, f32);
extern void func_003D9740(void *, s32, s32, s32, s32, f32);
extern void func_L01_0040A8C0(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
/* Draw callback of the cutscene effect: draws each live spark as a growing, fading ring and ages
   it, and until scene frame 0x466 draws the widening streaks. */
void func_L14_0040EA78(void) {
    vu0_v4 matrix[4];
    vu0_v4 start;
    vu0_v4 b;
    u8 *spark;
    u8 *streak;
    u8 *end;
    s32 i;
    s32 alpha;
    f32 life_left;
    spark = (u8 *)D_L14_001EEC50;
    for (i = 39; i >= 0; i--) {
        if (*(s32 *)(spark + 0x10) >= 0) {
            func_0038D570(matrix, &D_L14_001E20E0);
            matrix[3] = D_L14_001D66B0;
            func_L14_003F9A10(matrix, matrix, *(f32 *)(spark + 0xC));
            alpha = D_L14_001D6BC4;
            life_left = (f32)*(s32 *)(spark + 0x10) / (f32)D_L14_001D6BC8;
            matrix[3] = *(vu0_v4 *)spark;
            func_003D9740(matrix, D_L14_001D6BC0, ((s32)(life_left * 0.6f * (f32)alpha) << 24) | (alpha << 16) | (alpha << 8) | alpha, 10, 1, 0.0f);
            *(f32 *)(spark + 0xC) += life_left * D_L14_001D6BD0;
            *(s32 *)(spark + 0x10) -= 1;
        }
        spark += 0x20;
    }
    if (D_L14_001E6480.f34 < 0x466) {
        for (i = 0; i < 14; i++) {
            streak = D_L14_001EF150 + i * 0x30;
            if (*(s32 *)(streak + 0x24) >= 0) {
                start = *(vu0_v4 *)streak;
                b = *(vu0_v4 *)(streak + 0x10);
                func_L01_0040A8C0(&start, &b, 0x16, 1, D_L14_001D6C18, D_L14_001D6C18, 0, 0, *(f32 *)(streak + 0x20), 2.0f, 0.0f);
                *(f32 *)(streak + 0x20) += 0.008f;
            }
        }
    }
}
/* localdecomp:end func_L14_0040EA78 */

/* localdecomp:start func_L14_0040EC48 */
typedef struct {
    u8 pad[0x184];
    u8 *p184;
} S_40EC48;
extern S_40EC48 D_L14_0021F958;
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern void func_L01_0044FB80(void *, void *, f32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, u32, u32, s32, f32, f32, f32);
extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern f32 func_L01_00443A18(f32, f32);
/* Spawns a burst of 15 to 20 spinning sprites scattered round a point, each drifting outward,
   about half with an extra small spark. */
void func_L14_0040EC48(void *position) {
    vu0_v4 center;
    vu0_v4 point;
    vu0_v4 velocity;
    s32 count;
    s32 n;
    s32 life;
    s32 life2;
    s32 spin;
    s32 c;
    f32 speed;
    f32 size;
    f32 radius;
    f32 yaw;
    u8 *particle;
    vu0_v4 *pp;
    f32 end_size;
    center = *(vu0_v4 *)position;
    pp = &center;
    count = func_00382498(15, 20);
    speed = func_003824E0(0.0f, 0.035f);
    for (n = 0; n < count; n++) {
        life = (func_00382498(100, 150) * 5 + 2) / 6;
        size = func_003824E0(1.0f, 2.0f);
        end_size = size + size;
        point = *pp;
        radius = func_003824E0(0.6f, 3.0f);
        yaw = func_003824E0(-3.1415927f, 3.1415927f);
        func_L01_0044FB80(&point, &point, radius, yaw, func_003824E0(-3.1415927f, 3.1415927f));
        vec_sub_ab(&velocity, &point, pp);
        func_0038CF68(&velocity, &velocity, speed);
        spin = func_00382498(-1, 1);
        particle = func_L01_00475C60(&point, &velocity, life, spin, 0x7F407FFF, 0x001020FF, 0, size * 210000.0f, end_size * 210000.0f, 0.0f);
        if (particle != 0) {
            particle[9] = 0xF2;
            particle[2] = D_L14_0021F958.p184[3];
            if (func_00382468(2) == 0) {
                particle[3] = 0x44;
            }
        }
        if (func_00382468(2) == 0) {
            func_0038CF68(&velocity, &velocity, func_003824E0(0.1f, 0.3f));
            c = (s32)func_L01_00443A18(2.0f, 5.0f);
            life2 = (func_00382498(40, 65) * 5 + 2) / 6;
            particle = func_L01_004713C8(&point, &velocity, life2, 0x7F407FFF, c, 0x7F, 0x7F, func_003824E0(0.5f, 1.0f) * 210000.0f, 0.0f, 0.0f, 1);
            if (particle != 0) {
                particle[9] = 0xF2;
                if (func_00382468(2) == 0) {
                    particle[3] = 0x44;
                }
            }
        }
    }
}
/* localdecomp:end func_L14_0040EC48 */

/* localdecomp:start func_L14_0040EF88 */
/* PAL port of the NTSC-U match src/us/levels/func_L14_0040C0A8.c */
#include "vu0.h"

/* NTSC-U counterpart of func_L14_0040EF88 (src/levels/14_koros/L14_0040E918.c): queues one spark at a random
 * point on a cone around the centre, into the D_L14_001EEC50_0040C0A8 record list */

extern s32 D_001D6BE0_sda;
__asm__(".extern D_001D6BE0_sda, 4");
extern s32 D_001D6BF0_sda;
__asm__(".extern D_001D6BF0_sda, 4");
extern f32 D_001D6BBC_sda;
__asm__(".extern D_001D6BBC_sda, 4");
extern f32 D_001D6BB8_sda;
__asm__(".extern D_001D6BB8_sda, 4");
extern s32 D_001D6C00_sda;
__asm__(".extern D_001D6C00_sda, 4");
extern f32 D_001D6C08_sda;
__asm__(".extern D_001D6C08_sda, 4");
extern f32 D_001D6C10_sda;
__asm__(".extern D_001D6C10_sda, 4");
extern f32 D_001D6C14_sda;
__asm__(".extern D_001D6C14_sda, 4");
extern f32 D_001D6BD0_sda;
__asm__(".extern D_001D6BD0_sda, 4");
extern s32 D_001D6BCC_sda;
__asm__(".extern D_001D6BCC_sda, 4");
extern s32 D_001D6BC8_sda;
__asm__(".extern D_001D6BC8_sda, 4");

extern s32 D_L14_001E64B4_0040C0A8[];
extern u8 D_L14_001E20E0_0040C0A8[];
extern u8 D_L14_001D66B0_0040C0A8;
extern u8 D_L14_001EEC50_0040C0A8[];

extern void func_0038D570(void *, void *);
extern void func_L14_003F9A10(void *, void *, f32);
extern s32 func_L14_0040E9D0(void);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern void func_003C4C18(void *, f32);
extern s32 func_00382498(s32, s32);
extern void func_L14_0040EC48(void *);

/* Adds one spark at a point on a cone round a fixed center, its angle advancing each frame after
   the start frame, then spawns a particle burst there. */
void func_L14_0040EF88(f32 yaw_deg, f32 tilt_deg, void *moby, s32 start_frame, s32 spin_forward) {
    u8 center[16] __attribute__((aligned(16)));
    u8 origin[16] __attribute__((aligned(16)));
    f32 offset[4];
    u8 point[16] __attribute__((aligned(16)));
    f32 matrix[16];
    u8 burst_pos[16] __attribute__((aligned(16)));
    s32 age;
    s32 idx;
    f32 yaw;
    f32 tilt;
    f32 s;
    f32 c;
    u8 *spark;

    age = D_L14_001E64B4_0040C0A8[0] - (start_frame * 5 + 2) / 6;
    *(vu0_q *)center = *(vu0_q *)&D_001D6BE0_sda;
    yaw = yaw_deg * 0.017453292f;
    vec_add_ab(center, &D_001D6BE0_sda, &D_001D6BF0_sda);
    tilt = tilt_deg * 0.017453292f;
    func_0038D570(matrix, D_L14_001E20E0_0040C0A8);
    *(vu0_q *)(matrix + 12) = *(vu0_q *)&D_L14_001D66B0_0040C0A8;
    func_L14_003F9A10(matrix, matrix, D_001D6BBC_sda);
    if (age < D_001D6C00_sda) {
        idx = func_L14_0040E9D0();
        if (idx != -1) {
            *(vu0_q *)origin = *(vu0_q *)center;
            if (spin_forward != 0) {
                s = (f32)age;
                yaw = func_0038DAB8(yaw, s * D_001D6C08_sda * 0.017453292f);
                s = s * D_001D6C10_sda;
                tilt = func_0038DAB8(tilt, s * 0.017453292f);
            } else {
                s = (f32)age;
                yaw = func_0038DB00(yaw, s * D_001D6C08_sda * 0.017453292f);
                s = s * D_001D6C10_sda;
                tilt = func_0038DB00(tilt, s * 0.017453292f);
            }
            c = func_0038D0B0(tilt);
            offset[0] = D_001D6BB8_sda * c * func_0038D098(yaw);
            offset[1] = D_001D6BB8_sda * c * func_0038D0B0(yaw);
            offset[2] = D_001D6BB8_sda * func_0038D098(tilt);
            func_003C4C18(offset, D_001D6C14_sda);
            vec_add_ab(point, origin, offset);
            spark = D_L14_001EEC50_0040C0A8 + (idx << 5);
            *(vu0_q *)spark = *(vu0_q *)point;
            *(f32 *)(spark + 0xC) = D_001D6BD0_sda;
            *(s32 *)(spark + 0x10) = func_00382498(D_001D6BCC_sda, D_001D6BC8_sda);
            *(vu0_q *)burst_pos = *(vu0_q *)spark;
            func_L14_0040EC48(burst_pos);
        }
    }
}
/* localdecomp:end func_L14_0040EF88 */

/* localdecomp:start func_L14_0040F1B8 */
#include "vu0.h"
extern vu0_v4 D_L14_001E20C0;
extern u8 D_L14_001EF150[];
extern s32 D_001D6BE0_sda;
__asm__(".extern D_001D6BE0_sda, 4");
extern s32 D_001D6BF0_sda;
__asm__(".extern D_001D6BF0_sda, 4");
extern f32 D_001D6C1C_sda;
__asm__(".extern D_001D6C1C_sda, 4");
extern void func_003C4C18(void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern u8 *func_L01_003F79D8_0040F1B8(void *, s32, s32, s32, void *, void *, void *, f32, f32, s32, s32, s32, s32);
/* Breaks piece `piece` off the moby: records a streak from a fixed center towards the camera,
   then throws the piece as a spinning drop. Does nothing if that streak is in use. */
void func_L14_0040F1B8(u8 *moby, u32 piece) {
    u8 *streak;
    u8 *streak_end;
    u8 *drop;
    vu0_v4 center;
    vu0_v4 velocity;
    f32 scale;
    if (piece < 15) {
        streak = D_L14_001EF150 + piece * 0x30;
        if (*(s32 *)(streak + 0x24) > 0) {
            return;
        }
        *(vu0_q *)&center = *(vu0_q *)&D_001D6BE0_sda;
        vec_add_ab(&center, &D_001D6BE0_sda, &D_001D6BF0_sda);
        streak_end = D_L14_001EF150 + 0x10 + piece * 0x30;
        *(vu0_v4 *)streak = center;
        vec_sub_ab(streak_end, &D_L14_001E20C0, &center);
        func_003C4C18(streak_end, 40.0f);
        func_0038CF68(streak_end, streak_end, func_003824E0(40.0f, 60.0f));
        vec_add_ba(streak_end, streak_end, &center);
        *(f32 *)(streak + 0x20) = func_003824E0(0.05f, 0.3f);
        *(s32 *)(streak + 0x24) = 200;
        qzero(&velocity);
        drop = func_L01_003F79D8_0040F1B8(moby, 2, *(s16 *)(moby + 0xAA), piece, moby + 0x10, moby + 0xF0, &velocity,
                              func_003824E0(-D_001D6C1C_sda, D_001D6C1C_sda), 0.0f, 0xFF, 0xB4, 0, 0x80);
        if (drop != 0) {
            scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
            *(f32 *)(drop + 0x2C) = *(f32 *)(*(u8 **)(drop + 0x24) + 0x24) * scale + func_003824E0(0.0f, 0.1f);
        }
    }
}
/* localdecomp:end func_L14_0040F1B8 */
