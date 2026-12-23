#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L10_003B90E0 */
typedef struct { u8 pad[0x50]; f32 f50; u8 pad2[0x9C]; } T_3B90E0;
__asm__(".extern D_L10_001DF29C, 4");
extern u8 *D_L10_001DF29C;
extern s32 D_L10_001DEE40;
extern u8 D_001425C0[];
extern T_3B90E0 D_L10_002C3840[];
extern u8 D_001A4C60[];
extern void func_L01_0044ABD0(void *, void *);
extern u8 *func_L01_00447490(void *, s32, s32);
extern s32 func_0038CB00(void *);
extern f32 func_L01_004474E8(void *, void *);
extern void func_L01_00455E18(void *, void *, void *);
extern f32 func_L01_004510F8(void *, void *, s32);
extern void func_L01_00451048(void *, void *, void *, s32, f32);
extern void func_0038CE20(f32 *, void *, f32);
extern s32 func_L10_003B9570(void *, void *, void *, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Applies the moby's queued damage to its health and grades the hit: 0 none, 1 minor, 2 light, 3
   heavy, 4 fatal, 6 with use_alt_scale set. Starts the matching knockback and state change, and
   returns the grade. */
s32 func_L10_003B90E0(u8 *moby, u8 *knock, s32 use_alt_scale) {
    s32 grade = 0;
    u8 *pvars;
    u8 *health;
    u8 *bangles;
    u8 *damage;
    f32 amount;
    f32 raw_amount;
    f32 heavy_amount;
    s32 quiet_frames;
    f32 knock_dir[4];

    if (!(*(u16 *)(moby + 0x34) & 0x20)) {
        return 0;
    }
    pvars = *(u8 **)(moby + 0x68);
    health = *(u8 **)pvars;
    bangles = *(u8 **)(pvars + 0x20);
    if (knock == 0) {
        return 0;
    }
    if (health == 0) {
        return 0;
    }
    func_L01_0044ABD0(moby, knock);
    raw_amount = 0.0f;
    damage = func_L01_00447490(moby, 0x10000, 0);
    if (func_0038CB00(health + 6) == 0) {
        damage = 0;
    }
    if (damage != 0) {
        raw_amount = *(f32 *)(damage + 0x2C);
        if (*(f32 *)(knock + 0xA8) != 0.0f && *(u8 **)(damage + 0x20) != 0
            && *(s16 *)(moby + 0xAA) == *(s16 *)(*(u8 **)(damage + 0x20) + 0xAA)) {
            *(f32 *)(damage + 0x2C) = raw_amount * *(f32 *)(knock + 0xA8);
        }
        if (use_alt_scale != 0) {
            *(f32 *)(damage + 0x2C) = *(f32 *)(damage + 0x2C) * *(f32 *)(knock + 0xAC);
        }
    }
    amount = func_L01_004474E8(moby, damage);
    moby[0xA8] = 0xFF;
    *(f32 *)health = *(f32 *)health - amount;
    if (bangles != 0) {
        func_L01_00455E18(moby, bangles, health);
    }
    if (amount == 0.0f) {
        return 0;
    }
    *(s16 *)(knock + 0x70) = -1;
    if (damage != 0 && *(u8 **)(damage + 0x20) != 0) {
        *(s16 *)(knock + 0x70) = (*(u8 **)(damage + 0x20) - D_L10_001DF29C) >> 8;
    }
    {
        s32 ix = health[0x17];
        f32 k = ((T_3B90E0 *)(D_001425C0[ix] * 0xF0 + (u8 *)D_L10_002C3840))->f50;
        quiet_frames = 300;
        heavy_amount = (f32)*(s16 *)(health + 4) * *(f32 *)(knock + 0x58);
        if (heavy_amount <= amount * k) {
            quiet_frames = 90;
        }
    }
    if (knock[0x77] == 0 && (quiet_frames * 5 + 2) / 6 < abs_asm(D_L10_001DEE40 - *(s32 *)(knock + 0x44)) && amount < heavy_amount) {
        amount = heavy_amount;
    }
    if (*(f32 *)health <= 0.0f) {
        grade = 4;
    } else if ((f32)(s16)*(u16 *)(health + 4) * *(f32 *)(knock + 0x5C) <= amount) {
        grade = 3;
    } else if ((f32)(s16)*(u16 *)(health + 4) * *(f32 *)(knock + 0x58) <= amount) {
        grade = 2;
    } else if (amount != 0.0f && knock[0x77] == 0 && damage != 0 && *(u8 **)(damage + 0x20) != 0
               && *(s16 *)(*(u8 **)(damage + 0x20) + 0xAA) == 0x47) {
        grade = 2;
    } else if (raw_amount != 0.0f) {
        grade = 1;
    }
    if (use_alt_scale != 0 && (u32)(grade - 1) <= 2) {
        grade = 6;
    }
    if (grade >= 2 && damage != 0 && health[0x17] == 9) {
        f32 f = func_L01_004510F8(moby, damage + 0x10, 0);
        vec_sub_ab(damage + 0x10, moby + 0x10, D_001A4C60);
        func_L01_00451048(moby, damage + 0x10, damage + 0x10, 0, f);
    }
    if (grade == 0) {
        return 0;
    }
    if (*(u16 *)(knock + 0x38) & 3) {
        return 0;
    }
    if (moby[0x95] == knock[0x48] && grade < 4) {
        if (knock[0x75] != 0) {
            return 0;
        }
        if (knock[0x1A] < 2) {
            return 0;
        }
    }
    if (damage != 0 && (*(s32 *)(damage + 0x30) & 1)) {
        *(vu0_q *)knock_dir = *(vu0_q *)(damage + 0x10);
    } else {
        func_0038CE20(knock_dir, moby + 0xC0, -1.0f);
        knock_dir[2] = 1.0f;
        knock_dir[3] = 5627.925f;
    }
    if (func_L10_003B9570(moby, knock, knock_dir, grade) != 0) {
        *(s32 *)(knock + 0x44) = D_L10_001DEE40;
        if (knock[0x48] != 0xFF && knock[0x48] != 0) {
            func_L01_004450F0(moby, knock[0x10], knock[0x48]);
        } else if (knock[0x10] != 0xFF && knock[0x10] != 0) {
            func_L01_004450F0(moby, knock[0x10], -1);
        }
        knock[0x1A] = 0;
    }
    return grade;
}
/* localdecomp:end func_L10_003B90E0 */
