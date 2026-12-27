#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L01_004A93C0 */

extern struct Hero hero_us;
extern ShipSequenceState D_0016C580;
extern s32 D_L01_001D673C_004A93C0_b;
extern s32 D_L01_001D673C_004A93C0;
__asm__(".extern D_L01_001D673C_004A93C0, 4");
extern u8 camera_setting_us[];

extern void stream_resume_us(void);
extern void hero_update_item_visibility(void);
extern void hero_change_to_idle(s32);
extern void hero_walk_in_from_behind(void);
extern void screen_fade_in_start(s32, f32);
extern void pad_history_clear(s32);
extern f32 angle_add_us(f32, f32);
extern void hero_teleport(void *, void *, s32, s32);

/*
 * Puts the hero back after the departure sequence: at the saved spot (two facings are tried,
 * chosen by the camera setting), or idle when the sequence's halfword is set; then resets the
 * camera and pad history.
 */
void ship_sequence_hero_restore_us(void) {
    vu0_v4 pos;
    u8 *a;
    ShipSequenceState *s;
    u8 m;

    stream_resume_us();
    hero_us.look_cam_ready = 0;
    hero_update_item_visibility();
    s = &D_0016C580;
    if (s->unk_2A != 0) {
        hero_change_to_idle(1);
        hero_us.look_cam_ready = 0;
        hero_update_item_visibility();
        if (D_L01_001D673C_004A93C0_b == 0) {
            hero_walk_in_from_behind();
        }
        screen_fade_in_start(0, 8.0f);
        pad_history_clear(0);
        return;
    }
    if (D_L01_001D673C_004A93C0 == 0) {
        pos = s->angles;
        m = camera_setting_us[0];
        if (m == 0) {
            a = s->position;
            pos.z = angle_add_us(s->angles.z, -1.08f);
            hero_teleport(a, &pos, 0, 1);
            pos.z = angle_add_us(s->angles.z, 1.22f);
            hero_teleport(a, &pos, 0, 0);
        } else {
            if (m == 2) {
                pos.z = angle_add_us(s->angles.z, -0.15f);
                hero_teleport(s->position, &pos, 0, 1);
            } else {
                pos.z = angle_add_us(s->angles.z, -0.95f);
                hero_teleport(s->position, &pos, 0, 1);
            }
        }
    } else {
        hero_teleport(s->position, &s->angles, 0, 1);
    }
    screen_fade_in_start(0, 8.0f);
    pad_history_clear(0);
}
/* localdecomp:end func_L01_004A93C0 */
