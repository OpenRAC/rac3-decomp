#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_hero.h"
#include "structs/hero.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/zeldrin_starport_records.h"
#include "structs/sound.h"
#include "structs/collision_types.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L10_00357550 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 path[0x3C];
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ vu0_v4 home;
    /* 0x80 */ vu0_v4 homerot;
    /* 0x90 */ s32 pathid;
    /* 0x94 */ f32 speed;
    /* 0x98 */ f32 t;
    /* 0x9C */ s16 pathnum;
    /* 0x9E */ u8 startback;
    /* 0x9F */ u8 oneshot;
    /* 0xA0 */ s8 animA;
    /* 0xA1 */ s8 animB;
    /* 0xA2 */ s8 animC;
    /* 0xA3 */ s8 animD;
    /* 0xA4 */ u8 fired;
    /* 0xA5 */ u8 alert;
    /* 0xA6 */ u8 snd;
    /* 0xA7 */ u8 sndloop;
    /* 0xA8 */ s32 sndh;
} AnimatedCuboidPlatformVars;
extern struct Hero hero_us;
extern u8 sound_slots_base_us[];
extern s32 level_chunk_is_current_at(void *);
extern void moby_anim_cut_us(void *, s32, s32);
extern void moby_set_state(s32, s32, s32);
extern void moby_change_class(void *,s32);
extern struct CuboidsStarport *cuboids_starport_us;
extern struct CuboidsStarport *D_L10_001DF400_00357550;
__asm__(".extern D_L10_001DF400, 4");
extern f32 fast_cos_us(f32);
extern void moby_lerp_to_cuboid(void *,void *,void *,s32,f32);
extern s32 platform_hero_side(struct Moby *);

extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern void moby_record_motion_us(void *, void *, void *, void *);

/* Update for an animated platform that travels between its starting pose and a cuboid's pose. It
   plays a separate animation at each end and when leaving it, starts when triggered, when the
   hero is nearer the other end or after he has stood on it for 10 frames, and records its motion
   each frame so that riders are carried. */
