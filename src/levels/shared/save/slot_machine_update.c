#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L13_003C4F60 */
extern u8 hero_body_kind[];
extern s32 player_bolts[];
extern u8 sound_slots_base[];
extern f32 slot_machine_reel_accels[] __attribute__((section(".sdata")));
extern f32 slot_machine_reel_decels[] __attribute__((section(".sdata")));
extern f32 slot_machine_reel_max_speeds[] __attribute__((section(".sdata")));
extern void slot_machine_init(void *);
extern void moby_set_state(void *, s32, s32);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern void slot_machine_pick_prize(void *);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern s32 timer_tick(void *);
extern void slot_machine_set_reel_targets(void *);
extern f32 spring_step_scalar(f32 *, f32 *, f32, f32, f32);
extern f32 approach_eased(f32 *, void *, f32, f32, f32, f32);
extern void sound_stop(s32);
extern void slot_machine_pay_out(void *);
extern void slot_machine_explode(void *);
extern void moby_remove(void *);
extern f32 angle_wrap_front(f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);

/* Update of what is probably a slot machine. A hit from damage of class 0x47 (or 0x57 when flag
   0x254 is set) pays 10 bolts and pulls the lever, the three reels then spin and ease to the
   chosen symbols, and the prize is paid out once they settle. Every frame it drives the reel and
   lever joints and the color pulse. */
void slot_machine_update(u8 *moby) {
    u8 *pvars;
    u8 *spin_timer;
    u8 *hit;
    u8 *lever_layer;
    u8 *pulse_phase;
    u8 *sound_slot;
    s32 i;
    s32 sound_id;
    s32 hit_class_or_bolts;
    s32 base_color;
    s32 pulse_color;
    s32 b;
    s32 stop_sound_id;
    f32 *pa;
    f32 *pb;
    f32 *pc;
    f32 *accel_table;
    f32 *decel_table;
    f32 *max_speed_table;
    f32 reel_motion;
    f32 fl;
    f32 ang;

    pvars = *(u8 **)(moby + 0x68);
    *(s32 *)(pvars + 0x254) = hero_body_kind[0] == 1;
    switch (moby[0x20]) {
    case 0:
        slot_machine_init(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        hit = damage_queue_get(moby, 0x10000, 0);
        if (hit != 0 && (hit = *(u8 **)(hit + 0x20)) != 0) {
            hit_class_or_bolts = *(s16 *)(hit + 0xAA);
            if (hit_class_or_bolts == 0x47 || (hit_class_or_bolts == 0x57 && *(s32 *)(pvars + 0x254) != 0)) {
                hit_class_or_bolts = player_bolts[0];
                if (hit_class_or_bolts >= 10) {
                    player_bolts[0] = hit_class_or_bolts - 10;
                    moby_set_state(moby, 2, -1);
                    moby_play_sound(0, 0, moby);
                }
            }
        }
        if (*(s32 *)(pvars + 0x260) != 0) {
            base_color = (pvars[0x266] << 16) | (pvars[0x265] << 8) | pvars[0x264];
            pulse_color = colour_lerp(base_color, 0x80A0A0A0, fast_sin(*(f32 *)(pvars + 0x258)) * 0.35f + 0.35f);
            b = (pulse_color >> 16) & 0xFF;
            moby_set_colour(moby, pulse_color & 0xFF, (pulse_color >> 8) & 0xFF, b);
        }
        break;
    /* Lever pulled: pick the prize and pull the lever down. */
    case 2:
        if (moby_state_entered(moby) != 0) {
            slot_machine_pick_prize(moby);
            *(f32 *)(pvars + 0x21C) = 1.5707964f;
            *(s32 *)(pvars + 0x22C) = 0x25;
            moby_set_colour(moby, pvars[0x264], pvars[0x265], pvars[0x266]);
        }
        angle_approach(pvars + 0x20C, pvars + 0x23C, 0, *(f32 *)(pvars + 0x21C), 0.008377581f, 0.012566371f, 0.62831855f);
        if (timer_tick(pvars + 0x22C) != 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    /* Lever released: the reels spin until they reach their targets. */
    case 3:
        if (moby_state_entered(moby) != 0) {
            *(s32 *)(pvars + 0x21C) = 0;
            slot_machine_set_reel_targets(moby);
            *(s32 *)(pvars + 0x22C) = 0x32;
            sound_id = *(s32 *)(pvars + 0x268);
            if (sound_id == -1 || (sound_slot = sound_slots_base + sound_id * 0x80, *(u8 **)(sound_slot + 0xDC) != moby) || sound_slot[0xD0] == 0) {
                *(s32 *)(pvars + 0x268) = moby_play_sound(1, 4, moby);
            }
        }
        spin_timer = pvars + 0x22C;
        spring_step_scalar((f32 *)(pvars + 0x20C), (f32 *)(pvars + 0x23C), *(f32 *)(pvars + 0x21C), 3.0f, 0.85f);
        reel_motion = 0.0f;
        max_speed_table = slot_machine_reel_max_speeds;
        decel_table = slot_machine_reel_decels;
        accel_table = slot_machine_reel_accels;
        for (i = 0; i < 3; i++) {
            reel_motion += approach_eased((f32 *)(pvars + 0x200) + i, (f32 *)(pvars + 0x230) + i, *((f32 *)(pvars + 0x210) + i), accel_table[i], decel_table[i], max_speed_table[i]);
        }
        if (timer_tick(spin_timer) != 0 && reel_motion < 0.004363323f) {
            stop_sound_id = *(s32 *)(pvars + 0x268);
            if (stop_sound_id != -1) {
                sound_slot = sound_slots_base + stop_sound_id * 0x80;
                if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                    sound_stop(stop_sound_id);
                }
            }
            *(s32 *)(pvars + 0x268) = -1;
            slot_machine_pay_out(moby);
            if (*(s32 *)(pvars + 0x250) != 0) {
                slot_machine_explode(moby);
                moby_remove(moby);
                return;
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    i = 0;
    lever_layer = pvars + 0x180;
    pulse_phase = pvars + 0x258;
    for (; i < 3; i++) {
        f32 x = *(f32 *)(pvars + 0x200 + i * 4);
        if (i == 1) {
            x = -x;
        }
        *(f32 *)(pvars + i * 0x80 + 0x68) = angle_wrap_front(x);
        joint_layer_drive(moby, pvars + i * 0x80, i, 0.25132743f, 0.25132743f);
    }
    *(f32 *)(pvars + 0x1E0) = angle_wrap_front(*(f32 *)(pvars + 0x20C));
    joint_layer_drive(moby, lever_layer, 3, 0.25132743f, 0.25132743f);
    moby_colour_pulse(moby, pulse_phase, 0x80A0A0A0, 0x80505050, *(f32 *)(pvars + 0x25C));
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L13_003C4F60 */
