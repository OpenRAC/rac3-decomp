#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"

/* declared by functions of L01_003E1F48.c, which this file was cut from */
typedef int s128_3E0480 __attribute__((mode(TI)));
typedef struct IceAllocMoby {
    u8 p0[0x10];
    s128_3E0480 x10;
    u8 p20[0x10];
    u8 x30;
    u8 x31;
    u8 p32[2];
    u16 x34;
    u8 p36[0x68 - 0x36];
    void *x68;
    u8 p6C[0xB8 - 0x6C];
    struct IceAllocMoby *xB8;
    u8 pBC[4];
    u8 xC0[0x30];
    s128_3E0480 xF0;
} IceAllocMoby;
extern IceAllocMoby *moby_spawn(s32, s32);

/* localdecomp:start func_L01_003E30B8 */
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 pad21[2];
    u8 f23;
    u8 pad24[68];
    s32 *vars;
} IceBlockUpdateMoby;
extern u8 zero_vector[];
extern s32 timer_tick(s32 *);
extern void moby_play_sound(s32, s32, IceBlockUpdateMoby *);
extern void func_L01_00451FE0(IceBlockUpdateMoby *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void moby_remove(IceBlockUpdateMoby *);
/* Update of the ice around a frozen enemy: fades in over 30 frames, then counts the same timer
   back down and shatters, playing its sound 0, throwing debris and removing itself. */
void func_L01_003E30B8(IceBlockUpdateMoby *ice) {
    s32 *timer;
    timer = ice->vars;
    if (ice->state == 0) {
        timer[0]++;
        ice->f23 = timer[0] * 2;
        if (timer[0] >= 30) {
            ice->state = 1;
        }
    } else if (ice->state == 1) {
        if (timer_tick(timer) != 0) {
            moby_play_sound(0, 0, ice);
            func_L01_00451FE0(ice, 63, zero_vector, 255, 300, 0, 0, 35, 0, 3, 1.5f, 3.0f, 1.5f, 3.0f, -1.0f, -1.0f, 1.0f, 1.0f);
            moby_remove(ice);
        }
    }
}
/* localdecomp:end func_L01_003E30B8 */

/* localdecomp:start func_L01_003E31A8 */
typedef int u128_3E31A8 __attribute__((mode(TI)));
typedef struct {
    u8 pad_0[0x24];
    f32 scale;                 /* 0x24: the class's scale */
} IceMobyClass;
typedef struct {
    u8 pad_0[0x10];
    u128_3E31A8 position;      /* 0x10 */
    s8 state;                  /* 0x20 */
    u8 pad_21[0x23 - 0x21];
    u8 opacity;                /* 0x23 */
    IceMobyClass *pclass;  /* 0x24 */
    u8 pad_28[0x2C - 0x28];
    f32 scale;                 /* 0x2C */
    u8 unk_30;
    u8 unk_31;
    u16 unk_32;
    u16 mode_flags;            /* 0x34: 0x100 draw the matrix at +0xC0 as set */
    u8 pad_36[0x68 - 0x36];
    s32 *vars;                 /* 0x68 */
    u8 pad_6C[0xC0 - 0x6C];
    u128_3E31A8 matrix[3];     /* 0xC0 */
    u128_3E31A8 rotation;      /* 0xF0 */
} IceBlockMoby;
typedef struct {
    u8 pad_0[0x10];
    f32 size;                  /* 0x10 */
} IceEnemyDamageRecord;

/* It returns a value (unused here): as a `void` callee the flags' `ori` is scheduled one
   place earlier than retail has it. */
extern s32 target_mark_draw(u128_3E31A8 *at, IceBlockMoby *target, s32 flag);
extern void vec_set_length(u128_3E31A8 *out, u128_3E31A8 *in, f32 length);
extern void mat4_from_mat3(u128_3E31A8 *out, u128_3E31A8 *matrix);
extern void matrix_to_angles(u128_3E31A8 *in, u128_3E31A8 *angles);
extern IceEnemyDamageRecord *moby_damage_record(IceBlockMoby *moby);
extern void moby_update_bounds(IceBlockMoby *moby);

/* ice_block_spawn: sets a block of class 0x1E52 on a frozen enemy's middle at its matrix,
   1.5 tall, scaled by the class's size x its damage record's size x 0.75 */
IceBlockMoby *ice_block_spawn(IceBlockMoby *enemy) {
    u128_3E31A8 middle[1];      /* the target mark's point: the enemy's middle */
    u128_3E31A8 turn[4];        /* a matrix made from the block's */
    IceBlockMoby *block = (IceBlockMoby *)moby_spawn(0x1E52, 0x80);

    if (block != 0) {
        IceEnemyDamageRecord *record;
        u128_3E31A8 *matrix;
        u128_3E31A8 *rotation;

        block->unk_30 = 0x7F;
        block->unk_32 = 0x7F;
        block->unk_31 = 1;
        block->mode_flags |= 0x100;
        matrix = block->matrix;
        block->opacity = 0;
        rotation = &block->rotation;
        block->vars[0] = 0;
        target_mark_draw(middle, enemy, 0);
        block->position = middle[0];
        block->matrix[0] = enemy->matrix[0];
        block->matrix[1] = enemy->matrix[1];
        block->matrix[2] = enemy->matrix[2];
        vec_set_length(&block->matrix[2], &block->matrix[2], 1.5f);
        block->rotation = block->position;
        mat4_from_mat3(turn, matrix);
        matrix_to_angles(turn, rotation);
        record = moby_damage_record(enemy);
        if (record != 0) {
            block->scale = block->pclass->scale * record->size * 0.75f;
        } else {
            block->scale = block->pclass->scale;
        }
        block->state = 0;
        moby_update_bounds(block);
    }
    return block;
}
/* localdecomp:end func_L01_003E31A8 */

/* localdecomp:start func_L01_003E32E8 */
/* Does nothing. */
void vidcomic_level31_update_stub(void) {

}
/* localdecomp:end func_L01_003E32E8 */

/* localdecomp:start func_L01_003E32F0 */
/* Does nothing. */
void vidcomic_level32_update_stub(void) {

}
/* localdecomp:end func_L01_003E32F0 */
