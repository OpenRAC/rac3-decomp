#include "common.h"

/* localdecomp:start func_L19_003AFB40 */
typedef struct { u8 pad[0x3C0]; s32 a[2]; } P_3AFB40;
typedef struct { u8 pad24[0x24]; s32 x24; u8 pad28[0x44]; s32 x6C; u8 pad70[0x24]; s32 x94; } G_3AFB40;
extern G_3AFB40 D_001CCFD0;
extern s32 D_L19_001E198C;
extern s32 D_L19_001E1990;
extern s32 D_L19_001E1984;
extern s32 D_L19_001E1988;
__asm__(".extern D_L19_001E1970, 16");
extern s32 D_L19_001E1970;
extern s32 D_L19_001DF240;
extern s32 D_L19_001DED24;
extern s32 func_00382468(s32);
extern void func_003A2B68(s32, u8 *);

/* Plays a soldier's voice line unless the voice stream is busy: mode 0 alternates its two lines
   (at most every 1000 frames), mode 2 cycles through the five shuffled ones (every 500 frames),
   mode 1 plays nothing. */
void func_L19_003AFB40(u8 *obj, s32 mode) {
    u8 *pvars = *(u8 **)(obj + 0x68);
    s32 line;

    if (D_001CCFD0.x6C != 0)
        return;
    if (D_001CCFD0.x24 != -1)
        return;
    if (D_001CCFD0.x94 != 0)
        return;
    line = -1;
    if (mode == 0 && func_00382468(2) == 0 && D_L19_001E198C + 1000 < D_L19_001DF240) {
        line = ((P_3AFB40 *)pvars)->a[D_L19_001E1984];
        D_L19_001E1984 = D_L19_001E1984 + 1;
        if (D_L19_001E1984 >= 2)
            D_L19_001E1984 = 0;
        D_L19_001E198C = D_L19_001DF240;
    } else if (mode == 1) {
    } else if (mode == 2) {
        if (func_00382468(2) == 0 && D_L19_001E1990 + 500 < D_L19_001DF240) {
            line = (&D_L19_001E1970)[D_L19_001E1988++];
            if (D_L19_001E1988 >= 5)
                D_L19_001E1988 = 0;
            D_L19_001E1990 = D_L19_001DF240;
        }
    }
    if (line != -1) {
        func_003A2B68(line + 2000, obj);
        D_L19_001DED24 = 1;
    }
}
/* localdecomp:end func_L19_003AFB40 */

/* localdecomp:start func_L19_003AFCB0 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern int func_L01_004561B8(u8 *);
extern int func_L01_004561E0(void *a0);
extern s32 func_00382468(s32);
extern s32 func_0038CB00(void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L01_00456250(void *);
extern void func_0038CE20(f32 *, void *, f32);
extern void func_003C2880(void *p);
extern void func_003C2F58(u8 *a0, s32 a1, u8 *a2);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_003C7C38(void *);
extern void func_L01_00409598(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00456230(u8 *, s32);
extern void func_L01_00459188(u8 *, u8 *, u8 *);
extern void func_L01_0045BD78(u8 *a0, f32 a, f32 b, f32 c, f32 d);
extern void func_L01_0045C150(void *, void *, s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L03_004330B8(s32, s32);
f32 *func_00382348(void *);                         /* extern */
f32 func_L01_004395E0(void *);                  /* extern */
void func_L01_004450F0(void *, s32, s32);    /* extern */
void func_L01_00445170(void *, s32);         /* extern */
void func_L01_00446780(void *, void *, s32, s32, s32, s32, f32, f32, f32);
void func_L01_00448728(void *, f32, void *, s32, f32, f32, f32); /* extern */
s32 func_L01_00454370(void *, void *);              /* extern */
void func_L01_00458F78(void *, void *, s32, s32); /* extern */
s32 func_L01_0045A748(void *, void *);          /* extern */
s32 func_L01_0045BDE8(void *, s32);                 /* extern */
s32 func_L05_00355C48(void *);                      /* extern */
void func_L05_00356018(void *);                  /* extern */
s32 func_L19_003AFA68(void *, void *);              /* extern */
s32 func_L19_003AFA88(void *);                  /* extern */
s32 func_L19_003B1A80(void *);                  /* extern */
s32 func_L19_003B1E08(void *);                      /* extern */
s32 func_L19_003B2190(void *);                  /* extern */
s32 func_L19_003B2290(void *, f32);             /* extern */
s32 func_L19_003B2370(void *);                  /* extern */
s32 func_L19_003B2538(void *);                      /* extern */
s32 func_L19_003B2748(void *);                  /* extern */
s32 func_L19_003B2880(void *);                      /* extern */
extern u8 *D_L19_001DF34C;
extern u8 *D_L19_001DF71C;
extern s32 D_L19_001DF758;
extern u8 *D_001A73E8[];
extern u8 *D_L19_001DF800;
extern u8 *D_L19_001E8E58[];
extern s32 D_L19_0021C260[];
extern s32 *D_L19_0021D500[];



