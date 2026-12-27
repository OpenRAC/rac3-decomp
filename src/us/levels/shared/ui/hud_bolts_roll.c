#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_00475EE0 */
/* Adapted from OpenRAC/rac2-decomp, UpdateBoltCounter_pal in src/pal/game/0028ACC0.c (GPL-3.0). */
typedef struct {
    s32 value;
    s32 timer;
    s32 age;
    s16 reserved;
    s16 state;
} HudBoltRow;
typedef struct {
    HudBoltRow rows[2];
    s32 shown;
    s32 base;
    s32 pending;
    s32 active;
    s32 falling;
} HudBoltCounter;
extern HudBoltCounter bolt_counter __asm__("D_L01_001E0440") __attribute__((section(".sdata")));
extern s32 game_mode_current_us;
extern u8 player_bolts_us[];
extern void hud_bolts_set_value_pointer(s32);
extern void hud_bolts_reset(void);
extern void hud_bolts_show_us(s32);

/* Steps the two bolt tallies as the displayed count catches up with Ratchet's balance. */
void hud_bolts_roll_us(void)
{
    HudBoltRow *row;
    s32 index;
    s32 falling;
    s32 previous;
    s32 delta;

    hud_bolts_set_value_pointer((s32)&bolt_counter.shown);
    if (game_mode_current_us == 5 && *(s32 *)player_bolts_us < bolt_counter.shown) {
        hud_bolts_reset();
    } else {
        falling = bolt_counter.falling;
        if (!falling && bolt_counter.active == -1 && *(s32 *)player_bolts_us < bolt_counter.shown) {
            index = bolt_counter.rows[0].state != 0;
            row = &bolt_counter.rows[index];
            falling = 1;
            row->state = falling;
            row->timer = 0;
            row->age = 0;
            row->value = bolt_counter.shown - *(s32 *)player_bolts_us;
            bolt_counter.active = index;
            bolt_counter.falling = falling;
        } else if (!falling && bolt_counter.active == -1 && bolt_counter.shown + bolt_counter.pending < *(s32 *)player_bolts_us) {
            index = bolt_counter.rows[0].state != 0;
            row = &bolt_counter.rows[index];
            row->state = 1;
            row->timer = 0;
            row->age = 0;
            row->value = 0;
            bolt_counter.active = index;
            bolt_counter.falling = 0;
        }
    }
    index = bolt_counter.active;
    if (index != -1) {
        row = &bolt_counter.rows[index];
        if (row->state != 3) {
            previous = row->value;
            if (previous >= 0) {
                row->value = *(s32 *)player_bolts_us - bolt_counter.shown + bolt_counter.pending;
                if (row->value != previous)
                    row->timer = 0;
            }
            row->timer++;
            row->age++;
            if (row->timer >= 61) {
                bolt_counter.pending = row->value;
                bolt_counter.base = bolt_counter.shown;
                row->timer = -1;
                row->state = 3;
            }
        }
    }
    if (index != -1 || bolt_counter.rows[0].state == 3 || bolt_counter.rows[1].state == 3)
        hud_bolts_show_us(180);
    for (index = 0; index < 2; index++) {
        row = &bolt_counter.rows[index];
        switch (row->state) {
        case 1:
            if (row->age >= 15)
                row->state = 2;
            break;
        case 3:
            row->timer++;
            delta = (s32)((f32)bolt_counter.pending / 14.0f);
            bolt_counter.shown += delta;
            row->value -= delta;
            if (bolt_counter.falling ? row->value > 0 : row->value < 0)
                row->value = 0;
            if (row->timer >= 15) {
                if (bolt_counter.shown != bolt_counter.base + bolt_counter.pending)
                    bolt_counter.shown = bolt_counter.base + bolt_counter.pending;
                bolt_counter.pending = 0;
                bolt_counter.active = -1;
                row->state = 0;
                bolt_counter.falling = 0;
            }
            break;
        }
    }
}
/* localdecomp:end func_L01_00475EE0 */
