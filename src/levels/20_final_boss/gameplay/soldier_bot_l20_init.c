#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/gameplay/soldier_bot_l20_init.h"

typedef struct { u8 pad0[0x394]; s32 x394; u8 pad1[0x5C]; s16 x3F4; } SoldierBotL20AnimVars;
typedef struct { u8 pad0[0x68]; SoldierBotL20AnimVars *x68; } SoldierBotL20Moby;

/* declared by functions of L20_003FB630.c, which this file was cut from */
extern void soldier_bot_anim_blend(void *, s32, s32, s32);
extern s32 soldier_bot_l20_init(void *);
extern void moby_remove(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);

/* localdecomp:start func_L20_003FE3D0 */
typedef struct { f32 v[4]; } __attribute__((aligned(16))) V_003FE3D0;
typedef struct {
    u8 p0[0x10]; V_003FE3D0 pos; u8 p20[4]; struct { u8 p0[0x24]; f32 f24; } *x24; u8 p28[4]; f32 f2C; u8 b30; u8 p31; u16 h32; u16 h34;
    u8 p36[2]; unsigned long d38; u8 p40[0x3C]; s16 h7C; u8 p7E[0x1A]; s32 x98; u8 p9C[0x1C]; void *xB8;
    u8 pBC[4]; V_003FE3D0 vC0; u8 pD0[0x20]; V_003FE3D0 vF0;
} M_003FE3D0;
typedef struct {
    u8 p0[0x30]; f32 f30; s16 h34; u8 p36[3]; u8 b39; u8 p3A[4]; u8 b3E; u8 p3F;
    f32 f40; u8 b44; u8 b45; u8 b46; u8 p47[0x11]; u8 b58; u8 p59; u8 b5A; u8 p5B[0x15];
    f32 f70; f32 f74; f32 f78; f32 f7C; f32 f80; u8 p84[0x18]; f32 f9C; f32 fA0; u8 pA4[4]; s32 xA8;
    u8 pAC[0xC4]; u8 b170; u8 b171; u8 b172; u8 p173[9]; f32 f17C; f32 f180; f32 f184; f32 f188; f32 f18C;
    f32 f190; f32 f194; s16 h198; u8 p19A[2]; f32 f19C; u8 p1A0[8]; u8 b1A8; u8 p1A9[0xF]; f32 f1B8; f32 f1BC;
    u8 p1C0[0xC]; u8 b1CC; u8 b1CD; u8 b1CE; u8 b1CF; u8 p1D0[7]; u8 b1D7; u8 b1D8; u8 b1D9; u8 p1DA; u8 b1DB;
    u8 p1DC[0x64]; M_003FE3D0 *x240; u8 p244[0x11C]; V_003FE3D0 v360; u8 p370[0x24]; s32 x394; u8 p398[4];
    s32 x39C; s32 x3A0; s32 x3A4; s32 x3A8; s32 x3AC; u8 p3B0[4]; f32 f3B4; s16 h3B8; u8 p3BA[6]; s32 x3C0;
    u8 p3C4[4]; s32 x3C8; u8 p3CC[0xE]; s16 h3DA; u8 p3DC[0x10]; M_003FE3D0 *x3EC; u8 p3F0[6]; s16 h3F6;
    u8 p3F8[4]; s32 x3FC;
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
    a0->x98 = 0;
    a0->h34 |= 0x41;
    a0->h34 &= ~0x1000;
    moby_sounds_stop(a0, 1);
    p->x3EC->h34 |= 0x41;
    p->x3EC->h34 &= ~0x1000;
    p->x3EC->x98 = 0;
    moby_sounds_stop(p->x3EC, 1);
}

/* Sets up this moby's movement, health and behavior pvars and spawns its companion moby (class
   0x1610), then picks the starting state from which trigger ids and flags the pvars carry.
   Returns 1 if the companion cannot be spawned (the moby is removed), else 0. */
