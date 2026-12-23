#include "common.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern void func_L01_004AA7E8(void *, s32);

/* declared by functions of L30_003501B0.c, which this file was cut from */
extern s32 D_L30_001DD740;

/* localdecomp:start func_L30_003502D0 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003502D0;
typedef struct { u8 pad0[4]; s32 x4; } MV_003502D0;
typedef struct {
    u8 pad0[0x10]; V4_003502D0 x10;
    u8 pad20[0x68 - 0x20]; MV_003502D0 *x68;
} MM_003502D0;
typedef struct {
    u8 pad0[4]; s32 x4; u8 b8; u8 pad9; s16 hA; f32 xC; V4_003502D0 x10;
} A_003502D0;
typedef struct {
    MM_003502D0 *x0;
    s32 x4;
    s16 h8;
    u16 hA;
    u16 hC;
    u16 hE;
    f32 x10;
    f32 x14;
    f32 x18;
} B_003502D0;

__asm__(".extern D_L30_001DD740, 4");
extern s32 D_L30_001DD740;
__asm__(".extern D_L30_001DD82C, 4");
extern f32 D_L30_001DD82C;
__asm__(".extern D_L30_001DD830, 4");
extern f32 D_L30_001DD830;
__asm__(".extern D_L30_001DD834, 4");
extern f32 D_L30_001DD834;
__asm__(".extern D_L30_001DD838, 4");
extern f32 D_L30_001DD838;
__asm__(".extern D_L30_001DD83C, 4");
extern f32 D_L30_001DD83C;
__asm__(".extern D_L30_001DD840, 4");
extern f32 D_L30_001DD840;
__asm__(".extern D_L30_001DD844, 4");
extern f32 D_L30_001DD844;
__asm__(".extern D_L30_001DD850, 4");
extern s32 D_L30_001DD850;
__asm__(".extern D_L30_001DD81C, 4");
extern s32 D_L30_001DD81C;
__asm__(".extern D_L30_001DD828, 4");
extern f32 D_L30_001DD828;
__asm__(".extern D_L30_001DD810, 4");
extern s32 D_L30_001DD810[] __attribute__((section(".sdata")));

extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_L03_0034B148(s32, s32, f32);

/* Particle update callback for the burst left by the exploding shot. On the first frame it
   places the particle at a random point near the shot and gives it an outward speed with a
   constant deceleration; every frame it moves it and animates color, size and roll. */
