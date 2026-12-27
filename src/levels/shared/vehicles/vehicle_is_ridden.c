#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_18.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_is_ridden.h"
#include "pvars/shared_vehicles.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/sound.h"
#include "structs/globals_vehicles.h"
#include "structs/render_types.h"
#include "structs/vehicles_types.h"

typedef struct VehiclePvars {
    u8 pad0[0x30];
    f32 health;
    s16 max_health;
    s16 hurt_frames;
    u8 pad38[0x48];
    s32 unk_80;
    u8 pad84[0x2FE];
    u8 unk_382;
    u8 pad383[0x7D];
    vu0_q spawn_pos;
    vu0_q spawn_rot;
} VehiclePvars;

/* declared by functions of L18_00350FB0.c, which this file was cut from */
extern void vec_set_length(void *, void *, f32);

/* localdecomp:start func_L18_003537D8 */
/* Returns whether the moby's sub-state is 5, the state in which the hero is riding the vehicle. */
s32 vehicle_is_ridden(struct Moby *moby) {
    return moby->behavior == 5;
}
/* localdecomp:end func_L18_003537D8 */

/* localdecomp:start func_L18_003537E8 */

extern struct GameCameraBlock game_camera_block_l18[];
extern void rumble_start_id(s32, s32);
extern s32 moby_play_sound(s32, s32, void *);

/* Feedback for the vehicle taking a hit: starts rumble 18, writes values into the camera block
   that probably set off a screen shake, and plays the moby's sound 6. */
void vehicle_hit_feedback(void *moby) {
    ((s32 (*)(s32, s32))rumble_start_id)(18, 0);
    game_camera_block_l18[2].unk_08 = 25;
    game_camera_block_l18[3].unk_08 = 25;
    game_camera_block_l18[2].unk_00 = 0.5f;
    game_camera_block_l18[3].unk_00 = 0.2f;
    game_camera_block_l18[4].unk_00 = 0.02f;
    game_camera_block_l18[4].unk_08 = 25;
    game_camera_block_l18[2].unk_0C = 0;
    moby_play_sound(6, 0, moby);
}
/* localdecomp:end func_L18_003537E8 */

/* localdecomp:start func_L18_00353870 */
typedef struct VehicleSoundPvars {
    u8 pad0[0x290];
    u8 unk_290[0x20];
    f32 unk_2B0;
    u8 pad2B4[0x430 - 0x2B4];
    s8 engine_sound;
    s8 unk_431;
    s8 unk_432;
    s8 unk_433;
    s32 sound_mode;
    f32 unk_438;
} VehicleSoundPvars;

extern u8 sound_slots_base[];
extern f32 hero_stick_y __attribute__((section(".data")));
extern void sound_stop(s32);
extern void sound_set_volume(s32, s32);
extern void sound_set_pitch(s32, s32);
extern s32 lerp_int(s32, s32, f32);
extern f32 vec_length(void *);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);

/* Runs the vehicle's looping sounds. The mode in pvars says whether it is ridden, waiting or
   destroyed; loops are started and stopped on each change, and while ridden their volume and
   pitch follow the velocity, a value at pvar +0x2B0 and the hero's stick input. */