s32 soldier_bot_l20_init(void *moby_arg) {
    M_003FE3D0 *moby = moby_arg;
    SoldierBotL20InitVars *pvars = *(SoldierBotL20InitVars **)((u8 *)moby + 0x68);
    f32 scale;

    pvars->b1A8 = 3;
    pvars->x3C0 = (pvars->x3C0 * 5 + 2) / 6;
    pvars->b170 = 6;
    pvars->b171 = 0x10;
    pvars->b172 = 0x11;
    pvars->f190 = D_001DF5FC_sda * 0.55f;
    pvars->f194 = D_001DF5FC_sda * 0.75f;
    pvars->b1DB = 0x1B;
    pvars->b1CC = 6;
    pvars->b1CD = 0xC;
    pvars->b1CE = 6;
    pvars->b1CF = 0xC;
    pvars->b1D7 = 0;
    pvars->b1D8 = 0;
    pvars->b1D9 = 0;
    pvars->f19C = 0.15f;
    pvars->f17C = 0.3f;
    pvars->f184 = 0.006f;
    pvars->f180 = 0.020000001f;
    pvars->f188 = 0.026f;
    pvars->f18C = 0.00080000004f;
    pvars->f1BC = 0.5f;
    pvars->f1B8 = 0.1f;
    pvars->f78 = D_001DF5FC_sda;
    pvars->f70 = D_001DF5FC_sda * 0.55f;
    pvars->f74 = D_001DF5FC_sda * 0.25f;
    pvars->f7C = D_001DF5FC_sda * 1.75f;
    pvars->f80 = 1.6580628f;
    pvars->h198 = 0;
    pvars->fA0 = 0.34906584f;
    pvars->f9C = 0.00392f;
    walker_set_params(moby, soldier_bot_l20_combat_accel * 0.00040000002f, soldier_bot_l20_combat_speed * 0.020000001f,
                      soldier_bot_l20_combat_turn_accel * 0.017453292f * 0.00040000002f, soldier_bot_l20_combat_turn_speed * 0.017453292f * 0.020000001f);
    pvars->b58 = 0x14;
    pvars->b5A = 0xE;
    if (pvars->h34 == 0) {
        pvars->h34 = 10;
        pvars->f30 = 10.0f;
        pvars->b44 = 10;
        pvars->b45 = 10;
        pvars->b46 = 10;
    }
    pvars->f40 = 1.0f;
    pvars->b39 = D_001DF600_sda;
    pvars->b3E = 1;
    pvars->x3EC = (M_003FE3D0 *)moby_spawn(0x1610, 0x80);
    if (pvars->x3EC == 0) {
        moby_remove(moby);
        return 1;
    }
    pvars->x3EC->xB8 = moby;
    pvars->x3EC->pos = moby->pos;
    pvars->x3EC->vF0 = moby->vF0;
    pvars->x3EC->d38 = moby->d38;
    moby_update_bounds(pvars->x3EC);
    pvars->x3EC->h32 = moby->h32;
    pvars->x3EC->b30 = moby->b30;
    pvars->x3EC->h34 |= 0x100;
    pvars->x3EC->pos = moby->pos;
    pvars->x3EC->vF0 = moby->vF0;
    mat3_from_euler_vu0(&pvars->x3EC->vC0, &pvars->x3EC->vF0);
    pvars->x240 = pvars->x3EC;
    pvars->x240->h7C = 7;
    pvars->h3F6 = 1;
    scale = D_001DF5FC_sda;
    moby->f2C = moby->x24->f24 * scale;
    pvars->x3EC->f2C = pvars->x3EC->x24->f24 * scale;
    soldier_bot_l20_pick_mode(moby);
    if (pvars->h3B8 != 0) {
        pvars->v360 = moby->pos;
        pvars->f3B4 = moby->vF0.v[2];
        moby_set_state(moby, 7, 4);
        activate_003FE3D0(moby, pvars);
        pvars->x3EC->h34 |= 2;
        pvars->x3EC->h34 |= 4;
    } else if (pvars->x3A4 != -1) {
        moby_set_state(moby, 3, 4);
        activate_003FE3D0(moby, pvars);
        pvars->x3EC->h34 |= 2;
        pvars->x3EC->h34 |= 4;
    } else if (pvars->x3A8 != -1) {
        if (pvars->x3AC != 0) {
            moby_set_state(moby, 4, 4);
            pvars->x3EC->h34 |= 2;
            pvars->x3EC->h34 |= 4;
        } else {
            moby_set_state(moby, 5, 4);
            pvars->x39C = 0;
        }
        activate_003FE3D0(moby, pvars);
        pvars->x3EC->h34 |= 2;
        pvars->x3EC->h34 |= 4;
    } else {
        moby_set_state(moby, 1, 0);
        soldier_bot_anim_blend(moby, 0, 0, 0);
        if (pvars->x3A0 != 0) {
            moby_set_state(moby, 7, 0);
            activate_003FE3D0(moby, pvars);
            pvars->x3EC->h34 |= 2;
            pvars->x3EC->h34 |= 4;
        }
    }
    if (pvars->x3C8 != 0) {
        activate_003FE3D0(moby, pvars);
        moby_set_state(moby, 7, 4);
        pvars->x3EC->h34 |= 2;
        pvars->x3EC->h34 |= 4;
    }
    if (pvars->h3DA != 0) {
        pvars->xA8 |= 4;
        pvars->f78 = 0.7f;
        pvars->f7C = 0.7f;
        moby->h34 |= 0x100;
        pvars->f80 = 12.566371f;
        pvars->xA8 |= 1;
    }
    if (pvars->x3FC != 0) {
        pvars->x394 = 1;
        pvars->f1BC = 1.0f;
        pvars->f1B8 = 0.2f;
        moby_anim_blend(moby, 0x13, 0, 0);
        moby_anim_blend(pvars->x3EC, 2, 0, 0);
        moby_anim_blend(moby, 0x13, 0, 1);
        moby_anim_blend(pvars->x3EC, 2, 0, 1);
        pvars->xA8 |= 0x404;
    }
    return 0;
}
/* localdecomp:end func_L20_003FE3D0 */

LINKER_REMNANT("asm/levels", func_L20_003FE9B0);
