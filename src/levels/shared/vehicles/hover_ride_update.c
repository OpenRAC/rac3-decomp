#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/hover_ride_update.h"
#include "vu0.h"

typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;
typedef struct {
    u8 pad0[208];
    s32 table[35];
    s32 index;
} Obj329158;

/* localdecomp:start func_L05_00328BF8 */
typedef struct {
    u8 pad0[208];
    s32 table[35];
    s32 index;
} Obj329158_00328BF8;
typedef struct {
    u8 pad0[144];
    s32 next[4];
    s32 ids[47];
    s32 cur;
} S_00328BF8;

extern void shuttle_init(u8 *, u8 *);
extern void hover_ride_unlock_stops_00328BF8(u8 *, u8 *);
extern void hover_ride_activate_00328BF8(u8 *o, u8 *s);
extern s32 hero_is_on_moby_00328BF8(s32 a0);
extern void hover_ride_show_prompt_00328BF8(s32 a0, Obj329158_00328BF8 *obj);
extern s32 hover_ride_prompt_confirmed_00328BF8();
extern void moby_set_state_00328BF8(void *, s32, s32);
extern s32 hover_ride_stop_at_spline_end_00328BF8(u8 *a0, u8 *a1, s32 a2);
extern void hover_ride_start_flight_00328BF8(u8 *a0, u8 *a1, s32 a2, s32 a3);
extern s32 hover_ride_choose_stop_00328BF8(u8 *a0, u8 *a1);
extern void hover_ride_go_to_stop_00328BF8();
extern s32 shuttle_fly_path(u8 *, u8 *);
extern void hover_ride_end_flight_00328BF8(s32 a0, u8 *a1);
extern void func_L05_00329C58_00328BF8(s32 arg0, void *arg1);
extern void hover_ride_bob_00328BF8(void *a0, u8 *a1, f32 *a2, f32 *a3, f32 *a4);
extern f32 angle_add(f32, f32);
extern void moby_record_motion(void *, void *, void *, void *);
extern void hover_ride_carry_hero_00328BF8(s32 a0, u8 *a1);
extern void hover_ride_sound_update_00328BF8(u8 *m, u8 *v);
extern void hover_ride_exhaust_00328BF8(u8 *, u8 *, Vec4 *);
extern void hover_ride_lights_update_00328BF8(u8 *o, u8 *s);

/* Update for a ride that carries the hero between stops along splines. It idles until activated,
   waits at a stop for a destination to be confirmed, and flies there; each frame it adds a hover
   bob and runs engine sound, exhaust and lights. */
