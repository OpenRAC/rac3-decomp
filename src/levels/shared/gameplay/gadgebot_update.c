#include "common.h"

typedef struct { u8 pad[0x330]; s32 ids[8]; } Grp_003345D0;

typedef struct {
    u8 pad[0x330];
    s32 ids[8];
} Obj_003347B0;

typedef struct {
    u8 pad[0x330];
    s32 ids[8];
} GroupState_00334958;

typedef struct {
    u8 pad[0x330];
    s32 ids[8];
} Obj_00334B10;

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) t1v;
typedef t1v t0v;

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00332360;
typedef struct {
    u8 pad0[0x350];
    s32 w350;
    u8 pad354[4];
    u8 *p358;
    u8 pad35C[4];
    s32 command_cooldown;
} St_00332360;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0xF];
    unsigned long d30;
    u8 pad38[0x30];
    St_00332360 *p68;
    u8 pad6C[0x29];
    u8 b95;
    u8 pad96[2];
    s32 w98;
    u8 pad9C[0xE];
    s16 hAA;
} Obj_00332360;
typedef struct {
    u8 pad0[0x25C0];
    s32 w25C0;
    u8 pad25C4[0x286C - 0x25C4];
    s32 w286C;
} Hero_00332360;

/* localdecomp:start func_L19_00331380 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    u8 b10;
} An_00331380;

typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x44 - 0x14];
    u16 h44;
    u8 pad46[0x48 - 0x46];
    An_00331380 *a48;
    u8 pad4C[0x50 - 0x4C];
    An_00331380 *a50;
    An_00331380 *a54;
} Cl_00331380;

typedef struct M_00331380 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[3];
    Cl_00331380 *cls;
    u8 pad28[0x34 - 0x28];
    u16 h34;
    u8 pad36[0x42 - 0x36];
    u8 b42;
    u8 b43;
    u8 pad44[0x60 - 0x44];
    u8 b60;
    u8 pad61[0x68 - 0x61];
    void *pv;
    u8 pad6C[0x95 - 0x6C];
    u8 command;
    u16 state_timer;
    s32 w98;
    u8 pad9C[0xAA - 0x9C];
    s16 class_id;
    u8 padAC[0xC0 - 0xAC];
    f32 mtx[12];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} M_00331380;

typedef struct {
    u8 pad0[0x80];
    u8 b80[0x140 - 0x80];
    f32 f140;
    f32 f144;
    u8 pad148[0x164 - 0x148];
    f32 f164;
    u8 pad168[0x170 - 0x168];
    f32 f170;
    f32 f174;
    u8 pad178[0x1C0 - 0x178];
    s32 w1C0;
    u8 pad1C4[0x1C8 - 0x1C4];
    s32 w1C8;
    u8 pad1CC[0x1D4 - 0x1CC];
    s32 w1D4;
    u8 pad1D8[0x1E0 - 0x1D8];
    vu0_v4 velocity;
    u8 pad1F0[0x218 - 0x1F0];
    s32 w218;
    u8 pad21C[0x354 - 0x21C];
    M_00331380 *pod;
    M_00331380 *target;
    u8 pad35C[0x364 - 0x35C];
    f32 f364;
    u8 pad368[0x36C - 0x368];
    u8 t36C[4];
    s32 w370;
    s32 w374;
    s32 w378;
    s32 w37C;
    u8 pad380[0x384 - 0x380];
    f32 f384;
    f32 f388;
    u8 b38C[0x3A0 - 0x38C];
    f32 f3A0;
    u8 pad3A4[0x3C0 - 0x3A4];
    vu0_v4 move_target;
} P_00331380;

extern Hero_00332360 D_1A4BE0;
extern u8 D_1A4C60[];
extern s32 D_001D545C;
extern s32 D_001A80A8[];
extern s32 D_L19_001DF240;
extern s32 D_L19_001DCBE0;
extern s32 D_L19_001E8E58_00332360[];
extern s32 func_L01_0044C108(void *);
extern void func_L19_00332948(void *);
extern void func_L01_0041A5B0(s32, s32);
extern s32 func_L01_004561E0(void *);
extern s32 func_L01_004561B8(void *);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern s32 func_L01_00454370(void *, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C2880(void *);
extern s32 func_L01_00456250(void *);
extern void func_L01_00456230(void *, s32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void func_L19_00333C60(u8 *);
extern void func_L19_00333580(u8 *, vu0_v4);
extern f32 func_L01_0040E570(u8 *, u8 *);
extern void func_L19_003336E0(void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern s32 func_L01_0045BD10(void *, f32);
extern f32 func_0038CF38(void *, void *);
extern s32 func_0038CAD0(void *);
extern void func_L19_003556D0(void *, void *);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern int func_L19_00335210(u8 *, u8 *);
extern s32 func_L19_003556B0(u8 *);
extern void func_L19_00355720(void *, void *);
extern void func_003C5060(u8 *, float *, float *, int);
extern void func_0038D000(void *, void *, void *);
extern u8 *func_L19_00333DC0(u8 *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L01_0044E1B8(void *, f32);
extern void func_L01_004468C8(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 func_L01_0045A9F0(void *);
extern void func_L19_0030D928(u8 *, void *, void *);
extern f32 func_L01_004395E0(void *);
extern f32 func_L06_0042B660(f32, u8 *, u8 *);
extern s32 func_L19_00335130(u8 *);
extern s32 func_L19_0030D8F8(u8 *, u8 *);
extern void func_L19_00335330(u8 *);
extern void func_003C4BB0(void *, f32);
extern void func_L19_00349A18(void *, void *, void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_L19_00349AF0(void *, f32);
extern void func_L19_00335748(void *, void *);
extern void func_L19_00335408(void *, void *);
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_0038D308(void *, void *);
extern u8 *func_L19_00334CF0();
extern s32 func_L03_003F6A80(void *, void *, void *, s32, s32);
extern void func_L19_00333FC0(u8 *);
extern void func_L01_004436F4(void *);

#define HERO_00331380 ((u8 *)&D_1A4BE0)

/* Main update of a Gadgebot. It runs only while the hero is in one of the two bodies that
   command them (classes 0x57 and 0x18B2), handles the current command and state (following,
   waiting, fighting, filling sockets, riding, lifting, operating, being thrown, respawning),
   then does the common per-frame work. */
