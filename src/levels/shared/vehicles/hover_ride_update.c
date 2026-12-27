#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/hover_ride_update.h"
#include "pvars/shared_vehicles.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/sound.h"
#include "structs/effects_types.h"
#include "structs/cuboid.h"

typedef struct {
    u8 pad0[208];
    s32 table[35];
    s32 index;
} Obj329158;

/* localdecomp:start func_L05_00328BF8 */
typedef struct {
    u8 pad0[144];
    s32 next[4];
    s32 ids[47];
    s32 cur;
} S_00328BF8;

extern void shuttle_init(struct Moby *, struct HoverRideVars *);
extern void hover_ride_unlock_stops_00328BF8(struct Moby *, struct HoverRideVars *);
extern void hover_ride_activate_00328BF8(struct Moby *o, struct HoverRideVars *s);
extern s32 hero_is_on_moby_00328BF8(s32 a0);
extern void hover_ride_show_prompt_00328BF8(s32 a0, Obj329158 *obj);
extern s32 hover_ride_prompt_confirmed_00328BF8();
extern void moby_set_state_00328BF8(void *, s32, s32);
extern s32 hover_ride_stop_at_spline_end_00328BF8(struct Moby *a0, struct HoverRideVars *a1, s32 a2);
extern void hover_ride_start_flight_00328BF8(struct Moby *a0, struct HoverRideVars *a1, s32 a2, s32 a3);
extern s32 hover_ride_choose_stop_00328BF8(struct Moby *a0, struct HoverRideVars *a1);
extern void hover_ride_go_to_stop_00328BF8();
extern s32 shuttle_fly_path(struct Moby *, struct HoverRideVars *);
extern void hover_ride_end_flight_00328BF8(s32 a0, struct HoverRideVars *a1);
extern void func_L05_00329C58_00328BF8(s32 arg0, void *arg1);
extern void hover_ride_bob_00328BF8(void *a0, struct HoverRideVars *a1, f32 *a2, f32 *a3, f32 *a4);
extern f32 angle_add(f32, f32);
extern void moby_record_motion(void *, void *, void *, void *);
extern void hover_ride_carry_hero_00328BF8(s32 a0, struct HoverRideVars *a1);
extern void hover_ride_sound_update_00328BF8(struct Moby *m, struct HoverRideVars *v);
extern void hover_ride_exhaust_00328BF8(struct Moby *, struct HoverRideVars *, Vec4 *);
extern void hover_ride_lights_update_00328BF8(struct Moby *o, struct HoverRideVars *s);

/* Update for a ride that carries the hero between stops along splines. It idles until activated,
   waits at a stop for a destination to be confirmed, and flies there; each frame it adds a hover
   bob and runs engine sound, exhaust and lights. */
void hover_ride_update(struct Moby *moby) {
    Vec4 old_pos;
    Vec4 old_rot;
    Vec4 movement;
    f32 bob_height;
    f32 bob_roll;
    f32 bob_pitch;
    struct HoverRideVars *pvars;
    s32 stop;
    f32 *rot_ptr;

    pvars = moby->pvar;
    if (moby->state == 0) {
        shuttle_init(moby, pvars);
    }
    old_pos = *(Vec4 *)&moby->position;
    old_rot = *(Vec4 *)&moby->rotation;
    *(Vec4 *)&moby->position = *(Vec4 *)&pvars->unk_1B0;
    *(Vec4 *)&moby->rotation = *(Vec4 *)&pvars->unk_1C0;
    hover_ride_unlock_stops_00328BF8(moby, pvars);
    switch (moby->state) {
    case 1:
        hover_ride_activate_00328BF8(moby, pvars);
        if (pvars->unk_70 != 0) {
            hover_ride_go_to_stop_00328BF8(moby, pvars, hover_ride_choose_stop_00328BF8(moby, pvars));
        }
        break;
    case 2:
        if (hero_is_on_moby_00328BF8((s32)moby) != 0) {
            hover_ride_show_prompt_00328BF8((s32)moby, (Obj329158 *)pvars);
            if (hover_ride_prompt_confirmed_00328BF8(moby, pvars) != 0) {
                moby_set_state_00328BF8(moby, 3, -1);
                stop = hover_ride_stop_at_spline_end_00328BF8(moby, pvars, ((S_00328BF8 *)(u8 *)pvars)->ids[pvars->cur]);
                hover_ride_start_flight_00328BF8(moby, pvars, ((S_00328BF8 *)(u8 *)pvars)->ids[pvars->cur], ((S_00328BF8 *)(u8 *)pvars)->next[stop]);
                pvars->cur = stop;
            }
        } else {
            hover_ride_go_to_stop_00328BF8(moby, pvars, hover_ride_choose_stop_00328BF8(moby, pvars));
        }
        break;
    case 3:
        if (shuttle_fly_path(moby, pvars) == 0) {
            moby_set_state_00328BF8(moby, 2, -1);
            hover_ride_end_flight_00328BF8((s32)moby, pvars);
        } else if (pvars->unk_80 == 0) {
            pvars->unk_80 = hero_is_on_moby_00328BF8((s32)moby);
            if (pvars->unk_80 == 0) {
                func_L05_00329C58_00328BF8((s32)moby, pvars);
            }
        }
        break;
    }
    rot_ptr = &moby->rotation.x;
    *(Vec4 *)&pvars->unk_1B0 = *(Vec4 *)&moby->position;
    *(Vec4 *)&pvars->unk_1C0 = *(Vec4 *)rot_ptr;
    hover_ride_bob_00328BF8(moby, pvars, &bob_height, &bob_roll, &bob_pitch);
    moby->position.z += bob_height;
    moby->rotation.x = angle_add(moby->rotation.x, bob_roll);
    moby->rotation.y = angle_add(moby->rotation.y, bob_pitch);
    vec_sub_ba(&movement, &moby->position, &old_pos);
    moby_record_motion(pvars->unk_30, &movement, &old_rot, rot_ptr);
    if (hero_is_on_moby_00328BF8((s32)moby) != 0 && moby->state == 3) {
        hover_ride_carry_hero_00328BF8((s32)moby, pvars);
    }
    hover_ride_sound_update_00328BF8(moby, pvars);
    hover_ride_exhaust_00328BF8(moby, pvars, &old_pos);
    hover_ride_lights_update_00328BF8(moby, pvars);
}
/* localdecomp:end func_L05_00328BF8 */

