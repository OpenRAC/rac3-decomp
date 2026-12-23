#include "common.h"

/* localdecomp:start func_L30_00348868 */
__asm__(".extern D_001DF71C, 16");
extern u8 *D_001DF71C;
extern u8 D_001A4C60[];
typedef struct { u8 pad0[0x24]; u8 *p24; u8 pad28[0x34 - 0x28]; u16 h34; u8 pad36[0x98 - 0x36]; s32 w98; u8 pad9c[0x100 - 0x9C]; } M_00348868;
typedef struct { u8 pad0[0x20]; f32 f20; s32 w24; s32 w28; s32 w2C; } S_00348868;
extern S_00348868 D_L30_001E22C0;
extern u8 D_00142732[];
extern s32 func_0038CAD0(void *);
extern void func_L30_003497B0(void *);
extern s32 func_00382380(void *, s32, s32);
extern void func_L30_0034A0A8(s32 unused, s32 flag);
extern s32 func_L01_004561B8(void *);
extern s32 func_L30_00349968(u8 *a0, u32 a1, s32 a2);
extern s32 func_L30_00349EE8(void *);
extern void func_L30_00349390(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L04_00325460(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void func_L30_00349630(void *, void *, float *);
extern void func_L30_00348EE0(u8 *a0);
extern void func_L30_00349098(u8 *a0);
extern void func_L30_00349280(u8 *a0);
extern void func_L30_003496D8(void *);

/* Update of a vid-comic boss that carries turrets and bomber droppers: waits for the hero to
   enter its cuboid, then fights in three phases that keep one, two and three attacks running,
   moving on as its health drops, and finally explodes and sets the byte at D_00142732. */
void func_L30_00348868(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    M_00348868 *mobys;
    f32 spark_position[4];

    switch (moby[0x20]) {
    case 0:
        func_L30_003497B0(moby);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_00382380(D_001A4C60, *(s32 *)(pvars + 0x98), 0)) {
            mobys = (M_00348868 *)D_001DF71C;
            mobys[*(s32 *)(pvars + 0x90)].h34 &= 0xFFBE;
            mobys[*(s32 *)(pvars + 0x90)].h34 |= *(u16 *)(mobys[*(s32 *)(pvars + 0x90)].p24 + 0x44) & 0x1000;
            mobys[*(s32 *)(pvars + 0x90)].w98 = *(s32 *)(mobys[*(s32 *)(pvars + 0x90)].p24 + 0x10);
            func_L30_0034A0A8((s32)moby, 1);
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        func_L01_004561B8(moby);
        {
            /* Replace each finished attack with a new one; pvars +0x9C holds the attack slot of
               each. */
            s32 *t = (s32 *)(pvars + 0x9C);
            s32 i;

            for (i = 0; i < 1; i++) {
                if (!func_L30_00349968(moby, t[i], 1)) {
                    t[i] = func_L30_00349EE8(moby);
                }
            }
        }
        if (!func_L30_00349968(moby, 0, 0)) {
            func_L30_00349390(moby);
        }
        if (*(s32 *)(pvars + 0xB0) <= *(s32 *)(pvars + 0xB4)) {
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            D_L30_001E22C0.f20 = 2.0f;
            D_L30_001E22C0.w28 = 0x1E;
            D_L30_001E22C0.w2C = 0;
        }
        {
            s32 *t = (s32 *)(pvars + 0x9C);
            s32 i;

            for (i = 0; i < 2; i++) {
                if (!func_L30_00349968(moby, t[i], 1)) {
                    t[i] = func_L30_00349EE8(moby);
                }
            }
        }
        if (!func_L30_00349968(moby, 0, 0)) {
            func_L30_00349390(moby);
        }
        if (*(s32 *)(pvars + 0xB0) <= *(s32 *)(pvars + 0xB8)) {
            func_L01_004450F0(moby, 5, -1);
        }
        break;
    case 5:
        if (func_L01_004561B8(moby)) {
            D_L30_001E22C0.f20 = 2.0f;
            D_L30_001E22C0.w28 = 0x1E;
            D_L30_001E22C0.w2C = 0;
        }
        {
            s32 *t = (s32 *)(pvars + 0x9C);
            s32 i;

            for (i = 0; i < 3; i++) {
                if (!func_L30_00349968(moby, t[i], 1)) {
                    t[i] = func_L30_00349EE8(moby);
                }
            }
        }
        if (!func_L30_00349968(moby, 0, 0)) {
            func_L30_00349390(moby);
        }
        if (*(s32 *)(pvars + 0xB0) <= 0) {
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    case 6:
        if (func_L01_004561B8(moby)) {
            *(s32 *)(pvars + 0xD0) = 0x19;
            *(s32 *)(pvars + 0xF0) = 0x1F4;
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, 8);
            }
        }
        if (func_0038CAD0(pvars + 0xD0)) {
            func_L30_00349630(moby, 0, spark_position);
            spark_position[0] += func_003824E0(-1.5f, 1.5f);
            *(s32 *)(pvars + 0xD0) = 0x19;
            func_L04_00325460(spark_position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1.0f, 20.0f, 1, 1, 0, 0);
        }
        if (func_0038CAD0(pvars + 0xF0)) {
            D_00142732[0] = 1;
        }
        break;
    }
    func_L30_00348EE0(moby);
    func_L30_00349098(moby);
    func_L30_00349280(moby);
    func_L30_003496D8(moby);
}
/* localdecomp:end func_L30_00348868 */

/* localdecomp:start func_L30_00348C30 */
#include "vu0.h"
typedef struct { vu0_v4 v; u8 p10[8]; u8 b18; u8 b19; u16 h1A; u8 p1C[0x14]; } S_00348C30;
extern u8 D_001A4C60[];
extern vu0_v4 D_L30_001E9020;
extern f32 D_L30_001DD308;
__asm__(".extern D_L30_001DD308, 4");
extern void func_003C2EC0(void *, s32, void *);
extern void func_L30_003494F0(void *, void *);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern void func_003C4C18(void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_L01_0040A8C0(void *, void *, s32, s32, u32, u32, u32, u32, f32, f32, f32);

/* Fires the boss's beam for one frame: from joint 4 along the head's current aim, in the hero's
   depth plane. Where it hits something it throws flames; it then draws the beam as two quads of
   different widths. */
void func_L30_00348C30(u8 *moby) {
    vu0_v4 end;
    vu0_v4 start;
    S_00348C30 damage;
    vu0_v4 joint_matrix[4];
    vu0_v4 hit;
    vu0_v4 velocity;
    s32 i;
    f32 size;

    func_003C2EC0(moby, 4, joint_matrix);
    start = joint_matrix[3];
    func_L30_003494F0(moby, &end);
    func_L01_00446760(&damage, moby, 1, 1.0f, &end);
    damage.h1A = *(u16 *)(moby + 0xAA);
    func_0038CF68(&end, &end, D_L30_001DD308);
    vec_add_ab(&end, &end, &start);
    start.y = ((f32 *)D_001A4C60)[1];
    end.y = ((f32 *)D_001A4C60)[1];
    if (func_003D3CB0(&start, &end, 0, moby, &damage)) {
        for (i = 0; i < 2; i++) {
            hit = D_L30_001E9020;
            func_003C4C18(&hit, 0.3f);
            velocity.x = func_003824E0(0.0f, 1.2f * (1.0f / 60.0f));
            velocity.y = func_003824E0(0.0f, 1.2f * (1.0f / 60.0f));
            velocity.z = func_003824E0(2.4f * (1.0f / 60.0f), 2.4f * (1.0f / 60.0f) + 6.0f * (1.0f / 60.0f));
            {
                s32 n = func_00382498(0, 2) - 1;

                size = func_003824E0(0.25f, 1.25f) * 210000.0f;
                func_L01_0046FB40(&hit, &velocity, 0x25, 0x808080, n, 0x60, 0, 0, size, size * 0.1f, 0.002f);
            }
        }
    }
    func_L01_0040A8C0(&start, &hit, 0x15, 1, 0x3F2020FF, 0x3F2020FF, 0x3F2020FF, 0x3F2020FF, 0.3f, 1.0f, 0.0f);
    func_L01_0040A8C0(&start, &hit, 0x15, 1, 0x3F2020FF, 0x3F2020FF, 0x3F2020FF, 0x3F2020FF, 0.1f, 1.0f, 0.0f);
}
/* localdecomp:end func_L30_00348C30 */

/* localdecomp:start func_L30_00348EE0 */
__asm__(".extern D_001DF71C, 16");
extern u8 *D_001DF71C;
extern s32 D_L30_001DD1F0_00348EE0[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD1F0_00348EE0, 8");
extern f32 D_L30_001DD368;
__asm__(".extern D_L30_001DD368, 4");
extern f32 D_L30_001DD36C;
__asm__(".extern D_L30_001DD36C, 4");
extern u8 D_L30_001D66B0;
extern s32 func_0038CAD0(void *);
extern f32 func_L30_00349550(void *, s32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_L30_00321070(void *arg0, f32 fparg0);
extern void func_L30_0034A058(void *a, s32 unused, void *c);

/* Runs the boss's two bomber droppers while their attacks are timed: moves a value in each
   dropper's pvars with the attack's progress and drops up to two bombers from each over its
   length. */
void func_L30_00348EE0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 duration = D_L30_001DD1F0_00348EE0[moby[0x20] - 3];
    u8 *dropper;

    if (!func_0038CAD0(pvars + 0xF0)) {
        dropper = D_001DF71C;
        dropper += *(s32 *)(pvars + 0xE4) << 8;
        func_L30_00321070(dropper, func_003C4088(D_L30_001DD36C, D_L30_001DD368, func_L30_00349550(moby, 3)));
        if ((f32)*(s32 *)(pvars + 0xE8) < (1.0f - (f32)*(s32 *)(pvars + 0xF0) / (f32)duration) * 2) {
            *(s32 *)(pvars + 0xE8) += 1;
            func_L30_0034A058(moby, (s32)&D_L30_001D66B0, (void *)3);
        }
    } else {
        *(s32 *)(pvars + 0xE8) = 0;
    }
    if (!func_0038CAD0(pvars + 0x100)) {
        dropper = D_001DF71C;
        dropper += *(s32 *)(pvars + 0xF4) << 8;
        func_L30_00321070(dropper, func_003C4088(D_L30_001DD36C, D_L30_001DD368, func_L30_00349550(moby, 4)));
        if ((f32)*(s32 *)(pvars + 0xF8) < (1.0f - (f32)*(s32 *)(pvars + 0x100) / (f32)duration) * 2) {
            *(s32 *)(pvars + 0xF8) += 1;
            func_L30_0034A058(moby, (s32)&D_L30_001D66B0, (void *)4);
        }
    } else {
        *(s32 *)(pvars + 0xF8) = 0;
    }
}
/* localdecomp:end func_L30_00348EE0 */

/* localdecomp:start func_L30_00349098 */
extern u8 D_001A4C60[];
extern f32 D_L30_001DD2E4;
__asm__(".extern D_L30_001DD2E4, 4");
extern f32 D_L30_001DD2E8;
__asm__(".extern D_L30_001DD2E8, 4");
extern f32 D_L30_001DD2EC;
__asm__(".extern D_L30_001DD2EC, 4");
extern f32 D_L30_001DD304;
__asm__(".extern D_L30_001DD304, 4");
extern s32 func_0038CAD0(void *);
extern void func_L30_00349470(u8 *a0, void *a1);
extern void func_L30_00349630(void *, void *, float *);
extern f32 func_L30_00349550(void *, s32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_004DB8A8(s32 a0);
extern void func_L01_0044E850(f32, f32, void *, void *, s32);

/* Steers the boss's head. While no timer runs it is level; otherwise, by kind, it aims at the
   hero (1), at the part in the first attack slot (2) or sweeps across below itself (4). It then
   drives the joint that turns it. */
void func_L30_00349098(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 target[4];
    f32 sweep_target[4];
    f32 progress;
    f32 offset;
    s32 beam_on;

    if (func_0038CAD0(pvars + 0xD0)) {
        *(f32 *)(pvars + 0x64) = 0.0f;
        *(f32 *)(pvars + 0x68) = 0.0f;
    } else {
        switch (*(s32 *)(pvars + 0xCC)) {
        case 1:
            func_L30_00349470(moby, D_001A4C60);
            break;
        case 2:
            func_L30_00349630(moby, *(void **)(pvars + 0x9C), target);
            func_L30_00349470(moby, target);
            break;
        case 4:
            progress = func_L30_00349550(moby, 0);
            beam_on = 0;
            func_L30_00349630(moby, 0, sweep_target);
            if (*(s32 *)(pvars + 0xC0) == 0) {
                progress = 1.0f - progress;
            }
            if (progress < D_L30_001DD2EC) {
                progress = 0.0f;
            } else if (1.0f - D_L30_001DD2EC < progress) {
                progress = 1.0f;
            } else {
                beam_on = 1;
                progress = (progress - D_L30_001DD2EC) / (1.0f - (D_L30_001DD2EC + D_L30_001DD2EC));
            }
            offset = progress - 0.5f;
            sweep_target[0] += func_0038D098(D_L30_001DD304 * offset + 4.712389f);
            sweep_target[2] += func_0038D0B0(D_L30_001DD304 * offset + 4.712389f);
            func_L30_00349470(moby, sweep_target);
            if (beam_on) {
                func_L01_004DB8A8((s32)moby);
            }
            break;
        case 3:
        case 5:
        case 6:
            break;
        }
    }
    func_L01_0044E850(D_L30_001DD2E4, D_L30_001DD2E8, moby, pvars, 3);
}
/* localdecomp:end func_L30_00349098 */