void func_L19_00331380(M_00331380 *moby) {
    P_00331380 *pvars;

    if (func_L01_0044C108(&moby->pos) == 0) {
        return;
    }
    pvars = moby->pv;
    func_L19_00332948(moby);
    {
        u8 *hero = HERO_00331380;
        M_00331380 *h = *(M_00331380 **)(hero + 0x25C0);
        if (h->class_id != 0x57 && h->class_id != 0x18B2) {
            return;
        }
    }
    switch (moby->command) {
    case 0:
        break;
    case 1:
        if (D_001D545C == 0x1B || D_001D545C == 8) {
            s32 t = D_001A80A8[0];
            s32 k = 1 << D_001D545C;
            if ((t & k) == 0) {
                func_L01_0041A5B0(0xB93, 0x36);
            }
        }
        if (func_L01_004561E0(moby)) {
            func_L01_0045BD78(moby, 0.0024f, 0.060000002f, 0.0050265486f, 0.12566371f);
            pvars->f164 = 0.008f;
            pvars->f174 = 0.5f;
        }
        break;
    case 2:
        if (func_L01_004561E0(moby)) {
            func_L01_0045BD78(moby, 0.004f, 0.10000001f, 0.010053097f, 0.25132743f);
            pvars->f164 = 0.008f;
            pvars->f174 = 0.0f;
        }
        break;
    case 3:
        if (func_L01_004561E0(moby)) {
            func_L01_0045BD78(moby, 0.0024f, 0.060000002f, 0.010053097f, 0.25132743f);
            pvars->f164 = 0.008f;
            pvars->f174 = 0.1f;
        }
        break;
    case 4:
        if (func_L01_004561E0(moby)) {
            func_L01_0045BD78(moby, 0.0024f, 0.060000002f, 0.0050265486f, 0.12566371f);
            pvars->f164 = 0.0024f;
            pvars->f174 = 0.4f;
        }
        break;
    case 5:
        if (func_L01_004561E0(moby)) {
            func_L01_0045BD78(moby, 0.0024f, 0.060000002f, 0.0050265486f, 0.12566371f);
            pvars->f164 = 0.0024f;
            pvars->f174 = 0.05f;
        }
        break;
    case 6:
        if (func_L01_004561E0(moby)) {
            func_L01_0045BD78(moby, 0.0024f, 0.060000002f, 0.010053097f, 0.25132743f);
            pvars->f164 = 0.0072000003f;
            pvars->f174 = 0.05f;
        }
        break;
    case 8: {
        s32 r = func_L01_00454370(moby, pvars->b80);
        if (r & 1) {
            func_003C2880(moby);
            return;
        }
        if (r & 2) {
            func_L01_004450F0((u8 *)moby, 2, 0);
        }
        break;
    }
    }
    /* States: 1 in its pod, 2 and 4 idle near the hero, 3 following, 5 stepping aside, 6
       answering, 8 to 10 attacking, 11 and 12 entering a socket, 13 to 16 riding a mount, 17 to
       20 working a device, 21 falling, 23 destroyed until it respawns. */
    switch (moby->state) {
    case 1:
        if (pvars->pod != 0 && func_L01_00456250(pvars->pod)) {
            func_L01_004450F0((u8 *)moby, 4, 1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            if (moby->b43 != 0) {
                func_003C3A10((u8 *)moby, 0, func_00382468(moby->cls->a48->b10), 0xC);
            }
            pvars->w370 = 2;
            pvars->f174 = 0.5f;
            pvars->w374 = (func_00382498(0x3C, 0x78) * 5 + 2) / 6;
            pvars->w378 = 0;
            pvars->w37C = 0;
        }
        func_L19_00333C60((u8 *)moby);
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            if (moby->b43 != 0) {
                func_003C3A10((u8 *)moby, 0, func_00382468(moby->cls->a48->b10), 0xC);
            }
            pvars->w370 = 2;
            pvars->f174 = 0.5f;
            {
                u8 *hero = HERO_00331380;
                pvars->target = *(M_00331380 **)(hero + 0x25C0);
            }
        }
        {
            {
                vu0_v4 cam = *(vu0_v4 *)D_1A4C60;
                func_L19_00333580((u8 *)moby, cam);
            }
        }
        if (func_L01_0040E570((u8 *)&pvars->move_target, (u8 *)&moby->pos) > 9.0f) {
            func_L01_004450F0((u8 *)moby, 3, -1);
            break;
        }
        func_L19_00333C60((u8 *)moby);
        break;
    case 3: {
        f32 d;
        if (func_L01_004561B8(moby)) {
            if (moby->b43 != 2) {
                func_003C3A10((u8 *)moby, 2, func_00382468(moby->cls->a50->b10), 8);
            }
            pvars->f174 = 0.5f;
            {
                u8 *hero = HERO_00331380;
                pvars->target = *(M_00331380 **)(hero + 0x25C0);
            }
        }
        {
            {
                vu0_v4 cam = *(vu0_v4 *)D_1A4C60;
                func_L19_00333580((u8 *)moby, cam);
            }
        }
        func_L19_003336E0(moby);
        d = func_L01_0040E570((u8 *)&pvars->move_target, (u8 *)&moby->pos);
        if (d < 1.0f || (pvars->w1C0 >= 0x65 && d < 9.0f)) {
            func_L01_004450F0((u8 *)moby, 4, -1);
        }
        break;
    }
    case 5:
        if (func_L01_004561B8(moby)) {
            if (moby->b43 != 2) {
                func_003C3A10((u8 *)moby, 2, func_00382468(moby->cls->a50->b10), 0x11);
            }
            pvars->f174 = 0.1f;
            pvars->move_target.x = func_0038D098(pvars->f364);
            pvars->move_target.y = func_0038D0B0(pvars->f364);
            pvars->move_target.z = 0.0f;
            vec_add_ab(&pvars->move_target, &pvars->move_target, &moby->pos);
        }
        func_L19_003336E0(moby);
        if (moby->state_timer >= 0x1A) {
            func_L01_004450F0((u8 *)moby, 4, -1);
        }
        break;
    case 6:
        if (func_L01_004561B8(moby)) {
            switch (moby->class_id) {
            case 0x93C:
            case 0x940:
                if (moby->b43 != 3) {
                    func_003C3A10((u8 *)moby, 3, 0, 0x11);
                }
                break;
            case 0xA59:
                if (moby->b43 != 3) {
                    func_003C3A10((u8 *)moby, 3, 0, 0x11);
                }
                break;
            }
        }
        {
            u8 *hero = HERO_00331380;
            func_L01_0045BD10(moby, func_0038D160(*(f32 *)(hero + 0x80) - moby->pos.x, *(f32 *)(hero + 0x84) - moby->pos.y));
        }
        if (moby->b60 & 2) {
            func_L01_004450F0((u8 *)moby, 4, -1);
        }
        break;
    case 7:
        if (func_L01_004561B8(moby)) {
            pvars->f174 = 0.1f;
        }
        if (pvars->f174 < func_0038CF38(&moby->pos, &pvars->move_target)) {
            if (moby->b43 != 2) {
                func_003C3A10((u8 *)moby, 2, func_00382468(moby->cls->a50->b10), 8);
            }
            func_L19_003336E0(moby);
        } else {
            if (moby->b43 != 0) {
                func_003C3A10((u8 *)moby, 0, func_00382468(moby->cls->a48->b10), 0x11);
            }
        }
        if (func_0038CAD0(pvars->t36C)) {
            func_L01_004450F0((u8 *)moby, 4, -1);
        }
        break;
    case 11: {
        {
            vu0_v4 v;
            f32 a;
            M_00331380 *t;
            if (func_L01_004561B8(moby)) {
                if (moby->b43 != 2) {
                    func_003C3A10((u8 *)moby, 2, func_00382468(moby->cls->a50->b10), 8);
                }
            }
            func_L19_003556D0(pvars->target, &v);
            t = pvars->target;
            a = func_0038DBA0(t->fF8, func_0038D160(moby->pos.x - t->pos.x, moby->pos.y - t->pos.y));
            if (fabs_asm(a) > 1.0471976f) {
                f32 d = func_0038CF38(&pvars->target->pos, &v);
                f32 h = a * 0.5f;
                pvars->move_target.x = func_0038D098(func_0038DAB8(pvars->target->fF8, h)) * d;
                pvars->move_target.y = func_0038D0B0(func_0038DAB8(pvars->target->fF8, h)) * d;
                pvars->move_target.z = 0.0f;
                vec_add_ba(&pvars->move_target, &pvars->move_target, &pvars->target->pos);
            } else {
                pvars->move_target = v;
            }
            if ((D_L19_001DF240 & 3) == (((s32)moby >> 8) & 3)) {
                if (func_L19_00335210((u8 *)moby, (u8 *)&v)) {
                    pvars->f140 = 0.05f;
                } else {
                    pvars->f140 = 0.1f;
                }
            }
            func_L19_003336E0(moby);
            if (!func_L19_003556B0((u8 *)pvars->target) || pvars->w1C0 >= 0x65) {
                pvars->f140 = 0.1f;
                func_L01_004450F0((u8 *)moby, 4, 1);
            } else if (func_L01_0040E570((u8 *)&moby->pos, (u8 *)&v) <= pvars->f174 * pvars->f174) {
                func_L01_004450F0((u8 *)moby, 0xC, -1);
            }
        }
        break;
    }
    case 12:
        if (func_L01_004561B8(moby)) {
            func_L19_00355720(pvars->target, moby);
            pvars->f170 = 0.17453292f;
            pvars->f174 = 0.0f;
            func_003C5060((u8 *)pvars->target, (float *)&pvars->velocity, (float *)&pvars->velocity, 0);
            pvars->velocity.y = 0.0f;
            func_0038D000(&pvars->velocity, &pvars->velocity, pvars->target->mtx);
            pvars->f140 = 0.0f;
            pvars->f144 = 0.0f;
        }
        pvars->move_target = pvars->target->pos;
        func_L19_003336E0(moby);
        if (func_0038CF38(&moby->pos, &pvars->target->pos) < 0.1f) {
            func_003C2880(moby);
            return;
        }
        break;
    case 8: {
        M_00331380 *t;
        if (func_L01_004561B8(moby)) {
            if (moby->b43 != 3) {
                func_003C3A10((u8 *)moby, 3, func_00382468(moby->cls->a54->b10), 8);
            }
        }
        t = pvars->target;
        if (t == 0 || t->state == 0xFE || t->state == 0xFD || (D_L19_001DF240 & 7) == (((s32)moby >> 8) & 7)) {
            pvars->target = (M_00331380 *)func_L19_00333DC0((u8 *)moby);
            if (pvars->target == 0) {
                func_L01_004450F0((u8 *)moby, 0xA, -1);
                break;
            }
        }
        pvars->move_target = pvars->target->pos;
        func_L19_003336E0(moby);
        if ((D_L19_001DF240 & 3) == (((s32)moby >> 8) & 3)) {
            vu0_v4 a;
            vu0_v4 b;
            a = moby->pos;
            a.z = a.z + 0.2f;
            func_0038CE20(&b, moby->mtx, 0.4f);
            vec_add_ab(&b, &b, &moby->pos);
            b.z = b.z + 0.2f;
            if (func_003D3CB0(&a, &b, 0, moby, 0) && D_L19_001E8E58_00332360[0] == (s32)pvars->target) {
                func_L01_004450F0((u8 *)moby, 9, -1);
            }
        }
        break;
    }
    case 9:
        if (func_L01_004561B8(moby)) {
            if (moby->b43 != 4) {
                func_003C3A10((u8 *)moby, 4, 0, 8);
            }
        } else if (func_L01_0044E1B8(moby, 14.0f)) {
            func_L01_004468C8((u8 *)moby, 1, 0.4f, 0x10000, 4.0f, 1.0f, 0, 1, 0);
        } else if (moby->b60 & 2) {
            pvars->target = (M_00331380 *)func_L19_00333DC0((u8 *)moby);
            if (pvars->target != 0) {
                func_L01_004450F0((u8 *)moby, 8, -1);
            } else {
                func_L01_004450F0((u8 *)moby, 0xA, -1);
            }
        } else {
            func_L01_0045A9F0(moby);
        }
        break;
    case 10:
        if (func_L01_004561B8(moby)) {
            if (moby->b43 != 0) {
                func_003C3A10((u8 *)moby, 0, func_00382468(moby->cls->a48->b10), 0xC);
            }
        }
        if ((D_L19_001DF240 & 7) == (((s32)moby >> 8) & 7)) {
            pvars->target = (M_00331380 *)func_L19_00333DC0((u8 *)moby);
        }
        func_L19_00333C60((u8 *)moby);
        if (pvars->target != 0) {
            func_L01_004450F0((u8 *)moby, 8, -1);
        } else if (moby->state_timer >= 0xFB) {
            func_L01_004450F0((u8 *)moby, 4, 1);
        }
        break;
    case 13: {
        {
            vu0_v4 a;
            vu0_v4 b;
            f32 d;
            if (func_L01_004561B8(moby)) {
                if (moby->b43 != 2) {
                    func_003C3A10((u8 *)moby, 2, func_00382468(moby->cls->a50->b10), 8);
                }
            }
            func_L19_0030D928((u8 *)pvars->target, &a, &b);
            d = func_L01_0040E570((u8 *)&moby->pos, (u8 *)&a);
            if (d < func_L01_0040E570((u8 *)&moby->pos, (u8 *)&b)) {
                pvars->move_target = a;
            } else {
                pvars->move_target = b;
            }
            func_L19_003336E0(moby);
            if (pvars->w1D4 & 0x80) {
                func_L01_004450F0((u8 *)moby, 0xE, -1);
            }
        }
        break;
    }
    case 14:
        if (func_L01_004561B8(moby)) {
            if (moby->b43 != 4) {
                func_003C3A10((u8 *)moby, 4, 0, 8);
            }
            moby->w98 = 0;
            vec_sub_ab(&pvars->move_target, &pvars->move_target, &pvars->target->pos);
            func_003C5060((u8 *)pvars->target, (float *)&pvars->move_target, (float *)&pvars->move_target, 0);
            pvars->move_target.y = 0.0f;
            if (pvars->move_target.x < pvars->move_target.y) {
                pvars->move_target.x = -3.8f;
            } else {
                pvars->move_target.x = 3.8f;
            }
            func_0038D000(&pvars->move_target, &pvars->move_target, pvars->target->mtx);
            vec_add_ab(&pvars->move_target, &pvars->move_target, &pvars->target->pos);
        }
        {
            M_00331380 *t = pvars->target;
            func_L01_0045BD10(moby, func_0038D160(t->pos.x - moby->pos.x, t->pos.y - moby->pos.y));
        }
        if (func_L01_004395E0(moby) > 11.0f) {
            func_L06_0042B660(0.16000001f, (u8 *)&moby->pos, (u8 *)&pvars->move_target);
        }
        if (moby->b60 & 2) {
            func_L01_004450F0((u8 *)moby, 0xF, -1);
            if (moby->b43 != 5) {
                func_003C3A10((u8 *)moby, 5, 0, 5);
            }
            func_L01_00456230(pvars->target, 1);
        }
        break;
    case 15:
        if (func_L01_004561B8(moby)) {
            pvars->w1C8 = 0;
        }
        if (func_L01_0040E570(D_1A4C60, (u8 *)&pvars->target->pos) > 144.0f) {
            if (!func_L19_00335130((u8 *)moby) && !func_L19_0030D8F8((u8 *)pvars->target, D_1A4C60)) {
                func_L19_00335330((u8 *)moby);
            }
        }
        break;
    case 16: {
        {
            vu0_v4 d;
            vec_sub_ba(&d, &pvars->move_target, &moby->pos);
            func_003C4BB0(&d, 0.50000006f);
            vec_add_ab(&moby->pos, &moby->pos, &d);
            if (moby->b42 == moby->b43) {
                moby->pos = pvars->move_target;
                func_L01_004450F0((u8 *)moby, 6, 1);
            }
        }
        break;
    }
    case 17:
        if (func_L01_004561B8(moby)) {
            if (moby->b43 != 2) {
                func_003C3A10((u8 *)moby, 2, func_00382468(moby->cls->a50->b10), 8);
            }
        }
        func_L19_00349A18(pvars->target, &moby->pos, &pvars->move_target);
        func_L19_003336E0(moby);
        if (pvars->w1D4 & 0x80) {
            func_L01_004450F0((u8 *)moby, 0x12, -1);
            func_L01_00456230(pvars->target, 1);
        }
        break;
    case 18:
        if (func_L01_004561B8(moby)) {
            if (moby->b43 != 4) {
                func_003C3A10((u8 *)moby, 4, 0, 8);
            }
        }
        {
            M_00331380 *t = pvars->target;
            func_L01_0045BD10(moby, func_0038D160(t->pos.x - moby->pos.x, t->pos.y - moby->pos.y));
        }
        if (moby->b42 == moby->b43) {
            if (func_L01_004395E0(moby) >= 10.0f) {
                vu0_v4 a;
                func_003C2F58(moby, 2, &a);
                func_L19_00349AF0(pvars->target, a.z - moby->pos.z);
            }
            if (moby->b60 & 2) {
                func_L01_004450F0((u8 *)moby, 6, 1);
                func_L01_00456230(pvars->target, 0);
            }
        }
        break;
    case 19:
        if (func_L01_004561B8(moby)) {
            if (moby->b43 != 2) {
                func_003C3A10((u8 *)moby, 2, func_00382468(moby->cls->a50->b10), 8);
            }
        }
        switch (pvars->target->class_id) {
        case 0xB10:
            func_L19_00335748(pvars->target, &pvars->move_target);
            break;
        case 0xF4D:
            func_L19_00335408(pvars->target, &pvars->move_target);
            break;
        }
        func_L19_003336E0(moby);
        if (pvars->w1D4 & 0x80) {
            func_L01_004450F0((u8 *)moby, 0x14, -1);
        }
        break;
    case 20:
        if (func_L01_004561B8(moby)) {
            if (moby->b43 != 5) {
                func_003C3A10((u8 *)moby, 5, 0, 8);
            }
        }
        {
            M_00331380 *t = pvars->target;
            func_L01_0045BD10(moby, func_0038D160(t->pos.x - moby->pos.x, t->pos.y - moby->pos.y));
        }
        if (moby->b60 & 2) {
            func_L01_004450F0((u8 *)moby, 6, 1);
        } else if (func_L01_0044E1B8(moby, 20.0f)) {
            func_L01_00456230(pvars->target, 1);
        }
        break;
    case 21: {
        {
            vu0_v4 a;
            vu0_v4 b;
            vu0_v4 c;
            f32 h;
            vec_add_ba(&moby->pos, &moby->pos, &pvars->velocity);
            qzero(&a);
            qzero(&b);
            switch (moby->class_id) {
            case 0x940:
                b.z = 0.8f;
                a.z = 0.8f;
                break;
            case 0x964:
                b.z = 0.3f;
                a.z = 0.3f;
                break;
            case 0x93C:
            default:
                b.z = 0.8f;
                a.z = 0.8f;
                break;
            }
            func_0038D000(&a, &a, moby->mtx);
            if (pvars->velocity.z < 0.0f) {
                pvars->velocity.z = pvars->velocity.z - pvars->f388;
                if (0.0f < moby->fF4) {
                    func_003C41A0(&moby->fF4, pvars->b38C, 0.0f, 0.010053097f, 0.010053097f, 0.50265485f);
                } else {
                    moby->fF4 = func_0038DB00(moby->fF4, 0.50265485f);
                }
                if (moby->pos.z < pvars->f3A0) {
                    f32 g = func_003C3D30(&moby->pos, 0, 0, 0.5f);
                    if (moby->pos.z <= g) {
                        moby->pos.z = g;
                        func_L01_004450F0((u8 *)moby, 4, 1);
                    }
                }
            } else {
                pvars->velocity.z = pvars->velocity.z - pvars->f384;
                moby->fF4 = func_0038DB00(moby->fF4, 0.50265485f);
            }
            func_0038D308(moby->mtx, &moby->fF0);
            func_0038D000(&b, &b, moby->mtx);
            vec_sub_ba(&c, &a, &b);
            vec_add_ab(&moby->pos, &moby->pos, &c);
        }
        break;
    }
    case 23:
        if ((D_L19_001DF240 & 0x3F) == (((s32)moby >> 8) & 0x3F) && D_L19_001DCBE0 < D_L19_001DF240) {
            vu0_v4 a;
            vu0_v4 b;
            M_00331380 *t = (M_00331380 *)func_L19_00334CF0(moby, &a, &b);
            if (t != 0) {
                moby->h34 &= 0xFFBE;
                moby->h34 |= moby->cls->h44 & 0x1000;
                moby->w98 = moby->cls->w10;
                qzero(&pvars->velocity);
                pvars->w218 = -1;
                D_L19_001DCBE0 = D_L19_001DF240 + 0x32;
                if (t->class_id == 0x1BB2) {
                    func_L01_004450F0((u8 *)moby, 1, 0);
                    func_L01_00456230(t, 0);
                    pvars->pod = t;
                    moby->pos = t->pos;
                    *(M_00331380 **)t->pv = moby;
                } else {
                    func_L01_004450F0((u8 *)moby, 4, 1);
                    func_L03_003F6A80(moby, &a, &b, 0, 0);
                }
            }
        }
        break;
    }
    func_L19_00333FC0((u8 *)moby);
    func_L01_004436F4(moby);
}
/* localdecomp:end func_L19_00331380 */