/* localdecomp:start func_L05_00328E98 */

/* Stores the ride's rest position and rotation (pvars +0x1B0 and +0x1C0), the pose without hover
   bob. */
void hover_ride_set_rest_pose(struct HoverRideVars *pvars, Vec4 pos, Vec4 rot) {
    *(Vec4 *)&pvars->unk_1B0 = pos;
    *(Vec4 *)&pvars->unk_1C0 = rot;
}
/* localdecomp:end func_L05_00328E98 */

/* localdecomp:start func_L05_00328EC0 */

extern void hover_ride_set_rest_pose(struct HoverRideVars *obj, Vec4 a, Vec4 b);

/* Moves the ride to a position and rotation and makes them its rest pose. */
void hover_ride_set_pose(struct Moby *moby, u8 *pvars, Vec4 pos, Vec4 rot) {
    *(Vec4 *)&moby->position = pos;
    *(Vec4 *)&moby->rotation = rot;
    hover_ride_set_rest_pose(pvars, pos, rot);
}
/* localdecomp:end func_L05_00328EC0 */

/* localdecomp:start func_L05_00328F00 */
extern s32 point_in_cuboid(void *, s32, s32);
extern void progress_flag_set(s32);
extern void hover_ride_lights_spawn(s32, struct HoverRideVars *);
extern u8 hero_position[];
extern u8 progress_flags[];
extern s32 level_current;

/* Activates the dormant ride once its progress flag is set or the hero enters its trigger
   cuboid: enables collision, shows it, sets the flag and spawns its lights. */
void hover_ride_activate(struct Moby *moby, struct HoverRideVars *pvars) {
    s32 flag = pvars->flag;
    if (flag == -1 || (progress_flags[flag + level_current * 16] & 0x80) == 0) {
        if (pvars->cuboid_index == -1) {
            return;
        }
        if (point_in_cuboid(hero_position, pvars->cuboid_index, 0) == 0) {
            return;
        }
    }
    pvars->unk_70 = 1;
    moby->collision = moby->pclass->collision;
    moby->mode_flags &= ~1;
    if (pvars->cuboid_index != -1 && pvars->flag != -1 && (progress_flags[pvars->flag + level_current * 16] & 0x80) == 0) {
        progress_flag_set(pvars->flag);
    }
    hover_ride_lights_spawn((s32)moby, pvars);
}
/* localdecomp:end func_L05_00328F00 */

/* localdecomp:start func_L05_00328FF8 */
extern struct Hero hero;

