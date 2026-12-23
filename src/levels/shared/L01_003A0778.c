#include "common.h"

/* localdecomp:start func_L01_003A0778 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef union { u8 b[0x2A00]; s16 h[0x1500]; u16 uh[0x1500]; s32 i[0xA80]; u32 u[0xA80]; f32 f[0xA80]; u8 *ptr[0xA80]; u128_t q[0x2A0]; } Hero;
typedef union { u8 b[0x500]; s8 c[0x500]; s16 h[0x280]; u16 uh[0x280]; s32 i[0x140]; u32 u[0x140]; f32 f[0x140]; u8 *ptr[0x140]; u128_t q[0x50]; } Obj;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { u8 p[0x10]; s16 n10; s16 n12; s16 n14; s16 n16; u8 p18[4]; s32 *list1C; s32 *list20; u8 p24[0x0C]; } Rec30;
typedef struct { s32 count; u8 p4[0x1C]; Rec30 recs[1]; } Hdr30;
typedef struct { u8 b[0x80]; } Rec80;

extern Hero D_001A4BE0;
extern u8 D_001A4C60[];
extern u8 D_001426E0[];
extern s32 D_001D545C;
extern s32 D_L01_001D6694;
extern s32 D_L01_001D66B0;
extern Hdr30 *D_L01_001DFC4C;
extern u8 *D_L01_001E001C;
extern u8 *D_L01_001E0100;
extern s32 *D_L01_0021F6C0[];
extern u8 *D_L01_00221098[];
extern f32 D_L01_001DE250;
__asm__(".extern D_L01_001DE250, 4");
extern f32 D_L01_001DE254;
__asm__(".extern D_L01_001DE254, 4");
extern f32 D_L01_001DE258;
__asm__(".extern D_L01_001DE258, 4");
extern f32 D_L01_001DE268;
__asm__(".extern D_L01_001DE268, 4");
extern f32 D_L01_001DE26C;
__asm__(".extern D_L01_001DE26C, 4");
extern f32 D_L01_001DE270;
__asm__(".extern D_L01_001DE270, 4");
extern f32 D_L01_001DE274;
__asm__(".extern D_L01_001DE274, 4");

extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern f32 func_00382538(void);
extern Obj *func_00382348(void *);
extern s32 func_00382380(void *, s32, s32);
extern void func_00382580(void *, f32, f32);
extern s32 func_0038CAD0(void *);
extern s32 func_0038CB00(void *);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_003C3A10(Obj *, s32, s32, s32);
extern void func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L01_003A33C0(Obj *);
extern void func_L01_003A3EC8(Obj *, s32);
extern void func_L01_003A3F68(Obj *);
extern void func_L01_003A4180(Obj *);
extern s32 func_L01_003A8CF0(Obj *, void *, void *, f32);
extern s32 func_L01_003AA018(Obj *, void *, void *, s32, f32);
extern f32 func_L01_004395E0(Obj *);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_004450F0(Obj *, s32, s32);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern void func_L01_00445BE0(s32, s32);
extern s32 func_L01_00446058(Obj *, s32, s32);
extern void func_L01_004468C8(Obj *, f32, f32, f32, s32, s32, s32, s32, s32);
extern void func_L01_00448890(void *, f32, f32, f32, f32, void *, s32);
extern s32 func_L01_0044E1B8(Obj *, f32);
extern s32 func_L01_00454370(Obj *, void *);
extern s32 func_L01_004561B8(Obj *);
extern s32 func_L01_004561E0(Obj *);
extern s32 func_L01_00456250(void *);
extern s32 func_L01_00456500(void *, s32);
extern void func_L01_00458F78(Obj *, void *, s32, s32);
extern void func_L01_00459188(Obj *, void *, void *);
extern void func_L01_004591B8(Obj *, void *, void *);
extern void func_L01_0045A748(Obj *, void *);
extern void func_L01_0045A898(void *, void *, f32);
extern void func_L01_0045A9F0(Obj *);
extern s32 func_L01_0045BD10(Obj *, f32);
extern void func_L01_0045BD78(Obj *, f32, f32, f32, f32);
extern s32 func_L01_0045BDE8(Obj *, s32);
extern void func_L01_0045C150(Obj *, void *, s32, s32);
extern s32 func_L01_0045C2A0(Obj *, f32, f32, f32);
extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_004AA7E8(Obj *, s32);

/* Per-frame update of the Mecha-Tyhrranoid. It handles perception and death, changes the moby to
   class 0x18A2 on the levels that call for it, picks a new behavior state from what it sees,
   then runs that state: idling, walking to points, following paths, meleeing, firing its twin
   beams and arriving after a launch. */