/* localdecomp:start func_L19_00332948 */
extern s32 D_L19_001DF240_00332948;
__asm__(".extern D_L19_001DF240_00332948, 4");
extern s32 D_L19_001DCBD4, D_L19_001DCBD8;
__asm__(".extern D_L19_001DCBD4, 4");
__asm__(".extern D_L19_001DCBD8, 4");
extern u8 D_L19_001E2100[];
extern u8 D_1A4C60[];
extern u16 D_L19_001DF42A_00332948[4];
__asm__(".extern D_L19_001DF42A_00332948, 16");
extern u16 D_L19_001DF430_00332948[4];
__asm__(".extern D_L19_001DF430_00332948, 16");
extern void func_L19_00333160(u8 *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(u8 *);
extern void func_L19_0044B008(u8 *);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L04_00325460(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern f32 func_0038CF38(void *, void *);
extern void func_L19_00332D38(Obj_00332360 *);

/* Per-frame checks for a Gadgebot: sets it up on its first frame, destroys it when it is hit or
   falls below its kill height, counts nearby bots by class, and then applies the hero's command. */
void func_L19_00332948(void *moby_arg) {
    u8 *moby = (u8 *)moby_arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    s32 frames_since_last;

    if (moby[0x20] == 0) {
        func_L19_00333160(moby);
    }
    if (moby[0x20] != 0x17 && (*(unsigned long *)(moby + 0x30) & 0x104100000000ul) == 0x4100000000ul && *(s32 *)(moby + 0x98) == 0) {
        u8 *def = *(u8 **)(moby + 0x24);
        u16 f = *(u16 *)(moby + 0x34) & 0xFFBE;
        *(u16 *)(moby + 0x34) = f;
        *(u16 *)(moby + 0x34) = f | (*(u16 *)(def + 0x44) & 0x1000);
        *(s32 *)(moby + 0x98) = *(s32 *)(def + 0x10);
    }
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L19_001E2100, moby + 0x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x16;
        }
    }
    if (moby[0x20] >= 2 && moby[0x95] != 4 && moby[0x20] != 1) {
        func_L19_0044B008(moby);
    }
    hit = (u8 *)func_L01_00447490(moby, 1, 0);
    if (hit == 0 && !(*(f32 *)(moby + 0x18) <= *(f32 *)(pvars + 0x3BC))) {
        goto after;
    }
    if ((*(unsigned long *)(moby + 0x30) & 0x104100000000ul) == 0x4100000000ul && *(s32 *)(moby + 0x98) == 0) {
        goto after;
    }
    if (!(*(f32 *)(moby + 0x18) <= *(f32 *)(pvars + 0x3BC))) {
        u8 *other;
        if (hit == 0 || (other = *(u8 **)(hit + 0x20)) == 0 || *(s16 *)(other + 0xAA) != 0x1A8E) {
            frames_since_last = abs_asm(D_L19_001DCBD4 - D_L19_001DF240_00332948);
            if (!(D_L19_001DCBD8 < frames_since_last)) {
                moby[0xA8] = 0xFF;
                goto after;
            }
        }
    }
    D_L19_001DCBD4 = D_L19_001DF240_00332948;
    func_L04_00325460(moby + 0x10, 0, 5, 5, 5, 10, 20, 0, 1, 0, 0, 0, 0.25f, 20.0f);
    if (*(s16 *)(moby + 0xAA) == 0x964) {
        func_L01_00451FE0(moby, 15, pvars + 0x1E0, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35,
                          1.0f, 1.0f, 0, 3);
    }
    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
    func_L01_004AA7E8(moby, 1);
    func_L01_004450F0(moby, 0x17, 0);
    moby[0xA8] = 0xFF;
after:
    if (moby[0x95] == 4) {
        D_L19_001DF42A_00332948[2]++;
    }
    if (!((*(unsigned long *)(moby + 0x30) & 0x104100000000ul) == 0x4100000000ul && *(s32 *)(moby + 0x98) == 0) && moby[0x20] != 1) {
        if (func_0038CF38(moby + 0x10, D_1A4C60) < 16.0f) {
            D_L19_001DF42A_00332948[1]++;
            switch (*(s16 *)(moby + 0xAA)) {
            case 0x940:
                D_L19_001DF42A_00332948[3]++;
                break;
            case 0x93C:
                D_L19_001DF430_00332948[1]++;
                break;
            case 0xA59:
                D_L19_001DF430_00332948[2]++;
                break;
            }
        }
    }
    func_L19_00332D38((Obj_00332360 *)moby);
}
/* localdecomp:end func_L19_00332948 */