void func_L30_003502D0(A_003502D0 *particle, B_003502D0 *data) {
    MM_003502D0 *owner;
    MV_003502D0 *owner_vars;
    f32 angle;
    f32 radius;
    f32 t;
    f32 start_distance;
    f32 travel;
    f32 life;
    s32 n;
    f32 age_phase;
    f32 sa;
    f32 sb;
    f32 roll_start;
    f32 roll_end;
    V4_003502D0 tmp;
    u16 e;
    f32 fb;
    f32 fa;
    s32 color_index;
    s32 data_valid;

    if (data == 0) {
        return;
    }
    owner = data->x0;
    data_valid = data->x4;
    owner_vars = owner->x68;
    if (owner == 0 || data_valid == 0) {
        return;
    }
    if (data->hA & 1) {
        angle = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        radius = func_003824E0(0.0f, D_L30_001DD82C);
        particle->x10.x = func_0038D098(angle) * radius;
        particle->x10.z = func_0038D0B0(angle) * radius;
        particle->x10.y = 0.0f;
        vec_add_ba(&particle->x10, &particle->x10, &owner->x10);
        t = func_L03_0034B440(1, 0, 0, owner_vars->x4 - D_L30_001DD740 + D_L30_001DD850, D_L30_001DD850 + 1, 1.0f);
        vec_sub_ba(&tmp, &particle->x10, &owner->x10);
        start_distance = func_0038CEA8(&tmp);
        travel = func_003C4088(D_L30_001DD830, D_L30_001DD834, t) - start_distance;
        n = D_L30_001DD850;
        life = data->h8;
        data->x14 = angle;
        /* Initial speed and deceleration that cover the distance d in exactly h frames. */
        data->x10 = (travel + travel) / life;
        data->x18 = (travel * -2.0f) / (life * life);
        if (D_L30_001DD740 - n / 3 < owner_vars->x4) {
            data->hE = data->hE & ~3;
        } else if (D_L30_001DD740 - n * 2 / 3 < owner_vars->x4) {
            data->hE = (data->hE & ~3) | 1;
        } else {
            data->hE = (data->hE & ~3) | 2;
        }
    }
    age_phase = func_L03_0034B440(1, 0, 0, particle->hA, data->h8, 1.0f);
    e = data->hE;
    fb = (e >> 9) * 0.0078125f;
    fa = ((e & 0x1FC) >> 2) * 0.0078125f;
    color_index = e & 3;
    sa = func_003C4088(D_L30_001DD83C, D_L30_001DD838, fa);
    sb = sa * func_003C4088(D_L30_001DD844, D_L30_001DD840, fb);
    tmp.x = func_0038D098(data->x14) * data->x10;
    tmp.z = func_0038D0B0(data->x14) * data->x10;
    tmp.y = 0.0f;
    data->x10 += data->x18;
    vec_add_ba(&particle->x10, &particle->x10, &tmp);
    particle->x4 = func_0038DBD8(D_L30_001DD810[color_index], D_L30_001DD81C, age_phase);
    roll_start = data->hC & 0xFF;
    roll_end = roll_start + (roll_start + D_L30_001DD828 * data->h8 * (data->hC >> 8) * 0.00390625f);
    particle->b8 = func_003C4088(roll_start, roll_end, func_L03_0034B148(particle->hA, data->h8, 0.0f));
    particle->xC = func_003C4088(sa, sb, age_phase);
}
/* localdecomp:end func_L30_003502D0 */

