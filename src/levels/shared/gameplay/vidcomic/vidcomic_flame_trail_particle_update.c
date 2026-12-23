#include "common.h"

/* declared by functions of L30_0034EB98.c, which this file was cut from */
extern s32 D_L30_001DF2C0;
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

/* localdecomp:start func_L30_00351558 */
#include "vu0.h"
typedef int q_00351558 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00351558;
typedef struct {
    u8 p0[0x68];
    u8 *vars;      /* 0x68 */
    u8 p6C[0xAA - 0x6C];
    s16 class_id;  /* 0xAA */
} M_00351558;
typedef struct {
    V_00351558 dir;       /* 0x00 */
    M_00351558 *attacker; /* 0x10 */
    s32 flags;            /* 0x14 */
    u8 b18;
    u8 b19;
    u16 class_id;      /* 0x1A */
    f32 f1C;
    s32 f20;
} I_00351558;
typedef struct {
    M_00351558 *moby;  /* 0x0 */
    u8 p4[4];
    u8 b8;
    u8 b9;
    u16 hA;
    f32 fC;
} A_00351558;
typedef struct {
    u8 p0[2];
    u8 b2;
    u8 b3;
    s32 i4;
    u8 p8[2];
    s16 hA;
    s32 iC;
    V_00351558 v10;
    V_00351558 v20;
    u8 p30[0x2C - 0x30 + 0x10];
} O_00351558;
typedef struct { u8 p0[0x18]; M_00351558 *hit; } C_00351558;

