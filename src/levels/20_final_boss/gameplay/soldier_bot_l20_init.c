#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/gameplay/soldier_bot_l20_init.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"


/* declared by functions of L20_003FB630.c, which this file was cut from */
extern void soldier_bot_anim_blend(void *, s32, s32, s32);
extern s32 soldier_bot_l20_init(void *);
extern void moby_remove(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);

/* localdecomp:start func_L20_003FE3D0 */
typedef struct {
    u8 p0[0x10]; SoldierBotL20InitView pos; u8 unk_20[4]; struct { u8 p0[0x24]; f32 f24; } *unk_24; u8 unk_28[4]; f32 unk_2C; u8 unk_30; u8 unk_31; u16 unk_32; u16 unk_34;
    u8 unk_36[2]; unsigned long unk_38; u8 unk_40[0x3C]; s16 unk_7C; u8 unk_7E[0x1A]; s32 unk_98; u8 unk_9C[0x1C]; void *moby;
    u8 unk_BC[4]; SoldierBotL20InitView unk_C0; u8 unk_D0[0x20]; SoldierBotL20InitView unk_F0;
} M_003FE3D0;
typedef struct {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[3];
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[4];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44;
    /* 0x045 */ u8 unk_45;
    /* 0x046 */ u8 unk_46;
    /* 0x047 */ u8 unk_47[0x11];
    /* 0x058 */ u8 unk_58;
    /* 0x059 */ u8 unk_59;
    /* 0x05A */ u8 unk_5A;
    /* 0x05B */ u8 unk_5B[0x15];
    /* 0x070 */ f32 unk_70;
    /* 0x074 */ f32 unk_74;
    /* 0x078 */ f32 unk_78;
    /* 0x07C */ f32 unk_7C;
    /* 0x080 */ f32 unk_80;
    /* 0x084 */ u8 unk_84[0x18];
    /* 0x09C */ f32 unk_9C;
    /* 0x0A0 */ f32 unk_A0;
    /* 0x0A4 */ u8 unk_A4[4];
    /* 0x0A8 */ s32 unk_A8;
    /* 0x0AC */ u8 unk_AC[0xC4];
    /* 0x170 */ u8 unk_170;
    /* 0x171 */ u8 unk_171;
    /* 0x172 */ u8 unk_172;
    /* 0x173 */ u8 unk_173[9];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ f32 unk_188;
    /* 0x18C */ f32 unk_18C;
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ f32 unk_194;
    /* 0x198 */ s16 unk_198;
    /* 0x19A */ u8 unk_19A[2];
    /* 0x19C */ f32 unk_19C;
    /* 0x1A0 */ u8 unk_1A0[8];
    /* 0x1A8 */ u8 unk_1A8;
    /* 0x1A9 */ u8 unk_1A9[0xF];
    /* 0x1B8 */ f32 unk_1B8;
    /* 0x1BC */ f32 unk_1BC;
    /* 0x1C0 */ u8 unk_1C0[0xC];
    /* 0x1CC */ u8 unk_1CC;
    /* 0x1CD */ u8 unk_1CD;
    /* 0x1CE */ u8 unk_1CE;
    /* 0x1CF */ u8 unk_1CF;
    /* 0x1D0 */ u8 unk_1D0[7];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ u8 unk_1D8;
    /* 0x1D9 */ u8 unk_1D9;
    /* 0x1DA */ u8 unk_1DA;
    /* 0x1DB */ u8 unk_1DB;
    /* 0x1DC */ u8 unk_1DC[0x64];
    /* 0x240 */ M_003FE3D0 *unk_240;
    /* 0x244 */ u8 unk_244[0x11C];
    /* 0x360 */ SoldierBotL20InitView pos;
    /* 0x370 */ u8 unk_370[0x24];
    /* 0x394 */ s32 unk_394;
    /* 0x398 */ u8 unk_398[4];
    /* 0x39C */ s32 unk_39C;
    /* 0x3A0 */ s32 unk_3A0;
    /* 0x3A4 */ s32 unk_3A4;
    /* 0x3A8 */ s32 unk_3A8;
    /* 0x3AC */ s32 unk_3AC;
    /* 0x3B0 */ u8 unk_3B0[4];
    /* 0x3B4 */ f32 unk_3B4;
    /* 0x3B8 */ s16 unk_3B8;
    /* 0x3BA */ u8 unk_3BA[6];
    /* 0x3C0 */ s32 unk_3C0;
    /* 0x3C4 */ u8 unk_3C4[4];
    /* 0x3C8 */ s32 unk_3C8;
    /* 0x3CC */ u8 unk_3CC[0xE];
    /* 0x3DA */ s16 unk_3DA;
    /* 0x3DC */ u8 unk_3DC[0x10];
    /* 0x3EC */ M_003FE3D0 *unk_3EC;
    /* 0x3F0 */ u8 unk_3F0[6];
    /* 0x3F6 */ s16 unk_3F6;
    /* 0x3F8 */ u8 unk_3F8[4];
    /* 0x3FC */ s32 unk_3FC;
} SoldierBotL20InitVars;
extern f32 D_001DF5FC_sda;
__asm__(".extern D_001DF5FC_sda, 4");
extern u8 D_001DF600_sda;
__asm__(".extern D_001DF600_sda, 1");
extern f32 soldier_bot_l20_combat_speed;
__asm__(".extern D_001DF5C0_sda, 4");
extern f32 soldier_bot_l20_combat_accel;
__asm__(".extern D_001DF5C4_sda, 4");
extern f32 soldier_bot_l20_combat_turn_speed;
__asm__(".extern D_001DF5C8_sda, 4");
extern f32 soldier_bot_l20_combat_turn_accel;
__asm__(".extern D_001DF5CC_sda, 4");
extern void walker_set_params(void *, f32, f32, f32, f32);
extern u8 *moby_spawn(s32, s32);
extern void moby_update_bounds(void *);
extern void soldier_bot_l20_pick_mode(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);

