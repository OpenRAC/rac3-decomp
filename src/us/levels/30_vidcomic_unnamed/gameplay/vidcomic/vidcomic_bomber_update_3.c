#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_unnamed.h"
#include "structs/hero.h"
#include "structs/moby.h"

extern void moby_set_state(struct Moby *, s32, s32);
extern f32 hero_position_us[];

/* localdecomp:start func_L30_00341478 */
#include "vu0.h"
__asm__(".extern D_L30_001DCE64, 4");
extern s32 vidcomic_bomber_anim_blend_frames_us;
__asm__(".extern D_L30_001DCE70, 2");
extern s16 vidcomic_bomber_default_health_us;
__asm__(".extern D_L30_001DCE78, 4");
extern f32 vidcomic_bomber_charge_accel_us;
extern u8 D_L30_001D66B0_00341478[8];
extern struct Hero hero_us;
extern s32 moby_state_entered(struct Moby *);
extern void moby_play_sound_us(s32, s32, void *);
extern void moby_remove_us(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 func_L30_0034C9F8_00341478(void *, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void vidcomic_bomber_fall(struct Moby *);
extern s32 vidcomic_bomber_snap_to_ground(struct Moby *);
extern void vidcomic_bomber_burst_us(struct Moby *);
extern f32 vec_distance_us(void *, void *);
extern void vidcomic_ball_damage(struct Moby *, s32, s32, s32, vu0_q *, s32, f32, f32);
extern s32 func_L01_0032FE90_00341478(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void vidcomic_bomber_take_hit(struct Moby *);


/* Update of a vid-comic enemy that patrols, attacks and then rushes the hero, exploding when
   close (state 4). State 0x42 is dead: it returns home and is removed, or hides until its home
   has left the view and come back. */
void vidcomic_bomber_update_us(struct Moby *o) {
    struct VidcomicBomberVars *v = o->pvar;
    s32 flags;

    switch (o->state) {
    case 0x42:
        if (moby_state_entered(o)) {
            o->position = v->position;
            moby_play_sound_us(2, 0, o);
            flags = v->flags;
            v->flags = flags & ~4;
            if ((flags & 2) || (((u8)v->flags ^ 1) & 1)) {
                moby_remove_us(o);
                return;
            }
            o->collision = 0;
            o->mode_flags = (o->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(o, 1);
        }
        if (func_L30_0034C9F8_00341478(&o->position, 1.5f) != 0) {
            flags = v->flags;
            if (flags & 1) {
                if (flags & 4) {
                struct MobyClass *c;
                o->mode_flags &= 0xFFBE;
                c = o->pclass;
                o->mode_flags |= c->mode_flags & 0x1000;
                o->collision = c->collision;
                moby_set_state(o, 0, -1);
                }
            }
        } else {
            v->flags |= 4;
        }
        break;
    case 1:
        if (moby_state_entered(o) && o->cur_seq != 1) {
            moby_anim_blend_us(o, 1, 0, vidcomic_bomber_anim_blend_frames_us);
        }
        vidcomic_bomber_fall(o);
        if (vidcomic_bomber_snap_to_ground(o)) {
            vidcomic_bomber_burst_us(o);
            moby_set_state(o, 3, -1);
        }
        break;
    case 2:
        if (moby_state_entered(o) && o->cur_seq != 5) {
            moby_anim_blend_us(o, 5, 0, vidcomic_bomber_anim_blend_frames_us);
        }
        if (fabs_asm(hero_position_us[0] - o->position.x) <= v->unk_78) {
            moby_set_state(o, 1, -1);
        }
        break;
    case 0:
        if (v->unk_04 <= 0) {
            v->unk_04 = vidcomic_bomber_default_health_us;
        }
        v->pulse.fade_in_frames = 4;
        v->pulse.fade_out_frames = 0xF;
        v->unk_00 = (f32)v->unk_04;
        v->position = o->position;
        v->unk_70 = o->scale * 1.6f / o->pclass->scale;
        v->unk_74 = o->scale * 1.6f / o->pclass->scale;
        v->unk_80 = 0;
        if (v->flags & 2) {
            moby_set_state(o, 5, -1);
        } else {
            qzero(&v->unk_60);
            moby_set_state(o, 2, -1);
        }
        break;
    case 3:
        if (moby_state_entered(o) && o->cur_seq != 2) {
            moby_anim_blend_us(o, 2, 0, vidcomic_bomber_anim_blend_frames_us);
        }
        if (o->anim_flags & 2) {
            moby_set_state(o, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(o) && o->cur_seq != 4) {
            moby_anim_blend_us(o, 4, 0, vidcomic_bomber_anim_blend_frames_us);
        }
        {
            f32 t = v->unk_60.x;
            v->unk_60.x = hero_position_us[0] < o->position.x ? t - vidcomic_bomber_charge_accel_us : t + vidcomic_bomber_charge_accel_us;
        }
        vidcomic_bomber_fall(o);
        if (vec_distance_us(&hero_us.pos, &o->position) < v->unk_7C) {
            vidcomic_ball_damage(o, (s32)D_L30_001D66B0_00341478, 1, -1, 0, 0, (f32)v->damage, v->unk_7C * 1.5f);
            func_L01_0032FE90_00341478(&o->position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, v->unk_7C / 3.0f, 1.0f, 0.0f, 0.0f,
                              1, 1, 0, 0, 1, 1, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_set_state(o, 0x42, -1);
        }
        break;
    case 5:
        moby_state_entered(o);
        moby_set_state(o, 1, -1);
        break;
    }
    vidcomic_bomber_take_hit(o);
}
/* localdecomp:end func_L30_00341478 */
