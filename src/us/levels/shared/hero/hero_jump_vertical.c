#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"
#include "structs/hero.h"
#include "common.h"
#include "structs/sound.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L01_004ED860 */
#include "vu0.h"
extern struct Hero hero_us;
extern u8 heli_pack_owned_us[];
extern u8 sound_slots_base_us[];
extern struct Pad *D_001D52FC_004ED860;
extern void hero_set_up_component(void *, void *, f32);
extern void hero_lower_along_up(void *, void *, f32);
extern f32 hero_up_component(void *);
extern s32 hero_item_in_slot(s32);
extern void hero_loop_sound_start(s32, s32, s32);
extern void sound_stop_us(s32);
extern void hero_point_local_us(void *, f32, f32, f32, s32);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern f32 approach_float_us(f32 *, f32, f32);
extern s32 pad_button_for_us(s32, s32);
extern void hero_offset_up(void *, void *, f32);
/* Vertical motion of the jumping states for one frame: fall speed cap and gravity, the thruster
   or heli-pack high jump, the higher jump while the button is held, the double-jump push and a
   thrust table. */
void hero_jump_vertical_us(void) {
    vu0_v4 delta, end, start;
    f32 speed, dist, cap, len;
    s32 flag, idle;
    s32 id;
    struct SoundSlot *slot;
    HeroThrustTable *seq;

    if (!((hero_us.state == 0x1B && hero_us.state_timer < 4) || (hero_us.state == 0x48 && hero_us.state_timer < 13))) {
        if (hero_us.state_timer < hero_us.jump_push_frames) {
            hero_set_up_component(&hero_us.intended_vel, &hero_us.intended_vel, 0.0f);
            hero_lower_along_up(&hero_us.intended_vel, &hero_us.intended_vel, 0.0133333337f);
        } else if (hero_us.landed_frames) {
            hero_set_up_component(&hero_us.intended_vel, &hero_us.intended_vel, 0.0f);
            hero_lower_along_up(&hero_us.intended_vel, &hero_us.intended_vel, 0.0150000006f);
        } else {
            hero_lower_along_up(&hero_us.intended_vel, &hero_us.intended_vel, hero_us.air_gravity);
            len = hero_up_component(&hero_us.intended_vel);
            if (len < -hero_us.jump_max_fall) len = -hero_us.jump_max_fall;
            hero_set_up_component(&hero_us.intended_vel, &hero_us.intended_vel, len);
        }
    }
    if (hero_us.state == 0xE) {
        speed = 0.116666675f;
        flag = 0;
        if (heli_pack_owned_us[0] != 0 && hero_us.pack_moves_locked == 0) flag = hero_item_in_slot(3) == 3;
        vec_sub_ab(&delta, &hero_us.pos, &hero_us.takeoff_pos);
        dist = hero_up_component(&delta);
        if (flag) {
            if (hero_us.past_jump_apex == 0) {
                hero_loop_sound_start(4, (s32)hero_us.body_moby, 0xD);
            } else {
                id = hero_us.effect;
                if (id != -1) {
                    slot = (struct SoundSlot *)(sound_slots_base_us + id * 128);
                    if (slot->owner == hero_us.body_moby && slot->state) sound_stop_us(id);
                }
                hero_us.effect = -1;
            }
        }
        hero_point_local_us(&start, 0.0f, 0.0f, 1.0f, 1);
        hero_point_local_us(&end, 0.0f, 0.0f, 2.70000005f, 1);
        if (coll_line_us(&start, &end, 2, 0, 0) == 0) {
            if (dist > 2.79999995f) speed *= 0.469999999f;
            else if (dist > 2.20000005f) speed *= 0.699999988f;
        } else {
            if (dist > 2.09999990f) speed *= 0.449999988f;
            else if (dist > 1.70000005f) speed *= 0.699999988f;
        }
        speed *= 1.25f;
        if (hero_us.state_timer < 8) {
            cap = hero_up_component(&hero_us.intended_vel);
            if (cap < speed) approach_float_us(&cap, speed, 0.0416666679f);
            hero_set_up_component(&hero_us.intended_vel, &hero_us.intended_vel, cap);
        }
    } else {
        idle = 0;
        if (hero_us.jump_pending == 0.0f && hero_us.jump_given == 0.0f) idle = 1;
        if ((D_001D52FC_004ED860->held & pad_button_for_us(0x40, 0)) || idle || hero_us.state == 0x12) {
            if (hero_us.jump_height < hero_us.jump_max_height && !(hero_us.jump_up_frames < hero_us.state_timer)) {
                hero_us.jump_height += (hero_us.jump_max_height - hero_us.jump_min_height) / (f32)hero_us.jump_up_frames;
                if (hero_us.jump_max_height < hero_us.jump_height) hero_us.jump_height = hero_us.jump_max_height;
                hero_us.jump_pending += sqrt_asm(2.0f * hero_us.jump_height * hero_us.air_gravity) - hero_us.jump_given - hero_us.jump_pending;
            }
        }
        if (!(hero_us.state_timer < hero_us.jump_push_frames) && 0.0f < hero_us.jump_pending) {
            hero_offset_up(&hero_us.intended_vel, &hero_us.intended_vel, hero_us.jump_pending);
            hero_us.jump_given += hero_us.jump_pending;
            hero_us.jump_pending = 0.0f;
        }
        if (hero_us.velocity_keys_active && !(hero_us.state_timer < hero_us.velocity_keys_start_frame) && hero_us.state_timer < hero_us.velocity_keys_end_frame) {
            seq = &hero_us.velocity_keys_start_frame;
            seq->count++;
            while (seq->idx == -1 || seq->count >= seq->steps[seq->idx].n) {
                seq->idx++;
                seq->count = 0;
                if (seq->steps[seq->idx].unk_00 != -999999.0f) seq->value = seq->steps[seq->idx].unk_00 * 0.000277777785f;
            }
            if (seq->count > 0) seq->value += seq->steps[seq->idx].unk_04 * 0.000277777785f;
            hero_offset_up(&hero_us.intended_vel, &hero_us.intended_vel, seq->value);
        }
    }
}
/* localdecomp:end func_L01_004ED860 */