void hover_ride_update(u8 *moby) {
    Vec4 old_pos;
    Vec4 old_rot;
    Vec4 movement;
    f32 bob_height;
    f32 bob_roll;
    f32 bob_pitch;
    u8 *pvars;
    s32 stop;
    f32 *rot_ptr;

    pvars = *(u8 **)(moby + 104);
    if (moby[32] == 0) {
        shuttle_init(moby, pvars);
    }
    old_pos = *(Vec4 *)(moby + 16);
    old_rot = *(Vec4 *)(moby + 240);
    *(Vec4 *)(moby + 16) = *(Vec4 *)(pvars + 432);
    *(Vec4 *)(moby + 240) = *(Vec4 *)(pvars + 448);
    hover_ride_unlock_stops_00328BF8(moby, pvars);
    switch (moby[32]) {
    case 1:
        hover_ride_activate_00328BF8(moby, pvars);
        if (*(s32 *)(pvars + 112) != 0) {
            hover_ride_go_to_stop_00328BF8(moby, pvars, hover_ride_choose_stop_00328BF8(moby, pvars));
        }
        break;
    case 2:
        if (hero_is_on_moby_00328BF8((s32)moby) != 0) {
            hover_ride_show_prompt_00328BF8((s32)moby, (Obj329158_00328BF8 *)pvars);
            if (hover_ride_prompt_confirmed_00328BF8(moby, pvars) != 0) {
                moby_set_state_00328BF8(moby, 3, -1);
                stop = hover_ride_stop_at_spline_end_00328BF8(moby, pvars, ((S_00328BF8 *)pvars)->ids[((S_00328BF8 *)pvars)->cur]);
                hover_ride_start_flight_00328BF8(moby, pvars, ((S_00328BF8 *)pvars)->ids[((S_00328BF8 *)pvars)->cur], ((S_00328BF8 *)pvars)->next[stop]);
                *(s32 *)(pvars + 348) = stop;
            }
        } else {
            hover_ride_go_to_stop_00328BF8(moby, pvars, hover_ride_choose_stop_00328BF8(moby, pvars));
        }
        break;
    case 3:
        if (shuttle_fly_path(moby, pvars) == 0) {
            moby_set_state_00328BF8(moby, 2, -1);
            hover_ride_end_flight_00328BF8((s32)moby, pvars);
        } else if (*(s32 *)(pvars + 128) == 0) {
            *(s32 *)(pvars + 128) = hero_is_on_moby_00328BF8((s32)moby);
            if (*(s32 *)(pvars + 128) == 0) {
                func_L05_00329C58_00328BF8((s32)moby, pvars);
            }
        }
        break;
    }
    rot_ptr = (f32 *)(moby + 240);
    *(Vec4 *)(pvars + 432) = *(Vec4 *)(moby + 16);
    *(Vec4 *)(pvars + 448) = *(Vec4 *)rot_ptr;
    hover_ride_bob_00328BF8(moby, pvars, &bob_height, &bob_roll, &bob_pitch);
    *(f32 *)(moby + 24) += bob_height;
    *(f32 *)(moby + 240) = angle_add(*(f32 *)(moby + 240), bob_roll);
    *(f32 *)(moby + 244) = angle_add(*(f32 *)(moby + 244), bob_pitch);
    vec_sub_ba(&movement, moby + 16, &old_pos);
    moby_record_motion(pvars + 48, &movement, &old_rot, rot_ptr);
    if (hero_is_on_moby_00328BF8((s32)moby) != 0 && moby[32] == 3) {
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
void hover_ride_set_rest_pose(u8 *pvars, Vec4 pos, Vec4 rot) {
    *(Vec4 *)(pvars + 432) = pos;
    *(Vec4 *)(pvars + 448) = rot;
}
/* localdecomp:end func_L05_00328E98 */

/* localdecomp:start func_L05_00328EC0 */

extern void hover_ride_set_rest_pose(u8 *obj, Vec4 a, Vec4 b);

/* Moves the ride to a position and rotation and makes them its rest pose. */
void hover_ride_set_pose(u8 *moby, u8 *pvars, Vec4 pos, Vec4 rot) {
    *(Vec4 *)(moby + 16) = pos;
    *(Vec4 *)(moby + 240) = rot;
    hover_ride_set_rest_pose(pvars, pos, rot);
}
/* localdecomp:end func_L05_00328EC0 */

/* localdecomp:start func_L05_00328F00 */
extern s32 point_in_cuboid(void *, s32, s32);
extern void progress_flag_set(s32);
extern void hover_ride_lights_spawn(s32, u8 *);
extern u8 hero_position[];
extern u8 progress_flags[];
extern s32 level_current;

/* Activates the dormant ride once its progress flag is set or the hero enters its trigger
   cuboid: enables collision, shows it, sets the flag and spawns its lights. */
void hover_ride_activate(u8 *moby, u8 *pvars) {
    s32 flag = *(s32 *)(pvars + 0x78);
    if (flag == -1 || (progress_flags[flag + level_current * 16] & 0x80) == 0) {
        if (*(s32 *)(pvars + 0x74) == -1) {
            return;
        }
        if (point_in_cuboid(hero_position, *(s32 *)(pvars + 0x74), 0) == 0) {
            return;
        }
    }
    *(s32 *)(pvars + 0x70) = 1;
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    *(u16 *)(moby + 0x34) &= ~1;
    if (*(s32 *)(pvars + 0x74) != -1 && *(s32 *)(pvars + 0x78) != -1 && (progress_flags[*(s32 *)(pvars + 0x78) + level_current * 16] & 0x80) == 0) {
        progress_flag_set(*(s32 *)(pvars + 0x78));
    }
    hover_ride_lights_spawn((s32)moby, pvars);
}
/* localdecomp:end func_L05_00328F00 */

/* localdecomp:start func_L05_00328FF8 */
extern u8 hero[];

/* from rac2-decomp's func_L00_00324120, renamed, constants adapted */
s32 hero_is_on_moby(s32 moby) {
    u8 *hero_data = hero;
    if (*(s32 *)(hero_data + 0x25cc) == 3 || *(s32 *)(hero_data + 0x25c4) == 0x1B) {
        if (*(s32 *)(hero_data + 0x538) != moby)
            goto Lzero;
        return 1;
    }
    if (*(short *)(hero_data + 0x36e) != 0)
        goto Lzero;
    if (*(s32 *)(hero_data + 0x35c) == moby) {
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
s32 hover_ride_stop_at_spline_end(u8 *moby, u8 *pvars, s32 spline) {
    s32 best = -1;
    f32 best_distance = 9999.0f;
    s32 *points = map_path_table[spline];
    s32 i;
    f32 distance;
    for (i = 0; i < 4; i++) {
        s32 cuboid = *(s32 *)(pvars + 0x90 + i * 4);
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
void hover_ride_sound_update(u8 *moby, u8 *pvars) {
    if (*(s16 *)(moby + 0xAA) == 0x1C82) {
        if (moby[0x20] == 3 && *(f32 *)(pvars + 0x168) > 0.0f) {
            if (sound_slot_active_for_moby(moby, *(s32 *)(pvars + 0x16C))) {
                s32 sound_index = *(s32 *)(pvars + 0x16C);
                u8 *sound_slot = sound_slots_base + sound_index * 128;

                if (*(s16 *)(sound_slot + 0xCA) == 0) {
                    if (sound_index != -1) {
                        if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                            sound_stop(sound_index);
                        }
                    }
                    *(s32 *)(pvars + 0x16C) = -1;
                }
            }
            if (!sound_slot_active_for_moby(moby, *(s32 *)(pvars + 0x16C))) {
                s32 sound_index = *(s32 *)(pvars + 0x16C);

                if (sound_index != -1) {
                    u8 *sound_slot = sound_slots_base + sound_index * 128;

                    if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                        return;
                    }
                }
                *(s32 *)(pvars + 0x16C) = moby_play_sound(1, 4, moby);
            }
        } else {
            if (sound_slot_active_for_moby(moby, *(s32 *)(pvars + 0x16C))) {
                s32 sound_index = *(s32 *)(pvars + 0x16C);
                u8 *sound_slot = sound_slots_base + sound_index * 128;

                if (*(s16 *)(sound_slot + 0xCA) == 1) {
                    if (sound_index != -1) {
                        if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                            sound_stop(sound_index);
                        }
                    }
                    *(s32 *)(pvars + 0x16C) = -1;
                }
            }
            if (!sound_slot_active_for_moby(moby, *(s32 *)(pvars + 0x16C))) {
                s32 sound_index = *(s32 *)(pvars + 0x16C);

                if (sound_index != -1) {
                    u8 *sound_slot = sound_slots_base + sound_index * 128;

                    if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                        return;
                    }
                }
                *(s32 *)(pvars + 0x16C) = moby_play_sound(0, 4, moby);
            }
        }
    } else {
        if (moby[0x20] == 3 && *(f32 *)(pvars + 0x168) > 0.0f) {
            if (!sound_slot_active_for_moby(moby, *(s32 *)(pvars + 0x16C))) {
                if (D_L05_001FEEB6_00329120[0] != 0xFF) {
                    *(s32 *)(pvars + 0x16C) = class_sound_play(0, 4, moby, 0x1626);
                }
            }
        } else {
            s32 sound_index = *(s32 *)(pvars + 0x16C);

            if (sound_index != -1) {
                u8 *sound_slot = sound_slots_base + sound_index * 128;

                if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                    sound_stop(sound_index);
                }
            }
            *(s32 *)(pvars + 0x16C) = -1;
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
void hover_ride_exhaust(u8 *moby, u8 *pvars, vu0_v4 prev_pos) {
    vu0_v4 velocity;
    vu0_v4 pos;
    vu0_v4 offset;
    s32 i;
    s32 shade;
    s32 spin;
    f32 size;
    u32 color;

    if (moby[0x20] == 3 && *(f32 *)(pvars + 0x168) > 0.0f) {
        for (i = 0; i < 2; i++) {
            pos = *(vu0_v4 *)(moby + 0x10);
            vec_rotate_by_matrix(&offset, (vu0_v4 *)D_L05_001DC8F0_003293B0 + i, moby + 0xC0);
            vec_add_ab(&pos, &pos, &offset);
            vec_scale(&velocity, moby + 0xC0, *(f32 *)(pvars + 0x168) * D_L05_001DC91C_003293B0);
            shade = rand_int(0x10, 0x20);
            color = 0x7F000000 | ((shade + 8) << 16) | (shade << 8) | shade;
            spin = rand_int(0, 2) - 1;
            particle_spawn_smoke(&pos, 0.25f, 0.8f, 1.01f, rand_range(0.5f, 0.75f) * 210000.0f, spin, &velocity, color, 0);
            vec_sub_ba(&offset, &prev_pos, moby + 0x10);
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

/* Spawns any missing light particles on the ride, one for each of 8 table rows; rows without the
   flag at +0x30 are skipped unless pvar +0x84 is set. */
void hover_ride_lights_spawn(s32 moby, u8 *pvars) {
    u8 *row = hover_ride_light_table;
    s32 *light = (s32 *)(pvars + 0x130);
    s32 i;
    for (i = 0; i < 8; i++) {
        if (*light == 0) {
            if (*(s32 *)(pvars + 0x84) != 0 || *(s32 *)(row + 0x30) != 0) {
                *light = particle_spawn_on_moby(row + 0x10, moby, *(s32 *)(row + 0x28), -1, *(s32 *)row, -1,
                                          *(f32 *)(row + 0x24) * 210000.0f, *(f32 *)(row + 0x20), *(s32 *)(row + 0x2C), -1, 1.0f, 0, 0);
            }
        }
        light++;
        row += 0x40;
    }
}
/* localdecomp:end func_L05_00329618 */

/* localdecomp:start func_L05_003296F8 */
extern s32 *map_path_table[];
extern u8 hover_ride_light_table[];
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
void hover_ride_lights_update(u8 *moby, u8 *pvars) {
    s32 old_mode = *(s32 *)(pvars + 0x88);
    s32 state;
    s32 mode;
    s32 i;
    s32 color;
    f32 size_scale;
    u8 *row;
    u8 **light;
    u8 *particle;

    if (*(s32 *)(pvars + 0x84) != 0) {
        *(s32 *)(pvars + 0x88) = 2;
    } else {
        *(s32 *)(pvars + 0x88) = 1;
    }
    state = moby[0x20];
    if (state == 2) {
        *(s32 *)(pvars + 0x88) = 3;
    } else if (state == 3) {
        if (!((s32)*(f32 *)(pvars + 0x164) < *map_path_table[*(s32 *)(pvars + 0x160)] - 2)) {
            *(s32 *)(pvars + 0x88) = 3;
        }
    }
    mode = *(s32 *)(pvars + 0x88);
    if (mode == old_mode) {
        return;
    }
    switch (mode) {
    case 1:
        color = hover_ride_light_mode_1_color;
        row = hover_ride_light_table;
        light = (u8 **)(pvars + 0x130);
        for (i = 0; i < 8; i++) {
            if (*(s32 *)(row + 0x30) != 0) {
                particle = *light;
                *(s32 *)(particle + 4) = color;
                *(f32 *)(particle + 0xC) = *(f32 *)(row + 0x24) * 210000.0f;
            }
            light++;
            row += 0x40;
        }
        break;
    case 2:
        color = hover_ride_light_mode_2_color;
        row = hover_ride_light_table;
        light = (u8 **)(pvars + 0x130);
        for (i = 0; i < 8; i++) {
            if (*(s32 *)(row + 0x30) != 0) {
                particle = *light;
                *(s32 *)(particle + 4) = color;
                *(f32 *)(particle + 0xC) = *(f32 *)(row + 0x24) * 210000.0f;
            }
            light++;
            row += 0x40;
        }
        break;
    case 3:
        color = hover_ride_light_mode_3_color;
        size_scale = hover_ride_light_mode_3_scale;
        row = hover_ride_light_table;
        light = (u8 **)(pvars + 0x130);
        for (i = 0; i < 8; i++) {
            if (*(s32 *)(row + 0x30) != 0) {
                particle = *light;
                *(s32 *)(particle + 4) = color;
                *(f32 *)(particle + 0xC) = *(f32 *)(row + 0x24) * size_scale * 210000.0f;
            }
            light++;
            row += 0x40;
        }
        break;
    }
}
/* localdecomp:end func_L05_003296F8 */

/* localdecomp:start func_L05_003298C0 */
typedef struct {
    u8 p0[0x90];
    s32 t90[4];
    s32 tA0[4];
    u8 pB0[0xD0 - 0xB0];
    s32 tD0[4];
    s32 tE0[4];
    s32 tF0[4];
    s32 t100[4];
    s32 t110[4];
    s32 t120[4];
} HoverRideStopVars;

/* Unlocks pending destinations: when an entry's progress flag is set or the hero enters its
   cuboid, gives the matching stop its departure spline and message and removes the entry. */
void hover_ride_unlock_stops(u8 *moby, HoverRideStopVars *pvars) {
    s32 i;
    s32 stop;
    s32 flag;

    for (i = 0; i < 4; i++) {
        if (pvars->tE0[i] != -1) {
            flag = pvars->t110[i];
            if (flag == -1 || (progress_flags[flag + level_current * 16] & 0x80) == 0) {
                if (pvars->t100[i] == -1) {
                    continue;
                }
                if (point_in_cuboid(hero_position, pvars->t100[i], 0) == 0) {
                    continue;
                }
            }
            for (stop = 0; stop < 4 && pvars->tE0[i] != pvars->t90[stop]; stop++) {
            }
            pvars->tA0[stop] = pvars->tF0[i];
            pvars->tD0[stop] = pvars->t120[i];
            pvars->tE0[i] = -1;
            if (pvars->t100[i] != -1 && (progress_flags[pvars->t110[i] + level_current * 16] & 0x80) == 0) {
                progress_flag_set(pvars->t110[i]);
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
extern u8 *hero_pad;

/* Returns 1 if the prompt in slot 9 is up and button 0x10 was just pressed. */
s32 hover_ride_prompt_confirmed(void) {
    s32 confirmed = 0;
    if (D_L05_002D3FB0[0] == 9) {
        if (*(s32 *)(hero_pad + 0x1A4) & 0x10) confirmed = 1;
    }
    return confirmed;
}
/* localdecomp:end func_L05_00329AD0 */

/* localdecomp:start func_L05_00329B00 */
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 *map_path_table[];
extern vu0_v4 hover_ride_spline_offsets[];

/* Writes 7 points into the spline at pvar +0x7C from local offsets placed by the moby's position
   and orientation. */
void hover_ride_build_spline(s32 moby_ptr, char *pvars) {
    u8 *moby = (u8 *)moby_ptr;
    vu0_v4 *point = (vu0_v4 *)(map_path_table[*(s32 *)(pvars + 0x7C)] + 4);
    vu0_v4 *offset = hover_ride_spline_offsets;
    s32 i;
    for (i = 0; i < 7; i++) {
        vec_rotate_by_matrix(point, offset, moby + 0xC0);
        vec_add_ab(point, point, moby + 0x10);
        point++;
        offset++;
    }
}
/* localdecomp:end func_L05_00329B00 */

/* localdecomp:start func_L05_00329B98 */
extern u16 D_001A7466[];
extern void hover_ride_build_spline(s32, char *);
/* Rebuilds the 7 moby-relative spline points and publishes that spline's index in D_001A7466. */
void hover_ride_publish_spline(s32 moby, char *pvars) {
    hover_ride_build_spline(moby, pvars);
    D_001A7466[0] = *(u16 *)(pvars + 124);
}
/* localdecomp:end func_L05_00329B98 */

/* localdecomp:start func_L05_00329BC8 */
extern u8 hero[];
extern s32 *map_path_table[];
extern void hover_ride_publish_spline(s32, char *);
extern void func_L05_00329C88(s32, u8 *);

/* Per-frame work while carrying the hero: holds two hero timers, refreshes the moby-relative
   spline and, near the end of the flight path, clears pvar +0x8C. */
void hover_ride_carry_hero(s32 moby, u8 *pvars) {
    u8 *hero_data = hero;
    *(s16 *)(hero_data + 0x212) = 5;
    *(s16 *)(hero_data + 0x214) = 10;
    hover_ride_publish_spline(moby, (char *)pvars);
    if ((s32)*(f32 *)(pvars + 0x164) >= *map_path_table[*(s32 *)(pvars + 0x160)] - 2) {
        func_L05_00329C88(moby, pvars);
    }
}
/* localdecomp:end func_L05_00329BC8 */

/* localdecomp:start func_L05_00329C58 */
/* Sets the word at pvar +0x80. */
void func_L05_00329C58(s32 moby, void *pvars) {
    *(s32 *)((u8 *)pvars + 0x80) = 1;
}
/* localdecomp:end func_L05_00329C58 */

/* localdecomp:start func_L05_00329C68 */
extern void func_L05_00329C88(s32, u8 *);
/* Arrival cleanup: clears the words at pvar +0x80 and +0x8C. */
void hover_ride_end_flight(s32 moby, u8 *pvars) {
    *(s32 *)(pvars + 128) = 0;
    func_L05_00329C88(moby, pvars);
}
/* localdecomp:end func_L05_00329C68 */

/* localdecomp:start func_L05_00329C88 */
/* from rac4-decomp's func_01EFDCD4 */
void func_L05_00329C88(s32 moby, u8 *pvars) {
    if (*(s32 *)(pvars + 0x8C) != 0) {
        *(s32 *)(pvars + 0x8C) = 0;
    }
}
/* localdecomp:end func_L05_00329C88 */

/* localdecomp:start func_L05_00329CA0 */
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);

/* Advances the hover animation and returns this frame's bob: a height change and two small tilt
   angles. */
void hover_ride_bob(void *moby, u8 *pvars, f32 *height_delta, f32 *roll, f32 *pitch) {
    f32 phase = angle_add(*(f32 *)(pvars + 0x150), 0.0418879054f);
    *(f32 *)(pvars + 0x150) = phase;
    *height_delta = fast_sin(phase) * 0.2f;
    *roll = fast_sin(*(f32 *)(pvars + 0x154)) * 0.0785398185f * fast_sin(*(f32 *)(pvars + 0x158));
    *pitch = fast_sin(*(f32 *)(pvars + 0x154)) * 0.0785398185f * fast_cos(*(f32 *)(pvars + 0x158));
    *(f32 *)(pvars + 0x154) = angle_add(*(f32 *)(pvars + 0x154), 0.0244346112f);
    *(f32 *)(pvars + 0x158) = angle_add(*(f32 *)(pvars + 0x158), 0.0349065885f);
}
/* localdecomp:end func_L05_00329CA0 */

/* localdecomp:start func_L05_00329DA8 */
typedef struct { s32 e[4]; } HoverRideCallCuboids;
extern s32 point_in_cuboid(void *, s32, s32);
extern f32 vec_distance(void *, void *);
extern u8 hero_position[];
extern u8 *cuboids;

/* Picks the stop the ride should go to: the one whose call cuboid holds the hero, otherwise the
   stop nearest him. If that nearest stop has a call cuboid, the current stop is kept. */
s32 hover_ride_choose_stop(u8 *moby, u8 *pvars) {
    s32 *call_cuboids = (s32 *)(pvars + 0xC0);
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
        s32 cuboid = *(s32 *)(pvars + 0x90 + i * 4);
        if (cuboid != -1) {
            f32 distance = vec_distance(hero_position, cuboids + (cuboid << 7) + 0x30);
            if (distance < best_distance) {
                best_distance = distance;
                best = i;
            }
        }
    }
    if (((HoverRideCallCuboids *)call_cuboids)->e[best] != -1) {
        return *(s32 *)(pvars + 0x15C);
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
} S_329ED0_00329ED0;

extern s32 *map_path_table_00329ED0[];
extern u8 *cuboids_00329ED0;
extern f32 vec_distance(void *, void *);
extern f32 fast_atan2(f32, f32);
extern void moby_set_state_00329ED0(void *, s32, s32);
extern s32 class_9bb_call_first_handler(void *, void *, void *, s32, s32);
extern void hover_ride_set_rest_pose_00329ED0(u8 *obj, Vec4 a, Vec4 b);
extern void hover_ride_start_flight_00329ED0(u8 *a0, u8 *a1, s32 a2, s32 a3);

/* Sends the ride to a stop unless it is already there: flies the stop's approach spline if it
   has one, otherwise places it at the stop's cuboid directly. */
void hover_ride_go_to_stop(u8 *moby, S_329ED0_00329ED0 *pvars, s32 stop) {
    u8 *cuboid = cuboids_00329ED0 + (pvars->n[stop] << 7);
    Vec4 pos;
    Vec4 rot;
    s32 *points;
    f32 reach;

    if (stop == pvars->cur) {
        if (pvars->w[stop] != -1) {
            points = map_path_table_00329ED0[pvars->w[stop]];
            reach = vec_distance(cuboid + 0x30, points + 4) + 5.0f;
        } else {
            reach = 10.0f;
        }
        if (vec_distance(cuboid + 0x30, moby + 0x10) <= reach) {
            return;
        }
    }
    if (pvars->w[stop] != -1) {
        points = map_path_table_00329ED0[pvars->w[stop]];
        pos = *(Vec4 *)(points + 4);
        qzero(&rot);
        rot.v[2] = fast_atan2(((f32 *)points)[8] - ((f32 *)points)[4], ((f32 *)points)[9] - ((f32 *)points)[5]);
        moby_set_state_00329ED0(moby, 3, -1);
    } else {
        pos = *(Vec4 *)(cuboid + 0x30);
        rot = *(Vec4 *)(cuboid + 0x70);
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
extern s32 *map_path_table[];
extern u8 *cuboids;
extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);
__asm__(".extern D_L05_001DC8BC, 4");
extern f32 hover_ride_lead_out_length;

/* Starts a flight along a spline ending at a cuboid: resets speed, sets up a lead-in from the
   current position if the ride is not at the first point, and a lead-out point ahead of the
   cuboid. */
void hover_ride_start_flight(u8 *moby, u8 *pvars, s32 spline, s32 cuboid) {
    s32 *points;
    f32 distance;
    s32 cuboid_offset;

    *(s32 *)(pvars + 0x168) = 0;
    qzero(pvars + 0x170);
    *(s32 *)(pvars + 0x160) = spline;
    points = map_path_table[spline];
    if (vec_distance(moby + 0x10, points + 4) < 0.01f) {
        *(s32 *)(pvars + 0x164) = 0;
        *(vu0_q *)(pvars + 0x180) = *(vu0_q *)(points + 4);
        *(f32 *)(pvars + 0x18C) = -1.0f;
    } else {
        *(f32 *)(pvars + 0x164) = -1.0f;
        *(vu0_q *)(pvars + 0x180) = *(vu0_q *)(moby + 0x10);
        *(f32 *)(pvars + 0x18C) = vec_distance(moby + 0x10, points + 4);
    }
    cuboid_offset = cuboid << 7;
    *(vu0_q *)(pvars + 0x190) = *(vu0_q *)((u8 *)(cuboid_offset + (s32)cuboids) + 0x30);
    distance = vec_distance(cuboids + cuboid_offset + 0x30, (u8 *)points + points[0] * 16);
    {
        f32 lead_length = hover_ride_lead_out_length;
        u8 *cuboid_data = cuboids + cuboid_offset;
        *(f32 *)((u8 *)points + ((points[0] - 1) << 4) + 0x1C) = distance;
        vec_set_length(pvars + 0x1A0, cuboid_data, lead_length);
    }
    vec_add_ab(pvars + 0x1A0, pvars + 0x1A0, (u8 *)(cuboid_offset + (s32)cuboids) + 0x30);
    distance = vec_distance(pvars + 0x1A0, cuboids + cuboid_offset + 0x30);
    {
        f32 lead_length2 = hover_ride_lead_out_length;
        *(f32 *)(pvars + 0x19C) = distance;
        *(f32 *)(pvars + 0x1AC) = lead_length2;
    }
}
/* localdecomp:end func_L05_0032A0B0 */

/* localdecomp:start func_L05_0032A238 */
/* Advances a path position (segment plus fraction) by a distance, using each segment's length,
   and stores the segment reached in out. Negative positions are on the lead-in segment, and out
   is -1 there. */
f32 hover_ride_path_advance(u8 *pvars, s32 *points, s32 *segment, f32 position, f32 distance) {
    f32 remaining = 1.0f;
    f32 step;
    f32 d;
    f32 used;
    s32 i;

    while (remaining > 0.0f) {
        if (position < 0.0f) {
            *segment = -1;
            step = distance / *(f32 *)(pvars + 0x18C) * remaining;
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
            step = distance / *(f32 *)((u8 *)points + (i << 4) + 0x1C) * remaining;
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
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V_32A;
extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
static __inline__ void copy_v4_32A(V_32A *d, V_32A *s) { *d = *s; }
/* Writes to dst the point at fraction t of a path segment, including the lead-in before the
   first point and the lead-out after the last. */
void hover_ride_path_point(u8 *pvars, u8 *path, s32 segment, f32 *dst, f32 t) {
    V_32A from;
    V_32A to;
    V_32A *points = (V_32A *)path;
    s32 count = *(s32 *)path;
    if (segment >= count) {
        from = *(V_32A *)(pvars + 0x190);
        to = *(V_32A *)(pvars + 0x1A0);
    } else if (segment == count - 2) {
        copy_v4_32A(&from, &points[segment + 1]); copy_v4_32A(&to, &points[segment + 2]);
    } else if (segment == count - 1) {
        from = points[segment + 1];
        to = *(V_32A *)(pvars + 0x190);
    } else {
        if (segment < 0) {
            from = *(V_32A *)(pvars + 0x180);
        } else {
            from = points[segment + 1];
        }
        to = points[segment + 2];
    }
    vec3_lerp(dst, (f32 *)&from, (f32 *)&to, t);
}
/* localdecomp:end func_L05_0032A360 */
