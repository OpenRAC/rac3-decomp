#include "common.h"

/* localdecomp:start func_L32_00334BD0 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x30];
    u8 b30[0x3C];
    s32 f6C;
    vu0_v4 home;
    u8 pad80[0x10];
    s32 at_far_end;
    s32 f94;
    s32 sound_slot;
    f32 f9C;
    s32 fA0;
    f32 fA4;
    f32 fA8;
    s32 fAC;
    u8 bB0[4];
    s32 fB4;
} V_00334BD0;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x47];
    V_00334BD0 *v;
    u8 pad6C[0x44];
    u8 fB0;
    u8 padB1;
    u16 fB2;
    u8 padB4[0x3C];
    vu0_v4 rot;
} M_00334BD0;
extern s32 D_001D545C;
extern u8 D_001BBE90[];
extern u8 D_001BBC40[];
extern u8 D_001A30B0[];
extern u8 D_001A4BE0[];
typedef struct { u8 pad0[0x464]; u8 f464[1]; } T_00334BD0;
extern T_00334BD0 D_L32_00236080;
extern s32 func_L05_00328FF8(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004AA710(void *, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern f32 func_0038CF00(void *, void *);
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern void func_003A4F28(s32);
extern s32 func_L01_004561B8(void *);
extern s32 func_00382380(void *, s32, s32);
extern void func_003C4DA8(void *, void *, void *, void *);

static __inline__ f32 heroZ_00334BD0(void) {
    u8 *hero = D_001A4BE0;
    return *(f32 *)(hero + 0x88);
}

/* Update of an elevator that travels between two heights: it sets off when the hero stands on
   it, counting the use in the saved counters, and can be called over when the hero is at the
   other end. It plays a sound while moving and records its motion so riders are carried. */