/* from rac2-decomp's func_L00_00324120, renamed, constants adapted */
s32 hero_is_on_moby(s32 moby) {
    struct Hero *hero_data = &hero;
    if (hero_data->state_type == 3 || hero_data->state == 0x1B) {
        if ((s32)hero_data->ledge_moby != moby)
            goto Lzero;
        return 1;
    }
    if (hero_data->air_frames != 0)
        goto Lzero;
    if ((s32)hero_data->ground_moby == moby) {
        return 1;
    }
Lzero:
    return 0;
}
/* localdecomp:end func_L05_00328FF8 */

/* localdecomp:start func_L05_00329050 */
extern s32 *map_path_table[];
extern u8 *cuboids;
extern f32 vec_distance(void *, void *);

/* Returns which of the ride's four stops is nearest to the last point of a spline, or -1 if it
   has none. */
s32 hover_ride_stop_at_spline_end(struct Moby *moby, struct HoverRideVars *pvars, s32 spline) {
    s32 best = -1;
    f32 best_distance = 9999.0f;
    s32 *points = map_path_table[spline];
    s32 i;
    f32 distance;
    for (i = 0; i < 4; i++) {
        s32 cuboid = ((s32 *)(&pvars->unk_8C[4]))[i];
        if (cuboid != -1) {
            distance = vec_distance((u8 *)points + points[0] * 16, cuboids + (cuboid << 7) + 0x30);
            if (distance < best_distance) {
                best_distance = distance;
                best = i;
            }
        }
    }
    return best;
}
/* localdecomp:end func_L05_00329050 */

/* localdecomp:start func_L05_00329120 */
extern u8 sound_slots_base[];
extern u8 D_L05_001FEEB6_00329120[];
extern s32 sound_slot_active_for_moby(void *, s32);
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 class_sound_play(s32, s32, void *, s32);

/* Keeps the ride's engine sound right: while flying (state 3 with speed above 0) it plays the
   moving sound, otherwise the idle one or none, depending on the class. */
void hover_ride_sound_update(struct Moby *moby, struct HoverRide2Vars *pvars) {
    if (moby->oclass == 0x1C82) {
        if (moby->state == 3 && pvars->unk_168 > 0.0f) {
            if (sound_slot_active_for_moby(moby, pvars->sound_index)) {
                s32 sound_index = pvars->sound_index;
                struct SoundSlot *sound_slot = sound_slots_base + sound_index * 128;

                if (sound_slot->unk_CA == 0) {
                    if (sound_index != -1) {
                        if ((u8 *)sound_slot->owner == moby && sound_slot->state != 0) {
                            sound_stop(sound_index);
                        }
                    }
                    pvars->sound_index = -1;
                }
            }
            if (!sound_slot_active_for_moby(moby, pvars->sound_index)) {
                s32 sound_index = pvars->sound_index;

                if (sound_index != -1) {
                    struct SoundSlot *sound_slot = sound_slots_base + sound_index * 128;

                    if ((u8 *)sound_slot->owner == moby && sound_slot->state != 0) {
                        return;
                    }
                }
                pvars->sound_index = moby_play_sound(1, 4, moby);
            }
        } else {
            if (sound_slot_active_for_moby(moby, pvars->sound_index)) {
                s32 sound_index = pvars->sound_index;
                struct SoundSlot *sound_slot = sound_slots_base + sound_index * 128;

                if (sound_slot->unk_CA == 1) {
                    if (sound_index != -1) {
                        if ((u8 *)sound_slot->owner == moby && sound_slot->state != 0) {
                            sound_stop(sound_index);
                        }
                    }
                    pvars->sound_index = -1;
                }
            }
            if (!sound_slot_active_for_moby(moby, pvars->sound_index)) {
                s32 sound_index = pvars->sound_index;

                if (sound_index != -1) {
                    struct SoundSlot *sound_slot = sound_slots_base + sound_index * 128;

                    if ((u8 *)sound_slot->owner == moby && sound_slot->state != 0) {
                        return;
                    }
                }
                pvars->sound_index = moby_play_sound(0, 4, moby);
            }
        }
    } else {
        if (moby->state == 3 && pvars->unk_168 > 0.0f) {
            if (!sound_slot_active_for_moby(moby, pvars->sound_index)) {
                if (D_L05_001FEEB6_00329120[0] != 0xFF) {
                    pvars->sound_index = class_sound_play(0, 4, moby, 0x1626);
                }
            }
        } else {
            s32 sound_index = pvars->sound_index;

            if (sound_index != -1) {
                struct SoundSlot *sound_slot = sound_slots_base + sound_index * 128;

                if ((u8 *)sound_slot->owner == moby && sound_slot->state != 0) {
                    sound_stop(sound_index);
                }
            }
            pvars->sound_index = -1;
        }
    }
}
/* localdecomp:end func_L05_00329120 */