static __inline__ void activate_003FE3D0(M_003FE3D0 *a0, SoldierBotL20InitVars *p) {
    a0->unk_98 = 0;
    a0->unk_34 |= 0x41;
    a0->unk_34 &= ~0x1000;
    moby_sounds_stop(a0, 1);
    p->unk_3EC->unk_34 |= 0x41;
    p->unk_3EC->unk_34 &= ~0x1000;
    p->unk_3EC->unk_98 = 0;
    moby_sounds_stop(p->unk_3EC, 1);
}

/* Sets up this moby's movement, health and behavior pvars and spawns its companion moby (class
   0x1610), then picks the starting state from which trigger ids and flags the pvars carry.
   Returns 1 if the companion cannot be spawned (the moby is removed), else 0. */
s32 soldier_bot_l20_init(void *moby_arg) {
    M_003FE3D0 *moby = moby_arg;
    SoldierBotL20InitVars *pvars = *(SoldierBotL20InitVars **)&moby->unk_40[40];
    f32 scale;

    pvars->unk_1A8 = 3;
    pvars->unk_3C0 = (pvars->unk_3C0 * 5 + 2) / 6;
    pvars->unk_170 = 6;
    pvars->unk_171 = 0x10;
    pvars->unk_172 = 0x11;
    pvars->unk_190 = D_001DF5FC_sda * 0.55f;
    pvars->unk_194 = D_001DF5FC_sda * 0.75f;
    pvars->unk_1DB = 0x1B;
    pvars->unk_1CC = 6;
    pvars->unk_1CD = 0xC;
    pvars->unk_1CE = 6;
    pvars->unk_1CF = 0xC;
    pvars->unk_1D7 = 0;
    pvars->unk_1D8 = 0;
    pvars->unk_1D9 = 0;
    pvars->unk_19C = 0.15f;
    pvars->unk_17C = 0.3f;
    pvars->unk_184 = 0.006f;
    pvars->unk_180 = 0.020000001f;
    pvars->unk_188 = 0.026f;
    pvars->unk_18C = 0.00080000004f;
    pvars->unk_1BC = 0.5f;
    pvars->unk_1B8 = 0.1f;
    pvars->unk_78 = D_001DF5FC_sda;
    pvars->unk_70 = D_001DF5FC_sda * 0.55f;
    pvars->unk_74 = D_001DF5FC_sda * 0.25f;
    pvars->unk_7C = D_001DF5FC_sda * 1.75f;
    pvars->unk_80 = 1.6580628f;
    pvars->unk_198 = 0;
    pvars->unk_A0 = 0.34906584f;
    pvars->unk_9C = 0.00392f;
    walker_set_params(moby, soldier_bot_l20_combat_accel * 0.00040000002f, soldier_bot_l20_combat_speed * 0.020000001f,
                      soldier_bot_l20_combat_turn_accel * 0.017453292f * 0.00040000002f, soldier_bot_l20_combat_turn_speed * 0.017453292f * 0.020000001f);
    pvars->unk_58 = 0x14;
    pvars->unk_5A = 0xE;
    if (pvars->unk_34 == 0) {
        pvars->unk_34 = 10;
        pvars->unk_30 = 10.0f;
        pvars->unk_44 = 10;
        pvars->unk_45 = 10;
        pvars->unk_46 = 10;
    }
    pvars->unk_40 = 1.0f;
    pvars->unk_39 = D_001DF600_sda;
    pvars->unk_3E = 1;
    pvars->unk_3EC = (M_003FE3D0 *)moby_spawn(0x1610, 0x80);
    if (pvars->unk_3EC == 0) {
        moby_remove(moby);
        return 1;
    }
    pvars->unk_3EC->moby = moby;
    pvars->unk_3EC->pos = moby->pos;
    pvars->unk_3EC->unk_F0 = moby->unk_F0;
    pvars->unk_3EC->unk_38 = moby->unk_38;
    moby_update_bounds(pvars->unk_3EC);
    pvars->unk_3EC->unk_32 = moby->unk_32;
    pvars->unk_3EC->unk_30 = moby->unk_30;
    pvars->unk_3EC->unk_34 |= 0x100;
    pvars->unk_3EC->pos = moby->pos;
    pvars->unk_3EC->unk_F0 = moby->unk_F0;
    mat3_from_euler_vu0(&pvars->unk_3EC->unk_C0, &pvars->unk_3EC->unk_F0);
    pvars->unk_240 = pvars->unk_3EC;
    pvars->unk_240->unk_7C = 7;
    pvars->unk_3F6 = 1;
    scale = D_001DF5FC_sda;
    moby->unk_2C = moby->unk_24->f24 * scale;
    pvars->unk_3EC->unk_2C = pvars->unk_3EC->unk_24->f24 * scale;
    soldier_bot_l20_pick_mode(moby);
    if (pvars->unk_3B8 != 0) {
        pvars->pos = moby->pos;
        pvars->unk_3B4 = moby->unk_F0.v[2];
        moby_set_state(moby, 7, 4);
        activate_003FE3D0(moby, pvars);
        pvars->unk_3EC->unk_34 |= 2;
        pvars->unk_3EC->unk_34 |= 4;
    } else if (pvars->unk_3A4 != -1) {
        moby_set_state(moby, 3, 4);
        activate_003FE3D0(moby, pvars);
        pvars->unk_3EC->unk_34 |= 2;
        pvars->unk_3EC->unk_34 |= 4;
    } else if (pvars->unk_3A8 != -1) {
        if (pvars->unk_3AC != 0) {
            moby_set_state(moby, 4, 4);
            pvars->unk_3EC->unk_34 |= 2;
            pvars->unk_3EC->unk_34 |= 4;
        } else {
            moby_set_state(moby, 5, 4);
            pvars->unk_39C = 0;
        }
        activate_003FE3D0(moby, pvars);
        pvars->unk_3EC->unk_34 |= 2;
        pvars->unk_3EC->unk_34 |= 4;
    } else {
        moby_set_state(moby, 1, 0);
        soldier_bot_anim_blend(moby, 0, 0, 0);
        if (pvars->unk_3A0 != 0) {
            moby_set_state(moby, 7, 0);
            activate_003FE3D0(moby, pvars);
            pvars->unk_3EC->unk_34 |= 2;
            pvars->unk_3EC->unk_34 |= 4;
        }
    }
    if (pvars->unk_3C8 != 0) {
        activate_003FE3D0(moby, pvars);
        moby_set_state(moby, 7, 4);
        pvars->unk_3EC->unk_34 |= 2;
        pvars->unk_3EC->unk_34 |= 4;
    }
    if (pvars->unk_3DA != 0) {
        pvars->unk_A8 |= 4;
        pvars->unk_78 = 0.7f;
        pvars->unk_7C = 0.7f;
        moby->unk_34 |= 0x100;
        pvars->unk_80 = 12.566371f;
        pvars->unk_A8 |= 1;
    }
    if (pvars->unk_3FC != 0) {
        pvars->unk_394 = 1;
        pvars->unk_1BC = 1.0f;
        pvars->unk_1B8 = 0.2f;
        moby_anim_blend(moby, 0x13, 0, 0);
        moby_anim_blend(pvars->unk_3EC, 2, 0, 0);
        moby_anim_blend(moby, 0x13, 0, 1);
        moby_anim_blend(pvars->unk_3EC, 2, 0, 1);
        pvars->unk_A8 |= 0x404;
    }
    return 0;
}
/* localdecomp:end func_L20_003FE3D0 */

LINKER_REMNANT("asm/levels", func_L20_003FE9B0);