/* Springs the moby's yaw (+0xF8) toward the target position in its pvars, with the given spring
   gain and damping. */
static __inline__ void aim_L19(u8 *moby, u8 *pvars, f32 gain, f32 damping) {
    func_L01_00448728(moby + 0xF8, func_0038D160(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)), pvars + 0x390, 0, gain, damping, 0.50265485f);
}

typedef struct { u8 b[0x30]; } T30_3AFCB0;
typedef struct { u8 pad[0x10]; u128_t pos; u8 rest[0xE0]; } E_3AFCB0;
/* Main update of an enemy soldier: after damage handling, reacts to being triggered and runs its
   state machine (waiting, following paths and patrol points, jumping, chasing, shooting and
   melee). */
void func_L19_003AFCB0(void *moby) {
    vu0_v4 v10;
    vu0_v4 v20;
    s32 var_5_4;
    s32 links_left;
    s32 var_6;
    s32 var_7;
    f32 var_f0;
    f32 *victim_health;
    f32 height;
    f32 fall_time;
    f32 floor_height;
    f32 swing_frame;
    f32 shot_frame;
    f32 jump_time;
    f32 first_distance;
    f32 walk_first_distance;
    f32 point_distance;
    s16 current_point;
    s16 temp_2_5;
    s32 point_index;
    s32 *path;
    s32 *walk_path;
    s32 *ground_path;
    s32 frames_left;
    s32 hold_frames;
    s32 temp_4_3;
    s32 shot_count;
    s32 var_5;
    s32 var_5_10;
    u8 *next;
    u8 *route;
    s32 var_5_2;
    s32 var_5_3;
    s32 var_5_5;
    s32 var_5_6;
    s32 var_5_7;
    s32 wait_left;
    u16 mode_flags;
    u8 anim_state;
    u8 state;
    u8 spawn_state;
    u8 last_anim_state;
    u8 cur_state;
    u8 victim_state;
    u8 anim;
    u8 group;
    u8 landing_group;
    u8 patrol_group;
    u8 *victim;
    u8 *moby_pos;
    u8 *walk_pos;
    u8 *goal;
    u8 *point;
    u8 *pvars;
    u8 *child;
    u8 *link;
    u8 *pclass;
    u8 *target_pos;

    pvars = *(void* *)(moby + 0x68);
    child = *(void* *)(pvars + 0x39C);
    if (child != 0) {
        *(s32 *)(child + 0x98) = 0;
        func_003C7C38(*(void* *)(pvars + 0x39C));
    }
    if (func_L19_003B1E08(moby) == 0) {
        anim_state = *(u8 *)(moby + 0x95);
        switch (anim_state) {                          /* switch 1; irregular */
        case 0:
            *(s32 *)(pvars + 0x398) = 1;
            if (*(s16 *)(pvars + 0x234) == 1 || (func_L01_00456250(moby) != 0 && func_0038CB00(pvars + 0x3A0) != 0)) {
                group = *(u8 *)(moby + 0x21);
                if ((s32) group < D_L19_001DF758 && D_L19_0021C260[group] != 0) {
                    func_L03_004330B8(group, 1);
                }
                spawn_state = *(u8 *)(moby + 0x20);
                if (spawn_state == 4) {
                    func_L01_004450F0(moby, 8, 6);
                } else if (spawn_state == 5) {
                    func_L01_004450F0(moby, 9, 6);
                } else if (*(s16 *)(pvars + 0x3A6) != 0) {
                    func_L01_004450F0(moby, 3, 6);
                } else if (*(s16 *)(pvars + 0x234) == 1) {
                    func_L01_004450F0(moby, 0xC, 2);
                } else {
                    func_L01_004450F0(moby, 0xC, 1);
                }
            }
            break;
        case 1:
            func_L01_00456230(moby, 0);
            if (*(s16 *)(pvars + 0x234) == anim_state) {
                patrol_group = *(u8 *)(moby + 0x21);
                if ((s32) patrol_group < D_L19_001DF758 && D_L19_0021C260[patrol_group] != 0) {
                    func_L03_004330B8(patrol_group, 1);
                }
                func_L01_004450F0(moby, 0xC, 2);
            }
            break;
        case 2:                                     /* switch 1 */
            func_L01_00456230(moby, 0);
            func_L19_003B2370(moby);
            if (*(s16 *)(pvars + 0x234) == 0) {
                if (*(u8 *)(moby + 0x20) == 0xC) {
                    func_L01_004450F0(moby, 6, 1);
                } else if (func_L01_004561B8(moby) == 0) {
                    func_L01_00445170(moby, 1);
                    *(s32 *)(pvars + 0x398) = 6;
                }
            } else if (((cur_state = *(u8 *)(moby + 0x20)) != 0x13) && (cur_state != 0x19) && (func_0038CF38(moby + 0x10, pvars + 0x220) <= 4.0f) && (fabs_asm((*(f32 *)(moby + 0x18) + 1.0f) - *(f32 *)(pvars + 0x228)) <= 1.5f)) {
                func_L05_00356018(moby);
                func_L01_004450F0(moby, 0x13, -1);
            }
            if (*(s32 *)(pvars + 0x370) != 0) {
                aim_L19(moby, pvars, 0.0061435592f, 0.0030717796f);
            }
            break;
        case 3:
            *(s16 *)(pvars + 0x3AE) = 0;
            if (func_L01_004561E0(moby) != 0) {
                func_L05_00356018(moby);
                landing_group = *(u8 *)(moby + 0x21);
                if ((s32) landing_group < D_L19_001DF758 && D_L19_0021C260[landing_group] != 0) {
                    func_L03_004330B8(landing_group, 1);
                }
                *(f32 *)(moby + 0x48) = 1.0f;
            }
            if (func_L01_00454370(moby, pvars + 0x160) & 2) {
                if (*(s16 *)(pvars + 0x234) == 0) {
                    func_L01_004450F0(moby, 6, 1);
                } else {
                    last_anim_state = *(u8 *)(moby + 0x94);
                    if (last_anim_state == 5) {
                        func_L01_004450F0(moby, 9, 2);
                    } else if (last_anim_state == 1 || last_anim_state == 4) {
                        func_L01_004450F0(moby, 0xC, 2);
                    } else {
                        func_L01_004450F0(moby, *(s32 *)(pvars + 0x398), 2);
                    }
                }
            }
            break;
        }
        if (*(f32 *)(pvars + 0x30) <= 0.0f) {
            func_L19_003B2748(moby);
            func_003C2880(moby);
        } else {
            state = *(u8 *)(moby + 0x20);
            switch (state) {                     /* switch 4 */
            case 1:                                 /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (func_L01_004561B8(moby) != 0) {
                    if (*(s16 *)(pvars + 0x3A6) != 0) {
                        *(s32 *)(moby + 0x98) = 0;
                        *(u16 *)(moby + 0x34) = (u16) ((*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF);
                        func_L01_004AA7E8(moby, 1);
                    }
                    func_003C3A10(moby, 0, 0, 8);
                }
                if (*(u8 *)(moby + 0x60) & 2) {
                    if (func_00382468(250) == 0) {
                        func_003C3A10(moby, 1, 0, 0);
                    } else {
                        func_003C3A10(moby, 0, 0, 0);
                    }
                }
                break;
            case 2:                                 /* switch 4 */
                victim = D_L19_001DF71C + (*(s32 *)(pvars + 0x37C) << 8);
                *(s16 *)(pvars + 0x3AE) = 0;
                victim_health = func_00382348(victim);
                if ((victim == 0) || (victim_state = *(u8 *)(victim + 0x20), (victim_state == 0xFE)) || (victim_state == 0xFD) || ((victim_health != 0) && (*victim_health <= 0.0f)) || ((*(s16 *)(victim + 0xAA) == 0x1AB8) && (*(u8 *)(victim + 0x95) == 5))) {
                    *(u128_t *)(pvars + 0x340) = ((E_3AFCB0 *)D_L19_001DF71C)[*(s32 *)(pvars + 0x37C)].pos;
                    hold_frames = *(s32 *)(pvars + 0x388) - 1;
                    *(s32 *)(pvars + 0x388) = hold_frames;
                    if (hold_frames == 0) {
                        *(s32 *)(pvars + 0x37C) = -1;
                        func_L01_004450F0(moby, 1, 0);
                        func_L01_00456230(moby, 1);
                        func_L01_00409598(moby, moby + 0x10, moby + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                    }
                }
                break;
            case 3:                                 /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                frames_left = *(s32 *)(pvars + 0x388) - 1;
                *(s32 *)(pvars + 0x388) = frames_left;
                if (frames_left == 0) {
                    if (*(s16 *)(pvars + 0x234) == 1) {
                        func_L01_004450F0(moby, 0xC, 2);
                    } else {
                        func_L01_004450F0(moby, 6, 1);
                    }
                    func_L01_00456230(moby, 1);
                    func_L01_00409598(moby, moby + 0x10, moby + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                    *(s16 *)(pvars + 0x3A6) = 0;
                }
                break;
            case 4:                                 /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (func_L01_004561B8(moby) != 0) {
                    func_003C3A10(moby, 2, 0, 0x19);
                }
                if (*(u8 *)(moby + 0x60) & 2) {
                    if (*(s16 *)(pvars + 0x37A) != 0 && *(u16 *)(moby + 0x96) >= 0x191U && (func_00382468(8) == 0 || *(u16 *)(moby + 0x96) >= 0x3E9U)) {
                        func_003C3A10(moby, 1, 0, 0x11);
                        *(u16 *)(moby + 0x96) = 0U;
                    } else {
                        func_003C3A10(moby, 2, 0, 0x19);
                    }
                }
                break;
            case 5:                                 /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                *(f32 *)(pvars + 0x1B8) = 2.0f;
                *(s32 *)(moby + 0x98) = 0;
                *(u16 *)(moby + 0x34) = (u16) (*(u16 *)(moby + 0x34) & 0xEFFF);
                if (func_L01_004561B8(moby) != 0) {
                    func_003C3A10(moby, 3, 0, 0);
                    *(u128_t *)(pvars + 0x340) = *(u128_t *)(moby + 0x10);
                    *(f32 *)(pvars + 0x34C) = 0.0f;
                    *(s32 *)(moby + 0x48) = 0;
                    *(f32 *)(moby + 0x18) = (f32) (*(f32 *)(moby + 0x18) - 4.0f);
                }
                break;
            case 6:                                 /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (func_L01_004561B8(moby) != 0) {
                    *(u16 *)(pvars + 0x394) = 0x3E8U;
                    func_003C3A10(moby, 1, 0, 8);
                }
                wait_left = *(u16 *)(pvars + 0x394) - 1;
                *(u16 *)(pvars + 0x394) = wait_left;
                if ((wait_left << 0x10) == 0) {
                    if (*(s16 *)(pvars + 0x3AA) != 0) {
                        func_L01_004450F0(moby, 4, 0);
                    } else {
                        func_L01_004450F0(moby, 1, 0);
                    }
                }
                break;
            case 8:                                 /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if ((func_L01_004561B8(moby) != 0) && (*(u8 *)(moby + 0x42) == 2)) {
                    func_003C3A10(moby, 3, 0, 0);
                    *(f32 *)(moby + 0x48) = 0.75f;
                }
                if (*(u8 *)(moby + 0x60) & 2) {
                    func_L01_004450F0(moby, 0xC, 2);
                    *(f32 *)(moby + 0x48) = 1.0f;
                }
                break;
            case 9:                                 /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (func_L01_004561B8(moby) != 0) {
                    pclass = *(void* *)(moby + 0x24);
                    mode_flags = *(u16 *)(moby + 0x34) & 0xFFBE;
                    *(u16 *)(moby + 0x34) = mode_flags;
                    *(u16 *)(moby + 0x34) = (u16) (mode_flags | (*(u16 *)(pclass + 0x44) & 0x1000));
                    *(s32 *)(moby + 0x98) = (s32) *(s32 *)(pclass + 0x10);
                    *(f32 *)(moby + 0x48) = 1.0f;
                    *(f32 *)(pvars + 0x34C) = 0.0f;
                }
                fall_time = *(f32 *)(pvars + 0x34C) + 0.02f;
                *(f32 *)(pvars + 0x34C) = fall_time;
                *(f32 *)(moby + 0x18) = (f32) ((*(f32 *)(pvars + 0x348) - 4.0f) + (fall_time * fall_time * 18.3f));
                if ((u16) *(u16 *)(moby + 0x96) >= 0x16U) {
                    func_L01_004450F0(moby, 0xA, -1);
                    *(f32 *)(pvars + 0x34C) = 0.0f;
                }
                break;
            case 10:                                /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (func_L01_004561B8(moby) != 0) {
                    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
                    *(u16 *)(moby + 0x34) = (u16) (*(u16 *)(moby + 0x34) | 0x1000);
                    func_003C3A10(moby, 4, 0, 8);
                }
                jump_time = *(f32 *)(pvars + 0x34C) + 0.02f;
                *(f32 *)(pvars + 0x34C) = jump_time;
                func_0038CE20(&v10.x, moby + 0xC0, jump_time * 0.0f);
                vec_add_ba(moby + 0x10, &v10, pvars + 0x340);
                height = *(f32 *)(moby + 0x18) + ((15.0f - (jump_time * 25.0f)) * jump_time);
                *(f32 *)(moby + 0x18) = height;
                floor_height = *(f32 *)(pvars + 0x348);
                if (height <= floor_height) {
                    *(f32 *)(moby + 0x18) = floor_height;
                    func_L01_004450F0(moby, 0xB, -1);
                }
                break;
            case 11:                                /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (func_L01_004561B8(moby) != 0) {
                    *(f32 *)(pvars + 0x1B8) = 1.0f;
                    func_003C3A10(moby, 5, 0, 0);
                }
                if (*(u8 *)(moby + 0x60) & 2) {
                    func_L01_004450F0(moby, 0xC, 2);
                }
                break;
            case 12:                                /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (*(s32 *)(pvars + 0x364) != -1) {
                    func_L01_004450F0(moby, 0xD, -1);
                } else {
                    func_L19_003B2190(moby);
                }
                break;
            case 13:                                /* switch 4 */
                if (func_L01_004561B8(moby) != 0) {
                    *(s32 *)(pvars + 0x398) = 0xD;
                    func_003C3A10(moby, 0, 0, 0xC);
                    if (*(s16 *)(pvars + 0x378) != 0) {
                        ground_path = D_L19_0021D500[*(s32 *)(pvars + 0x364)];
                        func_L01_0045C150(moby, ground_path, *ground_path - 1, 0);
                        *(s16 *)(pvars + 0x378) = 0;
                    }
                }
                *(s16 *)(pvars + 0x3AE) = 1;
                if (func_L01_0045BDE8(moby, *(s32 *)(pvars + 0x364)) != 0) {
                    *(s16 *)(pvars + 0x378) = 1;
                    *(s32 *)(pvars + 0x364) = -1;
                    func_L19_003B2190(moby);
                }
                break;
            case 16:                                /* switch 4 */
                if (func_L01_004561B8(moby) != 0) {
                    *(s32 *)(pvars + 0x398) = 0x10;
                    func_003C3A10(moby, 0, 0, 0xC);
                    if (*(s16 *)(pvars + 0x378) != 0) {
                        moby_pos = moby + 0x10;
                        path = D_L19_0021D500[*(s32 *)(pvars + 0x360)];
                        first_distance = func_0038CF38(moby_pos, path + 4);
                        if (func_0038CF38(moby_pos, path + (*path << 2)) < first_distance) {
                            func_L01_0045C150(moby, path, 0, *path - 1);
                        } else {
                            func_L01_0045C150(moby, path, *path - 1, 0);
                        }
                    }
                    *(s16 *)(pvars + 0x378) = 0;
                }
                *(s16 *)(pvars + 0x3AE) = 1;
                if (func_L01_0045BDE8(moby, *(s32 *)(pvars + 0x360)) != 0) {
                    func_L01_004450F0(moby, 0xF, -1);
                    *(s16 *)(pvars + 0x378) = 1;
                }
                break;
            case 15:                                /* switch 4 */
                if (func_L19_003AFA68(moby, pvars) != 0) {
                    func_L19_003AFA88(moby);
                    func_L01_004450F0(moby, 0xE, -1);
                } else {
                    if (func_L01_004561B8(moby) != 0) {
                        func_003C3A10(moby, 6, 0, 8);
                    }
                    aim_L19(moby, pvars, 0.020106195f, 0.0061435592f);
                }
                break;
            case 14:                                /* switch 4 */
                if (func_L01_004561B8(moby) != 0) {
                    *(s32 *)(pvars + 0x398) = 0xE;
                    func_003C3A10(moby, 0, 0, 0xC);
                    if (*(s16 *)(pvars + 0x378) != 0) {
                        walk_pos = moby + 0x10;
                        walk_path = D_L19_0021D500[*(s32 *)(pvars + 0x360)];
                        walk_first_distance = func_0038CF38(walk_pos, walk_path + 4);
                        if (func_0038CF38(walk_pos, walk_path + (*walk_path << 2)) < walk_first_distance) {
                            func_L01_0045C150(moby, walk_path, 0, *walk_path - 1);
                        } else {
                            func_L01_0045C150(moby, walk_path, *walk_path - 1, 0);
                        }
                    }
                    *(s16 *)(pvars + 0x378) = 0;
                }
                *(s16 *)(pvars + 0x3AE) = 1;
                if (func_L01_0045BDE8(moby, *(s32 *)(pvars + 0x360)) != 0) {
                    if (*(s16 *)(pvars + 0x3AC) != 0) {
                        *(s32 *)(pvars + 0x398) = 0x10;
                    }
                    *(s16 *)(pvars + 0x378) = 1;
                    func_L01_004450F0(moby, 0x14, -1);
                }
                break;
            case 17:                                /* switch 4 */
                if (func_L01_004561B8(moby) != 0) {
                    *(s32 *)(pvars + 0x398) = 0x11;
                    func_003C3A10(moby, 0, 0, 0xC);
                }
                *(s16 *)(pvars + 0x3AE) = 0;
                goal = pvars + 0x340;
                if (func_0038CF38(moby + 0x10, goal) < 1.0f) {
                    func_L01_004450F0(moby, 0x14, -1);
                } else {
                    func_L01_0045A748(moby, goal);
                }
                break;
            case 18:
                if (func_L01_004561B8(moby) != 0) {
                    *(s32 *)(pvars + 0x398) = 0x12;
                    func_003C3A10(moby, 0, 0, 0xC);
                    if (*(u8 *)(moby + 0x94) != 0x1D) {
                        point_index = 0;
                        *(u128_t *)(pvars + 0x340) = *(u128_t *)(pvars + 0x220);
                        current_point = *(s16 *)(pvars + 0x380);
                        while (route = D_L19_001DF34C + *(s32 *)(pvars + 0x36C) * 0x30, point_index < *(s16 *)(route + 0x32)) {
                                if (point_index != current_point) {
                                    point = D_L19_001DF800 + (*(s32 *)(*(u8 **)(D_L19_001DF34C + *(s32 *)(pvars + 0x36C) * 0x30 + 0x40) + point_index * 4) << 7);
                                    point_distance = func_0038CF38(point + 0x30, pvars + 0x220);
                                    if (func_0038CF38(pvars + 0x340, pvars + 0x220) < point_distance) {
                                        *(u128_t *)(pvars + 0x340) = *(u128_t *)(point + 0x30);
                                        *(s16 *)(pvars + 0x380) = point_index;
                                    }
                                }
                            point_index += 1;
                        }
                    }
                }
                *(s16 *)(pvars + 0x3AE) = 1;
                if (func_0038CF38((moby + 0x10), (pvars + 0x340)) < 1.0f) {
                    func_L01_004450F0(moby, 0x14, -1);
                } else {
                    func_L01_0045A748(moby, (pvars + 0x340));
                }
                break;
            case 20:                                /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (func_L01_004561B8(moby) != 0) {
                    *(s16 *)(pvars + 0x396) = 0;
                    func_003C3A10(moby, 8, 0, 8);
                }
                if ((*(u8 *)(moby + 0x43) == 8) && (func_L05_00355C48(moby) == 0)) {
                    func_003C3A10(moby, 6, 0, 8);
                }
                aim_L19(moby, pvars, 0.020106195f, 0.0061435592f);
                if ((func_L19_003AFA68(moby, pvars) != 0) && (*(u8 *)(moby + 0x60) & 2)) {
                    func_L19_003AFA88(moby);
                    if (*(u8 *)(moby + 0x43) == 6) {
                        func_L01_004450F0(moby, 0x16, -1);
                    } else {
                        func_L01_004450F0(moby, 0x17, -1);
                    }
                }
                break;
            case 22:                                /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (func_L01_004561B8(moby) != 0) {
                    func_003C3A10(moby, 8, 0, 8);
                    *(f32 *)(moby + 0x48) = 10.0f;
                }
                aim_L19(moby, pvars, 0.020106195f, 0.0061435592f);
                if (*(u8 *)(moby + 0x60) & 2) {
                    func_L01_004450F0(moby, 0x17, -1);
                    *(f32 *)(moby + 0x48) = 1.0f;
                }
                break;
            case 26:                                /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (func_L01_004561B8(moby) != 0) {
                    *(s32 *)(pvars + 0x38C) = (s32) *(s32 *)(pvars + 0x384);
                    func_003C3A10(moby, 0xA, 0, 0);
                    *(f32 *)(moby + 0x48) = 1.0f;
                }
                if (*(u8 *)(moby + 0x60) & 2) {
                    func_L01_004450F0(moby, 0x18, -1);
                }
                break;
            case 23:                                /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (func_L01_004561B8(moby) != 0) {
                    if (func_L19_003B2880(moby) == 0) {
                        func_L05_00356018(moby);
                        *(s32 *)(pvars + 0x38C) = (s32) *(s32 *)(pvars + 0x384);
                        func_L01_004450F0(moby, 0x18, -1);
                    }
                    if (*(s16 *)(pvars + 0x396) == 0) {
                        func_L19_003AFB40(moby, 1);
                    }
                    shot_count = *(u16 *)(pvars + 0x396) + 1;
                    *(s16 *)(pvars + 0x396) = shot_count;
                    if ((s16)shot_count >= 4) {
                        func_003C3A10(moby, 8, 0, 8);
                        *(f32 *)(moby + 0x48) = 2.0f;
                    } else {
                        func_003C3A10(moby, 9, 0, 0);
                        *(f32 *)(moby + 0x48) = 2.0f;
                    }
                }
                link = D_001A73E8[0];
                links_left = 5;
                while (link != 0) {
                    next = *(u8 **)(link + 0xB8);
                    if (next == link) {
                        break;
                    }
                    links_left -= 1;
                    if (links_left == 0) {
                        break;
                    }
                    if (link == moby) {
                        func_L01_004450F0(moby, 0x1B, -1);
                        break;
                    }
                    link = next;
                }
                if (*(u8 *)(moby + 0x20) != 0x1B) {
                    aim_L19(moby, pvars, 0.0061435592f, 0.0030717796f);
                    if (*(s16 *)(pvars + 0x396) < 4 && func_L19_003B2538(moby) == 0) {
                        *(s16 *)(pvars + 0x396) = 4;
                        func_L01_004450F0(moby, 0x17, -1);
                    } else if (*(u8 *)(moby + 0x60) & 2) {
                        if (*(s16 *)(pvars + 0x396) >= 4) {
                            func_L01_004450F0(moby, 0x1A, -1);
                        } else {
                            func_L01_004450F0(moby, 0x17, -1);
                        }
                    }
                }
                break;
            case 27:                                /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                if (func_L01_004561B8(moby) != 0) {
                    *(s32 *)(pvars + 0x38C) = (s32) *(s32 *)(pvars + 0x384);
                    *(f32 *)(moby + 0x48) = 1.0f;
                    func_003C3A10(moby, 0xB, 0, 0);
                    func_L19_003AFB40(moby, 2);
                }
                if (*(u8 *)(moby + 0x60) & 2) {
                    func_L01_004450F0(moby, 0x18, -1);
                }
                break;
            case 24:                                /* switch 4 */
                *(s16 *)(pvars + 0x3AE) = 0;
                func_L05_00356018(moby);
                *(f32 *)(moby + 0x48) = 1.0f;
                func_L01_004450F0(moby, *(s32 *)(pvars + 0x398), -1);
                break;
            case 19:                                /* switch 4 */
                if (func_L01_004561B8(moby) != 0) {
                    func_003C3A10(moby, 0, 0, 0xC);
                    func_L01_00459188(moby, *(s32 *)(pvars + 0x230), pvars + 0x240);
                }
                *(s16 *)(pvars + 0x3AE) = 1;
                func_L01_00458F78(moby, pvars + 0x240, 0, 0);
                func_L01_0045A748(moby, pvars + 0x240);
                if ((func_0038CF38(moby + 0x10, pvars + 0x220) <= 4.0f) && (fabs_asm((*(f32 *)(moby + 0x18) + 1.0f) - *(f32 *)(pvars + 0x228)) <= 1.5f)) {
                    func_L01_004450F0(moby, 0x19, -1);
                }
                break;
            case 25:
                *(s16 *)(pvars + 0x3AE) = 0;
                if (func_L01_004561B8(moby) != 0) {
                    func_003C3A10(moby, 7, 0, 8);
                    func_L19_003AFB40(moby, 1);
                }
                aim_L19(moby, pvars, 0.0061435592f, 0.0030717796f);
                swing_frame = (f32) (s32) func_L01_004395E0(moby);
                if (swing_frame >= 13.0f && swing_frame <= 15.0f) {
                    func_003C2F58(moby, 3, &v10);
                    vec_sub_ba(&v10, &v10, moby + 0x10);
                    func_0038CE20(&v10.x, &v10, 0.6f);
                    vec_add_ab(&v10, &v10, moby + 0x10);
                    v10.z += 0.3f;
                    func_L01_00446780(moby, &v10, (*(u8 *)(pvars + 0x5F) != 0) ? 0x10001 : 1, 0, 1, 0, 1.4f, (f32) *(u8 *)(pvars + 0x45), 2.4f);
                }
                if (D_001A73E8[0] == moby) {
                    func_L19_003AFB40(moby, 2);
                }
                if (*(u8 *)(moby + 0x60) & 2) {
                    func_L01_004450F0(moby, *(s32 *)(pvars + 0x398), -1);
                }
                break;
            case 30:                                /* switch 4 */
                if (func_L01_004561B8(moby) != 0) {
                    func_L01_0045BD78(moby, 0.0120000001f, 0.0300000012f, 0.00013962634f, 0.100530975f);
                    func_003C3A10(moby, 0xE, 0, 8);
                }
                if (*(u8 *)(moby + 0x60) & 2) {
                    func_003C3A10(moby, 0xF, 0, 0xA7);
                    *(f32 *)(moby + 0x48) = 100.0f;
                    func_L01_004450F0(moby, 0x1F, -1);
                }
                break;
            case 31:                                /* switch 4 */
                if ((func_L01_004561B8(moby) != 0) && ((u32) (*(u8 *)(moby + 0x42) - 0xE) >= 2U)) {
                    anim = *(u8 *)(moby + 0x43);
                    if (anim != 0xF) {
                        if (anim != 0xE) {
                        func_003C3A10(moby, 0xF, 0, 8);
                        *(f32 *)(moby + 0x48) = 2.0f;
                        }
                    }
                }
                if ((*(u8 *)(moby + 0x60) & 2) && (*(s16 *)(pvars + 0x234) == 1)) {
                    *(f32 *)(moby + 0x48) = 1.0f;
                    func_L01_004450F0(moby, 0x20, -1);
                }
                break;
            case 32:
                if (func_L01_004561B8(moby) != 0) {
                    func_003C3A10(moby, 0x10, 0, 8);
                    func_L01_00459188(moby, *(s32 *)(pvars + 0x230), pvars + 0x240);
                }
                if (*(s16 *)(pvars + 0x234) == 0) {
                    func_003C3A10(moby, 0xF, 0, 8);
                    func_L01_004450F0(moby, 0x1F, -1);
                }
                {
                vu0_v4 *a = &v10;
                vu0_v4 *b = &v20;
                *(u128_t *)a = *(u128_t *)(moby + 0x10);
                v10.z += 0.1f;
                func_0038CE20(&b->x, moby + 0xC0, 1.0f);
                vec_add_ab(b, b, a);
                if (func_003D3CB0(a, b, 16, moby, 0) != 0) {
                    if (D_L19_001E8E58[0] != 0 && *(s16 *)(D_L19_001E8E58[0] + 0xAA) == 0x1D61) {
                        *(f32 *)(moby + 0x18) += 0.020000001f;
                    }
                }
                }
                target_pos = pvars + 0x220;
                func_L01_0045A748(moby, target_pos);
                if (func_0038CF38(moby + 0x10, target_pos) <= 2.8f && fabs_asm((*(f32 *)(moby + 0x18) + 1.0f) - *(f32 *)(pvars + 0x228)) <= 1.5f && func_L19_003B2290(moby, 0.2f) != 0) {
                    func_L01_004450F0(moby, 0x21, -1);
                }
                break;
            case 33:
                if (func_L01_004561B8(moby) != 0) {
                    func_L19_003AFB40(moby, 1);
                    func_003C3A10(moby, 0x11, 0, 8);
                }
                aim_L19(moby, pvars, 0.0061435592f, 0.0030717796f);
                shot_frame = (f32) (s32) func_L01_004395E0(moby);
                if (shot_frame >= 9.0f && shot_frame <= 13.0f) {
                    func_003C2F58(moby, 2, &v10);
                    vec_sub_ba(&v20, &v10, moby + 0x10);
                    func_0038CE20(&v20.x, &v20, 0.7f);
                    vec_add_ab(&v10, &v20, moby + 0x10);
                    func_L01_00446780(moby, &v10, 1, 0, 1, 0, 0.8f, (f32) *(u8 *)(pvars + 0x45), 2.4f);
                }
                if (D_001A73E8[0] == moby) {
                    func_L19_003AFB40(moby, 2);
                }
                if (*(u8 *)(moby + 0x60) & 2) {
                    func_L01_004450F0(moby, 0x1F, -1);
                }
                break;
            }
            func_L19_003B1A80(moby);
        }
    }
}
/* localdecomp:end func_L19_003AFCB0 */

/* localdecomp:start func_L19_003B1730 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B1730;
extern s32 D_L19_001E198C;
extern s32 D_L19_001E1990;
extern s32 D_L19_001E1984;
extern s32 D_L19_001E1988;
__asm__(".extern D_L19_001E1970, 16");
extern s32 D_L19_001E1970;
extern s32 func_00382468(s32);
extern void func_L01_0045BD78(u8 *a0, f32 a, f32 b, f32 c, f32 d);
extern f32 func_003C3D30(void *, s32, void *, f32);
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern void func_003C3A10(void *, s32, s32, s32);

/* Initializes a soldier: shuffles its five voice lines, sets its movement, health and reaction
   values, drops it to the ground, spawns its child moby (class 0x1D62) and picks the starting
   state. Returns 0. */
s32 func_L19_003B1730(u8 *self) {
    u8 *pvars = *(u8 **)(self + 0x68);
    s32 lines[5];
    s32 i;
    s32 pick;
    s32 count;
    s32 line;
    u8 *child;

    D_L19_001E1984 = func_00382468(2);
    D_L19_001E1988 = 0;
    D_L19_001E198C = -500;
    D_L19_001E1990 = -500;
    for (i = 0; i < 3; i++)
        lines[i] = ((s32 *)(pvars + 0x3B4))[i];
    for (i = 0; i < 2; i++)
        lines[i + 3] = ((s32 *)(pvars + 0x3C8))[i];
    count = 0;
    for (i = 5; i > 0; i--) {
        pick = func_00382468(i);
        line = lines[pick];
        lines[pick] = lines[i - 1];
        (&D_L19_001E1970)[count++] = line;
    }
    *(s32 *)(pvars + 0x384) = (*(s32 *)(pvars + 0x384) * 5 + 2) / 6;
    *(f32 *)(pvars + 0x1BC) = 2.0f;
    pvars[0x170] = 0x1D;
    pvars[0x1A8] = 3;
    pvars[0x1D7] = 1;
    *(s16 *)(pvars + 0x378) = 1;
    *(f32 *)(pvars + 0x1B8) = 0.3f;
    *(f32 *)(pvars + 0x74) = 0.25f;
    *(f32 *)(pvars + 0x70) = 1.0f;
    *(f32 *)(pvars + 0x78) = 1.0f;
    *(f32 *)(pvars + 0x7C) = 1.75f;
    *(f32 *)(pvars + 0x80) = 1.65806282f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.00392000005f;
    *(s32 *)(pvars + 0x370) = 1;
    *(s32 *)(pvars + 0xA8) |= 0x10;
    func_L01_0045BD78(self, 0.006f, 0.15f, 0.0100530973f, 0.251327425f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 100;
        *(f32 *)(pvars + 0x30) = 100.0f;
    }
    pvars[0x3F] = 0;
    *(f32 *)(self + 0x18) = func_003C3D30(self + 0x10, 0, 0, 0.5f);
    *(f32 *)(pvars + 0x40) = 2.0f;
    pvars[0x3E] = 1;
    pvars[0x3F] = 0;
    child = func_003C24B0(0x1D62, 0);
    *(u8 **)(pvars + 0x39C) = child;
    *(V4_3B1730 *)(child + 0x10) = *(V4_3B1730 *)(self + 0x10);
    if (*(s32 *)(pvars + 0x37C) != -1) {
        func_L01_004450F0(self, 2, 4);
        *(u16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(self + 0x98) = 0;
        func_L01_004AA7E8(self, 1);
    } else if (*(s16 *)(pvars + 0x3A8) != 0) {
        func_L01_004450F0(self, 5, 0);
        *(u16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(self + 0x98) = 0;
        func_L01_004AA7E8(self, 1);
    } else if (*(s16 *)(pvars + 0x3AA) != 0) {
        func_L01_004450F0(self, 4, 0);
    } else {
        func_L01_004450F0(self, 1, 0);
    }
    func_003C3A10(self, 0, 0, 0);
    *(s16 *)(self + 0x7C) = 0x1EFF;
    *(s16 *)(pvars + 0x380) = -1;
    *(s16 *)(pvars + 0x382) = 4;
    *(s32 *)(pvars + 0x398) = 12;
    return 0;
}
/* localdecomp:end func_L19_003B1730 */