void animated_cuboid_platform_update_us(struct Moby *self) {
    struct AnimatedCuboidPlatformVars *d = self->pvar;
    vu0_v4 pos, rot, dp;
    s32 ok, back;

    pos = self->position;
    rot = self->rotation;
    if (level_chunk_is_current_at(&self->position) == 0) return;
    if (hero_us.ground_moby == self && hero_us.ground_frames >= 2 && hero_us.air_frames <= 0) {
        d->ride_frames++;
    } else if (hero_us.ground_moby != self && d->ride_frames != 0) {
        d->ride_frames--;
    }
    if (d->ride_frames >= 11) d->ride_frames = 10;
    switch (self->state) {
    case 0:
        if (d->end_cuboid==-1 && d->start_anim==-1) {
            self->mode_flags|=2;
            moby_set_state(self,6,-1);
            return;
        }
        d->flags |= 1;
        d->home = self->position;
        d->homerot = self->rotation;
        moby_change_class(self,d->new_class);
        d->fired = 0;
        if (d->start_at_end) {
            if (d->end_cuboid!=-1) {
                *(vu0_q *)&self->position=cuboids_starport_us[d->end_cuboid].pos;
                self->rotation=*(vu0_v4 *)&D_L10_001DF400_00357550[d->end_cuboid].rot;
            }
            d->unk_98=1.0f;
            if (d->end_anim!=-1) moby_anim_cut_us(self,d->end_anim,0);
            moby_set_state(self,3,-1);
        } else {
        if (d->start_anim != -1) moby_anim_cut_us(self, d->start_anim, 0);
        d->unk_98 = 0.0f;
        moby_set_state((s32)self, 1, -1);
        }
        break;
    case 1:
        ok = 1;
        if (self->anim_flags & 2) {
            if (d->start_anim != -1) {
                if (self->cur_seq != d->start_anim) moby_anim_blend_us(self, d->start_anim, 0, 5);
                else *(s32 *)&self->anim_speed = 0;
            } else {
                *(s32 *)&self->anim_speed = 0;
            }
        }
        if (d->start_anim != -1 && self->prev_seq != d->start_anim) ok = 0;
        back = platform_hero_side(self) == 0;
        if (ok && d->fired == 0) {
            if (moby_is_triggered(self) != 0 || back || d->ride_frames >= 10) {
                d->fired = 1;
                if (d->leave_start_anim != -1 && self->cur_seq != d->leave_start_anim) moby_anim_blend_us(self, d->leave_start_anim, 0, 5);
                moby_set_state((s32)self, 2, -1);
                break;
            }
        }
        if (moby_is_triggered(self) == 0 && d->ride_frames == 0) d->fired = 0;
        break;
    case 2:
        if (moby_state_entered(self) != 0) {
            if (d->sound_loops) d->sound_slot = moby_play_sound_us(d->sound, 4, self);
            else moby_play_sound_us(d->sound, 0, self);
        }
        d->unk_98 += 1.0f / d->travel_frames;
        if (d->unk_98>1.0f) d->unk_98=1.0f;
        moby_lerp_to_cuboid(self,&d->home,&d->homerot,d->end_cuboid,(1.0f-fast_cos_us(d->unk_98*3.1415927f))*0.5f);
        if (self->anim_flags & 2) {
            if (d->end_anim != -1) {
                if (self->cur_seq != d->end_anim) moby_anim_blend_us(self, d->end_anim, 0, 5);
                else *(s32 *)&self->anim_speed = 0;
            } else {
                *(s32 *)&self->anim_speed = 0;
            }
        }
        if (1.0f <= d->unk_98) {
            if (d->sound_loops) {
                if (d->sound_slot != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)&sound_slots_base_us[d->sound_slot << 7];
                    if (e->owner == self && e->state != 0) sound_stop_us(d->sound_slot);
                }
                d->sound_slot = -1;
            }
            d->unk_98 = 1.0f;
            if (d->one_way) moby_set_state((s32)self,5,-1);
            else moby_set_state((s32)self, 3, -1);
        }
        break;
    case 3:
        ok = 1;
        if (self->anim_flags & 2) {
            if (d->end_anim != -1) {
                if (self->cur_seq != d->end_anim) moby_anim_blend_us(self, d->end_anim, 0, 5);
                else *(s32 *)&self->anim_speed = 0;
            } else {
                *(s32 *)&self->anim_speed = 0;
            }
        }
        if (d->end_anim != -1 && self->prev_seq != d->end_anim) ok = 0;
        back = platform_hero_side(self) == 1;
        if (ok && d->fired == 0) {
            if (moby_is_triggered(self) != 0 || back || d->ride_frames >= 10) {
                d->fired = 1;
                if (d->leave_end_anim != -1 && self->cur_seq != d->leave_end_anim) moby_anim_blend_us(self, d->leave_end_anim, 0, 5);
                moby_set_state((s32)self, 4, -1);
                break;
            }
        }
        if (moby_is_triggered(self) == 0 && d->ride_frames == 0) d->fired = 0;
        break;
    case 4:
        if (moby_state_entered(self) != 0) {
            if (d->sound_loops) d->sound_slot = moby_play_sound_us(d->sound, 4, self);
            else moby_play_sound_us(d->sound, 0, self);
        }
        d->unk_98 -= 1.0f / d->travel_frames;
        if (d->unk_98<0.0f) d->unk_98=0.0f;
        moby_lerp_to_cuboid(self,&d->home,&d->homerot,d->end_cuboid,(1.0f-fast_cos_us(d->unk_98*3.1415927f))*0.5f);
        if (self->anim_flags & 2) {
            if (d->start_anim != -1) {
                if (self->cur_seq != d->start_anim) moby_anim_blend_us(self, d->start_anim, 0, 5);
                else *(s32 *)&self->anim_speed = 0;
            } else {
                *(s32 *)&self->anim_speed = 0;
            }
        }
        if (d->unk_98 <= 0.0f) {
            if (d->sound_loops) {
                if (d->sound_slot != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)&sound_slots_base_us[d->sound_slot << 7];
                    if (e->owner == self && e->state != 0) sound_stop_us(d->sound_slot);
                }
                d->sound_slot = -1;
            }
            d->unk_98 = 0.0f;
            if (d->one_way) moby_set_state((s32)self,5,-1);
            else moby_set_state((s32)self, 1, -1);
        }
        break;
    case 5:
        self->mode_flags |= 2;
        break;
    }
    if (self->state < 5) {
        vec_sub_ba(&dp, &self->position, &pos);
        moby_record_motion_us(&d->unk_00[48], &dp, &rot, &self->rotation);
    }
}
/* localdecomp:end func_L10_00357550 */