/* localdecomp:start func_L05_003293B0 */
#include "vu0.h"

extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern void particle_spawn_growing_puff(void *, void *, s32, s32, s32, f32);
extern u8 D_L05_001DC8F0_003293B0[8];
__asm__(".extern D_L05_001DC8F0_003293B0, 8");
extern f32 D_L05_001DC91C_003293B0;
__asm__(".extern D_L05_001DC91C_003293B0, 4");

/* While the ride is flying, emits smoke and glow particles from two exhaust points; prev_pos is
   used to fill the gap moved since the last frame. */
void hover_ride_exhaust(struct Moby *moby, struct HoverRide2Vars *pvars, vu0_v4 prev_pos) {
    vu0_v4 velocity;
    vu0_v4 pos;
    vu0_v4 offset;
    s32 i;
    s32 shade;
    s32 spin;
    f32 size;
    u32 color;

    if (moby->state == 3 && pvars->unk_168 > 0.0f) {
        for (i = 0; i < 2; i++) {
            pos = moby->position;
            vec_rotate_by_matrix(&offset, (vu0_v4 *)D_L05_001DC8F0_003293B0 + i, moby->matrix);
            vec_add_ab(&pos, &pos, &offset);
            vec_scale(&velocity, moby->matrix, pvars->unk_168 * D_L05_001DC91C_003293B0);
            shade = rand_int(0x10, 0x20);
            color = 0x7F000000 | ((shade + 8) << 16) | (shade << 8) | shade;
            spin = rand_int(0, 2) - 1;
            particle_spawn_smoke(&pos, 0.25f, 0.8f, 1.01f, rand_range(0.5f, 0.75f) * 210000.0f, spin, &velocity, color, 0);
            vec_sub_ba(&offset, &prev_pos, &moby->position);
            vec_scale(&offset, &offset, 0.5f);
            vec_add_ab(&pos, &pos, &offset);
            shade = rand_int(0x20, 0x40);
            color = 0x40000000 | (shade << 16) | (shade << 8) | shade;
            size = rand_range(1.0f, 1.5f) * 210000.0f;
            particle_spawn_growing_puff(&pos, &velocity, color, 0x101010, (rand_int(0xF, 0x14) * 5 + 2) / 6, size);
        }
    }
}
/* localdecomp:end func_L05_003293B0 */

/* localdecomp:start func_L05_00329618 */
extern s32 particle_spawn_on_moby(void *, s32, s32, s32, s32, s32, f32, f32, s32, s32, f32, s32, s32);
extern u8 hover_ride_light_table[];

/*
 * Spawns any missing light particles on the ride, one for each of 8 table rows; rows without the
 * flag are skipped unless pvar +0x84 is set.
 */
void hover_ride_lights_spawn(s32 moby, struct HoverRideVars *pvars) {
    struct HoverRideLightsSpawnRow *row = (struct HoverRideLightsSpawnRow *)hover_ride_light_table;
    s32 *light = (s32 *)&pvars->unk_8C[164];
    s32 i;
    for (i = 0; i < 8; i++) {
        if (*light == 0) {
            if (pvars->unk_84 != 0 || row->unk_30 != 0) {
                *light = particle_spawn_on_moby(&row->unk_00[16], moby, row->color, -1, *(s32 *)row, -1,
                                          row->unk_24 * 210000.0f, row->face_mode, row->draw_distance, -1, 1.0f, 0, 0);
            }
        }
        light++;
        row = (struct HoverRideLightsSpawnRow *)(row->unk_40);
    }
}
/* localdecomp:end func_L05_00329618 */

/* localdecomp:start func_L05_003296F8 */
__asm__(".extern D_L05_001DC8D8, 4");
extern s32 hover_ride_light_mode_2_color;
__asm__(".extern D_L05_001DC8DC, 4");
extern s32 hover_ride_light_mode_3_color;
__asm__(".extern D_L05_001DC8E0, 4");
extern s32 hover_ride_light_mode_1_color;
__asm__(".extern D_L05_001DC8E4, 4");
extern f32 hover_ride_light_mode_3_scale;

/* Recolors the flagged light particles when the ride's light mode changes: mode 1 or 2 by pvar
   +0x84, and 3 while waiting or nearing the end of a spline (which also resizes them). */
