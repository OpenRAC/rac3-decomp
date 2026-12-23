#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad[0x68];
    u8 *w68;
} Moby_003BD218;
typedef int s128_3C1AB8 __attribute__((mode(TI)));
typedef union { s128_3C1AB8 q; f32 f[4]; } V_3C1AB8;
typedef struct {
    u8 pad[0x38];
    f32 f38;
    u8 pad3C[0x180 - 0x3C];
    s128_3C1AB8 v180;
    s128_3C1AB8 v190;
    s128_3C1AB8 v1A0;
    u8 pad1B0[0x1D0 - 0x1B0];
    s32 w1D0;
} P_3C1AB8;
typedef struct {
    u8 pad[0x10];
    s128_3C1AB8 pos;
    u8 pad20[0x68 - 0x20];
    P_3C1AB8 *p68;
} M_3C1AB8;
typedef int s128_3C1EE0 __attribute__((mode(TI)));
typedef struct { u8 pad[0x20]; u8 b20; } M_3C1EE0;
typedef struct {
    u8 pad0;
    u8 unk1;
    u8 pad2[106];
    f32 unk6C;
    u8 pad70[128];
} S_002C5640;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[88];
    s32 a[6];
    s32 b[4];
    s32 c[4];
    u8 pad1[224];
    u8 d[16];
} Obj_003C3C68;
typedef int u128_3C3E90 __attribute__((mode(TI)));
typedef struct { u8 pad[0x25C4]; s32 w25C4; u8 pad25C8[0x283C - 0x25C8]; f32 f283C; } G_3C4008;
typedef struct { u8 pad[0x98]; s32 w98; } P_3C4008;
typedef struct { u8 pad[0x54]; P_3C4008 *p54; u8 pad58[0x100 - 0x58]; u8 b100; } B_3C4008;
typedef struct { u8 pad[0x20]; u8 b20; } M_3C4008;
typedef struct {
    u8 pad0[1724];
    s32 idx;
    s32 arr[1];
} S_3C40F0;
typedef struct {
    u8 p0[0x24];
    s32 id;
    u8 p28[0x698];
    s32 a1728[36];
    s32 a1872[4];
} O_3C41F8;
typedef struct { u8 p0[0x34]; u16 h52; u8 p36[0xCA]; } M_3C41F8;
typedef struct M3C48A8 M3C48A8;
typedef struct {
    u8 pad0[80];
    s32 link;
    u8 pad84[1360 - 84];
    M3C48A8 *child;
} V3C48A8;
struct M3C48A8 {
    u8 pad0[32];
    u8 state;
    u8 pad21[52 - 33];
    u16 flags;
    u8 pad36[104 - 54];
    V3C48A8 *vars;
    u8 pad6C[152 - 108];
    s32 f98;
    u8 pad9C[256 - 156];
};
typedef struct {
    u8 pad0[258];
    u8 active;
    u8 pad103[264 - 259];
    s32 group;
} O3C48A8;

LINKER_REMNANT("asm/levels", func_L01_003BE598);

/* localdecomp:start func_L01_003BE5A0 */
#include "vu0.h"
extern f32 D_L01_001DEB80;
extern f32 D_L01_001DEB84;
__asm__(".extern D_L01_001DEB80, 4");
__asm__(".extern D_L01_001DEB84, 4");
extern s32 D_001A71A0[];
typedef struct { u128_t position, normal; } HitPair_003BE5A0;
extern HitPair_003BE5A0 D_L01_001EAA30;
extern vu0_v4 D_L01_001EAA20;
/* Update of a loose object thrown into the world. State 0 flies it under gravity, spinning and
   bouncing, until it is slow enough to rest (state 1) or its timer runs out or it leaves the
   level; state 1 keeps it on the ground or moving platform below; state 2 also fades it out and
   then removes it. */
