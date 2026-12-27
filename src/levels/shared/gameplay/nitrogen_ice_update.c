#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "structs/moby.h"
#include "vu0.h"

/* declared by functions of L01_003E1F48.c, which this file was cut from */
extern struct Moby *moby_spawn(s32, s32);

/* localdecomp:start func_L01_003E30B8 */
extern u8 zero_vector[];
extern s32 timer_tick(s32 *);
extern void moby_play_sound(s32, s32, struct Moby *);
extern void crate_debris_spawn(struct Moby *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void moby_remove(struct Moby *);
/* Update of the ice around a frozen enemy: fades in over 30 frames, then counts the same timer
   back down and shatters, playing its sound 0, throwing debris and removing itself. */
void nitrogen_ice_update(struct Moby *ice) {
    s32 *timer;
    timer = ice->pvar;
    if (ice->state == 0) {
        timer[0]++;
        ice->opacity = timer[0] * 2;
        if (timer[0] >= 30) {
            ice->state = 1;
        }
    } else if (ice->state == 1) {
        if (timer_tick(timer) != 0) {
            moby_play_sound(0, 0, ice);
            crate_debris_spawn(ice, 63, zero_vector, 255, 300, 0, 0, 35, 0, 3, 1.5f, 3.0f, 1.5f, 3.0f, -1.0f, -1.0f, 1.0f, 1.0f);
            moby_remove(ice);
        }
    }
}
/* localdecomp:end func_L01_003E30B8 */

/* localdecomp:start func_L01_003E31A8 */
typedef struct {
    u8 pad_0[0x24];
    f32 scale;                 /* 0x24: the class's scale */
} IceMobyClass;
typedef struct {
    u8 pad_0[0x10];
    vu0_q position;      /* 0x10 */
    s8 state;                  /* 0x20 */
    u8 pad_21[0x23 - 0x21];
    u8 opacity;                /* 0x23 */
    IceMobyClass *pclass;  /* 0x24 */
    u8 pad_28[0x2C - 0x28];
    f32 scale;                 /* 0x2C */
    u8 update_dist;
    u8 in_view;
    u16 draw_dist;
    u16 mode_flags;            /* 0x34: 0x100 draw the matrix at +0xC0 as set */
    u8 pad_36[0x68 - 0x36];
    s32 *vars;                 /* 0x68 */
    u8 pad_6C[0xC0 - 0x6C];
    vu0_q matrix[3];     /* 0xC0 */
    vu0_q rotation;      /* 0xF0 */
} IceBlockMoby;
typedef struct {
    u8 pad_0[0x10];
    f32 size;                  /* 0x10 */
} IceEnemyDamageRecord;

/* It returns a value (unused here): as a `void` callee the flags' `ori` is scheduled one
   place earlier than retail has it. */
extern s32 target_mark_draw(vu0_q *at, IceBlockMoby *target, s32 flag);
extern void vec_set_length(vu0_q *out, vu0_q *in, f32 length);
extern void mat4_from_mat3(vu0_q *out, vu0_q *matrix);
extern void matrix_to_angles(vu0_q *in, vu0_q *angles);
extern IceEnemyDamageRecord *moby_damage_record(IceBlockMoby *moby);
extern void moby_update_bounds(IceBlockMoby *moby);

/*
 * Sets a block of class 0x1E52 on a frozen enemy's middle at its matrix, 1.5 tall, scaled by the
 * class's size x its damage record's size x 0.75.
 */
IceBlockMoby *ice_block_spawn(IceBlockMoby *enemy) {
    vu0_q middle[1];      /* the target mark's point: the enemy's middle */
    vu0_q turn[4];        /* a matrix made from the block's */
    IceBlockMoby *block = (IceBlockMoby *)moby_spawn(0x1E52, 0x80);

    if (block != 0) {
        IceEnemyDamageRecord *record;
        vu0_q *matrix;
        vu0_q *rotation;

        block->update_dist = 0x7F;
        block->draw_dist = 0x7F;
        block->in_view = 1;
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
