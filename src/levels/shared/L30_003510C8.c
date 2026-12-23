#include "common.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern s32 D_L30_001DF2C0;
extern f32 func_0038D098(f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* declared by functions of L30_00350EF0.c, which this file was cut from */
extern u8 D_L30_001E1380;
extern void func_L30_003510C8(u8 *, u8 *);

/* localdecomp:start func_L30_003510C8 */
#include "vu0.h"
typedef int q_003510C8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003510C8;
typedef struct {
    u8 p0[0x10];
    V_003510C8 pos;   /* 0x10 */
    u8 p20[0x68 - 0x20];
    u8 *vars;         /* 0x68 */
} M_003510C8;
typedef struct {
    M_003510C8 *moby; /* 0x0 */
    void *p4;
    s16 h8;
    u16 hA;
    u8 pC[4];
    f32 f10;
    f32 f14;
    f32 f18;
} A_003510C8;
typedef struct {
    u8 p0[4];
    s32 i4;
    u8 b8;
    u8 b9;
    s16 hA;
    f32 fC;
    V_003510C8 v10;
    V_003510C8 v20;
    u8 p30[0x3C - 0x30];
    f32 f3C;
} O_003510C8;
typedef struct { u8 p0[0x18]; void *hit; } C_003510C8;

__asm__(".extern D_L30_001DD860, 4");
__asm__(".extern D_L30_001DD864, 4");
__asm__(".extern D_L30_001DD874, 4");
__asm__(".extern D_L30_001DD878, 4");
__asm__(".extern D_L30_001DD87C, 4");
__asm__(".extern D_L30_001DD880, 4");
__asm__(".extern D_L30_001DD884, 4");
__asm__(".extern D_L30_001DD890, 4");
__asm__(".extern D_L30_001DD898, 4");
__asm__(".extern D_L30_001DD8A0, 4");
__asm__(".extern D_L30_001DD8A4, 4");
__asm__(".extern D_L30_001DD8A8, 4");
__asm__(".extern D_L30_001DD8E0, 4");
__asm__(".extern D_L30_001DD8E4, 4");
__asm__(".extern D_L30_001DD8E8, 4");
__asm__(".extern D_L30_001DD8EC, 4");
extern f32 D_L30_001DD860;
extern f32 D_L30_001DD864;
extern f32 D_L30_001DD874;
extern u32 D_L30_001DD878;
extern u32 D_L30_001DD87C;
extern f32 D_L30_001DD880;
extern f32 D_L30_001DD884;
extern f32 D_L30_001DD890;
extern f32 D_L30_001DD898;
extern f32 D_L30_001DD8A0;
extern f32 D_L30_001DD8A4;
extern f32 D_L30_001DD8A8;
extern f32 D_L30_001DD8E0;
extern f32 D_L30_001DD8E4;
extern f32 D_L30_001DD8E8;
extern f32 D_L30_001DD8EC;
extern s32 D_L30_001E138C;
extern C_003510C8 D_L30_001E9000;
__asm__(".extern D_L30_001DF2C0, 16");
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L30_0034CB68(s32, u8 *, s32, s32, s32, s32, float, float);
extern O_003510C8 *func_L30_00442950(void *, void *, s32, s32);
extern s32 func_0038DBD8(f32, u32, u32);

/* Particle update callback for a flamethrower flame. It starts near the moby and flies roughly
   along the aim angle; now and then it tests for world collision and damages what it hits, and
   it leaves trailing particles behind as it goes. */
void func_L30_003510C8(u8 *particle, u8 *data) {
    O_003510C8 *flame = (O_003510C8 *)particle;
    A_003510C8 *flame_data = (A_003510C8 *)data;
    M_003510C8 *moby;
    u8 *vars;
    void *data_valid;
    f32 t;
    V_003510C8 *flame_pos;
    V_003510C8 next_pos;
    V_003510C8 velocity;

    if (flame_data == 0) return;
    moby = flame_data->moby;
    data_valid = flame_data->p4;
    vars = moby->vars;
    if (moby == 0) return;
    if (data_valid == 0) return;
    if (flame_data->hA & 1) {
        V_003510C8 off;
        f32 ang;
        f32 dir;
        f32 s;
        ang = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        *(q_003510C8 *)&flame->v10 = *(q_003510C8 *)&moby->pos;
        off.x = func_0038D098(ang) * D_L30_001DD898;
        off.z = func_0038D0B0(ang) * D_L30_001DD898;
        off.y = 0.0f;
        vec_add_ba(&flame->v10, &flame->v10, &off);
        dir = func_0038DAB8(func_0038DB48(func_003824E0(-D_L30_001DD864, D_L30_001DD864)), *(f32 *)(vars + 0x18));
        flame_data->f18 = func_003824E0(0.0f, 1.0f);
        s = func_003824E0(D_L30_001DD8A0, D_L30_001DD8A4);
        velocity.x = func_0038D098(dir) * s;
        velocity.z = func_0038D0B0(dir) * s;
        velocity.y = 0.0f;
        flame_data->f14 = velocity.z;
        flame_data->f10 = velocity.x;
        flame_data->h8 += (s32)(5.0f / s);
        flame->hA = flame_data->h8;
    }
    flame_pos = &flame->v10;
    t = func_L03_0034B148(flame->hA, flame_data->h8, 0.0f);
    *(q_003510C8 *)&next_pos = *(q_003510C8 *)flame_pos;
    next_pos.x += flame_data->f10;
    next_pos.z += flame_data->f14;
    /* Each particle checks collision on one frame in 16, chosen by its address, to spread the
       cost. */
    if ((D_L30_001DF2C0 & 0xF) == (((s32)flame >> 8) & 0xF) &&
        func_003D3CB0(flame_pos, &next_pos, 1, moby, 0) != 0 && D_L30_001E9000.hit != 0) {
        qzero(&velocity);
        velocity.x = flame_data->f10;
        velocity.z = flame_data->f14;
        func_L30_0034CB68((s32)flame_data->moby, (u8 *)&velocity, 0, -1, (s32)flame_pos, 0, D_L30_001DD860, D_L30_001DD874);
    }
    *(q_003510C8 *)&flame->v10 = *(q_003510C8 *)&next_pos;
    flame_data->f18 += func_003C4088(D_L30_001DD8E8, D_L30_001DD8EC, t);
    if (flame_data->f18 >= 1.0f) {
        O_003510C8 *n;
        f32 ang;
        f32 s;
        ang = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        s = func_003824E0(0.0f, func_003C4088(D_L30_001DD8E4, D_L30_001DD8E0, t));
        flame_data->f18 -= 1.0f;
        n = func_L30_00442950(moby, &D_L30_001E1380, func_00382498(*(s16 *)(&D_L30_001E1380 + 2), *(s16 *)&D_L30_001E1380), D_L30_001E138C);
        if (n != 0) {
            velocity.x = func_0038D098(ang) * s;
            velocity.z = func_0038D0B0(ang) * s;
            velocity.y = 0.0f;
            n->v10.x = velocity.x + flame->v10.x;
            n->v10.y = flame->v10.y;
            n->v10.z = velocity.z + flame->v10.z;
            n->v20.x = n->v10.x;
            n->v20.y = n->v10.y;
            n->v20.z = n->v10.z;
            n->f3C = flame_data->f10 * D_L30_001DD8A8;
        }
    }
    flame_data->f14 += D_L30_001DD884;
    flame->i4 = func_0038DBD8((f32)flame->hA / (f32)flame_data->h8, D_L30_001DD87C, D_L30_001DD878);
    flame->i4 = (flame->i4 & 0xFFFFFF) + ((s32)(func_L03_0034B148(flame_data->h8 - flame->hA, flame_data->h8, D_L30_001DD880) * 128.0f) << 24);
    flame->b8 = 0;
    flame->fC = D_L30_001DD890;
}
/* localdecomp:end func_L30_003510C8 */
