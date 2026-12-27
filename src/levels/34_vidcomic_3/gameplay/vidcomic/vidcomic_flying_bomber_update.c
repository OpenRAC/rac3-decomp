#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_34.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L34_0034EBE0 */
__asm__(".extern D_L34_001DD700, 4");
extern s32 vidcomic_flying_bomber_anim_blend_frames;
__asm__(".extern D_L34_001DD704, 4");
extern f32 vidcomic_flying_bomber_fire_anim_frame;
__asm__(".extern D_L34_001DD70C, 4");
extern s32 vidcomic_flying_bomber_hit_cooldown_frames;
__asm__(".extern D_L34_001DD710, 4");
extern s32 vidcomic_flying_bomber_shot_color;
__asm__(".extern D_L34_001DD714, 4");
extern f32 vidcomic_flying_bomber_shot_speed;
extern u8 hero_position[];
extern s32 moby_state_entered(struct Moby *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 vidcomic_point_in_view(void *, f32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 anim_frame_reached(void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vidcomic_shot_spawn(struct Moby *, void *, void *, s32, s32, f32);
extern s32 point_in_cuboid(void *, s32, s32);
extern void vidcomic_flying_bomber_upkeep(struct Moby *);
extern void vidcomic_flying_bomber_init(struct Moby *);
extern void vidcomic_flying_bomber_entry_arc(struct Moby *);
extern void vidcomic_flying_bomber_fly_straight(struct Moby *);
extern void vidcomic_flying_bomber_weave(struct Moby *);

/* Update of a flying vid-comic enemy that drops shots straight down. It waits for the hero, then
   either weaves (state 1) or swoops in on a quarter arc (3) and flies straight (2). State 4 is
   the flinch from a hit; 0x42 explodes it, after which it is removed or hidden until its start
   point has left the view and come back. */
void vidcomic_flying_bomber_update(struct Moby *moby) {
    struct VidcomicFlyingBomberVars *pvars = moby->pvar;
    s32 flags;
    f32 progress;
    vu0_v4 down;

    switch (moby->state) {
    case 0x42:
        if (moby_state_entered(moby)) {
            explosion_spawn(&moby->position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.9f, 0.0f, 0.0f, 2.0f,
                              1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby->position = pvars->position;
            flags = pvars->flags;
            pvars->flags = flags & ~4;
            if ((flags & 2) || (((u8)pvars->flags ^ 1) & 1)) {
                moby_remove(moby);
                return;
            }
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
        }
        if (vidcomic_point_in_view(&moby->position, 1.5f) != 0) {
            if (pvars->flags & 1) {
                if (pvars->flags & 4) {
                    struct MobyClass *class_data;
                    moby->mode_flags &= 0xFFBE;
                    class_data = moby->pclass;
                    moby->mode_flags |= class_data->mode_flags & 0x1000;
                    moby->collision = class_data->collision;
                    moby_set_state(moby, 0, -1);
                }
            }
        } else {
            pvars->flags |= 4;
        }
        break;
    case 0:
        vidcomic_flying_bomber_init(moby);
        moby_set_state(moby, 5, -1);
        break;
    case 1:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, (vidcomic_flying_bomber_anim_blend_frames * 5 + 2) / 6);
            }
            pvars->timer = pvars->shot_interval;
            if (moby->prev_state != 4) {
                pvars->counter = 0;
            }
        }
        pvars->counter += 1;
        pvars->progress = (f32)pvars->counter * pvars->unk_70 /
            ((fabs_asm(pvars->unk_78) + fabs_asm(pvars->unk_68)) * 3.1415927f);
        vidcomic_flying_bomber_weave(moby);
        if (pvars->timer == 0) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, (vidcomic_flying_bomber_anim_blend_frames * 5 + 2) / 6);
            } else {
                if (pvars->shot_interval != -1 && anim_frame_reached(moby, vidcomic_flying_bomber_fire_anim_frame)) {
                    vu0_v4 *velocity = &down;
                    qzero(&down);
                    down.z = -1.0f;
                    vec_set_length(velocity, velocity, vidcomic_flying_bomber_shot_speed);
                    vidcomic_shot_spawn(moby, velocity, &moby->position, vidcomic_flying_bomber_shot_color, vidcomic_flying_bomber_shot_color, (f32)pvars->damage);
                }
                if (moby->anim_flags & 2) {
                    pvars->timer = pvars->shot_interval;
                    if (moby->cur_seq != 1) {
                        moby_anim_blend(moby, 1, 0, (vidcomic_flying_bomber_anim_blend_frames * 5 + 2) / 6);
                    }
                }
            }
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, (vidcomic_flying_bomber_anim_blend_frames * 5 + 2) / 6);
            }
            pvars->timer = pvars->shot_interval;
        }
        if (pvars->timer == 0) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, (vidcomic_flying_bomber_anim_blend_frames * 5 + 2) / 6);
            } else {
                if (pvars->shot_interval != -1 && anim_frame_reached(moby, vidcomic_flying_bomber_fire_anim_frame)) {
                    vu0_v4 *velocity = &down;
                    qzero(&down);
                    down.z = -1.0f;
                    vec_set_length(velocity, velocity, vidcomic_flying_bomber_shot_speed);
                    vidcomic_shot_spawn(moby, velocity, &moby->position, vidcomic_flying_bomber_shot_color, vidcomic_flying_bomber_shot_color, (f32)pvars->damage);
                }
                if (moby->anim_flags & 2) {
                    pvars->timer = pvars->shot_interval;
                    if (moby->cur_seq != 1) {
                        moby_anim_blend(moby, 1, 0, (vidcomic_flying_bomber_anim_blend_frames * 5 + 2) / 6);
                    }
                }
            }
        }
        vidcomic_flying_bomber_fly_straight(moby);
        break;
    case 3:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, (vidcomic_flying_bomber_anim_blend_frames * 5 + 2) / 6);
            }
            if (moby->prev_state != 4) {
                pvars->counter = 0;
            }
        }
        pvars->counter += 1;
        progress = pvars->unk_70 * (f32)pvars->counter /
            ((fabs_asm(pvars->unk_68) + fabs_asm(pvars->unk_78)) * 0.7853982f);
        pvars->progress = progress;
        if (1.0f < progress) {
            moby_set_state(moby, 2, -1);
        } else {
            vidcomic_flying_bomber_entry_arc(moby);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, (vidcomic_flying_bomber_anim_blend_frames * 5 + 2) / 6);
            }
            pvars->unk_88 = vidcomic_flying_bomber_hit_cooldown_frames;
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, moby->prev_state, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, (vidcomic_flying_bomber_anim_blend_frames * 5 + 2) / 6);
            }
        }
        if (pvars->cuboid_index != 0 ? point_in_cuboid(hero_position, pvars->cuboid_index, 0)
                                     : vidcomic_point_in_view(&moby->position, 1.5f)) {
            if (pvars->unk_74 != 0) {
                moby_set_state(moby, 1, -1);
            } else {
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    }
    vidcomic_flying_bomber_upkeep(moby);
}
/* localdecomp:end func_L34_0034EBE0 */