void func_L32_00334BD0(M_00334BD0 *moby) {
    V_00334BD0 *vars = moby->v;
    vu0_v4 *position;
    vu0_v4 old_pos, old_angles, goal;
    s32 sound_slot;
    u8 *slot;

    position = &moby->pos;
    old_pos = *position;
    old_angles = moby->rot;
    switch (moby->state) {
    case 0:
        vars->fAC = 0;
        vars->f6C |= 1;
        vars->home = moby->pos;
        moby->state = 1;
        if (vars->fA0 == 0) {
            vars->fA4 = vars->home.z;
            vars->fA8 = vars->f9C;
            vars->at_far_end = 0;
        } else {
            vars->at_far_end = 1;
            vars->fA4 = vars->f9C;
            vars->fA8 = vars->home.z;
        }
        vars->f94 = 0;
        vars->sound_slot = -1;
        break;
    case 1: {
        s32 uses;
        if (func_L05_00328FF8(moby)) {
            vars->fAC = 1;
            if (moby->fB2 & 1) {
                slot = &D_001BBE90[((s16)moby->fB2 >> 1) + D_001D545C * 1024];
                if (((*slot >> 4) & 7) != 7) *slot += 0x10;
            } else {
                slot = &D_001BBE90[((s16)moby->fB2 >> 1) + D_001D545C * 1024];
                if ((*slot & 7) != 7) *slot += 1;
            }
            if (vars->at_far_end == 0) {
                func_L01_004450F0(moby, 3, -1);
                if (!func_L01_004AA710(moby, vars->sound_slot)) {
                    vars->sound_slot = func_003A52A0(0, 4, moby);
                }
            } else {
                func_L01_004450F0(moby, 2, -1);
                if (!func_L01_004AA710(moby, vars->sound_slot)) {
                    vars->sound_slot = func_003A52A0(0, 4, moby);
                }
            }
        }
        if (fabs_asm(moby->pos.z - heroZ_00334BD0()) > 3.0f && vars->at_far_end == 0 && heroZ_00334BD0() < moby->pos.z && (vars->fAC == 1 || (D_001BBC40[moby->fB0 + D_001D545C * 16] & 0x80)
                || D_L32_00236080.f464[(s16)moby->fB2] != 0 || (uses = D_001BBE90[((s16)moby->fB2 >> 1) + D_001D545C * 1024], (moby->fB2 & 1) ? ((uses >> 4) & 7) : (uses & 7)))) {
            if (!func_L01_004AA710(moby, vars->sound_slot)) {
                vars->sound_slot = func_003A52A0(0, 4, moby);
            }
            func_L01_004450F0(moby, 3, -1);
        } else if (fabs_asm(moby->pos.z - heroZ_00334BD0()) > 3.0f && vars->at_far_end == 1 && moby->pos.z < heroZ_00334BD0() && (vars->fAC == 1 || (D_001BBC40[moby->fB0 + D_001D545C * 16] & 0x80)
                || D_L32_00236080.f464[(s16)moby->fB2] != 0 || (uses = D_001BBE90[((s16)moby->fB2 >> 1) + D_001D545C * 1024], (moby->fB2 & 1) ? ((uses >> 4) & 7) : (uses & 7)))) {
            if (!func_L01_004AA710(moby, vars->sound_slot)) {
                vars->sound_slot = func_003A52A0(0, 4, moby);
            }
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    }
    case 2:
        goal = old_pos;
        goal.z = vars->fA4;
        if (func_0038CF00(position, &goal) > 0.04f) {
            func_003C41A0(&moby->pos.z, vars->bB0, goal.z, 0.00280000013f, 0.0024f, 0.120000005f);
            vars->f94++;
        } else if (!func_L05_00328FF8(moby)) {
            vars->at_far_end = 0;
            sound_slot = vars->sound_slot;
            if (sound_slot != -1) {
                slot = D_001A30B0 + (sound_slot << 7);
                if (*(void **)(slot + 0xDC) == moby && slot[0xD0] != 0) func_003A4F28(sound_slot);
            }
            vars->sound_slot = -1;
            func_L01_004450F0(moby, 1, -1);
            moby->pos = goal;
            vars->f94 = 0;
        } else {
            sound_slot = vars->sound_slot;
            if (sound_slot != -1) {
                slot = D_001A30B0 + (sound_slot << 7);
                if (*(void **)(slot + 0xDC) == moby && slot[0xD0] != 0) func_003A4F28(sound_slot);
            }
            vars->sound_slot = -1;
        }
        break;
    case 3:
        func_L01_004561B8(moby);
        if (vars->fA8 < moby->pos.z) {
            u8 *hero = D_001A4BE0;
            f32 hero_z = *(f32 *)(hero + 0x88);
            if (moby->pos.z - hero_z < 2.8f && hero_z < moby->pos.z) {
                if (func_00382380(hero + 0x80, vars->fB4, 0) == 0) {
                    func_003C41A0(&moby->pos.z, vars->bB0, vars->fA8, 0.00280000013f, 0.0024f, 0.120000005f);
                    vars->f94++;
                }
            } else {
                func_003C41A0(&moby->pos.z, vars->bB0, vars->fA8, 0.00280000013f, 0.0024f, 0.120000005f);
                vars->f94++;
            }
        } else if (!func_L05_00328FF8(moby) && moby->pos.z <= vars->fA8) {
            sound_slot = vars->sound_slot;
            vars->at_far_end = 1;
            if (sound_slot != -1) {
                slot = D_001A30B0 + (sound_slot << 7);
                if (*(void **)(slot + 0xDC) == moby && slot[0xD0] != 0) func_003A4F28(sound_slot);
            }
            vars->sound_slot = -1;
            func_L01_004450F0(moby, 1, -1);
            vars->f94 = 0;
        } else {
            sound_slot = vars->sound_slot;
            if (sound_slot != -1) {
                slot = D_001A30B0 + (sound_slot << 7);
                if (*(void **)(slot + 0xDC) == moby && slot[0xD0] != 0) func_003A4F28(sound_slot);
            }
            vars->sound_slot = -1;
        }
        break;
    }
    vec_sub_ba(&goal, &moby->pos, &old_pos);
    func_003C4DA8(vars->b30, &goal, &old_angles, &moby->rot);
}
/* localdecomp:end func_L32_00334BD0 */
