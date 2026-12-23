#include "common.h"

typedef struct {
    u8 p00[0x10];
    f32 x10;
    f32 y14;
    f32 z18;
    f32 w1C;
    u8 state;
    u8 p21[0x13];
    u16 flags34;
    u8 p36[0xC];
    u8 anim;
    u8 target_anim;
    u8 p44[0x1C];
    u8 b60;
    u8 p61[7];
    void *pvars;
    u8 p6C[0x95 - 0x6C];
    u8 mode;
    u8 p96[2];
    s32 w98;
} Moby_0035E1C0;
typedef struct {
    u8 p00[0x30];
    f32 health;
    u8 p34[0x10];
    u8 b44;
    u8 p45[0x57];
    f32 f9C;
    u8 pA0[8];
    s32 fA8;
    u8 pAC[0x44];
    s32 fF0;
    u8 pF4[0x1C];
    f32 v110[4];
    u8 p120[0x40];
    f32 v160[4];
    u8 p170[0xB0];
    f32 target_pos[4];
    u8 p230[4];
    s16 s234;
    u8 p236[0x9A];
    s32 f2D0;
    s32 f2D4;
    u8 p2D8[4];
    s32 t2DC;
    s32 f2E0;
    s32 f2E4;
    s32 approach_path;
    s32 patrol_path;
    s32 f2F0;
    s32 f2F4;
    u8 p2F8[4];
    s32 shot_timer;
    f32 wander_goal[4];
    f32 wander_center[4];
    s32 watched_moby_index;
    u8 p324[4];
    s32 in_reserve;
    s32 released_by;
} Vars_0035E1C0;

/* localdecomp:start func_L14_0035E0E8 */
extern u16 *D_L14_0021CCE0[];
extern u8 *D_L14_001DF71C;
__asm__(".extern D_L14_001DF71C, 16");
extern s32 D_L14_001DF758;

/* Wakes one reserve member of the dying moby's group: the first of the same class that is
   waiting is told who died, stops waiting and is made visible. */
void func_L14_0035E0E8(u8 *moby) {
    u16 *member;
    u8 *other;
    if (moby[0x21] == 0xFF) return;
    member = D_L14_0021CCE0[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L14_001DF758 && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L14_0021CCE0[moby[0x21]])) {
        other = D_L14_001DF71C + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        member++;
        if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA)) {
            u8 *other_pvars = *(u8 **)(other + 0x68);
            if (*(s32 *)(other_pvars + 0x328) != 0) {
                *(u8 **)(other_pvars + 0x32C) = moby;
                *(s32 *)(other_pvars + 0x328) = 0;
                *(u16 *)(other + 0x34) &= 0xFFFD;
                return;
            }
        }
    }
}
/* localdecomp:end func_L14_0035E0E8 */

/* localdecomp:start func_L14_0035E1C0 */
#include "vu0.h"


__asm__(".extern D_L14_001DF71C, 16");
extern u8 *D_L14_001DF71C;
extern s32 D_L14_001DF240;
extern u8 *D_L14_0021DF80[];
extern u8 D_L14_001D66B0;

