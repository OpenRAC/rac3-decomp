#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_save.h"
#include "structs/moby.h"
#include "structs/shared_save_records.h"
#include "structs/sound.h"
#include "structs/save_types.h"

/*
 * NTSC-U version of `slot_machine_update`. Constants changed from PAL to NTSC-U: 37 -> 45;
 * 0.00837758 -> 0.00581776; 0.0125664 -> 0.00872665; 0.628319 -> 0.523599; 50 -> 60; 0.251327 ->
 * 0.174533.
 */
/* localdecomp:start func_L13_003C2D98 */
extern u8 hero_body_kind_us[];
extern s32 player_bolts_us[];
extern u8 sound_slots_base_us[];
extern f32 D_L13_001DEBA0_003C2D98[] __attribute__((section(".sdata")));
extern f32 D_L13_001DEBB0_003C2D98[] __attribute__((section(".sdata")));
extern f32 slot_machine_reel_max_speeds_us[] __attribute__((section(".sdata")));
extern void slot_machine_init_us(void *);
extern void moby_set_state(void *, s32, s32);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern void slot_machine_pick_prize(void *);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern s32 timer_tick_us(void *);
extern void slot_machine_set_reel_targets(void *);
extern f32 spring_step_scalar_us(f32 *, f32 *, f32, f32, f32);
extern f32 approach_eased_us(f32 *, void *, f32, f32, f32, f32);
extern void sound_stop_us(s32);
extern void slot_machine_pay_out(void *);
extern void slot_machine_explode_us(void *);
extern void moby_remove_us(void *);
extern f32 angle_wrap_us(f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);


/* Update of what is probably a slot machine. A hit from damage of class 0x47 (or 0x57 when flag
   0x254 is set) pays 10 bolts and pulls the lever, the three reels then spin and ease to the
   chosen symbols, and the prize is paid out once they settle. Every frame it drives the reel and
   lever joints and the color pulse. */
void slot_machine_update_us(struct Moby *o) {
    struct SlotMachineVars *s;
    u8 *p;
    struct SlotMachineHit *q;
    u8 *q1;
    u8 *q2;
    struct SoundSlot *e;
    s32 i;
    s32 id;
    s32 n;
    s32 c;
    s32 r;
    s32 b;
    s32 id2;
    f32 *pa;
    f32 *pb;
    f32 *pc;
    f32 *ta;
    f32 *tb;
    f32 *tc;
    f32 sum;
    f32 fl;
    f32 ang;

    s = o->pvar;
    s->unk_254 = hero_body_kind_us[0] == 1;
    switch (o->state) {
    case 0:
        slot_machine_init_us(o);
        moby_set_state(o, 1, -1);
        break;
    case 1:
        q = damage_queue_get(o, 0x10000, 0);
        if (q != 0 && (q = q->hit) != 0) {
            n = q->hit_class_or_bolts;
            if (n == 0x47 || (n == 0x57 && s->unk_254 != 0)) {
                n = player_bolts_us[0];
                if (n >= 10) {
                    player_bolts_us[0] = n - 10;
                    moby_set_state(o, 2, -1);
                    moby_play_sound_us(0, 0, o);
                }
            }
        }
        if (s->jackpot_flash != 0) {
            c = (s->unk_266 << 16) | (s->unk_265 << 8) | s->unk_264;
            r = colour_lerp_us(c, 0x80A0A0A0, fast_sin_us(s->angle2) * 0.35f + 0.35f);
            b = (r >> 16) & 0xFF;
            moby_set_colour(o, r & 0xFF, (r >> 8) & 0xFF, b);
        }
        break;
    case 2:
        if (moby_state_entered(o) != 0) {
            slot_machine_pick_prize(o);
            s->slew = DEG_TO_RAD(90.0f);
            s->timer = 0x2D;
            moby_set_colour(o, s->unk_264, s->unk_265, s->unk_266);
        }
        angle_approach(&s->unk_20C, s->rate, 0, s->slew, (DEG_TO_RAD(1200.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(0.5f), DEG_TO_RAD(30.0f));
        if (timer_tick_us(&s->timer) != 0) {
            moby_set_state(o, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(o) != 0) {
            *(s32 *)&s->slew = 0;
            slot_machine_set_reel_targets(o);
            s->timer = 0x3C;
            id = s->sound_id;
            if (id == -1 || (e = sound_slots_base_us + id * 0x80, e->owner != o) || e->state == 0) {
                s->sound_id = moby_play_sound_us(1, 4, o);
            }
        }
        p = &s->timer;
        spring_step_scalar_us(&s->unk_20C, (f32 *)s->rate, s->slew, 3.0f, 0.85f);
        sum = 0.0f;
        tc = slot_machine_reel_max_speeds_us;
        tb = D_L13_001DEBB0_003C2D98;
        ta = D_L13_001DEBA0_003C2D98;
        for (i = 0; i < 3; i++) {
            sum += approach_eased_us((f32 *)&s->unk_1E4[28] + i, (f32 *)s->unk_230 + i, *((f32 *)s->unk_210 + i), ta[i], tb[i], tc[i]);
        }
        if (timer_tick_us(p) != 0 && sum < DEG_TO_RAD(0.25f)) {
            id2 = s->sound_id;
            if (id2 != -1) {
                e = sound_slots_base_us + id2 * 0x80;
                if (e->owner == o && e->state != 0) {
                    sound_stop_us(id2);
                }
            }
            s->sound_id = -1;
            slot_machine_pay_out(o);
            if (s->explode != 0) {
                slot_machine_explode_us(o);
                moby_remove_us(o);
                return;
            }
            moby_set_state(o, 1, -1);
        }
        break;
    }
    i = 0;
    q1 = &s->unk_00[384];
    q2 = &s->angle2;
    for (; i < 3; i++) {
        f32 x = ((f32 *)(&s->unk_1E4[28]))[i];
        if (i == 1) {
            x = -x;
        }
        ((SlotMachineUpdatePvarEntry *)s)[i].angle = angle_wrap_us(x);
        joint_layer_drive(o, (u8 *)s + i * 0x80, i, DEG_TO_RAD(600.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(600.0f) * NTSC_FRAME_TIME);
    }
    s->angle = angle_wrap_us(s->unk_20C);
    joint_layer_drive(o, q1, 3, DEG_TO_RAD(600.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(600.0f) * NTSC_FRAME_TIME);
    moby_colour_pulse(o, q2, 0x80A0A0A0, 0x80505050, s->unk_25C);
    o->hit = 0xFF;
}
/* localdecomp:end func_L13_003C2D98 */