/* localdecomp:start func_L19_00332D38 */
/* PAL port of the NTSC-U match src/us/levels/func_L19_00332360.c */


extern Hero_00332360 D_1A4BE0;
extern s32 D_L19_001E8E58_00332360[];
extern f32 func_L01_0040E570(u8 *, u8 *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00456230(void *, s32);
extern u8 *func_L19_003345D0(u8 *);
extern u8 *func_L19_003347B0(u8 *a0);
extern u8 *func_L19_00334958(u8 *arg0);
extern u8 *func_L19_00334B10(u8 *a0);
extern s32 func_L19_00335130(u8 *a0);
extern void func_L19_00335330(u8 *obj);

/* Applies the command the hero is giving (hero +0x286C) to a Gadgebot that is free to take it,
   switching its state and, for the special kinds, finding the object to work on. */
void func_L19_00332D38(Obj_00332360 *moby) {
    St_00332360 *pvars;
    s32 command;
    f32 dist_sq;
    u8 *target;
    V4_00332360 from;
    V4_00332360 to;

    command = D_1A4BE0.w286C;
    pvars = moby->p68;
    if (command == 0) {
        return;
    }
    if (moby->b20 == 0xC) {
        return;
    }
    if (moby->b95 == 7) {
        return;
    }
    if ((moby->d30 & 0x104100000000ul) == 0x4100000000ul) {
        if (moby->w98 == 0) {
            return;
        }
    }
    if (pvars->command_cooldown != 0) {
        return;
    }
    if (moby->b95 == 4 && command != 6) {
        return;
    }
    if (moby->b95 == 5 && command != 5) {
        return;
    }
    if (moby->b20 == 1) {
        if (pvars->w350 == 0) {
            return;
        }
        if (command != 1) {
            return;
        }
        dist_sq = func_L01_0040E570((u8 *)&D_1A4BE0 + 0x80, (u8 *)moby + 0x10);
        if (dist_sq < 144.0f) {
            from = *(V4_00332360 *)((u8 *)moby + 0x10);
            to = *(V4_00332360 *)((u8 *)&D_1A4BE0 + 0x80);
            from.z = from.z + 1.0f;
            to.z = to.z + 1.0f;
            if (func_003D3CB0(&from, &to, 0, moby, 0) == 0 || D_L19_001E8E58_00332360[0] == D_1A4BE0.w25C0) {
                func_L01_004450F0(moby, 4, 1);
            }
        }
        return;
    }
    switch (command) {
    case 1:
        if (moby->b95 != 1) {
            func_L01_004450F0(moby, 3, 1);
        } else if (moby->b20 != 3) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        if (moby->b95 != 2 && moby->hAA == 0x964) {
            func_L01_004450F0(moby, 10, 2);
        }
        break;
    case 2:
        if (moby->b95 != 0) {
            func_L01_004450F0(moby, 2, 0);
        }
        break;
    case 4:
        if (moby->hAA == 0x964) {
            pvars->command_cooldown = 25;
            if (moby->b95 != 3) {
                target = func_L19_003345D0((u8 *)moby);
                pvars->p358 = target;
                if (target != 0) {
                    func_L01_004450F0(moby, 11, 3);
                }
            }
        }
        break;
    case 6:
        if (moby->hAA == 0x940) {
            pvars->command_cooldown = 25;
            if (moby->b95 != 4) {
                target = func_L19_003347B0((u8 *)moby);
                pvars->p358 = target;
                if (target != 0) {
                    func_L01_004450F0(moby, 13, 4);
                }
            } else if (moby->b20 == 0xD) {
                func_L01_004450F0(moby, 4, 1);
            } else if (moby->b20 == 0xF) {
                if (func_L19_00335130((u8 *)moby) == 0) {
                    func_L19_00335330((u8 *)moby);
                }
            }
        }
        break;
    case 5:
        if (moby->hAA == 0x93C) {
            pvars->command_cooldown = 25;
            if (moby->b95 != 5) {
                target = func_L19_00334958((u8 *)moby);
                pvars->p358 = target;
                if (target != 0) {
                    func_L01_004450F0(moby, 17, 5);
                }
            } else if (moby->b20 != 0x12) {
                func_L01_00456230(pvars->p358, 0);
                pvars->p358 = 0;
                func_L01_004450F0(moby, 4, 1);
            }
        }
        break;
    case 7:
        if (moby->hAA == 0xA59) {
            pvars->command_cooldown = 25;
            if (moby->b95 != 6) {
                target = func_L19_00334B10((u8 *)moby);
                pvars->p358 = target;
                if (target != 0) {
                    func_L01_004450F0(moby, 19, 6);
                }
            } else if (moby->b20 != 0x14) {
                func_L01_00456230(pvars->p358, 0);
                pvars->p358 = 0;
                func_L01_004450F0(moby, 4, 1);
            }
        }
        break;
    case 8:
        if (moby->hAA == 0x964) {
            if (moby->b95 != 1) {
                func_L01_004450F0(moby, 4, 1);
            }
        } else {
            func_L01_004450F0(moby, 6, 1);
        }
        break;
    }
}
/* localdecomp:end func_L19_00332D38 */

/* localdecomp:start func_L19_00333160 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[2];
    u8 b38;
    u8 pad39[0x140 - 0x39];
    f32 f140;
    f32 f144;
    f32 f148;
    f32 f14C;
    f32 f150;
    u8 pad154[0x16C - 0x154];
    f32 f16C;
    f32 f170;
    f32 f174;
    u8 pad178[0x188 - 0x178];
    u8 *p188;
    u8 *p18C;
    u8 pad190[0x230 - 0x190];
    u8 a230[0x80];
    u8 a2B0[0xA0];
    s32 w350;
    u8 pad354[4];
    s32 w358[14];
    u8 pad390[0x10];
    s32 w3A0;
    f32 f3A4;
    s32 w3A8;
    u8 pad3AC[4];
    s32 w3B0;
    s32 w3B4;
    u8 pad3B8[4];
    f32 f3BC;
    vu0_v4 v3C0;
    vu0_v4 v3D0;
} S_00333160;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[4];
    u8 *p24;
    u8 pad28[0xC];
    u16 h34;
    u8 pad36[0xD];
    u8 b43;
    u8 pad44[0x24];
    S_00333160 *s;
    u8 pad6C[0x12];
    u8 b7E;
    u8 pad7F[0x2B];
    s16 hAA;
    u8 padAC[0x14];
    vu0_v4 vC0;
} A_00333160;

extern s32 D_L19_001DCBE0 __attribute__((section(".sdata")));
extern s32 D_L19_001DCBD4 __attribute__((section(".sdata")));
extern s32 D_L19_001DCBD0 __attribute__((section(".sdata")));
__asm__(".extern D_L19_001DCBE0, 4");
__asm__(".extern D_L19_001DCBD4, 4");
__asm__(".extern D_L19_001DCBD0, 4");
extern s32 func_00382468(s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L19_00333468(u8 *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C3A10(u8 *, s32, s32, s32);

/* Sets up a Gadgebot: snaps it to the ground, spawns its attached moby, sets walker values and
   per-class speed and height, clears its pvars and puts it in state 1. */
void func_L19_00333160(u8 *moby_arg) {
    A_00333160 *moby = (A_00333160 *)moby_arg;
    S_00333160 *pvars = moby->s;
    vu0_v4 v;
    f32 height;

    if (func_00382468(2)) {
        moby->h34 |= 0x8000;
    } else {
        moby->h34 &= 0x7FFF;
    }
    moby->b7E |= 1;
    D_L19_001DCBE0 = 0;
    D_L19_001DCBD4 = 0;
    moby->pos.z = func_003C3D30(&moby->pos, 0, 0, 0.5f);
    if (pvars->w350 == 0) {
        func_L19_00333468(moby_arg);
    }
    pvars->f30 = 1.0f;
    pvars->h34 = 1;
    pvars->b38 = 3;
    pvars->f174 = 0.5f;
    pvars->f140 = 0.1f;
    pvars->f144 = 0.1f;
    pvars->f148 = 0.5f;
    pvars->f14C = 0.5f;
    pvars->f150 = 1.5882496f;
    pvars->f170 = 0.5235988f;
    pvars->p188 = pvars->a230;
    pvars->p18C = pvars->a2B0;
    pvars->f16C = 0.008f;
    switch (moby->hAA) {
    case 0x93C:
        pvars->f140 = 0.42f;
        moby->pos.z += 0.089f;
        break;
    case 0x940:
        pvars->f140 = 0.39f;
        moby->pos.z += 0.089f;
        func_0038CF68(&v, &moby->vC0, -0.2f);
        vec_add_ba(&moby->pos, &v, &moby->pos);
        break;
    case 0xA59:
        pvars->f140 = 0.42f;
        moby->pos.z += 0.089f;
        break;
    default:
        pvars->f140 = 0.1f;
        moby->pos.z += 0.089f;
        break;
    }
    pvars->w358[0] = 0;
    pvars->w358[1] = 0;
    pvars->w358[2] = 0;
    pvars->w358[3] = 0;
    pvars->w358[4] = 0;
    pvars->w358[5] = 0;
    pvars->w358[6] = 0;
    pvars->w358[7] = 0;
    pvars->w358[8] = 0;
    pvars->w358[9] = 0;
    pvars->w358[10] = 0;
    pvars->w358[11] = 0;
    pvars->w358[12] = 0;
    pvars->w358[13] = 0;
    pvars->w3A0 = 0;
    height = moby->pos.z;
    pvars->f3A4 = height;
    pvars->w3A8 = -1;
    pvars->w3B0 = D_L19_001DCBD0++;
    pvars->w3B4 = 0;
    if (pvars->f3BC <= -999.0f) {
        pvars->f3BC = height - 10.0f;
    }
    qzero(&pvars->v3C0);
    qzero(&pvars->v3D0);
    func_L01_004450F0(moby_arg, 1, 0);
    if (moby->hAA == 0xA59) {
        if (moby->b43 != 6) {
            func_003C3A10(moby_arg, 6, 0, 0);
        }
    } else if (moby->b43 != 0) {
        func_003C3A10(moby_arg, 0, func_00382468(*(u8 *)(*(u8 **)(moby->p24 + 0x48) + 0x10)), 0);
    }
}
/* localdecomp:end func_L19_00333160 */

/* localdecomp:start func_L19_00333468 */
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(u8 *, u8 *);
extern u16 D_L19_001DCBDC;
__asm__(".extern D_L19_001DCBDC, 2");

/* Spawns the moby that goes with a Gadgebot, according to its class: for class 0x964 a pod that
   points back at the bot (or class 0x972), for the others class 0xD75. */
void func_L19_00333468(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (*(s16 *)(moby + 0xAA) == 0x964) {
        if (*(s32 *)(pvars + 0x3B8) != 0) {
            *(u8 **)(pvars + 0x354) = func_003C24B0(0x1BB2, 0x80);
            if (*(u8 **)(pvars + 0x354) != 0) {
                func_L01_00456160(*(u8 **)(pvars + 0x354), moby);
                *(s16 *)(*(u8 **)(pvars + 0x354) + 0x32) = 0x30;
                **(u8 ***)(*(u8 **)(pvars + 0x354) + 0x68) = moby;
            }
        } else {
            *(u8 **)(pvars + 0x354) = func_003C24B0(0x972, 0x80);
            if (*(u8 **)(pvars + 0x354) != 0) {
                func_L01_00456160(*(u8 **)(pvars + 0x354), moby);
                *(s16 *)(*(u8 **)(pvars + 0x354) + 0x32) = 0x30;
            }
        }
    } else {
        *(u8 **)(pvars + 0x354) = func_003C24B0(0xD75, 0x80);
        if (*(u8 **)(pvars + 0x354) != 0) {
            func_L01_00456160(*(u8 **)(pvars + 0x354), moby);
            *(u16 *)(*(u8 **)(pvars + 0x354) + 0x7C) = D_L19_001DCBDC;
            *(s16 *)(*(u8 **)(pvars + 0x354) + 0x32) = 0x30;
            if (*(s16 *)(moby + 0xAA) == 0x93C) {
                u8 *m = *(u8 **)(pvars + 0x354);
                *(f32 *)(m + 0x2C) = *(f32 *)(*(u8 **)(m + 0x24) + 0x24) * 1.2f;
            }
        }
    }
}
/* localdecomp:end func_L19_00333468 */

/* localdecomp:start func_L19_00333580 */
typedef int u128_t __attribute__((mode(TI)));


extern s32 func_00382380(void *, s32, s32);
extern u16 *D_L19_0021C260[];
extern u8 *D_L19_001DF71C;
extern u8 *D_L19_001DF800;
extern s32 D_L19_001DF758 __attribute__((section(".sdata")));

/* Sets where a Gadgebot should walk. Starts from the given point, then checks the redirect mobys
   of its group: if one's cuboids hold the point (and the bot), the target becomes that moby's
   waypoint when it is at about the bot's height. */
void func_L19_00333580(u8 *moby, vu0_v4 point) {
    u8 *pvars;
    u16 *entry;
    s32 group;
    s32 start;
    u8 *redirect;
    u8 *redirect_pvars;
    u8 *cuboid;

    pvars = *(u8 **)(moby + 104);
    *(vu0_v4 *)(pvars + 960) = point;
    start = *(s32 *)(pvars + 912);
    if (start < 0) {
        return;
    }
    for (entry = D_L19_0021C260[start];
         (group = *(s32 *)(pvars + 912), (group & 0xFF) != 255) && D_L19_001DF758 >= group && entry != 0 &&
         ((s16)entry[-1] >= 0 || entry == D_L19_0021C260[group]);
         entry++) {
        redirect = D_L19_001DF71C + ((*entry & 0x7FFF) << 8);
        if (redirect == 0) {
            return;
        }
        redirect_pvars = *(u8 **)(redirect + 104);
        if (func_00382380(pvars + 960, *(s32 *)redirect_pvars, 0) != 0) {
            if (*(s32 *)(redirect_pvars + 8) < 0 || func_00382380(moby + 16, *(s32 *)(redirect_pvars + 8), 0) != 0) {
                cuboid = (u8 *)((*(s32 *)(redirect_pvars + 4) << 7) + (s32)D_L19_001DF800);
                if (fabs_asm(*(f32 *)(cuboid + 56) - *(f32 *)(moby + 24)) < 2.5f) {
                    *(u128_t *)(pvars + 960) = *(u128_t *)(cuboid + 48);
                    return;
                }
            }
        }
    }
}
/* localdecomp:end func_L19_00333580 */

/* localdecomp:start func_L19_003336E0 */
extern s32 func_L19_003337D8(u8 *, s32, vu0_v4 *, vu0_v4 *, s32 *, s32, s32);
extern s32 func_L01_0045A748(void *, void *);
extern void func_L19_00334F80(u8 *a0, float a1);

/* Walks a Gadgebot one frame toward its move target, going round obstacles by way of waypoints,
   and pushes other bots out of the way when it bumps into something. */
void func_L19_003336E0(void *moby_arg) {
    u8 *moby = moby_arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u128_t target;
    u8 *bumped;
    u8 *tg;
    f32 heading;

    target = *(u128_t *)(pvars + 0x3C0);
    func_L19_003337D8(moby, *(s32 *)(pvars + 0x3AC), (vu0_v4 *)&target, (vu0_v4 *)(pvars + 0x3D0), (s32 *)(pvars + 0x3A8), *(s32 *)(pvars + 0x358), 0);
    func_L01_0045A748(moby, &target);
    if (*(u8 **)(pvars + 0x1C4) == 0) {
        return;
    }
    bumped = *(u8 **)(pvars + 0x1C8);
    if (bumped != 0 && *(s16 *)(bumped + 0xAA) == 0x97A) {
        heading = *(f32 *)(moby + 0xF8);
    } else {
        bumped = *(u8 **)(pvars + 0x1C4);
        heading = func_0038D160(*(f32 *)(bumped + 0x10) - *(f32 *)(moby + 0x10), *(f32 *)(bumped + 0x14) - *(f32 *)(moby + 0x14));
        {
            f32 turn = func_0038DB00(heading, *(f32 *)(moby + 0xF8));
            f32 side = 1.5707964f;
            if (turn < 0.0f) {
                side = -1.5707964f;
            }
            heading = func_0038DAB8(side, *(f32 *)(moby + 0xF8));
        }
    }
    func_L19_00334F80(moby, heading);
}
/* localdecomp:end func_L19_003336E0 */

/* localdecomp:start func_L19_003337D8 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x12];
    s16 count;
    u8 pad14[0xC];
    s32 *ids;
    u8 pad24[0xC];
} E_003337D8;

typedef struct {
    s32 count;
    u8 pad4[0x1C];
    E_003337D8 e[1];
} T_003337D8;

extern T_003337D8 *D_L19_001DF34C;
extern s32 D_L19_001E8E58_00332360[];
extern u8 *D_L19_001DF800;
extern f32 func_L01_0040E570(u8 *, u8 *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_00382380(void *, s32, s32);

/* Chooses the point to walk to. When the line to the target is clear (or only the allowed moby
   is in the way) it is kept; otherwise the visible waypoint of the set nearest the target is
   taken. Returns 0 when no new point can be found and the target has not moved. */
s32 func_L19_003337D8(u8 *moby, s32 set_index, vu0_v4 *target, vu0_v4 *last_target, s32 *current_node, s32 ignore_moby, s32 skip_line_check) {
    E_003337D8 *set;
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 delta;
    f32 dist_sq;
    f32 node_dist_sq;
    f32 best_dist_sq;
    s32 best;
    s32 i;
    s32 id;
    u8 *node_pos;

    if (set_index < 0 || set_index >= D_L19_001DF34C->count) {
        return 1;
    }
    set = &D_L19_001DF34C->e[set_index];
    from = *(vu0_v4 *)(moby + 0x10);
    to = *target;
    from.z = from.z + 0.4f;
    to.z = to.z + 0.4f;
    dist_sq = func_L01_0040E570((u8 *)&from, (u8 *)&to);
    vec_sub_ab(&delta, &to, &from);
    func_0038CE20(&delta, &delta, sqrt_asm(dist_sq));
    if (skip_line_check == 0) {
        if (func_003D3CB0(&from, &to, 2, moby, 0) == 0 || (D_L19_001E8E58_00332360[0] == ignore_moby && ignore_moby != 0)) {
            *current_node = -1;
            *last_target = *target;
            return 1;
        }
    }
    best = -1;
    best_dist_sq = dist_sq * 4.0f + 100.0f;
    for (i = 0; i < set->count; i++) {
        id = set->ids[i];
        node_pos = D_L19_001DF800 + (id << 7);
        if (id == *current_node) {
            continue;
        }
        if (func_00382380(&from, id, 0) != 0) {
            *current_node = set->ids[i];
            continue;
        }
        node_pos += 0x30;
        node_dist_sq = func_L01_0040E570((u8 *)&to, node_pos);
        if (best_dist_sq < node_dist_sq) {
            continue;
        }
        if (func_003D3CB0(&from, node_pos, 2, moby, 0) == 0) {
            best_dist_sq = node_dist_sq;
            best = i;
        }
    }
    if (best < 0) {
        if (func_L01_0040E570((u8 *)target, (u8 *)last_target) > 0.25f) {
            *target = *last_target;
        } else {
            return 0;
        }
    } else {
        *target = *(vu0_v4 *)((u8 *)((set->ids[best] << 7) + (s32)D_L19_001DF800) + 0x30);
    }
    return 1;
}
/* localdecomp:end func_L19_003337D8 */

/* localdecomp:start func_L19_00333A80 */
#include "vu0.h"
extern void func_0038D5B0(void *, void *);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
/* Turns a Gadgebot's head toward a point: computes yaw and pitch in the bot's own space, clamps
   and halves them, and writes them to both joint layers. */
void func_L19_00333A80(void *moby_arg, void *point) {
    u8 *moby = (u8 *)moby_arg;
    u8 *pvars;
    vu0_v4 offset;
    vu0_v4 inverse[4];
    f32 yaw;
    f32 pitch;
    if (*(s16 *)(moby + 0xAA) == 0x93C && moby[0x43] == 1) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    vec_sub_ab(&offset, point, moby + 0x10);
    func_0038D5B0(inverse, moby + 0xC0);
    func_0038D000(&offset, &offset, inverse);
    switch (*(s16 *)(moby + 0xAA)) {
    case 0x964:
        offset.z -= 0.1f;
        break;
    case 0x93C:
    case 0x940:
    case 0xA59:
        offset.z -= 0.8f;
        break;
    }
    yaw = func_0038D160(offset.x, offset.y);
    if (yaw > 1.5707964f) {
        yaw = 1.5707964f;
    } else if (yaw < -1.5707964f) {
        yaw = -1.5707964f;
    }
    yaw *= 0.5f;
    pitch = -func_0038D160(func_0038CED8(&offset), offset.z);
    if (pitch > 0.7853982f) {
        pitch = 0.7853982f;
    } else if (pitch < -0.7853982f) {
        pitch = -0.7853982f;
    }
    pitch *= 0.5f;
    *(f32 *)(pvars + 0x298) = yaw;
    *(f32 *)(pvars + 0x318) = yaw;
    *(f32 *)(pvars + 0x294) = pitch;
    *(f32 *)(pvars + 0x314) = pitch;
}
/* localdecomp:end func_L19_00333A80 */

/* localdecomp:start func_L19_00333C60 */
extern s32 func_L01_0045A9F0(void *);
extern s32 func_0038CAD0(void *);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern void func_L19_00333A80(void *, void *);
extern s32 D_001A4CC0[];

/* Idle behavior: the Gadgebot steps in place and, when on screen, every so often chooses a
   random direction to look in or a spell of watching the point at hero +0xE0. */
void func_L19_00333C60(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    func_L01_0045A9F0(moby);
    if (moby[0x31] == 0) {
        return;
    }
    if (func_0038CAD0(pvars + 0x374) != 0) {
        if (moby[0x95] == 2) {
            *(f32 *)(pvars + 0x378) = func_L01_00443A18(0.08726646f, 1.0471976f);
            *(f32 *)(pvars + 0x37C) = func_003824E0(-0.34906584f, 0.0f);
            *(s32 *)(pvars + 0x374) = func_00382498(25, 37);
            *(s32 *)(pvars + 0x380) = 0;
        } else if (func_00382468(4) == 0) {
            *(s32 *)(pvars + 0x380) = 1;
            *(s32 *)(pvars + 0x374) = func_00382498(150, 250);
        } else {
            *(f32 *)(pvars + 0x378) = func_L01_00443A18(0.08726646f, 0.34906584f);
            *(f32 *)(pvars + 0x37C) = func_003824E0(-0.2617994f, 0.08726646f);
            *(s32 *)(pvars + 0x374) = func_00382498(50, 100);
            *(s32 *)(pvars + 0x380) = 0;
        }
    }
    if (*(s32 *)(pvars + 0x380) != 0) {
        func_L19_00333A80(moby, D_001A4CC0);
    } else {
        f32 pitch = *(f32 *)(pvars + 0x37C);
        f32 yaw = *(f32 *)(pvars + 0x378);
        *(f32 *)(pvars + 0x314) = pitch;
        *(f32 *)(pvars + 0x318) = yaw;
        *(f32 *)(pvars + 0x294) = pitch;
        *(f32 *)(pvars + 0x298) = yaw;
    }
}
/* localdecomp:end func_L19_00333C60 */

/* localdecomp:start func_L19_00333DC0 */
/* modelled on func_L19_003345D0 in the same file */
extern f32 func_L01_0040E570(u8 *, u8 *);

/* Returns the nearest enemy moby (type 5) within 15 units and about the same height in the
   groups listed in the Gadgebot's pvars, or 0. */
u8 *func_L19_00333DC0(u8 *moby) {
    Grp_003345D0 *pvars = *(Grp_003345D0 **)(moby + 0x68);
    u16 *entry;
    u8 *other;
    u8 *best = 0;
    f32 best_dist_sq = 225.0f;
    f32 dist_sq;
    s32 i;

    for (i = 0; i < 8; i++) {
        for (entry = D_L19_0021C260[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= D_L19_001DF758 && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == D_L19_0021C260[pvars->ids[i]]);
             entry++) {
            other = D_L19_001DF71C + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if (other[0x20] == 0xFE)
                continue;
            if (other[0x20] == 0xFD)
                continue;
            if ((*(u16 *)(other + 0x34) & 0x1000) && (*(u8 **)(other + 0x24))[0x46] == 5 &&
                fabs_asm(*(f32 *)(moby + 0x18) - *(f32 *)(other + 0x18)) < 1.5f) {
                dist_sq = func_L01_0040E570(moby + 0x10, other + 0x10);
                if (dist_sq < best_dist_sq) {
                    best_dist_sq = dist_sq;
                    best = other;
                }
            }
        }
    }
    return best;
}
/* localdecomp:end func_L19_00333DC0 */

/* localdecomp:start func_L19_00333FC0 */
extern void func_L01_0044ABD0(void *a, void *b);
extern s32 func_0038CAD0(void *a);
extern void func_L19_003340A0(void *a);
extern void func_L01_0044E850(void *a, void *b, s32 c, f32 d, f32 e);
extern u8 D_001D5470;
__asm__(".extern D_001D5470, 16");

/* Common end-of-frame work for a Gadgebot: color pulse, state counter, glow, and the two joint
   layers. */
void func_L19_00333FC0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    func_L01_0044ABD0(moby, pvars + 0x70);
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
    }
    func_0038CAD0(pvars + 0x360);
    func_L19_003340A0(moby);
    if (D_001D5470 != 0 && moby[0x20] != 1) {
        *(f32 *)(pvars + 0x2A0) = 1.75f;
    }
    func_L01_0044E850(moby, pvars + 0x230, 1, 0.0432f, 0.43200004f);
    func_L01_0044E850(moby, pvars + 0x2B0, 0, 0.0432f, 0.43200004f);
}
/* localdecomp:end func_L19_00333FC0 */

