#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003C4F88 */
extern u8 D_001A30B0[];
extern s32 D_L05_001D673C;
extern u8 *D_L05_001DF7CC;
extern u8 *D_L05_001DFC80;
extern u8 D_L05_001D66B0[8];
extern s32 func_L05_003C6080(u8 *);
extern void func_L05_003C66F0(u8 *);
extern void func_L05_003C67C0(u8 *);
extern void func_L05_003C69D8(u8 *);
extern void func_L05_00323AC0(u8 *, void *, void *, f32, f32);
extern void func_003C2880(u8 *);
extern s32 func_L01_004561E0(u8 *);
extern s32 func_L01_004561B8(u8 *);
extern s32 func_00382498(s32, s32);
extern s32 func_0038CB00(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_00454370(u8 *, u8 *);
extern void func_L01_00409598(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern s32 func_L01_0045BDE8(u8 *, s32);
extern void func_L01_0045BD10(u8 *, f32);
extern f32 func_0038D160(f32, f32);
extern void func_L01_0045CED0(u8 *, void *);
extern void func_L01_0045A748(u8 *, void *);
extern void func_L01_0045CF00(u8 *, void *, void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038DBA0(f32, f32);
extern void func_L01_0040EE50(void *, void *);
extern void func_0038D000(void *, void *, void *);
extern void func_L01_0043A800(u8 *, s32, void *);
extern s32 func_L01_0044E1B8(u8 *, f32);
extern void func_003C2F58(u8 *, s32, void *);
extern u8 *func_L01_0046B458(void *, s32, s32, s32, s32, void *, f32, f32, f32, s32);
/* Update for the Machine Gun Enemy. The sub-state (+0x95) is its behavior (0 idle, 1 lost the
   target, 2 engaged, 3 knocked back) and the state (+0x20) its action: it follows a path, walks
   to the target or to the point of its group farthest from it, turns to face, then fires for 200
   frames from two muzzles. */
void func_L05_003C4F88(u8 *moby) {
    u8 *pvars;
    struct { vu0_v4 v90, va0, vb0, vc0, vd0; } L;
    s32 hit_flags;
    s32 i;
    s32 sound_slot;
    u8 *sound;
    f32 d;
    f32 d1;
    f32 f20;
    f32 f21;
    pvars = *(u8 **)(moby + 0x68);
    if (func_L05_003C6080(moby)) {
        func_003C2880(moby);
        return;
    }
    /* First the behavior: decides when to engage, give up or react to being knocked back. */
    switch (moby[0x95]) {
    case 0:
        if (func_L01_004561E0(moby)) {
            *(s16 *)(pvars + 0x2F6) = (func_00382498(0, 0x1E) * 5 + 2) / 6;
        }
        if (*(s16 *)(pvars + 0x234) == 1 && func_0038CB00(pvars + 0x2F6)) {
            func_L01_004450F0(moby, 5, 2);
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, 8);
            }
            if (*(s32 *)(pvars + 0x408) != -1) {
                u8 *group = D_L05_001DF7CC + *(s32 *)(pvars + 0x408) * 0x30;
                if (*(s16 *)(group + 0x32) != 0) {
                    if (moby[0x43] != 1) {
                        func_003C3A10(moby, 1, 0, 8);
                    }
                    func_L01_004450F0(moby, 6, -1);
                }
            }
            if (*(s32 *)(pvars + 0x2FC) != -1) {
                func_L01_004450F0(moby, 4, -1);
            }
        } else if (*(s32 *)(pvars + 0x2F8) != 0 && func_0038CB00(pvars + 0x2F6)) {
            func_L01_004450F0(moby, 5, 2);
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, 8);
            }
            if (*(s32 *)(pvars + 0x408) != -1) {
                u8 *group = D_L05_001DF7CC + *(s32 *)(pvars + 0x408) * 0x30;
                if (*(s16 *)(group + 0x32) != 0) {
                    if (moby[0x43] != 1) {
                        func_003C3A10(moby, 1, 0, 8);
                    }
                    func_L01_004450F0(moby, 6, -1);
                }
            }
            if (*(s32 *)(pvars + 0x2FC) != -1) {
                func_L01_004450F0(moby, 4, -1);
            }
            *(s32 *)(pvars + 0x2F8) = 0;
            if (*(s32 *)(pvars + 0x2F0) < 0xFA) {
                *(s32 *)(pvars + 0x2F0) = (func_00382498(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (*(s16 *)(pvars + 0x234) == 1) {
            func_L01_004450F0(moby, 5, 2);
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, 8);
            }
            if (*(s32 *)(pvars + 0x408) != -1) {
                u8 *group = D_L05_001DF7CC + *(s32 *)(pvars + 0x408) * 0x30;
                if (*(s16 *)(group + 0x32) != 0) {
                    if (moby[0x43] != 1) {
                        func_003C3A10(moby, 1, 0, 8);
                    }
                    func_L01_004450F0(moby, 6, -1);
                }
            }
            if (*(s32 *)(pvars + 0x2FC) != -1) {
                func_L01_004450F0(moby, 4, -1);
            }
        } else if (*(s32 *)(pvars + 0x2F0) == 0) {
            func_L01_004450F0(moby, 1, 0);
        }
        break;
    case 2:
        if (func_L01_004561E0(moby)) {
            if (*(s32 *)(pvars + 0x424) != 0) {
                func_L01_00409598(moby, moby + 0x10, moby + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                *(s32 *)(pvars + 0x424) = 0;
            }
        }
        if (*(s16 *)(pvars + 0x234) != 1 && func_L01_004561E0(moby) == 0) {
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            func_L01_004450F0(moby, 3, 1);
            *(s32 *)(pvars + 0x2F0) = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    case 3:
        if (func_L01_004561E0(moby)) {
            *(s32 *)(pvars + 0x2FC) = -1;
        }
        hit_flags = func_L01_00454370(moby, pvars + 0x160);
        if ((hit_flags & 1) || *(f32 *)(pvars + 0x30) <= 0.0f) {
            func_L05_003C66F0(moby);
            func_0038CF68(&L.va0, moby + 0xE0, 3.0f);
            vec_add_ba(&L.v90, moby + 0x10, &L.va0);
            func_L01_003303B8(&L.v90, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 1.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 1, 0, 1,
                              0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                              0x280000FF, 0x3064FF, 0);
            func_003A52A0(5, 0, moby);
            sound_slot = *(s32 *)(pvars + 0x420);
            if (sound_slot != -1) {
                sound = D_001A30B0 + sound_slot * 0x80;
                if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                    func_003A4F28(sound_slot);
                }
            }
            *(s32 *)(pvars + 0x420) = -1;
            func_003C2880(moby);
            return;
        }
        if (hit_flags & 2) {
            if (*(s16 *)(pvars + 0x234) == 1) {
                func_L01_004450F0(moby, 5, 2);
                if (*(s32 *)(pvars + 0x408) != -1) {
                    u8 *group = D_L05_001DF7CC + *(s32 *)(pvars + 0x408) * 0x30;
                    if (*(s16 *)(group + 0x32) != 0) {
                        if (moby[0x43] != 1) {
                            func_003C3A10(moby, 1, 0, 8);
                        }
                        func_L01_004450F0(moby, 6, -1);
                    }
                }
            } else {
                func_L01_004450F0(moby, 3, 1);
                *(s32 *)(pvars + 0x2F0) = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    /* Then the action for the current state. */
    switch (moby[0x20]) {
    case 4:
        if (func_L01_004561B8(moby)) {
            s32 varying_gravity = D_L05_001D673C;
            *(s32 *)(pvars + 0xA8) |= 0x400;
            if (varying_gravity != 0) {
                *(s32 *)(pvars + 0xA8) |= 0x10;
            }
            func_L01_0045BD78(moby, *(f32 *)(pvars + 0x404) * 2.5f * 0.00040000002f, *(f32 *)(pvars + 0x404) * 0.020000001f,
                              0.010053097f, 0.25132743f);
        }
        if (func_L01_0045BDE8(moby, *(s32 *)(pvars + 0x2FC))) {
            s32 varying_gravity = D_L05_001D673C;
            *(s32 *)(pvars + 0x2FC) = -1;
            *(s32 *)(pvars + 0xA8) &= ~0x400;
            if (varying_gravity != 0) {
                *(s32 *)(pvars + 0xA8) &= ~0x10;
            }
            qzero(pvars + 0x110);
            func_L01_004450F0(moby, 5, -1);
            if (*(s32 *)(pvars + 0x408) != -1) {
                u8 *group = D_L05_001DF7CC + *(s32 *)(pvars + 0x408) * 0x30;
                if (*(s16 *)(group + 0x32) != 0) {
                    if (moby[0x43] != 1) {
                        func_003C3A10(moby, 1, 0, 8);
                    }
                    func_L01_004450F0(moby, 6, -1);
                }
            }
        } else {
            func_L01_0045BD10(moby, func_0038D160(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
        }
        break;
    case 5:
        if (*(s16 *)(pvars + 0x428) == 0) {
            if (D_L05_001D673C != 0) {
                func_L01_0045CED0(moby, pvars + 0x220);
            } else {
                func_L01_0045A748(moby, pvars + 0x220);
            }
        }
        if (func_0038CF38(moby + 0x10, pvars + 0x220) < 25.0f || *(s16 *)(pvars + 0x428) != 0) {
            func_L01_004450F0(moby, 7, -1);
            if (moby[0x43] != 3) {
                func_003C3A10(moby, 3, 0, 8);
            }
        }
        break;
    case 7:
        if (*(s16 *)(pvars + 0x428) != 0) {
            func_L05_003C69D8(moby);
        } else if (D_L05_001D673C != 0) {
            vec_sub_ab(&L.v90, pvars + 0x220, moby + 0x10);
            func_L01_0045CF00(moby, moby + 0x10, &L.v90);
        } else {
            func_L01_0045BD10(moby, func_0038D160(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
        }
        if (moby[0x60] & 2) {
            if (moby[0x43] != 4) {
                func_003C3A10(moby, 4, 0, 8);
            }
            func_L01_004450F0(moby, 8, -1);
        }
        break;
    case 6:
        if (func_L01_004561B8(moby)) {
            if (*(s32 *)(pvars + 0x408) != -1) {
                u8 *group = D_L05_001DF7CC + *(s32 *)(pvars + 0x408) * 0x30;
                if (*(s16 *)(group + 0x32) != 0) { u8 *group_again;
                    *(vu0_q *)(pvars + 0x410) =
                        *(vu0_q *)(D_L05_001DFC80 + (**(s32 **)(D_L05_001DF7CC + *(s32 *)(pvars + 0x408) * 0x30 + 0x40) << 7) + 0x30);
                    /* Picks the point of the group farthest from the target and more than 2
                       units from the moby. */
                    for (i = 0; i < *(s16 *)((group_again = D_L05_001DF7CC + *(s32 *)(pvars + 0x408) * 0x30) + 0x32); i++) {
                        u8 *cuboid = D_L05_001DFC80 +
                                (*(s32 *)(*(u8 **)(D_L05_001DF7CC + *(s32 *)(pvars + 0x408) * 0x30 + 0x40) + i * 4) << 7);
                        f20 = func_0038CF38(cuboid + 0x30, pvars + 0x220);
                        if ((func_0038CF38(pvars + 0x410, pvars + 0x220) < f20 || func_0038CF38(moby + 0x10, pvars + 0x410) < 2.0f) &&
                            2.0f < func_0038CF38(moby + 0x10, cuboid + 0x30)) {
                            *(vu0_q *)(pvars + 0x410) = *(vu0_q *)(cuboid + 0x30);
                        }
                    }
                }
            }
        }
        if (D_L05_001D673C != 0) {
            if (func_0038CF00(moby + 0x10, pvars + 0x410) < 3.0f) {
                if (D_L05_001D673C == 0) {
                    func_L01_0045BD10(moby, func_0038D160(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                        *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
                    if (!(func_0038DBA0(*(f32 *)(moby + 0xF8), func_0038D160(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                                           *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14))) < 0.27925268f)) {
                        break;
                    }
                } else {
                    vec_sub_ab(&L.v90, pvars + 0x220, moby + 0x10);
                    func_L01_0045CF00(moby, moby + 0x10, &L.v90);
                    func_L01_004450F0(moby, 7, -1);
                    if (moby[0x43] != 3) {
                        func_003C3A10(moby, 3, 0, 8);
                    }
                    break;
                }
                func_L01_004450F0(moby, 7, -1);

                if (moby[0x43] != 3) {
                    func_003C3A10(moby, 3, 0, 8);
                }
            } else if (D_L05_001D673C != 0) {
                func_L01_0045CED0(moby, pvars + 0x410);
            } else {
                func_L01_0045A748(moby, pvars + 0x410);
                func_L01_0045BD10(moby, func_0038D160(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                    *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
            }
        } else {
            if (func_0038CF38(moby + 0x10, pvars + 0x410) < 1.0f) {
                if (D_L05_001D673C != 0) {
                    vec_sub_ab(&L.v90, pvars + 0x220, moby + 0x10);
                    func_L01_0045CF00(moby, moby + 0x10, &L.v90);
                    func_L01_004450F0(moby, 7, -1);
                    if (moby[0x43] != 3) {
                        func_003C3A10(moby, 3, 0, 8);
                    }
                    break;
                } else {

                    func_L01_0045BD10(moby, func_0038D160(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                        *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
                    if (!(func_0038DBA0(*(f32 *)(moby + 0xF8), func_0038D160(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                                           *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14))) < 0.27925268f)) {
                        break;
                    }
                }
                func_L01_004450F0(moby, 7, -1);
                if (moby[0x43] != 3) {
                    func_003C3A10(moby, 3, 0, 8);
                }
            } else if (D_L05_001D673C != 0) {
                func_L01_0045CED0(moby, pvars + 0x410);
            } else {
                func_L01_0045A748(moby, pvars + 0x410);
                func_L01_0045BD10(moby, func_0038D160(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                    *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
            }
        }
        break;
    /* Aims its two arm joint layers at the target (only without varying gravity) and fires on
       alternating animation frames. */
    case 8:
        if (D_L05_001D673C == 0) {
            func_L01_0040EE50(&L.vb0, moby + 0xC0);
            vec_sub_ab(&L.v90, pvars + 0x220, moby + 0x10);
            func_0038D000(&L.v90, &L.v90, &L.vb0);
            func_L01_0043A800(moby, 0, &L.va0);
            *(f32 *)(pvars + 0x364) = -func_0038D160(func_0038CF38(&L.va0, &L.v90), L.v90.z - L.va0.z);
            func_L01_0043A800(moby, 1, &L.va0);
            *(f32 *)(pvars + 0x3E4) = -func_0038D160(func_0038CF38(&L.va0, &L.v90), L.v90.z - L.va0.z);
        }
        if (*(s16 *)(pvars + 0x428) != 0) {
            func_L05_003C69D8(moby);
        } else {
            func_L01_0045BD10(moby, func_0038D160(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
        }
        if (D_L05_001D673C != 0) {
            vec_sub_ab(&L.v90, pvars + 0x220, moby + 0x10);
            func_L01_0045CF00(moby, moby + 0x10, &L.v90);
        }
        if (*(u16 *)(moby + 0x96) >= 0xC9) {
            func_L01_004450F0(moby, 9, -1);
            if (moby[0x43] != 5) {
                func_003C3A10(moby, 5, 0, 8);
            }
        }
        if ((func_L01_0044E1B8(moby, 2.0f) || func_L01_0044E1B8(moby, 6.0f) || func_L01_0044E1B8(moby, 10.0f) ||
             func_L01_0044E1B8(moby, 14.0f) || func_L01_0044E1B8(moby, 18.0f) || func_L01_0044E1B8(moby, 22.0f) ||
             func_L01_0044E1B8(moby, 26.0f)) &&
            moby[0x42] == 4) {
            func_003C2F58(moby, 2, &L.v90);
            f21 = 1.0f;
            f20 = 0.0f;
            vec_sub_ab(&L.va0, pvars + 0x220, &L.v90);
            func_L05_00323AC0(moby, &L.v90, &L.va0, (f32)pvars[0x44], *(f32 *)(pvars + 0x40C));
            func_0038CF68(&L.vb0, &L.va0, f21);
            vec_add_ab(&L.vb0, &L.vb0, &L.v90);
            func_L01_0046B458(&L.vb0, 2, 0x7F1040FF, 0, 2, D_L05_001D66B0, 3.0f, 10.0f, f20, 0);
            func_L01_0046B458(&L.vb0, 2, 0x5F5F5F5F, 0, 2, D_L05_001D66B0, f21, 7.0f, f20, 0);
        }
        if ((func_L01_0044E1B8(moby, 4.0f) || func_L01_0044E1B8(moby, 8.0f) || func_L01_0044E1B8(moby, 12.0f) ||
             func_L01_0044E1B8(moby, 16.0f) || func_L01_0044E1B8(moby, 20.0f) || func_L01_0044E1B8(moby, 24.0f) ||
             func_L01_0044E1B8(moby, 28.0f)) &&
            moby[0x42] == 4) {
            func_003C2F58(moby, 3, &L.v90);
            f21 = 1.0f;
            f20 = 0.0f;
            vec_sub_ab(&L.va0, pvars + 0x220, &L.v90);
            func_L05_00323AC0(moby, &L.v90, &L.va0, (f32)pvars[0x44], *(f32 *)(pvars + 0x40C));
            func_0038CF68(&L.vb0, &L.va0, f21);
            vec_add_ab(&L.vb0, &L.vb0, &L.v90);
            func_L01_0046B458(&L.vb0, 2, 0x7F1040FF, 0, 2, D_L05_001D66B0, 3.0f, 10.0f, f20, 0);
            func_L01_0046B458(&L.vb0, 2, 0x5F5F5F5F, 0, 2, D_L05_001D66B0, f21, 7.0f, f20, 0);
        }
        break;
    case 9:
        if (moby[0x60] & 2) {
            *(s16 *)(pvars + 0x42A) = 0;
            func_L01_004450F0(moby, 5, -1);
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, 8);
            }
            if (*(s32 *)(pvars + 0x408) != -1) {
                u8 *group = D_L05_001DF7CC + *(s32 *)(pvars + 0x408) * 0x30;
                if (*(s16 *)(group + 0x32) != 0) {
                    if (moby[0x43] != 1) {
                        func_003C3A10(moby, 1, 0, 8);
                    }
                    func_L01_004450F0(moby, 6, -1);
                }
            }
        }
        break;
    case 1:
    case 2:
    case 3:
        break;
    }
    func_L05_003C67C0(moby);
}
/* localdecomp:end func_L05_003C4F88 */

/* localdecomp:start func_L05_003C6080 */
extern u8 D_001A30B0[];
extern s32 D_001D545C;
extern s32 func_L05_003C63A8_003C6080(void);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L05_003C66F0_003C6080(u8 *a0);
extern s32 func_L01_00452FB0_003C6080(void *, void *, s32, s32, s32);
extern void func_L05_003C6920_003C6080(void *);
extern void func_L01_00455E18_003C6080(void *, void *, void *);
extern s32 func_L01_00452860_003C6080(void *, void *, s32);
extern void func_L01_00456BD0_003C6080(void *, s32);
extern void func_L01_00456C98_003C6080(void *, s32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, f32);

/* Runs before the Machine Gun Enemy's own states: initializes it, keeps its looping sound going,
   handles hits, infection and death, and picks a target. Returns 1 when the rest of the update
   must be skipped. */
s32 func_L05_003C6080(u8 *moby) {
    u8 *pvars;
    u8 *sound;
    s32 sound_slot;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        if (func_L05_003C63A8_003C6080() != 0) {
            return 1;
        }
    }
    sound_slot = *(s32 *)(pvars + 0x420);
    if (sound_slot == -1 || (sound = D_001A30B0 + sound_slot * 0x80, *(u8 **)(sound + 0xDC) != moby) || sound[0xD0] == 0) {
        *(s32 *)(pvars + 0x420) = func_003A52A0(3, 4, moby);
    }
    if (pvars[0x3E] == 2) {
        func_L05_003C66F0_003C6080(moby);
        return 1;
    }
    if (moby[0xBC] != 0) {
        moby[0xBC] = moby[0xBC] - 1;
    }
    if (moby[0x20] == 4 && D_001D545C == 0xB) {
        if (func_L01_00452FB0_003C6080(moby, pvars + 0x160, 0, 0, 1) != 0) {
            if (moby[0xBC] == 0) {
                func_003A52A0(4, 0, moby);
                moby[0xBC] = 0x19;
            }
            *(s16 *)(pvars + 0x42A) = 1;
            func_L05_003C6920_003C6080(moby);
        }
    } else {
        if (func_L01_00452FB0_003C6080(moby, pvars + 0x160, 0, 0, 0) != 0) {
            if (moby[0xBC] == 0) {
                func_003A52A0(4, 0, moby);
                moby[0xBC] = 0x19;
            }
            *(s16 *)(pvars + 0x42A) = 1;
            func_L05_003C6920_003C6080(moby);
        }
    }
    func_L01_00455E18_003C6080(moby, pvars + 0x240, pvars + 0x30);
    func_L01_00452860_003C6080(moby, pvars + 0x30, 0);
    if (pvars[0x5E] != 0) {
        func_L05_003C66F0_003C6080(moby);
        return 1;
    }
    if (pvars[0x5F] != 0) {
        func_L01_00456BD0_003C6080(moby, 5);
        if (moby[0x95] == 0) {
            func_L01_00456C98_003C6080(moby, *(s32 *)(pvars + 0x2E0), *(f32 *)(pvars + 0x2E4), 10.0f, 0, 0, 0, 0, 3, 0, 0, 0, 1.0f);
        } else {
            func_L01_00456C98_003C6080(moby, *(s32 *)(pvars + 0x2E8), *(f32 *)(pvars + 0x2EC), 10.0f, 0, 0, 0, 0, 3, 0, 0, 0, 1.0f);
        }
    } else {
        func_L01_00456BD0_003C6080(moby, 3);
        if (*(s16 *)(pvars + 0x42A) != 0) {
            func_L01_00456C98_003C6080(moby, -1, 256.0f, 256.0f, 0, 0, 0, 0, 1, 0, 0, 0, 1.0f);
        } else if (moby[0x95] == 0) {
            func_L01_00456C98_003C6080(moby, *(s32 *)(pvars + 0x2E0), *(f32 *)(pvars + 0x2E4), 10.0f, 0, 0, 0, 0, 1, 0, 0, 0, 1.0f);
        } else {
            func_L01_00456C98_003C6080(moby, *(s32 *)(pvars + 0x2E8), *(f32 *)(pvars + 0x2EC), 10.0f, 0, 0, 0, 0, 1, 0, 0, 0, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L05_003C6080 */

/* localdecomp:start func_L05_003C63A8 */
struct V_3C42B0;
typedef struct {
    u8 pad0[0x68];
    struct V_3C42B0 *v68;
    u8 pad6C[0x10];
    s16 h7C;
} O_3C42B0;
typedef struct V_3C42B0 {
    u8 pad0[0x30];
    f32 health;
    s16 max_health;
    u8 pad36[0x3];
    u8 b39;
    u8 pad3A[0x4];
    u8 b3E;
    u8 b3F;
    f32 f40;
    u8 pad44[0x14];
    u8 b58;
    u8 pad59[0x1];
    u8 b5A;
    u8 pad5B[0x9];
    u8 b64;
    u8 pad65[0xB];
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    f32 f80;
    u8 pad84[0x18];
    union { f32 f; s32 i; } u9C;
    f32 fA0;
    u8 padA4[0x4];
    s32 wA8;
    u8 padAC[0xC4];
    u8 b170;
    u8 pad171[0x1F];
    f32 f190;
    f32 f194;
    u8 pad198[0x4];
    f32 f19C;
    u8 pad1A0[0x8];
    u8 b1A8;
    u8 pad1A9[0x2E];
    u8 b1D7;
    u8 b1D8;
    u8 b1D9;
    u8 b1DA;
    u8 b1DB;
    u8 pad1DC[0x244];
    s32 sound_slot;
    s32 w424;
    s16 holds_position;
} V_3C42B0;
extern s32 D_L05_001D673C;
extern s32 D_L05_001DF6C0;
extern s32 D_L05_001D67BC;
extern vu0_v4 D_L05_001EA6E0;
extern void func_003C5180(void *, void *, s32);
extern void func_L01_004515D8(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004AA7E8(void *, s32);

/* Sets up a new Machine Gun Enemy: walker settings, health (100 unless set), a few pvar defaults
   and the first state. In levels with varying gravity it also drops the moby onto the ground
   below along its up axis. Returns 0. */
s32 func_L05_003C63A8(u8 *moby) {
    V_3C42B0 *pvars = ((O_3C42B0 *)moby)->v68;
    vu0_v4 basis[4];
    vu0_v4 probe_top;
    vu0_v4 probe_bottom;
    vu0_v4 landed_basis[4];

    ((O_3C42B0 *)moby)->h7C = 0x7F;
    if (D_L05_001D673C != 0) {
        *(s16 *)(moby + 0x32) = 0xFF;
        *(u16 *)(moby + 0x34) |= 0x100;
        func_003C5180(moby + 0x10, basis, 0);
        func_L01_004515D8(moby + 0xC0, &basis[0], &basis[1]);
        func_0038CF68(&probe_top, moby + 0xE0, 0.5f);
        func_0038CF68(&probe_bottom, moby + 0xE0, -4.0f);
        vec_add_ba(&probe_top, &probe_top, moby + 0x10);
        vec_add_ba(&probe_bottom, &probe_bottom, moby + 0x10);
        if (func_003D3CB0(&probe_top, &probe_bottom, 2, moby, 0) != 0) {
            *(vu0_v4 *)(moby + 0x10) = D_L05_001EA6E0;
            func_003C5180(moby + 0x10, landed_basis, 0);
            func_L01_004515D8(moby + 0xC0, &landed_basis[0], &landed_basis[1]);
        }
        pvars->holds_position = 0;
    }
    pvars->b170 = 0xA;
    pvars->b1A8 = 3;
    pvars->b1D7 = 1;
    pvars->b1DB = 0xFF;
    pvars->b1D8 = 0;
    pvars->b1D9 = 0;
    pvars->b1DA = 0;
    pvars->f19C = 0.15f;
    pvars->f70 = 0.7f;
    pvars->f78 = pvars->f74 = pvars->f194 = pvars->f190 = 0.5f;
    pvars->f7C = 1.0f;
    pvars->f80 = 0.7853982f;
    pvars->fA0 = 0.34906584f;
    pvars->u9C.f = 0.00392f;
    if (D_L05_001D673C != 0) {
        pvars->u9C.i = 0;
    }
    pvars->wA8 |= 4;
    if (D_L05_001D673C == 0) {
        pvars->wA8 |= 0x14;
    }
    func_L01_0045BD78(moby, 0.012f, 0.20000002f, 0.010053097f, 0.25132743f);
    pvars->b58 = 0x14;
    pvars->b5A = 0xE;
    if (pvars->max_health == 0) {
        pvars->max_health = 0x64;
        pvars->health = 100.0f;
    }
    pvars->b39 = 1;
    pvars->b3E = 1;
    pvars->b3F = 0;
    pvars->b64 = 0;
    pvars->sound_slot = -1;
    pvars->f40 = 2.0f;
    func_L01_004450F0(moby, 1, 0);
    if (moby[0x43] != 0) {
        func_003C3A10(moby, 0, 0, 0);
    }
    if (pvars->w424 != 0) {
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
    }
    if (pvars->holds_position != 0) {
        pvars->wA8 |= 4;
        *(u16 *)(moby + 0x34) |= 0x100;
        pvars->f80 = 12.566371f;
        pvars->wA8 |= 1;
    }
    if (D_L05_001DF6C0 == 0) {
        D_L05_001D67BC = 0;
    }
    return 0;
}
/* localdecomp:end func_L05_003C63A8 */

/* localdecomp:start func_L05_003C66F0 */
extern void func_L01_004443E8(void *, s32, s32);
extern void func_L01_00452310(void *m, s32 a, void *b, s32 c, s32 d, f32 x0, f32 x1, f32 x2,
                              f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 f, s32 g);
extern void func_L01_00459C50(s32);
extern s32 D_001D545C;
extern s32 D_L05_001D67BC;
extern u8 D_L05_001D66B0[8];

/* Kills the Machine Gun Enemy and throws its debris. In level 0x11, kills of one kind (pvars
   +0x60 set or +0x47 equal to 0x87, probably the weapon used) are counted, and the 40th awards
   skill point 0x13. */
void func_L05_003C66F0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (D_001D545C == 0x11 && (pvars[0x60] != 0 || pvars[0x47] == 0x87)) {
        D_L05_001D67BC = D_L05_001D67BC + 1;
        if (D_L05_001D67BC >= 0x28) {
            func_L01_00459C50(0x13);
        }
    }
    func_L01_004443E8(moby, 0, 3);
    func_L01_00452310(moby, 0x3FFF, D_L05_001D66B0, 1, 0x28, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0);
}
/* localdecomp:end func_L05_003C66F0 */

/* localdecomp:start func_L05_003C67C0 */
extern s32 func_0038CAD0(void *);
extern s32 func_0038CB00(void *);
extern void func_L01_00451DF8(void *, void *, s32, s32, f32);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);
extern u8 D_L05_001E2700[];

/* Per-frame housekeeping for the Machine Gun Enemy: ticks its timers and frame counter, drives
   its joint layers, pulses its color and, when it is drawn and within 32 units of (probably) the
   camera, probes for the ground. */
void func_L05_003C67C0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 gain;
    f32 damping;
    func_0038CAD0(pvars + 0x2F0);
    func_0038CB00(pvars + 0x2F4);
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        (*(u16 *)(moby + 0x96))++;
    }
    func_L01_00451DF8(moby, pvars + 0x260, 4, 1, 2.5f);
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L05_001E2700, moby + 0x10) < 1024.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x1E;
        }
    }
    gain = 0.0432000011f;
    *(f32 *)(pvars + 0x42C) = func_0038DAB8(*(f32 *)(pvars + 0x42C), 0.069813177f);
    damping = 0.432000041f;
    *(s32 *)(moby + 0x78) = func_0038DBD8(0x80A0A0A0, 0x60101010, (func_0038D0B0(*(f32 *)(pvars + 0x42C)) + 1.0f) * 0.5f);
    func_L01_0044E850(moby, pvars + 0x300, 0, gain, damping);
    func_L01_0044E850(moby, pvars + 0x380, 1, gain, damping);
}
/* localdecomp:end func_L05_003C67C0 */