/* localdecomp:start func_L30_00350690 */
typedef int q_00350690 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[4];
    s32 explosion_frames_left;
    f32 spark_accumulator;
    u8 padC[4];
    q_00350690 light_id;
} V_00350690;
typedef struct {
    u8 pad0[0x10];
    q_00350690 x10;
    u8 pad20[0x68 - 0x20];
    V_00350690 *x68;
} M_00350690;
__asm__(".extern D_L30_001DD740, 4");
extern s32 D_L30_001DD740;
__asm__(".extern D_L30_001DD850, 4");
extern s32 D_L30_001DD850;
__asm__(".extern D_L30_001DD808, 4");
extern s32 D_L30_001DD808;
__asm__(".extern D_L30_001DD800, 4");
extern f32 D_L30_001DD800;
__asm__(".extern D_L30_001DD7E8, 4");
extern f32 D_L30_001DD7E8;
__asm__(".extern D_L30_001DD7E4, 4");
extern s32 D_L30_001DD7E4;
__asm__(".extern D_L30_001DD7E0, 4");
extern s32 D_L30_001DD7E0;
__asm__(".extern D_L30_001DD7F0, 4");
extern s32 D_L30_001DD7F0;
__asm__(".extern D_L30_001DD7EC, 4");
extern s32 D_L30_001DD7EC;
__asm__(".extern D_L30_001DD7D4, 4");
extern s32 D_L30_001DD7D4;
__asm__(".extern D_L30_001DD7D8, 4");
extern s32 D_L30_001DD7D8;
__asm__(".extern D_L30_001DD7F8, 4");
extern f32 D_L30_001DD7F8;
__asm__(".extern D_L30_001DD7FC, 4");
extern f32 D_L30_001DD7FC;
__asm__(".extern D_L30_001DD7F4, 4");
extern f32 D_L30_001DD7F4;
__asm__(".extern D_L30_001DD804, 4");
extern s32 D_L30_001DD804;
__asm__(".extern D_L30_001DD7DC, 4");
extern u8 D_L30_001DD7DC;
__asm__(".extern D_L30_001DD85C, 4");
extern s32 D_L30_001DD85C;
__asm__(".extern D_L30_001DD858, 4");
extern f32 D_L30_001DD858;
__asm__(".extern D_L30_001DD854, 4");
extern s32 D_L30_001DD854;
extern u8 D_L30_001E1340[] __attribute__((section(".sdata")));
extern u8 D_L30_0021F098[];
extern u8 D_L30_001D66B0[] __attribute__((section(".sdata")));
extern void func_L30_0034C8A8(void *, void *);
extern void func_L30_0034C958(void *, f32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_L30_0034CF28(void *, void *, s32, f32, f32);
extern void func_L30_0034DAC0(u8 *p);
/* Draws the exploding shot's blast for this frame from its remaining explosion time: debris from
   the emitter, spinning sparks, and a light that fades out. Once the blast is over it only
   releases the light. */
void func_L30_00350690(void *moby_ptr) {
    M_00350690 *moby = moby_ptr;
    V_00350690 *vars;
    q_00350690 pos;
    s32 life;
    s32 spin_speed;
    s32 spin;
    s32 color;
    s32 end_color;
    s32 red;
    s32 green;
    s32 blue;
    u8 *spark;
    f32 size;
    s32 t;

    vars = moby->x68;
    if (D_L30_001DD740 >= vars->explosion_frames_left) {
        if (D_L30_001DD740 - D_L30_001DD850 < vars->explosion_frames_left) {
            func_L30_0034C8A8(D_L30_001E1340, moby);
        }
        if (D_L30_001DD740 >= vars->explosion_frames_left) {
            if (D_L30_001DD740 - D_L30_001DD808 < vars->explosion_frames_left) {
                vars->spark_accumulator += D_L30_001DD800;
                while (1.0f < vars->spark_accumulator) {
                    {
                        u8 *tb = D_L30_0021F098;
                        vars->spark_accumulator -= 1.0f;
                        pos = moby->x10;
                        func_L30_0034C958(&pos, D_L30_001DD7E8);
                        life = func_00382498(D_L30_001DD7E4, D_L30_001DD7E0);
                        spin_speed = func_00382498(D_L30_001DD7F0, D_L30_001DD7EC);
                        spin = func_00382498(0, 1) ? spin_speed * -1 : spin_speed;
                        color = func_0038DBD8(D_L30_001DD7D4, D_L30_001DD7D8, func_003824E0(0.0f, 1.0f));
                        red = (color >> 8) & 0xFF;
                        green = (color >> 16) & 0xFF;
                        blue = color & 0xFF;
                        red = red * 2 > 0x80 ? 0x80 : red * 2;
                        green = green * 2 > 0x80 ? 0x80 : green * 2;
                        blue = blue * 2 > 0x80 ? 0x80 : blue * 2;
                        end_color = (green << 16) | (red << 8) | blue;
                        size = func_003824E0(D_L30_001DD7FC, D_L30_001DD7F8);
                        spark = func_L01_00475C60(&pos, D_L30_001D66B0, life, spin, color, end_color, size, size * D_L30_001DD7F4, 0.0f, 0);
                        if (spark != 0) {
                            spark[2] = (*(u8 **)(tb + 0x1D4))[D_L30_001DD804];
                            spark[3] = D_L30_001DD7DC;
                        }
                    }
                }
            }
            t = D_L30_001DD740;
            if (t >= vars->explosion_frames_left && t - D_L30_001DD85C < vars->explosion_frames_left) {
                size = func_L03_0034B440(1, 0, 5, (f32)(vars->explosion_frames_left - t + D_L30_001DD85C), (f32)(D_L30_001DD85C + 1), 1.0f);
                size = func_003C4088(0.0f, D_L30_001DD858, 1.0f - size);
                func_L30_0034CF28(&moby->x10, &vars->light_id, D_L30_001DD854, size, 0.0f);
                return;
            }
        }
    }
    func_L30_0034DAC0(&vars->light_id);
}
/* localdecomp:end func_L30_00350690 */
