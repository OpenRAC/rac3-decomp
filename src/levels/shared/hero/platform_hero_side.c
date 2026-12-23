#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2680.h"
#include "names/variants/levels/shared/hero/platform_hero_side.h"
#include "vu0.h"

/* localdecomp:start func_L05_00360A10 */
extern f32 vec_distance(void *, void *);
extern u8 hero_position[];
extern u8 *cuboids;

/* Says which end of the platform's run the hero is nearer: 1 the start, 0 the far end (cuboid at
   pvars+0x90, or pvars+0xAC above the moby), 2 if it has neither. */
s32 platform_hero_side(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 side;
    if (*(s32 *)(pvars + 0x90) != -1) {
        f32 start_distance = vec_distance(hero_position, pvars + 0x70);
        f32 end_distance = vec_distance(hero_position, cuboids + (*(s32 *)(pvars + 0x90) << 7) + 0x30);
        side = 0;
        if (!(end_distance < start_distance)) {
            side = 1;
        }
        return side;
    }
    if (*(f32 *)(pvars + 0xAC) == 0.0f) {
        return 2;
    }
    side = 0;
    if (!(fabs_asm(*(f32 *)(hero_position + 8) - (*(f32 *)(moby + 0x18) + *(f32 *)(pvars + 0xAC))) < fabs_asm(*(f32 *)(hero_position + 8) - *(f32 *)(moby + 0x18)))) {
        side = 1;
    }
    return side;
}
/* localdecomp:end func_L05_00360A10 */

/* localdecomp:start func_L05_00360AE0 */
typedef struct MovingPlatformVars {
    u8 pad0[0x30];
    vu0_v4 v30;
    u8 pad40[0x2c];
    u32 f6C;
    vu0_v4 start_pos;
    vu0_v4 start_rot;
    s32 end_cuboid;
    f32 travel_frames;
    f32 progress;
    s16 f9C;
    u8 starts_at_end;
    u8 one_way;
    s8 anim_at_start;
    s8 anim_leave_start;
    s8 anim_at_end;
    s8 anim_leave_end;
    u8 triggered;
    u8 rider_frames;
    u8 sound_index;
    u8 sound_looped;
    s32 sound_handle;
    f32 fAC;
    f32 fB0;
    f32 fB4;
    f32 fB8;
    f32 fBC;
    f32 last_z;
    s32 pulse_timer;
} MovingPlatformVars;

typedef struct MovingPlatformMoby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x13];
    u16 flags;
    u8 pad36[0xc];
    u8 f42;
    u8 f43;
    u8 pad44[4];
    s32 f48;
    u8 pad4c[0x14];
    u8 f60;
    u8 pad61[7];
    MovingPlatformVars *pvars;
    u8 pad6c[0xc];
    s32 f78;
    u8 pad7c[0x74];
    vu0_v4 rot;
} MovingPlatformMoby;

typedef struct MovingPlatformHeroView {
    u8 pad0[0x35C];
    MovingPlatformMoby *f35C;
    s32 f360;
    u8 pad364[10];
    s16 f36E;
} MovingPlatformHeroView;
extern MovingPlatformHeroView hero;
__asm__(".extern D_001A4BE0_360AE0, 16");
typedef struct MovingPlatformSoundSlot {
    u8 pad0[0xD0];
    u8 fD0;
    u8 padD1[0xB];
    void *fDC;
    u8 padE0[0x20];
} MovingPlatformSoundSlot;
extern u8 sound_slots_base[];
extern u8 hero_position[];
extern u8 *cuboids;
extern u8 *cuboids_00360AE0;
__asm__(".extern D_L05_001DFC80_00360AE0, 4");