void hover_ride_lights_update(struct Moby *moby, struct HoverRideVars *pvars) {
    s32 old_mode = pvars->old_mode;
    s32 state;
    s32 mode;
    s32 i;
    s32 color;
    f32 size_scale;
    struct HoverRideLightsRow *row;
    u8 **light;
    struct HoverRideLightsParticle *particle;

    if (pvars->unk_84 != 0) {
        pvars->old_mode = 2;
    } else {
        pvars->old_mode = 1;
    }
    state = moby->state;
    if (state == 2) {
        pvars->old_mode = 3;
    } else if (state == 3) {
        if (!((s32)pvars->unk_164 < *map_path_table[pvars->spline] - 2)) {
            pvars->old_mode = 3;
        }
    }
    mode = pvars->old_mode;
    if (mode == old_mode) {
        return;
    }
    switch (mode) {
    case 1:
        color = hover_ride_light_mode_1_color;
        row = (struct HoverRideLightsRow *)hover_ride_light_table;
        light = (u8 **)&pvars->unk_8C[164];
        for (i = 0; i < 8; i++) {
            if (row->unk_30 != 0) {
                particle = *light;
                particle->color = color;
                particle->unk_0C = row->unk_24 * 210000.0f;
            }
            light++;
            row = (struct HoverRideLightsRow *)(row->unk_40);
        }
        break;
    case 2:
        color = hover_ride_light_mode_2_color;
        row = (struct HoverRideLightsRow *)hover_ride_light_table;
        light = (u8 **)&pvars->unk_8C[164];
        for (i = 0; i < 8; i++) {
            if (row->unk_30 != 0) {
                particle = *light;
                particle->color = color;
                particle->unk_0C = row->unk_24 * 210000.0f;
            }
            light++;
            row = (struct HoverRideLightsRow *)(row->unk_40);
        }
        break;
    case 3:
        color = hover_ride_light_mode_3_color;
        size_scale = hover_ride_light_mode_3_scale;
        row = (struct HoverRideLightsRow *)hover_ride_light_table;
        light = (u8 **)&pvars->unk_8C[164];
        for (i = 0; i < 8; i++) {
            if (row->unk_30 != 0) {
                particle = *light;
                particle->color = color;
                particle->unk_0C = row->unk_24 * size_scale * 210000.0f;
            }
            light++;
            row = (struct HoverRideLightsRow *)(row->unk_40);
        }
        break;
    }
}
/* localdecomp:end func_L05_003296F8 */

/* localdecomp:start func_L05_003298C0 */
typedef struct {
    u8 unk_00[0x90];
    s32 unk_90[4];
    s32 unk_A0[4];
    u8 unk_B0[0xD0 - 0xB0];
    s32 unk_D0[4];
    s32 unk_E0[4];
    s32 unk_F0[4];
    s32 unk_100[4];
    s32 unk_110[4];
    s32 unk_120[4];
} HoverRideStopVars;

/* Unlocks pending destinations: when an entry's progress flag is set or the hero enters its
   cuboid, gives the matching stop its departure spline and message and removes the entry. */
void hover_ride_unlock_stops(struct Moby *moby, HoverRideStopVars *pvars) {
    s32 i;
    s32 stop;
    s32 flag;

    for (i = 0; i < 4; i++) {
        if (pvars->unk_E0[i] != -1) {
            flag = pvars->unk_110[i];
            if (flag == -1 || (progress_flags[flag + level_current * 16] & 0x80) == 0) {
                if (pvars->unk_100[i] == -1) {
                    continue;
                }
                if (point_in_cuboid(hero_position, pvars->unk_100[i], 0) == 0) {
                    continue;
                }
            }
            for (stop = 0; stop < 4 && pvars->unk_E0[i] != pvars->unk_90[stop]; stop++) {
            }
            pvars->unk_A0[stop] = pvars->unk_F0[i];
            pvars->unk_D0[stop] = pvars->unk_120[i];
            pvars->unk_E0[i] = -1;
            if (pvars->unk_100[i] != -1 && (progress_flags[pvars->unk_110[i] + level_current * 16] & 0x80) == 0) {
                progress_flag_set(pvars->unk_110[i]);
            }
        }
    }
}
/* localdecomp:end func_L05_003298C0 */

/* localdecomp:start func_L05_00329A78 */

extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
__asm__(".extern D_L05_001DC8A0, 8");
extern s32 hover_ride_prompt_messages[2];

/* Shows the destination prompt for the ride's current stop in message slot 9. */
void hover_ride_show_prompt(s32 unused, Obj329158 *pvars) {
    message_slot_show(0, 9, hover_ride_prompt_messages[pvars->table[pvars->index]], 1, 0, 0, 0);
}
/* localdecomp:end func_L05_00329A78 */

/* localdecomp:start func_L05_00329AD0 */
extern s32 D_L05_002D3FB0[];
extern struct Pad *hero_pad;