/* localdecomp:start func_L34_0034F2E0 */
__asm__(".extern D_L34_001DD708, 4");
extern f32 vidcomic_flying_bomber_contact_radius;
extern s32 timer_tick(void *);
extern void moby_colour_pulse_update(void *, void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern void vidcomic_ball_damage(void *, void *, s32, s32, s32, s32, f32, f32);

/* Common upkeep of the flying enemy: counts down its shot and hit timers, takes damage (state 4,
   or 0x42 when its health runs out), damages whatever it touches and, for respawning ones,
   retires it once it leaves the view. */
void vidcomic_flying_bomber_upkeep(struct Moby *moby) {
    struct VidcomicFlyingBomberVars *pvars = moby->pvar;
    struct MobyHit *hit;
    f32 damage;
    vu0_v4 to_hero;

    if (moby->state != 4 && moby->state != 0x42) {
        timer_tick(&pvars->timer);
        timer_tick(&pvars->unk_88);
    }
    moby_colour_pulse_update(moby, &pvars->pulse);
    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        moby->hit = 0xFF;
        damage = hit->damage;
        if (damage > 0.0f && moby->state != 0x42 && pvars->unk_88 <= 0) {
            pvars->pulse.to[0] = 0xFF;
            pvars->unk_00 -= damage;
            moby_hit_flash_start_front(moby, &pvars->pulse);
            if (pvars->unk_00 <= 0.0f) {
                moby_set_state(moby, 0x42, -1);
            } else {
                moby_set_state(moby, 4, -1);
            }
        }
    }
    if (moby->state != 0x42) {
        vec_sub_ba(&to_hero, hero_position, &moby->position);
        vec_set_length(&to_hero, &to_hero, 1.0f);
        vidcomic_ball_damage(moby, &to_hero, 1, -1, 0, 0, (f32)pvars->damage,
                          vidcomic_flying_bomber_contact_radius * moby->scale / moby->pclass->scale);
        if (moby->state != 0x42 && (pvars->flags & 1) && !vidcomic_point_in_view(&moby->position, 1.5f)) {
            moby_set_state(moby, 0x42, -1);
        }
    }
}
/* localdecomp:end func_L34_0034F2E0 */