extern void moving_platform_move_puffs(u8 *);
extern void moving_platform_start_puffs(u8 *);
extern void moving_platform_glow_draw(u8 *);
extern void moby_change_class(void *, s32);
extern void moby_lerp_to_cuboid(void *, void *, void *, s32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_cut(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 timer_tick(void *);
extern s32 colour_lerp(s32, s32, f32);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void moby_wobble(void *, void *, void *, f32, f32, f32);
extern void moby_record_motion(void *, void *, void *, void *);
extern void draw_callback2_add(void *, void *);

/* Update for a moving platform that travels between its start and a destination cuboid. It
   leaves when the hero rides it for 8 frames, triggers it or is nearer the other end, pauses if
   the hero is just underneath, and stays put for good after one trip if it is one-way. */
void moving_platform_update(MovingPlatformMoby *self) {
    MovingPlatformVars *pvars = self->pvars;
    vu0_v4 prev_pos = self->pos;
    vu0_v4 prev_rot = self->rot;
    vu0_v4 movement;
    s32 anim_ready;
    s32 hero_underneath;
    s32 hero_at_other_end;

    if (hero.f35C == self && hero.f360 >= 2 && hero.f36E <= 0) {
        pvars->rider_frames = pvars->rider_frames + 1;
    } else if (hero.f35C != self && pvars->rider_frames != 0) {
        pvars->rider_frames = pvars->rider_frames - 1;
    }
    if (pvars->rider_frames >= 9) {
        pvars->rider_frames = 8;
    }
    switch (self->state) {
    case 0:
        if (pvars->end_cuboid == -1 && pvars->anim_at_start == -1) {
            self->flags |= 2;
            moby_set_state(self, 6, -1);
            return;
        }
        pvars->progress = 0.0f;
        pvars->f6C |= 1;
        pvars->start_pos = self->pos;
        pvars->start_rot = self->rot;
        moby_change_class(self, pvars->f9C);
        pvars->triggered = 0;
        if (pvars->starts_at_end != 0) {
            if (pvars->end_cuboid != -1) {
                *(vu0_q *)&self->pos = *(vu0_q *)(cuboids_00360AE0 + pvars->end_cuboid * 128 + 0x30);
                *(vu0_q *)&self->rot = *(vu0_q *)(cuboids + pvars->end_cuboid * 128 + 0x70);
            }
            if (pvars->anim_at_end != -1) {
                moby_anim_cut(self, pvars->anim_at_end, 0);
            }
            moby_set_state(self, 3, -1);
            pvars->fB0 = 0.0f;
            pvars->fB4 = 0.0f;
            pvars->fB8 = 0.0f;
            pvars->fBC = 0.0f;
        } else {
            if (pvars->anim_at_start != -1) {
                moby_anim_cut(self, pvars->anim_at_start, 0);
            }
            moby_set_state(self, 1, -1);
        }
        pvars->last_z = self->pos.z;
        break;
    case 1:
        anim_ready = 1;
        if (self->f60 & 2) {
            if (pvars->anim_at_start != -1 && self->f43 != pvars->anim_at_start) {
                moby_anim_blend(self, pvars->anim_at_start, 0, 5);
            } else {
                self->f48 = 0;
            }
        }
        if (pvars->anim_at_start != -1 && self->f42 != pvars->anim_at_start) {
            anim_ready = 0;
        }
        hero_at_other_end = platform_hero_side((u8 *)self) == 0;
        if (anim_ready && pvars->triggered == 0 && (moby_is_triggered(self) != 0 || hero_at_other_end || pvars->rider_frames >= 8)) {
            pvars->triggered = 1;
            if (pvars->anim_leave_start != -1 && self->f43 != pvars->anim_leave_start) {
                moby_anim_blend(self, pvars->anim_leave_start, 0, 5);
            }
            moby_set_state(self, 2, -1);
        } else if (moby_is_triggered(self) == 0 && pvars->rider_frames == 0) {
            pvars->triggered = 0;
        }
        moving_platform_start_puffs((u8 *)self);
        break;
    case 2:
        if (moby_state_entered(self) != 0) {
            if (pvars->sound_looped != 0) {
                pvars->sound_handle = moby_play_sound(pvars->sound_index, 4, self);
            } else {
                moby_play_sound(pvars->sound_index, 0, self);
            }
        }
        hero_underneath = 0;
        if (*(f32 *)(cuboids + (pvars->end_cuboid << 7) + 0x38) <= self->pos.z) {
            if (vec_distance_xy(&self->pos, hero_position) < 3.5f) {
                if (*(f32 *)(hero_position + 8) < self->pos.z) {
                    if (self->pos.z < *(f32 *)(hero_position + 8) + 3.0f) {
                        hero_underneath = 1;
                    }
                }
            }
        }
        if (hero_underneath == 0) {
            /* The travel time is stored in 60 Hz frames and converted to 50 Hz here. */
            pvars->progress = pvars->progress + 1.0f / ((pvars->travel_frames * 5.0f + 2.0f) / 6.0f);
            if (pvars->progress > 1.0f) {
                pvars->progress = 1.0f;
            }
            moby_lerp_to_cuboid(self, &pvars->start_pos, &pvars->start_rot, pvars->end_cuboid, (1.0f - fast_cos(pvars->progress * 3.14159274f)) * 0.5f);
            if (self->f60 & 2) {
                if (pvars->anim_at_end != -1 && self->f43 != pvars->anim_at_end) {
                    moby_anim_blend(self, pvars->anim_at_end, 0, 5);
                } else {
                    self->f48 = 0;
                }
            }
        }
        pvars->last_z = self->pos.z;
        if (pvars->progress >= 1.0f) {
            if (pvars->sound_looped != 0) {
                if (pvars->sound_handle != -1) {
                    if (((MovingPlatformSoundSlot *)(sound_slots_base + (pvars->sound_handle << 7)))->fDC == self && ((MovingPlatformSoundSlot *)(sound_slots_base + (pvars->sound_handle << 7)))->fD0 != 0) {
                        sound_stop(pvars->sound_handle);
                    }
                }
                pvars->sound_handle = -1;
            }
            pvars->progress = 1.0f;
            if (pvars->one_way != 0) {
                moby_set_state(self, 5, -1);
            } else {
                moby_set_state(self, 3, -1);
            }
        }
        break;
    case 3:
        anim_ready = 1;
        if (self->f60 & 2) {
            if (pvars->anim_at_end != -1 && self->f43 != pvars->anim_at_end) {
                moby_anim_blend(self, pvars->anim_at_end, 0, 5);
            } else {
                self->f48 = 0;
            }
        }
        if (pvars->anim_at_end != -1 && self->f42 != pvars->anim_at_end) {
            anim_ready = 0;
        }
        hero_at_other_end = platform_hero_side((u8 *)self) == 1;
        if (anim_ready && pvars->triggered == 0 && (moby_is_triggered(self) != 0 || hero_at_other_end || pvars->rider_frames >= 8)) {
            pvars->triggered = 1;
            if (pvars->anim_leave_end != -1 && self->f43 != pvars->anim_leave_end) {
                moby_anim_blend(self, pvars->anim_leave_end, 0, 5);
            }
            moby_set_state(self, 4, -1);
        } else if (moby_is_triggered(self) == 0 && pvars->rider_frames == 0) {
            pvars->triggered = 0;
        }
        break;
    case 4:
        if (moby_state_entered(self) != 0) {
            if (pvars->sound_looped != 0) {
                pvars->sound_handle = moby_play_sound(pvars->sound_index, 4, self);
            } else {
                moby_play_sound(pvars->sound_index, 0, self);
            }
        }
        hero_underneath = 0;
        if (pvars->last_z >= pvars->start_pos.z) {
            if (vec_distance_xy(&self->pos, hero_position) < 3.5f) {
                if (*(f32 *)(hero_position + 8) < pvars->last_z) {
                    if (pvars->last_z < *(f32 *)(hero_position + 8) + 3.0f) {
                        hero_underneath = 1;
                    }
                }
            }
        }
        if (hero_underneath == 0) {
            pvars->progress = pvars->progress - 1.0f / ((pvars->travel_frames * 5.0f + 2.0f) / 6.0f);
            if (pvars->progress < 0.0f) {
                pvars->progress = 0.0f;
            }
            moby_lerp_to_cuboid(self, &pvars->start_pos, &pvars->start_rot, pvars->end_cuboid, (1.0f - fast_cos(pvars->progress * 3.14159274f)) * 0.5f);
            pvars->last_z = self->pos.z;
            if (self->f60 & 2) {
                if (pvars->anim_at_start != -1 && self->f43 != pvars->anim_at_start) {
                    moby_anim_blend(self, pvars->anim_at_start, 0, 5);
                } else {
                    self->f48 = 0;
                }
            }
        }
        if (pvars->progress <= 0.0f) {
            if (pvars->sound_looped != 0) {
                if (pvars->sound_handle != -1) {
                    if (((MovingPlatformSoundSlot *)(sound_slots_base + (pvars->sound_handle << 7)))->fDC == self && ((MovingPlatformSoundSlot *)(sound_slots_base + (pvars->sound_handle << 7)))->fD0 != 0) {
                        sound_stop(pvars->sound_handle);
                    }
                }
                pvars->sound_handle = -1;
            }
            if (pvars->one_way != 0) {
                moby_set_state(self, 5, -1);
            } else {
                moby_set_state(self, 1, -1);
            }
        }
        break;
    case 5:
        self->flags |= 2;
        break;
    }
    moby_bob(self, &pvars->fB0, &pvars->fB4, 0.1f, 0.05f, pvars->last_z);
    moby_wobble(self, &pvars->fB8, &pvars->fBC, 0.05f, 0.02f, 0.02f);
    if (self->state < 5) {
        vec_sub_ba(&movement, &self->pos, &prev_pos);
        moby_record_motion(&pvars->v30, &movement, &prev_rot, &self->rot);
    }
    if (timer_tick(&pvars->pulse_timer) != 0) {
        pvars->pulse_timer = 50;
    }
    self->f78 = colour_lerp(0x80B0B000, 0x80303000, fast_sin((f32)pvars->pulse_timer * 6.2831855f / 50.0f) * 0.5f + 0.5f);
    moving_platform_move_puffs((u8 *)self);
    draw_callback2_add(moving_platform_glow_draw, self);
}
/* localdecomp:end func_L05_00360AE0 */

/* localdecomp:start func_L05_00361498 */
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_type_56(void *, void *, void *, s32, s32);
extern vu0_v4 view_position;
__asm__(".extern D_L05_001DD8A0, 8");
extern u8 moving_platform_puff_spec[8];
__asm__(".extern D_L05_001DD8E0, 8");
extern u8 moving_platform_puff_offset[8];
__asm__(".extern D_L05_001DD8B8, 4");
extern s32 moving_platform_puff_count;
__asm__(".extern D_L05_001DD8BC, 4");
extern f32 moving_platform_puff_jitter;
__asm__(".extern D_L05_001DD8C0, 4");
extern f32 moving_platform_puff_speed_min;
__asm__(".extern D_L05_001DD8C4, 4");
extern f32 moving_platform_puff_speed_max;
__asm__(".extern D_L05_001DD8C8, 4");
extern f32 moving_platform_puff_rise_min;
__asm__(".extern D_L05_001DD8CC, 4");
extern f32 moving_platform_puff_rise_max;
__asm__(".extern D_L05_001DD8D0, 4");
extern f32 moving_platform_puff_camera_nudge;

/* Spawns a puff of particles at a fixed offset from the moby, nudged toward the camera, with
   small random velocities. */
void moving_platform_move_puffs(u8 *moby) {
    vu0_v4 velocity;
    vu0_v4 pos;
    vu0_v4 to_camera;
    s32 i;

    *(vu0_q *)&velocity = 0;
    vec_rotate_by_matrix(&pos, moving_platform_puff_offset, moby + 0xC0);
    vec_add_ba(&pos, moby + 0x10, &pos);
    vec_sub_ab(&to_camera, &view_position, &pos);
    vec_set_length(&to_camera, &to_camera, moving_platform_puff_camera_nudge);
    vec_add_ab(&pos, &pos, &to_camera);
    for (i = 0; i < moving_platform_puff_count; i++) {
        vec_jitter(&pos, moving_platform_puff_jitter);
        velocity.x = rand_range(moving_platform_puff_speed_min, moving_platform_puff_speed_max) * 0.020000001f;
        velocity.y = rand_range(moving_platform_puff_speed_min, moving_platform_puff_speed_max) * 0.020000001f;
        velocity.z = rand_range(moving_platform_puff_rise_min, moving_platform_puff_rise_max) * 0.020000001f;
        particle_spawn_type_56(&pos, &velocity, moving_platform_puff_spec, rand_below(2), rand_below(3) - 1);
    }
}
/* localdecomp:end func_L05_00361498 */

/* localdecomp:start func_L05_003615D8 */
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_type_56(void *, void *, void *, s32, s32);
extern vu0_v4 view_position;
__asm__(".extern D_L05_001DD910, 8");
extern u8 moving_platform_start_puff_spec[8];
__asm__(".extern D_L05_001DD950, 8");
extern u8 moving_platform_start_puff_offset[8];
__asm__(".extern D_L05_001DD928, 4");
extern s32 moving_platform_start_puff_count;
__asm__(".extern D_L05_001DD92C, 4");
extern f32 moving_platform_start_puff_jitter;
__asm__(".extern D_L05_001DD930, 4");
extern f32 moving_platform_start_puff_speed_min;
__asm__(".extern D_L05_001DD934, 4");
extern f32 moving_platform_start_puff_speed_max;
__asm__(".extern D_L05_001DD938, 4");
extern f32 moving_platform_start_puff_rise_min;
__asm__(".extern D_L05_001DD93C, 4");
extern f32 moving_platform_start_puff_rise_max;
__asm__(".extern D_L05_001DD940, 4");
extern f32 moving_platform_start_puff_camera_nudge;

/* Like `moving_platform_move_puffs`, with its own offset and tuning values: spawns randomly drifting
   particles at a point on the moby. */
void moving_platform_start_puffs(u8 *moby) {
    vu0_v4 velocity;
    vu0_v4 pos;
    vu0_v4 to_camera;
    s32 i;

    *(vu0_q *)&velocity = 0;
    vec_rotate_by_matrix(&pos, moving_platform_start_puff_offset, moby + 0xC0);
    vec_add_ba(&pos, moby + 0x10, &pos);
    vec_sub_ab(&to_camera, &view_position, &pos);
    vec_set_length(&to_camera, &to_camera, moving_platform_start_puff_camera_nudge);
    vec_add_ab(&pos, &pos, &to_camera);
    for (i = 0; i < moving_platform_start_puff_count; i++) {
        vec_jitter(&pos, moving_platform_start_puff_jitter);
        velocity.x = rand_range(moving_platform_start_puff_speed_min, moving_platform_start_puff_speed_max) * 0.020000001f;
        velocity.y = rand_range(moving_platform_start_puff_speed_min, moving_platform_start_puff_speed_max) * 0.020000001f;
        velocity.z = rand_range(moving_platform_start_puff_rise_min, moving_platform_start_puff_rise_max) * 0.020000001f;
        particle_spawn_type_56(&pos, &velocity, moving_platform_start_puff_spec, rand_below(2), rand_below(3) - 1);
    }
}
/* localdecomp:end func_L05_003615D8 */

/* localdecomp:start func_L05_00361718 */
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern void fx_billboard_draw(void *, s32, f32, f32);
extern vu0_v4 view_position;
extern u8 moving_platform_glow_offset[8];
__asm__(".extern D_L05_001DD970, 8");
extern f32 moving_platform_glow_facing_min;
__asm__(".extern D_L05_001DD980, 4");
extern s32 moving_platform_glow_color_side;
__asm__(".extern D_L05_001DD988, 4");
extern s32 moving_platform_glow_color_facing;
__asm__(".extern D_L05_001DD984, 4");
extern f32 D_L05_001DD964;
__asm__(".extern D_L05_001DD964, 4");
extern f32 D_L05_001DD960;
__asm__(".extern D_L05_001DD960, 4");

/* Draw callback: draws a glow at an offset from the moby when its reversed axis at +0xE0
   (probably down) points toward the camera, brighter the more directly it does. */
void moving_platform_glow_draw(u8 *moby) {
    vu0_v4 pos;
    vu0_v4 to_camera;
    vu0_v4 facing;
    f32 dot;
    vec_rotate_by_matrix(&pos, moving_platform_glow_offset, moby + 0xC0);
    vec_add_ba(&pos, moby + 0x10, &pos);
    vec_sub_ab(&to_camera, &view_position, &pos);
    vec_set_length(&to_camera, &to_camera, 1.0f);
    vec_scale(&facing, moby + 0xE0, -1.0f);
    dot = vec3_dot(&to_camera, &facing);
    if (moving_platform_glow_facing_min < dot) {
        dot = dot * dot;
        fx_billboard_draw(&pos, colour_lerp(moving_platform_glow_color_side, moving_platform_glow_color_facing, dot), D_L05_001DD964, D_L05_001DD960);
    }
}
/* localdecomp:end func_L05_00361718 */
