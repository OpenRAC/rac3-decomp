#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_17.h"
#include "names/us/levels/shared.h"
#include "pvars/crash_site.h"
#include "structs/hero.h"

#include "vu0.h"
#include "structs/crash_site_records.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/sound.h"
extern s32 moby_play_sound_us(s32, s32, void *);

/* localdecomp:start func_L17_003B20F8 */
extern struct Hero hero_us;
extern s32 level_current_us;
extern s32 D_L17_001D6694_003B20F8;
extern u8 sound_slots_base_us[];
extern s32 level_chunk_is_current_at(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_anim_cut_us(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moving_l17_platform_measure_path();
extern s32 moving_l17_platform_nearer_end();
extern void moving_l17_platform_place_on_path();
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(void *);
extern void sound_stop_us(s32);
extern void moby_record_motion_us(void *, void *, void *, void *);

/* Per-frame update for a patrolling guard moby: tracks an alert counter from the hero's target
 * state, handles sound and visibility, and switches on its state (home, patrol, react) with
 * animations. */
void moving_l17_platform_update_us(struct SoldierLink *self) {
    struct MovingPlatformVars *d = self->unk_68;
    vu0_v4 pos, rot, dp;
    s32 ok, back;

    pos = self->home;
    rot = self->homerot;
    if (level_chunk_is_current_at(&self->home) == 0) return;
    if ((u8 *)hero_us.ground_moby == (u8 *)self && hero_us.ground_frames >= 2 && hero_us.air_frames <= 0) {
        d->ride_count++;
    } else if ((u8 *)hero_us.ground_moby != (u8 *)self && d->ride_count != 0) {
        d->ride_count--;
    }
    if (d->ride_count >= 11) d->ride_count = 10;
    if (level_current_us == 10) {
        if (D_L17_001D6694_003B20F8 == 2) {
            self->collision = 0;
            self->unk_34 = (self->unk_34 | 0x41) & 0xEFFF;
            moby_sounds_stop(self, 1);
        } else {
            self->unk_34 &= 0xFFBE;
            self->unk_34 |= ((struct MovingL17PlatformRecord2 *)self->unk_24)->unk_44 & 0x1000;
            self->collision = ((struct MovingL17PlatformRecord2 *)self->unk_24)->collision;
        }
    }
    switch (self->state) {
    case 0:
        d->unk_6C |= 1;
        d->home = self->home;
        d->homerot = self->homerot;
        d->triggered = 0;
        if (d->start_idle_seq != -1) moby_anim_cut_us(self, d->start_idle_seq, 0);
        d->progress = 0.0f;
        moby_set_state(self, 1, -1);
        moving_l17_platform_measure_path(self);
        break;
    case 1:
        ok = 1;
        if (self->unk_60 & 2) {
            if (d->start_idle_seq != -1) {
                if (self->unk_43 != d->start_idle_seq) moby_anim_blend_us(self, d->start_idle_seq, 0, 5);
                else *(s32 *)&self->unk_48 = 0;
            } else {
                *(s32 *)&self->unk_48 = 0;
            }
        }
        if (d->start_idle_seq != -1 && self->unk_42 != d->start_idle_seq) ok = 0;
        back = moving_l17_platform_nearer_end(self) == 0;
        if (ok && d->triggered == 0) {
            if (moby_is_triggered(self) != 0 || back || d->ride_count >= 10) {
                d->triggered = 1;
                if (d->depart_seq != -1 && self->unk_43 != d->depart_seq) moby_anim_blend_us(self, d->depart_seq, 0, 5);
                moby_set_state(self, 2, -1);
                break;
            }
        }
        if (moby_is_triggered(self) == 0 && d->ride_count == 0) d->triggered = 0;
        break;
    case 2:
        if (moby_state_entered(self) != 0) {
            if (d->sound_loops) d->sound_slot = moby_play_sound_us(d->move_sound, 4, self);
            else moby_play_sound_us(d->move_sound, 0, self);
        }
        d->progress += 1.0f / d->travel_frames;
        moving_l17_platform_place_on_path(self);
        if (self->unk_60 & 2) {
            if (d->end_idle_seq != -1) {
                if (self->unk_43 != d->end_idle_seq) moby_anim_blend_us(self, d->end_idle_seq, 0, 5);
                else *(s32 *)&self->unk_48 = 0;
            } else {
                *(s32 *)&self->unk_48 = 0;
            }
        }
        if (1.0f <= d->progress) {
            if (d->sound_loops) {
                if (d->sound_slot != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)&sound_slots_base_us[d->sound_slot << 7];
                    if (e->owner == self && e->state != 0) sound_stop_us(d->sound_slot);
                }
                d->sound_slot = -1;
            }
            d->progress = 1.0f;
            moby_set_state(self, 3, -1);
        }
        break;
    case 3:
        ok = 1;
        if (self->unk_60 & 2) {
            if (d->end_idle_seq != -1) {
                if (self->unk_43 != d->end_idle_seq) moby_anim_blend_us(self, d->end_idle_seq, 0, 5);
                else *(s32 *)&self->unk_48 = 0;
            } else {
                *(s32 *)&self->unk_48 = 0;
            }
        }
        if (d->end_idle_seq != -1 && self->unk_42 != d->end_idle_seq) ok = 0;
        back = moving_l17_platform_nearer_end(self) == 1;
        if (ok && d->triggered == 0) {
            if (moby_is_triggered(self) != 0 || back || d->ride_count >= 10) {
                d->triggered = 1;
                if (d->return_seq != -1 && self->unk_43 != d->return_seq) moby_anim_blend_us(self, d->return_seq, 0, 5);
                moby_set_state(self, 4, -1);
                break;
            }
        }
        if (moby_is_triggered(self) == 0 && d->ride_count == 0) d->triggered = 0;
        break;
    case 4:
        if (moby_state_entered(self) != 0) {
            if (d->sound_loops) d->sound_slot = moby_play_sound_us(d->move_sound, 4, self);
            else moby_play_sound_us(d->move_sound, 0, self);
        }
        d->progress -= 1.0f / d->travel_frames;
        moving_l17_platform_place_on_path(self);
        if (self->unk_60 & 2) {
            if (d->start_idle_seq != -1) {
                if (self->unk_43 != d->start_idle_seq) moby_anim_blend_us(self, d->start_idle_seq, 0, 5);
                else *(s32 *)&self->unk_48 = 0;
            } else {
                *(s32 *)&self->unk_48 = 0;
            }
        }
        if (d->progress <= 0.0f) {
            if (d->sound_loops) {
                if (d->sound_slot != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)&sound_slots_base_us[d->sound_slot << 7];
                    if (e->owner == self && e->state != 0) sound_stop_us(d->sound_slot);
                }
                d->sound_slot = -1;
            }
            d->progress = 0.0f;
            moby_set_state(self, 1, -1);
        }
        break;
    case 5:
        self->unk_34 |= 2;
        break;
    }
    if (self->state < 5) {
        vec_sub_ba(&dp, &self->home, &pos);
        moby_record_motion_us(&d->unk_00[48], &dp, &rot, &self->homerot);
    }
}
/* localdecomp:end func_L17_003B20F8 */