/* Returns 1 if the prompt in slot 9 is up and button 0x10 was just pressed. */
s32 hover_ride_prompt_confirmed(void) {
    s32 confirmed = 0;
    if (D_L05_002D3FB0[0] == 9) {
        if (hero_pad->pressed & 0x10) confirmed = 1;
    }
    return confirmed;
}
/* localdecomp:end func_L05_00329AD0 */

/* localdecomp:start func_L05_00329B00 */
extern vu0_v4 hover_ride_spline_offsets[];

/* Writes 7 points into the spline at pvar +0x7C from local offsets placed by the moby's position
   and orientation. */
void hover_ride_build_spline(s32 moby_ptr, struct HoverRideVars *pvars) {
    struct Moby *moby = (struct Moby *)moby_ptr;
    vu0_v4 *point = (vu0_v4 *)(map_path_table[*(s32 *)pvars->unk_7C] + 4);
    vu0_v4 *offset = hover_ride_spline_offsets;
    s32 i;
    for (i = 0; i < 7; i++) {
        vec_rotate_by_matrix(point, offset, moby->matrix);
        vec_add_ab(point, point, &moby->position);
        point++;
        offset++;
    }
}
/* localdecomp:end func_L05_00329B00 */

/* localdecomp:start func_L05_00329B98 */
extern u16 D_001A7466[];
extern void hover_ride_build_spline(s32, struct HoverRideVars *);
/* Rebuilds the 7 moby-relative spline points and publishes that spline's index in D_001A7466. */
void hover_ride_publish_spline(s32 moby, struct HoverRidePublishSplineVars *pvars) {
    hover_ride_build_spline(moby, pvars);
    D_001A7466[0] = pvars->unk_7C;
}
/* localdecomp:end func_L05_00329B98 */

/* localdecomp:start func_L05_00329BC8 */
extern void hover_ride_publish_spline(s32, struct HoverRidePublishSplineVars *);
extern void func_L05_00329C88(s32, struct HoverRidePublishSplineVars *);

/* Per-frame work while carrying the hero: holds two hero timers, refreshes the moby-relative
   spline and, near the end of the flight path, clears pvar +0x8C. */
void hover_ride_carry_hero(s32 moby, struct HoverRidePublishSplineVars *pvars) {
    struct Hero *hero_data = &hero;
    hero_data->unk_212 = 5;
    hero_data->unk_214 = 10;
    hover_ride_publish_spline(moby, (char *)pvars);
    if ((s32)pvars->unk_164 >= *map_path_table[pvars->map_path_index] - 2) {
        func_L05_00329C88(moby, pvars);
    }
}
/* localdecomp:end func_L05_00329BC8 */

/* localdecomp:start func_L05_00329C58 */
/* Sets the word at pvar +0x80. */
void func_L05_00329C58(s32 moby, struct HoverRideVars *pvars) {
    pvars->unk_80 = 1;
}
/* localdecomp:end func_L05_00329C58 */

/* localdecomp:start func_L05_00329C68 */
/* Arrival cleanup: clears the words at pvar +0x80 and +0x8C. */
void hover_ride_end_flight(s32 moby, struct HoverRidePublishSplineVars *pvars) {
    pvars->unk_80 = 0;
    func_L05_00329C88(moby, pvars);
}
/* localdecomp:end func_L05_00329C68 */

/* localdecomp:start func_L05_00329C88 */
/* from rac4-decomp's func_01EFDCD4 */
void func_L05_00329C88(s32 moby, struct HoverRidePublishSplineVars *pvars) {
    if (pvars->unk_8C != 0) {
        pvars->unk_8C = 0;
    }
}
/* localdecomp:end func_L05_00329C88 */

/* localdecomp:start func_L05_00329CA0 */
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);

/* Advances the hover animation and returns this frame's bob: a height change and two small tilt
   angles. */
void hover_ride_bob(struct Moby *moby, struct HoverRideVars *pvars, f32 *height_delta, f32 *roll, f32 *pitch) {
    f32 phase = angle_add(pvars->phase, 0.0418879054f);
    pvars->phase = phase;
    *height_delta = fast_sin(phase) * 0.2f;
    *roll = fast_sin(pvars->angle) * 0.0785398185f * fast_sin(pvars->angle2);
    *pitch = fast_sin(pvars->angle) * 0.0785398185f * fast_cos(pvars->angle2);
    pvars->angle = angle_add(pvars->angle, 0.0244346112f);
    pvars->angle2 = angle_add(pvars->angle2, 0.0349065885f);
}
/* localdecomp:end func_L05_00329CA0 */

/* localdecomp:start func_L05_00329DA8 */
typedef struct {
    /* 0x00 */ s32 e[4];
} HoverRideCallCuboids;