/* localdecomp:start func_L19_003340A0 */
typedef struct { s32 a, b; } Col_003340A0;
typedef struct { u8 pad[0x78]; s32 f78; } O_003340A0;
extern f32 D_L19_001DCC28;
__asm__(".extern D_L19_001DCC28, 4");
extern f32 D_L19_001DCC2C;
__asm__(".extern D_L19_001DCC2C, 4");
extern f32 D_L19_001DCC30;
__asm__(".extern D_L19_001DCC30, 4");
extern f32 D_L19_001DCC34;
__asm__(".extern D_L19_001DCC34, 4");
extern s32 D_L19_001DCBE8[2];
__asm__(".extern D_L19_001DCBE8, 8");
extern s32 D_L19_001DCBF0[2];
__asm__(".extern D_L19_001DCBF0, 8");
extern s32 D_L19_001DCBF8[2];
__asm__(".extern D_L19_001DCBF8, 8");
extern s32 D_L19_001DCC00[2];
__asm__(".extern D_L19_001DCC00, 8");
extern s32 D_L19_001DCC10[2];
__asm__(".extern D_L19_001DCC10, 8");
extern s32 D_L19_001DCC18[2];
__asm__(".extern D_L19_001DCC18, 8");
extern s32 D_L19_001DCC20[2];
__asm__(".extern D_L19_001DCC20, 8");
extern s32 D_L19_001DF240;
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_L01_00404808(void *, void *);
extern void func_L19_003343A8(u8 *);

