#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `flutter_piece_update` in src/levels/shared/gameplay/flutter_piece_spawn.c.
 * Constants changed from PAL to NTSC-U: 0.004 -> 0.00277778; 25 -> 30.
 */
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_003004E0 */
typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    u8 padC[0x1C - 0xC];
    s32 unk_1C;
    f32 unk_20;
    s32 unk_24;
    f32 angle;
    f32 unk_2C;
} FlutterPieceVars;

extern f32 flutter_piece_drag_us;
__asm__(".extern D_L01_001DC49C, 4");
extern f32 angle_add_us(f32, f32);
extern s32 timer_tick_us(void *);
extern s32 fast_subtract_rotations_cf(void *);
extern void moby_remove_us(u8 *);

/* Update of a fluttering piece: moves it with drag and gravity up to a top fall speed, spins it
   and swings it side to side. It is removed when its lifetime ends, when its opacity (counted
   down over the last 30 frames) runs out, or when +0x31 is 0. */
void flutter_piece_update_us(struct Moby *o) {
    FlutterPieceVars *g = o->pvar;
    f32 t;

    vec_add_ab(&o->position, &o->position, g);
    g->unk_08 = g->unk_08 - 0.00277777785f;
    g->unk_00 = g->unk_00 * flutter_piece_drag_us;
    g->unk_04 = g->unk_04 * flutter_piece_drag_us;
    if (g->unk_08 < g->unk_20) {
        g->unk_08 = g->unk_20;
    }
    o->rotation.z = angle_add_us(o->rotation.z, g->angle);
    t = angle_add_us(o->rotation.x, g->unk_2C * (f32)g->unk_24);
    o->rotation.x = t;
    if (0.7853982f < fabs_asm(t)) {
        g->unk_24 = -g->unk_24;
    }
    if (timer_tick_us(&g->unk_1C) != 0 || o->in_view == 0) {
        moby_remove_us((u8 *)o);
        return;
    }
    if (g->unk_1C < 30 && fast_subtract_rotations_cf(&o->opacity) != 0) {
        moby_remove_us((u8 *)o);
    }
}
/* localdecomp:end func_L01_003004E0 */
