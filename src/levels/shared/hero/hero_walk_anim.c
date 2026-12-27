#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_walk_anim.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_hero.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/hero_types.h"

/* The pad (through `hero_pad`), as the hero's button checks read it. */

/* localdecomp:start func_L01_005063E8 */
__asm__(".extern D_L01_001DBD50, 4");
__asm__(".extern D_L01_001DBE00, 4");
__asm__(".extern D_L01_001DBE20, 4");
extern f32 hero_disguise_anim_rate_scale;
extern struct HeroWalkSpeedBands hero_walk_speed_bands[] __attribute__((section(".sdata")));
extern s32 hero_walk_keyframe_offsets[][2] __attribute__((section(".sdata")));
extern u8 hero[];
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);

typedef struct {
    u8 pad0[0x170];
    f32 own_speed;                      /* 0x170 */
    u8 pad174[0x1B4 - 0x174];
    f32 speed;                     /* 0x1B4 */
    u8 pad1B8[0x1C0 - 0x1B8];
    s32 count_1C0;                 /* 0x1C0 */
    u8 pad1C4[0x3EE - 0x1C4];
    u8 unk_3EE;                       /* 0x3EE */
    u8 pad3EF[0xC00 - 0x3EF];
    f32 anim_scale;                /* 0xC00 */
    u8 padC04[0x1434 - 0xC04];
    s16 strafe_active;                  /* 0x1434 */
    u8 backpedal;                /* 0x1436 */
    u8 pad1437[0x16B0 - 0x1437];
    s32 camera_mode;               /* 0x16B0 */
    u8 pad16B4[0x25C0 - 0x16B4];
    u8 *moby;                      /* 0x25C0 */
    s32 state;                     /* 0x25C4 */
    s32 substate;                  /* 0x25C8 */
    u8 pad25CC[0x25E4 - 0x25CC];
    u8 body_kind;                       /* 0x25E4 */
} HeroWalkAnim;


/*
 * Sets the hero's walk animation and playback rate from his speed. Body kinds 3 (disguise) and 1
 * (Clank) only scale the rate; strafing backwards plays sequence 20; otherwise the substate picks
 * set-off (sequence 3) or run (4), switching by the speed bands in `hero_walk_speed_bands`.
 */