__asm__(".extern D_L30_001DD8AC, 4");
__asm__(".extern D_L30_001DD8B0, 4");
__asm__(".extern D_L30_001DD8B4, 4");
__asm__(".extern D_L30_001DD8B8, 4");
__asm__(".extern D_L30_001DD8BC, 4");
__asm__(".extern D_L30_001DD8C0, 4");
__asm__(".extern D_L30_001DD8C4, 4");
__asm__(".extern D_L30_001DD8C8, 4");
__asm__(".extern D_L30_001DD8CC, 4");
__asm__(".extern D_L30_001DD8D0, 4");
__asm__(".extern D_L30_001DD8F4, 4");
__asm__(".extern D_L30_001DD8F8, 4");
__asm__(".extern D_L30_001DD8FC, 4");
__asm__(".extern D_L30_001DD900, 4");
__asm__(".extern D_L30_001DD860, 4");
__asm__(".extern D_L30_001DD958, 4");
__asm__(".extern D_L30_001DD95C, 4");
__asm__(".extern D_L30_001DD960, 4");
__asm__(".extern D_L30_001DD964, 4");
__asm__(".extern D_L30_001DD968, 4");
__asm__(".extern D_L30_001DD96C, 4");
__asm__(".extern D_L30_001DD970, 4");
extern s32 D_L30_001DD8AC;
extern s32 D_L30_001DD8B0;
extern f32 D_L30_001DD8B4;
extern f32 D_L30_001DD8B8;
extern f32 D_L30_001DD8BC;
extern f32 D_L30_001DD8C0;
extern f32 D_L30_001DD8C4;
extern f32 D_L30_001DD8C8;
extern f32 D_L30_001DD8CC;
extern f32 D_L30_001DD8D0;
extern s32 D_L30_001DD8F4;
extern f32 D_L30_001DD8F8;
extern f32 D_L30_001DD8FC;
extern s32 D_L30_001DD900;
extern f32 D_L30_001DD860;
extern s32 D_L30_001DD958;
extern s32 D_L30_001DD95C;
extern f32 D_L30_001DD960;
extern f32 D_L30_001DD964;
extern f32 D_L30_001DD968;
extern f32 D_L30_001DD96C;
extern f32 D_L30_001DD970;
extern u8 D_L30_001E1380[] __attribute__((section(".sdata")));
extern u8 *D_L30_0021F278[];
__asm__(".extern D_L30_0021F278, 16");
extern s32 D_L30_001DF2C0;
__asm__(".extern D_L30_001DF2C0, 16");
extern C_00351558 D_L30_001E9000;
extern s32 func_L30_0034DBA0(s32, s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446978(void *, void *);
extern void func_L01_00471BF0(void *, void *, s32);

/* Particle update callback for the particles a flame leaves behind. It drifts and sways, fades
   out, occasionally tests for collision and queues damage on what it touches, and sometimes
   spawns a further puff. */
void func_L30_00351558(O_00351558 *particle, A_00351558 *data) {
    M_00351558 *moby;
    u8 *emitter;
    f32 age_phase;
    f32 f;
    f32 dz;

    if (data == 0) return;
    moby = data->moby;
    emitter = D_L30_001E1380;
    if (moby == 0) return;
    if (emitter == 0) return;
    if (data->b9 & 1) {
        qzero(&particle->v10);
        qzero(&particle->v20);
        data->fC = 0;
        particle->i4 = func_L30_0034DBA0(D_L30_001DD8AC, D_L30_001DD8B0);
        particle->iC = func_L30_0034DBA0(D_L30_001DD8AC, D_L30_001DD8B0);
        if (func_00382498(0, 1) == 0) {
            particle->b2 = D_L30_0021F278[0][D_L30_001DD8F4];
        }
        *(f32 *)((u8 *)particle + 0x2C) = func_003824E0(D_L30_001DD8B4, D_L30_001DD8B8);
        particle->b3 = emitter[0x10];
    }
    age_phase = func_L03_0034B148(particle->hA, data->b8 << 2, 0.0f);
    f = func_003C4088(D_L30_001DD8C8, D_L30_001DD8C4, data->hA * (1.0f / 65536.0f));
    dz = ((data->b8 * 4 - particle->hA) + f) * D_L30_001DD8C0;
    particle->v10.x = particle->v20.x = particle->v20.x + data->fC;
    particle->v20.z += dz;
    particle->v10.z = particle->v20.z + func_003C4088(D_L30_001DD8CC, D_L30_001DD8D0, age_phase);
    if ((D_L30_001DF2C0 & 0xF) == (((s32)particle >> 8) & 0xF) &&
        func_003D3CB0(&particle->v10, &particle->v20, 1, moby, 0) != 0) {
        C_00351558 *collision = &D_L30_001E9000;
        if (collision->hit != 0) {
            V_00351558 push;
            I_00351558 damage;
            M_00351558 *hit_moby;
            qzero(&push);
            push.x = data->fC;
            damage.dir = push;
            damage.flags = 0x1010000;
            damage.f1C = D_L30_001DD860;
            damage.f20 = 1;
            damage.attacker = moby;
            func_0038CF68(&damage, &damage, 1.0f);
            damage.b18 = 3;
            damage.b19 = 2;
            damage.dir.w = 5627.925f;
            damage.class_id = moby->class_id;
            func_L01_00446978(collision->hit, &damage);
            hit_moby = collision->hit;
            if (hit_moby != 0 && hit_moby->class_id >= 0x175F && hit_moby->class_id < 0x1762) {
                *(s32 *)(hit_moby->vars + 0xA8) = D_L30_001DD900;
            }
        }
    }
    particle->i4 = (particle->i4 & 0xFFFFFF) + ((s32)(func_L03_0034B148(data->b8 - particle->hA, data->b8, D_L30_001DD8BC) * 128.0f) << 24);
    particle->iC = (particle->iC & 0xFFFFFF) + ((s32)(func_L03_0034B148(data->b8 - particle->hA, data->b8, D_L30_001DD8BC) * 128.0f) << 24);
    particle->v10.w = func_003C4088(D_L30_001DD8F8, D_L30_001DD8FC, age_phase);
    D_L30_001DD968 += func_003C4088(D_L30_001DD964, D_L30_001DD960, age_phase);
    if (D_L30_001DD968 > 1.0f) {
        V_00351558 push;
        V_00351558 p;
        D_L30_001DD968 -= 1.0f;
        qzero(&push);
        push.z = D_L30_001DD96C;
        *(q_00351558 *)&p = *(q_00351558 *)&particle->v20;
        p.y += D_L30_001DD970;
        func_L01_00471BF0(&p, &push, func_00382498(D_L30_001DD95C, D_L30_001DD958));
    }
}
/* localdecomp:end func_L30_00351558 */

/* localdecomp:start func_L30_003518F0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003518F0;
typedef struct {
    u8 p0[0x10];
    V_003518F0 pos;  /* 0x10 */
    u8 p20[0x48];
    u8 *vars;        /* 0x68 */
} M_003518F0;
typedef struct {
    u8 p0[4];
    s32 color;       /* 0x4 */
    u8 b8;
    u8 p9;
    s16 hA;
    f32 fC;
    V_003518F0 pos;  /* 0x10 */
} O_003518F0;
typedef struct {
    M_003518F0 *moby; /* 0x0 */
    s32 i4;
    s16 h8;
    u16 hA;
    u8 bC;
    u8 pD;
    u16 hE;
    f32 vx;          /* 0x10 */
    f32 vz;          /* 0x14 */
    s32 c18;
    s32 c1C;
} A_003518F0;

