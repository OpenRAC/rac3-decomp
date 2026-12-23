#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_34.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L34_0034EBE0 */
typedef int u128_t_0034EBE0 __attribute__((mode(TI)));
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
extern s32 moby_state_entered(u8 *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 vidcomic_point_in_view(void *, f32);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 anim_frame_reached(void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vidcomic_shot_spawn(u8 *, void *, void *, s32, s32, f32);
extern s32 point_in_cuboid(void *, s32, s32);
extern void vidcomic_flying_bomber_upkeep(u8 *);
extern void vidcomic_flying_bomber_init(u8 *);
extern void vidcomic_flying_bomber_entry_arc(u8 *);
extern void vidcomic_flying_bomber_fly_straight(u8 *);
extern void vidcomic_flying_bomber_weave(u8 *);

/* Update of a flying vid-comic enemy that drops shots straight down. It waits for the hero, then
   either weaves (state 1) or swoops in on a quarter arc (3) and flies straight (2). State 4 is
   the flinch from a hit; 0x42 explodes it, after which it is removed or hidden until its start
   point has left the view and come back. */
void vidcomic_flying_bomber_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 flags;
    f32 progress;
    vu0_v4 down;

    switch (moby[0x20]) {
    case 0x42:
        if (moby_state_entered(moby)) {
            explosion_spawn(moby + 0x10, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.9f, 0.0f, 0.0f, 2.0f,
                              1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            *(u128_t_0034EBE0 *)(moby + 0x10) = *(u128_t_0034EBE0 *)(pvars + 0x50);
            flags = *(s32 *)(pvars + 0x60);
            *(s32 *)(pvars + 0x60) = flags & ~4;
            if ((flags & 2) || ((pvars[0x60] ^ 1) & 1)) {
                moby_remove(moby);
                return;
            }
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
        }
        if (vidcomic_point_in_view(moby + 0x10, 1.5f) != 0) {
            if (*(s32 *)(pvars + 0x60) & 1) {
                if (*(s32 *)(pvars + 0x60) & 4) {
                    u8 *class_data;
                    *(u16 *)(moby + 0x34) &= 0xFFBE;
                    class_data = *(u8 **)(moby + 0x24);
                    *(u16 *)(moby + 0x34) |= *(u16 *)(class_data + 0x44) & 0x1000;
                    *(s32 *)(moby + 0x98) = *(s32 *)(class_data + 0x10);
                    moby_set_state(moby, 0, -1);
                }
            }
        } else {
            *(s32 *)(pvars + 0x60) |= 4;
        }
        break;
    case 0:
        vidcomic_flying_bomber_init(moby);
        moby_set_state(moby, 5, -1);
        break;
    case 1:
        if (moby_state_entered(moby)) {
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, (vidcomic_flying_bomber_anim_blend_frames * 5 + 2) / 6);
            }
            *(s32 *)(pvars + 0x84) = *(s32 *)(pvars + 0x80);
            if (moby[0x94] != 4) {
                *(s32 *)(pvars + 0x6C) = 0;
            }
        }
        *(s32 *)(pvars + 0x6C) += 1;
        *(f32 *)(pvars + 0x7C) = (f32)*(s32 *)(pvars + 0x6C) * *(f32 *)(pvars + 0x70) /
            ((fabs_asm(*(f32 *)(pvars + 0x78)) + fabs_asm(*(f32 *)(pvars + 0x68))) * 3.1415927f);
        vidcomic_flying_bomber_weave(moby);
        if (*(s32 *)(pvars + 0x84) == 0) {
            if (moby[0x43] != 2) {
                moby_anim_blend(moby, 2, 0, (vidcomic_flying_bomber_anim_blend_frames * 5 + 2) / 6);
            } else {
                if (*(s32 *)(pvars + 0x80) != -1 && anim_frame_reached(moby, vidcomic_flying_bomber_fire_anim_frame)) {
                    vu0_v4 *velocity = &down;
                    qzero(&down);
                    down.z = -1.0f;
                    vec_set_length(velocity, velocity, vidcomic_flying_bomber_shot_speed);
                    vidcomic_shot_spawn(moby, velocity, moby + 0x10, vidcomic_flying_bomber_shot_color, vidcomic_flying_bomber_shot_color, (f32)pvars[0x14]);
                }
                if (moby[0x60] & 2) {
                    *(s32 *)(pvars + 0x84) = *(s32 *)(pvars + 0x80);
                    if (moby[0x43] != 1) {
                        moby_anim_blend(moby, 1, 0, (vidcomic_flying_bomber_anim_blend_frames * 5 + 2) / 6);
                    }
                }
            }
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, (vidcomic_flying_bomber_anim_blend_frames * 5 + 2) / 6);
            }
            *(s32 *)(pvars + 0x84) = *(s32 *)(pvars + 0x80);
        }
        if (*(s32 *)(pvars + 0x84) == 0) {
            if (moby[0x43] != 2) {
                moby_anim_blend(moby, 2, 0, (vidcomic_flying_bomber_anim_blend_frames * 5 + 2) / 6);
            } else {
                if (*(s32 *)(pvars + 0x80) != -1 && anim_frame_reached(moby, vidcomic_flying_bomber_fire_anim_frame)) {
                    vu0_v4 *velocity = &down;
                    qzero(&down);
                    down.z = -1.0f;
                    vec_set_length(velocity, velocity, vidcomic_flying_bomber_shot_speed);
                    vidcomic_shot_spawn(moby, velocity, moby + 0x10, vidcomic_flying_bomber_shot_color, vidcomic_flying_bomber_shot_color, (f32)pvars[0x14]);
                }
                if (moby[0x60] & 2) {
                    *(s32 *)(pvars + 0x84) = *(s32 *)(pvars + 0x80);
                    if (moby[0x43] != 1) {
                        moby_anim_blend(moby, 1, 0, (vidcomic_flying_bomber_anim_blend_frames * 5 + 2) / 6);
                    }
                }
            }
        }
        vidcomic_flying_bomber_fly_straight(moby);
        break;
    case 3:
        if (moby_state_entered(moby)) {
            if (moby[0x43] != 1) {
                moby_anim_blend(moby, 1, 0, (vidcomic_flying_bomber_anim_blend_frames * 5 + 2) / 6);
            }
            if (moby[0x94] != 4) {
                *(s32 *)(pvars + 0x6C) = 0;
            }
        }
        *(s32 *)(pvars + 0x6C) += 1;
        progress = *(f32 *)(pvars + 0x70) * (f32)*(s32 *)(pvars + 0x6C) /
            ((fabs_asm(*(f32 *)(pvars + 0x68)) + fabs_asm(*(f32 *)(pvars + 0x78))) * 0.7853982f);
        *(f32 *)(pvars + 0x7C) = progress;
        if (1.0f < progress) {
            moby_set_state(moby, 2, -1);
        } else {
            vidcomic_flying_bomber_entry_arc(moby);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, (vidcomic_flying_bomber_anim_blend_frames * 5 + 2) / 6);
            }
            *(s32 *)(pvars + 0x88) = vidcomic_flying_bomber_hit_cooldown_frames;
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, moby[0x94], -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, (vidcomic_flying_bomber_anim_blend_frames * 5 + 2) / 6);
            }
        }
        if (*(s32 *)(pvars + 0x64) != 0 ? point_in_cuboid(hero_position, *(s32 *)(pvars + 0x64), 0)
                                     : vidcomic_point_in_view(moby + 0x10, 1.5f)) {
            if (*(s32 *)(pvars + 0x74) != 0) {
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
extern u8 hero_position[];
extern s32 timer_tick(void *);
extern void moby_colour_pulse_update(void *, void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern void moby_set_state(u8 *, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vidcomic_ball_damage(void *, void *, s32, s32, s32, s32, f32, f32);
extern s32 vidcomic_point_in_view(void *, f32);

/* Common upkeep of the flying enemy: counts down its shot and hit timers, takes damage (state 4,
   or 0x42 when its health runs out), damages whatever it touches and, for respawning ones,
   retires it once it leaves the view. */
void vidcomic_flying_bomber_upkeep(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    f32 damage;
    vu0_v4 to_hero;

    if (moby[0x20] != 4 && moby[0x20] != 0x42) {
        timer_tick(pvars + 0x84);
        timer_tick(pvars + 0x88);
    }
    moby_colour_pulse_update(moby, pvars + 0x40);
    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        moby[0xA8] = 0xFF;
        damage = *(f32 *)(hit + 0x2C);
        if (damage > 0.0f && moby[0x20] != 0x42 && *(s32 *)(pvars + 0x88) <= 0) {
            pvars[0x47] = 0xFF;
            *(f32 *)pvars -= damage;
            moby_hit_flash_start_front(moby, pvars + 0x40);
            if (*(f32 *)pvars <= 0.0f) {
                moby_set_state(moby, 0x42, -1);
            } else {
                moby_set_state(moby, 4, -1);
            }
        }
    }
    if (moby[0x20] != 0x42) {
        vec_sub_ba(&to_hero, hero_position, moby + 0x10);
        vec_set_length(&to_hero, &to_hero, 1.0f);
        vidcomic_ball_damage(moby, &to_hero, 1, -1, 0, 0, (f32)pvars[0x14],
                          vidcomic_flying_bomber_contact_radius * *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24));
        if (moby[0x20] != 0x42 && (*(s32 *)(pvars + 0x60) & 1) && !vidcomic_point_in_view(moby + 0x10, 1.5f)) {
            moby_set_state(moby, 0x42, -1);
        }
    }
}
/* localdecomp:end func_L34_0034F2E0 */

/* localdecomp:start func_L34_0034F4B8 */
typedef int u128_t __attribute__((mode(TI)));

/* Sets up the flying enemy: saves its start position, clears its timers, converts the shot
   interval from 60 Hz to 50 Hz frames and turns it to face -y. */
void vidcomic_flying_bomber_init(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 shot_interval = *(s32 *)(pvars + 0x80);
    *(u128_t *)(pvars + 0x50) = *(u128_t *)(moby + 0x10);
    *(s32 *)(pvars + 0x88) = 0;
    *(s32 *)(pvars + 0x84) = 0;
    *(s32 *)(pvars + 0x80) = (shot_interval * 5 + 2) / 6;
    *(f32 *)(moby + 0xF8) = -1.57079637050628662109375f;
}
/* localdecomp:end func_L34_0034F4B8 */

/* localdecomp:start func_L34_0034F500 */
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* Places the flying enemy on its entry path, a quarter arc from the start point sized by
   pvars+0x68 in x and +0x78 in z, at the progress held in pvars+0x7C. */
void vidcomic_flying_bomber_entry_arc(u8 *moby) {
    vu0_v4 offset;
    u8 *pvars;
    f32 angle;
    f32 cos_angle;
    f32 offset_x;
    qzero(&offset);
    pvars = *(u8 **)(moby + 0x68);
    angle = *(f32 *)(pvars + 0x7C) * 0.5f * 3.14159274f;
    cos_angle = fast_cos(angle);
    offset_x = (1.0f - cos_angle) * *(f32 *)(pvars + 0x68);
    offset.x = offset_x;
    offset.z = fast_sin(angle) * *(f32 *)(pvars + 0x78);
    vec_add_ab(moby + 0x10, pvars + 0x50, &offset);
}
/* localdecomp:end func_L34_0034F500 */

/* localdecomp:start func_L34_0034F5A0 */
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void moby_set_state(u8 *, s32, s32);

/* Moves the flying enemy straight along x at its speed; it explodes (state 0x42) if a wall is in
   the way. */
void vidcomic_flying_bomber_fly_straight(u8 *moby) {
    vu0_v4 next_pos;
    u8 *pvars = *(u8 **)(moby + 0x68);

    qzero(&next_pos);
    *(f32 *)&next_pos = *(f32 *)(pvars + 0x68);
    vec_set_length(&next_pos, &next_pos, *(f32 *)(pvars + 0x70));
    vec_add_ba(&next_pos, moby + 0x10, &next_pos);
    if (coll_line(moby + 0x10, &next_pos, 2, moby, 0) != 0) {
        moby_set_state(moby, 0x42, -1);
    } else {
        *(u128_t *)(moby + 0x10) = *(u128_t *)&next_pos;
    }
}
/* localdecomp:end func_L34_0034F5A0 */

/* localdecomp:start func_L34_0034F630 */
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void moby_set_state(u8 *, s32, s32);

/* Moves the flying enemy along its weaving path: x swings about the start point while z changes
   steadily with progress. It explodes (state 0x42) if a wall is in the way. */
void vidcomic_flying_bomber_weave(u8 *moby) {
    f32 next_pos[4];
    u8 *position = moby + 0x10;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 progress, swing;
    *(u128_t *)next_pos = *(u128_t *)position;
    next_pos[2] = *(f32 *)(pvars + 0x58) + *(f32 *)(pvars + 0x78) * *(f32 *)(pvars + 0x7C);
    progress = *(f32 *)(pvars + 0x7C);
    swing = fast_cos(angle_wrap_front((progress + progress) * 3.1415927410125732f + 1.5707963705062866f));
    next_pos[0] = *(f32 *)(pvars + 0x50) + *(f32 *)(pvars + 0x68) * swing;
    if (coll_line(position, next_pos, 2, moby, 0) != 0) {
        moby_set_state(moby, 0x42, -1);
    } else {
        *(u128_t *)position = *(u128_t *)next_pos;
    }
}
/* localdecomp:end func_L34_0034F630 */