void hero_walk_anim(void) {
    s32 old_substate;
    if (((HeroWalkAnim *)hero)->body_kind == 3) {
        ((HeroWalkAnim *)hero)->anim_scale = ((HeroWalkAnim *)hero)->own_speed * hero_disguise_anim_rate_scale;
        if (((HeroWalkAnim *)hero)->anim_scale < 0.7f) ((HeroWalkAnim *)hero)->anim_scale = 0.7f;
        return;
    }
    if (((HeroWalkAnim *)hero)->body_kind == 1) {
        ((HeroWalkAnim *)hero)->anim_scale = ((HeroWalkAnim *)hero)->own_speed * 75.0f;
        if (((HeroWalkAnim *)hero)->anim_scale < 0.5f) ((HeroWalkAnim *)hero)->anim_scale = 0.5f;
        return;
    }
    if (((HeroWalkAnim *)hero)->strafe_active != 0 || (((HeroWalkAnim *)hero)->camera_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
        if (((HeroWalkAnim *)hero)->backpedal != 0) {
            if (((HeroWalkAnim *)hero)->moby[0x43] != 20)
                hero_anim_set(20, 0, 9.0f);
            ((HeroWalkAnim *)hero)->anim_scale = ((HeroWalkAnim *)hero)->speed * 5.0f / 6.0f * 25.0f;
            if (((HeroWalkAnim *)hero)->anim_scale < 0.7f) ((HeroWalkAnim *)hero)->anim_scale = 0.7f;
            if (2.2f < ((HeroWalkAnim *)hero)->anim_scale) ((HeroWalkAnim *)hero)->anim_scale = 2.2f;
            return;
        }
    }
    if (((HeroWalkAnim *)hero)->moby[0x43] == 20) {
        hero_anim_set(((HeroWalkAnim *)hero)->substate + 3, 0, 6.0f);
    } else if (((HeroWalkAnim *)hero)->count_1C0 > 3 && ((HeroWalkAnim *)hero)->unk_3EE == 0) {
        f32 speed = ((HeroWalkAnim *)hero)->speed;
        f32 band_start;
        s32 below_band;
        band_start = hero_walk_speed_bands[((HeroWalkAnim *)hero)->substate].start * 0.020000001f;
        below_band = speed < band_start;
        if (below_band || hero_walk_speed_bands[((HeroWalkAnim *)hero)->substate].unk_04 * 0.020000001f < speed) {
            old_substate = ((HeroWalkAnim *)hero)->substate;
            if (below_band) {
                if (speed < band_start) {
                    do {
                        --((HeroWalkAnim *)hero)->substate;
                    } while (speed < hero_walk_speed_bands[((HeroWalkAnim *)hero)->substate].start * 0.020000001f);
                }
            } else {
                while (hero_walk_speed_bands[((HeroWalkAnim *)hero)->substate].unk_04 * 0.020000001f < speed) ((HeroWalkAnim *)hero)->substate++;
            }
            if (((HeroWalkAnim *)hero)->substate < 0) ((HeroWalkAnim *)hero)->substate = 0;
            if (((HeroWalkAnim *)hero)->substate > 1) ((HeroWalkAnim *)hero)->substate = 1;
            if (old_substate != ((HeroWalkAnim *)hero)->substate) {
                struct Moby *moby = ((HeroWalkAnim *)hero)->moby;
                MobyClassSequences *moby_class = (MobyClassSequences *)moby->pclass;
                s32 old_key_count = moby_class->entry[old_substate + 3][0x10];
                s32 new_key_count = moby_class->entry[((HeroWalkAnim *)hero)->substate + 3][0x10];
                /* carry the current keyframe over, scaled to the new sequence's length plus a
                   per-pair offset */
                s32 key_offset = hero_walk_keyframe_offsets[old_substate][((HeroWalkAnim *)hero)->substate];
                hero_anim_set(((HeroWalkAnim *)hero)->substate + 3, (moby->cur_key * new_key_count / old_key_count + key_offset) % new_key_count, 7.0f);
            }
        }
    }
    switch (((HeroWalkAnim *)hero)->substate) {
    case 0:
        ((HeroWalkAnim *)hero)->anim_scale = ((HeroWalkAnim *)hero)->speed * 130.83333f;
        if (((HeroWalkAnim *)hero)->anim_scale < 0.6f) ((HeroWalkAnim *)hero)->anim_scale = 0.6f;
        if (4.0f < ((HeroWalkAnim *)hero)->anim_scale) ((HeroWalkAnim *)hero)->anim_scale = 4.0f;
        break;
    case 1:
        ((HeroWalkAnim *)hero)->anim_scale = ((HeroWalkAnim *)hero)->speed * 10.833333f;
        if (((HeroWalkAnim *)hero)->anim_scale < 0.6f) ((HeroWalkAnim *)hero)->anim_scale = 0.6f;
        if (2.2f < ((HeroWalkAnim *)hero)->anim_scale) ((HeroWalkAnim *)hero)->anim_scale = 2.2f;
        break;
    }
}
/* localdecomp:end func_L01_005063E8 */

/* localdecomp:start func_L01_00506820 */
extern void moby_remove(s32);
/* Removes the moby held at hero +0x1A04, if any, and clears bits 0x41 of the mode flags
   (probably the hidden bits) on the back pack and on Clank on his back. */
void hero_show_back_mobys(void) {
    struct HeroShowBackMobysRatchet *ratchet = hero;
    struct Moby *back_moby;
    if (ratchet->unk_1A04 != 0) {
        moby_remove(ratchet->unk_1A04);
        ratchet->unk_1A04 = 0;
    }
    back_moby = ratchet->unk_12F0;
    if (back_moby != 0) {
        back_moby->mode_flags &= 0xffbe;
    }
    back_moby = ratchet->unk_12F4;
    if (back_moby != 0) {
        back_moby->mode_flags &= 0xffbe;
    }
}
/* localdecomp:end func_L01_00506820 */

/* localdecomp:start func_L01_00506888 */



extern s32 hero_low_health_fidget_cooldown[];
extern HeroWalkAnimHeroFidget hero_fidget_table[];
extern s32 level_current;        /* the level number; no size hint: Ps2EeAs reads it with `lui` */
extern s32 hero_low_health(void);
extern s32 hero_item_in_slot(s32 slot);
extern f32 rand_range(f32 lo, f32 hi);
extern s32 coll_line(void *from, void *to, s32 mask, void *skip, s32 unk);

/* Each idle frame picks a fidget (into *out) to play, or none. */
s32 hero_fidget_pick(s32 *out) {
    struct Hero *ratchet = (struct Hero *)hero;
    s32 ready[20];
    s32 count = 0;
    s32 i;
    f32 total;
    f32 roll;

    if (ratchet->fidget_cooldown != 0) {
        return 0;
    }
    if (hero_low_health()) {
        *out = 3;
        if (hero_low_health_fidget_cooldown[0] != 0) {
            return 0;
        }
        if ((*(u32 *)&ratchet->anim_flags & 2) == 0) {
            return 0;
        }
        if (rand_range(0.0f, 1.0f) < 0.33f) {
            return 1;
        }
        return 0;
    }
    for (i = 0; i < 4; i++) {
        HeroWalkAnimHeroFidget *f = &hero_fidget_table[i];
        s32 item;
        if (f->cooldown_frames != 0) {
            continue;
        }
        {
            /* a mean of 0 turns the fidget off (the 0 is a local so that the loop pass hoists it
               on its first run, ahead of the probe's 8.0, as retail has them) */
            f32 off = 0.0f;
            if (f->mean == off) {
                continue;
            }
        }
        item = hero_item_in_slot(0);
        if (f->hand_item != -1 && f->hand_item != item) {
            continue;
        }
        if (i == 2) {
            vu0_v4 top;
            vu0_v4 origin;
            if (level_current != -1) {
                continue;
            }
            if (((struct Hero *)hero)->hold_type == 2) {
                continue;
            }
            origin = ((struct Hero *)hero)->pickup_point;
            top = ((struct Hero *)hero)->pickup_point;
            top.z = top.z + 8.0f;
            if (coll_line(&origin, &top, 2, ((struct Hero *)hero)->body_moby, 0)) {
                continue;
            }
        }
        if (i == 3) {
            if (((struct Hero *)hero)->prev_state_type != 1) {
                continue;
            }
            if (!(((struct Hero *)hero)->state_timer < 0x2B)) {
                continue;
            }
            if (!(((struct Hero *)hero)->health < 2)) {
                continue;
            }
        }
        ready[count] = i;
        count++;
    }
    if (count == 0) {
        return 0;
    }
    total = 0.0f;
    for (i = 0; i < count; i++) {
        total = total + 1.0f / (f32)(s32)(((HeroWalkAnimHeroFidget *)hero_fidget_table)[ready[i]].mean * 50.0f);
    }
    roll = rand_range(0.0f, 1.0f);
    if (roll < total) {
        for (i = 0; i < count; i++) {
            *out = ready[i];
            total = total - 1.0f / (f32)(s32)(((HeroWalkAnimHeroFidget *)hero_fidget_table)[ready[i]].mean * 50.0f);
            if (total < roll) {
                break;
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00506888 */

/* localdecomp:start func_L01_00506BB0 */
extern void hero_stick_move(s32, f32);
extern void hero_queue_sequence(s32, s32);
extern void vec_clamp_length(void *, f32);
extern s32 hero_idle_sequence(s32);
extern s32 hero_land_run_start_keyframe;
extern struct Pad *hero_pad;
extern s32 pad_button_for(s32, s32);
extern void hero_change_state(s32, s32);

/* Chooses what follows a landed jump from the buttons, the stick, his ground speed and how long
   ago he landed: state 0x2E, crouch, walk, skid or idle. May leave him in the current state. */
void hero_land_transitions(void) {
    ((struct Hero *)hero)->camera_request = 0;
    if (((struct Hero *)hero)->strafe_flag_wade != 0 && 0.010000001f < ((struct Hero *)hero)->speed_own_b) {
        hero_change_state(0x2E, 1);
        return;
    }
    hero_stick_move(0, 1.0f);
    if (hero_pad->held & pad_button_for(8, 0)) {
        hero_change_state(4, 0);
        hero_anim_set(13, 2, -2.0f);
        hero_queue_sequence(3, 18);
        return;
    }
    if (0.3f < ((struct Hero *)hero)->stick_mag && ((struct Hero *)hero)->land_lockout == 0) {
        if (((struct Hero *)hero)->strafe_flag_wade != 0 || ((struct Hero *)hero)->wading != 0) {
            hero_change_state(2, 1);
            return;
        }
        if (((s32 (*)(s32, s32))hero_change_state)(2, 0)) {
            s32 frames = ((struct Hero *)hero)->landed_frames >= 5 ? 12 : 7;
            ((struct Hero *)hero)->substate = 1;
            hero_anim_set(4, hero_land_run_start_keyframe, frames);
            ((struct Hero *)hero)->run_start_blending = 1;
        }
        return;
    }
    if ((0.060000002f < ((struct Hero *)hero)->forward_speed && ((struct Hero *)hero)->landed_frames >= 3)
        || ((struct Hero *)hero)->state == 16) {
        if (((s32 (*)(s32, s32))hero_change_state)(3, 0)) {
            hero_anim_set(5, 0, -1.0f);
            vec_clamp_length(&((struct Hero *)hero)->momentum.x, 0.10000001f);
        }
        return;
    }
    if (((struct Hero *)hero)->landed_frames < 11 && !(*(u32 *)&((struct Hero *)hero)->anim_flags & 2)) {
        return;
    }
    if (!((s32 (*)(s32, s32))hero_change_state)(0, 0)) {
        return;
    }
    if (hero_idle_sequence(0) == 0x4A) {
        hero_anim_set(hero_idle_sequence(0), 0, 12.0f);
        return;
    }
    if (*(u32 *)&((struct Hero *)hero)->anim_flags & 2) {
        hero_anim_set(hero_idle_sequence(0), 0, -2.0f);
    }
}
/* localdecomp:end func_L01_00506BB0 */

/* localdecomp:start func_L01_00506E30 */
extern struct Pad *hero_pad;      /* a sized extern with no hint: Ps2EeAs reads it with `lui` */
extern u8 heli_pack_owned[];
extern s32 hero_flip_window(void);
extern s32 pad_pressed_together(s32, s32, s32, s32, s32);
extern s32 hero_item_in_slot(s32);

/*
 * X from a crouch (or a jump's first frames) starts a jump; the back item says which. The flip and
 * the back-item jumps share one state change (`change`); the standing jump (state 7) has its own,
 * called as the value-returning function it is. With both calls of one type the compiler merges
 * the two tails into one, which retail does not have.
 */
s32 hero_crouch_jump(void) {
    s32 state;
    s32 window;
    u32 crouch_button;
    s32 item;

    if (((struct Hero *)hero)->state == 14) {
        return 0;
    }
    window = hero_flip_window();
    crouch_button = pad_button_for(8, 0);
    if (!((hero_pad->held & crouch_button) != 0 && window > 0
          && pad_pressed_together(pad_button_for(64, 0), 0x1F000, window + 4, window, 0) != 0)) {
        goto rest;
    }
    state = 11;
change:
    hero_change_state(state, 1);
    return 1;
rest:
    if (((struct Hero *)hero)->state_timer < 6) {
        return 0;
    }
    if (pad_pressed_within(pad_button_for(64, 0), 7, 0, 0) == 0) {
        return 0;
    }
    item = hero_item_in_slot(3);
    if (item == 2 && heli_pack_owned[0] != 0 && ((struct Hero *)hero)->pack_moves_locked == 0) {
        if ((2.5f < ((struct Hero *)hero)->wall_height || ((struct Hero *)hero)->wall_normal_pitch < 0.78539819f)
            && 0.7f < ((struct Hero *)hero)->stick_mag
            && 0.018000001f < ((struct Hero *)hero)->forward_speed) {
            state = 10;
            goto change;
        }
    }
    item = hero_item_in_slot(3);
    if (item == 3 && ((struct Hero *)hero)->pack_moves_locked == 0) {
        if (0.7f < ((struct Hero *)hero)->stick_mag
            && (2.5f < ((struct Hero *)hero)->wall_height || ((struct Hero *)hero)->unk_2A4[0] != 0)
            && 0.018000001f < ((struct Hero *)hero)->forward_speed) {
            if (((struct Hero *)hero)->thruster_wait != 0) {
                return 1;
            }
            state = 16;
            goto change;
        }
    }
    item = hero_item_in_slot(3);
    if (item == 3 && ((struct Hero *)hero)->pack_moves_locked == 0) {
        state = 13;
        goto change;
    }
    item = hero_item_in_slot(3);
    if (item == 2 && ((struct Hero *)hero)->pack_moves_locked == 0 && heli_pack_owned[0] != 0) {
        state = 15;
        goto change;
    }
    ((s32 (*)(s32, s32))hero_change_state)(7, 1);
    return 1;
}
/* localdecomp:end func_L01_00506E30 */

/* localdecomp:start func_L01_005070E0 */
extern vu0_v4 coll_hit_point_l01;
/* Returns 1 when there is ground close ahead: with him moving roughly the way he faces and fast
   enough, a collision line 0.75 of his radius ahead hits less than 0.395 above his height and
   less than 1 below it. The walk uses this to avoid starting a fall. Returns 0 in up mode 2. */
s32 hero_ground_ahead(void)
{
    extern f32 fast_atan2(f32,f32);
    extern f32 angle_between(f32,f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    struct Hero *ratchet = (struct Hero *)hero;
    vu0_v4 probe_top, probe_bottom;
    f32 height_difference;
    if (ratchet->gravity_mode == 2) return 0;
    if (ratchet->speed_own_b < ratchet->radius / 17.0f) return 0;
    if (angle_between(fast_atan2(ratchet->vel.x,ratchet->vel.y),ratchet->rot.z) > 0.5235987901687622f) return 0;
    probe_top = ratchet->pos;
    probe_top.x += fast_cos(ratchet->rot.z) * (ratchet->radius * 0.75f);
    probe_top.y += fast_sin(ratchet->rot.z) * (ratchet->radius * 0.75f);
    probe_bottom = probe_top;
    probe_top.z += 0.4950000047683716f;
    probe_bottom.z -= 1.0f;
    if (coll_line(&probe_top,&probe_bottom,2,ratchet->body_moby,0)) {
        height_difference = coll_hit_point_l01.z - ratchet->pos.z;
        if (height_difference < 0.39500001072883606f && height_difference > -1.0f) return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_005070E0 */

/* localdecomp:start func_L01_00507268 */
/* 0xF0 bytes per row; the handle is the row's one field this function reads. */
extern struct WeaponRow weapon_table_l01_00507268[];
extern u8 item_weapon_rows[];
/* The skid's exit while firing a hold-to-fire gun with the arm not raised: enters idle, caps his
   speed at 0.03 and plays the gun's whole-body firing animation. Returns 1 if it did. If the
   hand item is no longer the one firing, it stops firing and returns 0. */
s32 hero_skid_exit(void) {
    extern s32 hero_item_in_slot(s32);
    extern void hero_fire_stop(s32);
    extern void hero_change_state(s32,s32);
    extern void vec_clamp_length(void *,f32);
    extern void hero_anim_set(s32,s32,f32);
    struct Hero *ratchet=(struct Hero *)hero;
    s32 item, fire_anim;
    if(!ratchet->firing) return 0;
    if(!ratchet->firing_held) return 0;
    if(ratchet->gun_points_up) return 0;
    item=hero_item_in_slot(0);
    if(item!=ratchet->unk_2834) {hero_fire_stop(item);return 0;}
    fire_anim=((struct WeaponRow *)weapon_table_l01_00507268)[item_weapon_rows[item]].fire_anim;
    /* The file declares this void; retail tests its result, so call it through a
       returning pointer the way `hero_crouch_jump` does. */
    if(((s32 (*)(s32,s32))hero_change_state)(0,0)) {
        vec_clamp_length(&ratchet->momentum.x,0.030000001f);
        if(0.030000001f<ratchet->speed) ratchet->speed=0.030000001f;
        hero_anim_set(fire_anim,0,9.0f);
        if(ratchet->fire_layers) ratchet->fire_layers_fade=1;
        ratchet->rest_sequence=fire_anim;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00507268 */

/* localdecomp:start func_L01_00507380 */
/*
 * Its float arguments come before the ints in the prototype: same registers either way, but that
 * order gives retail's argument setup.
 */
extern u8 item_flags[];
extern u8 camera_transform[];
extern s32 play_time_ticks;
extern s32 level_current;
extern f32 vec_distance(void *, void *);
extern void *target_search(void *from, f32 range, f32 yaw, f32 cone, f32 rise, s32 cls, s32 flag);

extern LockOnKillRecord usage_records_507380;
extern struct Pad *hero_pad_507380;

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 yaw;
} HeroWalkAnimCam;


/*
 * Holding L2 and R2, a new press picks a target near the middle of the view (else near his
 * facing); the target is dropped beyond 30 u, when a button is let go, or when it dies, and a
 * death is counted Picks the lock-on target through target_search (`target_search`).
 */
void hero_lock_on(void) {
    u32 time;
    u8 *cam;
    unsigned long flag_bits;

    if (((struct Hero *)hero)->item_slots[0].item < 0 || !(((flag_bits = item_flags[((struct Hero *)hero)->item_slots[0].item]) >> 5) & 1)
        || ((struct Hero *)hero)->look_cam_mode == 1) {
        ((struct Hero *)hero)->lockon_target = 0;
        return;
    }
    if (((struct Hero *)hero)->state == 0x31) {
        ((struct Hero *)hero)->lockon_target = 0;
        return;
    }
    if (((struct Hero *)hero)->lockon_target != 0) {
        if (vec_distance((u8 *)&((struct Hero *)hero)->pos,
                          ((LockOnTarget *)((struct Hero *)hero)->lockon_target)->pos) > 30.0f) {
            ((struct Hero *)hero)->lockon_target = 0;
        }
        if ((hero_pad_507380->held & 3) != 3) {
            ((struct Hero *)hero)->lockon_target = 0;
        }
        if (((struct Hero *)hero)->lockon_target == 0) {
            return;
        }
        if ((((LockOnTarget *)((struct Hero *)hero)->lockon_target)->flags & 0x100200000000UL) == 0x100000000000UL) {
            {
                u8 st = ((LockOnTarget *)((struct Hero *)hero)->lockon_target)->state;
                if (st == 0xFE) goto drop;
                if (st == 0xFD) goto drop;
                if (((u8 *)((struct Hero *)hero)->lockon_target)[0x31] != 0) {
                    return;
                }
            }
drop:
        }
        ((struct Hero *)hero)->lockon_target = 0;
        if (usage_records_507380.count < 0xFFFF) {
            usage_records_507380.count++;
        }
        time = (play_time_ticks * 5 + 2) / 6;
        if (usage_records_507380.time < time) {
            usage_records_507380.time = time;
        }
        usage_records_507380.levels |= 1 << level_current;
        usage_records_507380.levels |= 0x80000000;
        return;
    }
    if ((hero_pad_507380->held & 3) != 3) {
        return;
    }
    if ((hero_pad_507380->pressed & 3) == 0) {
        return;
    }
    cam = camera_transform;
    {
        u8 *aim = cam + 0x380;
        f32 yaw = ((HeroWalkAnimCam *)cam)->yaw;
        ((struct Hero *)hero)->lockon_target = target_search(aim, 25.0f, yaw, 0.61086524f, 1.2217305f, 5, 1);
    }
    if (((struct Hero *)hero)->lockon_target == 0) {
        ((struct Hero *)hero)->lockon_target = target_search(hero, 25.0f, ((struct Hero *)hero)->rot.z, 0.61086524f, 1.2217305f, 5, 1);
    }
}
/* localdecomp:end func_L01_00507380 */

LINKER_REMNANT("asm/levels", func_L01_005075D0);

/* localdecomp:start func_L01_005075D8 */
extern s32 message_slots[];
extern s32 help_state[];
extern void timer_tick_short(void *a0);
extern void quick_select_tap_set(void);

/* Triangle pressed opens a 17-frame window; released inside it, asks for a quick switch. */
void hero_quick_switch_button(void) {
    s16 *tap = (u8 *)&((struct Hero *)hero)->quick_switch_tap;
    struct Hero *ratchet = hero;
    s32 state;

    timer_tick_short(&tap[0]);
    timer_tick_short(&tap[1]);
    state = ratchet->state;
    if (state == 0x37 || state == 0x13 || state == 0x15 || state == 0x88 || state == 0x14) {
        return;
    }
    if (ratchet->no_firing != 0) {
        return;
    }
    if (message_slots[0] != 0) {
        return;
    }
    if (help_state[0] != 0 || help_state[9] != -1) {
        return;
    }
    if (hero_pad->pressed & 0x10) {
        ratchet->quick_switch_tap = 17; /* frames */
    }
    if (ratchet->quick_switch_tap != 0 && (hero_pad->raw_released & 0x10)) {
        ratchet->quick_switch_pending = 1;
        quick_select_tap_set();
        if (ratchet->quick_switch_tapped == 0) {
            ratchet->quick_switch_tapped = 17;
        }
    }
}
/* localdecomp:end func_L01_005075D8 */

/* localdecomp:start func_L01_005076D8 */
typedef struct {
    u8 pad0[0x10];
    s32 recent_weapons[1];
} S_503760;

extern S_503760 player_bolts;

/* Moves the first entry of the recent guns list behind the other non-empty ones among its first
   count places. */
void recent_guns_rotate(s32 count) {
    s32 front = player_bolts.recent_weapons[0];
    s32 last_filled = 0;
    s32 i;
    for (i = 1; i < count; i++) {
        if (player_bolts.recent_weapons[i] != 0) {
            player_bolts.recent_weapons[i - 1] = player_bolts.recent_weapons[i];
            last_filled = i;
        }
    }
    player_bolts.recent_weapons[last_filled] = front;
}
/* localdecomp:end func_L01_005076D8 */

/* localdecomp:start func_L01_00507738 */
extern s32 item_ammo[];
extern struct WeaponRow weapon_table_l01[];
extern QuickSwitchRecord usage_records;
extern s32 equipped_gun;
extern s32 item_ammo_owner(s32 arg0);
extern void recent_guns_rotate(s32 n);

/*
 * From the wrench to the equipped gun; otherwise turns the recent guns round among the first three
 * until a gun with ammo leads, and asks to switch to it.
 */
void hero_quick_switch(void) {
    s32 gun;
    s32 first;
    u32 time;

    if (((struct Hero *)hero)->quick_switch_pending == 0) {
        return;
    }
    ((struct Hero *)hero)->quick_switch_pending = 0;
    if (((struct Hero *)hero)->item_slots[0].item != 9) {
        first = player_bolts.recent_weapons[0];
        do {
            recent_guns_rotate(3);
            gun = player_bolts.recent_weapons[0];
            /* rounds left, or a gun that uses none */
            if (item_ammo[gun] != 0) {
                break;
            }
            if ((weapon_table_l01 + item_weapon_rows[gun])->max_ammo == 0) {
                break;
            }
        } while (gun != first);
    } else {
        gun = item_ammo_owner(equipped_gun);
    }
    if (((struct Hero *)hero)->item_slots[0].item == gun) {
        return;
    }
    if (usage_records.quick_switches < 0xFFFF) {
        usage_records.quick_switches++;
    }
    /* the frame counter times 5/6, rounded */
    time = (play_time_ticks * 5 + 2) / 6;
    if (usage_records.quick_switch_time < time) {
        usage_records.quick_switch_time = time;
    }
    usage_records.quick_switch_levels |= 1 << level_current;
    usage_records.quick_switch_levels |= 0x80000000;
    ((struct Hero *)hero)->pending_item_0 = gun;
    ((struct Hero *)hero)->quick_switch_tap = 0;
    ((struct Hero *)hero)->quick_switch_tapped = 0;
}
/* localdecomp:end func_L01_00507738 */

/* localdecomp:start func_L01_005078C0 */
typedef struct {
    u8 unk_00[0x10];
    s32 recent_weapons[8];
} RecentGunsList;
extern s32 item_quick_select_listed(s32);

/* Moves an item to the front of the recent guns list, ignoring the wrench (9), items 22, 30 and
   35, and items that are neither weapons nor found by `item_quick_select_listed`. If it comes from past
   the third place, the last empty gun among the first three is dropped first. */
void recent_guns_push(s32 item) {
    s32 place;
    s32 i;
    if (item == 9 || item == 30 || item == 22 || item == 35) return;
    if (weapon_table_l01[item_weapon_rows[item]].is_weapon == 0 && !item_quick_select_listed(item)) return;
    place = -1;
    for (i = 0; i < 8; i++) {
        if ((*(RecentGunsList *)&player_bolts).recent_weapons[i] == item) {
            place = i;
            break;
        }
    }
    if (place == 0) return;
    if (place >= 3 || place == -1) {
        s32 empty_place = -1;
        s32 j;
        for (j = 2; j >= 0; j--) {
            s32 gun = (*(RecentGunsList *)&player_bolts).recent_weapons[j];
            if (gun != 0 && item_ammo[gun] == 0 && (weapon_table_l01 + item_weapon_rows[gun])->max_ammo != 0) {
                empty_place = j;
                break;
            }
        }
        if (empty_place != -1) {
            for (j = empty_place; j < 7; j++) {
                (*(RecentGunsList *)&player_bolts).recent_weapons[j] = (*(RecentGunsList *)&player_bolts).recent_weapons[j + 1];
                if (place == j + 1) place--;
            }
            (*(RecentGunsList *)&player_bolts).recent_weapons[7] = 0;
        }
    }
    if (place != -1) {
        for (i = place; i < 7; i++) {
            (*(RecentGunsList *)&player_bolts).recent_weapons[i] = (*(RecentGunsList *)&player_bolts).recent_weapons[i + 1];
        }
        (*(RecentGunsList *)&player_bolts).recent_weapons[7] = 0;
    }
    {
        s32 k;
        for (k = 7; k > 0; k--) {
            (*(RecentGunsList *)&player_bolts).recent_weapons[k] = (*(RecentGunsList *)&player_bolts).recent_weapons[k - 1];
        }
    }
    (*(RecentGunsList *)&player_bolts).recent_weapons[0] = item;
}
/* localdecomp:end func_L01_005078C0 */
