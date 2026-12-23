#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/variants/levels/shared/vehicles/ship_sequence_hero_restore.h"

/* localdecomp:start func_L01_004ACDB0 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004ACDB0;
typedef struct {
    u8 pad0[0x2A];
    s16 h2A;
    u8 pad2C[0x70 - 0x2C];
    u8 b70[0x10];
    V4_004ACDB0 v80;
} ShipSequenceState;
typedef struct {
    u8 pad0[0x25E5];
    u8 b25E5;
} Hero_004ACDB0;

extern Hero_004ACDB0 hero;
extern ShipSequenceState D_0016C580;
extern s32 level_custom_gravity;
extern s32 level_custom_gravity_004ACDB0;
__asm__(".extern D_L01_001D673C_004ACDB0, 4");
extern u8 camera_setting[];

extern void stream_resume(void);
extern void hero_update_item_visibility(void);
extern void hero_change_to_idle(s32);
extern void hero_walk_in_from_behind(void);
extern void screen_fade_in_start(s32, f32);
extern void pad_history_clear(s32);
extern f32 angle_add(f32, f32);
extern void hero_teleport(void *, void *, s32, s32);

/* Puts the hero back after the departure sequence: at the saved spot (two facings are tried,
   chosen by the camera setting), or idle when the sequence's halfword at +0x2A is set; then
   resets the camera and pad history. */
void ship_sequence_hero_restore(void) {
    V4_004ACDB0 facing;
    u8 *spot;
    ShipSequenceState *sequence;
    u8 view_setting;

    stream_resume();
    hero.b25E5 = 0;
    hero_update_item_visibility();
    sequence = &D_0016C580;
    if (sequence->h2A != 0) {
        hero_change_to_idle(1);
        hero.b25E5 = 0;
        hero_update_item_visibility();
        if (level_custom_gravity == 0) {
            hero_walk_in_from_behind();
        }
        screen_fade_in_start(0, 7.0f);
        pad_history_clear(0);
        return;
    }
    if (level_custom_gravity_004ACDB0 == 0) {
        *(u128_t *)&facing = *(u128_t *)&sequence->v80;
        view_setting = camera_setting[0];
        if (view_setting == 0) {
            spot = sequence->b70;
            facing.z = angle_add(sequence->v80.z, -1.08f);
            hero_teleport(spot, &facing, 0, 1);
            facing.z = angle_add(sequence->v80.z, 1.22f);
            hero_teleport(spot, &facing, 0, 0);
        } else {
            if (view_setting == 2) {
                facing.z = angle_add(sequence->v80.z, -0.15f);
                hero_teleport(sequence->b70, &facing, 0, 1);
            } else {
                facing.z = angle_add(sequence->v80.z, -0.95f);
                hero_teleport(sequence->b70, &facing, 0, 1);
            }
        }
    } else {
        hero_teleport(sequence->b70, &sequence->v80, 0, 1);
    }
    screen_fade_in_start(0, 7.0f);
    pad_history_clear(0);
}
/* localdecomp:end func_L01_004ACDB0 */