/* localdecomp:start func_L34_0034F4B8 */

/* Sets up the flying enemy: saves its start position, clears its timers, converts the shot
   interval from 60 Hz to 50 Hz frames and turns it to face -y. */
void vidcomic_flying_bomber_init(struct Moby *moby) {
    struct VidcomicFlyingBomberVars *pvars = moby->pvar;
    s32 shot_interval = pvars->shot_interval;
    pvars->position = moby->position;
    pvars->unk_88 = 0;
    pvars->timer = 0;
    pvars->shot_interval = (shot_interval * 5 + 2) / 6;
    moby->rotation.z = -1.57079637050628662109375f;
}
/* localdecomp:end func_L34_0034F4B8 */

/* localdecomp:start func_L34_0034F500 */
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* Places the flying enemy on its entry path, a quarter arc from the start point sized by
   pvars+0x68 in x and +0x78 in z, at the progress held in pvars+0x7C. */
void vidcomic_flying_bomber_entry_arc(struct Moby *moby) {
    vu0_v4 offset;
    struct VidcomicFlyingBomberVars *pvars;
    f32 angle;
    f32 cos_angle;
    f32 offset_x;
    qzero(&offset);
    pvars = moby->pvar;
    angle = pvars->progress * 0.5f * 3.14159274f;
    cos_angle = fast_cos(angle);
    offset_x = (1.0f - cos_angle) * pvars->unk_68;
    offset.x = offset_x;
    offset.z = fast_sin(angle) * pvars->unk_78;
    vec_add_ab(&moby->position, &pvars->position, &offset);
}
/* localdecomp:end func_L34_0034F500 */

/* localdecomp:start func_L34_0034F5A0 */
extern s32 coll_line(void *, void *, s32, void *, s32);

/* Moves the flying enemy straight along x at its speed; it explodes (state 0x42) if a wall is in
   the way. */
void vidcomic_flying_bomber_fly_straight(struct Moby *moby) {
    vu0_v4 next_pos;
    struct VidcomicFlyingBomberVars *pvars = moby->pvar;

    qzero(&next_pos);
    *(f32 *)&next_pos = pvars->unk_68;
    vec_set_length(&next_pos, &next_pos, pvars->unk_70);
    vec_add_ba(&next_pos, &moby->position, &next_pos);
    if (coll_line(&moby->position, &next_pos, 2, moby, 0) != 0) {
        moby_set_state(moby, 0x42, -1);
    } else {
        moby->position = next_pos;
    }
}
/* localdecomp:end func_L34_0034F5A0 */

/* localdecomp:start func_L34_0034F630 */
extern f32 angle_wrap_front(f32);

/* Moves the flying enemy along its weaving path: x swings about the start point while z changes
   steadily with progress. It explodes (state 0x42) if a wall is in the way. */
void vidcomic_flying_bomber_weave(struct Moby *moby) {
    f32 next_pos[4];
    u8 *position = &moby->position;
    struct VidcomicFlyingBomberWeaveVars *pvars = moby->pvar;
    f32 progress, swing;
    *(vu0_q *)next_pos = *(vu0_q *)position;
    next_pos[2] = pvars->unk_58 + pvars->unk_78 * pvars->progress;
    progress = pvars->progress;
    swing = fast_cos(angle_wrap_front((progress + progress) * 3.1415927410125732f + 1.5707963705062866f));
    next_pos[0] = pvars->unk_50 + pvars->unk_68 * swing;
    if (coll_line(position, next_pos, 2, moby, 0) != 0) {
        moby_set_state(moby, 0x42, -1);
    } else {
        *(vu0_q *)position = *(vu0_q *)next_pos;
    }
}
/* localdecomp:end func_L34_0034F630 */