/* Pulses a visible Gadgebot's glow color, with colors and speed chosen by its command, and once
   a frame registers one glow draw for its whole group. */
void func_L19_003340A0(void *moby_arg) {
    u8 *moby = moby_arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    Col_003340A0 colors;
    f32 speed;
    u16 *entry;
    u8 *other;

    if (moby[0x31] == 0) {
        return;
    }
    switch (moby[0x95]) {
    case 1:
    case 7:
        colors.a = D_L19_001DCBF0[0];
        colors.b = D_L19_001DCBF0[1];
        speed = D_L19_001DCC30 * 0.017453292f * 0.020000001f;
        break;
    case 8:
        colors.a = D_L19_001DCBF8[0];
        colors.b = D_L19_001DCBF8[1];
        speed = D_L19_001DCC34 * 0.017453292f * 0.020000001f;
        break;
    case 2:
        colors.a = D_L19_001DCBF8[0];
        colors.b = D_L19_001DCBF8[1];
        speed = D_L19_001DCC2C * 0.017453292f * 0.020000001f;
        break;
    case 3:
        colors.a = D_L19_001DCC10[0];
        colors.b = D_L19_001DCC10[1];
        speed = D_L19_001DCC2C * 0.017453292f * 0.020000001f;
        break;
    case 4:
        colors.a = D_L19_001DCC20[0];
        colors.b = D_L19_001DCC20[1];
        speed = D_L19_001DCC2C * 0.017453292f * 0.020000001f;
        break;
    case 5:
        colors.a = D_L19_001DCC18[0];
        colors.b = D_L19_001DCC18[1];
        speed = D_L19_001DCC2C * 0.017453292f * 0.020000001f;
        break;
    case 6:
        colors.a = D_L19_001DCC00[0];
        colors.b = D_L19_001DCC00[1];
        speed = D_L19_001DCC2C * 0.017453292f * 0.020000001f;
        break;
    case 0:
    default:
        colors.a = D_L19_001DCBE8[0];
        colors.b = D_L19_001DCBE8[1];
        speed = D_L19_001DCC28 * 0.017453292f * 0.020000001f;
        break;
    }
    *(f32 *)(pvars + 0x35C) = func_0038DAB8(*(f32 *)(pvars + 0x35C), speed);
    ((O_003340A0 *)moby)->f78 = func_0038DBD8(colors.a, colors.b, func_0038D0B0(*(f32 *)(pvars + 0x35C)) * 0.5f + 0.5f);
    if (*(s32 *)(pvars + 0x368) != D_L19_001DF240) {
        for (entry = D_L19_0021C260[moby[0x21]];
             moby[0x21] != 0xFF && moby[0x21] <= D_L19_001DF758 && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == D_L19_0021C260[moby[0x21]]);
             entry++) {
            other = D_L19_001DF71C + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            *(s32 *)(*(u8 **)(other + 0x68) + 0x368) = D_L19_001DF240;
        }
        func_L01_00404808(func_L19_003343A8, moby);
    }
}
/* localdecomp:end func_L19_003340A0 */