void vehicle_sound_update(struct Moby *moby) {
    VehicleSoundPvars *pvars = (VehicleSoundPvars *)*(u8 **)&moby->pvar;
    s32 state = pvars->sound_mode;
    f32 amount;

    switch (state) {
    case 2:
        if (moby->class_byte != 10 && moby->class_byte != 7 && moby->class_byte != 8) {
            pvars->sound_mode = 1;
        }
        break;
    /* Mode 1: nobody aboard. Mode 0: ridden. Mode 2: destroyed. */
    case 1:
        if (vehicle_is_ridden(moby) == state) {
            {
                s32 h = pvars->unk_431;
                if (h != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (h << 7));
                    if (e->owner == moby && e->state != 0) {
                        sound_stop(h);
                    }
                }
                pvars->unk_431 = -1;
            }
            pvars->sound_mode = 0;
            break;
        }
        if (moby->class_byte == 10) {
            {
                s32 h = pvars->unk_431;
                if (h != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (h << 7));
                    if (e->owner == moby && e->state != 0) {
                        sound_stop(h);
                    }
                }
                pvars->unk_431 = -1;
            }
            {
                s32 h = pvars->unk_432;
                if (h != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (h << 7));
                    if (e->owner == moby && e->state != 0) {
                        sound_stop(h);
                    }
                }
                pvars->unk_432 = -1;
            }
            {
                s32 h = pvars->engine_sound;
                if (h != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (h << 7));
                    if (e->owner == moby && e->state != 0) {
                        sound_stop(h);
                    }
                }
                pvars->engine_sound = -1;
            }
            {
                s32 h = pvars->unk_433;
                if (h != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (h << 7));
                    if (e->owner == moby && e->state != 0) {
                        sound_stop(h);
                    }
                }
                pvars->unk_433 = -1;
            }
            moby_play_sound(0, 0, moby);
            pvars->sound_mode = 2;
            break;
        }
        {
            s32 h = pvars->unk_431;
            struct SoundSlot *e;
            if (h == -1 || (e = (struct SoundSlot *)(sound_slots_base + (h << 7)), e->owner != moby) || e->state == 0) {
                pvars->unk_431 = moby_play_sound(3, 4, moby);
            }
        }
        {
            s32 h = pvars->unk_431;
            if (h != -1) {
                struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (h << 7));
                if (e->owner == moby && e->state != 0) {
                    sound_set_volume(h, 0x300);
                }
            }
        }
        break;
    case 0:
        if (vehicle_is_ridden((u8 *)moby) == 0) {
            {
                s32 h = pvars->unk_432;
                if (h != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (h << 7));
                    if (e->owner == moby && e->state != 0) {
                        sound_stop(h);
                    }
                }
                pvars->unk_432 = -1;
            }
            {
                s32 h = pvars->engine_sound;
                if (h != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (h << 7));
                    if (e->owner == moby && e->state != 0) {
                        sound_stop(h);
                    }
                }
                pvars->engine_sound = -1;
            }
            {
                s32 h = pvars->unk_433;
                if (h != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (h << 7));
                    if (e->owner == moby && e->state != 0) {
                        sound_stop(h);
                    }
                }
                pvars->unk_433 = -1;
            }
            pvars->sound_mode = 1;
            break;
        }
        if (moby->class_byte == 10) {
            {
                s32 h = pvars->unk_432;
                if (h != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (h << 7));
                    if (e->owner == moby && e->state != 0) {
                        sound_stop(h);
                    }
                }
                pvars->unk_432 = -1;
            }
            {
                s32 h = pvars->engine_sound;
                if (h != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (h << 7));
                    if (e->owner == moby && e->state != 0) {
                        sound_stop(h);
                    }
                }
                pvars->engine_sound = -1;
            }
            {
                s32 h = pvars->unk_433;
                if (h != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (h << 7));
                    if (e->owner == moby && e->state != 0) {
                        sound_stop(h);
                    }
                }
                pvars->unk_433 = -1;
            }
            moby_play_sound(0, 0, moby);
            pvars->sound_mode = 2;
            break;
        }
        {
            s32 h = pvars->engine_sound;
            struct SoundSlot *e;
            if (h == -1 || (e = (struct SoundSlot *)(sound_slots_base + (h << 7)), e->owner != moby) || e->state == 0) {
                pvars->engine_sound = moby_play_sound(2, 4, moby);
            }
        }
        {
            s32 h = pvars->unk_433;
            if (h != -1) {
                struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (h << 7));
                if (e->owner == moby && e->state != 0) {
                    f32 f = vec_length(pvars->unk_290);
                    f32 g;
                    s32 vol;
                    pvars->unk_438 = angle_add(pvars->unk_438, 0.07853982f);
                    g = fast_sin(pvars->unk_438);
                    vol = lerp_int(-0x17D, 0x477, f);
                    sound_set_pitch(pvars->engine_sound, vol + (s32)(g * 40.0f));
                    sound_set_volume(pvars->engine_sound, 0x300);
                }
            }
        }
        amount = fabs_asm(pvars->unk_2B0);
        if (amount > 1e-05f) {
            s32 vol;
            {
                s32 h = pvars->unk_433;
                struct SoundSlot *e;
                if (h == -1 || (e = (struct SoundSlot *)(sound_slots_base + (h << 7)), e->owner != moby) || e->state == 0) {
                    pvars->unk_433 = moby_play_sound(5, 4, moby);
                }
            }
            amount = amount * 3.3333333f;
            vol = lerp_int(0x28A, 0x348, amount);
            {
                s32 h = pvars->unk_433;
                if (h != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (h << 7));
                    if (e->owner == moby && e->state != 0) {
                        s32 pitch;
                        sound_set_volume(h, vol);
                        pitch = lerp_int(0, 0x2FA, amount);
                        sound_set_pitch(pvars->unk_433, pitch);
                    }
                }
            }
        } else {
            {
                s32 h = pvars->unk_433;
                if (h != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (h << 7));
                    if (e->owner == moby && e->state != 0) {
                        sound_stop(h);
                    }
                }
                pvars->unk_433 = -1;
            }
        }
        amount = hero_stick_y;
        if (amount > 0.0001f) {
            {
                s32 h = pvars->unk_432;
                struct SoundSlot *e;
                if (h == -1 || (e = (struct SoundSlot *)(sound_slots_base + (h << 7)), e->owner != moby) || e->state == 0) {
                    pvars->unk_432 = moby_play_sound(4, 4, moby);
                }
            }
            {
                s32 h = pvars->unk_432;
                if (h != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (h << 7));
                    if (e->owner == moby && e->state != 0) {
                        s32 vol = lerp_int(0, 0x200, amount);
                        s32 pitch = lerp_int(-0xFE, 0xFE, amount);
                        sound_set_volume(pvars->unk_432, vol);
                        sound_set_pitch(pvars->unk_432, pitch);
                    }
                }
            }
        } else {
            {
                s32 h = pvars->unk_432;
                if (h != -1) {
                    struct SoundSlot *e = (struct SoundSlot *)(sound_slots_base + (h << 7));
                    if (e->owner == moby && e->state != 0) {
                        sound_stop(h);
                    }
                }
                pvars->unk_432 = -1;
            }
        }
        break;
    }
}
/* localdecomp:end func_L18_00353870 */

