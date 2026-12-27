#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "pvars/shared_save.h"
#include "structs/moby.h"
#include "structs/shared_save_records.h"
#include "structs/sound.h"
#include "structs/save_types.h"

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
void slot_machine_update(struct Moby *moby) {
    struct SlotMachineVars *pvars;
    u8 *spin_timer;
    struct SlotMachineHit *hit;
    u8 *lever_layer;
    u8 *pulse_phase;
    struct SoundSlot *sound_slot;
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

    pvars = moby->pvar;
    pvars->unk_254 = hero_body_kind[0] == 1;
    switch (moby->state) {
    case 0:
        slot_machine_init(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        hit = damage_queue_get(moby, 0x10000, 0);
        if (hit != 0 && (hit = hit->hit) != 0) {
            hit_class_or_bolts = hit->hit_class_or_bolts;
            if (hit_class_or_bolts == 0x47 || (hit_class_or_bolts == 0x57 && pvars->unk_254 != 0)) {
                hit_class_or_bolts = player_bolts[0];
                if (hit_class_or_bolts >= 10) {
                    player_bolts[0] = hit_class_or_bolts - 10;
                    moby_set_state(moby, 2, -1);
                    moby_play_sound(0, 0, moby);
                }
            }
        }
        if (pvars->jackpot_flash != 0) {
            base_color = (pvars->unk_266 << 16) | (pvars->unk_265 << 8) | pvars->unk_264;
            pulse_color = colour_lerp(base_color, 0x80A0A0A0, fast_sin(pvars->angle2) * 0.35f + 0.35f);
            b = (pulse_color >> 16) & 0xFF;
            moby_set_colour(moby, pulse_color & 0xFF, (pulse_color >> 8) & 0xFF, b);
        }
        break;
    /* Lever pulled: pick the prize and pull the lever down. */
    case 2:
        if (moby_state_entered(moby) != 0) {
            slot_machine_pick_prize(moby);
            pvars->slew = 1.5707964f;
            pvars->timer = 0x25;
            moby_set_colour(moby, pvars->unk_264, pvars->unk_265, pvars->unk_266);
        }
        angle_approach(&pvars->unk_20C, pvars->rate, 0, pvars->slew, 0.008377581f, 0.012566371f, 0.62831855f);
        if (timer_tick(&pvars->timer) != 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    /* Lever released: the reels spin until they reach their targets. */
    case 3:
        if (moby_state_entered(moby) != 0) {
            *(s32 *)&pvars->slew = 0;
            slot_machine_set_reel_targets(moby);
            pvars->timer = 0x32;
            sound_id = pvars->sound_id;
            if (sound_id == -1 || (sound_slot = sound_slots_base + sound_id * 0x80, sound_slot->owner != moby) || sound_slot->state == 0) {
                pvars->sound_id = moby_play_sound(1, 4, moby);
            }
        }
        spin_timer = &pvars->timer;
        spring_step_scalar(&pvars->unk_20C, (f32 *)pvars->rate, pvars->slew, 3.0f, 0.85f);
        reel_motion = 0.0f;
        max_speed_table = slot_machine_reel_max_speeds;
        decel_table = slot_machine_reel_decels;
        accel_table = slot_machine_reel_accels;
        for (i = 0; i < 3; i++) {
            reel_motion += approach_eased((f32 *)&pvars->unk_1E4[28] + i, (f32 *)pvars->unk_230 + i, *((f32 *)pvars->unk_210 + i), accel_table[i], decel_table[i], max_speed_table[i]);
        }
        if (timer_tick(spin_timer) != 0 && reel_motion < 0.004363323f) {
            stop_sound_id = pvars->sound_id;
            if (stop_sound_id != -1) {
                sound_slot = sound_slots_base + stop_sound_id * 0x80;
                if (sound_slot->owner == moby && sound_slot->state != 0) {
                    sound_stop(stop_sound_id);
                }
            }
            pvars->sound_id = -1;
            slot_machine_pay_out(moby);
            if (pvars->explode != 0) {
                slot_machine_explode(moby);
                moby_remove(moby);
                return;
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    i = 0;
    lever_layer = &pvars->unk_00[384];
    pulse_phase = &pvars->angle2;
    for (; i < 3; i++) {
        f32 x = ((f32 *)(&pvars->unk_1E4[28]))[i];
        if (i == 1) {
            x = -x;
        }
        ((SlotMachineUpdatePvarEntry *)pvars)[i].angle = angle_wrap_front(x);
        joint_layer_drive(moby, (u8 *)pvars + i * 0x80, i, 0.25132743f, 0.25132743f);
    }
    pvars->angle = angle_wrap_front(pvars->unk_20C);
    joint_layer_drive(moby, lever_layer, 3, 0.25132743f, 0.25132743f);
    moby_colour_pulse(moby, pulse_phase, 0x80A0A0A0, 0x80505050, pvars->unk_25C);
    moby->hit = 0xFF;
}
/* localdecomp:end func_L13_003C4F60 */
