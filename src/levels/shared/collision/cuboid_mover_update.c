#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/collision/cuboid_mover_update.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/collision_types.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L05_003DDDE0 */
typedef struct CuboidMoverVars {
    u8 unk_00[0x30];
    vu0_v4 unk_30;
    u8 unk_40[0x2C];
    s32 w6c;
    vu0_v4 start_pos;
    vu0_v4 start_rot;
    s32 end_cuboid;
    f32 travel_frames;
    f32 progress;
    s16 new_class;
    u8 sets_progress_flag;
    u8 no_collision_while_moving;
    s32 trigger_zone;
    s8 anim_at_start;
    s8 anim_leave_start;
    s8 anim_at_end;
    s8 anim_leave_end;
    u8 one_way;
    u8 hero_ride_triggers;
    u8 paA[2];
    s32 sound_slot;
    s32 open_frames;
    s32 required_moby;
    s32 wb8;
} CuboidMoverVars;

extern s32 level_current;
extern struct Moby *moby_array;
extern u8 *cuboids;
extern u8 *cuboids_003DDDE0;
__asm__(".extern D_L05_001DFC80_003DDDE0, 16");
extern u8 progress_flags_daxx[];
extern struct Hero hero;
extern struct Hero hero_003DDDE0;
extern u8 hero_position[];
extern u8 hero_platform_carry_move[];
extern CuboidMoverSoundSlot sound_slots_base[];