/* localdecomp:start func_L18_00353F58 */
extern f32 vehicle_dying_smoke_size;
__asm__(".extern D_L18_001DD3B4, 4");
extern f32 D_L18_001DD3B8;
__asm__(".extern D_L18_001DD3B8, 4");
extern f32 vehicle_dying_smoke_rise_speed;
__asm__(".extern D_L18_001DD3BC, 4");
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern void moby_point_position(void *, s32, void *);
extern void fire_burst_spawn(void *, void *, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* While the vehicle is dying (state 9), emits particles at three of its joints and, on about one
   frame in 15, may set off an explosion at one of them. */
void vehicle_dying_effects(struct Moby *moby_arg, s32 pick_range, void *joints_arg) {
    struct Moby *moby = moby_arg;
    s32 *joints = (s32 *)joints_arg;
    vu0_v4 joint_pos;
    vu0_v4 drift;
    s32 blast_joint;
    s32 i;
    f32 size;

    if (moby->class_byte == 9) {
        if (rand_below(15) == 0) {
            blast_joint = rand_below(pick_range);
        } else {
            blast_joint = -1;
        }
        drift = (vu0_v4){0.0f, 0.0f, vehicle_dying_smoke_rise_speed * 0.020000001f, 0.0f};
        for (i = 0; i < 3; i++) {
            size = rand_range(vehicle_dying_smoke_size, vehicle_dying_smoke_size + 0.3f);
            moby_point_position(moby, joints[i], &joint_pos);
            fire_burst_spawn(&joint_pos, &drift, -100000.0f, size, D_L18_001DD3B8, 10, 2, 0, 2, 0x40, 0);
            fire_burst_spawn(&joint_pos, &drift, -100000.0f, size, D_L18_001DD3B8, 20, 2, 0, 2, 0x40, 0);
            if (blast_joint == i) {
                explosion_spawn(&joint_pos, 0, 5, 0, 5, 10, 0, 0, 0.5f, 0.0f, 0.0f, 2.0f,
                    0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
        }
    }
}
/* localdecomp:end func_L18_00353F58 */

/* localdecomp:start func_L18_00354198 */

typedef struct {
    char pad0[0x30];
    f32 health;
    char pad34[0x80 - 0x34];
    s32 unk_80;
} Vars;

typedef struct {
    char pad0[0x68];
    Vars *vars;
    char pad6C[0x96 - 0x6C];
    s16 state_timer;
} Moby;

extern Moby *hero_ridden_vehicle[];
extern s32 level_current;
extern void vehicle_hero_dismount(Moby *);
extern Iface *class_vtable_get_kind0(s32, s32);

/*
 * If the hero is riding the vehicle, takes him off it (when it still has health, or on level 20)
 * and starts rumble 28. Then, when pvar +0x80 is set, calls the class 6625 handler unless the
 * second argument is set; otherwise it clears the counter.
 */
void vehicle_release(Moby *moby, s32 skip_handler) {
    Vars *pvars = moby->vars;

    if (hero_ridden_vehicle[0] == moby) {
        if (pvars->health > 0.0f || level_current == 20) {
            vehicle_hero_dismount(moby);
        }
        rumble_start_id(28, 0);
    }
    if (pvars->unk_80 != 0) {
        if (skip_handler == 0) {
            class_vtable_get_kind0(6625, 108)->fn0(moby);
        }
    } else {
        moby->state_timer = 0;
    }
}
/* localdecomp:end func_L18_00354198 */

/* localdecomp:start func_L18_00354250 */
extern void moby_break_apart(void *, s32, void *, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32);

/* from the NTSC-U draft of `vehicle_explode_us` */
/* Blows the vehicle up: spawns the explosion and debris, plays its sound 0 and releases the
   hero. */
void vehicle_explode(void *moby_arg) {
    struct Moby *moby = moby_arg;
    vu0_v4 debris_velocity;
    struct VehicleExplodeVars *pvars = moby->pvar;
    explosion_spawn(&moby->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.5f, 10.0f, 0.0f, 2.0f,
                      0, 0, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    vec_set_length(&debris_velocity, &pvars->unk_290, 0.10000001f);
    moby_break_apart(moby, 0x3FF, &debris_velocity, 1, 0x23, -1.0f, 3.0f, 6.0f, 5.0f, 15.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
    moby_play_sound(0, 0, moby);
    vehicle_release(moby_arg, 1);
}
/* localdecomp:end func_L18_00354250 */

/* localdecomp:start func_L18_003543C8 */

__asm__(".extern D_001D545C, 16");
extern s32 vehicle_burn_duration;
__asm__(".extern D_L18_001DD3C0, 4");
extern u8 vehicle_dying_effect_joints[8];
__asm__(".extern D_L18_001DD308, 8");
extern u8 *damage_queue_get(void *, s32, s32);
extern void hud_health_show(s32);
extern s32 timer_tick_short(void *);
extern void vehicle_hit_feedback(void *);
extern void hero_death_done(void);
extern void moby_set_state(void *, s32, s32);
extern void vehicle_dying_effects(struct Moby *, s32, void *);
extern void vehicle_explode(void *);
extern void hero_change_state(s32, s32);


/* Handles damage, death and respawn of the vehicle. A hit takes health and starts 50 frames of
   invulnerability; at zero health it burns (state 9), explodes and hides (state 10), and after
   100 frames comes back at its starting position with full health. */
void vehicle_damage_update(struct Moby *moby) {
    VehiclePvars *pvars = (VehiclePvars *)*(u8 **)&moby->pvar;
    struct MobyHit *hit = damage_queue_get(moby, 1, 0);
    hud_health_show(25);
    timer_tick_short(&pvars->hurt_frames);
    if (hit != 0) {
        if (pvars->hurt_frames <= 0) {
            if (moby->class_byte != 9) {
                if (moby->class_byte != 10) {
                    f32 damage = hit->damage;
                    pvars->hurt_frames = 50;
                    pvars->health = pvars->health - damage;
                    vehicle_hit_feedback(moby);
                    if (pvars->health < 0.0f) pvars->health = 0.0f;
                    if (pvars->health <= 0.0f) {
                        moby->class_byte = 9;
                        moby->state_time = 0;
                    }
                }
            }
        }
        moby->hit = 0xFF;
    }
    if (moby->class_byte == 10) {
        if (moby->state_time >= 101) {
            moby->collision = ((VehicleMobyDef *)*(u8 **)&moby->pclass)->collision;
            moby->mode_flags = moby->mode_flags & 0xFFBE;
            if (pvars->unk_80 == 0) {
                moby->class_byte = 0;
            } else {
                vehicle_hero_dismount(moby);
                hero_death_done();
                pvars->unk_382 = 1;
                moby->class_byte = 0;
            }
            moby_set_state(moby, 0, 3);
            *(vu0_q *)&moby->position = pvars->spawn_pos;
            *(vu0_q *)&moby->rotation = pvars->spawn_rot;
            pvars->health = (f32)pvars->max_health;
        }
    } else if (moby->class_byte == 9) {
        vehicle_dying_effects(moby, 6, vehicle_dying_effect_joints);
        if (moby->state_time > (vehicle_burn_duration * 5 + 2) / 6) {
            moby->class_byte = 10;
            moby_set_state(moby, 0, 8);
            moby->collision = 0;
            moby->mode_flags = moby->mode_flags | 0x41;
            vehicle_explode(moby);
            if (level_current == 0x14) {
                hero_change_state(0x86, 1);
            }
        }
    }
}
/* localdecomp:end func_L18_003543C8 */

/* localdecomp:start func_L18_003545D0 */


extern struct Moby *vehicle_moby_instances;
extern s32 level_custom_gravity_vehicle;
extern u8 progress_flags[];
extern s32 hero_moby[];
extern s32 hero_state[];
extern u8 D_00142703[];
extern struct Pad *hero_pad;
extern u16 D_001A8B50[];
extern s32 D_L18_001DFC40;
extern s32 D_L18_001DFC48;
extern s32 D_L18_001DFC90;
extern u8 game_camera_block_l18_003545D0[];
extern struct Hero hero;

extern void moby_remove(void *);
extern void mat3_identity(void *);
extern void gravity_direction(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern f32 jet_distance(void *, void *);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void help_queue_add(s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 timer_tick(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void vehicle_state_init(void *);
extern void vehicle_hero_dismount_second(void *);
extern void vehicle_update_riding_hero(void *);
extern void vehicle_drive_update(void *);
extern void vehicle_weapon_update(void *);
extern void vehicle_hover_bob(void *);
extern void vehicle_animate_parts(void *);
extern void vehicle_sound_update_003545D0(void *);
extern void vehicle_drift_update(void *);

/* Main update of the rideable vehicle. Sets it up, scales it in, waits for the hero to come
   close and press the mount button, then drives, fires and lets him off; every frame it also
   handles damage, hover motion, sounds and the ground probe. */
void vehicle_update(struct Moby *moby) {
    VehicleUpdatePvars *pvars = moby->pvar;
    vu0_v4 up;
    vu0_v4 basis[3];
    s32 i;
    s32 prompt_shown;

    if (pvars->unk_62 == 1) {
        moby_remove(moby);
        return;
    }
    /* Sub-state: 0 set up, 1 scale in, 3 waiting for a rider, 4 boarding, 5 ridden, 6 to 8 the
       ways off. */
    switch (moby->behavior) {
    case 0:
        for (i = 0; i < 18; i++) {
            s32 linked_index = pvars->list[i];
            if (linked_index != -1) {
                struct Moby *linked = &vehicle_moby_instances[linked_index];
                linked->collision = 0;
                linked->mode_flags |= 0x41;
            }
        }
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x1FF;
        if (level_custom_gravity_vehicle != 0) {
            moby->mode_flags |= 0x100;
            mat3_identity(moby->matrix);
        }
        if (progress_flags[moby->mission + level_current * 16] & 0x80) {
            if (level_current == 11) {
                moby->position.x = 502.78f;
                moby->position.y = 201.07f;
                moby->position.z = 802.0f;
                gravity_direction(&moby->position, &up, 0);
                matrix_align_to_down(moby->matrix, &up, basis);
            }
        }
        pvars->unk_384 = 0;
        vehicle_state_init(moby);
        pvars->unk_400 = *(vu0_q *)&moby->position;
        pvars->unk_410 = *(vu0_q *)&moby->rotation;
        pvars->unk_448 = 0;
        pvars->unk_432 = -1;
        pvars->unk_430 = -1;
        pvars->unk_431 = -1;
        pvars->unk_433 = -1;
        pvars->unk_434 = 2;
        pvars->unk_438 = 0;
        pvars->unk_382 = 0;
        break;
    case 1:
        if (pvars->unk_440 == 0) {
            s32 settled = ((s32 (*)(void *))vehicle_drift_update)(moby);
            moby->scale += (moby->pclass->scale * 0.8f - moby->scale) * 0.060000002f;
            if (moby->pclass->scale * 0.8f * 0.98f < moby->scale && settled != 0) {
                moby->scale = moby->pclass->scale * 0.8f;
                moby_set_state(moby, 0, 3);
            }
            break;
        }
        moby->scale = moby->pclass->scale * 0.8f;
        moby_set_state(moby, 0, 3);
        /* fallthrough */
    case 3:
        if (pvars->unk_440 == 0) {
            ((s32 (*)(void *))vehicle_drift_update)(moby);
        }
        if ((pvars->unk_440 != 0 && pvars->unk_444 == 3.0f) ||
            jet_distance(moby, (void *)hero_moby[0]) < pvars->unk_444) {
            if (D_L18_001DFC40 >= 4 && D_L18_001DFC48 >= 4 && hero.body_kind == 0 &&
                hero.state != 0x31 && pvars->unk_30 > 0.0f &&
                hero.guise_timer == 0) {
                if (pvars->unk_440 == 0) {
                    prompt_shown = message_slot_show(0, 8, 0x855, 1, 0, 0, 0) != 0;
                }
                if (pvars->unk_440 != 0 || ((hero_pad->pressed & 0x10) && prompt_shown)) {
                    hero_change_state(0x31, 0);
                    hero_anim_set(0xD, 0, 15.0f);
                    vehicle_update_riding_hero(moby);
                    hero.vehicle_moby = moby;
                    hero.body_moby->ray_coll = -1;
                    hero.camera_request = 0x1D;
                    moby_set_state(moby, 0, 4);
                    if (D_001A8B50[0] == 0) {
                        if (level_current == 0x12 || level_current == 0x1A) {
                            pvars->unk_448 = 350;
                        } else if (level_current == 0x1D) {
                            pvars->unk_448 = 300;
                        } else {
                            help_queue_add(0x14D0, 0x11A);
                        }
                    }
                    D_L18_001DFC90 = 2;
                }
            }
        }
        break;
    case 4:
        ((s32 (*)(void *))vehicle_drift_update)(moby);
        vehicle_update_riding_hero(moby);
        moby_set_state(moby, 0, 5);
        break;
    case 5:
        vehicle_drive_update(moby);
        vehicle_update_riding_hero(moby);
        if ((hero_pad->pressed & 0x10) && level_current != 11 && level_current != 20 &&
            pvars->unk_80 == 0) {
            moby_set_state(moby, 0, 6);
        } else if (pvars->group != -1) {
            moby_group_count(pvars->group, -1, 0);
            D_00142703[0] = 1;
            moby_set_state(moby, 0, 7);
        } else {
            vehicle_weapon_update(moby);
        }
        D_L18_001DFC90 = 2;
        break;
    case 6:
        vehicle_hero_dismount((Moby *)moby);
        ((s32 (*)(void *))vehicle_drift_update)(moby);
        moby_set_state(moby, 0, 3);
        break;
    case 7:
        vehicle_hero_dismount_second(moby);
        ((s32 (*)(void *))vehicle_drift_update)(moby);
        moby_set_state(moby, 0, 3);
        break;
    case 8:
        if (pvars->unk_80 != 0) {
            D_L18_001DFC90 = 2;
        }
        if (moby->class_byte == 0) {
            if (hero_state[0] == 0x31) {
                vehicle_hero_dismount((Moby *)moby);
                hero_death_done();
            }
            moby_set_state(moby, 0, 3);
        }
        break;
    }
    vehicle_damage_update((struct Moby *)moby);
    if (moby->class_byte != 10) {
        vehicle_hover_bob(moby);
        vehicle_animate_parts(moby);
    }
    (moby->state_time)++;
    if (pvars->unk_448 != 0 && timer_tick(&pvars->unk_448) != 0) {
        help_queue_add(0x14D0, 0x11A);
    }
    vehicle_sound_update_003545D0(moby);
    if (moby->class_byte != 10 && moby->in_view != 0) {
        if (vec_distance_squared(game_camera_block_l18_003545D0, &moby->position) < 484.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 20;
        }
    }
    if (pvars->unk_382 != 0) {
        if (hero.ground_frames != 0 && hero.state_type != 20) {
            pvars->unk_382 = 0;
            D_L18_001DFC90 = 0;
        } else {
            D_L18_001DFC90 = 2;
        }
    }
}
/* localdecomp:end func_L18_003545D0 */

/* localdecomp:start func_L18_00354C60 */

typedef struct VehicleSettingsPvars {
    u8 pad0[0x300];
    f32 unk_300;
    f32 unk_304;
    s32 linked_mobys[18];
    u8 pad350[0xEC];
    s32 unk_43C;
    u8 unk_440;
    u8 pad441[3];
    f32 mount_distance;
} VehicleSettingsPvars;

extern s16 *vehicle_moby_group_lists[];
extern struct Moby *vehicle_moby_instances_00354C60;
extern s32 vehicle_moby_group_total;

/* Copies the vehicle's settings from another moby's pvars: the list of up to 18 linked mobys
   taken from a moby group, two tuning values when positive, a flag byte and the mounting
   distance. */
void vehicle_apply_settings(struct Moby *moby, struct Moby *source) {
    struct VehicleApplySettingsSourceVars *source_pvars = source->pvar;
    VehicleSettingsPvars *pvars = moby->pvar;

    if (source_pvars->group != -1) {
        s16 *entry = vehicle_moby_group_lists[source_pvars->group];
        s32 i = 0;
        for (;;) {
            s32 group = source_pvars->group;
            struct Moby *linked;
            if ((group & 0xFF) == 0xFF || group > vehicle_moby_group_total || entry == 0 ||
                (entry[-1] < 0 && entry != vehicle_moby_group_lists[group])) {
                break;
            }
            linked = &vehicle_moby_instances_00354C60[*entry & 0x7FFF];
            if (linked == 0 || i >= 18) {
                break;
            }
            pvars->linked_mobys[i] = linked - vehicle_moby_instances_00354C60;
            i++;
            entry++;
        }
    }
    pvars->unk_43C = source_pvars->unk_68;
    if (source_pvars->unk_04 > 0.0f) {
        pvars->unk_300 = source_pvars->unk_04;
    }
    if (source_pvars->unk_0C > 0.0f) {
        pvars->unk_304 = source_pvars->unk_0C;
    }
    pvars->unk_440 = source_pvars->unk_1C;
    pvars->mount_distance = source_pvars->mount_distance;
}
/* localdecomp:end func_L18_00354C60 */