void func_L01_003BE5A0(u8 *moby) {
    extern f32 func_0038DAB8(f32, f32);
    extern void func_003C5278(void *, void *, void *, f32);
    extern s32 func_L01_003FB640(void *, s32, s32, f32);
    extern f32 func_0038CE68(void *, void *);
    extern void func_L01_0040E790(void *, void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern s32 func_003D3CB0(void *, void *, s32, M_3C1AB8 *, s32);
    extern f32 func_0038CEA8(void *);
    extern s32 func_0038CAD0(void *);
    extern s32 func_L01_004561B8(u8 *);
    extern void func_L01_0044C638(u8 *, M_3C1AB8 *, void *, void *, void *, void *);
    extern void func_L01_004450F0(u8 *, s32, s32);
    extern s32 func_L01_00448070(s32, s32, f32);
    extern void func_003C2880(u8 *);
    V_3C1AB8 probe_top, probe_bottom;
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 *velocity;
    u8 *position;
    u8 *ground_pos;
    u8 *normal;
    f32 fade;
    s32 one = 1;
    u8 *hit;
    M_3C1AB8 *platform;
    switch (moby[0x20]) {
    case 0:
        position = moby + 0x10;
        probe_top.q = *(u128_t *)position;
        velocity = (f32 *)(vars + 0x20);
        *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), *(f32 *)(vars + 8));
        vec_add_ab(position, position, velocity);
        func_003C5278(position, velocity, velocity, D_L01_001DEB80 * 0.00040000002f);
        if (func_L01_003FB640(position, 4, D_001A71A0[0], 0.07f)) {
            *(u128_t *)position = D_L01_001EAA30.position;
            normal = (u8 *)&D_L01_001EAA30.normal;
            if (func_0038CE68(velocity, normal) < 0.0f) {
                func_L01_0040E790(velocity, velocity, normal);
                func_0038CE20(velocity, velocity, 0.15f);
            }
            goto speed_check;
        } else if (func_003D3CB0(&probe_top, position, 2, 0, 0)) {
            *(u128_t *)position = *(u128_t *)&D_L01_001EAA20;
            func_L01_0040E790(velocity, velocity, (u8 *)&D_L01_001EAA20 + 0x20);
            func_0038CE20(velocity, velocity, 0.15f);
speed_check:
            if (func_0038CEA8(velocity) < 0.014f) {
                moby[0x20] = one;
                break;
            }
        }
        if (func_0038CAD0(vars) || *(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f ||
            *(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f ||
            *(f32 *)(moby + 0x18) < 2.0f) goto destroy;
        if (!(*(f32 *)(moby + 0x18) > 1021.0f)) break;
        goto destroy;
    case 1:
        if (func_L01_004561B8(moby)) {
            probe_top.q = *(u128_t *)(moby + 0x10);
            probe_top.f[2] += 1.0f;
            probe_bottom.q = probe_top.q;
            probe_bottom.f[2] = 0.0f;
            if (func_003D3CB0(&probe_top, &probe_bottom, 0, (M_3C1AB8 *)moby, 0)) *(f32 *)(moby + 0x18) = D_L01_001EAA20.z + 0.057f;
        } else {
            ground_pos = moby + 0x10;
            probe_top.q = *(u128_t *)ground_pos;
            probe_top.f[2] += 1.0f;
            probe_bottom.q = probe_top.q;
            probe_bottom.f[2] = 0.0f;
            if (func_003D3CB0(&probe_top, &probe_bottom, 0, (M_3C1AB8 *)moby, 0)) {
                /* The collision record starts 0x20 bytes before its position vector. */
                hit = (u8 *)&D_L01_001EAA20 - 0x20;
                platform = *(M_3C1AB8 **)(hit + 0x18);
                if (platform != 0) func_L01_0044C638(moby, platform, ground_pos, moby + 0xF0, ground_pos, moby + 0xF0);
                else *(f32 *)(moby + 0x18) = *(f32 *)(hit + 0x28) + 0.057f;
            }
        }
        if (moby[0x95] == 1) func_L01_004450F0(moby, 2, -1);
        break;
    case 2:
        if (func_L01_004561B8(moby)) *(u16 *)(moby + 0x34) |= 0x2800;
        ground_pos = moby + 0x10;
        probe_top.q = *(u128_t *)ground_pos;
        probe_top.f[2] += 1.0f;
        probe_bottom.q = probe_top.q;
        probe_bottom.f[2] = 0.0f;
        if (func_003D3CB0(&probe_top, &probe_bottom, 0, (M_3C1AB8 *)moby, 0)) {
            hit = (u8 *)&D_L01_001EAA20 - 0x20;
            platform = *(M_3C1AB8 **)(hit + 0x18);
            if (platform != 0) func_L01_0044C638(moby, platform, ground_pos, moby + 0xF0, ground_pos, moby + 0xF0);
            else *(f32 *)(moby + 0x18) = *(f32 *)(hit + 0x28) + 0.057f;
        }
        fade = (f32)*(u16 *)(moby + 0x96) / D_L01_001DEB84;
        fade = 1.0f < fade ? 1.0f : fade;
        moby[0x23] = func_L01_00448070(128, 0, fade);
        if (moby[0x23] < 2) {
destroy:
            func_003C2880(moby);
            return;
        }
        break;
    }
    (*(u16 *)(moby + 0x96))++;
}
/* localdecomp:end func_L01_003BE5A0 */

LINKER_REMNANT("asm/levels", func_L01_003BEA58);

/* localdecomp:start func_L01_003BEA60 */

extern s32 D_L01_001D6740;
extern s16 D_001A4F48[];

/* Returns 1 when the moby's pvar word at +0x108 is 2, or D_L01_001D6740 (cylinder gravity) or
   the hero halfword at +0x368 is set; agents then turn with the local up (probably a gravity
   surface). */
s32 func_L01_003BEA60(Moby_003BD218 *moby) {
    u8 *vars = moby->w68;
    if ((vars != 0 && *(s32 *)(vars + 264) == 2) || D_L01_001D6740 != 0 || D_001A4F48[0] != 0) return 1;
    return 0;
}
/* localdecomp:end func_L01_003BEA60 */

/* localdecomp:start func_L01_003BEAA0 */
extern s32 D_L01_001D673C_003BEAA0;
/* Returns the level's word at D_L01_001D673C, which agents treat as a special gravity mode
   (probably). */
s32 func_L01_003BEAA0(void) {
    return D_L01_001D673C_003BEAA0;
}
/* localdecomp:end func_L01_003BEAA0 */

/* localdecomp:start func_L01_003BEAA8 */
/* Returns 1 for collision materials 0, 1, 11, 13 and 14, the ones an agent cannot survive on
   (probably water and other hazards). */
s32 func_L01_003BEAA8(u32 material) {
    s32 is_hazard = 0;
    if (material < 2 || material == 11 || material == 13 || material == 14) {
        is_hazard = 1;
    }
    return is_hazard;
}
/* localdecomp:end func_L01_003BEAA8 */

/* localdecomp:start func_L01_003BEAE0 */
typedef union { vu0_q q; f32 f[4]; } Q_3BEAE0;
typedef struct { u8 pad0[0x10]; s32 w10; } P24_3BEAE0;
struct V_3BEAE0;
typedef struct M_3BEAE0 {
    u8 pad0[0x10];
    Q_3BEAE0 pos;
    u8 state;
    u8 pad21[2];
    u8 b23;
    P24_3BEAE0 *p24;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0xA];
    u8 pad40[2];
    u8 anim;
    u8 b43;
    u8 pad44[4];
    f32 speed;
    u8 pad4C[0x14];
    u8 b60;
    u8 pad61[7];
    struct V_3BEAE0 *vars;
    u8 pad6C[0xC];
    u32 w78;
    u8 pad7C[0x1C];
    s32 w98;
    u8 pad9C[0xE];
    s16 oclass;
    u8 padAC[0xC];
    s32 wB8;
    u8 padBC[4];
    vu0_q qC0;
    vu0_q qD0;
    vu0_q qE0;
    Q_3BEAE0 rot;
} M_3BEAE0;
typedef struct V_3BEAE0 {
    u8 pad0[0x30];
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    u8 pad44[0x18];
    s32 f5C;
    f32 f60;
    f32 f64;
    s32 f68;
    u8 pad6C[0xB4];
    vu0_q q120;
    u8 pad130[4];
    u8 f134[8];
    s32 on_slot;
    M_3BEAE0 *target;
    s32 life_frames;
    u8 pad148[4];
    f32 f14C;
    s32 f150;
    u8 pad154[8];
    s16 h15C;
    u8 pad15E[2];
    Q_3BEAE0 wander_point;
    Q_3BEAE0 v170;
    Q_3BEAE0 destination;
    Q_3BEAE0 goal;
    Q_3BEAE0 v1A0;
    u8 pad1B0[0x10];
    s32 f1C0;
    u8 pad1C4[4];
    f32 f1C8;
    f32 drop_z;
    M_3BEAE0 *follow;
    f32 f1D4;
    u8 pad1D8[0x128];
    M_3BEAE0 *shot_target;
    u8 f304[4];
    s32 f308;
    u8 pad30C[4];
    f32 f310;
    f32 f314;
    u8 pad318[8];
    Q_3BEAE0 v320;
    u8 f330[0xC];
    s32 f33C;
    s32 f340;
    s32 f344;
} V_3BEAE0;
typedef struct {
    u8 pad0[0x80];
    Q_3BEAE0 pos;
    u8 pad90[0x368 - 0x90];
    s16 h368;
    u8 pad36A[0x25C0 - 0x36A];
    M_3BEAE0 *moby;
} H_3BEAE0;
extern H_3BEAE0 D_001A4BE0_003BEAE0;
extern s32 D_L01_001E2200[2];
extern u8 D_001425C0[];
extern S_002C5640 D_L01_002C5600[];
extern vu0_q D_L01_001E21C0[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E29C0[];
extern u8 *D_L01_002210B4[];
extern s32 D_L01_001E2230;
extern s32 D_L01_001DFB40;

extern s32 func_L01_003C1978(void *);
extern s32 func_L01_003BEAA0_003BEAE0(void);
extern void func_L01_003C38D0(u8 *);
extern void func_L01_003C39A8(u8 *);
extern void func_L01_003C2E88(M_3C1AB8 *, f32);
extern void func_L01_003C3320(M_3C1AB8 *);
extern s32 func_L01_003C3410_003BEAE0(u8 *);
extern void func_L01_003C35A0(M_3C1EE0 *);
extern u8 *func_L01_003968F8(void *, s32, void *, void *, s32, s32);
extern s32 func_003D3CB0(void *, void *, s32, M_3C1AB8 *, s32);
extern s32 func_L01_003FB640(void *, s32, s32, f32);
extern s32 func_003D5630(void);
extern s32 func_0038CAD0(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern void func_0038D570(void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_0038DC20(void *, f32);
extern f32 func_L01_004395E0(void *);
extern u8 *func_00382348(void *);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_003C3DA0(void *, void *, s32, f32, void *);
extern void func_L01_00448340(void *, void *, void *, f32, f32, f32);
extern void func_003C41A0(void *, void *, f32, f32, f32, f32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern void func_003C48A8(void *, void *);
extern void func_003C4C18(s128_3C1EE0 *, f32);
extern s32 func_L01_0044E1B8(void *, f32);
extern s32 func_L01_004561B8(u8 *);
extern void func_L01_0045A898(void *, void *, f32);
extern void func_L01_0045AA30(void *, void *);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L01_0045CED0(void *, void *);
extern s32 func_L01_0045D218(void *, void *);
extern u8 *func_L01_0046B458(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void func_L01_004C7D98(u8 *, u8 *);
extern void func_L01_004CAB30(void *, void *);
extern void func_L01_004CB128(void *, void *, s32);
extern s32 func_L01_004CB2D8(void);
extern s32 func_0013D3E0(void);

/* Update of an Agents of Doom agent, after its targeting tick. While walking it idles, wanders,
   follows the hero, chases its target and jumps between heights; while on one of the hero's
   slots (from V4) it appears, flies to the slot, hovers there and jumps down. It also counts
   down the agent's lifetime and removes it when it is too far from the hero or on a hazard. */
void func_L01_003BEAE0(M_3BEAE0 *moby) {
    V_3BEAE0 *vars = moby->vars;
    Q_3BEAE0 point;
    Q_3BEAE0 offset;
    Q_3BEAE0 point2;

    if (func_L01_003C1978(moby)) {
        func_L01_003C38D0((u8 *)moby);
        return;
    }
    if (vars->on_slot == 0) {
        switch (moby->state) {
        case 13:
            if (func_0038CAD0(&vars->f340) || vars->target == 0) {
                if (moby->b43 != 3) func_003C3A10(moby, 3, 0, 8);
                func_L01_004450F0((u8 *)moby, 12, -1);
            } else {
                func_L01_0045BD78(moby, 0.00173333345f, vars->f310 * 0.0200000014f, 0.00502654864f, 0.251327425f);
                func_L01_004CB128(&point, vars->target, 0);
                func_L01_0045D218(moby, &point);
            }
            break;
        case 17: {
            s32 hit;
            func_L01_003C35A0((M_3C1EE0 *)moby);
            hit = 0;
            moby->speed = 1.0f;
            if (moby->anim == 5) {
                if (func_L01_0044E1B8(moby, 59.0f)) {
                    hit = 1;
                    if (func_00382468(2)) {
                        if (moby->b43 != hit) func_003C3A10(moby, 1, 0, 3);
                    } else {
                        if (moby->b43 != 4) func_003C3A10(moby, 4, 0, 3);
                    }
                }
            }
            if (moby->anim == 4) {
                if (func_L01_0044E1B8(moby, 30.0f)) {
                    hit = 1;
                    if (func_00382468(2)) {
                        if (moby->b43 != hit) func_003C3A10(moby, 1, 0, 3);
                    } else {
                        if (moby->b43 != 5) func_003C3A10(moby, 5, 0, 3);
                    }
                }
            }
            if (moby->anim == 1) {
                if (func_L01_0044E1B8(moby, 35.0f)) {
                    hit = 1;
                    if (func_00382468(2)) {
                        if (moby->b43 != 5) func_003C3A10(moby, 5, 0, 3);
                    } else {
                        if (moby->b43 != 4) func_003C3A10(moby, 4, 0, 3);
                    }
                }
            }
            if (hit) {
                if (1.5f < func_0038CF00(&moby->pos, &D_001A4BE0_003BEAE0.pos)) {
                    if (moby->b43 != 3) func_003C3A10(moby, 3, 0, 8);
                    func_L01_004450F0((u8 *)moby, 12, -1);
                    moby->speed = 3.0f;
                }
            }
            break;
        }
        case 12:
            moby->flags |= 0x100;
            vars->f34 = 0.25f;
            vars->f68 |= 4;
            vars->f64 = 0.5f;
            vars->f30 = 0.25f;
            vars->f60 = 2.09439516f;
            vars->f38 = 0.75f;
            vars->f3C = 1.0f;
            vars->f5C = 0;
            vars->f40 = 6.28318548f;
            func_L01_0045BD78(moby, 0.00173333345f, vars->f310 * 0.0200000014f, 0.00502654864f, 0.251327425f);
            func_L01_0045D218(moby, &D_001A4BE0_003BEAE0.pos);
            if (func_0038CF00(&moby->pos, &D_001A4BE0_003BEAE0.pos) < 1.75f) {
                if (vars->target == 0) {
                    if (moby->b43 != 5) func_003C3A10(moby, 5, 0, 8);
                    func_L01_004450F0((u8 *)moby, 17, -1);
                    moby->speed = 0.5f;
                }
            }
            break;
        case 15:
            if (func_0038CAD0(&vars->f340) || vars->target == 0) {
                if (moby->b43 != 3) func_003C3A10(moby, 3, 0, 8);
                func_L01_004450F0((u8 *)moby, 14, -1);
            } else {
                func_L01_0045BD78(moby, 0.00520000048f, vars->f310 * 0.0200000014f, 0.00502654864f, 0.251327425f);
                func_L01_004CB128(&point, vars->target, 0);
                func_L01_0045CED0(moby, &point);
                func_003C3DA0(&moby->pos, &moby->pos, 0, 0.5f, 0);
            }
            break;
        case 14: {
            vu0_q *pp;
            moby->flags |= 0x100;
            pp = &moby->pos.q;
            vars->f68 |= 1;
            func_L01_0045BD78(moby, 0.00520000048f, vars->f310 * 0.0200000014f, 0.00502654864f, 0.251327425f);
            func_L01_0045CED0(moby, &D_001A4BE0_003BEAE0.pos);
            func_003C3DA0(pp, pp, 0, 0.5f, 0);
            if (func_0038CF00(pp, &D_001A4BE0_003BEAE0.pos) < 1.0f) {
                if (moby->b43 != 5) func_003C3A10(moby, 5, 0, 8);
                func_L01_004450F0((u8 *)moby, 0, -1);
                moby->speed = 0.5f;
            }
            break;
        }
        case 3: {
            s32 mode;
            f32 ang;
            f32 *yp;
            Q_3BEAE0 *vp;
            if (D_001A4BE0_003BEAE0.h368 != 0) {
                func_L01_004450F0((u8 *)moby, 12, -1);
                break;
            }
            if (func_L01_003BEAA0_003BEAE0()) {
                func_L01_004450F0((u8 *)moby, 14, -1);
                break;
            }
            if (func_L01_004561B8((u8 *)moby)) {
                M_3BEAE0 *p = D_001A4BE0_003BEAE0.moby;
                vars->follow = p;
                vars->goal.q = p->pos.q;
                vars->destination.q = p->pos.q;
                vars->v1A0.q = p->pos.q;
                func_L01_003C2E88((M_3C1AB8 *)moby, 12.0f);
                vars->v170.q = moby->pos.q;
                func_L01_0045BD78(moby, 0.00520000048f, vars->f310 * 0.0200000014f, 0.00502654864f, 0.251327425f);
            }
            mode = func_L01_003C3410_003BEAE0((u8 *)moby);
            if (mode == 0) {
                func_L01_003C3320((M_3C1AB8 *)moby);
                point.q = D_001A4BE0_003BEAE0.pos.q;
                if (func_0038CF38(&vars->v1A0, &point) > 1.0f) {
                    vars->destination.q = vars->follow->pos.q;
                    vars->v1A0.q = vars->follow->pos.q;
                    func_L01_003C2E88((M_3C1AB8 *)moby, 12.0f);
                    vars->v170.q = moby->pos.q;
                    vars->f1C0 = 0;
                }
                vp = &vars->destination;
                if (func_0038CF38(&moby->pos, vp) < 0.75f) {
                    vars->destination.q = vars->follow->pos.q;
                    vars->v1A0.q = vars->follow->pos.q;
                    func_L01_003C2E88((M_3C1AB8 *)moby, 12.0f);
                    vars->v170.q = moby->pos.q;
                    vars->f1C0 = 0;
                }
                if (func_0038CF38(&moby->pos, &vars->v170) > 4.0f) {
                    vars->destination.q = vars->follow->pos.q;
                    vars->v1A0.q = vars->follow->pos.q;
                    func_L01_003C2E88((M_3C1AB8 *)moby, 12.0f);
                    vars->v170.q = moby->pos.q;
                    vars->f1C0 = 0;
                }
                vars->goal.q = vars->follow->pos.q;
                yp = &moby->rot.f[2];
                func_L01_0045A898(moby, vp, moby->rot.f[2]);
                ang = func_0038D160(vars->destination.f[0] - moby->pos.f[0], vars->destination.f[1] - moby->pos.f[1]);
                func_L01_00448890(yp, ang, vars->f134, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
            }
            if (func_0038CF38(&moby->pos, &D_001A4BE0_003BEAE0.pos) < func_003824E0(1.0f, 4.0f)) {
                if (moby->b43 != 5) func_003C3A10(moby, 5, 0, 8);
                func_L01_004450F0((u8 *)moby, 0, -1);
                moby->speed = 0.5f;
            }
            if (mode == 1) {
                if (vars->drop_z <= moby->pos.f[2] || fabs_asm(moby->pos.f[2] - vars->drop_z) < 0.5f) {
                    func_L01_004450F0((u8 *)moby, 9, -1);
                } else {
                    func_L01_004450F0((u8 *)moby, 10, -1);
                }
                if (moby->b43 != 8) func_003C3A10(moby, 8, 0, 7);
            } else if (mode == 2) {
                u8 x;
                if (vars->h15C != -1) D_L01_001E2200[vars->h15C] = 0;
                x = D_L01_002C5600[D_001425C0[87]].unk1;
                if (x != 0) if (x < 4) {
                    u8 *e = func_L01_003968F8(moby, vars->f308, &moby->pos, (u8 *)D_001A4BE0_003BEAE0.moby + 0xC0, 1, 0);
                    if (e) *(s32 *)(e + 0xB8) = moby->wB8;
                }
                func_L01_003C39A8((u8 *)moby);
            }
            break;
        }
        case 9: {
            f32 d;
            u8 *s;
            vu0_q *pp;
            func_L01_003C35A0((M_3C1EE0 *)moby);
            pp = &moby->pos.q;
            point.q = moby->pos.q;
            if (func_L01_004561B8((u8 *)moby)) {
                vars->f1C8 = 0;
                vars->f1D4 = moby->pos.f[2];
                vars->wander_point.f[2] = vars->drop_z;
                vars->f150 = 0;
            }
            if (vars->target) {
                s = func_00382348(vars->target);
                if (func_0038CF38(pp, &vars->target->pos) < 2.0f && vars->target && vars->target->state != 0xFE &&
                    vars->target->state != 0xFD && s && *(f32 *)s > 0.0f && !(vars->target->flags & 2) &&
                    vars->target->oclass != 0x1AE6) {
                    u8 x;
                    if (vars->h15C != -1) D_L01_001E2200[vars->h15C] = 0;
                    x = D_L01_002C5600[D_001425C0[87]].unk1;
                    if (x != 0) if (x < 4) {
                        u8 *e = func_L01_003968F8(moby, vars->f308, pp, (u8 *)D_001A4BE0_003BEAE0.moby + 0xC0, 1, 0);
                        if (e) *(s32 *)(e + 0xB8) = moby->wB8;
                    }
                    func_L01_003C39A8((u8 *)moby);
                    break;
                }
            }
            d = func_L01_004395E0(moby);
            if ((moby->anim == 8 && 7.0f <= d) || (*(long *)&moby->pad40 & 0xFFFF0000) == 0x07FF0000 ||
                moby->anim == 6 || (moby->anim == 7 && d <= 28.0f)) {
                if (moby->pos.f[2] != vars->drop_z) {
                    f32 k = 0.200000018f;
                    offset.f[0] = func_0038D098(moby->rot.f[2]) * k;
                    offset.f[1] = func_0038D0B0(moby->rot.f[2]) * k;
                    offset.f[2] = 0;
                    vec_add_ab(&point, &point, &offset);
                }
            }
            if (moby->b43 == 6) {
                if (fabs_asm(vars->drop_z - moby->pos.f[2]) <= 1.35000002f) {
                    if (moby->anim == 6) func_003C3A10(moby, 7, 0, 0);
                    else func_003C3A10(moby, 7, 0, 7);
                } else if (moby->anim != 6) {
                    func_003C41A0(&point.f[2], &vars->f1C8, vars->drop_z, 0.00200000009f, 0.00400000019f, 0.0800000057f);
                } else {
                    func_003C41A0(&point.f[2], &vars->f1C8, vars->drop_z, 0.0160000008f, 0.0400000028f, 0.76000005f);
                }
            }
            if ((*(long *)&moby->pad40 & 0xFFFF0000) == 0x08080000) {
                if (7.0f <= func_L01_004395E0(moby) && moby->anim == moby->b43) {
                    func_003C41A0(&point.f[2], &vars->f1C8, vars->f1D4 + 1.35000002f, 0.0280000009f, 0.00800000038f, 0.600000024f);
                }
                if (moby->b60 & 2) {
                    vars->f1C8 = 0;
                    if (moby->b43 != 6) func_003C3A10(moby, 6, 0, 12);
                }
            }
            if (moby->anim == 7) {
                if (func_L01_004395E0(moby) <= 28.0f) {
                    func_003C41A0(&point.f[2], &vars->f1C8, vars->drop_z, 0.0120000001f, 0.0400000028f, 0.150000006f);
                }
                if (moby->b60 & 2) {
                    if (moby->b43 != 3) func_003C3A10(moby, 3, 0, 8);
                    func_L01_004450F0((u8 *)moby, 3, -1);
                }
            }
            if (moby->b43 == 7 && moby->anim != moby->b43 && moby->anim != 6) {
                func_003C41A0(&point.f[2], &vars->f1C8, vars->drop_z, 0.00200000009f, 0.0120000001f, 0.0800000057f);
            }
            vec_sub_ab(&offset, &point, &moby->pos);
            func_L01_0045AA30(moby, &offset);
            break;
        }
        case 10: {
            f32 d;
            u8 *s;
            vu0_q *pp;
            func_L01_003C35A0((M_3C1EE0 *)moby);
            pp = &moby->pos.q;
            point.q = moby->pos.q;
            if (func_L01_004561B8((u8 *)moby)) {
                vars->f1C8 = 0;
                vars->f1D4 = moby->pos.f[2];
                vars->wander_point.f[2] = vars->drop_z;
                vars->f150 = 0;
            }
            if (vars->target) {
                s = func_00382348(vars->target);
                if (func_0038CF38(pp, &vars->target->pos) < 2.0f && vars->target && vars->target->state != 0xFE &&
                    vars->target->state != 0xFD && s && *(f32 *)s > 0.0f && !(vars->target->flags & 2) &&
                    vars->target->oclass != 0x1AE6) {
                    u8 x;
                    if (vars->h15C != -1) D_L01_001E2200[vars->h15C] = 0;
                    x = D_L01_002C5600[D_001425C0[87]].unk1;
                    if (x != 0) if (x < 4) {
                        u8 *e = func_L01_003968F8(moby, vars->f308, pp, (u8 *)D_001A4BE0_003BEAE0.moby + 0xC0, 1, 0);
                        if (e) *(s32 *)(e + 0xB8) = moby->wB8;
                    }
                    func_L01_003C39A8((u8 *)moby);
                    break;
                }
            }
            d = func_L01_004395E0(moby);
            if ((moby->anim == 8 && 7.0f <= d) || (*(long *)&moby->pad40 & 0xFFFF0000) == 0x07FF0000 ||
                moby->anim == 6 || (moby->anim == 7 && d <= 28.0f)) {
                if (moby->pos.f[2] != vars->drop_z) {
                    f32 k = 0.26000002f;
                    offset.f[0] = func_0038D098(moby->rot.f[2]) * k;
                    offset.f[1] = func_0038D0B0(moby->rot.f[2]) * k;
                    offset.f[2] = 0;
                    vec_add_ab(&point, &moby->pos, &offset);
                }
            }
            if (moby->b43 == 6) {
                if (fabs_asm(vars->drop_z - moby->pos.f[2]) <= 1.0f && vars->f1C8 <= 0.0f) {
                    if (moby->anim == 6) func_003C3A10(moby, 7, 0, 0);
                    else func_003C3A10(moby, 7, 0, 7);
                } else {
                    u8 a = moby->anim;
                    if (a != 6) func_003C41A0(&point.f[2], &vars->f1C8, vars->drop_z, 0.0160000008f, 0.0400000028f, 0.76000005f);
                    if (a == 6) func_003C41A0(&point.f[2], &vars->f1C8, vars->drop_z, 0.0160000008f, 0.0400000028f, 0.76000005f);
                }
            }
            if ((*(long *)&moby->pad40 & 0xFFFF0000) == 0x08080000) {
                if (7.0f <= func_L01_004395E0(moby) && moby->anim == moby->b43) {
                    func_003C41A0(&point.f[2], &vars->f1C8, vars->drop_z + 4.0f, 0.0280000009f, 0.00800000038f, 1.20000005f);
                }
                if (moby->b60 & 2) {
                    if (moby->b43 != 6) func_003C3A10(moby, 6, 0, 12);
                }
            }
            if (moby->anim == 7) {
                if (func_L01_004395E0(moby) <= 28.0f) {
                    func_003C41A0(&point.f[2], &vars->f1C8, vars->drop_z, 0.0160000008f, 0.0400000028f, 0.76000005f);
                }
                if (moby->b60 & 2) {
                    if (moby->b43 != 3) func_003C3A10(moby, 3, 0, 8);
                    func_L01_004450F0((u8 *)moby, 3, -1);
                }
            }
            if (moby->b43 == 7 && moby->anim != moby->b43 && moby->anim != 6) {
                func_003C41A0(&point.f[2], &vars->f1C8, vars->drop_z, 0.0160000008f, 0.0400000028f, 0.76000005f);
            }
            vec_sub_ab(&offset, &point, &moby->pos);
            func_L01_0045AA30(moby, &offset);
            break;
        }
        case 0: {
            s32 hit;
            f32 ang;
            f32 *yp;
            vu0_q *pp;
            if (func_L01_003BEA60((Moby_003BD218 *)moby)) {
                Q_3BEAE0 mtx[4];
                Q_3BEAE0 *rot;
                point.q = moby->qE0;
                rot = &moby->rot;
                func_0038CF68(&point, &point, -1.0f);
                vec_sub_ba(&offset, D_L01_001E29C0, &moby->pos);
                func_0038CF68(&offset, &offset, 1.0f);
                func_0038CE90(&offset, &offset, &point);
                func_0038CE90(&point2, &offset, &point);
                moby->qC0 = point2.q;
                moby->qD0 = offset.q;
                moby->qE0 = point.q;
                moby->rot.q = moby->pos.q;
                func_0038D570(mtx, &moby->qC0);
                func_003C48A8(mtx, rot);
            }
            func_L01_003C35A0((M_3C1EE0 *)moby);
            if (vars->shot_target && vars->shot_target->state != 0xFE && vars->shot_target->state != 0xFD) {
                yp = &moby->rot.f[2];
                ang = func_0038D160(vars->shot_target->pos.f[0] - moby->pos.f[0], vars->shot_target->pos.f[1] - moby->pos.f[1]);
                func_L01_00448890(yp, ang, vars->f304, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
            }
            hit = 0;
            if (moby->anim == 5) {
                if (func_L01_0044E1B8(moby, 59.0f)) {
                    hit = 1;
                    if (func_00382468(2)) {
                        if (moby->b43 != hit) func_003C3A10(moby, 1, 0, 3);
                    } else {
                        if (moby->b43 != 4) func_003C3A10(moby, 4, 0, 3);
                    }
                }
            }
            if (moby->anim == 4) {
                if (func_L01_0044E1B8(moby, 30.0f)) {
                    hit = 1;
                    if (func_00382468(2)) {
                        if (moby->b43 != hit) func_003C3A10(moby, 1, 0, 3);
                    } else {
                        if (moby->b43 != 5) func_003C3A10(moby, 5, 0, 3);
                    }
                }
            }
            if (moby->anim == 1) {
                if (func_L01_0044E1B8(moby, 35.0f)) {
                    hit = 1;
                    if (func_00382468(2)) {
                        if (moby->b43 != 5) func_003C3A10(moby, 5, 0, 3);
                    } else {
                        if (moby->b43 != 4) func_003C3A10(moby, 4, 0, 3);
                    }
                }
            }
            if (hit) {
                if (!func_00382468(3) &&
                    (vars->shot_target == 0 || vars->shot_target->state == 0xFE || vars->shot_target->state == 0xFD) &&
                    !func_L01_003BEA60((Moby_003BD218 *)moby) && !func_L01_003BEAA0_003BEAE0()) {
                    if (moby->b43 != 2) func_003C3A10(moby, 2, 0, 14);
                    func_L01_004450F0((u8 *)moby, 1, -1);
                }
                if (4.0f < func_0038CF38(&moby->pos, &D_001A4BE0_003BEAE0.pos) &&
                    !func_L01_003BEA60((Moby_003BD218 *)moby) && !func_L01_003BEAA0_003BEAE0()) {
                    if (moby->b43 != 3) func_003C3A10(moby, 3, 0, 8);
                    func_L01_004450F0((u8 *)moby, 3, -1);
                    break;
                }
                if (func_L01_003BEA60((Moby_003BD218 *)moby) || func_L01_003BEAA0_003BEAE0()) {
                    if (2.0f < func_0038CF38(&moby->pos, &D_001A4BE0_003BEAE0.pos)) {
                        if (moby->b43 != 3) func_003C3A10(moby, 3, 0, 8);
                        func_L01_004450F0((u8 *)moby, 3, -1);
                    }
                }
            }
            break;
        }
        case 1: {
            f32 ang;
            f32 *yp;
            if (func_L01_004561B8((u8 *)moby)) {
                f32 a;
                f32 b;
                vars->f64 = 0.400000006f;
                func_L01_0045BD78(moby, 0.000400000019f, 0.00500000035f, 0.00251327432f, 0.0209439527f);
                a = func_00382538();
                b = func_003824E0(2.0f, 6.0f);
                qzero(&vars->wander_point);
                vars->wander_point.f[0] = func_0038D098(a) * b;
                vars->wander_point.f[1] = func_0038D0B0(a) * b;
                vec_add_ba(&vars->wander_point, &vars->wander_point, &D_001A4BE0_003BEAE0.pos);
                vars->f68 |= 3;
            }
            func_L01_0045A898(moby, &vars->wander_point, moby->rot.f[2]);
            yp = &moby->rot.f[2];
            ang = func_0038D160(vars->wander_point.f[0] - moby->pos.f[0], vars->wander_point.f[1] - moby->pos.f[1]);
            func_L01_00448890(yp, ang, vars->f134, 0.00181514258f, 0.00181514258f, 0.0209439527f, 0);
            if (func_0038CF38(&moby->pos, &vars->wander_point) <= 0.5f) {
                f32 a;
                f32 b;
                a = func_00382538();
                b = func_003824E0(2.0f, 6.0f);
                qzero(&vars->wander_point);
                vars->wander_point.f[0] = func_0038D098(a) * b;
                vars->wander_point.f[1] = func_0038D0B0(a) * b;
                vec_add_ab(&vars->wander_point, &vars->wander_point, &D_001A4BE0_003BEAE0.pos);
            }
            if (5.5f < func_0038CF38(&moby->pos, &D_001A4BE0_003BEAE0.pos)) {
                if (moby->b43 != 3) func_003C3A10(moby, 3, 0, 8);
                func_L01_004450F0((u8 *)moby, 3, -1);
            }
            break;
        }
        case 5: {
            s32 mode;
            f32 ang;
            f32 *yp;
            Q_3BEAE0 *vp;
            vu0_q *pp;
            u8 *s;
            if (vars->shot_target && vars->shot_target->state != 0xFE && vars->shot_target->state != 0xFD) {
                yp = &moby->rot.f[2];
                ang = func_0038D160(vars->shot_target->pos.f[0] - moby->pos.f[0], vars->shot_target->pos.f[1] - moby->pos.f[1]);
                func_L01_00448890(yp, ang, vars->f304, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
            }
            if (func_L01_004561B8((u8 *)moby) && vars->target) {
                M_3BEAE0 *p;
                func_L01_0045BD78(moby, 0.00520000048f, vars->f314 * 0.0200000014f, 0.00502654864f, 0.251327425f);
                p = vars->target;
                vars->follow = p;
                vars->goal.q = p->pos.q;
                vars->destination.q = p->pos.q;
                vars->v1A0.q = p->pos.q;
                func_L01_003C2E88((M_3C1AB8 *)moby, 12.0f);
                vars->v170.q = moby->pos.q;
                moby->w78 = 0x80202080;
            }
            mode = func_L01_003C3410_003BEAE0((u8 *)moby);
            if (mode == 0) {
                func_L01_003C3320((M_3C1AB8 *)moby);
                point.q = vars->follow->pos.q;
                if (func_0038CF38(&vars->v1A0, &point) > 1.0f ||
                    (vars->target && D_L01_001DFB40 % 5 == 0 && vars->target->oclass == 0x1AB8)) {
                    vars->destination.q = vars->follow->pos.q;
                    vars->v1A0.q = vars->follow->pos.q;
                    func_L01_003C2E88((M_3C1AB8 *)moby, 12.0f);
                    vars->v170.q = moby->pos.q;
                    vars->f1C0 = 0;
                }
                pp = &moby->pos.q;
                vp = &vars->destination;
                if (func_0038CF38(pp, vp) < 0.75f) {
                    vars->destination.q = vars->follow->pos.q;
                    vars->v1A0.q = vars->follow->pos.q;
                    func_L01_003C2E88((M_3C1AB8 *)moby, 12.0f);
                    vars->v170.q = moby->pos.q;
                    vars->f1C0 = 0;
                }
                if (func_0038CF38(pp, &vars->v170) > 4.0f) {
                    vars->destination.q = vars->follow->pos.q;
                    vars->v1A0.q = vars->follow->pos.q;
                    func_L01_003C2E88((M_3C1AB8 *)moby, 12.0f);
                    vars->v170.q = moby->pos.q;
                    vars->f1C0 = 0;
                }
                yp = &moby->rot.f[2];
                func_L01_0045A898(moby, vp, moby->rot.f[2]);
                ang = func_0038D160(vars->destination.f[0] - moby->pos.f[0], vars->destination.f[1] - moby->pos.f[1]);
                func_L01_00448890(yp, ang, vars->f134, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
            }
            vars->goal.q = vars->follow->pos.q;
            if (mode == 1) {
                if (vars->drop_z <= moby->pos.f[2] || fabs_asm(moby->pos.f[2] - vars->drop_z) < 0.5f) {
                    func_L01_004450F0((u8 *)moby, 9, -1);
                } else {
                    func_L01_004450F0((u8 *)moby, 10, -1);
                }
                if (moby->b43 != 8) func_003C3A10(moby, 8, 0, 7);
            } else if (mode == 2) {
                if (moby->b43 != 5) func_003C3A10(moby, 5, 0, 8);
                func_L01_004450F0((u8 *)moby, 0, -1);
                moby->speed = 0.5f;
                yp = &moby->rot.f[2];
                ang = func_0038D160(vars->goal.f[0] - moby->pos.f[0], vars->goal.f[1] - moby->pos.f[1]);
                func_L01_00448890(yp, ang, vars->f134, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
            }
            if (vars->target) {
                s = func_00382348(vars->target);
                if (vars->target == 0 || vars->target->state == 0xFE || vars->target->state == 0xFD || (s && *(f32 *)s <= 0.0f)) {
                    func_L01_004450F0((u8 *)moby, 3, -1);
                    if (moby->b43 != 3) func_003C3A10(moby, 3, 0, 8);
                }
                func_L01_0045A898(moby, &vars->goal, moby->rot.f[2]);
                if (func_0038CAD0(&vars->f344) ||
                    (func_0038CF38(&moby->pos, &vars->target->pos) < 2.0f && vars->target && vars->target->state != 0xFE &&
                     vars->target->state != 0xFD && !(vars->target->flags & 2) && vars->target->oclass != 0x1AE6)) {
                    u8 x;
                    if (vars->h15C != -1) D_L01_001E2200[vars->h15C] = 0;
                    x = D_L01_002C5600[D_001425C0[87]].unk1;
                    if (x != 0) if (x < 4) {
                        u8 *e = func_L01_003968F8(moby, vars->f308, &moby->pos, (u8 *)D_001A4BE0_003BEAE0.moby + 0xC0, 1, 0);
                        if (e) *(s32 *)(e + 0xB8) = moby->wB8;
                    }
                    func_L01_003C39A8((u8 *)moby);
                }
            } else {
                func_L01_004450F0((u8 *)moby, 3, -1);
                if (moby->b43 != 3) func_003C3A10(moby, 3, 0, 8);
            }
            break;
        }
        case 11:
            func_L01_003C35A0((M_3C1EE0 *)moby);
            if (fabs_asm(vars->v320.f[2] - moby->pos.f[2]) > 0.200000003f) {
                func_L01_00448340(&moby->pos, &vars->v320, vars->f330, 0.000800000038f, 0.000800000038f, 0.0800000057f);
                vars->f68 |= 4;
            } else {
                func_L01_004450F0((u8 *)moby, 5, -1);
                vars->f344 = 350;
                func_003C3A10(moby, 3, 0, 0);
                vars->f68 |= 1;
            }
            break;
        }
    } else if (vars->on_slot == 1) {
        switch (moby->state) {
        case 16:
            if (func_0038CAD0(&vars->f33C) == 0) {
                u32 c;
                s32 r;
                s32 n;
                u8 *e;
                point.q = moby->pos.q;
                offset.q = 0;
                func_003C4C18(&point.q, 0.300000012f);
                c = func_0013D3E0() & 0x2F;
                c |= ((func_0013D3E0() + 0x10) & 0x3F) << 8;
                c |= 0x7F0000;
                c |= 0xFF000000;
                r = func_0013D3E0() % 2;
                n = func_00382498(20, 40);
                e = func_L01_0046B458(&point, n, func_003824E0(0.349999994f, 0.600000024f), 0.00100000005f, c, 2, r, &offset, -0.00180000009f, 0);
                if (e) {
                    e[3] = 0x48;
                    e[2] = D_L01_002210B4[0x61][func_00382468(4)];
                }
                moby->flags |= 0x200;
                moby->b23 += 4;
                moby->rot.f[2] = func_0038DAB8(moby->rot.f[2], func_003824E0(100.0f, 1440.0f) * 0.0174532924f * 0.0200000014f);
            } else {
                moby->b23 = 0x80;
                moby->flags &= ~0x200;
                func_L01_004450F0((u8 *)moby, 7, -1);
            }
            break;
        case 6: {
            f32 ang;
            f32 *yp;
            moby->w98 = 0;
            yp = &moby->rot.f[2];
            func_L01_00448340(&moby->pos, &D_L01_001E21C0[vars->h15C], &vars->f14C, func_003824E0(2.0f, 3.0f) * 0.000400000019f,
                              func_003824E0(1.0f, 2.0f) * 0.000400000019f, func_003824E0(3.5f, 5.0f) * 0.0200000014f);
            ang = func_0038D160(D_001A4BE0_003BEAE0.pos.f[0] - moby->pos.f[0], D_001A4BE0_003BEAE0.pos.f[1] - moby->pos.f[1]);
            func_L01_00448890(yp, ang, vars->f304, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
            if (func_0038CF38(&moby->pos, &D_L01_001E21C0[vars->h15C]) < 0.100000001f || D_L01_001E2230 <= 0) {
                func_L01_004450F0((u8 *)moby, 7, -1);
            }
            break;
        }
        case 7: {
            f32 d;
            f32 ang;
            f32 *yp;
            moby->w98 = 0;
            if (func_L01_003BEAA0_003BEAE0() || func_L01_003BEA60((Moby_003BD218 *)moby)) {
                moby->flags |= 0x100;
                moby->qC0 = D_001A4BE0_003BEAE0.moby->qC0;
                moby->qD0 = D_001A4BE0_003BEAE0.moby->qD0;
                moby->qE0 = D_001A4BE0_003BEAE0.moby->qE0;
            }
            d = func_L01_0040E548(&moby->pos, &D_001A4BE0_003BEAE0.pos);
            if (100.0f < d) {
                func_L01_00448340(&moby->pos, &D_L01_001E21C0[vars->h15C], &vars->f14C, 0.00160000008f, 0.00160000008f, 0.200000018f);
            } else if (40.0f < d && d < 100.0f) {
                f32 saved;
                point.q = moby->pos.q;
                saved = vars->f14C;
                func_L01_00448340(&point, &D_L01_001E21C0[vars->h15C], &vars->f14C, 0.00160000008f, 0.00160000008f, 0.200000018f);
                vec_sub_ba(&offset, &point, &moby->pos);
                func_0038CF68(&offset, &offset, 0.200000003f);
                vec_add_ab(&point2, &offset, &moby->pos);
                if (func_003D3CB0(&moby->pos, &point2, 0, (M_3C1AB8 *)moby, 0)) {
                    vars->f14C = saved;
                } else {
                    moby->pos.q = point.q;
                }
            } else {
                f32 saved;
                point.q = moby->pos.q;
                saved = vars->f14C;
                func_L01_00448340(&point, &D_L01_001E21C0[vars->h15C], &vars->f14C, func_003824E0(0.5f, 1.0f) * 0.000400000019f,
                                  func_003824E0(0.5f, 1.0f) * 0.000400000019f, func_003824E0(3.0f, 6.0f) * 0.0200000014f);
                vec_sub_ba(&offset, &point, &moby->pos);
                func_0038CF68(&offset, &offset, 0.200000003f);
                vec_add_ab(&point2, &offset, &moby->pos);
                if (func_003D3CB0(&moby->pos, &point2, 0, (M_3C1AB8 *)moby, 0)) {
                    vars->f14C = saved;
                } else {
                    moby->pos.q = point.q;
                }
            }
            if (!func_L01_003BEAA0_003BEAE0() && !func_L01_003BEA60((Moby_003BD218 *)moby)) {
                if (vars->shot_target && vars->shot_target->state != 0xFE && vars->shot_target->state != 0xFD) {
                    yp = &moby->rot.f[2];
                    ang = func_0038D160(vars->shot_target->pos.f[0] - moby->pos.f[0], vars->shot_target->pos.f[1] - moby->pos.f[1]);
                    func_L01_00448890(yp, ang, vars->f304, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
                } else if (func_0038CF00(&moby->pos, &D_L01_001E21C0[vars->h15C]) < 0.100000001f) {
                    yp = &moby->rot.f[2];
                    vec_add_ab(&point, &moby->pos, &D_001A4BE0_003BEAE0.moby->qC0);
                    ang = func_0038D160(point.f[0] - moby->pos.f[0], point.f[1] - moby->pos.f[1]);
                    func_L01_00448890(yp, ang, vars->f304, 0.00558505394f, 0.00558505394f, 0.279252708f, 0);
                } else {
                    yp = &moby->rot.f[2];
                    ang = func_0038D160(((Q_3BEAE0 *)D_L01_001E21C0)[vars->h15C].f[0] - moby->pos.f[0],
                                        ((Q_3BEAE0 *)D_L01_001E21C0)[vars->h15C].f[1] - moby->pos.f[1]);
                    func_L01_00448890(yp, ang, vars->f304, 0.0125663709f, 0.0125663709f, 0.628318548f, 0);
                }
            }
            if (D_L01_001E2230 > 0) break;
            func_L01_004C7D98((u8 *)&moby->pos, (u8 *)&point);
            func_0038CF68(&point, &point, -10.0f);
            vec_add_ab(&point2, &moby->pos, &D_001A4BE0_003BEAE0.moby->qC0);
            func_0038CF68(&point2, &point2, 5.0f);
            vec_add_ba(&point2, &moby->pos, &point2);
            vec_add_ab(&offset, &point, &point2);
            D_001A4BE0_003BEAE0.moby->w98 = 0;
            if (func_003D3CB0(&moby->pos, &offset, 0, (M_3C1AB8 *)moby, 0)) {
                vars->q120 = *(vu0_q *)&D_L01_001EAA20;
            } else {
                vars->q120 = D_001A4BE0_003BEAE0.pos.q;
            }
            D_001A4BE0_003BEAE0.moby->w98 = D_001A4BE0_003BEAE0.moby->p24->w10;
            if (func_L01_003BEAA0_003BEAE0() || func_L01_003BEA60((Moby_003BD218 *)moby)) {
                moby->flags &= ~0x100;
            }
            func_L01_004450F0((u8 *)moby, 8, -1);
            D_L01_001E2200[vars->h15C] = 0;
            break;
        }
        case 8: {
            f32 a;
            f32 b;
            moby->w98 = moby->p24->w10;
            if (func_L01_004CB2D8()) func_L01_004CAB30(&vars->q120, &vars->q120);
            a = func_003824E0(1.0f, 2.0f) * 0.000400000019f;
            b = func_003824E0(1.0f, 2.0f) * 0.000400000019f;
            func_L01_00448340(&moby->pos, &vars->q120, &vars->f14C, a, b, func_003824E0(3.0f, 4.0f) * 0.0200000014f);
            if (func_0038CF00(&moby->pos, &vars->q120) < 0.100000001f) {
                vars->on_slot = 0;
                vars->f68 |= 1;
                if (D_001A4BE0_003BEAE0.h368) func_L01_004450F0((u8 *)moby, 12, -1);
                else func_L01_004450F0((u8 *)moby, 3, -1);
                if (moby->b43 != 3) func_003C3A10(moby, 3, 0, 0);
            }
            break;
        }
        }
    }
    /* The last 25 frames of its life: fade out with sparkles, then remove. */
    func_0038CAD0(&vars->life_frames);
    if (vars->life_frames < 25) {
        u32 c;
        s32 r;
        s32 n;
        u8 *e;
        point.q = moby->pos.q;
        offset.q = 0;
        func_003C4C18(&point.q, 0.300000012f);
        c = func_0013D3E0() & 0x2F;
        c |= ((func_0013D3E0() + 0x10) & 0x3F) << 8;
        c |= 0x7F0000;
        c |= 0xFF000000;
        r = func_0013D3E0() % 2;
        n = func_00382498(20, 40);
        e = func_L01_0046B458(&point, n, func_003824E0(0.5f, 0.75f), 0.00100000005f, c, 2, r, &offset, -0.00180000009f, 0);
        if (e) {
            e[3] = func_00382468(4) ? 0x48 : 0x44;
            e[2] = D_L01_002210B4[0x61][func_00382468(4)];
        }
        moby->flags |= 0x200;
        moby->b23 -= 4;
        moby->rot.f[2] = func_0038DAB8(moby->rot.f[2], func_003824E0(100.0f, 1440.0f) * 0.0174532924f * 0.0200000014f);
        if (vars->life_frames <= 0) func_L01_003C38D0((u8 *)moby);
    }
    {
        f32 d = 0.0f;
        if (D_L01_001DFB40 % 60 == 0) {
            d = func_L01_0040E548(&moby->pos, &D_001A4BE0_003BEAE0.pos);
            if (625.0f < d) {
                u8 x;
                if (vars->h15C != -1) D_L01_001E2200[vars->h15C] = 0;
                x = D_L01_002C5600[D_001425C0[87]].unk1;
                if (x != 0) if (x < 4) {
                    u8 *e = func_L01_003968F8(moby, vars->f308, &moby->pos, (u8 *)D_001A4BE0_003BEAE0.moby + 0xC0, 1, 0);
                    if (e) *(s32 *)(e + 0xB8) = moby->wB8;
                }
                func_L01_003C39A8((u8 *)moby);
            }
            if (func_L01_003FB640(&moby->pos, 0, (s32)moby, 0.100000001f)) {
                if (func_L01_003BEAA8(func_003D5630())) {
                    u8 x;
                    if (vars->h15C != -1) D_L01_001E2200[vars->h15C] = 0;
                    x = D_L01_002C5600[D_001425C0[87]].unk1;
                    if (x != 0) if (x < 4) {
                        u8 *e = func_L01_003968F8(moby, vars->f308, &moby->pos, (u8 *)D_001A4BE0_003BEAE0.moby + 0xC0, 1, 0);
                        if (e) *(s32 *)(e + 0xB8) = moby->wB8;
                    }
                    func_L01_003C39A8((u8 *)moby);
                }
            }
        }
        if (vars->on_slot) return;
        if (400.0f < d || 4.0f < fabs_asm(D_001A4BE0_003BEAE0.pos.f[2] - moby->pos.f[2])) {
            if (func_L01_003BEA60((Moby_003BD218 *)moby)) return;
            if (func_L01_003BEAA0_003BEAE0()) return;
            point.q = moby->pos.q;
            point.f[3] = 0.25f;
            if (func_0038DC20(&point, 64.0f) > 0) return;
            func_L01_004C7D98((u8 *)D_L01_001E29C0, (u8 *)&offset);
            func_0038CE20(&offset, &offset, -10.0f);
            vec_add_ba(&point2, D_L01_001E29C0, &offset);
            if (func_003D3CB0(D_L01_001E29C0, &point2, 16, (M_3C1AB8 *)moby, 0)) {
                if (func_L01_003BEAA8(func_003D5630())) {
                    func_L01_003C38D0((u8 *)moby);
                } else {
                    Q_3BEAE0 t3;
                    Q_3BEAE0 t4;
                    t3.q = *(vu0_q *)&D_L01_001EAA20;
                    func_0038CE20(&t4, &D_L01_001E29C0[2], -1.0f);
                    vec_add_ab(&moby->pos, &t3, &t4);
                }
            }
            if (!func_L01_003BEA60((Moby_003BD218 *)moby) && !func_L01_003BEAA0_003BEAE0()) {
                if (moby->b43 != 2) func_003C3A10(moby, 2, 0, 14);
                func_L01_004450F0((u8 *)moby, 1, -1);
            } else {
                if (moby->b43 != 3) func_003C3A10(moby, 3, 0, 8);
                func_L01_004450F0((u8 *)moby, 3, -1);
            }
        }
    }
}
/* localdecomp:end func_L01_003BEAE0 */

/* localdecomp:start func_L01_003C1978 */
extern s32 D_L01_001DFB40;
extern s32 D_L01_001DD6E8;
extern s32 D_L01_001E2200[];
extern s32 D_L01_001E2230;

extern u8 *D_L01_001EAA18_003C1978[];
extern u8 D_001425C0[];
extern S_002C5640 D_L01_002C5600[];
extern u8 D_001A30B0[];
typedef struct { u8 pad[0x25C0]; u8 *moby; } Hero_3C1978;
extern Hero_3C1978 D_001A4BE0_003C1978;
typedef struct { s32 w[5]; } Blob20_003C1978;
extern u8 D_L01_001DEBF8[];
extern s32 func_L01_003BEAA0(void);
extern void func_L01_003C3830(void);
extern void func_L01_004471A8(void *, f32);
extern s32 func_L01_004CB2D8(void);
extern void func_L01_004CAB30(void *, void *);
extern void func_L01_004C84D8(void *);
extern void func_L01_003C39A8(u8 *);
extern u8 *func_L01_004501E8(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32, s32, s32);
extern u8 *func_L01_00450010(void *, s32, f32, f32, f32, f32);
extern s32 func_L01_004C8258(void *, void *);
extern void func_L01_004C81F0(void *, void *, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_003A4F28(s32);
extern void func_L01_00404808(void *, void *);
extern void func_L01_003C3748(M_3C1EE0 *);
extern s32 func_0038CAD0(void *);
extern void func_003C2F58(M_3C1EE0 *, s32, s128_3C1EE0 *);
extern void func_L01_004CB128(void *, void *, s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003A52A0_003C1978(s32, s32, u8 *);
extern void *func_L01_0035E638(void *, void *, void *, s32, f32);
extern u8 *func_L01_00344A88(void *, void *, u8, u8, u8, u8, u16, f32, f32, f32, f32, void *, s32, s32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
extern s32 func_0038DC20(void *, f32);
extern s32 func_L01_004AA710(s32, s32);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);
/* Per-frame upkeep of an agent: drops a dead or unsuitable target, searches for a new one and
   starts chasing it, fires at the nearest enemy (bullets at V2 to V4, missiles at V5) and poses
   its gun joints. Returns 1 when the agent was ended or has no pvars, so its update should stop. */
s32 func_L01_003C1978(void *self) {
    u8 *moby = self;
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *target;
    u8 *missile;
    u8 *nearest;
    u8 *nearest_v5;
    u8 *target_class;
    u8 *shot;
    s32 weapon_level, state, anim, idx, slot;
    u8 *item_rows;
    S_002C5640 *weapons;
    vu0_v4 point, probe[2], velocity, missile_velocity, aim_point;
    f32 ang;
    if (vars == 0) {
        return 1;
    }
    if (D_L01_001DFB40 < 6) {
        func_L01_003C3830();
    }
    if (!func_L01_003BEA60((Moby_003BD218 *)moby) && !func_L01_003BEAA0()) {
        func_L01_004471A8(moby, 0.3f);
    }
    if (func_L01_004CB2D8()) {
        D_L01_001DD6E8 = 0;
        func_L01_004CAB30(moby + 0x10, moby + 0x10);
    }
    func_L01_004C84D8(D_001A4BE0_003C1978.moby);
    /* revalidate the stored target and, when it is the shared target, finish it */
    if (*(u8 **)(vars + 0x140) != 0) {
        {
        u8 *tr = *(u8 **)(vars + 0x140);
        if ((*(u16 *)(tr + 0x34) & 2) || tr[0x20] == 0xFE || tr[0x20] == 0xFD || tr[0x31] == 0 || *(u8 **)(tr + 0x24) == 0 || (*(u8 **)(tr + 0x24))[0x46] != 5 || *(s16 *)(tr + 0xAA) == 0x1A17 || *(s16 *)(tr + 0xAA) == 0x1B27 || *(s16 *)(tr + 0xAA) == 0x1AE6 || *(s16 *)(tr + 0xAA) == 0x107E || *(s16 *)(tr + 0xAA) == 0x1D87) {
            *(u8 **)(vars + 0x140) = 0;
        }
        }
        if (*(u8 **)(vars + 0x140) != 0) {
            u8 *pos = moby + 0x10;
            point = *(vu0_v4 *)pos;
            point.z += 0.3f;
            if (func_L01_003FB640(&point, 1, (s32)moby, 1.0f) && D_L01_001EAA18_003C1978[0] == *(u8 **)(vars + 0x140) &&
                *(s16 *)(D_L01_001EAA18_003C1978[0] + 0xAA) != 0x1A17) {
                slot = *(s16 *)(vars + 0x15C);
                if (slot != -1) {
                    D_L01_001E2200[slot] = 0;
                }
                if (D_L01_002C5600[D_001425C0[0x57]].unk1 != 0) {
                    if (D_L01_002C5600[D_001425C0[0x57]].unk1 < 4) {
                        shot = func_L01_003968F8(moby, *(s32 *)(vars + 0x308), pos, D_001A4BE0_003C1978.moby + 0xC0, 1, 0);
                        if (shot != 0) {
                            *(s32 *)(shot + 0xB8) = *(s32 *)(moby + 0xB8);
                        }
                    }
                }
                func_L01_003C39A8(moby);
                return 1;
            }
        }
    }
    state = moby[0x20];
    if (state == 5 || state == 0xF || state == 0xD) {
        goto blockD;
    }
    if (state == 0xB || *(s32 *)(vars + 0x13C) != 0) {
        goto blockD;
    }
    /* look for a new target */
    if (func_L01_003BEAA0() || func_L01_003BEA60((Moby_003BD218 *)moby)) {
        *(Blob20_003C1978 *)probe = *(Blob20_003C1978 *)D_L01_001DEBF8;
        *(u8 **)(vars + 0x140) = func_L01_004501E8(moby + 0x10, moby + 0xC0, 6.2831855f, 6.2831855f, 20.0f, &aim_point, 0, 0, 0, 0.0f, 0.0f, 0, probe, 1, -1, 0);
    } else {
        point = *(vu0_v4 *)(moby + 0x10);
        *(u8 **)(vars + 0x140) = func_L01_00450010(&point, 1, 0.34906584f, 30.0f, -1.0f, 0.0872664601f);
    }
    target = *(u8 **)(vars + 0x140);
    if (target == 0) {
        goto blockE;
    }
    target_class = *(u8 **)(target + 0x24);
    if (target_class == 0 || target_class[0x46] != 5) {
        goto blockD;
    }
    if (!func_L01_004C8258(D_001A4BE0_003C1978.moby, target)) {
        goto blockD;
    }
    target = *(u8 **)(vars + 0x140);
    if (*(u16 *)(target + 0x34) & 2) {
        goto blockD;
    }
    if (target == 0) {
        goto blockE;
    }
    if (target[0x20] == 0xFE) {
        goto blockD;
    }
    if (target[0x20] == 0xFD || moby[0x20] == 0xA || moby[0x20] == 9 || moby[0x20] == 0xB) {
        goto blockD;
    }
    if (*(s16 *)(target + 0xAA) == 0x18AD) {
        goto blockD;
    }
    func_L01_004C81F0(D_001A4BE0_003C1978.moby, target, 60);
    *(u8 **)(vars + 0x1D0) = *(u8 **)(vars + 0x140);
    if (func_L01_003BEAA0()) {
        func_L01_004450F0(moby, 0xF, -1);
        *(s32 *)(vars + 0x340) = 0xFA;
    } else if (func_L01_003BEA60((Moby_003BD218 *)moby)) {
        func_L01_004450F0(moby, 0xD, -1);
        *(s32 *)(vars + 0x340) = 0xFA;
    } else {
        func_L01_004450F0(moby, 5, -1);
        *(s32 *)(vars + 0x344) = 0x15E;
    }
    func_003C3A10(moby, 3, 0, 8);
    *(f32 *)(moby + 0x48) = 3.0f;
blockD:
    {
    u8 *tt = *(u8 **)(vars + 0x140);
    if (tt != 0 && ((*(u16 *)(tt + 0x34) & 2) || tt[0x20] == 0xFE || tt[0x20] == 0xFD || tt[0x31] == 0 || *(u8 **)(tt + 0x24) == 0 || (*(u8 **)(tt + 0x24))[0x46] != 5 || *(s16 *)(tt + 0xAA) == 0x1A17 || *(s16 *)(tt + 0xAA) == 0x1B27 || *(s16 *)(tt + 0xAA) == 0x1AE6 || *(s16 *)(tt + 0xAA) == 0x107E || *(s16 *)(tt + 0xAA) == 0x1D87)) {
        *(u8 **)(vars + 0x140) = 0;
    }
    }
blockE:
    if (*(s32 *)(vars + 0x13C) == 0) {
        if (moby[0x42] == 2 || moby[0x20] == 0) {
            *(f32 *)(moby + 0x48) = 1.0f;
        } else {
            *(f32 *)(moby + 0x48) = 2.0f;
        }
        idx = *(s32 *)(vars + 0x318);
        if (idx != -1) {
            u8 *e = D_001A30B0 + idx * 128;
            if (*(u8 **)(e + 0xDC) == moby && e[0xD0] != 0) {
                func_003A4F28(idx);
            }
        }
        *(s32 *)(vars + 0x318) = -1;
    }
    func_L01_00404808(func_L01_003C3748, moby);
    item_rows = D_001425C0;
    weapons = D_L01_002C5600;
    weapon_level = weapons[item_rows[0x57]].unk1;
    if ((u32)(weapon_level - 1) < 3 && (*(s16 *)(vars + 0x15E) > 0 || D_L01_001E2230 > 0)) {
        point = *(vu0_v4 *)(moby + 0x10);
        *(u8 **)(vars + 0x300) = func_L01_00450010(&point, 1, 1.5707964f, 25.0f, -1.0f, -1.0f);
        nearest = *(u8 **)(vars + 0x300);
        if (nearest == 0 || !func_0038CAD0(vars + 0x158)) {
            goto blockF;
        }
        nearest = *(u8 **)(vars + 0x300);
        if (nearest == 0 || *(u8 **)(nearest + 0x24) == 0 || (*(u8 **)(nearest + 0x24))[0x46] != 5 || (*(u16 *)(nearest + 0x34) & 2) || nearest[0x20] == 0xFE || nearest[0x20] == 0xFD || moby[0x20] == 6 || *(s16 *)(nearest + 0xAA) == 0x1A17 || *(s16 *)(nearest + 0xAA) == 0x1AE6 || *(s16 *)(nearest + 0xAA) == 0x107E || *(s16 *)(nearest + 0xAA) == 0x1D87) {
            goto blockF;
        }
        func_003C2F58((M_3C1EE0 *)moby, 8, (s128_3C1EE0 *)&point);
        probe[0] = *(vu0_v4 *)(*(u8 **)(vars + 0x300) + 0x10);
        func_L01_004CB128(&probe[0], *(u8 **)(vars + 0x300), 0);
        probe[0].x += func_003824E0(-0.05f, 0.05f);
        probe[0].y += func_003824E0(-0.05f, 0.05f);
        probe[0].z += func_003824E0(-0.05f, 0.05f);
        *(s32 *)(moby + 0x98) = 0;
        if (func_003D3CB0(&point, &probe[0], 0, (M_3C1AB8 *)*(u8 **)(vars + 0x300), 0) == 0) {
            vec_sub_ab(&velocity, &probe[0], &point);
            func_0038CF68(&velocity, &velocity, 0.50000006f);
            func_003A52A0_003C1978(7, 0, moby);
            shot = func_L01_0035E638(moby, &point, &velocity, 0x10000, weapons[item_rows[0x57]].unk6C * 0.0299999993f);
            if (shot != 0) {
                *(s32 *)(shot + 0xB8) = *(s32 *)(moby + 0xB8);
            }
            if (weapon_level >= 3) {
                D_L01_001E2230 = D_L01_001E2230 - 1;
            } else {
                *(u16 *)(vars + 0x15E) = *(u16 *)(vars + 0x15E) - 1;
            }
            if (weapon_level == 1) {
                *(s32 *)(vars + 0x158) = 0x19;
            } else if (weapon_level == 2) {
                *(s32 *)(vars + 0x158) = 0xC;
            } else if (weapon_level == 3) {
                *(s32 *)(vars + 0x158) = 0xC;
            }
        }
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    } else if (weapon_level >= 4 && D_L01_001E2230 > 0 && moby[0x20] == 7) {
        f32 r1, r2, r3;
        point = *(vu0_v4 *)(moby + 0x10);
        *(u8 **)(vars + 0x300) = func_L01_00450010(&point, 1, 1.5707964f, 25.0f, -1.0f, -1.0f);
        nearest_v5 = *(u8 **)(vars + 0x300);
        if (nearest_v5 == 0 || !func_0038CAD0(vars + 0x158)) {
            goto blockF;
        }
        nearest_v5 = *(u8 **)(vars + 0x300);
        if (nearest_v5 == 0 || *(u8 **)(nearest_v5 + 0x24) == 0 || (*(u8 **)(nearest_v5 + 0x24))[0x46] != 5 || (*(u16 *)(nearest_v5 + 0x34) & 2) || nearest_v5[0x20] == 0xFE || nearest_v5[0x20] == 0xFD || moby[0x20] == 6 || *(s16 *)(nearest_v5 + 0xAA) == 0x1A17 || *(s16 *)(nearest_v5 + 0xAA) == 0x1AE6 || *(s16 *)(nearest_v5 + 0xAA) == 0x107E || *(s16 *)(nearest_v5 + 0xAA) == 0x1D87) {
            goto blockF;
        }
        func_003C2F58((M_3C1EE0 *)moby, 6, (s128_3C1EE0 *)&point);
        func_003C2F58((M_3C1EE0 *)moby, 7, (s128_3C1EE0 *)&probe[0]);
        probe[1] = *(vu0_v4 *)(*(u8 **)(vars + 0x300) + 0x10);
        func_L01_004CB128(&probe[1], *(u8 **)(vars + 0x300), 0);
        *(s32 *)(moby + 0x98) = 0;
        if (func_003D3CB0(&point, &probe[1], 0, (M_3C1AB8 *)*(u8 **)(vars + 0x300), 0) == 0) {
            vec_sub_ab(&missile_velocity, &probe[1], &point);
            func_0038CF68(&missile_velocity, &missile_velocity, 0.50000006f);
            func_003A52A0_003C1978(8, 0, moby);
            if (func_00382468(2)) {
                vu0_v4 *base = &point;
                r1 = func_003824E0(1.0f, 3.0f);
                r2 = func_003824E0(12.0f, 17.0f);
                r3 = func_003824E0(0.5f, 0.9f);
                missile = func_L01_00344A88(base, &missile_velocity, 0x32, 0x64, 1, 0, 0xFA, r1, r2, r3, (D_L01_002C5600 + D_001425C0[0x57])->unk6C * 0.25f, *(u8 **)(vars + 0x300), 0, 1);
                if (missile != 0) {
                    *(u8 **)(missile + 0xB8) = moby;
                }
            } else {
                r1 = func_003824E0(1.0f, 3.0f);
                r2 = func_003824E0(12.0f, 17.0f);
                r3 = func_003824E0(0.5f, 0.9f);
                missile = func_L01_00344A88(&probe[0], &missile_velocity, 0x32, 0x64, 1, 0, 0xFA, r1, r2, r3, (D_L01_002C5600 + D_001425C0[0x57])->unk6C * 0.25f, *(u8 **)(vars + 0x300), 0, 1);
                if (missile != 0) {
                    *(u8 **)(missile + 0xB8) = moby;
                }
            }
            D_L01_001E2230 = D_L01_001E2230 - 1;
            *(s32 *)(vars + 0x158) = (func_00382498(0x50, 0x78) * 5 + 2) / 6;
        }
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    }
blockF:
    if (*(s32 *)(vars + 0x13C) == 1) {
        f32 f;
        *(f32 *)(vars + 0x154) = func_0038DAB8(*(f32 *)(vars + 0x154), *(f32 *)(vars + 0x150));
        f = func_0038D0B0(*(f32 *)(vars + 0x154));
        f = f * func_003824E0(0.00249999994f, 0.00749999983f);
        *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + f;
        point = *(vu0_v4 *)(moby + 0x10);
        point.w = 1.0f;
        if (func_0038DC20(&point, 100.0f) != -1) {
            func_L01_003C35A0((M_3C1EE0 *)moby);
        }
        if (func_L01_004AA710((s32)moby, *(s32 *)(vars + 0x318)) == 0) {
            *(s32 *)(vars + 0x318) = func_003A52A0_003C1978(9, 4, moby);
        }
    }
    if (weapon_level >= 4) {
        anim = moby[0x43];
        if (anim == 2) {
            point = *(vu0_v4 *)(moby + 0xC0);
            *(s32 *)(vars + 0x260) = 0;
            *(f32 *)(vars + 0x264) = -func_0038D160(func_0038CED8(&point), point.z) + -1.39626336f;
            *(s32 *)(vars + 0x268) = 0;
            *(s32 *)(vars + 0x26C) = 0;
            *(vu0_v4 *)(vars + 0x2E0) = *(vu0_v4 *)(vars + 0x260);
        } else if (anim == 3) {
            point = *(vu0_v4 *)(moby + 0xC0);
            *(s32 *)(vars + 0x260) = 0;
            *(f32 *)(vars + 0x264) = -func_0038D160(func_0038CED8(&point), point.z) + -0.959931076f;
            *(s32 *)(vars + 0x268) = 0;
            *(s32 *)(vars + 0x26C) = 0;
            *(vu0_v4 *)(vars + 0x2E0) = *(vu0_v4 *)(vars + 0x260);
        }
        {
            f32 k1 = 0.0144000007f, k2 = 0.0288000014f;
            *(f32 *)(vars + 0x270) = 0.45f;
            *(f32 *)(vars + 0x2F0) = 0.45f;
            func_L01_0044E850(moby, vars + 0x200, 4, k1, k2);
            func_L01_0044E850(moby, vars + 0x280, 5, k1, k2);
        }
        return 0;
    }
    if ((u32)(weapon_level - 1) < 3) {
        anim = moby[0x43];
        if (anim == 2) {
            point = *(vu0_v4 *)(moby + 0xC0);
            *(s32 *)(vars + 0x260) = 0;
            *(f32 *)(vars + 0x264) = -func_0038D160(func_0038CED8(&point), point.z) + -1.39626336f;
            *(s32 *)(vars + 0x268) = 0;
            *(s32 *)(vars + 0x26C) = 0;
        } else if (anim == 3) {
            point = *(vu0_v4 *)(moby + 0xC0);
            *(s32 *)(vars + 0x260) = 0;
            *(f32 *)(vars + 0x264) = -func_0038D160(func_0038CED8(&point), point.z) + -0.959931076f;
            *(s32 *)(vars + 0x268) = 0;
            *(s32 *)(vars + 0x26C) = 0;
        }
        *(f32 *)(vars + 0x270) = 1.0f;
        func_L01_0044E850(moby, vars + 0x200, 9, 0.0144000007f, 0.0288000014f);
    }
    return 0;
}
/* localdecomp:end func_L01_003C1978 */

/* localdecomp:start func_L01_003C27E0 */
#include "vu0.h"
typedef struct { u8 pad[0x30]; u8 b30,b31; s16 h32; } Init_003C27E0;
typedef struct { u8 pad[0x80]; f32 x,y; } Hero_003C27E0;
typedef struct {
    u8 pad0[0x1C]; void *settings; u8 pad20[0x10];
    f32 scale,f34,f38,f3C,f40; u8 pad44[0x18];
    f32 f5C,f60,f64; s32 flags,f6C; u8 pad70[0xCC];
    s32 mode; u8 *target; s32 f144; f32 f148; u8 pad14C[4];
    f32 f150; u8 pad154[4]; s32 f158; s16 f15C,f15E;
    u8 pad160[0x10]; u128_t v170,v180,v190,v1A0;
    u8 pad1B0[0x20]; u8 *attacked; u8 pad1D4[0x134];
    s32 f308,f30C; f32 f310,f314; s32 f318;
    u8 pad31C[0x20]; s32 f33C; u8 pad340[4]; s32 f344;
} Vars_003C27E0;
extern u8 D_001425C0[];
extern S_002C5640 D_L01_002C5600[];
extern s32 D_L01_001E2230;
extern vu0_v4 D_L01_001E29C0[];
extern u8 D_001A4BE0[];
extern vu0_q D_L01_001E21C0[] __attribute__((section(".sdata")));
/* Spawns an Agent of Doom at a position and sets it up from the weapon's level: ammunition,
   speeds, and either walking (following the hero or going straight after a nearby target) or
   flying to one of the hero's free slots (V4 and up). Returns the moby, or 0 if none was free. */
u8 *func_L01_003C27E0(s32 unused, u128_t *position) {
    extern u8 *func_003C24B0(s32,s32);
    extern void func_L01_003F5E88(u8 *);
    extern void func_003A52A0(s32,s32,u8 *);
    extern f32 func_003824E0(f32,f32);
    extern void func_L01_003C3C50(u8 *);
    extern s32 func_L01_003C2E10(void);
    extern s32 func_L01_004572B0(u8 *,s32,s32 *);
    extern s32 func_L01_00457480(s32,s32);
    extern s32 func_L01_003BEA60(Moby_003BD218 *);
    extern s32 func_L01_003BEAA0(void);
    extern void func_L01_004C7D98(u8 *,u8 *);
    extern void func_0038CF68(void *,void *,f32);
    extern void func_0038CE90(void *,void *,void *);
    extern void func_0038D570(void *,void *);
    extern void func_003C48A8(void *,void *);
    extern f32 func_0038D160(f32,f32);
    extern u8 *func_L01_00450010(void *,s32,f32,f32,f32,f32);
    extern void func_L01_004450F0(u8 *,s32,s32);
    extern void func_L01_003C2E88(M_3C1AB8 *,f32);
    extern s32 func_L01_003C2E48(s32);
    extern void func_003C7C38(u8 *);
    vu0_v4 basis[3];
    u128_t matrix[4];
    s32 extra;
    u8 *moby=func_003C24B0(0x1ADA,0x380);
    Vars_003C27E0 *vars;
    s32 weapon_level;
    if(moby) {
        ((Init_003C27E0 *)moby)->b30=127;
        ((Init_003C27E0 *)moby)->h32=127;
        ((Init_003C27E0 *)moby)->b31=1;
        vars=*(Vars_003C27E0 **)(moby+0x68);
        *(u128_t *)(moby+0x10)=*position;
        func_L01_003F5E88(moby);
        func_003A52A0(3,0,moby);
        vars->f148=func_003824E0(-50.0f,50.0f)*0.01745329238474369f;
        vars->f158=22;
        vars->settings=&vars->scale;
        func_L01_003C3C50(moby);
        if(D_L01_002C5600[D_001425C0[0x57]].unk1>=3) {
            if(func_L01_003C2E10()) vars->mode=1;
        } else {
            *(u16 *)(moby+0x34)&=~0x100;
            vars->mode=0;
        }
        vars->f15C=-1;
        vars->f64=0.5f;
        vars->f34=0.25f;
        vars->scale=0.45f;
        vars->f60=2.094395160675049f;
        vars->f5C=0.003920000046491623f;
        vars->f38=0.75f;
        vars->f3C=1.0f;
        vars->f40=1.57079637f;
        vars->f310=func_003824E0(6.5f,8.0f);
        vars->f314=func_003824E0(5.5f,6.5f);
        vars->f6C=-1;
        weapon_level=D_L01_002C5600[D_001425C0[0x57]].unk1;
        if(weapon_level>0) {
            vars->f308=func_L01_004572B0(moby,0,&extra);
            vars->f30C=func_L01_00457480(*(s16 *)(moby+0xAA),vars->f308);
        }
        if(weapon_level>=4) *(s16 *)(moby+0x7C)=5;
        if((u32)(weapon_level-1)<3) *(s16 *)(moby+0x7C)=9;
        else if(weapon_level==0) *(s16 *)(moby+0x7C)=1;
        D_L01_001E2230=0;
        vars->f15E=0;
        if(weapon_level==1) vars->f15E=50;
        else if(weapon_level==2) vars->f15E=50;
        else if(weapon_level==3) D_L01_001E2230=120;
        else if(weapon_level>=4) D_L01_001E2230=40;
        if(vars->mode==1) vars->flags|=4;
        else vars->flags|=1;
        func_L01_0045BD78(moby,0.0028000001329928637f,0.06000000238418579f,0.005026548635214567f,0.25132742524147034f);
        *(u32 *)(moby+0x78)=0x80808080;
        vars->f150=func_003824E0(0.02617993950843811f,0.06981317698955536f);
        vars->f318=-1;
        if(func_L01_003BEA60((Moby_003BD218 *)moby) || func_L01_003BEAA0()) {
            u8 *rotation;
            func_L01_004C7D98(moby+0x10,(u8 *)&basis[0]);
            rotation=moby+0xF0;
            func_0038CF68(&basis[0],&basis[0],-1.0f);
            vec_sub_ba(&basis[1],D_L01_001E29C0,moby+0x10);
            func_0038CF68(&basis[1],&basis[1],1.0f);
            func_0038CE90(&basis[1],&basis[1],&basis[0]);
            func_0038CE90(&basis[2],&basis[1],&basis[0]);
            *(u128_t *)(moby+0xC0)=*(u128_t *)&basis[2];
            *(u128_t *)(moby+0xD0)=*(u128_t *)&basis[1];
            *(u128_t *)(moby+0xE0)=*(u128_t *)&basis[0];
            *(u128_t *)(moby+0xF0)=*(u128_t *)(moby+0x10);
            func_0038D570(matrix,moby+0xC0);
            func_003C48A8(matrix,rotation);
        } else {
            u8 *target;
            qzero(moby+0xF0);
            *(f32 *)(moby+0xF8)=func_0038D160(((Hero_003C27E0 *)D_001A4BE0)->x-*(f32 *)(moby+0x10),((Hero_003C27E0 *)D_001A4BE0)->y-*(f32 *)(moby+0x14));
            *(u128_t *)&basis[0]=*(u128_t *)(moby+0x10);
            target=func_L01_00450010(&basis[0],0,0.3490658402442932f,25.0f,-1.0f,0.0872664600610733f);
            vars->target=target;
            if(target && vars->mode==0 && !(*(u16 *)(target+0x34)&2) && target[0x20]!=254 && target[0x20]!=253 && moby[0x20]!=11 && *(s16 *)(target+0xAA)!=0x18AD) {
                vars->attacked=target;
                func_L01_004450F0(moby,5,-1);
                vars->f344=350;
                func_003C3A10(moby,3,0,8);
                *(f32 *)(moby+0x48)=3.0f;
                vars->attacked=vars->target;
                vars->v190=*(u128_t *)(vars->target+0x10);
                vars->v180=*(u128_t *)(vars->target+0x10);
                vars->v1A0=*(u128_t *)(vars->target+0x10);
                func_L01_003C2E88((M_3C1AB8 *)moby,12.0f);
                vars->v170=*(u128_t *)(moby+0x10);
                *(f32 *)(moby+0xF8)=func_0038D160(*(f32 *)&vars->v180-*(f32 *)(moby+0x10),*((f32 *)&vars->v180+1)-*(f32 *)(moby+0x14));
            }
        }
        vars->target=0;
        vars->f144=0x683;
        *(s32 *)(moby+0x98)=*(s32 *)(*(u8 **)(moby+0x24)+0x10);
        if(vars->mode==1) {
            if(moby[0x43]!=9) func_003C3A10(moby,9,0,0);
            *(f32 *)(moby+0x48)=func_003824E0(0.75f,1.25f);
            vars->f15C=func_L01_003C2E48((s32)moby);
            func_L01_004450F0(moby,16,-1);
            vars->f33C=25;
            moby[0x23]=0;
            *(u128_t *)(moby+0x10)=D_L01_001E21C0[vars->f15C];
        } else {
            func_L01_004450F0(moby,3,-1);
            if(moby[0x43]!=3) func_003C3A10(moby,3,0,0);
        }
        func_003C7C38(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_003C27E0 */

/* localdecomp:start func_L01_003C2E10 */
/* The hero's four agent slots (the agent on each, 0 when free); declared small so the
   address is one la, as retail builds it. */
extern s32 D_L01_001E2200[2];

/* agent_slot_free: whether one of the hero's four agent slots has no agent hovering on it */
s32 func_L01_003C2E10(void) {
    s32 slot;

    for (slot = 0; slot < 4; slot++) {
        if (D_L01_001E2200[slot] == 0) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003C2E10 */

/* localdecomp:start func_L01_003C2E48 */
/* Claims the first free one of the hero's four agent slots for the given agent and returns its
   index, or -1 when all are taken. */
s32 func_L01_003C2E48(s32 agent) {
    s32 slot;

    for (slot = 0; slot < 4; slot++) {
        if (D_L01_001E2200[slot] == 0) {
            D_L01_001E2200[slot] = agent;
            return slot;
        }
    }
    return -1;
}
/* localdecomp:end func_L01_003C2E48 */

/* localdecomp:start func_L01_003C2E88 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x38];
    f32 height;
    u8 pad3C[0x180 - 0x3C];
    vu0_q destination;
    vu0_q desired;
    u8 pad1A0[0x10];
    vu0_q best;
    u8 pad1C0[4];
    f32 best_distance;
    u8 pad1C8[8];
    void *target;
} Path_003C2E88;
typedef struct { u8 pad[0x18]; void *object; } Hit_003C2E88;
typedef struct { u8 pad[0xD0]; vu0_q position; u8 padE0[0x25C0 - 0xE0]; void *moby; } Hero_003C2E88;
extern u8 D_001A4BE0[];
extern Hit_003C2E88 D_L01_001EAA00;
extern vu0_v4 D_L01_001EAA20;
/* An agent finds its way towards what it follows: if the straight line is blocked, it casts rays
   fanned out in 10 degree steps to either side and takes the first clear one, falling back to
   the best blocked point seen. */
void func_L01_003C2E88(M_3C1AB8 *moby, f32 min_distance) {
    extern u8 *func_00382348(void *);
    extern f32 func_L01_0040E548(void *, void *);
    extern s32 func_003D3CB0(void *, void *, s32, M_3C1AB8 *, s32);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038CED8(void *);
    extern f32 func_0038CF38(void *, void *);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 candidate;
    vu0_v4 direction;
    vu0_v4 displacement;
    Path_003C2E88 *path = (Path_003C2E88 *)moby->p68;
    u8 *target_record;
    f32 angle;
    f32 distance;
    f32 spread_degrees;
    f32 step;
    f32 collision_distance;
    f32 score;
    path->destination = path->desired;
    *(vu0_q *)&start = moby->pos;
    *(vu0_q *)&end = path->desired;
    start.z += path->height;
    end.z += path->height;
    target_record = func_00382348(path->target);
    if (path->target == ((Hero_003C2E88 *)D_001A4BE0)->moby) {
        *(vu0_q *)&end = ((Hero_003C2E88 *)D_001A4BE0)->position;
    } else if (target_record != 0) {
        end.z += *(f32 *)(target_record + 0x10);
    }
    if (func_L01_0040E548(&start, &end) >= 3600.0f) return;
    if (!func_003D3CB0(&start, &end, 16, moby, 0)) return;
    if (D_L01_001EAA00.object != 0 && D_L01_001EAA00.object == path->target) return;
    for (spread_degrees = 10.0f; spread_degrees <= 160.0f; spread_degrees += 10.0f) {
        vec_sub_ab(&direction, &end, &start);
        angle = func_0038D160(direction.x, direction.y);
        distance = func_0038CED8(&direction);
        if (distance < min_distance) distance = min_distance;
        step = spread_degrees * 0.01745329238474369f;
        candidate.x = func_0038D098(func_0038DAB8(step, angle)) * distance;
        candidate.y = func_0038D0B0(func_0038DAB8(step, angle)) * distance;
        candidate.z = 0.0f;
        vec_add_ab(&candidate, &start, &candidate);
        if (candidate.x < 0.0f) candidate.x = 0.5f;
        if (candidate.y < 0.0f) candidate.y = 0.5f;
        if (candidate.z < 0.0f) candidate.z = 0.5f;
        if (!func_003D3CB0(&start, &candidate, 16, moby, 0)) {
            path->destination = *(vu0_q *)&candidate;
            return;
        }
        if (D_L01_001EAA00.object != 0 && D_L01_001EAA00.object == path->target) {
            path->destination = *(vu0_q *)&candidate;
        }
        vec_sub_ab(&displacement, &moby->pos, &D_L01_001EAA20);
        collision_distance = func_0038CED8(&displacement);
        if (path->best_distance < collision_distance && spread_degrees < 60.0f) {
            score = func_0038CF38(&D_L01_001EAA20, &path->desired);
            if (score < func_0038CF38(&path->best, &path->desired)) {
                path->best_distance = collision_distance;
                path->best = *(vu0_q *)&D_L01_001EAA20;
            }
        }
        step = -(spread_degrees * 0.01745329238474369f);
        candidate.x = func_0038D098(func_0038DAB8(step, angle)) * distance;
        candidate.y = func_0038D0B0(func_0038DAB8(step, angle)) * distance;
        candidate.z = 0.0f;
        vec_add_ab(&candidate, &start, &candidate);
        if (candidate.x < 0.0f) candidate.x = 0.5f;
        if (candidate.y < 0.0f) candidate.y = 0.5f;
        if (candidate.z < 0.0f) candidate.z = 0.5f;
        if (!func_003D3CB0(&start, &candidate, 16, moby, 0)) {
            path->destination = *(vu0_q *)&candidate;
            return;
        }
        if (D_L01_001EAA00.object != 0 && D_L01_001EAA00.object == path->target) {
            path->destination = *(vu0_q *)&candidate;
        }
        vec_sub_ab(&displacement, &moby->pos, &D_L01_001EAA20);
        collision_distance = func_0038CED8(&displacement);
        if (path->best_distance < collision_distance && spread_degrees < 60.0f) {
            path->best_distance = collision_distance;
            path->best = *(vu0_q *)&D_L01_001EAA20;
        }
    }
    path->destination = path->best;
}
/* localdecomp:end func_L01_003C2E88 */

/* localdecomp:start func_L01_003C3320 */
extern s32 D_L01_001EAA18[];
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, M_3C1AB8 *, s32);
/* If the line from the agent to its goal is within 60 units and clear, or blocked only by what
   it follows, takes the goal as its destination. */
void func_L01_003C3320(M_3C1AB8 *moby) {
    V_3C1AB8 from;
    V_3C1AB8 to;
    P_3C1AB8 *vars;
    from.q = moby->pos;
    vars = moby->p68;
    from.f[2] += 0.1f;
    to.q = vars->v190;
    from.f[2] += vars->f38;
    to.f[2] += vars->f38;
    if (3600.0f <= func_L01_0040E548(&from, &to)) {
        return;
    }
    if (func_003D3CB0(&from, &to, 16, moby, 0) != 0) {
        if (D_L01_001EAA18[0] == 0) {
            return;
        }
        if (D_L01_001EAA18[0] != vars->w1D0) {
            return;
        }
    }
    vars->v180 = vars->v190;
    vars->v1A0 = vars->v190;
}
/* localdecomp:end func_L01_003C3320 */

LINKER_REMNANT("asm/levels", func_L01_003C3408);

/* localdecomp:start func_L01_003C3410 */
#include "vu0.h"
extern u128_t D_L01_001EAA40;
/* Checks the ground one unit ahead of an agent. Returns 0 to walk on, 1 when there is a lower,
   flat enough place to jump down to (stored in its pvars), or 2 when there is no way. */
s32 func_L01_003C3410(u8 *moby) {
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_003C3D30(void *,s32,s32,f32);
    extern f32 func_0038CED8(void *);
    extern f32 func_0038D160(f32,f32);
    V_3C1AB8 probe,step,normal;
    u8 *vars;
    f32 ground_z, lowest_z, slope;
    probe.q=*(u128_t *)(moby+0x10);
    vars=*(u8 **)(moby+0x68);
    step.f[0]=func_0038D098(*(f32 *)(moby+0xF8));
    step.f[1]=func_0038D0B0(*(f32 *)(moby+0xF8));
    step.f[2]=0;
    vec_add_ab(&probe,&probe,&step);
    ground_z=func_003C3D30(&probe,34,0,0.5f);
    if(ground_z<*(f32 *)(moby+0x18) && *(f32 *)(vars+0x3C)<fabs_asm(ground_z-*(f32 *)(moby+0x18))) {
        step.f[0]=func_0038D098(*(f32 *)(moby+0xF8))*9.0f;
        step.f[1]=func_0038D0B0(*(f32 *)(moby+0xF8))*9.0f;
        step.f[2]=0;
        vec_add_ab(&probe,moby+0x10,&step);
        *(u128_t *)(vars+0x160)=probe.q;
        ground_z=func_003C3D30(&probe,34,0,6.0f);
        lowest_z=*(f32 *)(moby+0x18)-2.0f;
        normal.q=D_L01_001EAA40;
        slope=func_0038CED8(&normal);
        slope=func_0038D160(normal.f[2],slope);
        if(lowest_z<ground_z && slope<0.1745329201221466f) {
            *(f32 *)(vars+0x1CC)=ground_z;
            return 1;
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L01_003C3410 */

/* localdecomp:start func_L01_003C35A0 */
extern s32 D_L01_001D6694;
extern s32 D_L01_001DEBC8;
__asm__(".extern D_L01_001DEBC8, 8");
extern s32 D_L01_001DEBD8;
__asm__(".extern D_L01_001DEBD8, 8");
extern s32 D_L01_001DEBE8;
__asm__(".extern D_L01_001DEBE8, 8");
extern void func_003C2F58(M_3C1EE0 *, s32, s128_3C1EE0 *);
extern void func_003C4C18(s128_3C1EE0 *, f32);
extern f32 func_003824E0(f32 a, f32 b);
extern void func_L01_0046E078(M_3C1EE0 *, s128_3C1EE0 *, s128_3C1EE0 *, s32 *, s32);

/* agent_jets_emit: an agent's jets (V4 and up) while it hovers and lands: three type 0x4A
   particles a frame at its point 0 */
void func_L01_003C35A0(M_3C1EE0 *agent)
{
    s128_3C1EE0 q[5];

    if (D_L01_001D6694 == 2)
        return;
    q[0] = 0;
    func_003C2F58(agent, 0, &q[1]);
    ((f32 *)&q[1])[3] = 0.0f;
    q[2] = q[1];
    q[3] = q[1];
    q[4] = q[1];
    func_003C4C18(&q[1], 0.025f);
    func_003C4C18(&q[2], 0.025f);
    func_003C4C18(&q[3], 0.025f);
    func_003C4C18(&q[4], 0.025f);
    ((f32 *)&q[0])[2] = -(func_003824E0(30.0f, 40.0f) * 0.02000000141561031f) * 0.1f;
    func_L01_0046E078(agent, &q[2], &q[0], &D_L01_001DEBC8, 1);
    ((f32 *)&q[0])[2] = -(func_003824E0(30.0f, 40.0f) * 0.02000000141561031f) * 0.1f;
    func_L01_0046E078(agent, &q[3], &q[0], &D_L01_001DEBD8, 1);
    ((f32 *)&q[0])[2] = -(func_003824E0(30.0f, 40.0f) * 0.02000000141561031f) * 0.1f;
    func_L01_0046E078(agent, &q[4], &q[0], &D_L01_001DEBE8, 1);
}
/* localdecomp:end func_L01_003C35A0 */

/* localdecomp:start func_L01_003C3748 */
extern void func_003C2F58(M_3C1EE0 *, s32, s128_3C1EE0 *);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);
/* Draw callback for an agent: a small glow at its points 2 and 3, red while it is chasing (state
   5) and blue otherwise. Does nothing for a dead moby. */
void func_L01_003C3748(M_3C1EE0 *moby) {
    s128_3C1EE0 point;
    u32 colour;
    if (moby == 0) {
        return;
    }
    if (moby->b20 == 254) {
        return;
    }
    if (moby->b20 == 253) {
        return;
    }
    colour = (moby->b20 == 5) ? 0x40202080 : 0x40802020;
    func_003C2F58(moby, 2, &point);
    func_003D9508(&point, 11, colour, 1, 0.1f, 0.08f, 0.0f);
    func_003C2F58(moby, 3, &point);
    func_003D9508(&point, 11, colour, 1, 0.1f, 0.08f, 0.0f);
}
/* localdecomp:end func_L01_003C3748 */

/* localdecomp:start func_L01_003C3830 */
#include "vu0.h"
extern s32 D_L01_001E2210[1];
extern s32 D_L01_001DD6E8;
extern vu0_q D_L01_001E21C0[] __attribute__((section(".sdata")));
extern s32 D_L01_001E2200[2];
/* Clears the agent bookkeeping: the eight-entry list of live agents, their count, and the hero's
   four slots with their positions. */
void func_L01_003C3830(void) {
    s32 i, j;
    s32 *slot_owner;
    vu0_q *slot_position;
    for (i = 7; i >= 0; i--) {
        D_L01_001E2210[i] = 0;
    }
    D_L01_001DD6E8 = 0;
    slot_owner = D_L01_001E2200;
    slot_position = D_L01_001E21C0;
    for (j = 3; j >= 0; j--) {
        qzero(slot_position);
        *slot_owner = 0;
        slot_position++;
        slot_owner++;
    }
}
/* localdecomp:end func_L01_003C3830 */

/* localdecomp:start func_L01_003C3898 */
extern s32 D_L01_001E2210[1];

/* Returns 1 when all eight entries of the live agent list are taken, else 0. */
s32 func_L01_003C3898(void)
{
    s32 i;
    s32 *entry;

    i = 0;
    entry = D_L01_001E2210;
    for (; i < 8; i++) {
        if (*entry == 0)
            return 0;
        entry++;
    }
    return 1;
}
/* localdecomp:end func_L01_003C3898 */

/* localdecomp:start func_L01_003C38D0 */
extern s32 D_001A71A0[];
extern s32 D_L01_001E2200[2];
extern s32 D_L01_001E2210[1];
extern s32 D_L01_001DD6E8;
/* Removes an agent: releases its sounds or claims, frees its hero slot and list entry, lowers
   the agent count and deletes the moby. */
void func_L01_003C38D0(u8 *moby) {
    extern void func_L01_004C8598(s32);
    extern void func_L01_003F5EE0(u8 *);
    extern void func_003C2880(u8 *);
    u8 *vars;
    s32 i;
    func_L01_004C8598(D_001A71A0[0]);
    vars = *(u8 **)(moby + 0x68);
    func_L01_003F5EE0(moby);
    if (vars != 0 && *(s16 *)(vars + 0x15C) != -1) {
        D_L01_001E2200[*(s16 *)(vars + 0x15C)] = 0;
    }
    for (i = 0; i < 8; i++) {
        if (D_L01_001E2210[i] == (s32)moby) {
            D_L01_001E2210[i] = 0;
            break;
        }
    }
    D_L01_001DD6E8--;
    if (D_L01_001DD6E8 < 0) D_L01_001DD6E8 = 0;
    func_003C2880(moby);
}
/* localdecomp:end func_L01_003C38D0 */

/* localdecomp:start func_L01_003C39A8 */

extern u8 D_001425C0[];
extern S_002C5640 D_L01_002C5600[];

extern void func_L01_004C7D98(u8 *, u8 *);
extern u8 *func_L01_00392908(u8 *, u8 *);
extern void func_003A52A0(s32, s32, u8 *);
extern s32 func_L01_003BEAA0_003C39A8(void);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00446780(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern s32 func_L01_004CB2D8(void);
extern void func_L01_003C38D0(u8 *);

/* Ends an agent with its final effect for the weapon's level (an explosion that damages at V1, a
   comet at V2 to V3, the Dread blast from V4) and removes it. */
void func_L01_003C39A8(u8 *moby) {
    u8 up[16];
    u8 *effect;
    u8 weapon_level;
    s32 below_v4;

    weapon_level = D_L01_002C5600[D_001425C0[87]].unk1;
    below_v4 = weapon_level < 4;
    if (!below_v4) {
        func_L01_004C7D98(moby + 16, up);
        effect = func_L01_00392908(moby + 16, up);
        if (effect != 0) {
            *(s32 *)(effect + 184) = *(s32 *)(moby + 184);
        }
    } else if (weapon_level == 0 || !below_v4) {
        func_003A52A0(0, 0, moby);
        func_L01_003303B8(moby + 16, 0, 20, 20, 20, 20, 0, 2, 0.5f, 0.0f, 0.0f, 2.0f,
                      func_L01_003BEAA0_003C39A8() == 0, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 25591, 0x407FFF, 8447, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_L01_00446780(moby, moby + 16, 0x1010000, 0, 1, 0, 2.0f, D_L01_002C5600[D_001425C0[87]].unk6C, 0.0f);
    }
    if (func_L01_004CB2D8() != 0) {
        func_L01_003303B8(moby + 16, 0, 3, 3, 3, 6, 3, 0, 0.5f, 0.0f, 0.0f, 2.0f,
                      0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 25591, 0x407FFF, 8447, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    }
    func_L01_003C38D0(moby);
}
/* localdecomp:end func_L01_003C39A8 */

/* localdecomp:start func_L01_003C3C50 */
extern s32 func_L01_003C3898(void);
extern s32 func_00382468(s32);
extern void func_L01_003C39A8(u8 *);

/* Adds an agent to the eight-entry live list; when the list is full, ends a random agent and
   takes its place. */
void func_L01_003C3C50(u8 *moby) {
    s32 i;
    if (((s32 (*)(u8 *))func_L01_003C3898)(moby) == 0) {
        for (i = 0; i < 8; i++) {
            if (((u8 **)D_L01_001E2210)[i] == 0) {
                ((u8 **)D_L01_001E2210)[i] = moby;
                return;
            }
        }
    } else {
        s32 victim = func_00382468(8);
        func_L01_003C39A8(((u8 **)D_L01_001E2210)[victim]);
        ((u8 **)D_L01_001E2210)[victim] = moby;
    }
}
/* localdecomp:end func_L01_003C3C50 */

/* localdecomp:start func_L01_003C3CE8 */
extern s32 D_L01_002BB3E0[];
/* Class interface data lookup: for kind 0 returns D_L01_002BB3E0 and writes its size, 104, to
   the third argument; any other kind returns 0 and writes nothing. */
s32 *func_L01_003C3CE8(s32 class_id, s32 kind, s32 *size_out) {
    if (kind == 0) {
        *size_out = 104;
        return D_L01_002BB3E0;
    }
    return 0;
}
/* localdecomp:end func_L01_003C3CE8 */

/* localdecomp:start func_L01_003C3D08 */
extern void func_L01_003C4C40();
extern void func_L01_003C57E0(u8 *, u8 *);
extern void func_L01_003C5888(M_3C4008 *, B_3C4008 *);
extern s32 func_L01_003C5BA8(s32, u8 *);
extern void func_L01_003C66F8(u8 *, s32, s32);
extern void func_L01_003C57B0(void *, void *, int);
extern void func_L01_003C5290(u8 *, u8 *);
extern void func_L01_003C6F68(void *, s32);
extern s32 func_00382380(u8 *, s32, s32);
extern s32 func_L01_003C7D38(u8 *, u8 *);
extern void func_0038D308(u8 *, u8 *);
extern void func_L01_003C6E78(u8 *, u8 *);
extern s32 func_L01_003C6860(M_3C4008 *);
extern void func_L01_003C5CA8(void *, u8 *);
extern void func_L01_003C5C60(s32, u8 *);
extern void func_L01_003C6EC0(u8 *, u8 *);
extern void func_L01_003C7810(u8 *, u8 *, s32, s32, s32);
extern void func_L01_003C54E8(void *, Obj_003C3C68 *);
extern void func_L01_003C5CE8(u8 *, u8 *);
extern void func_L01_003C5EC0(s32, s32);
extern f32 func_L01_003C7A68(u8 *, u8 *, f32);
void func_L01_003C5DF0(s32, s32, s32);
extern void func_L01_004AA760(s32, s32);
extern s32 func_L01_003C55B8(void *, u8 *);
extern s32 func_L01_004AA710(s32, s32);
extern void func_003A52A0(s32, s32, u8 *);
extern void func_003A4F28(s32);
extern void func_L01_003C5710(u8 *, u128_t *, u128_t *);
extern s32 func_L01_004BA800(void);
extern void func_L01_003C6D30(u8 *, u8 *, f32 *, f32 *, f32 *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_L01_0040E548(void *, void *);
extern f32 func_0038DBA0(f32, f32);
extern void func_L01_003C5220(u8 *, u8 *);
extern s32 func_L01_003C7000(u8 *, u8 *);
extern s32 func_L01_003C7560(u8 *, u8 *);
extern void func_L01_003C5F10(void *, O3C48A8 *);
extern void func_L01_003C6128(void *, O3C48A8 *);
extern s32 func_L01_003C6668(u8 *);
extern void func_L01_00404A10_003C3D08(void *, void *);
extern void func_L01_003C8D60(u8 *);
extern s32 func_0038CAD0(void *);
extern s32 func_L01_004561B8(u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);

extern u8 D_001A4C60[];
extern u8 D_001A4BE0[];
extern u8 D_001A30B0[];
extern u8 D_001BBC40[][16];
extern s16 D_001A4DC0[];
extern u8 *D_001D52FC;
extern s32 D_001D545C;
extern s32 D_L01_001F3F40[];
extern f32 D_L01_001DF950;
extern s32 D_L01_001DECD8;
extern f32 D_L01_001DECDC;
extern f32 D_L01_001DECE0;
extern f32 D_L01_001DECE4;
extern f32 D_L01_001DECE8;
extern s32 D_L01_001DECF8;
__asm__(".extern D_L01_001DECD8, 4");
__asm__(".extern D_L01_001DECDC, 4");
__asm__(".extern D_L01_001DECE0, 4");
__asm__(".extern D_L01_001DECE4, 4");
__asm__(".extern D_L01_001DECE8, 4");
__asm__(".extern D_L01_001DECF8, 4");

typedef struct {
    u128_t base_position;
    u128_t base_angles;
    u8 pad20[0x4C - 0x20];
    s32 w4C;
    u8 pad50[0xA0 - 0x50];
    s32 wA0;
    s32 wA4;
    s32 wA8;
    s32 wAC;
    s32 ramp_state;
    u8 padB4[0xC8 - 0xB4];
    s32 wC8;
    u8 padCC[0xD8 - 0xCC];
    s32 wD8;
    u8 padDC[4];
    s32 wE0;
    u8 padE4[0xF0 - 0xE4];
    s32 wF0;
    f32 bob_weight;
    f32 fF8;
    f32 fFC;
    u8 b100;
    u8 b101;
    u8 pad102[2];
    s32 w104;
    s32 w108;
    s32 w10C;
    u128_t q110;
    f32 f120;
    f32 f124;
    f32 f128;
    u8 pad12C[0x674 - 0x12C];
    f32 ramp_angle;
    u8 pad678[0x6A8 - 0x678];
    f32 ramp_extension;
    u8 pad6AC[0x6BC - 0x6AC];
    s32 stop;
    s32 a6C0[4];
    s32 a6D0[4];
    s32 a6E0[4];
    u8 pad6F0[0x10];
    s32 a700[4];
    s32 a710[4];
    u8 pad720[0x750 - 0x720];
    s32 a750[4];
} V_003C3D08;

typedef struct { u8 pad[0x96]; u16 h96; } Mob_003C3D08;

static __inline__ s32 stop_003C3D08(s32 id, s32 owner)
{
    if (id != -1) {
        u8 *e = D_001A30B0 + id * 128;
        if (*(s32 *)(e + 0xDC) == owner && e[0xD0] != 0) {
            func_003A4F28(id);
        }
    }
    return -1;
}

/* Update of a transport that flies between up to four stops in a level (probably a troop
   dropship). It comes when the hero enters a stop's call area, lands, lowers its ramp while
   boarded, leaves, or carries the hero through a flight with a scripted camera and screen fade.
   It also bobs, keeps its sounds, parts and passengers in step with the loaded level chunk. */
void func_L01_003C3D08(u8 *moby)
{
    u8 *vars_bytes = *(u8 **)(moby + 0x68);
    V_003C3D08 *vars = (V_003C3D08 *)vars_bytes;
    vu0_v4 previous_position;
    vu0_v4 previous_angles;
    s32 i;
    s32 result;
    s32 sound_owner;
    s32 stop_chunk;
    s32 t;
    s32 parts_updated;
    f32 distance_left;
    f32 bob_height, bob_tilt_x, bob_tilt_y;

    if (moby[0x20] == 0) {
        func_L01_003C4C40(moby, vars_bytes);
    }
    previous_position = *(vu0_v4 *)(moby + 0x10);
    previous_angles = *(vu0_v4 *)(moby + 0xF0);
    *(u128_t *)(moby + 0x10) = vars->base_position;
    *(u128_t *)(moby + 0xF0) = vars->base_angles;
    func_L01_003C57E0(moby, vars_bytes);
    func_L01_003C5888((M_3C4008 *)moby, (B_3C4008 *)vars_bytes);
    /* States: 1-2 away, 3 arriving, 4 landed, 5 waiting to leave, 6 leaving, 7 gone, 8-10
       departure with the hero, 11-12 arrival with the hero. */
    switch (moby[0x20]) {
    case 1:
        i = func_L01_003C5BA8((s32)moby, vars_bytes);
        if (i >= 0) {
            if (i != vars->stop) {
                func_L01_003C66F8(moby, i, 0);
            }
            func_L01_003C57B0(moby, vars_bytes, vars->a6D0[i]);
            func_L01_003C5290(moby, vars_bytes);
            func_L01_003C6F68(moby, (s32)vars_bytes);
            func_L01_004450F0(moby, 4, -1);
        } else {
            s32 t = vars->a710[vars->stop];
            if (t != -1 && func_00382380(D_001A4C60, t, 0)) {
                func_L01_004450F0(moby, 3, -1);
            }
        }
        break;
    case 2:
        i = func_L01_003C5BA8((s32)moby, vars_bytes);
        if (i >= 0) {
            if (i != vars->stop) {
                func_L01_003C66F8(moby, i, 0);
            }
            func_L01_003C57B0(moby, vars_bytes, vars->a6D0[i]);
            func_L01_003C5290(moby, vars_bytes);
            func_L01_003C6F68(moby, (s32)vars_bytes);
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            func_L01_003C5290(moby, vars_bytes);
        }
        result = func_L01_003C7D38(moby, vars_bytes);
        func_0038D308(moby + 0xC0, moby + 0xF0);
        if (result == 2) {
            vars->wC8 = 0;
            func_L01_003C6E78(moby, vars_bytes);
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 4:
        i = func_L01_003C5BA8((s32)moby, vars_bytes);
        if (i >= 0 && i != vars->stop) {
            func_L01_003C66F8(moby, i, 0);
            func_L01_003C57B0(moby, vars_bytes, vars->a6D0[i]);
            func_L01_003C5290(moby, vars_bytes);
            func_L01_003C6F68(moby, (s32)vars_bytes);
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 5:
        if (func_L01_003C6860((M_3C4008 *)moby)) {
            func_L01_003C5CA8(moby, vars_bytes);
            func_L01_003C6E78(moby, vars_bytes);
        } else {
            func_L01_003C5C60((s32)moby, vars_bytes);
            func_L01_003C6EC0(moby, vars_bytes);
        }
        if (vars->ramp_state == 0) {
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    case 6:
        if (func_L01_004561B8(moby)) {
            func_L01_003C6EC0(moby, vars_bytes);
            func_L01_003C7810(moby, vars_bytes, vars->a700[vars->stop], -1, 0);
        }
        result = func_L01_003C7D38(moby, vars_bytes);
        func_0038D308(moby + 0xC0, moby + 0xF0);
        if (result != 0) {
            func_L01_004450F0(moby, 7, -1);
        }
        break;
    case 7:
        if (func_L01_004561B8(moby)) {
            func_L01_003C54E8(moby, (Obj_003C3C68 *)vars_bytes);
        }
        break;
    case 8:
        if (func_L01_004561B8(moby)) {
            vars->wF0 = 0;
        }
        D_001A4DC0[0] = 2;
        func_L01_003C5CE8(moby, vars_bytes);
        if (vars->wF0 != 0) {
            if (func_0038CAD0(&vars->wF0)) {
                D_L01_001DF950 = 2.0f;
                func_L01_003C5EC0((s32)moby, (s32)vars_bytes);
                func_L01_004450F0(moby, 10, -1);
            } else {
                D_L01_001DF950 = (1.0f - (f32)vars->wF0 / (f32)D_L01_001DECF8) * 1.1f;
            }
        } else if (*(s32 *)(D_001D52FC + 0x1C4) & 0x40) {
            vars->wF0 = D_L01_001DECF8;
        }
        ((Mob_003C3D08 *)moby)->h96++;
        if (((Mob_003C3D08 *)moby)->h96 > (D_L01_001DECD8 * 5 + 2) / 6) {
            func_L01_003C6EC0(moby, vars_bytes);
            func_L01_004450F0(moby, 9, -1);
        } else {
            func_L01_003C5DF0((s32)moby, (s32)vars_bytes, 1);
        }
        break;
    case 9:
        D_001A4DC0[0] = 2;
        if (vars->wF0 != 0) {
            if (func_0038CAD0(&vars->wF0)) {
                D_L01_001DF950 = 2.0f;
                func_L01_003C5EC0((s32)moby, (s32)vars_bytes);
                func_L01_004450F0(moby, 10, -1);
            } else {
                D_L01_001DF950 = (1.0f - (f32)vars->wF0 / (f32)D_L01_001DECF8) * 1.1f;
            }
        } else if (*(s32 *)(D_001D52FC + 0x1C4) & 0x40) {
            vars->wF0 = D_L01_001DECF8;
        }
        result = func_L01_003C7D38(moby, vars_bytes);
        func_0038D308(moby + 0xC0, moby + 0xF0);
        func_L01_003C5CE8(moby, vars_bytes);
        distance_left = func_L01_003C7A68(moby, vars_bytes, D_L01_001DECDC + D_L01_001DECE0 + 1.0f);
        if (distance_left < D_L01_001DECDC + D_L01_001DECE0) {
            if (distance_left < D_L01_001DECE0) {
                D_L01_001DF950 = 2.0f;
                distance_left = 0.0f;
            } else {
                D_L01_001DF950 = 1.0f - (distance_left - D_L01_001DECE0) / D_L01_001DECDC;
            }
        }
        if (distance_left == 0.0f || result != 0) {
            D_L01_001DF950 = 2.0f;
            func_L01_003C5EC0((s32)moby, (s32)vars_bytes);
            func_L01_004450F0(moby, 10, -1);
        } else {
            func_L01_003C5DF0((s32)moby, (s32)vars_bytes, 1);
        }
        break;
    case 11:
        if (func_L01_004561B8(moby)) {
            vars->wF0 = 0;
        }
        D_001A4DC0[0] = 2;
        if (vars->wF0 != 0) {
            if (func_0038CAD0(&vars->wF0)) {
                D_L01_001DF950 = 2.0f;
                func_L01_003C5EC0((s32)moby, (s32)vars_bytes);
                func_L01_004450F0(moby, 12, -1);
            } else {
                D_L01_001DF950 = (1.0f - (f32)vars->wF0 / (f32)D_L01_001DECF8) * 1.1f;
            }
        } else if (*(s32 *)(D_001D52FC + 0x1C4) & 0x40) {
            vars->wF0 = D_L01_001DECF8;
        }
        result = func_L01_003C7D38(moby, vars_bytes);
        func_0038D308(moby + 0xC0, moby + 0xF0);
        func_L01_003C5CE8(moby, vars_bytes);
        distance_left = func_L01_003C7A68(moby, vars_bytes, D_L01_001DECE4 + D_L01_001DECE8 + 1.0f);
        if (distance_left < D_L01_001DECE4 + D_L01_001DECE8) {
            if (distance_left < D_L01_001DECE8) {
                D_L01_001DF950 = 2.0f;
                distance_left = 0.0f;
            } else {
                D_L01_001DF950 = 1.0f - (distance_left - D_L01_001DECE8) / D_L01_001DECE4;
            }
        }
        if (distance_left == 0.0f || result != 0) {
            D_L01_001DF950 = 2.0f;
            func_L01_003C5EC0((s32)moby, (s32)vars_bytes);
            func_L01_004450F0(moby, 12, -1);
        } else {
            func_L01_003C5DF0((s32)moby, (s32)vars_bytes, 1);
        }
        break;
    case 12:
        if (func_L01_004561B8(moby)) {
            vars->wC8 = 0;
        }
    case 10:
        D_L01_001DF950 = 2.0f;
        D_001A4DC0[0] = 2;
        break;
    }

    if (vars->wAC != D_L01_001F3F40[0]) {
        func_L01_004AA760(0, vars->w4C);
        if (vars->wD8 != 0) {
            func_L01_004AA760(0, vars->wD8);
        }
        vars->wA0 = -1;
        func_L01_004AA760(1, vars->w4C);
        if (vars->wD8 != 0) {
            func_L01_004AA760(1, vars->wD8);
        }
        vars->wA8 = -1;
        vars->wAC = D_L01_001F3F40[0];
    }
    if (D_L01_001F3F40[0] == vars->wE0) {
        sound_owner = vars->wD8;
    } else {
        sound_owner = vars->w4C;
    }
    if (func_L01_003C55B8(moby, vars_bytes)) {
        parts_updated = 0;
        if (!func_L01_004AA710(sound_owner, vars->wA8)) {
            if ((*(G_3C4008 *)&D_001A4BE0).w25C4 != 0x74) {
                if (vars->a6E0[vars->stop] != 0 ||
                    moby[0x20] == 8 || moby[0x20] == 9 || moby[0x20] == 10 || moby[0x20] == 11 || moby[0x20] == 12) {
                    vars->wA8 = ((s32 (*)(s32, s32, s32))func_003A52A0)(1, 4, sound_owner);
                } else {
                    vars->wA8 = stop_003C3D08(vars->wA8, sound_owner);
                }
            } else {
                vars->wA8 = stop_003C3D08(vars->wA8, sound_owner);
            }
        } else if ((*(G_3C4008 *)&D_001A4BE0).w25C4 == 0x74) {
            vars->wA8 = stop_003C3D08(vars->wA8, sound_owner);
        }
        func_L01_003C5710(vars_bytes, (u128_t *)(moby + 0x10), (u128_t *)(moby + 0xF0));
        if (func_L01_004BA800() && vars->bob_weight > 0.0f) {
            vars->bob_weight = vars->bob_weight - 0.020000001f;
            if (vars->bob_weight < 0.0f) {
                vars->bob_weight = 0.0f;
            }
        } else if (vars->bob_weight < 1.0f) {
            vars->bob_weight = vars->bob_weight + 0.020000001f;
            if (1.0f < vars->bob_weight) {
                vars->bob_weight = 1.0f;
            }
        }
        if (0.0f < vars->bob_weight) {
            func_L01_003C6D30(moby, vars_bytes, &bob_height, &bob_tilt_x, &bob_tilt_y);
            *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + bob_height * vars->bob_weight;
            *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), bob_tilt_x * vars->bob_weight);
            *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), bob_tilt_y * vars->bob_weight);
        }
        if (func_L01_0040E548(moby + 0x10, &vars->q110) > 9.9999994e-11f ||
            func_0038DBA0(*(f32 *)(moby + 0xF0), vars->f120) > 1.7453292e-06f ||
            func_0038DBA0(*(f32 *)(moby + 0xF4), vars->f124) > 1.7453292e-06f ||
            func_0038DBA0(*(f32 *)(moby + 0xF8), vars->f128) > 1.7453292e-06f) {
            func_L01_003C5220(moby, vars_bytes);
            parts_updated = 1;
        }
        switch (vars->ramp_state) {
        case 0:
            vars->wA0 = stop_003C3D08(vars->wA0, sound_owner);
            break;
        case 1:
            if (func_L01_003C7000(moby, vars_bytes)) {
                vars->wA0 = stop_003C3D08(vars->wA0, sound_owner);
                vars->ramp_state = 2;
            } else if (!func_L01_004AA710(sound_owner, vars->wA0) &&
                       (*(G_3C4008 *)&D_001A4BE0).w25C4 != 0x74) {
                vars->wA0 = ((s32 (*)(s32, s32, s32))func_003A52A0)(0, 4, sound_owner);
            }
            break;
        case 2:
            vars->wA0 = stop_003C3D08(vars->wA0, sound_owner);
            func_L01_003C7000(moby, vars_bytes);
            break;
        case 3:
            if (func_L01_003C7560(moby, vars_bytes)) {
                vars->wA0 = stop_003C3D08(vars->wA0, sound_owner);
                vars->ramp_state = 0;
            } else if (!func_L01_004AA710(sound_owner, vars->wA0) &&
                       (*(G_3C4008 *)&D_001A4BE0).w25C4 != 0x74) {
                vars->wA0 = ((s32 (*)(s32, s32, s32))func_003A52A0)(0, 4, sound_owner);
            }
            break;
        }
        if (!parts_updated) {
            if (fabs_asm(vars->ramp_angle - vars->fF8) > 1.7453292e-06f ||
                fabs_asm(vars->ramp_extension - vars->fFC) > 9.9999997e-06f) {
                func_L01_003C5220(moby, vars_bytes);
            }
        }
    } else {
        vars->wA0 = stop_003C3D08(vars->wA0, sound_owner);
        vars->wA8 = stop_003C3D08(vars->wA8, sound_owner);
    }
    if (func_L01_003C55B8(moby, vars_bytes)) {
        switch (moby[0x20]) {
        case 8:
        case 9:
        case 10:
            t = vars->a750[vars->stop];
            if (t < 0) {
                stop_chunk = vars->a6C0[vars->stop];
            } else {
                stop_chunk = t;
            }
            break;
        case 11:
        case 12:
            t = vars->a750[vars->w104];
            if (t < 0) {
                stop_chunk = vars->a6C0[vars->w104];
            } else {
                stop_chunk = t;
            }
            break;
        default:
            stop_chunk = vars->a6C0[vars->stop];
            break;
        }
    } else {
        stop_chunk = -1;
    }
    if (vars->w108 != -1) {
        if (D_001D545C == 9 && D_L01_001F3F40[0] == vars->wE0) {
            func_L01_003C5F10(moby, (O3C48A8 *)vars_bytes);
        } else if (vars->b101 != 0 || stop_chunk != D_L01_001F3F40[0] ||
                   (vars->w10C != -1 && !(D_001BBC40[D_001D545C][vars->w10C] & 0x80))) {
            func_L01_003C6128(moby, (O3C48A8 *)vars_bytes);
        } else {
            func_L01_003C5F10(moby, (O3C48A8 *)vars_bytes);
        }
    }
    if (func_L01_003C55B8(moby, vars_bytes) && stop_chunk == D_L01_001F3F40[0] && !func_L01_003C6668(moby)) {
        func_L01_00404A10_003C3D08(func_L01_003C8D60, moby);
    }
}
/* localdecomp:end func_L01_003C3D08 */

/* localdecomp:start func_L01_003C4C40 */
typedef struct {
    u8 pad0[0x32];
    s16 h32;
    u16 h34;
    u8 pad36[0x98 - 0x36];
    s32 w98;
    u8 pad9C[0xAA - 0x9C];
    s16 hAA;
    u8 padAC[0x100 - 0xAC];
} Moby_003C4C40;
typedef struct {
    u8 pad0[0x10];
    s16 h10;
    u8 pad12[0x1C - 0x12];
    u8 b1C;
    u8 pad1D[0x20 - 0x1D];
} Shrub_003C4C40;
typedef struct {
    u8 pad0[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
    s32 w30;
    s32 w34;
    s32 w38;
    u8 pad3C[4];
    Moby_003C4C40 *m40;
    Moby_003C4C40 *m44;
    Moby_003C4C40 *m48;
    Moby_003C4C40 *m4C;
    Moby_003C4C40 *m50;
    Moby_003C4C40 *m54;
    s32 a[6];
    s32 b[4];
    s32 c[4];
    s32 w90;
    s32 w94;
    f32 f98;
    f32 f9C;
    s32 wA0;
    s32 wA4;
    s32 wA8;
    s32 wAC;
    s32 wB0;
    f32 fB4;
    f32 fB8;
    f32 fBC;
    u8 padC0[0x10];
    s32 wD0;
    s32 wD4;
    Moby_003C4C40 *mD8;
    Moby_003C4C40 *mDC;
    u8 padE0[0x14];
    f32 fF4;
    f32 fF8;
    f32 fFC;
    u8 b100;
    u8 b101;
    u8 b102;
    u8 b103;
    u8 pad104[4];
    s32 w108;
    u8 pad10C[4];
    u128_t q110;
    u128_t q120;
    u8 pad130[0x40];
    u8 s170[0x4D];
    u8 b1BD;
    u8 pad1BE[0x670 - 0x1BE];
    u8 s670[0x20];
    u8 s690[0x2C];
    s32 w6BC;
    u8 pad6C0[0x40];
    s32 x700[4];
    u8 pad710[0x10];
    s32 x720[4];
    u8 pad730[0x50];
    s32 x780[4];
    s32 x790[4];
} Vars_003C4C40;
extern u16 *D_L01_0021DE20[];
extern Moby_003C4C40 *D_L01_001E001C_003C4C40;
extern s32 D_L01_001E0058;
extern u16 **D_L01_001D6764;
extern u8 *D_L01_001E0ED4;
extern f32 D_L01_001DEC54;
__asm__(".extern D_L01_001DEC54, 4");
extern void func_L01_0044ED88(void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_0038CB78(void *, s32, s32);
extern void func_L01_0044F888(void *, s32, s32, void *, s32);
extern void func_L01_003C76A0(void *, void *, s32);
extern void func_L01_003C5710(u8 *, u128_t *, u128_t *);
extern void func_L01_003C6128(void *, O3C48A8 *);
extern void func_L01_00477BC0(s32, s32);

static __inline__ Moby_003C4C40 *moby_003C4C40(u16 id)
{
    return D_L01_001E001C_003C4C40 + (id & 0x7FFF);
}

static __inline__ s32 index_003C4C40(Moby_003C4C40 *e)
{
    return e - D_L01_001E001C_003C4C40;
}

/* Initializes the transport: links the mobys of its group by class (hull, parts, ramp, barrier),
   switches on its scenery group, resets the ramp, bob, particles and sounds, and places it at
   its starting stop. */
void func_L01_003C4C40(u8 *moby, Vars_003C4C40 *vars)
{
    u16 *members;
    s32 i;
    s32 j;

    func_L01_0044ED88(moby, vars->s170, 16, vars->w24, vars->w20, -1, 7, 0);
    vars->b1BD = 1;
    func_0038CB78(&vars->m40, 0, 24);
    members = D_L01_0021DE20[vars->w24];
    while ((vars->w24 & 0xFF) != 0xFF && vars->w24 <= D_L01_001E0058 && members != 0 &&
           ((s16)members[-1] >= 0 || members == D_L01_0021DE20[vars->w24])) {
        Moby_003C4C40 *member = moby_003C4C40(*members);
        s16 oclass;

        if (member == 0) {
            break;
        }
        member->h32 = 0x80;
        oclass = member->hAA;
        if (oclass == vars->w34) {
            vars->m48 = member;
        } else if (oclass == vars->w90) {
            vars->m40 = member;
        } else if (oclass == vars->w94) {
            vars->m44 = member;
        } else if (oclass != vars->w30) {
            if (oclass == vars->w28) {
                vars->m4C = member;
                func_L01_0044F888(vars->s170, 0, index_003C4C40(member), vars->s670, 0x60);
            } else if (oclass == vars->w2C) {
                vars->m50 = member;
                func_L01_0044F888(vars->s170, 0, index_003C4C40(member), vars->s690, 0x60);
            } else if (oclass == vars->w38) {
                vars->m54 = member;
                func_L01_0044F888(vars->s170, 0, index_003C4C40(member), vars->s690, 0x60);
                member->w98 = 0;
            }
        }
        members++;
    }
    vars->m40->h34 |= 0x41;
    vars->m44->h34 |= 0x41;
    vars->m48->h34 |= 0x41;
    {
        u16 *scenery;

        for (scenery = D_L01_001D6764[vars->w20];
             scenery != 0 && ((s16)scenery[-1] >= 0 || scenery == D_L01_001D6764[vars->w20]);
             scenery++) {
            Shrub_003C4C40 *piece = (Shrub_003C4C40 *)D_L01_001E0ED4 + (*scenery & 0x7FFF);

            if (piece == 0) {
                break;
            }
            piece->b1C = 0x80;
            piece->h10 = 0x7F80;
        }
    }
    if (vars->wD0 != -1) {
        vars->mD8 = D_L01_001E001C_003C4C40 + vars->wD0;
    }
    if (vars->wD4 != -1) {
        vars->mDC = D_L01_001E001C_003C4C40 + vars->wD4;
    }
    moby[0x30] = 0xFF;
    vars->b100 = 0;
    vars->wB0 = 0;
    vars->f98 = 0.0f;
    vars->f9C = 0.0f;
    vars->fF8 = 0.0f;
    vars->fFC = 0.0f;
    vars->wA4 = 0;
    vars->wA0 = -1;
    vars->wA8 = -1;
    vars->wAC = -1;
    vars->fB4 = func_003824E0(-D_L01_001DEC54, D_L01_001DEC54);
    vars->fB8 = func_003824E0(0.0f, 3.1415927f);
    vars->fBC = func_003824E0(0.0f, 3.1415927f);
    vars->fF4 = 1.0f;
    for (j = 0; j < 6; j++) {
        vars->a[j] = 0;
    }
    for (j = 0; j < 4; j++) {
        vars->b[j] = 0;
        vars->c[j] = 0;
    }
    qzero(&vars->q110);
    qzero(&vars->q120);
    vars->w6BC = func_L01_003C5698(moby, (u8 *)vars);
    func_L01_003C76A0(moby, vars, 1);
    func_L01_003C5710((u8 *)vars, (u128_t *)(moby + 0x10), (u128_t *)(moby + 0xF0));
    vars->b102 = 1;
    if (vars->w108 != -1) {
        func_L01_003C6128(moby, (O3C48A8 *)vars);
    }
    vars->b103 = 0;
    for (i = 0; i < 4; i++) {
        if (vars->x700[i] != -1) {
            func_L01_00477BC0(vars->x700[i], 0);
        }
        if (vars->x720[i] != -1) {
            func_L01_00477BC0(vars->x720[i], 0);
        }
        if (vars->x780[i] != -1) {
            func_L01_00477BC0(vars->x780[i], 0);
        }
        if (vars->x790[i] != -1) {
            func_L01_00477BC0(vars->x790[i], 0);
        }
    }
}
/* localdecomp:end func_L01_003C4C40 */

/* localdecomp:start func_L01_003C5110 */

extern void func_003C7C38(u8 *a0);

/* Refreshes each of the transport's five part mobys and saves its position and angles, so the
   next move is measured from here. */
void func_L01_003C5110(void *moby, u8 *vars) {
    s32 i;
    u8 **parts = (u8 **)(vars + 64);
    for (i = 4; i >= 0; i--) {
        u8 *part = *parts++;
        if (part != 0) {
            u8 *part_vars = *(u8 **)(part + 104);
            func_003C7C38(part);
            *(u128_t *)(part_vars + 112) = *(u128_t *)(part + 16);
            *(u128_t *)(part_vars + 128) = *(u128_t *)(part + 240);
        }
    }
}
/* localdecomp:end func_L01_003C5110 */

/* localdecomp:start func_L01_003C5188 */
extern void func_003C4DA8(void *, void *, void *, void *);

/* Refreshes each of the five part mobys and records its movement since the saved pose in its
   pvars (probably so it carries whoever stands on it), then saves the new pose. */
void func_L01_003C5188(u8 *moby, u8 *vars) {
    u8 **parts = (u8 **)(vars + 0x40);
    s32 i;

    for (i = 0; i < 5; i++) {
        u8 *part = parts[i];

        if (part != 0) {
            u8 *part_vars = *(u8 **)(part + 0x68);
            u128_t delta;

            func_003C7C38(part);
            vec_sub_ab(&delta, part + 0x10, part_vars + 0x70);
            func_003C4DA8(part_vars + 0x30, &delta, part_vars + 0x80, part + 0xF0);
            *(u128_t *)(part_vars + 0x70) = *(u128_t *)(part + 0x10);
            *(u128_t *)(part_vars + 0x80) = *(u128_t *)(part + 0xF0);
        }
    }
}
/* localdecomp:end func_L01_003C5188 */

/* localdecomp:start func_L01_003C5220 */

extern void func_0038D308(u8 *, u8 *);
extern void func_L01_0044F450(u8 *, u8 *);
extern void func_L01_003C5188(u8 *, u8 *);

/* Rebuilds the transport's matrix, places its attached parts, records the pose and ramp values
   they were built from and updates the parts' motion. */
void func_L01_003C5220(u8 *moby, u8 *vars) {
    func_0038D308(moby + 192, moby + 240);
    func_L01_0044F450(moby, vars + 368);
    *(u128_t *)(vars + 272) = *(u128_t *)(moby + 16);
    *(u128_t *)(vars + 288) = *(u128_t *)(moby + 240);
    *(f32 *)(vars + 248) = *(f32 *)(vars + 1652);
    *(f32 *)(vars + 252) = *(f32 *)(vars + 1704);
    func_L01_003C5188(moby, vars);
}
/* localdecomp:end func_L01_003C5220 */

/* localdecomp:start func_L01_003C5290 */
extern vu0_v4 D_L01_002BB2E0[];
extern s32 D_L01_001DECFC;
extern f32 D_L01_001DED00;
extern f32 D_L01_001DED04;
extern s32 D_L01_001DED10;
extern s32 D_L01_001DED14;
extern f32 D_L01_001DED18;
extern f32 D_L01_001DED1C;
extern vu0_v4 D_L01_001DED20[] __attribute__((section(".sdata")));
extern f32 D_L01_001DEDB8[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DECFC, 4");
__asm__(".extern D_L01_001DED00, 4");
__asm__(".extern D_L01_001DED04, 4");
__asm__(".extern D_L01_001DED10, 4");
__asm__(".extern D_L01_001DED14, 4");
__asm__(".extern D_L01_001DED18, 4");
__asm__(".extern D_L01_001DED1C, 4");
__asm__(".extern D_L01_001DED20, 4");
__asm__(".extern D_L01_001DEDB8, 4");
extern void func_L01_0044F9F8(void *, s32, s32);
extern void func_L01_003C5CA8(void *, u8 *);
extern u8 *func_L01_00470150(void *, u8 *, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);

/* Brings the transport out: shows its attachments, sets mode bits 0x41 on its part mobys, turns
   the barrier off, places the parts and spawns any missing engine particles. */
void func_L01_003C5290(u8 *moby, u8 *vars)
{
    Obj_003C3C68 *parts_vars = (Obj_003C3C68 *)vars;
    s32 i;
    u8 *particle;

    func_L01_0044F9F8(vars + 0x170, 128, 1);
    *(u16 *)(*(u8 **)(vars + 0x40) + 0x34) |= 0x41;
    *(u16 *)(*(u8 **)(vars + 0x44) + 0x34) |= 0x41;
    *(u16 *)(*(u8 **)(vars + 0x48) + 0x34) |= 0x41;
    if (*(u8 **)(vars + 0x54)) {
        *(u16 *)(*(u8 **)(vars + 0x54) + 0x34) |= 0x41;
        func_L01_003C5CA8(moby, vars);
    }
    func_L01_003C5220(moby, vars);
    for (i = 0; i < 6; i++) {
        if (parts_vars->a[i] == 0) {
            particle = func_L01_00470150(&D_L01_002BB2E0[i], moby, D_L01_001DECFC, -1, 1, -1, 0, -1,
                                  D_L01_001DED00 * 210000.0f, D_L01_001DED04, 1.0f, 0, 0);
            parts_vars->a[i] = (s32)particle;
            if (particle) particle[3] = 0x44;
        }
    }
    for (i = 0; i < 4; i++) {
        if (parts_vars->b[i] == 0) {
            particle = func_L01_00470150(&D_L01_001DED20[i], moby, D_L01_001DED10, -1, 1, -1, 3, -1,
                                  D_L01_001DEDB8[i] * 210000.0f, D_L01_001DED18, 1.0f, 0, 0);
            parts_vars->b[i] = (s32)particle;
            if (particle) particle[3] = 0x44;
        }
        if (parts_vars->c[i] == 0) {
            particle = func_L01_00470150(&D_L01_001DED20[i], moby, D_L01_001DED14, -1, 1, -1, 0, -1,
                                  D_L01_001DEDB8[i] * 210000.0f, D_L01_001DED1C, 1.0f, 0, 0);
            parts_vars->c[i] = (s32)particle;
            if (particle) particle[3] = 0x44;
        }
    }
}
/* localdecomp:end func_L01_003C5290 */

/* localdecomp:start func_L01_003C54E8 */
extern void func_L01_003C5CA8(void *self, u8 *obj);

extern void func_L01_0044F8D8(void *, s32);
extern void func_003CD250(s32);

/* Puts the transport away: hides its attachments, turns the barrier off and frees all its
   particles. */
void func_L01_003C54E8(void *moby, Obj_003C3C68 *vars) {
    s32 i;

    func_L01_0044F8D8(vars->d, 0);
    ((void (*)(void *, Obj_003C3C68 *))func_L01_003C5CA8)(moby, vars);
    for (i = 0; i < 6; i++) {
        if (vars->a[i] != 0) {
            func_003CD250(vars->a[i]);
            vars->a[i] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        if (vars->b[i] != 0) {
            func_003CD250(vars->b[i]);
            vars->b[i] = 0;
        }
        if (vars->c[i] != 0) {
            func_003CD250(vars->c[i]);
            vars->c[i] = 0;
        }
    }
}
/* localdecomp:end func_L01_003C54E8 */

/* localdecomp:start func_L01_003C55B8 */
extern u16 **D_L01_001D6764;
extern u8 *D_L01_001E0ED4;
/* Returns whether the first piece of the transport's scenery group has a non-zero byte at +0x1C,
   which is read as the transport being present. */
s32 func_L01_003C55B8(void *moby, u8 *vars) {
    u16 *group = D_L01_001D6764[*(s32 *)(vars + 0x20)];
    u8 *piece = D_L01_001E0ED4 + ((*group & 0x7FFF) << 5);

    return piece[0x1C] != 0;
}
/* localdecomp:end func_L01_003C55B8 */

/* localdecomp:start func_L01_003C55F8 */
extern s32 D_L01_001DEE54;
/* Returns the stop the transport was last sent to (D_L01_001DEE54). */
s32 func_L01_003C55F8(void) {
    return D_L01_001DEE54;
}
/* localdecomp:end func_L01_003C55F8 */

/* localdecomp:start func_L01_003C5600 */
/* Returns the byte at pvar +0x103 of the transport, set once the hero has boarded it. */
u8 func_L01_003C5600(u8 *moby) {
    return *(*(u8 **)(moby + 0x68) + 0x103);
}
/* localdecomp:end func_L01_003C5600 */

/* localdecomp:start func_L01_003C5610 */
extern void func_L01_003C6F68(void *, s32);
/* Snaps the transport's ramp fully open. */
void func_L01_003C5610(void *moby) {
    func_L01_003C6F68(moby, *(s32 *)((u8 *)moby + 0x68));
}
/* localdecomp:end func_L01_003C5610 */

/* localdecomp:start func_L01_003C5630 */
extern void func_L01_003C6EF0(void *, s32);
/* Snaps the transport's ramp shut and stops its ramp sound. */
void func_L01_003C5630(void *moby) {
    func_L01_003C6EF0(moby, *(s32 *)((u8 *)moby + 0x68));
}
/* localdecomp:end func_L01_003C5630 */

/* localdecomp:start func_L01_003C5650 */
extern void func_L01_00456230(u8 *o, s32 a);

/* Marks the transport as triggered and as boarded. */
void func_L01_003C5650(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    func_L01_00456230(moby, 1);
    vars[259] = 1;
}
/* localdecomp:end func_L01_003C5650 */

/* localdecomp:start func_L01_003C5688 */
/* Sets the transport's boarded flag (pvar +0x103). */
void func_L01_003C5688(u8 *moby) {
    (*(u8 **)(moby + 104))[259] = 1;
}
/* localdecomp:end func_L01_003C5688 */

/* localdecomp:start func_L01_003C5698 */
extern s32 D_001D545C;
extern u8 D_001BBC40[][16];
extern u8 D_L01_001DFE80[1];

/* Returns the stop the transport starts at: the alternate one once the moby's progress flag or
   the level flag at pvar +0x6B4 is set, else the default. */
s32 func_L01_003C5698(u8 *moby, u8 *vars) {
    s32 flag;
    if ((moby[0xB0] != 0xFF && (D_001BBC40[D_001D545C][moby[0xB0]] & 0x80)) ||
        ((flag = *(s32 *)(vars + 0x6B4)) != -1 && (D_L01_001DFE80[flag] & 0x80))) {
        return *(s32 *)(vars + 0x6B8);
    }
    return *(s32 *)(vars + 0x6B0);
}
/* localdecomp:end func_L01_003C5698 */

/* localdecomp:start func_L01_003C5710 */

/* Stores the transport's base position and angles, before bobbing, in its pvars. */
void func_L01_003C5710(u8 *vars, u128_3C3E90 *position, u128_3C3E90 *angles) {
    *(u128_3C3E90 *)(vars + 0x00) = *position;
    *(u128_3C3E90 *)(vars + 0x10) = *angles;
}
/* localdecomp:end func_L01_003C5710 */

/* localdecomp:start func_L01_003C5728 */
extern void func_L01_003C5110(void *a0, u8 *a1);

extern void func_L01_003C5710(u8 *, u128_t *, u128_t *);
extern void func_0038D308(u8 *, u8 *);
extern void func_L01_0044F450(u8 *, u8 *);

/* Moves the transport at once to a position and angles: stores them as its base pose, rebuilds
   its matrix and attached parts and resets the parts' saved poses. */
void func_L01_003C5728(u8 *moby, u8 *vars, u128_t *position, u128_t *angles) {
    func_L01_003C5710(vars, position, angles);
    *(u128_t *)(moby + 16) = *position;
    *(u128_t *)(moby + 240) = *angles;
    func_0038D308(moby + 192, moby + 240);
    func_L01_0044F450(moby, vars + 368);
    ((void (*)(u8 *, u8 *))func_L01_003C5110)(moby, vars);
}
/* localdecomp:end func_L01_003C5728 */

/* localdecomp:start func_L01_003C57B0 */
extern void func_L01_003C5728(u8 *m, u8 *b, u128_t *pos, u128_t *dir);
extern char *D_L01_001E0100;
/* Moves the transport at once to the position and angles of level cuboid i. */
void func_L01_003C57B0(void *moby, void *vars, int cuboid) {
    char *box = D_L01_001E0100 + cuboid * 128;
    ((void (*)(void *, void *, char *, char *))func_L01_003C5728)(moby, vars, box + 48, box + 112);
}
/* localdecomp:end func_L01_003C57B0 */

/* localdecomp:start func_L01_003C57E0 */
extern u8 D_001A4BE0[];
extern s32 func_00382380(u8 *, s32, s32);
extern void func_L01_00456230(u8 *o, s32 a);

/* Marks the transport triggered and boarded while the hero stands on it or is inside its
   boarding cuboid, and clears the trigger otherwise. Skipped while the hero is in states 49, 101
   or 116. */
void func_L01_003C57E0(u8 *moby, u8 *vars) {
    u8 *hero = D_001A4BE0;
    s32 state = *(s32 *)(hero + 9668);
    if (state == 116 || state == 49 || state == 101) {
        return;
    }
    if (*(s32 *)(hero + 860) == *(s32 *)(vars + 72) ||
        (*(s32 *)(vars + 204) != -1 && func_00382380(hero + 128, *(s32 *)(vars + 204), 0) != 0)) {
        func_L01_00456230(moby, 1);
        vars[259] = 1;
    } else {
        func_L01_00456230(moby, 0);
    }
}
/* localdecomp:end func_L01_003C57E0 */

/* localdecomp:start func_L01_003C5888 */
extern u8 D_001A4BE0[];
extern s32 func_L01_00511A98(void);
extern void func_L01_00511AE8(void);
extern s32 func_L01_003C6860(M_3C4008 *);
extern s32 func_L01_00456250(M_3C4008 *);
/* Ends a scripted hero walk started on the transport once it may: not for walk mode 2, not while
   the hero is still aboard with the barrier on, and only when the float at hero +0x283C is above
   0.9. Clears the walk mode when no walk is running. */
void func_L01_003C5888(M_3C4008 *moby, B_3C4008 *vars) {
    if (vars->b100 == 0) {
        return;
    }
    if (func_L01_00511A98() != 0) {
        if (vars->b100 == 2) {
            return;
        }
        if ((*(G_3C4008 *)&D_001A4BE0).w25C4 == 105) {
            return;
        }
        if (moby->b20 == 5 && func_L01_003C6860(moby) != 0) {
            if (vars->p54 == 0) {
                return;
            }
            if (vars->p54->w98 == 0) {
                return;
            }
        }
        if (func_L01_00456250(moby) != 0) {
            return;
        }
        if (!(0.9f < (*(G_3C4008 *)&D_001A4BE0).f283C)) {
            return;
        }
        func_L01_00511AE8();
        vars->b100 = 0;
    } else {
        vars->b100 = 0;
    }
}
/* localdecomp:end func_L01_003C5888 */

/* localdecomp:start func_L01_003C5970 */
extern struct U_3C41F8 D_L01_001E001C __attribute__((section(".sdata")));
extern s32 D_L01_001F3F40[];
extern u16 *D_L01_0021DE20[];
extern s32 D_L01_001E0058;
extern void func_L01_0042B068(s32, s32);
extern void func_L01_003C5290(u8 *, u8 *);


/* Loads the level chunk of the transport's current stop, brings the transport out and clears
   mode bit 0x80 on every moby of its group. */
void func_L01_003C5970(u8 *moby, u8 *vars) {
    s32 chunk = ((S_3C40F0 *)vars)->arr[((S_3C40F0 *)vars)->idx];
    u16 *members;
    u8 *member;

    if (chunk != -1 && chunk != D_L01_001F3F40[0]) {
        func_L01_0042B068(chunk, 0);
    }
    func_L01_003C5290(moby, vars);
    members = D_L01_0021DE20[*(s32 *)(vars + 36)];
    while ((*(s32 *)(vars + 36) & 0xFF) != 255 && *(s32 *)(vars + 36) <= D_L01_001E0058 && members != 0 &&
           ((s16)members[-1] >= 0 || members == D_L01_0021DE20[*(s32 *)(vars + 36)])) {
        member = (*(u8 * *)&D_L01_001E001C) + ((*members & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        members++;
        *(u16 *)(member + 52) &= 0xFF7F;
    }
}
/* localdecomp:end func_L01_003C5970 */

/* localdecomp:start func_L01_003C5A78 */
extern void func_L01_003C5290(u8 *, u8 *);

extern u16 *D_L01_0021DE20[];
extern s32 D_L01_001E0058;
extern struct U_3C41F8 D_L01_001E001C __attribute__((section(".sdata")));
extern s32 D_L01_001F3F40[];
extern void func_L01_0042B068(s32 a, s32 b);

/* Loads the level chunk used for flying at stop i (the override if set, else the stop's own),
   brings the transport out and clears mode bit 0x80 on its group. */
void func_L01_003C5A78(void *moby, O_3C41F8 *vars, s32 stop) {
    u16 *members;
    M_3C41F8 *member;
    s32 flight_chunk = vars->a1872[stop];

    if (flight_chunk == -1) {
        s32 stop_chunk = vars->a1728[stop];
        if (stop_chunk != flight_chunk && stop_chunk != D_L01_001F3F40[0]) {
            func_L01_0042B068(stop_chunk, 0);
        }
    } else if (flight_chunk != D_L01_001F3F40[0]) {
        func_L01_0042B068(flight_chunk, 0);
    }
    ((void (*)(void *moby, O_3C41F8 *vars))func_L01_003C5290)(moby, vars);
    for (members = D_L01_0021DE20[vars->id];
         (vars->id & 0xFF) != 0xFF && vars->id <= D_L01_001E0058 && members != 0 &&
         ((s16)members[-1] >= 0 || members == D_L01_0021DE20[vars->id]);
         members++) {
        member = *(M_3C41F8 **)&D_L01_001E001C + (members[0] & 0x7FFF);
        if (member == 0) {
            break;
        }
        member->h52 &= 0xFF7F;
    }
}
/* localdecomp:end func_L01_003C5A78 */

/* localdecomp:start func_L01_003C5BA8 */
extern s32 func_00382380(u8 *, s32, s32);
extern s32 D_001D545C;
extern u8 D_001BBC40[][16];
extern u8 D_001A4C60[];


/* Returns the first stop whose call cuboid holds the hero and whose unlock flag, if any, is set,
   or -1. */
s32 func_L01_003C5BA8(s32 unused, u8 *vars) {
    s32 i;
    s32 *flags = (s32 *)(vars + 1856);
    for (i = 0; i < 4; i++, flags++) {
        s32 cuboid = flags[-4];
        s32 flag;
        if (cuboid == -1) {
            continue;
        }
        flag = flags[0];
        if (flag != -1 && !(D_001BBC40[D_001D545C][flag] & 0x80)) {
            continue;
        }
        if (((s32 (*)(void *cuboid, s32 flag, s32 c))func_00382380)(D_001A4C60, cuboid, 0) != 0) {
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_L01_003C5BA8 */

/* localdecomp:start func_L01_003C5C60 */
extern void func_L01_003F5E88(u8 *);
/* Turns the collision of the transport's barrier moby back on. */
void func_L01_003C5C60(s32 moby, u8 *vars) {
    u8 *barrier = *(u8 **)(vars + 84);
    if (barrier != 0 && *(s32 *)(barrier + 152) == 0) {
        func_L01_003F5E88(barrier);
        *(s32 *)(barrier + 152) = *(s32 *)(*(u8 **)(barrier + 36) + 16);
    }
}
/* localdecomp:end func_L01_003C5C60 */

/* localdecomp:start func_L01_003C5CA8 */
extern void func_L01_003F5EE0(u8 *);

/* Turns the collision of the transport's barrier moby off. */
void func_L01_003C5CA8(void *moby, u8 *vars) {
    u8 *barrier = *(u8 **)(vars + 84);
    if (barrier != 0 && *(s32 *)(barrier + 152) != 0) {
        func_L01_003F5EE0(barrier);
        *(s32 *)(barrier + 152) = 0;
    }
}
/* localdecomp:end func_L01_003C5CA8 */

#include "vu0.h"
/* localdecomp:start func_L01_003C5CE8 */

typedef struct { vu0_q q; } vu0_s_003C5CE8;
static __inline__ void vec_add_copy_003C5CE8(void *d, void *b, void *cd, void *cs, f32 *zp, f32 z) {
    vu0_q x, y, w;
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_v4 *)cs));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)cd) : "j"(y), "j"(x));
    *zp = z;
    __asm__("lqc2 %0, %1" : "=j"(w) : "m"(*(vu0_v4 *)d));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(w) : "j"(x));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(w));
}
extern f32 D_L01_001DECEC;
extern f32 D_L01_001DECF0;
extern f32 D_L01_001DECF4;
__asm__(".extern D_L01_001DECEC, 4");
__asm__(".extern D_L01_001DECF0, 4");
__asm__(".extern D_L01_001DECF4, 4");
extern vu0_v4 D_L01_001E2A40[];
extern char *D_L01_001E0100;
extern f32 fe_func_0038CED8(void *);
extern f32 fe_func_0038D160(f32, f32);
extern void fe_func_0038CE20(void *, void *, f32);
extern void func_L01_003EB3C0(s32, void *);
extern void func_L01_003EB350(s32, void *);

/* Aims the scripted camera during a flight: it stays at the current stop's camera cuboid and
   looks at a point ahead of the transport. */
void func_L01_003C5CE8(u8 *moby, u8 *vars) {
    vu0_v4 target;
    vu0_v4 to_target;
    vu0_v4 angles;
    vu0_v4 camera;
    s32 i;
    f32 z;
    char *box;

    fe_func_0038CE20(&target, moby + 0xC0, D_L01_001DECEC + D_L01_001DECF0 * *(f32 *)(vars + 0xC8));
    z = target.z + D_L01_001DECF4;
    vec_add_copy_003C5CE8(&target, moby + 0x10, &camera, D_L01_001E2A40, &target.z, z);
    vec_sub_ab(&to_target, &target, &camera);
    qzero(&angles);
    angles.y = -fe_func_0038D160(fe_func_0038CED8(&to_target), to_target.z);
    angles.z = fe_func_0038D160(to_target.x, to_target.y);
    func_L01_003EB3C0(0, &angles);
    if ((u8)(moby[0x20] - 11) < 2) {
        box = D_L01_001E0100 + *(s32 *)((*(s32 *)(vars + 0x104) << 2) + vars + 0x760) * 128;
    } else {
        box = D_L01_001E0100 + *(s32 *)((*(s32 *)(vars + 0x6BC) << 2) + vars + 0x760) * 128;
    }
    func_L01_003EB350(0, box + 0x30);
}
/* localdecomp:end func_L01_003C5CE8 */

/* localdecomp:start func_L01_003C5DF0 */
#include "vu0.h"
__asm__(".extern D_L01_001DEDD0, 8");
extern u8 D_L01_001DEDD0[8];
extern u8 D_001A4C60[];
extern u8 D_001A4BE0[];
/* Holds the hero in the transport's seat: sets his position and facing from the moby, then puts
   him in state 0x31 when the flag is set and 0x74 otherwise. */
void func_L01_003C5DF0(s32 moby_addr, s32 unused, s32 riding) {
    extern void func_0038D000(void *, void *, void *);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_L01_005003D0(s32, s32);
    vu0_v4 seat, angles;
    u8 *moby = (u8 *)moby_addr;
    u8 *hero;
    f32 yaw;
    func_0038D000(&seat, D_L01_001DEDD0, moby + 0xC0);
    {
        vu0_q qa, qb, qr;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(seat));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(moby + 0x10)));
        yaw = *(f32 *)(moby + 0xF8);
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(seat) : "j"(qr));
    }
    qzero(&angles);
    angles.z = func_0038DAB8(yaw, 3.1415927f);
    *(vu0_q *)D_001A4C60 = *(vu0_q *)&seat;
    hero = D_001A4C60 - 0x80;
    *(vu0_q *)(*(u8 **)(hero + 0x25C0) + 0x10) = *(vu0_q *)&seat;
    *(vu0_q *)(hero + 0x90) = *(vu0_q *)&angles;
    if (riding) {
        if (*(s32 *)(hero + 0x25C4) != 0x31) func_L01_005003D0(0x31, 1);
    } else {
        if (*(s32 *)(hero + 0x25C4) != 0x74) func_L01_005003D0(0x74, 1);
    }
}
/* localdecomp:end func_L01_003C5DF0 */

/* localdecomp:start func_L01_003C5EC0 */
void func_L01_003C5DF0(s32, s32, s32);
void func_L01_003EB5E0(s32, s32);
extern s32 D_L01_001DF95C;

/* Ends a ride: ends the scripted camera, leaves the hero in the seat in state 0x74 and clears
   D_L01_001DF95C. */
void func_L01_003C5EC0(s32 moby, s32 vars) {
    func_L01_003EB5E0(0, 3);
    func_L01_003C5DF0(moby, vars, 0);
    D_L01_001DF95C = 0;
}
/* localdecomp:end func_L01_003C5EC0 */

/* localdecomp:start func_L01_003C5F10 */
extern u8 *D_L01_001E001C_003C5F10;
extern u16 *D_L01_0021DE20[];
extern s32 D_L01_001E0058;
/* Brings the transport's squad aboard (probably Galactic Rangers): places each living member in
   its slot and makes it, its linked moby and that moby's attachment visible and solid again. */
void func_L01_003C5F10(void *moby, O3C48A8 *vars) {
    extern void func_L01_003C64E0(void *, s32, u128_t *, f32 *);
    extern void func_0038D308(u8 *, u8 *);
    extern void func_L01_0044FD88(u8 *, u8 *, s32, s32);
    u128_t pos;
    f32 yaw;
    u16 *members;
    u8 *member, *member_vars, *body, *attachment;
    s32 i = 0;
    s32 group;
    members = D_L01_0021DE20[vars->group];
    while (group = vars->group, (group & 255) != 255 && group <= D_L01_001E0058 && members != 0 &&
           ((s16)members[-1] >= 0 || members == D_L01_0021DE20[group])) {
        member = D_L01_001E001C_003C5F10 + ((*members & 0x7FFF) << 8);
        if (member == 0) break;
        if (member[0x20] == 254) goto next;
        if (member[0x20] == 253) goto next;
        member_vars = *(u8 **)(member + 0x68);
        *(u16 *)(member + 0x34) &= 0xFFFD;
        func_L01_003C64E0(moby, i, &pos, &yaw);
        *(u128_t *)(member + 0x10) = pos;
        *(f32 *)(member + 0xF8) = yaw;
        if (*(s32 *)(member_vars + 0x50) == -1) goto next;
        body = D_L01_001E001C_003C5F10 + (*(s32 *)(member_vars + 0x50) << 8);
        *(u128_t *)(body + 0x10) = pos;
        *(f32 *)(body + 0xF8) = yaw;
        if (!(*(u16 *)(body + 0x34) & 2) && body[0x31] && !(*(u16 *)(body + 0x34) & 0x80)) goto next;
        attachment = *(u8 **)(*(u8 **)(body + 0x68) + 0x550);
        *(u16 *)(body + 0x34) &= 0xFFBC;
        *(u16 *)(body + 0x34) |= *(u16 *)(*(u8 **)(body + 0x24) + 0x44) & 0x1000;
        { s32 data = *(s32 *)(*(u8 **)(body + 0x24) + 0x10);
        *(u16 *)(body + 0x34) &= 0xFF7F;
        *(s32 *)(body + 0x98) = data; }
        func_0038D308(member + 0xC0, member + 0xF0);
        func_0038D308(body + 0xC0, body + 0xF0);
        if (attachment != 0) {
            *(u16 *)(attachment + 0x34) &= 0xFFBE;
            *(u16 *)(attachment + 0x34) |= *(u16 *)(*(u8 **)(attachment + 0x24) + 0x44) & 0x1000;
            { s32 data = *(s32 *)(*(u8 **)(attachment + 0x24) + 0x10);
            *(u16 *)(attachment + 0x34) &= 0xFF7F;
            *(s32 *)(attachment + 0x98) = data; }
            func_L01_0044FD88(body, attachment, 0, 0);
        }
next:
        i++;
        members++;
    }
    vars->active = 1;
}
/* localdecomp:end func_L01_003C5F10 */

/* localdecomp:start func_L01_003C6128 */
extern struct U_3C41F8 D_L01_001E001C __attribute__((section(".sdata")));
extern u16 *D_L01_0021DE20[];
extern s32 D_L01_001E0058;
extern void func_L01_004AA7E8(M3C48A8 *m, s32 a1);
/* Takes the transport's squad away: flags each living member, hides its linked moby and
   attachment without collision, and stops their sounds. */
void func_L01_003C6128(void *moby, O3C48A8 *vars) {
    s16 *members;
    M3C48A8 *member;
    M3C48A8 *body;
    M3C48A8 *attachment;
    s32 group;

    members = ((s16 * *)&D_L01_0021DE20)[vars->group];
    while (group = vars->group, (group & 0xFF) != 255 && group <= D_L01_001E0058 && members != 0 &&
             (members[-1] >= 0 || members == ((s16 * *)&D_L01_0021DE20)[group])) {
        member = &(*(M3C48A8 * *)&D_L01_001E001C)[*members & 0x7FFF];
        if (member == 0) {
            break;
        }
        if (member->state == 254) {
            goto next;
        }
        if (member->state == 253) {
            goto next;
        }
        if (member->flags & 2) {
            goto next;
        }
        if (member->vars->link == -1) {
            goto next;
        }
        body = &(*(M3C48A8 * *)&D_L01_001E001C)[member->vars->link];
        attachment = body->vars->child;
        member->flags |= 2;
        body->f98 = 0;
        body->flags = (body->flags | 0x43) & ~0x1000;
        func_L01_004AA7E8(body, 1);
        if (attachment != 0) {
            attachment->f98 = 0;
            attachment->flags = (attachment->flags | 0x41) & ~0x1000;
            func_L01_004AA7E8(attachment, 1);
        }
next:
        members++;
    }
    vars->active = 0;
}
/* localdecomp:end func_L01_003C6128 */

/* localdecomp:start func_L01_003C6288 */
typedef struct {
    u8 p0[0x170];
    s32 x170;
    s32 x174;
    u8 p178[8];
    s32 x180;
} V_003C6288;

extern f32 func_0038DAB8(f32, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_L01_004F50C8(void *, void *, s32, s32);
__asm__(".extern D_L01_001DEDD0, 8");
extern u8 D_L01_001DEDD0[8];
extern u8 D_001A4BE0[];

/* Shows the transport at its current stop and teleports the hero to its seat, facing back, in
   state 0x74. */
void func_L01_003C6288(u8 *moby) {
    vu0_v4 seat;
    vu0_v4 angles;

    func_L01_003C5970(moby, *(u8 **)(moby + 0x68));
    func_0038D000(&seat, D_L01_001DEDD0, moby + 0xC0);
    vec_add_ba(&seat, &seat, moby + 0x10);
    qzero(&angles);
    angles.z = func_0038DAB8(*(f32 *)(moby + 0xF8), 3.1415927f);
    (*(V_003C6288 *)&D_001A4BE0).x170 = 0;
    (*(V_003C6288 *)&D_001A4BE0).x174 = 0;
    (*(V_003C6288 *)&D_001A4BE0).x180 = 0;
    func_L01_004F50C8(&seat, &angles, 0x74, 1);
}
/* localdecomp:end func_L01_003C6288 */

/* localdecomp:start func_L01_003C6318 */
extern void func_0038CF68(void *, void *, f32);

/* Writes the flat unit vector pointing out of the transport's back (the opposite of its forward
   row). */
void func_L01_003C6318(u8 *moby, f32 *direction) {
    vec_neg(direction, moby + 0xC0);
    direction[2] = 0.0f;
    func_0038CF68(direction, direction, 1.0f);
}
/* localdecomp:end func_L01_003C6318 */

/* localdecomp:start func_L01_003C6350 */
extern f32 func_0038DAB8(f32, f32);

/* Writes the angles facing the opposite way to the transport. */
void func_L01_003C6350(u8 *moby, u8 *angles) {
    qzero(angles);
    *(f32 *)(angles + 8) = func_0038DAB8(*(f32 *)(moby + 0xF8), 3.1415927f);
}
/* localdecomp:end func_L01_003C6350 */

/* localdecomp:start func_L01_003C6390 */
#include "vu0.h"
extern u8 D_L01_001DEDE0[8];
__asm__(".extern D_L01_001DEDE0, 8");
/* Writes the world position of the point at offset D_L01_001DEDE0 in the transport's frame. */
void func_L01_003C6390(u8 *moby, void *point) {
    extern void func_0038D000(void *, void *, void *);
    func_0038D000(point, D_L01_001DEDE0, moby+0xC0);
    vec_add_ba(point,point,moby+0x10);
}
/* localdecomp:end func_L01_003C6390 */

/* localdecomp:start func_L01_003C63E0 */
#include "vu0.h"
extern s32 D_L01_001F3F40[];
extern char *D_L01_001E0100;
extern u8 D_L01_001DEE10[8];
extern u8 D_L01_001DEDF0[8];
extern f32 D_L01_001DEE20;
extern u8 D_001A4CD0[];
__asm__(".extern D_L01_001E0100, 4");
__asm__(".extern D_L01_001DEE10, 8");
__asm__(".extern D_L01_001DEDF0, 8");
__asm__(".extern D_L01_001DEE20, 4");
/* Shows the transport at its current stop and teleports the hero to it: to a set cuboid in the
   alternate chunk, otherwise to an offset beside the moby chosen by the flag. */
void func_L01_003C63E0(u8 *moby,s32 face_back) {
    extern void func_L01_003C5970(u8 *,u8 *);
    extern void func_0038D000(void *,void *,void *);
    extern f32 func_0038DAB8(f32,f32);
    extern void func_0038CBA0(void *,s32);
    extern void func_L01_004F50C8(void *,void *,s32,s32);
    vu0_v4 position,angles;
    u8 *vars=*(u8 **)(moby+0x68);
    func_L01_003C5970(moby,vars);
    if(D_L01_001F3F40[0]==*(s32 *)(vars+0xE0) && *(s32 *)(vars+0xE4)!=-1) {
        char *box=D_L01_001E0100+(*(s32 *)(vars+0xE4)<<7);
        *(vu0_q *)&position=*(vu0_q *)(box+0x30);
        *(vu0_q *)&angles=*(vu0_q *)(box+0x70);
    } else {
        if(face_back)func_0038D000(&position,D_L01_001DEE10,moby+0xC0);
        else func_0038D000(&position,D_L01_001DEDF0,moby+0xC0);
        vec_add_ab(&position,&position,moby+0x10);
        qzero(&angles);
        if(face_back)angles.z=func_0038DAB8(*(f32 *)(moby+0xF8),D_L01_001DEE20);
        else angles.z=*(f32 *)(moby+0xF8);
    }
    func_0038CBA0(D_001A4CD0,0xA0);
    func_L01_004F50C8(&position,&angles,0x74,1);
}
/* localdecomp:end func_L01_003C63E0 */