/* Picks the stop the ride should go to: the one whose call cuboid holds the hero, otherwise the
   stop nearest him. If that nearest stop has a call cuboid, the current stop is kept. */
s32 hover_ride_choose_stop(struct Moby *moby, struct HoverRideVars *pvars) {
    s32 *call_cuboids = (s32 *)&pvars->unk_8C[52];
    s32 *call_cuboid = call_cuboids;
    s32 i;
    s32 best;
    f32 best_distance;
    for (i = 0; i < 4; i++) {
        if (*call_cuboid != -1) {
            if (point_in_cuboid(hero_position, *call_cuboid, 0) != 0) {
                return i;
            }
        }
        call_cuboid++;
    }
    best_distance = 9999.0f;
    best = -1;
    for (i = 0; i < 4; i++) {
        s32 cuboid = ((s32 *)(&pvars->unk_8C[4]))[i];
        if (cuboid != -1) {
            f32 distance = vec_distance(hero_position, cuboids + (cuboid << 7) + 0x30);
            if (distance < best_distance) {
                best_distance = distance;
                best = i;
            }
        }
    }
    if (((HoverRideCallCuboids *)call_cuboids)->e[best] != -1) {
        return pvars->cur;
    }
    return best;
}
/* localdecomp:end func_L05_00329DA8 */

/* localdecomp:start func_L05_00329ED0 */

typedef struct {
    u8 pad0[0x90];
    s32 n[8];
    s32 w[8];
    u8 padD0[0x15C - 0xD0];
    s32 cur;
} S_329ED0;

extern s32 *map_path_table_00329ED0[];
extern u8 *cuboids_00329ED0;
extern f32 fast_atan2(f32, f32);
extern void moby_set_state_00329ED0(void *, s32, s32);
extern s32 class_9bb_call_first_handler(void *, void *, void *, s32, s32);
extern void hover_ride_set_rest_pose_00329ED0(u8 *obj, Vec4 a, Vec4 b);
extern void hover_ride_start_flight_00329ED0(struct Moby *a0, u8 *a1, s32 a2, s32 a3);


/* Sends the ride to a stop unless it is already there: flies the stop's approach spline if it
   has one, otherwise places it at the stop's cuboid directly. */
void hover_ride_go_to_stop(struct Moby *moby, S_329ED0 *pvars, s32 stop) {
    u8 *cuboid = cuboids_00329ED0 + (pvars->n[stop] << 7);
    Vec4 pos;
    Vec4 rot;
    struct HoverRideGoPoints *points;
    f32 reach;

    if (stop == pvars->cur) {
        if (pvars->w[stop] != -1) {
            points = map_path_table_00329ED0[pvars->w[stop]];
            reach = vec_distance(cuboid + 0x30, &points->unk_10) + 5.0f;
        } else {
            reach = 10.0f;
        }
        if (vec_distance(cuboid + 0x30, &moby->position) <= reach) {
            return;
        }
    }
    if (pvars->w[stop] != -1) {
        points = map_path_table_00329ED0[pvars->w[stop]];
        pos = *(Vec4 *)&points->unk_10;
        qzero(&rot);
        rot.v[2] = fast_atan2(points->unk_20 - points->unk_10.x, points->unk_24 - points->unk_10.y);
        moby_set_state_00329ED0(moby, 3, -1);
    } else {
        pos = *(Vec4 *)&*(vu0_q *)&((Cuboid *)cuboid)->position;
        rot = *(Vec4 *)&*(vu0_q *)&((Cuboid *)cuboid)->angles;
        moby_set_state_00329ED0(moby, 2, -1);
    }
    pvars->cur = stop;
    class_9bb_call_first_handler(moby, &pos, &rot, 0, 0);
    hover_ride_set_rest_pose_00329ED0((u8 *)pvars, pos, rot);
    if (pvars->w[stop] != -1) {
        hover_ride_start_flight_00329ED0(moby, (u8 *)pvars, pvars->w[stop], pvars->n[stop]);
    }
}
/* localdecomp:end func_L05_00329ED0 */

/* localdecomp:start func_L05_0032A0B0 */
extern void vec_set_length(void *, void *, f32);
__asm__(".extern D_L05_001DC8BC, 4");
extern f32 hover_ride_lead_out_length;


typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 distance;
} HoverRideUpdatePoints;


/* Starts a flight along a spline ending at a cuboid: resets speed, sets up a lead-in from the
   current position if the ride is not at the first point, and a lead-out point ahead of the
   cuboid. */