/* localdecomp:start func_L19_003343A8 */
extern s32 D_L19_001DCC38[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCC38, 4");
extern s32 D_L19_001DCC50[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCC50, 4");
extern s32 D_L19_001DCC60[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCC60, 4");
extern s32 D_L19_001DCC70[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCC70, 4");
extern t1v D_L19_001DCC80[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCC80, 4");
extern t1v D_L19_001DCCB0[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCCB0, 4");
extern t1v D_L19_001DCCE0[] __attribute__((section(".sdata"))); __asm__(".extern D_L19_001DCCE0, 4");
extern t1v D_L19_002B1F50[];
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038D028(void *, void *, void *);
extern void func_003C5458(void *, s32, f32, f32);

/* Draw callback: draws the glows of every live, on-screen Gadgebot in a group at the joints and
   offsets that go with its class. */
void func_L19_003343A8(u8 *moby) {
    u16 *entry;
    u8 *bot;
    s32 *joints;
    t1v *offsets;
    s32 glow_count;
    s32 i;
    f32 size;
    u8 joint_matrix[0x40];
    t1v point;

    for (entry = D_L19_0021C260[moby[0x21]];
         moby[0x21] != 0xFF && moby[0x21] <= D_L19_001DF758 && entry != 0 &&
         ((s16)entry[-1] >= 0 || entry == D_L19_0021C260[moby[0x21]]);
         entry++) {
        bot = D_L19_001DF71C + ((*entry & 0x7FFF) << 8);
        if (bot == 0)
            return;
        if (bot[0x31] == 0)
            continue;
        if (bot[0x20] == 0xFE)
            continue;
        if (bot[0x20] == 0xFD)
            continue;
        switch (*(s16 *)(bot + 0xAA)) {
        case 0x940:
            joints = D_L19_001DCC60;
            offsets = D_L19_001DCCB0;
            glow_count = 3;
            break;
        case 0x93C:
            joints = D_L19_001DCC50;
            offsets = D_L19_001DCC80;
            glow_count = 3;
            break;
        case 0x964:
            joints = D_L19_001DCC38;
            offsets = D_L19_002B1F50;
            glow_count = 5;
            break;
        default:
            joints = D_L19_001DCC70;
            offsets = D_L19_001DCCE0;
            glow_count = 3;
            break;
        }
        for (i = 0; i < glow_count; i++) {
            func_003C2EC0(bot, joints[i], joint_matrix);
            point = offsets[i];
            size = point.w * *(f32 *)(bot + 0x2C) / *(f32 *)(*(u8 **)(bot + 0x24) + 0x24);
            point.w = 1.0f;
            func_0038D028(&point, &point, joint_matrix);
            func_003C5458(&point, *(s32 *)(bot + 0x78), size, 0.08f);
        }
    }
}
/* localdecomp:end func_L19_003343A8 */

/* localdecomp:start func_L19_003345D0 */
extern u16 *D_L19_0021C260[];
extern u8 *D_L19_001DF71C;
extern s32 D_L19_001DF758 __attribute__((section(".sdata")));
extern s32 func_L19_003556B0(u8 *);
extern f32 func_L01_0040E570(u8 *, u8 *);

/* Returns the nearest socket (class 0xEF9) within 15 units that is ready to take a Gadgebot, or
   0. */
u8 *func_L19_003345D0(u8 *moby) {
    Grp_003345D0 *pvars = *(Grp_003345D0 **)(moby + 0x68);
    u16 *entry;
    u8 *other;
    u8 *best = 0;
    f32 best_dist_sq = 225.0f;
    f32 dist_sq;
    s32 i;

    for (i = 0; i < 8; i++) {
        for (entry = D_L19_0021C260[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= D_L19_001DF758 && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == D_L19_0021C260[pvars->ids[i]]);
             entry++) {
            other = D_L19_001DF71C + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if (fabs_asm(*(f32 *)(moby + 0x18) - *(f32 *)(other + 0x18)) < 2.0f) {
                if (*(s16 *)(other + 0xAA) == 0xEF9) {
                    if (func_L19_003556B0(other)) {
                        dist_sq = func_L01_0040E570(moby + 0x10, other + 0x10);
                        if (dist_sq < best_dist_sq) {
                            best_dist_sq = dist_sq;
                            best = other;
                        }
                    }
                }
            }
        }
    }
    return best;
}
/* localdecomp:end func_L19_003345D0 */

/* localdecomp:start func_L19_003347B0 */
extern s32 func_L19_0030D8F8(u8 *, u8 *);
extern u8 D_1A4C60[];


/* Returns the first class 0x97A moby in the listed groups whose cuboid holds the Gadgebot or the
   hero, or 0. */
u8 *func_L19_003347B0(u8 *moby) {
    Obj_003347B0 *pvars = *(Obj_003347B0 **)(moby + 0x68);
    u16 *entry;
    u8 *other;
    s32 i = 0;

    while (i < 8) {
        u16 **groups = D_L19_0021C260;
        for (entry = groups[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF &&
             pvars->ids[i] <= D_L19_001DF758 && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == groups[pvars->ids[i]]);
             entry++) {
            other = D_L19_001DF71C + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if (*(s16 *)(other + 0xAA) == 0x97A) {
                if (func_L19_0030D8F8(other, moby + 0x10))
                    return other;
                if (func_L19_0030D8F8(other, D_1A4C60))
                    return other;
            }
        }
        i++;
    }
    return 0;
}
/* localdecomp:end func_L19_003347B0 */

/* localdecomp:start func_L19_00334958 */
extern s32 func_L07_003BEAB0(void *);
extern f32 func_L01_0040E570(u8 *, u8 *);
extern u16 *D_L19_0021C260[];
extern u8 *D_L19_001DF71C;
extern s32 D_L19_001DF758 __attribute__((section(".sdata")));


/* Returns the nearest class 0xE87 or 0xE88 moby in state 1 within 14 units, or 0. */
u8 *func_L19_00334958(u8 *moby) {
    GroupState_00334958 *pvars = *(GroupState_00334958 **)(moby + 0x68);
    u16 *entry;
    u8 *other;
    u8 *best = 0;
    f32 best_dist_sq = 196.0f;
    f32 dist_sq;
    s32 i;

    for (i = 0; i < 8; i++) {
        for (entry = D_L19_0021C260[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= D_L19_001DF758 && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == D_L19_0021C260[pvars->ids[i]]);
             entry++) {
            other = D_L19_001DF71C + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if (*(u16 *)(other + 0xAA) == 0xE87 || *(u16 *)(other + 0xAA) == 0xE88) {
                if (func_L07_003BEAB0(other)) {
                    dist_sq = func_L01_0040E570(moby + 0x10, other + 0x10);
                    if (dist_sq < best_dist_sq) {
                        best_dist_sq = dist_sq;
                        best = other;
                    }
                }
            }
        }
    }
    return best;
}
/* localdecomp:end func_L19_00334958 */

/* localdecomp:start func_L19_00334B10 */
extern s32 func_L07_003BCDC0(void *);
extern f32 func_L01_0040E570(u8 *, u8 *);


/* Returns the nearest class 0xB10 moby, or class 0xF4D moby in state 1, within 10 units, or 0. */
u8 *func_L19_00334B10(u8 *moby) {
    Obj_00334B10 *pvars = *(Obj_00334B10 **)(moby + 0x68);
    u16 *entry;
    u8 *other;
    u8 *best = 0;
    f32 best_dist_sq = 100.0f;
    f32 dist_sq;
    s32 class_id;
    s32 i;

    for (i = 0; i < 8; i++) {
        for (entry = D_L19_0021C260[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= D_L19_001DF758 && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == D_L19_0021C260[pvars->ids[i]]);
             entry++) {
            other = D_L19_001DF71C + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if (other[0x20] == 0xFE)
                continue;
            if (other[0x20] == 0xFD)
                continue;
            class_id = *(s16 *)(other + 0xAA);
            if (class_id == 0xB10 || class_id == 0xF4D) {
                if (class_id == 0xF4D && func_L07_003BCDC0(other) == 0)
                    continue;
                dist_sq = func_L01_0040E570(moby + 0x10, other + 0x10);
                if (dist_sq < best_dist_sq) {
                    best_dist_sq = dist_sq;
                    best = other;
                }
            }
        }
    }
    return best;
}
/* localdecomp:end func_L19_00334B10 */

/* localdecomp:start func_L19_00334CF0 */
/* log: written from the sibling loops of L19_00331380.c */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00334CF0;
typedef struct {
    u8 pad[0x330];
    s32 ids[8];
    u8 pad350[4];
    u8 *target;
} Vars_00334CF0;
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern f32 func_003C3D30(void *, s32, s32, f32);

/* Finds the nearest place to respawn a destroyed Gadgebot: its current one, a class 0x972 moby
   with a clear spot above it, or a class 0x1BB2 moby in state 3. Writes that moby's position (on
   the ground) and rotation, and returns it, or 0. */
u8 *func_L19_00334CF0(u8 *moby, V4_00334CF0 *pos_out, V4_00334CF0 *rot_out) {
    Vars_00334CF0 *pvars = *(Vars_00334CF0 **)(moby + 0x68);
    u16 *entry;
    u8 *other;
    u8 *best;
    f32 best_dist_sq;
    f32 dist_sq;
    s32 i;
    V4_00334CF0 above;

    if (pvars->target != 0) {
        best_dist_sq = func_L01_0040E548(moby + 0x10, pvars->target + 0x10);
    } else {
        best_dist_sq = 1000000.0f;
    }
    best = pvars->target;
    for (i = 0; i < 8; i++) {
        for (entry = D_L19_0021C260[pvars->ids[i]];
             (pvars->ids[i] & 0xFF) != 0xFF && pvars->ids[i] <= D_L19_001DF758 && entry != 0 &&
             ((s16)entry[-1] >= 0 || entry == D_L19_0021C260[pvars->ids[i]]);
             entry++) {
            other = D_L19_001DF71C + ((*entry & 0x7FFF) << 8);
            if (other == 0)
                break;
            if (*(s16 *)(other + 0xAA) == 0x972) {
                dist_sq = func_L01_0040E548(moby + 0x10, other + 0x10);
                if (dist_sq < best_dist_sq) {
                    above = *(V4_00334CF0 *)(other + 0x10);
                    above.z += 1.0f;
                    if (func_L01_003FB640(&above, 0, moby, 0.5f) == 0) {
                        best_dist_sq = dist_sq;
                        best = other;
                    }
                }
            } else if (*(s16 *)(other + 0xAA) == 0x1BB2 && other[0x20] == 3) {
                f32 pod_dist_sq = func_L01_0040E548(moby + 0x10, other + 0x10);
                if (pod_dist_sq < best_dist_sq) {
                    best_dist_sq = pod_dist_sq;
                    best = other;
                }
            }
        }
    }
    if (best != 0) {
        *rot_out = *(V4_00334CF0 *)(best + 0xF0);
        *pos_out = *(V4_00334CF0 *)(best + 0x10);
        pos_out->z = func_003C3D30(pos_out, 0, 0, 0.5f);
    }
    return best;
}
/* localdecomp:end func_L19_00334CF0 */

/* localdecomp:start func_L19_00334F80 */
#include "vu0.h"
extern void func_003C5060(u8 *, float *, float *, int);

/* Tells idle bots of the same group that stand just ahead of this one to step aside in the given
   heading (state 5). */
void func_L19_00334F80(u8 *moby, float heading) {
    vu0_v4 offset;
    unsigned short *entry;
    u8 *other;
    u8 *other_pvars;
    if (moby[0x21] == 0xFF)
        return;
    for (entry = D_L19_0021C260[moby[0x21]];
         moby[0x21] != 0xFF && moby[0x21] <= D_L19_001DF758 && entry != 0 &&
         ((entry != 0 && (short)entry[-1] >= 0) || entry == D_L19_0021C260[moby[0x21]]);
         entry++) {
        other = D_L19_001DF71C + ((*entry & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (other[0x20] == 1)
            continue;
        if (other[0x95] < 2) {
            vec_sub_ab(&offset, other + 0x10, moby + 0x10);
            func_003C5060(moby, &offset.x, &offset.x, 0);
            if (offset.x > 0.0f && offset.x < 1.0f && fabs_asm(offset.y) < 0.7f && fabs_asm(offset.z) < 0.5f) {
                other_pvars = *(u8 **)(other + 0x68);
                func_L01_004450F0(other, 5, 1);
                *(float *)(other_pvars + 0x364) = heading;
                *(short *)(other + 0x96) = 0;
            }
        }
    }
}
/* localdecomp:end func_L19_00334F80 */

/* localdecomp:start func_L19_00335130 */
extern s32 D_001A4F3C[];

/* Returns 1 if the hero, or any Gadgebot of the group, is standing on this bot's target moby. */
s32 func_L19_00335130(u8 *moby) {
    u8 *pvars;
    u16 *entry;
    u8 *other;

    if (D_001A4F3C[0] == *(s32 *)(*(u8 **)(moby + 0x68) + 0x358))
        return 1;
    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x21] == 0xFF)
        return 0;
    for (entry = D_L19_0021C260[moby[0x21]];
         moby[0x21] != 0xFF && moby[0x21] <= D_L19_001DF758 && entry != 0 &&
         ((entry != 0 && (s16)entry[-1] >= 0) || entry == D_L19_0021C260[moby[0x21]]);
         entry++) {
        other = D_L19_001DF71C + ((*entry & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (*(s32 *)(*(u8 **)(other + 0x68) + 0x1C8) == *(s32 *)(pvars + 0x358))
            return 1;
    }
    return 0;
}
/* localdecomp:end func_L19_00335130 */

/* localdecomp:start func_L19_00335210 */
extern f32 func_L01_0040E570(u8 *, u8 *);
extern u16 *D_L19_0021C260[];
extern u8 *D_L19_001DF71C;
extern s32 D_L19_001DF758 __attribute__((section(".sdata")));

/* Returns 1 unless another Gadgebot of the group with the same target is closer to the point
   than this one. */
int func_L19_00335210(u8 *moby, u8 *point) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 dist_sq;
    u16 *entry;
    u8 *other;

    dist_sq = func_L01_0040E570(moby + 0x10, point);
    for (entry = D_L19_0021C260[moby[0x21]];
         moby[0x21] != 0xFF && moby[0x21] <= D_L19_001DF758 && entry != 0 &&
         ((entry != 0 && (s16)entry[-1] >= 0) || entry == D_L19_0021C260[moby[0x21]]);
         entry++) {
        other = D_L19_001DF71C + ((*entry & 0x7FFF) << 8);
        if (other == 0)
            return 1;
        if (other == moby)
            continue;
        if (*(s32 *)(*(u8 **)(other + 0x68) + 0x358) == *(s32 *)(pvars + 0x358) &&
            func_L01_0040E570(other + 0x10, point) < dist_sq)
            return 0;
    }
    return 1;
}
/* localdecomp:end func_L19_00335210 */

/* localdecomp:start func_L19_00335330 */
extern void func_L19_0030D9A8(void *, void *, void *);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern void func_L01_00456230(void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern char D_001A4C60[];


/* Takes a Gadgebot off what it is riding: picks an end point beside it and, if the way there is
   clear, clears the mount's triggered flag and hops down (state 16). */
void func_L19_00335330(u8 *moby) {
    t0v exit_point;
    t1v probe;
    u8 *pvars = *(u8 **)(moby + 0x68);
    func_L19_0030D9A8(*(void **)(pvars + 0x358), D_001A4C60, &exit_point);
    probe = exit_point;
    probe.z += *(f32 *)(pvars + 0x140) + *(f32 *)(pvars + 0x144);
    if (func_L01_003FB640(&probe, 0, moby, *(f32 *)(pvars + 0x140)) == 0) {
        *(t0v *)(pvars + 0x3C0) = exit_point;
        func_L01_00456230(*(void **)(pvars + 0x358), 0);
        *(s32 *)(pvars + 0x358) = 0;
        *(s32 *)(moby + 0x98) = (*(s32 **)(moby + 0x24))[4];
        func_L01_004450F0(moby, 0x10, 4);
        if (moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 0x11);
        }
    }
}
/* localdecomp:end func_L19_00335330 */
