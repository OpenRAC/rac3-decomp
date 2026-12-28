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
    f32 velocity_x;
    f32 velocity_y;
    f32 velocity_z;
    u8 padC[0x1C - 0xC];
    s32 life_frames;
    f32 min_fall_speed;
    s32 swing_direction;
    f32 angle;
    f32 swing_speed;
} FlutterPieceVars;

extern f32 flutter_piece_drag_us;
__asm__(".extern D_L01_001DC49C, 4");
extern f32 angle_add_us(f32, f32);
extern s32 timer_tick_us(void *);
extern s32 timer_tick_byte(void *);
extern void moby_remove_us(u8 *);

/* Update of a fluttering piece: moves it with drag and gravity up to a top fall speed, spins it
   and swings it side to side. It is removed when its lifetime ends, when its opacity (counted
   down over the last 30 frames) runs out, or when +0x31 is 0. */
void flutter_piece_update_us(struct Moby *o) {
    FlutterPieceVars *g = o->pvar;
    f32 t;

    vec_add_ab(&o->position, &o->position, g);
    g->velocity_z = g->velocity_z - 0.00277777785f;
    g->velocity_x = g->velocity_x * flutter_piece_drag_us;
    g->velocity_y = g->velocity_y * flutter_piece_drag_us;
    if (g->velocity_z < g->min_fall_speed) {
        g->velocity_z = g->min_fall_speed;
    }
    o->rotation.z = angle_add_us(o->rotation.z, g->angle);
    t = angle_add_us(o->rotation.x, g->swing_speed * (f32)g->swing_direction);
    o->rotation.x = t;
    if (DEG_TO_RAD(45.0f) < fabs_asm(t)) {
        g->swing_direction = -g->swing_direction;
    }
    if (timer_tick_us(&g->life_frames) != 0 || o->in_view == 0) {
        moby_remove_us((u8 *)o);
        return;
    }
    if (g->life_frames < 30 && timer_tick_byte(&o->opacity) != 0) {
        moby_remove_us((u8 *)o);
    }
}
/* localdecomp:end func_L01_003004E0 */