__asm__(".extern D_L30_001DD904, 4");
__asm__(".extern D_L30_001DD908, 4");
__asm__(".extern D_L30_001DD90C, 4");
__asm__(".extern D_L30_001DD910, 4");
__asm__(".extern D_L30_001DD914, 4");
__asm__(".extern D_L30_001DD918, 4");
__asm__(".extern D_L30_001DD91C, 4");
__asm__(".extern D_L30_001DD924, 4");
__asm__(".extern D_L30_001DD930, 4");
__asm__(".extern D_L30_001DD934, 4");
__asm__(".extern D_L30_001DD938, 4");
__asm__(".extern D_L30_001DD93C, 4");
__asm__(".extern D_L30_001DD944, 4");
__asm__(".extern D_L30_001DD94C, 4");
__asm__(".extern D_L30_001DD950, 4");
__asm__(".extern D_L30_001DD954, 4");
extern f32 D_L30_001DD904;
extern f32 D_L30_001DD908;
extern f32 D_L30_001DD90C;
extern s32 D_L30_001DD910;
extern s32 D_L30_001DD914;
extern s32 D_L30_001DD918;
extern s32 D_L30_001DD91C;
extern f32 D_L30_001DD924;
extern f32 D_L30_001DD930;
extern f32 D_L30_001DD934;
extern f32 D_L30_001DD938;
extern f32 D_L30_001DD93C;
extern f32 D_L30_001DD944;
extern f32 D_L30_001DD94C;
extern f32 D_L30_001DD950;
extern f32 D_L30_001DD954;
extern C_00351558 D_L30_001E9000;
extern f32 func_003824E0(f32, f32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

/* Particle update callback for the third flamethrower emitter: a spark sprayed around the aim
   angle that falls under gravity, rebounds off the world and fades out. */
void func_L30_003518F0(O_003518F0 *particle, A_003518F0 *data) {
    extern f32 func_0038DB48(f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_0038DBD8(s32, s32, f32);
    V_003518F0 next_pos;
    V_003518F0 spawn_offset;
    V_003518F0 velocity;
    M_003518F0 *moby;
    u8 *vars;
    f32 roll_start;
    f32 roll_range;
    f32 size;
    f32 angle;
    f32 speed;
    f32 offset_angle;
    f32 roll_end;
    s32 data_valid;

    if (data == 0) return;
    moby = data->moby;
    vars = moby->vars;
    data_valid = data->i4;
    if (moby == 0) return;
    if (data_valid == 0) return;
    roll_range = D_L30_001DD930 * (f32)data->h8 * (f32)(data->hE >> 8) * (1.0f / 256.0f);
    roll_start = (f32)(data->hE & 0xFF);
    size = func_003C4088(D_L30_001DD938, D_L30_001DD934, (f32)data->bC * (1.0f / 256.0f));
    if (data->hA & 1) {
        angle = func_0038DAB8(func_0038DB48(func_003824E0(-D_L30_001DD908, D_L30_001DD908)), *(f32 *)(vars + 0x18));
        speed = func_003824E0(D_L30_001DD950, D_L30_001DD94C);
        offset_angle = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        spawn_offset.x = func_0038D098(offset_angle) * D_L30_001DD944;
        spawn_offset.z = func_0038D0B0(offset_angle) * D_L30_001DD944;
        spawn_offset.y = 0.0f;
        __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(particle->pos) : "m"(moby->pos), "m"(spawn_offset) : "vf1", "vf2");
        particle->pos.y += D_L30_001DD954;
        velocity.x = func_0038D098(angle) * speed;
        velocity.z = func_0038D0B0(angle) * speed;
        velocity.y = 0.0f;
        data->vx = velocity.x;
        data->vz = velocity.z;
        data->c18 = func_0038DBD8(D_L30_001DD91C, D_L30_001DD918, func_003824E0(0.0f, 1.0f));
        *(s32 *)((u8 *)data + 0x1C) = func_0038DBD8(D_L30_001DD914, D_L30_001DD910, func_003824E0(0.0f, 1.0f));
        data->h8 = data->h8 + (s32)(D_L30_001DD924 / speed);
        particle->hA = data->h8;
    }
    data->vz += D_L30_001DD90C;
    next_pos = particle->pos;
    next_pos.x += data->vx;
    next_pos.z += data->vz;
    if (func_003D3CB0(&particle->pos, &next_pos, 1, moby, 0) != 0 && D_L30_001E9000.hit != 0) {
        f32 h = data->vx * 0.74f;
        f32 z = next_pos.z;
        next_pos.x = particle->pos.x + h;
        next_pos.z = particle->pos.y <= *(f32 *)((u8 *)&D_L30_001E9000 + 0x24) ? z - h : z + h;
    }
    particle->pos = next_pos;
    roll_end = roll_start + roll_range;
    particle->fC = func_003C4088(D_L30_001DD93C, size, func_L03_0034B148(particle->hA, data->h8, 0.0f));
    particle->color = func_0038DBD8(data->c18, data->c1C, func_L03_0034B148(particle->hA, data->h8, 0.0f));
    particle->color = (particle->color & 0xFFFFFF) + ((s32)(func_L03_0034B148(data->h8 - particle->hA, data->h8, D_L30_001DD904) * 128.0f) << 24);
    particle->b8 = (s32)func_003C4088(roll_start, roll_end, func_L03_0034B148(particle->hA, data->h8, 0.0f)) % 256;
}
/* localdecomp:end func_L30_003518F0 */