void func_L01_003A0778(Obj *moby) {
    V4 point, direction, target_point;
    Obj *pvars;
    s32 damage_flags;

    pvars = (Obj *)moby->ptr[0x68 / 4];
    if (func_L01_003A33C0(moby) != 0) {
        func_L01_003A3EC8(moby, 1);
        return;
    }
    if (D_001D545C == 1 && pvars->i[0x42C / 4] == 0 && pvars->i[0x3C0 / 4] != 0) {
        func_L01_00446058(moby, 0x1F02, 0x18A2);
        moby->h[0xAA / 2] = 0x18A2;
        pvars->i[0x42C / 4] = 1;
    }
    if (D_001426E0[0x7C] != 0 && pvars->i[0x42C / 4] == 0) {
        if (func_L01_00446058(moby, 0x1F03, 0x18A2) != 0) {
            moby->h[0xAA / 2] = 0x18A2;
            pvars->i[0x42C / 4] = 1;
        }
    } else if ((D_001D545C == 0xD || D_001D545C == 0x10 || D_001D545C == 0x1D || D_001D545C == 0xC || D_001D545C == 0x45)
               && pvars->i[0x42C / 4] == 0 && D_001426E0[0x7C] == 0) {
        pvars->i[0x42C / 4] = 1;
        func_L01_00446058(moby, 0x1ED9, 0x18A2);
        moby->h[0xAA / 2] = 0x18A2;
    }
    if (D_L01_001D6694 == 2) {
        if ((moby->b[0x34] ^ 1) & 1) {
            moby->i[0x98 / 4] = 0;
            moby->uh[0x34 / 2] = (moby->uh[0x34 / 2] | 0x41) & ~0x1000;
            func_L01_004AA7E8(moby, 1);
            pvars->i[0x428 / 4] = 1;
        }
        return;
    }
    if (pvars->i[0x428 / 4] != 0) {
        Obj *c = (Obj *)moby->ptr[0x24 / 4];
        moby->uh[0x34 / 2] &= 0xFFBE;
        moby->uh[0x34 / 2] |= c->uh[0x44 / 2] & 0x1000;
        moby->i[0x98 / 4] = c->i[0x10 / 4];
        pvars->i[0x428 / 4] = 0;
    }
    damage_flags = 1;
    if (pvars->b[0x5F] != 0) {
        damage_flags = 0x10001;
    }

    switch (moby->b[0x95]) {
    case 5:
        if (func_L01_00456250(D_L01_001E001C + (pvars->i[0x3AC / 4] << 8)) != 0) {
            func_L01_004450F0(moby, 2, 0);
            if (moby->b[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 0);
            }
            if (pvars->i[0x2F8 / 4] != -1) {
                func_L01_004450F0(moby, 4, -1);
                if (moby->b[0x43] != 8) {
                    func_003C3A10(moby, 8, 0, 0);
                }
            }
        }
        break;
    case 0: {
        s32 target_dead;

        if (func_L01_004561E0(moby) != 0 && pvars->h[0x2E6 / 2] == 0) {
            pvars->h[0x2E6 / 2] = (func_00382498(0, 0x1E) * 5 + 2) / 6;
        }
        target_dead = 0;
        if (pvars->i[0x3C8 / 4] != -1) {
            u8 *watched_moby = D_L01_001E001C + (pvars->i[0x3C8 / 4] << 8);
            f32 *q = (f32 *)func_00382348(watched_moby);
            if (watched_moby == 0 || watched_moby[0x20] == 0xFE) {
                target_dead = 1;
            } else if (watched_moby[0x20] == 0xFD) {
                target_dead = 1;
            } else if (q != 0 && *q <= 0.0f) {
                target_dead = 1;
            }
        }
        if (pvars->i[0x3CC / 4] != 0xFF && func_L01_00445AD0(pvars->i[0x3CC / 4], -1, 1) != 0) {
            target_dead = 0;
        }
        if ((pvars->h[0x234 / 2] == 1 || target_dead) && func_0038CB00(&pvars->h[0x2E6 / 2]) != 0) {
            if (moby->b[0x43] != 8) {
                func_003C3A10(moby, 8, 0, (func_00382498(6, 0xA) * 5 + 2) / 6);
            }
            func_L01_004450F0(moby, 7, 2);
            if (pvars->i[0x2EC / 4] != -1) {
                func_L01_004450F0(moby, 9, -1);
                if (moby->b[0x43] != 8) {
                    func_003C3A10(moby, 8, 0, 8);
                }
            } else if (pvars->i[0x3B0 / 4] != -1) {
                func_L01_004450F0(moby, 0xA, -1);
            } else if (pvars->i[0x3D0 / 4] != -1 && D_L01_001DFC4C->recs[pvars->i[0x3D0 / 4]].n12 != 0) {
                func_L01_004450F0(moby, 0xB, -1);
            }
        } else if (pvars->i[0x418 / 4] != 0) {
            if (pvars->i[0x414 / 4] != -1 && D_L01_001DFC4C->recs[pvars->i[0x414 / 4]].n12 != 0) {
                if (moby->b[0x43] != 8) {
                    func_003C3A10(moby, 8, 0, 8);
                }
                func_L01_004450F0(moby, 0xB, 3);
            }
        } else if (pvars->i[0x2E8 / 4] != 0 && func_0038CB00(&pvars->h[0x2E6 / 2]) != 0) {
            func_L01_004450F0(moby, 5, 1);
            pvars->i[0x2E8 / 4] = 0;
            if (pvars->i[0x2E0 / 4] < 0xFA) {
                pvars->i[0x2E0 / 4] = (func_00382498(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    case 1:
        if (pvars->h[0x234 / 2] == 1) {
            if (moby->b[0x43] != 8) {
                func_003C3A10(moby, 8, 0, 8);
            }
            func_L01_004450F0(moby, 7, 2);
            if (pvars->i[0x2EC / 4] != -1) {
                func_L01_004450F0(moby, 9, -1);
                if (moby->b[0x43] != 8) {
                    func_003C3A10(moby, 8, 0, 8);
                }
            } else if (pvars->i[0x3B0 / 4] != -1) {
                func_L01_004450F0(moby, 0xA, -1);
            } else if (pvars->i[0x3D0 / 4] != -1 && D_L01_001DFC4C->recs[pvars->i[0x3D0 / 4]].n12 != 0) {
                func_L01_004450F0(moby, 0xB, -1);
            }
        } else if (pvars->i[0x418 / 4] != 0) {
            if (pvars->i[0x414 / 4] != -1 && D_L01_001DFC4C->recs[pvars->i[0x414 / 4]].n12 != 0) {
                if (moby->b[0x43] != 8) {
                    func_003C3A10(moby, 8, 0, 8);
                }
                func_L01_004450F0(moby, 0xB, 3);
            }
        } else if (pvars->i[0x2E0 / 4] == 0) {
            func_L01_004450F0(moby, 2, 0);
        }
        break;
    case 2:
        if (pvars->h[0x234 / 2] != 1 && func_L01_004561E0(moby) == 0 && moby->b[0x20] != 0xE && func_00382468(0x1E) != 0) {
            if (moby->b[0x21] != 0xFF) {
                func_L01_00445BE0(moby->b[0x21], 0);
            }
            func_L01_004450F0(moby, 6, 1);
            if (moby->b[0x43] != 8) {
                func_003C3A10(moby, 8, 0, ((func_00382498(6, 0xA) * 5 + 2) / 6 * 5 + 2) / 6);
            }
            pvars->i[0x2E0 / 4] = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
        }
        if (D_001D545C == 0x1D && pvars->i[0x418 / 4] != 0) {
            if (pvars->i[0x414 / 4] != -1 && D_L01_001DFC4C->recs[pvars->i[0x414 / 4]].n12 != 0) {
                if (moby->b[0x43] != 8) {
                    func_003C3A10(moby, 8, 0, 8);
                }
                func_L01_004450F0(moby, 0xB, 3);
            }
        }
        break;
    case 3:
        if (func_L01_004561E0(moby) != 0 && pvars->i[0x3B4 / 4] == 0 && pvars->h[0x2E6 / 2] == 0) {
            if (D_001D545C == 0x1D) {
                pvars->i[0x2EC / 4] = -1;
            }
            pvars->h[0x2E6 / 2] = (func_00382498(0, 0x28) * 5 + 2) / 6;
        }
        if (pvars->h[0x234 / 2] == 1 && func_0038CB00(&pvars->h[0x2E6 / 2]) != 0
            && (D_001D545C != 0x1D || pvars->i[0x418 / 4] == 0)) {
            if (moby->b[0x43] != 8) {
                func_003C3A10(moby, 8, 0, (func_00382498(6, 0xA) * 5 + 2) / 6);
            }
            func_L01_004450F0(moby, 7, 2);
            if (pvars->i[0x2EC / 4] != -1) {
                func_L01_004450F0(moby, 9, -1);
                if (moby->b[0x43] != 8) {
                    func_003C3A10(moby, 8, 0, 8);
                }
            } else if (pvars->i[0x3B0 / 4] != -1) {
                func_L01_004450F0(moby, 0xA, -1);
            } else if (pvars->i[0x3D0 / 4] != -1 && D_L01_001DFC4C->recs[pvars->i[0x3D0 / 4]].n12 != 0) {
                func_L01_004450F0(moby, 0xB, -1);
            }
        }
        break;
    case 4: {
        s32 r = func_L01_00454370(moby, &pvars->b[0x160]);
        if (D_001D545C == 1 && moby->h[0xB2 / 2] == 0x65 && pvars->f[0x1E8 / 4] > 0.1f) {
            pvars->f[0x1E8 / 4] = 0.1f;
        }
        if (pvars->f[0x30 / 4] <= 0.0f || (r & 1)) {
            if (moby->b[0x21] != 0xFF) {
                func_L01_00445BE0(moby->b[0x21], 0);
            }
            func_L01_003A3F68(moby);
            func_003C2F58(moby, 4, &point);
            point.z += 1.0f;
            func_L01_003303B8(&point, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 0, 1.25f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L01_003A3EC8(moby, 1);
            return;
        }
        if (r & 2) {
            if (pvars->h[0x234 / 2] == 1) {
                if (pvars->i[0x3D4 / 4] != -1 && func_00382380(&moby->q[1], pvars->i[0x3D4 / 4], 0) == 0) {
                    pvars->i[0x3B0 / 4] = -1;
                }
                if (moby->b[0x43] != 8) {
                    func_003C3A10(moby, 8, 0, 8);
                }
                func_L01_004450F0(moby, 7, 2);
                if (pvars->i[0x3B0 / 4] != -1) {
                    func_L01_004450F0(moby, 0xA, -1);
                } else if (pvars->i[0x3D0 / 4] != -1 && D_L01_001DFC4C->recs[pvars->i[0x3D0 / 4]].n12 != 0) {
                    func_L01_004450F0(moby, 0xB, -1);
                }
                if (D_001D545C == 0x1A && pvars->i[0x2EC / 4] != -1) {
                    func_L01_004450F0(moby, 9, -1);
                    if (moby->b[0x43] != 8) {
                        func_003C3A10(moby, 8, 0, 8);
                    }
                }
            } else {
                func_L01_004450F0(moby, 2, 1);
                if (moby->b[0x43] != 0) {
                    func_003C3A10(moby, 0, 0, 0);
                }
                if (pvars->i[0x2F8 / 4] != -1) {
                    func_L01_004450F0(moby, 4, -1);
                    if (moby->b[0x43] != 8) {
                        func_003C3A10(moby, 8, 0, 0);
                    }
                }
                pvars->i[0x2E0 / 4] = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    case 6:
    case 7:
    case 8:
        break;
    }

    switch (moby->b[0x20]) {
    case 1:
        break;
    case 2:
        if ((moby->b[0x60] & 2) && (pvars->i[0x3A8 / 4] == 0 || pvars->i[0x2F8 / 4] != -1)) {
            func_L01_004450F0(moby, 3, -1);
            if (moby->b[0x43] != 8) {
                func_003C3A10(moby, 8, 0, 8);
            }
            if (pvars->i[0x2F8 / 4] != -1) {
                s32 *path = D_L01_0021F6C0[pvars->i[0x2F8 / 4]];
                f32 d = func_0038CF38(&moby->q[1], path + 4);
                if (func_0038CF38(&moby->q[1], path + path[0] * 4) < d) {
                    func_L01_0045C150(moby, path, 0, path[0] - 1);
                } else {
                    func_L01_0045C150(moby, path, path[0] - 1, 0);
                }
                func_L01_004450F0(moby, 4, -1);
            }
        }
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            func_L01_0045BD78(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
        }
        if (func_L01_0045BDE8(moby, pvars->i[0x2F8 / 4]) != 0) {
            if (moby->b[0x43] != 2) {
                func_003C3A10(moby, 2, 0, 0xC);
            }
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 3: {
        if (func_L01_004561B8(moby) != 0) {
            f32 a = func_00382538();
            f32 r = func_003824E0(6.0f, 9.0f);
            qzero(&pvars->b[0x390]);
            pvars->f[0x390 / 4] = func_0038D098(a) * r;
            pvars->f[0x394 / 4] = func_0038D0B0(a) * r;
            vec_add_ab(&pvars->b[0x390], &pvars->b[0x390], &pvars->b[0x380]);
            if (pvars->i[0x2FC / 4] != -1 && func_L01_00456500(&pvars->b[0x390], pvars->i[0x2FC / 4]) == 0) {
                pvars->q[0x390 / 16] = pvars->q[0x380 / 16];
            }
            pvars->i[0x3A4 / 4] = func_00382498(0x190, 0x212);
            func_L01_0045BD78(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
        }
        func_L01_0045A898(moby, &pvars->b[0x390], moby->f[0xF8 / 4]);
        func_L01_00448890(&moby->f[0xF8 / 4], func_0038D160(pvars->f[0x390 / 4] - moby->f[0x10 / 4], pvars->f[0x394 / 4] - moby->f[0x14 / 4]), 0.00418879045f, 0.00251327432f, 0.125663713f, &pvars->b[0x3A0], 0);
        if (func_0038CF38(&moby->q[1], &pvars->b[0x390]) < 0.75f) {
            f32 a = func_00382538();
            f32 r = func_003824E0(6.0f, 9.0f);
            qzero(&pvars->b[0x390]);
            pvars->f[0x390 / 4] = func_0038D098(a) * r;
            pvars->f[0x394 / 4] = func_0038D0B0(a) * r;
            vec_add_ab(&pvars->b[0x390], &pvars->b[0x390], &pvars->b[0x380]);
            if (pvars->i[0x2FC / 4] != -1 && func_L01_00456500(&pvars->b[0x390], pvars->i[0x2FC / 4]) == 0) {
                pvars->q[0x390 / 16] = pvars->q[0x380 / 16];
            }
        }
        if (func_0038CAD0(&pvars->b[0x3A4]) != 0) {
            if (moby->b[0x43] != 2) {
                func_003C3A10(moby, 2, 0, 0xC);
            }
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    }
    case 6:
        if (func_L01_004561B8(moby) != 0) {
            func_L01_0045BD78(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
        }
        func_L01_0045A748(moby, &pvars->b[0x380]);
        if (func_0038CF38(&moby->q[1], &pvars->b[0x380]) < 0.75f) {
            func_L01_004450F0(moby, 2, -1);
            if (moby->b[0x43] != 1) {
                func_003C3A10(moby, 1, 0, 8);
            }
        }
        break;
    case 9:
        if (func_L01_004561B8(moby) != 0) {
            func_L01_0045BD78(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
        }
        if (func_L01_0045BDE8(moby, pvars->i[0x2EC / 4]) != 0
            || (func_0038CF38(&moby->q[1], &pvars->b[0x220]) < 8.0f && pvars->i[0x3C4 / 4] == 0)) {
            if (D_001D545C == 0x1A) {
                pvars->i[0x2EC / 4] = -1;
            }
            func_L01_004450F0(moby, 7, -1);
            if (pvars->i[0x3B0 / 4] != -1) {
                func_L01_004450F0(moby, 0xA, -1);
            } else if (pvars->i[0x3D0 / 4] != -1 && D_L01_001DFC4C->recs[pvars->i[0x3D0 / 4]].n12 != 0) {
                func_L01_004450F0(moby, 0xB, -1);
            }
        }
        break;
    case 10: {
        u8 *t = D_L01_001E0100 + (pvars->i[0x3B0 / 4] << 7);
        if (func_L01_004561B8(moby) != 0) {
            func_L01_0045BD78(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
            *(u128_t *)&point = *(u128_t *)(t + 0x30);
            func_L01_004591B8(moby, &point, &pvars->b[0x430]);
        }
        if (func_0038CF38(&moby->q[1], t + 0x30) < 0.5f) {
            goto face;
        }
    walk:
        func_L01_00458F78(moby, &pvars->b[0x430], 0, 0);
        func_L01_0045A748(moby, &pvars->b[0x430]);
        goto count;
    }
    case 11: {
        if (func_L01_004561B8(moby) != 0) {
            s32 k1;
            s32 k2;
            func_L01_0045BD78(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
            if (moby->b[0x95] == 3) {
                *(u128_t *)&pvars->b[0x3E0] = *(u128_t *)(D_L01_001E0100 + (*D_L01_001DFC4C->recs[pvars->i[0x414 / 4]].list20 << 7) + 0x30);
                for (k1 = 0; k1 < D_L01_001DFC4C->recs[pvars->i[0x414 / 4]].n12; k1++) {
                    u8 *t = D_L01_001E0100 + (D_L01_001DFC4C->recs[pvars->i[0x414 / 4]].list20[k1] << 7);
                    f32 d = func_0038CF38(t + 0x30, &pvars->b[0x220]);
                    if ((func_0038CF38(&pvars->b[0x3E0], &pvars->b[0x220]) < d || func_0038CF38((u8 *)&moby->q[1], &pvars->b[0x3E0]) < 2.0f)
                        && func_0038CF38((u8 *)&moby->q[1], t + 0x30) > 2.0f) {
                        *(u128_t *)&pvars->b[0x3E0] = *(u128_t *)(t + 0x30);
                    }
                }
            } else {
                if (pvars->i[0x3D0 / 4] != -1) {
                    s32 o = pvars->i[0x3D0 / 4] * 0x30;
                    if (*(s16 *)((u8 *)D_L01_001DFC4C + o + 0x32) != 0) {
                    *(u128_t *)&pvars->b[0x3E0] = *(u128_t *)(D_L01_001E0100 + (**(s32 **)((u8 *)D_L01_001DFC4C + o + 0x40) << 7) + 0x30);
                    for (k2 = 0; k2 < D_L01_001DFC4C->recs[pvars->i[0x3D0 / 4]].n12; k2++) {
                        u8 *t = D_L01_001E0100 + (D_L01_001DFC4C->recs[pvars->i[0x3D0 / 4]].list20[k2] << 7);
                        f32 d = func_0038CF38(t + 0x30, &pvars->b[0x220]);
                        if ((func_0038CF38(&pvars->b[0x3E0], &pvars->b[0x220]) < d || func_0038CF38((u8 *)&moby->q[1], &pvars->b[0x3E0]) < 2.0f)
                            && func_0038CF38((u8 *)&moby->q[1], t + 0x30) > 2.0f) {
                            *(u128_t *)&pvars->b[0x3E0] = *(u128_t *)(t + 0x30);
                        }
                    }
                    }
                }
            }
            *(u128_t *)&point = pvars->q[0x3E0 / 16];
            func_L01_004591B8(moby, &point, &pvars->b[0x430]);
        }
        if (!(func_0038CF38((u8 *)&moby->q[1], &pvars->b[0x3E0]) < 1.0f)) {
            goto walk;
        }
    }
    face:
        func_L01_0045BD10(moby, func_0038D160(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4]));
        if (func_0038DBA0(moby->f[0xF8 / 4], func_0038D160(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.279252678f) {
            func_L01_004450F0(moby, 0xC, -1);
            if (moby->b[0x43] != 3) {
                func_003C3A10(moby, 3, 0, (func_00382498(0xA, 0xF) * 5 + 2) / 6);
            }
        }
        break;
    case 8: {
        f32 d;
        if (func_L01_004561B8(moby) != 0) {
            func_L01_0045BD78(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
        }
        *(u128_t *)&point = 0;
        point.x = 478.410004f;
        point.y = 888.0f;
        point.z = 117.169998f;
        point.w = 1.0f;
        if (D_001D545C == 4 && func_0038CF00(&point, &moby->q[1]) < 20.0f && func_0038CF00(&point, D_001A4C60) < 20.0f) {
            func_L01_004450F0(moby, 0xC, -1);
            if (moby->b[0x43] != 3) {
                func_003C3A10(moby, 3, 0, 0xC);
            }
            break;
        }
        func_L01_0045A748(moby, &pvars->b[0x220]);
        d = func_L01_004395E0(moby);
        if (d > 15.0f && d < 33.0f && moby->b[0x42] == 8) {
            func_L01_004468C8(moby, 0.5f, 1.0f, 1.0f, 0, damage_flags, 0, 1, 0);
        }
        if (d > 45.0f && moby->b[0x42] == 8) {
            func_L01_004468C8(moby, 0.5f, 1.0f, 1.0f, 1, damage_flags, 0, 1, 0);
        }
        if (func_0038CF38(&moby->q[1], &pvars->b[0x220]) < 10.0f
            && func_0038DBA0(moby->f[0xF8 / 4], func_0038D160(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.279252678f) {
            func_L01_004450F0(moby, 0xC, -1);
            if (moby->b[0x43] != 3) {
                func_003C3A10(moby, 3, 0, 0xC);
            }
        }
        if (pvars->i[0xF0 / 4] >= 4) {
            func_L01_004450F0(moby, 0xC, -1);
            if (moby->b[0x43] != 3) {
                func_003C3A10(moby, 3, 0, 0xC);
            }
            break;
        }
        break;
    }
    case 7: {
        f32 d;
        if (func_L01_004561B8(moby) != 0) {
            func_L01_0045BD78(moby, 0.0112000005f, 0.120000005f, 0.0201061945f, 0.50265485f);
            func_L01_00459188(moby, pvars->ptr[0x230 / 4], &pvars->b[0x430]);
        }
        *(u128_t *)&point = 0;
        point.x = 478.410004f;
        point.y = 888.0f;
        point.z = 117.169998f;
        point.w = 1.0f;
        if (D_001D545C == 4 && func_0038CF00(&point, &moby->q[1]) < 20.0f && func_0038CF00(&point, D_001A4C60) < 20.0f) {
            func_L01_004450F0(moby, 0xC, -1);
            if (moby->b[0x43] != 3) {
                func_003C3A10(moby, 3, 0, 0xC);
            }
            break;
        }
        func_L01_00458F78(moby, &pvars->b[0x430], 0, 0);
        func_L01_0045A748(moby, &pvars->b[0x430]);
        if (pvars->ptr[0x480 / 4] != pvars->ptr[0x230 / 4]) {
            func_L01_00459188(moby, pvars->ptr[0x230 / 4], &pvars->b[0x430]);
        }
        d = func_L01_004395E0(moby);
        if (d > 7.0f && d < 12.0f && moby->b[0x42] == 8) {
            func_L01_004468C8(moby, 0.5f, 1.0f, 1.0f, 0, damage_flags, 0, 1, 0);
        }
        if (d > 15.0f && moby->b[0x42] == 8) {
            func_L01_004468C8(moby, 0.5f, 1.0f, 1.0f, 1, damage_flags, 0, 1, 0);
        }
        if (func_0038CF38(&moby->q[1], &pvars->b[0x220]) < 10.0f
            && func_0038DBA0(moby->f[0xF8 / 4], func_0038D160(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.279252678f) {
            func_L01_004450F0(moby, 0xC, -1);
            if (moby->b[0x43] != 3) {
                func_003C3A10(moby, 3, 0, 8);
            }
        }
        if (pvars->i[0xF0 / 4] >= 4) {
            func_L01_004450F0(moby, 0xC, -1);
            if (moby->b[0x43] != 3) {
                func_003C3A10(moby, 3, 0, 0xC);
            }
        }
    count:
        if (pvars->f[0x120 / 4] < pvars->f[0x98 / 4] * 0.8f) {
            pvars->i[0x470 / 4]++;
        }
        break;
    }
    case 12: {
        if (func_L01_004561B8(moby) != 0) {
            s32 done;
            if (moby->b[0x21] == 0xFF) {
                done = 1;
            } else {
                done = moby->b[0xBC] == 0;
            }
            if (!done) {
                if (moby->b[0x43] != 0) {
                    func_003C3A10(moby, 0, 0, 8);
                }
                func_L01_004450F0(moby, 0xD, -1);
            } else if (moby->b[0x21] != 0xFF) {
                func_L01_00445BE0(moby->b[0x21], 1);
            }
        }
        if (moby->b[0x42] == 3) {
            moby->f[0x48 / 4] = func_003824E0(0.8f, 0.899999976f);
            if (func_L01_004395E0(moby) >= 12.0f) {
                u32 colour_1 = 0x202080;
                u32 colour_2 = 0x2040DD;
                s32 k;
                if (pvars->i[0x3C0 / 4] != 0 && D_001D545C == 1) {
                    colour_1 = 0x208020;
                    colour_2 = 0x20DD40;
                }
                func_003C2F58(moby, 2, &point);
                for (k = 0; k < 2; k++) {
                    u8 *r;
                    func_00382580(&direction, 0.100000009f, 0.140000015f);
                    if (direction.z < 0.0f) {
                        direction.z = -direction.z;
                    }
                    r = func_L01_004713C8(&point, &direction, 8, colour_1, (s32)func_L01_00443A18(2.0f, 5.0f), 0x7F, 0x7F, func_003824E0(0.8f, 1.25f) * 210000.0f,
                                          2100.0f, 0.00584000023f, 6);
                    if (r != 0) {
                        r[2] = *D_L01_00221098[0xD4 / 4];
                    }
                    r = func_L01_004713C8(&point, &direction, 8, colour_2, (s32)func_L01_00443A18(2.0f, 5.0f), 0x30, 0x30, func_003824E0(0.8f, 1.25f) * 210000.0f * 3.0f,
                                          4200.0f, 0.00584000023f, 0);
                    if (r != 0) {
                        r[2] = *D_L01_00221098[0xD4 / 4];
                    }
                }
                func_003C2F58(moby, 3, &point);
                for (k = 0; k < 2; k++) {
                    u8 *r;
                    func_00382580(&direction, 0.100000009f, 0.140000015f);
                    if (direction.z < 0.0f) {
                        direction.z = -direction.z;
                    }
                    r = func_L01_004713C8(&point, &direction, 8, colour_1, (s32)func_L01_00443A18(2.0f, 5.0f), 0x7F, 0x7F, func_003824E0(0.8f, 1.25f) * 210000.0f,
                                          2100.0f, 0.00584000023f, 6);
                    if (r != 0) {
                        r[2] = *D_L01_00221098[0xD4 / 4];
                    }
                    r = func_L01_004713C8(&point, &direction, 8, colour_2, (s32)func_L01_00443A18(2.0f, 5.0f), 0x30, 0x30, func_003824E0(0.8f, 1.25f) * 210000.0f * 3.0f,
                                          4200.0f, 0.00584000023f, 0);
                    if (r != 0) {
                        r[2] = *D_L01_00221098[0xD4 / 4];
                    }
                }
            }
        }
        if (moby->b[0x60] & 2) {
            moby->f[0x48 / 4] = 1.0f;
            func_L01_004450F0(moby, 0xE, -1);
            if (moby->b[0x43] != 4) {
                func_003C3A10(moby, 4, 0, ((func_00382498(2, 6) * 5 + 2) / 6 * 5 + 2) / 6);
            }
            pvars->ptr[0x3DC / 4] = pvars->ptr[0x230 / 4];
        }
        func_L01_0045A9F0(moby);
        break;
    }
    case 13: {
        s32 done;
        if (moby->b[0x21] == 0xFF) {
            done = 1;
        } else {
            done = moby->b[0xBC] == 0;
        }
        if (done) {
            func_L01_004450F0(moby, 0xC, -1);
            if (moby->b[0x43] != 3) {
                func_003C3A10(moby, 3, 0, 5);
            }
        }
        func_L01_0045A9F0(moby);
        break;
    }
    case 14:
        if (moby->b[0x42] == 4) {
            Obj *target = (Obj *)pvars->ptr[0x3DC / 4];
            f32 a = func_0038DB00(func_0038D160(target->f[0x10 / 4] - moby->f[0x10 / 4], target->f[0x14 / 4] - moby->f[0x14 / 4]), moby->f[0xF8 / 4]);
            u32 colour_1;
            u32 colour_2;
            if (moby->uh[0x34 / 2] & 0x8000) {
                a = -a;
            }
            pvars->f[0x368 / 4] = a;
            if (func_L01_0044E1B8(moby, 31.0f) != 0) {
                if (moby->b[0x21] != 0xFF) {
                    func_L01_00445BE0(moby->b[0x21], 0);
                }
                func_003C2F58(moby, 2, &point);
                if ((u8 *)pvars->ptr[0x3DC / 4] == D_001A4BE0.ptr[0x25C0 / 4]) {
                    vec_sub_ab(&direction, D_001A4BE0.b + 0xD0, &point);
                    if (pvars->i[0x3C0 / 4] != 0) {
                        direction.z -= 4.0f;
                    }
                } else {
                    Obj *o;
                    *(u128_t *)&target_point = ((Obj *)pvars->ptr[0x3DC / 4])->q[1];
                    o = func_00382348(pvars->ptr[0x3DC / 4]);
                    if (o != 0) {
                        target_point.z += o->f[0x10 / 4];
                    } else {
                        target_point.z += 0.5f;
                    }
                    vec_sub_ab(&direction, &target_point, &point);
                }
                if (direction.z > 1.13446403f) {
                    direction.z = 1.13446403f;
                }
                func_0038CF68(&direction, &direction, 1.00000012f);
                if (pvars->i[0x3C0 / 4] != 0) {
                    func_0038CF68(&direction, &direction, 0.3f);
                }
                func_L01_003A8CF0(moby, &point, &D_L01_001D66B0, 1.0f);
                pvars->i[0x2F0 / 4] = func_L01_003AA018(moby, &direction, &point, pvars->i[0x3C0 / 4], (f32)pvars->b[0x44]);
            }
            colour_1 = 0x202080;
            colour_2 = 0x2040DD;
            if (pvars->i[0x3C0 / 4] != 0 && D_001D545C == 1) {
                colour_1 = 0x208020;
                colour_2 = 0x20DD40;
            }
            if (func_L01_004395E0(moby) < 31.0f || moby->b[0x42] != 4) {
                s32 k;
                func_003C2F58(moby, 2, &point);
                for (k = 0; k < 2; k++) {
                    u8 *r;
                    func_00382580(&direction, 0.100000009f, 0.140000015f);
                    if (direction.z < 0.0f) {
                        direction.z = -direction.z;
                    }
                    r = func_L01_004713C8(&point, &direction, 8, colour_1, (s32)func_L01_00443A18(2.0f, 5.0f), 0x7F, 0x7F, func_003824E0(0.8f, 1.25f) * 210000.0f,
                                          2100.0f, 0.00584000023f, 6);
                    if (r != 0) {
                        r[2] = *D_L01_00221098[0xD4 / 4];
                    }
                    r = func_L01_004713C8(&point, &direction, 8, colour_2, (s32)func_L01_00443A18(2.0f, 5.0f), 0x30, 0x30, func_003824E0(0.8f, 1.25f) * 210000.0f * 3.0f,
                                          4200.0f, 0.00584000023f, 0);
                    if (r != 0) {
                        r[2] = *D_L01_00221098[0xD4 / 4];
                    }
                }
            }
            if (func_L01_0044E1B8(moby, 1.0f) != 0) {
                func_003C2F58(moby, 3, &point);
                if ((u8 *)pvars->ptr[0x3DC / 4] == D_001A4BE0.ptr[0x25C0 / 4]) {
                    vec_sub_ab(&direction, D_001A4BE0.b + 0xD0, &point);
                    if (pvars->i[0x3C0 / 4] != 0) {
                        direction.z -= 4.0f;
                    }
                } else {
                    Obj *o;
                    *(u128_t *)&target_point = ((Obj *)pvars->ptr[0x3DC / 4])->q[1];
                    o = func_00382348(pvars->ptr[0x3DC / 4]);
                    if (o != 0) {
                        target_point.z += o->f[0x10 / 4];
                    } else {
                        target_point.z += 0.5f;
                    }
                    vec_sub_ab(&direction, &target_point, &point);
                }
                func_0038CF68(&direction, &direction, 1.00000012f);
                if (pvars->i[0x3C0 / 4] != 0) {
                    func_0038CF68(&direction, &direction, 0.3f);
                }
                func_L01_003A8CF0(moby, &point, &D_L01_001D66B0, 1.0f);
                pvars->i[0x2F4 / 4] = func_L01_003AA018(moby, &direction, &point, pvars->i[0x3C0 / 4], (f32)pvars->b[0x44]);
            }
            if (moby->b[0x42] != 4) {
                s32 k;
                func_003C2F58(moby, 3, &point);
                for (k = 0; k < 2; k++) {
                    u8 *r;
                    func_00382580(&direction, 0.100000009f, 0.140000015f);
                    if (direction.z < 0.0f) {
                        direction.z = -direction.z;
                    }
                    r = func_L01_004713C8(&point, &direction, 8, 0x202080, (s32)func_L01_00443A18(2.0f, 5.0f), 0x7F, 0x7F, func_003824E0(0.8f, 1.25f) * 210000.0f,
                                          2100.0f, 0.00584000023f, 6);
                    if (r != 0) {
                        r[2] = *D_L01_00221098[0xD4 / 4];
                    }
                    r = func_L01_004713C8(&point, &direction, 8, 0x2040DD, (s32)func_L01_00443A18(2.0f, 5.0f), 0x30, 0x30, func_003824E0(0.8f, 1.25f) * 210000.0f * 3.0f,
                                          4200.0f, 0.00584000023f, 0);
                    if (r != 0) {
                        r[2] = *D_L01_00221098[0xD4 / 4];
                    }
                }
            }
            if (moby->b[0x60] & 2) {
                if (pvars->i[0x3B0 / 4] == -1 || (pvars->b[0x5F] != 0 && D_001D545C == 9)) {
                    func_L01_004450F0(moby, 8, -1);
                    if (moby->b[0x43] != 8) {
                        func_003C3A10(moby, 8, 0, 8);
                    }
                } else if (func_0038CF38(&moby->q[1], D_L01_001E0100 + (pvars->i[0x3B0 / 4] << 7) + 0x30) < 0.5f) {
                    func_L01_0045BD10(moby, func_0038D160(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4]));
                    if (func_0038DBA0(moby->f[0xF8 / 4], func_0038D160(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.279252678f) {
                        func_L01_004450F0(moby, 0xC, -1);
                        if (moby->b[0x43] != 3) {
                            func_003C3A10(moby, 3, 0, (func_00382498(0x12, 0x17) * 5 + 2) / 6);
                        }
                    }
                } else {
                    func_L01_004450F0(moby, 0xA, -1);
                    if (moby->b[0x43] != 8) {
                        func_003C3A10(moby, 8, 0, 8);
                    }
                }
                if (pvars->i[0x3D0 / 4] != -1 && D_L01_001DFC4C->recs[pvars->i[0x3D0 / 4]].n12 != 0
                    && !(pvars->b[0x5F] != 0 && D_001D545C == 9)) {
                    if (moby->b[0x43] != 8) {
                        func_003C3A10(moby, 8, 0, 8);
                    }
                    func_L01_004450F0(moby, 0xB, -1);
                }
                if (moby->b[0x95] == 3) {
                    if (moby->b[0x43] != 8) {
                        func_003C3A10(moby, 8, 0, 8);
                    }
                    func_L01_004450F0(moby, 0xB, -1);
                }
            }
        }
        func_L01_0045A9F0(moby);
        break;
    case 17: {
        Obj *q = (Obj *)moby->ptr[0x68 / 4];
        f32 s;
        if (func_L01_004561B8(moby) != 0) {
            q->f[0x1B8 / 4] = 2.0f;
            q->f[0x1BC / 4] = 2.0f;
        }
        if (q->f[0x3BC / 4] < 1.0f) {
            q->f[0x3BC / 4] += D_L01_001DE268 * 0.020000001f;
            if (q->f[0x3BC / 4] > 1.0f) {
                q->f[0x3BC / 4] = 1.0f;
            }
            moby->f[0x2C / 4] = ((Obj *)moby->ptr[0x24 / 4])->f[0x24 / 4] * q->f[0x3BC / 4];
        }
        if (moby->b[0x23] < 0x7F) {
            moby->b[0x23] += (s32)(D_L01_001DE274 * 0.020000001f * 127.0f);
            if (moby->c[0x23] < 0) {
                moby->b[0x23] = 0x7F;
            }
            if (moby->b[0x23] == 0x7F) {
                moby->uh[0x34 / 2] &= 0xF7FF;
            }
        }
        s = q->f[0x118 / 4];
        q->f[0x118 / 4] = 0.0f;
        q->f[0x120 / 4] *= (D_L01_001DE26C - 1.0f) * 1.2f + 1.0f;
        func_0038CF68(&q->b[0x110], &q->b[0x110], q->f[0x120 / 4]);
        q->f[0x118 / 4] = s;
        q->f[0x9C / 4] = 0.008f;
        if (D_L01_001DE270 * 0.020000001f < s) {
            q->f[0x9C / 4] = 0.002f;
        }
        if (q->ptr[0x3B8 / 4] != 0 && ((Obj *)q->ptr[0x3B8 / 4])->ptr[0x24 / 4] != 0) {
            ((Obj *)q->ptr[0x3B8 / 4])->i[0x98 / 4] = 0;
        }
        if (func_L01_0045C2A0(moby, D_L01_001DE250, D_L01_001DE254, D_L01_001DE258) != 0) {
            func_003A52A0(0xC, 0, moby);
            moby->f[0x48 / 4] = 1.0f;
            func_L01_0045A9F0(moby);
            q->f[0x1BC / 4] = 0.75f;
            q->f[0x1B8 / 4] = 0.2f;
            q->f[0x9C / 4] = 0.00392f;
            func_L01_004450F0(moby, 2, 0);
            if (moby->b[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 0);
            }
            if (q->i[0x2F8 / 4] != -1) {
                func_L01_004450F0(moby, 4, -1);
                if (moby->b[0x43] != 8) {
                    func_003C3A10(moby, 8, 0, 0);
                }
            }
        } else if (D_L01_001DE258 < func_L01_004395E0(moby)) {
            q->f[0x1BC / 4] = 0.75f;
            q->f[0x1B8 / 4] = 0.2f;
        }
        if (q->ptr[0x3B8 / 4] != 0) {
            Obj *c = (Obj *)((Obj *)q->ptr[0x3B8 / 4])->ptr[0x24 / 4];
            if (c != 0) {
                ((Obj *)q->ptr[0x3B8 / 4])->i[0x98 / 4] = c->i[0x10 / 4];
            }
        }
        break;
    }
    case 18:
        break;
    }
    func_L01_003A4180(moby);
}
/* localdecomp:end func_L01_003A0778 */
