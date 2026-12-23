#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* declared by functions of L01_00374630.c, which this file was cut from */
typedef struct { s32 w[0x2900 / 4]; } HeroWordBlock;
typedef struct OpenRiftMoby OpenRiftMoby;
typedef struct {
    u8 pad0[0x54];
    OpenRiftMoby *w54;
} S_3738B0m;
struct OpenRiftMoby {
    u8 pad0[0x10];
    f32 pos[4];
    u8 pad20[0x68 - 0x20];
    S_3738B0m *p68;
};
extern OpenRiftMoby *open_rifts;

/* localdecomp:start func_L01_003778D0 */
/* Records a rift in the first free of the six open-rift slots; does nothing when all are taken. */
void rift_slot_add(OpenRiftMoby *rift) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if ((&open_rifts)[i] == 0) {
            (&open_rifts)[i] = rift;
            return;
        }
    }
}
/* localdecomp:end func_L01_003778D0 */

/* localdecomp:start func_L01_00377908 */
extern OpenRiftMoby *open_rifts;
/* Returns 1 when all six open-rift slots are in use, else 0. */
s32 rift_slots_full(void) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if (((s32 *)&open_rifts)[i] == 0) return 0;
    }
    return 1;
}
/* localdecomp:end func_L01_00377908 */

/* localdecomp:start func_L01_00377940 */
extern OpenRiftMoby *open_rifts;
extern s32 rand_below(s32 a0);
/* Closes one open rift to free a slot: a random one of the first four, or else the first
   occupied of all six. The rift is put into state 3. Returns 1 if one was closed, 0 if the slots
   were empty. */
s32 rift_slot_evict(void) {
    s32 i;
    u8 *rift;
    i = rand_below(4);
    rift = ((u8 * *)&open_rifts)[i];
    if (rift != 0) {
        rift[32] = 3;
        ((u8 * *)&open_rifts)[i] = 0;
        return 1;
    }
    for (i = 0; i < 6; i++) {
        rift = ((u8 * *)&open_rifts)[i];
        if (rift != 0) {
            rift[32] = 3;
            ((u8 * *)&open_rifts)[i] = 0;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00377940 */

/* localdecomp:start func_L01_003779C8 */
extern OpenRiftMoby *open_rifts;
/* Removes a rift from the open-rift slots. Returns 1 if it was there, else 0. */
int rift_slot_remove(int rift)
{
    int i;
    for (i = 0; i < 6; i++) {
        if (((int *)&open_rifts)[i] == rift) {
            ((int *)&open_rifts)[i] = 0;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003779C8 */

LINKER_REMNANT("asm/levels", func_L01_00377A08);

/* localdecomp:start func_L01_00377A10 */
typedef int u128_377A10 __attribute__((mode(TI)));

typedef struct {
    u128_377A10 dir_pos;   /* 0x00 */
    f32 f10;
    s32 x14;
    f32 width;        /* 0x18 */
    f32 height;       /* 0x1C */
    s32 x20;
    s16 s24;
    s16 life;         /* 0x26 */
    s32 x28;
    f32 size;         /* 0x2C */
    s32 x30;
    u8 pad34[0x54 - 0x34];
    s32 x54;
    void *owner;      /* 0x58 */
    s32 x5c;
    s32 x60;
    s32 x64;
} HoloShieldSpawnVars;

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} HoloShieldMobyClass;

typedef struct {
    u8 pad0[0x10];
    u128_377A10 pos;       /* 0x10 */
    u8 x20;
    u8 pad21[2];
    u8 alpha;         /* 0x23 */
    HoloShieldMobyClass *cls;    /* 0x24 */
    u8 pad28[4];
    f32 scale;        /* 0x2C */
    u8 x30;
    u8 pad31;
    s16 x32;
    u16 flags;        /* 0x34 */
    u8 pad36[0x68 - 0x36];
    HoloShieldSpawnVars *state;  /* 0x68 */
    u8 pad6c[0x98 - 0x6C];
    s32 x98;
    u8 pad9c[0xC0 - 0x9C];
    u128_377A10 rows[4];   /* 0xC0 */
} HoloShieldMoby;

extern u8 *moby_spawn(s32, s32);
extern f32 rand_angle(void);
extern void vec_set_length(f32, void *, void *);
extern s32 projectile_curve_acquire(void *, f32, f32, f32, s32);
extern s32 shield_frames_per_second;
extern s32 level_current;
extern f32 challenge_damage_scales[];
extern u8 item_weapon_rows[];
extern HeroWordBlock hero; /* the hero, as rift_spawn above declares it */

/* holo_shield_spawn: make the shield (class 0x186D) as it leaves the glove */
HoloShieldMoby *holo_shield_spawn(void *owner, u128_377A10 *pos, u128_377A10 *dir, f32 size) {
    HoloShieldMoby *shield = (HoloShieldMoby *)moby_spawn(0x186D, 0x900);
    HoloShieldSpawnVars *vars;
    u128_377A10 *up_row;

    if (shield != 0) {
        shield->x20 = 0;
        shield->x32 = 0xFF;
        shield->x30 = 0xFF;
        vars = shield->state;
        shield->pos = *pos;
        vars->dir_pos = *dir;
        vars->f10 = rand_angle();
        vars->x28 = -1;
        vars->size = size;
        vars->x30 = 25;
        vars->x14 = 0;
        vars->width = 0.05f;
        vars->height = 0.05f;
        if (item_weapon_rows[0xD2] != 0) {
            vars->life = (s16)((f32)shield_frames_per_second * 0.75f * challenge_damage_scales[level_current]);
        } else {
            vars->life = (s16)((f32)shield_frames_per_second * 0.75f);
        }
        vars->x54 = 1;
        if (vars->life == 0) {
            vars->life = 4;
        }
        vars->owner = owner;
        vars->x20 = 0x25;
        vars->x64 = 150;
        vars->s24 = 0;
        up_row = &shield->rows[2];
        shield->scale = shield->cls->scale * 3.25f;
        shield->alpha = 0x14;
        shield->flags |= 0x100;
        shield->rows[3] = *(u128_377A10 *)((u8 *)hero.w[0x25C0 / 4] + 0xF0);
        shield->rows[0] = *(u128_377A10 *)((u8 *)hero.w[0x25C0 / 4] + 0xC0);
        shield->rows[1] = *(u128_377A10 *)((u8 *)hero.w[0x25C0 / 4] + 0xD0);
        shield->rows[2] = *(u128_377A10 *)((u8 *)hero.w[0x25C0 / 4] + 0xE0);
        vec_set_length(vars->width, &shield->rows[1], &shield->rows[1]);
        vec_set_length(vars->height, up_row, up_row);
        vars->x60 = projectile_curve_acquire(shield, 1.0f, 1.0f, 1.0f, 0);
        shield->x98 = 0;
        shield->flags |= 4;
    }
    return shield;
}
/* localdecomp:end func_L01_00377A10 */