extern s32 func_L14_0035F2F8(u8*a0);
extern void func_L14_0035E0E8(u8*a0);
extern s32 func_L14_0035F928(Moby_0035E1C0 *);
extern void func_L14_0035F7B8(Moby_0035E1C0 *);
extern s32 func_0038CAD0(void *);
extern void func_003C2880(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_00454370(void *, void *);
extern void func_L02_003516A8(void *);
extern s32 func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L01_00409598(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern f32 func_003C3D30(void *, s32, void *, f32);
extern f32 *func_00382348(void *);
extern void func_L01_0045A748(void *, void *);
extern f32 func_0038D160(f32, f32);
extern s32 func_L01_0045BD10(void *, f32);
extern f32 func_0038CF38(void *, void *);
extern s32 func_L01_0045BDE8(void *, s32);
extern s32 func_L01_0044E1B8(void *, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L09_00350968(void *, f32, void *, void *, s32);
extern s32 func_L01_004561B8(void *);
extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L01_00451388(void *, void *, void *, f32);
extern void func_L01_0045C150(void *, void *, s32, s32);

/* Per-frame update of the battle drone. The mode reacts to seeing or losing a target, hits and
   release from reserve; the state then runs the behavior: idling, walking to a point or along a
   path, wandering around its spot and shooting at the target when it has a clear line. */
void func_L14_0035E1C0(Moby_0035E1C0 *moby) {
    Vars_0035E1C0 *pvars = moby->pvars;
    vu0_v4 muzzle_pos;
    vu0_v4 shot_velocity;

    if (func_L14_0035F2F8(moby)) {
        func_003C2880(moby);
        return;
    }
    switch (moby->mode) {
    case 0:
        if (pvars->s234 == 1 && func_0038CAD0(&pvars->t2DC)) {
            func_L01_004450F0(moby, 3, 2);
            if (pvars->approach_path != -1) {
                func_L01_004450F0(moby, 6, -1);
                if (pvars->f2F0 != 0 && moby->target_anim != 5) {
                    func_003C3A10(moby, 5, 0, 6);
                }
            } else {
                if (moby->target_anim != 5) {
                    func_003C3A10(moby, 5, 0, 6);
                }
                func_L01_004450F0(moby, 4, -1);
            }
            break;
        }
        if (pvars->f2E0 != 0 && func_0038CAD0(&pvars->t2DC)) {
            pvars->f2E0 = 0;
            if (pvars->f2D4 < 250) {
                pvars->f2D4 = (func_00382498(0x1E0, 600) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (pvars->s234 == 1) {
            func_L01_004450F0(moby, 3, 2);
            if (pvars->approach_path != -1) {
                func_L01_004450F0(moby, 6, -1);
                if (pvars->f2F0 != 0 && moby->target_anim != 5) {
                    func_003C3A10(moby, 5, 0, 6);
                }
            } else {
                if (moby->target_anim != 5) {
                    func_003C3A10(moby, 5, 0, 6);
                }
                func_L01_004450F0(moby, 4, -1);
            }
        }
        break;
    case 2:
        if (pvars->s234 != 1) {
            if (moby->target_anim != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            func_L01_004450F0(moby, 2, 1);
            pvars->f2D4 = (func_00382498(0x244, 600) * 5 + 2) / 6;
        }
        break;
    case 3: {
        s32 knockback_flags = func_L01_00454370(moby, pvars->v160);
        s32 path_index;
        if ((knockback_flags & 1) || pvars->health <= 0.0f) {
            func_L02_003516A8(moby);
            func_L14_0035E0E8(moby);
            func_L01_00451FE0(moby, 0x7FFF, &D_L14_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
            func_003A52A0(0xE, 0, moby);
            func_L01_003303B8(&moby->x10, 0, 3, 3, 3, 5, 3, 0, 0.85f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_003C2880(moby);
            return;
        }
        if (knockback_flags & 2) {
            if (pvars->s234 == 1) {
                if (moby->target_anim != 0) {
                    func_003C3A10(moby, 0, 0, 8);
                }
                path_index = pvars->approach_path;
                if (path_index != -1) {
                    func_L01_004450F0(moby, 6, 2);
                    if (pvars->f2F0 != 0 && moby->target_anim != 5) {
                        func_003C3A10(moby, 5, 0, 6);
                    }
                } else {
                    func_L01_004450F0(moby, 4, 2);
                    if (moby->target_anim != 5) {
                        func_003C3A10(moby, 5, 0, 8);
                    }
                    if (pvars->patrol_path != path_index) {
                        if (moby->target_anim != 5) {
                            func_003C3A10(moby, 5, 0, 8);
                        }
                        func_L01_004450F0(moby, 7, 2);
                    }
                }
            } else {
                if (moby->target_anim != 0) {
                    func_003C3A10(moby, 0, 0, 8);
                }
                func_L01_004450F0(moby, 2, 1);
                pvars->f2D4 = (func_00382498(0x244, 600) * 5 + 2) / 6;
            }
        }
        break;
    }
    case 7:
        moby->w98 = 0;
        moby->flags34 = (moby->flags34 | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
        if (pvars->released_by != 0) {
            pvars->in_reserve = 0;
            func_L01_004450F0(moby, 3, 2);
            if (pvars->approach_path != -1) {
                func_L01_004450F0(moby, 6, -1);
                if (pvars->f2F0 != 0 && moby->target_anim != 5) {
                    func_003C3A10(moby, 5, 0, 6);
                }
            } else {
                if (moby->target_anim != 5) {
                    func_003C3A10(moby, 5, 0, 6);
                }
                func_L01_004450F0(moby, 4, -1);
            }
            func_L01_00409598(moby, &moby->x10, (u8 *)moby + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
        }
        break;
    case 5:
        if (pvars->f2D0 == 2) {
            func_L01_004450F0(moby, 1, 0);
        } else {
            f32 h = func_003C3D30(&moby->x10, 0, moby, 1.0f);
            if (h > 0.0f) {
                moby->z18 = h;
            }
        }
        break;
    }

    switch (moby->state) {
    case 1:
    case 5:
    case 9:
        break;
    case 2:
        if (moby->anim == 0 && func_00382468(100) == 0) {
            if (moby->target_anim != 1) {
                func_003C3A10(moby, 1, 0, 8);
            }
        }
        if (moby->anim == 1 && (moby->b60 & 2) && moby->target_anim != 0) {
            func_003C3A10(moby, 0, 0, 8);
        }
        break;
    case 10:
        if (D_L14_001DF240 >= 3) {
            u8 *watched_moby = D_L14_001DF71C + (pvars->watched_moby_index << 8);
            f32 *health_ptr = func_00382348(watched_moby);
            if (watched_moby == 0 || watched_moby[0x20] == 0xFE || watched_moby[0x20] == 0xFD || *health_ptr <= 0.0f) {
                func_L01_004450F0(moby, 1, 0);
                func_L01_00409598(moby, &moby->x10, (u8 *)moby + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
            }
        }
        break;
    case 3:
        if (pvars->f2E4 == 2) {
            func_L01_0045A748(moby, pvars->target_pos);
        } else {
            func_L01_0045BD10(moby, func_0038D160(pvars->target_pos[0] - moby->x10, pvars->target_pos[1] - moby->y14));
        }
        if (func_0038CF38(&moby->x10, pvars->target_pos) < 10.0f) {
            if (moby->target_anim != 5) {
                func_003C3A10(moby, 5, 0, 8);
            }
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 6: {
        u8 *path = D_L14_0021DF80[pvars->approach_path];
        func_L01_0045BDE8(moby, pvars->approach_path);
        if (func_0038CF38(&moby->x10, path + (*(s32 *)path << 4)) < (f32)pvars->f2E4 * 0.5f) {
            s32 five = 5;
            func_L01_004450F0(moby, 4, -1);
            if (moby->target_anim != five) {
                func_003C3A10(moby, 5, 0, 8);
            }
            if (pvars->patrol_path != -1) {
                if (moby->target_anim != five) {
                    func_003C3A10(moby, 5, 0, 8);
                }
                func_L01_004450F0(moby, 7, -1);
            }
        }
        if (moby->anim == 5) {
            pvars->fA8 |= 0x10;
            func_L01_0045BD10(moby, func_0038D160(pvars->target_pos[0] - moby->x10, pvars->target_pos[1] - moby->y14));
            if (func_L14_0035F928(moby) && moby->target_anim != 6) {
                func_003C3A10(moby, 6, 0, 2);
            }
        }
        if (moby->anim == 6) {
            pvars->fA8 |= 0x10;
            func_L01_0045BD10(moby, func_0038D160(pvars->target_pos[0] - moby->x10, pvars->target_pos[1] - moby->y14));
            if (func_L01_0044E1B8(moby, 1.0f)) {
                func_003C2F58(moby, 0, &muzzle_pos);
                vec_sub_ab(&shot_velocity, pvars->target_pos, &muzzle_pos);
                func_0038CF68(&shot_velocity, &shot_velocity, 0.3f);
                func_L09_00350968(moby, (f32)pvars->b44, &shot_velocity, &muzzle_pos, 0);
            }
            if ((moby->b60 & 2) && moby->target_anim != 5) {
                func_003C3A10(moby, 5, 0, 2);
            }
        }
        break;
    }
    case 4:
        if (func_L01_004561B8(moby)) {
            f32 h, k;
            *(vu0_q *)pvars->wander_center = *(vu0_q *)&moby->x10;
            h = func_00382538();
            k = func_003824E0(2.0f, 2.5f);
            qzero(pvars->wander_goal);
            pvars->wander_goal[0] = func_0038D098(h) * k;
            pvars->wander_goal[1] = func_0038D0B0(h) * k;
            vec_add_ab(pvars->wander_goal, pvars->wander_center, pvars->wander_goal);
            func_L01_0045BD78(moby, 0.002f, 0.030000001f, 0.010053097f, 0.25132743f);
        }
        {
            f32 h;
            func_L01_0045BD10(moby, func_0038D160(pvars->target_pos[0] - moby->x10, pvars->target_pos[1] - moby->y14));
            h = func_003C3D30(&moby->x10, 0, 0, 0.5f);
            if (h < moby->z18) {
                func_L01_00451388(moby, pvars->v110, pvars->v110, pvars->f9C);
                if (moby->z18 < h) {
                    moby->z18 = h;
                }
            }
        }
        pvars->fA8 |= 0x10;
        func_L01_0045A748(moby, pvars->wander_goal);
        if (func_0038CF38(&moby->x10, pvars->wander_goal) < 0.5f || pvars->fF0 >= 20) {
            f32 h, k;
            h = func_00382538();
            k = func_003824E0(2.0f, 2.5f);
            qzero(pvars->wander_goal);
            pvars->wander_goal[0] = func_0038D098(h) * k;
            pvars->wander_goal[1] = func_0038D0B0(h) * k;
            vec_add_ab(pvars->wander_goal, pvars->wander_center, pvars->wander_goal);
        }
        if (func_L14_0035F928(moby) && func_0038CAD0(&pvars->shot_timer) && moby->anim == 5) {
            if (moby->target_anim != 6) {
                func_003C3A10(moby, 6, 0, 2);
            }
        } else if (moby->anim != 6 && moby->target_anim != 6 && moby->target_anim != 5) {
            func_003C3A10(moby, 5, 0, 2);
        }
        if (func_L01_0044E1B8(moby, 1.0f) && moby->anim == 6) {
            func_003C2F58(moby, 0, &muzzle_pos);
            vec_sub_ba(&shot_velocity, pvars->target_pos, &muzzle_pos);
            func_0038CF68(&shot_velocity, &shot_velocity, 0.3f);
            func_L09_00350968(moby, (f32)pvars->b44, &shot_velocity, &muzzle_pos, 0);
            pvars->shot_timer = 100;
        }
        if (func_L01_0044E1B8(moby, 25.0f) && moby->anim == 6) {
            if (moby->target_anim != 0xB) {
                func_003C3A10(moby, 0xB, 0, 4);
            }
            func_L01_004450F0(moby, 0xB, -1);
        }
        break;
    case 11:
        if (moby->b60 & 2) {
            func_L01_004450F0(moby, 4, -1);
            if (moby->target_anim != 5) {
                func_003C3A10(moby, 5, 0, 5);
            }
            pvars->shot_timer = 100;
        }
        break;
    case 7: {
        f32 h;
        func_L01_0045BD10(moby, func_0038D160(pvars->target_pos[0] - moby->x10, pvars->target_pos[1] - moby->y14));
        h = func_003C3D30(&moby->x10, 0, 0, 0.5f);
        func_L01_00451388(moby, pvars->v110, pvars->v110, pvars->f9C);
        if (moby->z18 < h) {
            moby->z18 = h;
        }
        if (func_L14_0035F928(moby) && func_0038CAD0(&pvars->shot_timer)) {
            if (moby->target_anim != 6) {
                func_003C3A10(moby, 6, 0, 2);
            }
        } else if (moby->target_anim != 5) {
            func_003C3A10(moby, 5, 0, 2);
        }
        if (func_L01_0044E1B8(moby, 3.5f) && moby->anim == 6) {
            func_003C2F58(moby, 0, &muzzle_pos);
            vec_sub_ab(&shot_velocity, pvars->target_pos, &muzzle_pos);
            func_0038CF68(&shot_velocity, &shot_velocity, 0.3f);
            func_L09_00350968(moby, (f32)pvars->b44, &shot_velocity, &muzzle_pos, 0);
        }
        if ((moby->b60 & 2) && moby->anim == 6) {
            u8 *p;
            f32 d1, d2;
            pvars->shot_timer = 50;
            func_L01_004450F0(moby, 8, -1);
            if (moby->target_anim != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            p = D_L14_0021DF80[pvars->patrol_path];
            d1 = func_0038CF38(&moby->x10, p + 0x10);
            d2 = func_0038CF38(&moby->x10, p + (*(s32 *)p << 4));
            if (d2 < d1) {
                func_L01_0045C150(moby, D_L14_0021DF80[pvars->patrol_path], 0, *(s32 *)p - 1);
            } else {
                func_L01_0045C150(moby, D_L14_0021DF80[pvars->patrol_path], *(s32 *)p - 1, 0);
            }
            if (pvars->f2F4 != 0) {
                func_L01_004450F0(moby, 8, -1);
                if (moby->target_anim != 5) {
                    func_003C3A10(moby, 5, 0, 6);
                }
            }
        }
        break;
    }
    case 8:
        if (func_L01_0045BDE8(moby, pvars->patrol_path)) {
            func_L01_004450F0(moby, 7, -1);
            if (moby->target_anim != 5) {
                func_003C3A10(moby, 5, 0, 8);
            }
        }
        if (moby->anim == 5) {
            pvars->fA8 |= 0x10;
            func_L01_0045BD10(moby, func_0038D160(pvars->target_pos[0] - moby->x10, pvars->target_pos[1] - moby->y14));
            if ((func_L01_0044E1B8(moby, 1.0f) || func_L01_0044E1B8(moby, 10.0f) || func_L01_0044E1B8(moby, 20.0f)) && func_L14_0035F928(moby)) {
                func_003C2F58(moby, 0, &muzzle_pos);
                vec_sub_ab(&shot_velocity, pvars->target_pos, &muzzle_pos);
                func_0038CF68(&shot_velocity, &shot_velocity, 0.3f);
                func_L09_00350968(moby, (f32)pvars->b44, &shot_velocity, &muzzle_pos, 0);
            }
        }
        break;
    }
    func_L14_0035F7B8(moby);
}
/* localdecomp:end func_L14_0035E1C0 */

/* localdecomp:start func_L14_0035F2F8 */
extern s32 func_L14_0035F538(u8 *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void func_L01_003A6BB0(void *);
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_L02_003516A8(void *);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00459C50(s32);
extern void func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 D_001D545C;
extern s32 D_001D67C4;

/* The battle drone's senses and damage handling. Sets the drone up on its first frame, processes
   hits and infection and looks for a target. Returns 1 when the drone is dead and should be
   removed, otherwise 0. */
s32 func_L14_0035F2F8(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (moby[0x20] == 0 && func_L14_0035F538(moby) != 0) {
        return 1;
    }
    if (pvars[0x3E] == 2) {
        goto die;
    }
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) {
        func_L01_003A6BB0(moby);
    }
    if (pvars[0x5E] != 0) {
die:
        func_L02_003516A8(moby);
        return 1;
    }
    func_L01_00452860(moby, pvars + 0x30, 0);
    if (pvars[0x5F] != 0) {
        if (D_001D545C == 0x16 && *(s32 *)(pvars + 0x330) == 0) {
            s32 kill_count = D_001D67C4;
            *(s32 *)(pvars + 0x330) = 1;
            kill_count++;
            D_001D67C4 = kill_count;
            if (kill_count >= 15) {
                func_L01_00459C50(0x17);
            }
        }
        func_L01_00456BD0(moby, 5);
        if (moby[0x95] == 0) {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
        } else {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
        }
    } else {
        func_L01_00456BD0(moby, 3);
        if (moby[0x95] == 0) {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
        } else if (*(s32 *)(pvars + 0x324) != 0) {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
        } else {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 4, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L14_0035F2F8 */

/* localdecomp:start func_L14_0035F538 */
extern s32 func_00382468(s32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_004AA7E8(void *, s32);

/* Initializes the battle drone: walking, damage and joint settings, health, and the starting
   state (normal, waiting on another moby, or held in reserve and hidden). Returns 0. */
s32 func_L14_0035F538(u8 *moby_bytes)
{
    Moby_0035E1C0 *moby = (Moby_0035E1C0 *)moby_bytes;
    u8 *pvars = moby->pvars;
    s32 n;

    *(s32 *)(pvars + 0x2FC) = 0x32;
    n = func_00382468(2);
    pvars[0x1D7] = 1;
    *(f32 *)(pvars + 0x78) = 1.0f;
    *(f32 *)(pvars + 0x7C) = 1.0f;
    *(s32 *)(pvars + 0x324) = n;
    pvars[0x170] = 0xD;
    pvars[0x1A8] = 3;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x194) = 0.5f;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    *(s32 *)(pvars + 0xA8) = 0x101;
    *(f32 *)(pvars + 0x70) = 0.9f;
    *(f32 *)(pvars + 0x74) = 0.1f;
    *(f32 *)(pvars + 0x80) = 1.48352981f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.00352000026f;
    func_L01_0045BD78(moby, 0.00720000034f, 0.120000005f, 0.010053097f, 0.25132743f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(f32 *)(pvars + 0x30) = 1.0f;
        *(s16 *)(pvars + 0x34) = 1;
    }
    *(f32 *)(pvars + 0x40) = 1.0f;
    pvars[0x3E] = 1;
    pvars[0x39] = 0;
    n = *(s32 *)(pvars + 0x2E4);
    if (n >= 2) {
        *(s32 *)(pvars + 0x2E4) = n * 2;
    }
    if (moby->target_anim != 0) {
        func_003C3A10(moby, 0, 0, 0);
    }
    if (*(s32 *)(pvars + 0x2D0) != 0) {
        n = *(s32 *)(pvars + 0x2D0);
        if (n >= 2) {
            *(s32 *)(pvars + 0x2D0) = 1;
        } else if (n < 0) {
            *(s32 *)(pvars + 0x2D0) = 0;
        }
        func_L01_004450F0(moby, 1, 4);
        moby->w98 = 0;
        moby->flags34 = (moby->flags34 | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
    } else if (*(s32 *)(pvars + 0x320) != -1) {
        func_L01_004450F0(moby, 0xA, 6);
        moby->w98 = 0;
        moby->flags34 = (moby->flags34 | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
    } else {
        func_L01_004450F0(moby, 1, 0);
    }
    if (*(s32 *)(pvars + 0x328) != 0) {
        func_L01_004450F0(moby, 0xC, 7);
        moby->w98 = 0;
        moby->flags34 = (moby->flags34 | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
        moby->flags34 |= 2;
    }
    *(s32 *)(pvars + 0x330) = 0;
    return 0;
}
/* localdecomp:end func_L14_0035F538 */