void hover_ride_start_flight(struct Moby *moby, struct HoverRideVars *pvars, s32 spline, s32 cuboid) {
    s32 *points;
    f32 distance;
    s32 cuboid_offset;

    pvars->unk_168 = 0;
    qzero(&pvars->unk_170);
    pvars->spline = spline;
    points = map_path_table[spline];
    if (vec_distance(&moby->position, points + 4) < 0.01f) {
        *(s32 *)&((struct HoverRideVars *)pvars)->unk_164 = 0;
        *(vu0_q *)&pvars->start_position = *(vu0_q *)&points[4];
        pvars->start_position.w = -1.0f;
    } else {
        pvars->unk_164 = -1.0f;
        *(vu0_q *)&pvars->start_position = *(vu0_q *)&moby->position;
        pvars->start_position.w = vec_distance(&moby->position, points + 4);
    }
    cuboid_offset = cuboid << 7;
    *(vu0_q *)&pvars->unk_190 = *(vu0_q *)&((Cuboid *)(cuboid_offset + (s32)cuboids))->position;
    distance = vec_distance(cuboids + cuboid_offset + 0x30, (u8 *)points + points[0] * 16);
    {
        f32 lead_length = hover_ride_lead_out_length;
        u8 *cuboid_data = cuboids + cuboid_offset;
        ((HoverRideUpdatePoints *)((u8 *)points + ((points[0] - 1) << 4)))->distance = distance;
        vec_set_length(&pvars->unk_1A0, cuboid_data, lead_length);
    }
    vec_add_ab(&pvars->unk_1A0, &pvars->unk_1A0, (u8 *)(cuboid_offset + (s32)cuboids) + 0x30);
    distance = vec_distance(&pvars->unk_1A0, cuboids + cuboid_offset + 0x30);
    {
        f32 lead_length2 = hover_ride_lead_out_length;
        pvars->unk_190.w = distance;
        pvars->unk_1A0.w = lead_length2;
    }
}
/* localdecomp:end func_L05_0032A0B0 */

/* localdecomp:start func_L05_0032A238 */
/* Advances a path position (segment plus fraction) by a distance, using each segment's length,
   and stores the segment reached in out. Negative positions are on the lead-in segment, and out
   is -1 there. */
f32 hover_ride_path_advance(struct HoverRideVars *pvars, s32 *points, s32 *segment, f32 position, f32 distance) {
    f32 remaining = 1.0f;
    f32 step;
    f32 d;
    f32 used;
    s32 i;

    while (remaining > 0.0f) {
        if (position < 0.0f) {
            *segment = -1;
            step = distance / pvars->start_position.w * remaining;
            if (position + step >= 0.0f) {
                used = (0.0f - position) / step;
                *segment = 0;
                position = 0.0f;
                remaining -= used * remaining;
            } else {
                position += step;
                remaining = 0.0f;
            }
        } else {
            i = position;
            *segment = i;
            step = distance / ((HoverRideUpdatePoints *)((u8 *)points + (i << 4)))->distance * remaining;
            d = position + step - (f32)i;
            if (d >= 1.0f && i < points[0] - 1) {
                used = (step - (d - 1.0f)) / step;
                position += step * used;
                remaining -= used * remaining;
                *segment = position;
            } else {
                position += step;
                remaining = 0.0f;
            }
        }
    }
    return position;
}
/* localdecomp:end func_L05_0032A238 */

/* localdecomp:start func_L05_0032A360 */
extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
static __inline__ void copy_v4_32A(vu0_v4 *d, vu0_v4 *s) { *d = *s; }
/* Writes to dst the point at fraction t of a path segment, including the lead-in before the
   first point and the lead-out after the last. */
void hover_ride_path_point(struct HoverRideVars *pvars, u8 *path, s32 segment, f32 *dst, f32 t) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 *points = (vu0_v4 *)path;
    s32 count = *(s32 *)path;
    if (segment >= count) {
        from = *(vu0_v4 *)&pvars->unk_190;
        to = *(vu0_v4 *)&pvars->unk_1A0;
    } else if (segment == count - 2) {
        copy_v4_32A(&from, &points[segment + 1]); copy_v4_32A(&to, &points[segment + 2]);
    } else if (segment == count - 1) {
        from = points[segment + 1];
        to = *(vu0_v4 *)&pvars->unk_190;
    } else {
        if (segment < 0) {
            from = *(vu0_v4 *)&pvars->start_position;
        } else {
            from = points[segment + 1];
        }
        to = points[segment + 2];
    }
    vec3_lerp(dst, (f32 *)&from, (f32 *)&to, t);
}
/* localdecomp:end func_L05_0032A360 */