extern s32 moby_state_entered(void *);
extern s32 moby_is_triggered(void *);
extern void moby_set_triggered(void *, s32);
extern s32 point_in_shape_group(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_cut(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void progress_flag_set(s32);
extern void moby_change_class(void *, s32);
extern void moby_lerp_to_cuboid(void *, void *, void *, s32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern f32 fast_cos(f32);
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void moby_record_motion(void *, void *, void *, void *);

/* Update for a moby that travels between its placed position and a destination cuboid. It waits
   at the start until triggered (from outside, by a trigger zone or by the hero standing on it; a
   required moby, if any, must be triggered too), eases across, waits, and returns unless it is
   one-way. The hero standing on it as it returns is pushed along its +0xD0 axis. */
void cuboid_mover_update(struct Moby *moby) {
    vu0_v4 previous_position;
    vu0_v4 previous_rotation;
    vu0_v4 movement;
    CuboidMoverVars *pvars;
    s32 can_return;
    s32 can_leave;
    s32 end_sound_slot;
    s32 sound_slot;
    f32 f;
    u8 *qq;
    struct Hero *hero_base;
    vu0_v4 *va;
    vu0_v4 *vb;
    u16 frame_count;
    CuboidMoverSoundSlot *e;

    frame_count = moby->state_time;
    previous_position = moby->position;
    pvars = moby->pvar;
    previous_rotation = moby->rotation;
    if (!(0xFFFE < frame_count)) {
        moby->state_time = frame_count + 1;
    }
    switch (moby->state) {
    /* Init: a mover whose progress flag is already set starts at the end. */
    case 0:
        if (pvars->end_cuboid == -1 && pvars->anim_at_start == pvars->end_cuboid && pvars->hero_ride_triggers == 0) {
            moby->mode_flags |= 2;
            moby_set_state(moby, 6, -1);
            return;
        }
        if (pvars->wb8 != 0) {
            if (progress_flags_daxx[moby->mission + level_current * 16] & 0x80) {
                pvars->required_moby = -1;
            }
        }
        pvars->w6c |= 1;
        pvars->progress = 0.0f;
        pvars->start_pos = moby->position;
        pvars->start_rot = moby->rotation;
        moby_change_class(moby, pvars->new_class);
        if (moby->mission != 0xFF && (progress_flags_daxx[moby->mission + level_current * 16] & 0x80) && pvars->wb8 == 0) {
            if (pvars->end_cuboid != -1) {
                *(vu0_q *)&moby->position = *(vu0_q *)&((Cuboid *)cuboids)[pvars->end_cuboid].position;
                *(vu0_q *)&moby->rotation = *(vu0_q *)&((Cuboid *)cuboids_003DDDE0)[pvars->end_cuboid].angles;
            }
            moby->mode_flags |= 2;
            if (pvars->anim_at_end != -1) {
                moby_anim_cut(moby, pvars->anim_at_end, 0);
            }
            moby_set_state(moby, 5, -1);
        } else {
            if (pvars->anim_at_start != -1) {
                moby_anim_cut(moby, pvars->anim_at_start, 0);
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        can_leave = 1;
        if (moby->anim_flags & 2) {
            if (pvars->anim_at_start == -1) {
                *(s32 *)&moby->anim_speed = 0;
            } else if (moby->cur_seq != pvars->anim_at_start) {
                moby_anim_blend(moby, pvars->anim_at_start, 0, 5);
            } else {
                *(s32 *)&moby->anim_speed = 0;
            }
        }
        if (pvars->anim_at_start != -1) {
            if (moby->prev_seq != pvars->anim_at_start) {
                can_leave = 0;
            }
        }
        if (pvars->required_moby != -1) {
            if (moby_is_triggered((u8 *)moby_array + (pvars->required_moby << 8)) == 0) {
                can_leave = 0;
            }
        }
        if (pvars->trigger_zone != -1) {
            if (point_in_shape_group(hero_position, pvars->trigger_zone) != 0) {
                moby_set_triggered(moby, 1);
            }
        }
        if (pvars->hero_ride_triggers != 0) {
            if (hero.ground_moby == moby && hero.ground_frames != 0 && hero.air_frames == 0) {
                moby_set_triggered(moby, 1);
            }
        }
        if (can_leave != 0 && moby_is_triggered(moby) != 0) {
            if (pvars->sets_progress_flag != 0) {
                progress_flag_set(moby->mission);
            }
            if (pvars->anim_leave_start != -1 && moby->cur_seq != pvars->anim_leave_start) {
                moby_anim_blend(moby, pvars->anim_leave_start, 0, 5);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (moby->oclass == 0x166D || moby->oclass == 0x166A || moby->oclass == 0x1CB6 || moby->oclass == 0x1D72 || moby->oclass == 0x1D3D || moby->oclass == 0x1618) {
                sound_slot = pvars->sound_slot;
                if (sound_slot == -1 || *(struct Moby **)&(e = &sound_slots_base[sound_slot])->b[0xDC] != moby || e->b[0xD0] == 0) {
                    pvars->sound_slot = moby_play_sound(0, 4, moby);
                }
            }
        }
        /* The travel time is stored in 60 Hz frames and converted to 50 Hz here. */
        pvars->progress = pvars->progress + 1.0f / ((pvars->travel_frames * 5.0f + 2.0f) / 6.0f);
        if (1.0f < pvars->progress) {
            pvars->progress = 1.0f;
        }
        moby_lerp_to_cuboid(moby, &pvars->start_pos, &pvars->start_rot, pvars->end_cuboid, (1.0f - fast_cos(pvars->progress * 3.14159274f)) * 0.5f);
        if (moby->anim_flags & 2) {
            if (pvars->anim_at_end == -1) {
                *(s32 *)&moby->anim_speed = 0;
            } else if (moby->cur_seq != pvars->anim_at_end) {
                moby_anim_blend(moby, pvars->anim_at_end, 0, 5);
            } else {
                *(s32 *)&moby->anim_speed = 0;
            }
        }
        if (1.0f <= pvars->progress) {
            end_sound_slot = pvars->sound_slot;
            if (end_sound_slot != -1) {
                CuboidMoverSoundSlot *e = &sound_slots_base[end_sound_slot];
                if (*(struct Moby **)&e->b[0xDC] == moby && e->b[0xD0] != 0) {
                    sound_stop(end_sound_slot);
                }
            }
            pvars->sound_slot = -1;
            pvars->progress = 1.0f;
            if (pvars->no_collision_while_moving != 0) {
                moby->collision = 0;
            }
            if (pvars->one_way != 0) {
                moby_set_state(moby, 5, -1);
            } else {
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        can_return = 1;
        if (moby->anim_flags & 2) {
            if (pvars->anim_at_end == -1) {
                *(s32 *)&moby->anim_speed = 0;
            } else if (moby->cur_seq != pvars->anim_at_end) {
                moby_anim_blend(moby, pvars->anim_at_end, 0, 5);
            } else {
                *(s32 *)&moby->anim_speed = 0;
            }
        }
        if (pvars->anim_at_end != -1) {
            if (moby->prev_seq != pvars->anim_at_end) {
                can_return = 0;
            }
        }
        if (pvars->trigger_zone != -1) {
            if (point_in_shape_group(hero_position, pvars->trigger_zone) == 0) {
                moby_set_triggered(moby, 0);
            }
        }
        if (pvars->open_frames != -1) {
            if ((pvars->open_frames * 5 + 2) / 6 < moby->state_time) {
                moby_set_triggered(moby, 0);
            } else {
                moby_set_triggered(moby, 1);
            }
        }
        if (can_return != 0 && moby_is_triggered(moby) == 0) {
            if (pvars->sets_progress_flag != 0) {
                progress_flag_set(moby->mission);
            }
            if (pvars->anim_leave_end != -1 && moby->cur_seq != pvars->anim_leave_end) {
                moby_anim_blend(moby, pvars->anim_leave_end, 0, 5);
            }
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (moby->oclass == 0x166D || moby->oclass == 0x166A || moby->oclass == 0x1CB6 || moby->oclass == 0x1D72 || moby->oclass == 0x1D3D || moby->oclass == 0x1618) {
                sound_slot = pvars->sound_slot;
                if (sound_slot == -1 || *(struct Moby **)&(e = &sound_slots_base[sound_slot])->b[0xDC] != moby || e->b[0xD0] == 0) {
                    pvars->sound_slot = moby_play_sound(0, 4, moby);
                }
            }
        }
        pvars->progress = pvars->progress - 1.0f / ((pvars->travel_frames * 5.0f + 2.0f) / 6.0f);
        if (pvars->progress < 0.0f) {
            pvars->progress = 0.0f;
        }
        moby_lerp_to_cuboid(moby, &pvars->start_pos, &pvars->start_rot, pvars->end_cuboid, (1.0f - fast_cos(pvars->progress * 3.14159274f)) * 0.5f);
        if (moby->anim_flags & 2) {
            if (pvars->anim_at_start == -1) {
                *(s32 *)&moby->anim_speed = 0;
            } else if (moby->cur_seq != pvars->anim_at_start) {
                moby_anim_blend(moby, pvars->anim_at_start, 0, 5);
            } else {
                *(s32 *)&moby->anim_speed = 0;
            }
        }
        hero_base = &hero_003DDDE0;
        if (hero_base->ground_moby == moby) {
            vec_sub_ab(&movement, &hero_base->pos, &moby->position);
            f = vec3_dot(&movement, &moby->matrix[1]);
            f = f < 0.0f ? pvars->progress - 1.0f : 1.0f - pvars->progress;
            vec_scale(&movement, &moby->matrix[1], f);
            vec_add_ba(hero_platform_carry_move, hero_platform_carry_move, &movement);
        }
        if (pvars->progress <= 0.0f) {
            end_sound_slot = pvars->sound_slot;
            if (end_sound_slot != -1) {
                CuboidMoverSoundSlot *e = &sound_slots_base[end_sound_slot];
                if (*(struct Moby **)&e->b[0xDC] == moby && e->b[0xD0] != 0) {
                    sound_stop(end_sound_slot);
                }
            }
            pvars->sound_slot = -1;
            pvars->progress = 0.0f;
            if (pvars->no_collision_while_moving != 0) {
                moby->collision = moby->pclass->collision;
            }
            if (pvars->one_way != 0) {
                moby_set_state(moby, 5, -1);
            } else {
                moby_set_state(moby, 1, -1);
            }
        }
        break;
    case 5:
        moby->mode_flags |= 2;
        break;
    }
    if (moby->state < 5) {
        vec_sub_ba(&movement, &moby->position, &previous_position);
        moby_record_motion(&pvars->unk_30, &movement, &previous_rotation, &moby->rotation);
    }
}
/* localdecomp:end func_L05_003DDDE0 */
