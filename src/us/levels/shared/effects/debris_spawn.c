#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/*
 * NTSC-U version of `debris_spawn`. Constants changed from PAL to NTSC-U: 0.125664 -> 0.10472;
 * 0.251327 -> 0.20944.
 */
extern void moby_update_bounds_us(u8 *a0);

/* localdecomp:start func_L01_00329470 */
typedef struct {
    vu0_q origin;
    f32 unk_10;
    f32 unk_14;
    s16 life;
    s16 life2;
    s16 size;
    s16 unk_1E;
    u32 colours[4];
    s32 kind;
    s32 unk_34;
    s32 unk_38;
    s16 unk_3C;
    s16 unk_3E;
} DebrisVars;
typedef struct {
    u8 unk_00[0x10];
    vu0_q pos;
    u8 unk_20[3];
    u8 unk_23;
    u8 unk_24[8];
    f32 scale;
    u8 unk_30;
    u8 unk_31;
    s16 unk_32;
    u8 unk_34[0x34];
    DebrisVars *vars;
    u8 unk_6C[0xC];
    s32 unk_78;
} Moby_003298C8;
extern Moby_003298C8 *moby_spawn_us(s32, s32);
extern void copy_memory_aligned_us(void *, void *, s32);
extern void moby_set_colour(void *, s32, s32, s32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
/* Spawns a piece of debris (class 0x1A50) at position, moving at velocity, drawn at its class's
   scale times scale and falling at gravity; smoke kind 3 picks one of the three at random;
   smoke_colours 0 gives four greys at alpha 0x2F. Returns the moby or 0. */
u8 *debris_spawn_us(vu0_q *pos, vu0_q *origin, s32 life, s32 kind, s32 a4, s32 a5, void *colours, s32 a7, s16 a8, s16 a9, f32 scale, f32 opacity) {
    Moby_003298C8 *moby = moby_spawn_us(0x1A50, 0x80);
    DebrisVars *vars;
    s32 size;
    if (moby) {
        vars = moby->vars;
        moby->unk_30 = 0xFF;
        moby->unk_32 = 0xFF;
        moby->unk_31 = 1;
        moby->unk_23 = 0x80;
        vars->unk_34 = a4;
        vars->unk_38 = a7;
        moby->scale *= scale;
        vars->unk_3C = a8;
        vars->unk_3E = a9;
        if (colours) copy_memory_aligned_us(vars->colours, colours, 0x10);
        else {
            vars->colours[0] = 0x2FFFFFFF;
            vars->colours[1] = 0x2F808080;
            vars->colours[2] = 0x2FC0C0C0;
            vars->colours[3] = 0x2F404040;
        }
        moby_set_colour(moby, 0x7F, 0x7F, 0x7F);
        moby->pos = *pos;
        vars->origin = *origin;
        vars->unk_10 = rand_range_us(0.104719765f, 0.209439531f);
        vars->unk_14 = rand_range_us(0.104719765f, 0.209439531f);
        vars->life = life;
        vars->life2 = life;
        vars->kind = kind;
        if (kind == 3) vars->kind = rand_below_us(3);
        size = moby->scale * 128.0f;
        vars->unk_1E = opacity * 128.0f;
        vars->size = size;
        moby->unk_78 = a5;
        moby_update_bounds_us((u8 *)moby);
    }
    return (u8 *)moby;
}
/* localdecomp:end func_L01_00329470 */
