#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/level_06.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l06_001e8458.h"
#include "names/variants/levels/shared/moby/megabot_weapons_and_path.h"
#include "vu0.h"
#include "common.h"

typedef struct {
    s32 segment;
    f32 val;
} MegabotPathMarker;
typedef struct {
    u8 pad0[0x274];
    s32 marker_count;
    u8 pad1[0x280 - 0x278];
    MegabotPathMarker markers[1];
} MegabotPathMarks;

typedef int u128_t __attribute__((mode(TI)));

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00352CA0;
typedef struct {
    V_00352CA0 dir;
    u8 pad10[8];
    u8 b18;
    u8 pad19;
    u16 h1A;
    f32 f1C;
    s32 flags;
    u8 pad24[0x30 - 0x24];
} MegabotDamage;
typedef struct { u8 pad[0x18]; u8 *target; } MegabotCollOutput;

/* localdecomp:start func_L06_00351930 */
extern void moby_anim_blend(u8 *, s32, s32, s32);
/* Blends the moby and its part moby (pvars +0x260) into animation sequence a2, unless the moby
   is already playing it. a3 and a4 are passed on to moby_anim_blend. */
void moby_anim_blend_with_part(u8 *moby, u8 *pvars, s32 sequence, s32 start_frame, s32 blend_frames) {
    if (moby[67] != sequence) {
        moby_anim_blend(moby, sequence, start_frame, blend_frames);
        moby_anim_blend(*(u8 **)(pvars + 608), sequence, start_frame, blend_frames);
    }
}
/* localdecomp:end func_L06_00351930 */

/* localdecomp:start func_L06_003519A0 */
extern void moby_anim_blend(u8 *, s32, s32, s32);
/* Blends the moby alone into the given animation sequence, unless it is already playing it. The
   second argument is unused. */
void megabot_set_body_anim(u8 *moby, s32 a1, s32 sequence, s32 start_frame, s32 blend_frames) {
    if (moby[67] != sequence) {
        moby_anim_blend(moby, sequence, start_frame, blend_frames);
    }
}
/* localdecomp:end func_L06_003519A0 */

/* localdecomp:start func_L06_003519D0 */
extern void moby_anim_blend(u8 *o, s32 a, s32 b, s32 c);

/* Blends only the part moby (pvars +0x260) into animation sequence x, unless it is already
   playing it. */
void megabot_set_turret_anim(s32 unused, u8 *pvars, s32 sequence, s32 start_frame, s32 blend_frames) {
    u8 *part = *(u8 **)(pvars + 608);
    if (part[67] != sequence) {
        moby_anim_blend(part, sequence, start_frame, blend_frames);
    }
}
/* localdecomp:end func_L06_003519D0 */

/* localdecomp:start func_L06_00351A08 */
extern void moby_anim_blend(u8 *o, s32 a, s32 b, s32 c);
typedef struct { u8 pad[0x10]; u8 x10; } MegabotAnimSequence;
typedef struct { u8 pad[0x48]; MegabotAnimSequence *x48[1]; } MegabotAnimClass;
typedef struct { u8 pad[0x24]; MegabotAnimClass *x24; u8 pad28[0x41 - 0x28]; u8 x41; u8 x42; u8 x43; } MegabotAnimMoby;
typedef struct { u8 pad[0x260]; MegabotAnimMoby *x260; } MegabotAnimPvars;
/* Brings the moby into step with its part moby: when their animation sequences differ, blends
   the moby into the part's sequence, starting at the part's current frame plus a tenth of the
   blend length, wrapped to the sequence's frame count. */
void megabot_sync_anim_to_part(MegabotAnimMoby *moby, MegabotAnimPvars *pvars, s32 blend_frames) {
    MegabotAnimMoby *part = pvars->x260;
    s32 sequence = part->x43;
    if (moby->x43 != sequence) {
        ((void (*)(MegabotAnimMoby *, s32, s32, s32))moby_anim_blend)(moby, sequence, (part->x41 + blend_frames / 10) % moby->x24->x48[sequence]->x10, blend_frames);
    }
}
/* localdecomp:end func_L06_00351A08 */

/* localdecomp:start func_L06_00351A68 */
extern void moby_anim_blend(u8 *, s32, s32, s32);
/* Changes the walking animation of the moby and its part while keeping the phase of the step:
   from sequence 5, 0x14 or 0x15 the new sequence starts at the matching point of its cycle. From
   any other sequence it blends from frame 0. */
void megabot_change_walk_anim(u8 *moby, u8 *pvars, s32 sequence) {
    f32 phase;
    s32 frame;

    if (moby[0x43] == sequence) {
        return;
    }
    if (moby[0x43] == 5) {
        phase = moby[0x41] / 40.0f;
    } else if (moby[0x43] == 0x15) {
        phase = moby[0x41] / 50.0f;
    } else if (moby[0x43] == 0x14) {
        phase = moby[0x41] / 50.0f;
    } else {
        moby_anim_blend(moby, sequence, 0, 10);
        moby_anim_blend(*(u8 **)(pvars + 0x260), sequence, 0, 10);
        return;
    }
    if (sequence == 5) {
        frame = ((s32)(phase * 40.0f) + 1) % (*(u8 **)(*(u8 **)(moby + 0x24) + 0x5C))[0x10];
    } else if (sequence == 0x15) {
        frame = ((s32)(phase * 50.0f) + 1) % (*(u8 **)(*(u8 **)(moby + 0x24) + 0x9C))[0x10];
    } else {
        frame = ((s32)(phase * 50.0f) + 1) % (*(u8 **)(*(u8 **)(moby + 0x24) + 0x98))[0x10];
    }
    moby_anim_blend(moby, sequence, frame, 10);
    moby_anim_blend(*(u8 **)(pvars + 0x260), sequence, frame, 10);
}
/* localdecomp:end func_L06_00351A68 */

/* localdecomp:start func_L06_00351BB8 */
extern s32 coll_hit_moby[];
extern void moby_point_position(u8 *a, s32 b, f32 *out);
extern s32 coll_line(void *a, void *b, s32 c, u8 *d, s32 e);

/* Line-of-sight test from part joint 4 to the target position (pvars +0x220). Returns 0 with no
   target; returns 1 when coll_line reports nothing, otherwise 1 only if the moby it hit is the
   current target (pvars +0x230). */
s32 megabot_can_see_target(u8 *moby, u8 *pvars) {
    f32 joint_pos[4];
    s32 hit_moby;
    if (*(s16 *)(pvars + 0x23C) != 0) {
        moby_point_position(*(u8 **)(pvars + 0x260), 4, joint_pos);
        if (coll_line(joint_pos, pvars + 0x220, 0, moby, 0) == 0) {
            return 1;
        }
        hit_moby = coll_hit_moby[0];
        if (hit_moby == 0) {
            return 0;
        }
        return hit_moby == *(s32 *)(pvars + 0x230);
    }
    return 0;
}
/* localdecomp:end func_L06_00351BB8 */

/* localdecomp:start func_L06_00351C48 */
extern void moby_colour_pulse_update(void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void copy_memory_aligned(void *, void *, s32);
extern void megabot_destroy(u8 *, u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 enemy_infection_update(void *, void *, s32);
extern void enemy_roster_add(void *, s32);
extern s32 enemy_find_target(void *, s32, f32, void *, f32, s32, s32, s32, s32, f32, s32, s32, s32);
extern s32 timer_tick(s32 *);
extern void megabot_tick_close_timer(u8 *, u8 *);
extern s32 point_in_cuboid(void *, s32, s32);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);
extern u8 camera_transform_megabot_00351C48[];
extern u8 hero_position[];
extern s32 hero_moby[];

/* Per-frame upkeep of the Megabot: handles incoming hits (flinching, dying), looks for a target,
   runs its timers and drives the part's joint layer. Returns 0 if the moby was destroyed, 1
   otherwise; state 0x1F only updates the color pulses. */
s32 megabot_upkeep(u8 *moby, u8 *pvars) {
    s32 hit_type;
    u8 *part;

    if (moby[0x20] == 0x1F) {
        moby_colour_pulse_update(moby, pvars + 0x160);
        moby_colour_pulse_update(*(u8 **)(pvars + 0x260), pvars + 0x250);
        return 1;
    }
    if (moby[0x31] != 0) {
        if (vec_distance_squared(camera_transform_megabot_00351C48, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x16;
        }
    }
    part = *(u8 **)(pvars + 0x260);
    if (part != 0 && part[0x31] != 0) {
        if (vec_distance_squared(camera_transform_megabot_00351C48, part + 0x10) < 576.0f) {
            moby_ground_probe(*(u8 **)(pvars + 0x260));
            (*(u8 **)(pvars + 0x260))[0x6F] = 0x16;
        }
    }
    hit_type = func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0);
    if (hit_type != 0 || *(f32 *)(pvars + 0x30) <= 0.0f) {
        copy_memory_aligned(pvars + 0x250, pvars + 0x160, 0x10);
        if (hit_type == 5) {
            megabot_destroy(moby, pvars);
            return 0;
        }
        if (hit_type == 4 || *(f32 *)(pvars + 0x30) <= 0.0f) {
            if (*(s32 *)(pvars + 0x350) != 0) {
                megabot_destroy(moby, pvars);
                return 0;
            }
            moby_set_state(moby, 0x1F, -1);
            return 1;
        }
        if ((hit_type == 2 && 0.0f < *(f32 *)(pvars + 0x328)) || hit_type == 3) {
            if ((u8)(moby[0x20] - 0xD) >= 2) {
                if (moby[0x20] != 0x1E && moby[0x20] != 0x18 && moby[0x94] != 0x18) {
                    if (*(s32 *)(pvars + 0x350) != 0) {
                        moby_set_state(moby, 0xE, -1);
                    } else if ((u8)(moby[0x20] - 4) < 0xB) {
                        moby_set_state(moby, 0xD, -1);
                    } else {
                        moby_set_state(moby, 0x1E, -1);
                    }
                }
            }
        }
        if (moby[0x95] == 0 && moby[0x20] == 1) {
            moby_set_state(moby, 2, -1);
        }
    }
    if (pvars[0x3E] == 2 || pvars[0x5E] != 0) {
        megabot_destroy(moby, pvars);
        return 0;
    }
    moby_colour_pulse_update(*(u8 **)(pvars + 0x260), pvars + 0x250);
    enemy_infection_update(moby, pvars + 0x30, 0);
    if (pvars[0x5F] != 0) {
        if (moby[0x95] != 0) {
            enemy_roster_add(moby, 5);
        }
        enemy_find_target(moby, *(s32 *)(pvars + 0x378), *(f32 *)(pvars + 0x31C) + *(f32 *)(pvars + 0x31C), 0, 15.0f, 0, 0, 0, 3, 1.0f, 0, 0, 0);
    } else {
        if (moby[0x95] != 0) {
            enemy_roster_add(moby, 3);
        }
        if (*(s32 *)(pvars + 0x398) != 0) {
            timer_tick((s32 *)(pvars + 0x398));
            enemy_find_target(moby, *(s32 *)(pvars + 0x378), *(f32 *)(pvars + 0x31C) + *(f32 *)(pvars + 0x31C), 0, 15.0f, 0, 0, 0, 4, 1.0f, 0, 0, 0);
        } else {
            enemy_find_target(moby, *(s32 *)(pvars + 0x378), *(f32 *)(pvars + 0x31C) + *(f32 *)(pvars + 0x31C), 0, 15.0f, 0, 0, 0, 1, 1.0f, 0, 0, 0);
            if (*(s16 *)(pvars + 0x23C) != 0 && *(s32 *)(pvars + 0x230) != hero_moby[0]) {
                if (megabot_can_see_target(moby, pvars) == 0) {
                    enemy_find_target(moby, *(s32 *)(pvars + 0x378), *(f32 *)(pvars + 0x31C) + *(f32 *)(pvars + 0x31C), 0, 15.0f, 0, 0, 0, 4, 1.0f, 0, 0, 0);
                    *(s32 *)(pvars + 0x398) = 0x78;
                }
            }
        }
    }
    timer_tick((s32 *)(pvars + 0x324));
    timer_tick((s32 *)(pvars + 0x388));
    megabot_tick_close_timer(moby, pvars);
    if (*(s32 *)(pvars + 0x30C) != -1) {
        if (point_in_cuboid(hero_position, *(s32 *)(pvars + 0x30C), 0) != 0) {
            *(s32 *)(pvars + 0x30C) = -1;
            *(f32 *)(pvars + 0x308) = 1.0f;
        }
    }
    joint_layer_target_scale_by_flag(*(u8 **)(pvars + 0x260), pvars + 0x500, 4, 1, 2.5f);
    return 1;
}
/* localdecomp:end func_L06_00351C48 */

/* localdecomp:start func_L06_00352110 */
typedef struct { u8 pad[0x20]; f32 f20; u8 pad24[4]; s32 w28; s32 w2C; } MegabotCameraShake;
extern void moby_killed(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_remove(void *);
extern MegabotCameraShake camera_transform_megabot;
extern vu0_v4 zero_vector_megabot __attribute__((section(".sdata")));

/* Destroys the Megabot: reports the kill, then unless pvars +0x5E is set plays two sounds,
   spawns an explosion and debris and sets up what is probably a screen shake. Removes the part
   moby and the moby. */
void megabot_destroy(u8 *moby, u8 *pvars) {
    vu0_v4 pos;

    moby_killed(moby, 0, 3);
    if (pvars[0x5E] == 0) {
        moby_play_sound(0xC, 0, moby);
        moby_play_sound(0xF, 0, moby);
        pos = *(vu0_v4 *)(*(u8 **)(pvars + 0x260) + 0x10);
        pos.z += 0.5f;
        explosion_spawn(&pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.5f, 0.0f, 0.0f, 2.0f,
                          1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        camera_transform_megabot.f20 = 0.1f;
        camera_transform_megabot.w28 = 25;
        camera_transform_megabot.w2C = 0;
        func_L01_00451FE0(*(u8 **)(pvars + 0x260), 0xFF, &zero_vector_megabot, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF,
                          -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        func_L01_00451FE0(moby, 0x3F, &zero_vector_megabot, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF,
                          -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    }
    moby_remove(*(u8 **)(pvars + 0x260));
    moby_remove(moby);
}
/* localdecomp:end func_L06_00352110 */

/* localdecomp:start func_L06_00352370 */
extern s32 rand_int(s32, s32);

/* Starts a new gun volley: picks an even random number of shots (twice rand_int(4, 6)) and
   clears the record of which side fired last. */
void megabot_start_gun_volley(void *moby, u8 *pvars) {
    s32 shots;
    *(s32 *)(pvars + 896) = -1;
    shots = rand_int(4, 6) * 2;
    *(s32 *)(pvars + 860) = shots;
    *(s32 *)(pvars + 908) = shots;
}
/* localdecomp:end func_L06_00352370 */

/* localdecomp:start func_L06_003523B0 */
extern s32 rand_int(s32, s32);
/* Sets the gun cooldown to a random 90 to 120 frames. */
void megabot_set_gun_cooldown(s32 moby, char *pvars) {
    *(s32 *)(pvars + 904) = rand_int(90, 120);
}
/* localdecomp:end func_L06_003523B0 */

/* localdecomp:start func_L06_003523E0 */
/* Sets the gun cooldown to 20 frames. */
void megabot_set_gun_cooldown_short(s32 moby, void *pvars) {
    *(s32 *)((u8 *)pvars + 0x388) = 0x14;
}
/* localdecomp:end func_L06_003523E0 */

/* localdecomp:start func_L06_003523F0 */
/* Returns 1 when the gun cooldown (pvars +0x388) has run out and no shots are left in the
   volley. */
s32 megabot_gun_ready(s32 moby, u8 *pvars) {
    s32 ready = 0;
    if (*(s32 *)(pvars + 904) <= 0) {
        ready = *(s32 *)(pvars + 860) < 1;
    }
    return ready;
}
/* localdecomp:end func_L06_003523F0 */

/* localdecomp:start func_L06_00352410 */
extern void megabot_cannon_muzzle(u8 *, u8 *, s32, void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern void megabot_spawn_shot(u8 *, void *, void *, s32, f32, f32);
extern void particle_spawn_sparkle(void *, s32, u32, s32, s32, void *, s32, f32, f32, f32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00352410;
/* Fires one energy shot from the gun on side a2: takes the muzzle position and direction from
   the part, launches the projectile with the pvars damage (+0x37C) and adds a sparkle at the
   muzzle. */
void megabot_fire_gun(u8 *moby, u8 *pvars, s32 side) {
    V_00352410 muzzle_pos;
    V_00352410 muzzle_dir;
    V_00352410 velocity;
    V_00352410 muzzle_matrix[4];
    megabot_cannon_muzzle(moby, pvars, side, muzzle_matrix, &muzzle_pos, &muzzle_dir);
    vec_scale(&velocity, &muzzle_dir, 0.70000005f);
    megabot_spawn_shot(moby, &muzzle_pos, &velocity, *(s32 *)(pvars + 0x37C),
                      -fast_atan2(vec_length_xy(muzzle_matrix), muzzle_matrix[0].z), (f32)pvars[0x44]);
    particle_spawn_sparkle(&muzzle_pos, 8, 0x5F007000, 0, 2, &zero_vector_megabot, 0, 4.0f, 5.0f, 0.0f);
}
/* localdecomp:end func_L06_00352410 */

/* localdecomp:start func_L06_00352500 */
extern s32 anim_frame_reached(void *, f32);
extern void megabot_fire_gun(u8 *, u8 *, s32);
/* Fires the guns in time with the part's animation: side 0 at frame 9 and side 1 at frame 1, one
   shot each, counting down the volley. Returns 1 when a shot was fired. */
s32 megabot_gun_volley_tick(u8 *moby, u8 *pvars) {
    s32 fired = 0;
    if (anim_frame_reached(*(void **)(pvars + 0x260), 9.0f) && *(s32 *)(pvars + 0x380) != 0) {
        if (*(s32 *)(pvars + 0x35C) > 0) {
            megabot_fire_gun(moby, pvars, 0);
            *(s32 *)(pvars + 0x380) = 0;
            fired = 1;
        }
        *(s32 *)(pvars + 0x35C) -= 1;
    } else if (anim_frame_reached(*(void **)(pvars + 0x260), 1.0f) && *(s32 *)(pvars + 0x380) != 1) {
        if (*(s32 *)(pvars + 0x35C) > 0) {
            megabot_fire_gun(moby, pvars, 1);
            *(s32 *)(pvars + 0x380) = 1;
            fired = 1;
        }
        *(s32 *)(pvars + 0x35C) -= 1;
    }
    return fired;
}
/* localdecomp:end func_L06_00352500 */

/* localdecomp:start func_L06_003525E0 */
extern s32 rand_int(s32, s32);
/* Starts a new mortar volley: an even random number of shells (more when moby byte +0x94 is
   0x18) and a 20-frame delay before the first. */
void megabot_start_mortar_volley(u8 *moby, u8 *pvars) {
    *(s32 *)(pvars + 0x380) = -1;
    if (moby[0x94] == 0x18) {
        *(s32 *)(pvars + 0x35C) = rand_int(8, 10) * 2;
    } else {
        *(s32 *)(pvars + 0x35C) = rand_int(4, 4) * 2;
    }
    *(s32 *)(pvars + 0x330) = 0x14;
    *(s32 *)(pvars + 0x38C) = *(s32 *)(pvars + 0x35C);
}
/* localdecomp:end func_L06_003525E0 */

/* localdecomp:start func_L06_00352648 */
#include "vu0.h"
extern void moby_point_position(u8 *a, s32 b, f32 *out);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern u8 *megabot_spawn_mortar_shell(u8 *a0, u8 *a1, f32 *a2, s32 a3, f32 f);
extern void particle_spawn_jet(s32, void *, void *, void *, s32);
extern void megabot_spawn_ground_dust(u8 *, u8 *, void *, s32);
__asm__(".extern D_L06_001DD2E0, 4");
extern s32 megabot_mortar_joints[2];
__asm__(".extern D_L06_001DD2F0, 4");
extern s32 megabot_mortar_jet_joints[2];
__asm__(".extern D_L06_001DD2F8_00352648, 4");
extern u8 megabot_jet_effect_00352648;

/* Launches a mortar shell from one side of the part, aimed forward and up, with muzzle jets and
   dust below. When (shots left - 1) is a multiple of 4 the shell is spawned with its aim flag
   set. */
void megabot_fire_mortar(u8 *moby, u8 *pvars, s32 side) {
    vu0_v4 pos;
    vu0_v4 velocity;
    vu0_v4 muzzle_pos;
    vu0_v4 jet_velocity;
    vu0_v4 offset;
    s32 i;

    moby_point_position(*(u8 **)(pvars + 0x260), megabot_mortar_joints[side], (f32 *)&pos);
    if (side == 0) {
        vec_scale(&offset, *(u8 **)(pvars + 0x260) + 0xD0, -0.35f);
        vec_add_ab(&pos, &offset, &pos);
    } else {
        vec_scale(&offset, *(u8 **)(pvars + 0x260) + 0xD0, 0.35f);
        vec_add_ab(&pos, &offset, &pos);
    }
    pos.z += 0.3f;
    vec_scale(&velocity, *(u8 **)(pvars + 0x260) + 0xC0, 0.2f);
    velocity.z = 1.0f;
    vec_set_length(&velocity, &velocity, 0.6f);
    megabot_spawn_mortar_shell(moby, (u8 *)&pos, (f32 *)&velocity, ((*(s32 *)(pvars + 0x35C) - 1) & 3) == 0, pvars[0x45]);
    moby_point_position(*(u8 **)(pvars + 0x260), megabot_mortar_jet_joints[side], (f32 *)&muzzle_pos);
    qzero(&jet_velocity);
    jet_velocity.z += -0.36f;
    for (i = 3; i >= 0; i--) {
        particle_spawn_jet(0, &muzzle_pos, &jet_velocity, &megabot_jet_effect_00352648, 1);
        vec_scale(&jet_velocity, &jet_velocity, 0.75f);
    }
    megabot_spawn_ground_dust(moby, pvars, &muzzle_pos, 15);
}
/* localdecomp:end func_L06_00352648 */

/* localdecomp:start func_L06_00352810 */
typedef struct {
    u8 pad0[148];
    u8 unk94;
} MegabotMortarMoby;

typedef struct {
    u8 pad0[816];
    s32 unk330;
    u8 pad334[860 - 820];
    s32 unk35C;
    u8 pad360[896 - 864];
    s32 unk380;
} MegabotMortarPvars;

extern s32 timer_tick(s32 *);
extern void megabot_fire_mortar_00352810(MegabotMortarMoby *, MegabotMortarPvars *, s32);

/* Runs the mortar volley: when the delay expires, fires a shell from alternate sides, then waits
   12 or 20 frames (12 when moby +0x94 is 0x18). Returns 1 on the frames a shell is fired. */
s32 megabot_mortar_volley_tick(MegabotMortarMoby *moby, MegabotMortarPvars *pvars) {
    if (pvars->unk35C != 0) {
        if (timer_tick(&pvars->unk330) == 0) {
            return 0;
        }
        if (pvars->unk380 == 0) {
            megabot_fire_mortar_00352810(moby, pvars, 1);
            pvars->unk380 = 1;
        } else {
            megabot_fire_mortar_00352810(moby, pvars, 0);
            pvars->unk380 = 0;
        }
        if (moby->unk94 == 24) {
            pvars->unk330 = 12;
        } else {
            pvars->unk330 = 20;
        }
        pvars->unk35C--;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00352810 */

/* localdecomp:start func_L06_003528B8 */
extern void vec_scale(void *, void *, f32);
extern s32 coll_sphere_push(void *, f32, s32, u8 *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage(void *, f32, s32, void *, void *);
extern void damage_queue(void *, void *);
extern MegabotCollOutput coll_output_megabot;
extern u8 *coll_touched_mobys_megabot[];
__asm__(".extern D_L06_001DD2E8, 4");
extern s32 megabot_foot_joints[2];

/* The walk stomp: during the walking sequences (5, 0x14, 0x15), pushes the hero away from each
   of two joints and, if the hero is touched, damages what is within 0.8 units (heavier damage
   for one object class). */
void megabot_stomp(u8 *moby, u8 *pvars) {
    V_00352CA0 pos;
    V_00352CA0 forward;
    MegabotDamage damage;
    MegabotCollOutput *hero_contact;
    u8 **hit;
    u8 *class_data;
    s32 foot;
    s32 hit_count;
    s32 hits_left;

    if (moby[0x43] != 5 && moby[0x43] != 0x14 && moby[0x43] != 0x15) {
        return;
    }
    for (foot = 0; foot < 2; foot++) {
        moby_point_position(moby, megabot_foot_joints[foot], (f32 *)&pos);
        vec_scale(&forward, moby + 0xC0, 0.4f);
        vec_add_ab(&pos, &forward, &pos);
        if (coll_sphere_push(&pos, 0.8f, 1, moby)) {
            hero_contact = &coll_output_megabot;
            if (hero_contact->target != 0 && hero_contact->target != moby) {
                damage_info_fill(&damage, moby, 0x10001, 5.0f, pvars + 0x110);
                damage.h1A = *(u16 *)(moby + 0xAA);
                damage.b18 = 0;
                hit_count = ball_damage(&pos, 0.8f, 0, moby, 0);
                if (hit_count > 0) {
                    hit = coll_touched_mobys_megabot;
                    hits_left = hit_count;
                    do {
                        class_data = *(u8 **)(*hit + 0x24);
                        if (class_data != 0 && class_data[0x46] == 0x16) {
                            damage.f1C = 9999.9f;
                        } else {
                            damage.f1C = 5.0f;
                        }
                        damage_queue(*hit, &damage);
                        hit++;
                    } while (--hits_left != 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L06_003528B8 */

/* localdecomp:start func_L06_00352AA0 */
#include "vu0.h"
extern f32 raycast_down_height_front_00352AA0(void *, s32, s32, f32);
extern s32 coll_sphere_push(void *, f32, s32, u8 *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage(void *, f32, s32, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void damage_queue(void *, void *);
extern MegabotCollOutput coll_output_megabot;
extern u8 *coll_touched_mobys_megabot[];

/* While the thruster flag (pvars +0x360) is set and the ground is less than 5 units below,
   pushes and damages whatever is near the ground point under the moby, knocking the hero away
   from it. */
void megabot_thruster_wash(u8 *moby, u8 *pvars) {
    V_00352CA0 pos;
    MegabotDamage damage;
    MegabotCollOutput *hero_contact;
    u8 *class_data;
    f32 ground_z;
    f32 height;
    s32 hit_count;
    s32 i;

    if (*(s32 *)(pvars + 0x360) == 0) {
        return;
    }
    ground_z = raycast_down_height_front_00352AA0(moby + 0x10, 0, 0, 0.5f);
    height = *(f32 *)(moby + 0x18) - ground_z;
    if (0.0f < height && height < 5.0f) {
        *(u128_t *)&pos = *(u128_t *)(moby + 0x10);
        pos.z = ground_z + 0.5f;
        if (coll_sphere_push(&pos, 2.0f, 1, moby)) {
            hero_contact = &coll_output_megabot;
            if (hero_contact->target != 0 && hero_contact->target != moby) {
                damage_info_fill(&damage, moby, 0x10001, 5.0f, pvars + 0x110);
                damage.b18 = 5;
                damage.h1A = *(u16 *)(moby + 0xAA);
                vec_sub_ba(&damage.dir, hero_contact->target + 0x10, moby + 0x10);
                damage.dir.z = 0.0f;
                vec_set_length(&damage.dir, &damage.dir, 3.0000002f);
                damage.dir.w = 5627.925f;
                damage.flags |= 1;
                hit_count = ball_damage(&pos, 2.0f, 0, moby, 0);
                for (i = 0; i < hit_count; i++) {
                    class_data = *(u8 **)(coll_touched_mobys_megabot[i] + 0x24);
                    if (class_data != 0 && class_data[0x46] == 0x16) {
                        damage.f1C = 9999.9f;
                    } else {
                        damage.f1C = 5.0f;
                    }
                    damage_queue(coll_touched_mobys_megabot[i], &damage);
                }
            }
        }
    }
}
/* localdecomp:end func_L06_00352AA0 */

/* localdecomp:start func_L06_00352CA0 */
extern void vec3_lerp(void *, void *, void *, f32);
extern s32 coll_sphere_push(void *, f32, s32, u8 *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage(void *, f32, s32, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern MegabotCollOutput coll_output_megabot;
/* Pushes and damages around the ground point midway between the two thruster joints, knocking
   the hero away from the moby. */
void megabot_thruster_blast(u8 *moby, u8 *pvars) {
    V_00352CA0 left_joint;
    V_00352CA0 right_joint;
    V_00352CA0 mid;
    V_00352CA0 ground_point;
    MegabotDamage damage;
    MegabotCollOutput *hero_contact;
    megabot_turret_points((s32)moby, pvars, &left_joint, &right_joint);
    vec3_lerp(&mid, &left_joint, &right_joint, 0.5f);
    ground_point = mid;
    ground_point.z = *(f32 *)(moby + 0x18) + 0.3f;
    if (coll_sphere_push(&ground_point, 3.0f, 1, moby)) {
        hero_contact = &coll_output_megabot;
        if (hero_contact->target != 0 && hero_contact->target != moby) {
            damage_info_fill(&damage, moby, 0x10001, 1.0f, pvars + 0x110);
            damage.b18 = 2;
            damage.h1A = *(u16 *)(moby + 0xAA);
            vec_sub_ba(&damage.dir, hero_contact->target + 0x10, moby + 0x10);
            damage.dir.z = 0.0f;
            vec_set_length(&damage.dir, &damage.dir, 4.0000005f);
            damage.dir.w = 5627.925f;
            damage.flags |= 1;
            ball_damage(&ground_point, 3.0f, 0, moby, &damage);
        }
    }
}
/* localdecomp:end func_L06_00352CA0 */

/* localdecomp:start func_L06_00352E08 */
/* Resets the volley state: no last firing side and shot counts of -1. */
void megabot_reset_volley(s32 moby, u8 *pvars) {
    *(s32 *)(pvars + 0x380) = -1;
    *(s32 *)(pvars + 0x35C) = -1;
    *(s32 *)(pvars + 0x38C) = -1;
}
/* localdecomp:end func_L06_00352E08 */

/* localdecomp:start func_L06_00352E20 */
#include "vu0.h"
/* Looks up the last path marker at or before segment k. If it starts a raised stretch (value
   above 0), writes to out the point where that stretch is entered in travel direction dir (1
   forward, 0 backward) and returns 1; otherwise returns 0. */
s32 megabot_path_takeoff_point(MegabotPathMarks *pvars, s32 dir, s32 segment, void *out) {
    s32 marker_count = pvars->marker_count;
    s32 i;
    s32 j;

    if (marker_count == 0 || segment < pvars->markers[0].segment) {
    none:
        qzero(out);
        return 0;
    }
    for (; segment >= 0; segment--) {
        for (i = marker_count - 1; i >= 0; i--) {
            if (pvars->markers[i].segment == segment) {
                break;
            }
        }
        if (i >= 0) {
            if (!(0.0f < pvars->markers[i].val)) {
                goto none;
            }
            j = i;
            if (dir <= 0) {
                for (segment++; segment < (*(s32 **)((u8 *)pvars + 0x358))[0]; segment++) {
                    for (i = j + 1; i < pvars->marker_count; i++) {
                        if (pvars->markers[i].segment == segment) {
                            break;
                        }
                    }
                    if (i != pvars->marker_count) {
                        j = i;
                        break;
                    }
                }
                if (segment == (*(s32 **)((u8 *)pvars + 0x358))[0]) {
                    *(u128_t *)out = *(u128_t *)((*(s32 **)((u8 *)pvars + 0x358)) + segment * 4);
                    return 1;
                }
            }
            *(u128_t *)out = *(u128_t *)((*(s32 **)((u8 *)pvars + 0x358)) + 4 + pvars->markers[j].segment * 4);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L06_00352E20 */

/* localdecomp:start func_L06_00352FB0 */
/* Counterpart of the takeoff lookup for ground stretches. If the last marker at or before
   segment k is not raised (or there is none), writes a path point to out, stores the marker's
   index in idx and returns 1; on a raised stretch returns 0. */
s32 megabot_path_landing_point(MegabotPathMarks *pvars, s32 dir, s32 segment, void *out, s32 *marker_index) {
    s32 marker_count = pvars->marker_count;
    s32 i;
    s32 j;

    if (marker_count == 0 || segment < pvars->markers[0].segment) {
        *(u128_t *)out = *(u128_t *)((*(s32 **)((u8 *)pvars + 0x358)) + 4);
        return 1;
    }
    for (; segment >= 0; segment--) {
        for (i = marker_count - 1; i >= 0; i--) {
            if (pvars->markers[i].segment == segment) {
                break;
            }
        }
        if (i >= 0) {
            if (0.0f < pvars->markers[i].val) {
                qzero(out);
                if (marker_index != 0) {
                    *marker_index = -1;
                }
                return 0;
            }
            j = i;
            if (marker_index != 0) {
                *marker_index = j;
            }
            if (dir <= 0) {
                for (segment++; segment < (*(s32 **)((u8 *)pvars + 0x358))[0]; segment++) {
                    for (i = j + 1; i < pvars->marker_count; i++) {
                        if (pvars->markers[i].segment == segment) {
                            break;
                        }
                    }
                    if (i != pvars->marker_count) {
                        j = i;
                        break;
                    }
                }
                if (segment == (*(s32 **)((u8 *)pvars + 0x358))[0]) {
                    *(u128_t *)out = *(u128_t *)((*(s32 **)((u8 *)pvars + 0x358)) + segment * 4);
                    return 1;
                }
            }
            *(u128_t *)out = *(u128_t *)((*(s32 **)((u8 *)pvars + 0x358)) + 4 + pvars->markers[j].segment * 4);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L06_00352FB0 */

/* localdecomp:start func_L06_00353160 */
/* Returns the value of the last path marker at or before segment a1 (positive values are the
   height of a raised stretch), or 0 if there is none. */
f32 megabot_path_marker_value(u8 *pvars, s32 segment) {
    MegabotPathMarks *markers = (MegabotPathMarks *)pvars;
    s32 marker_count = markers->marker_count;
    s32 k;
    s32 i;
    if (marker_count == 0) {
        return 0.0f;
    }
    if (segment < markers->markers[0].segment) {
        return 0.0f;
    }
    for (k = segment; k >= 0; k--) {
        for (i = marker_count - 1; i >= 0; i--) {
            if (markers->markers[i].segment == k) {
                break;
            }
        }
        if (i >= 0) {
            return markers->markers[i].val;
        }
    }
    return 0.0f;
}
/* localdecomp:end func_L06_00353160 */

/* localdecomp:start func_L06_00353208 */
/* Sets the signed distance still to travel along the path (pvars +0x34C). */
void megabot_set_path_distance(s32 moby, u8 *pvars, f32 distance) {
    *(f32 *)(pvars + 844) = distance;
}
/* localdecomp:end func_L06_00353208 */

/* localdecomp:start func_L06_00353210 */
extern void vec_set_length(void *, void *, f32);
/* Writes to d a point on segment i of the path, offset from point i along the segment direction.
   The distance is a float argument passed straight through to vec_set_length; the last segment's
   direction is reused past the end. */
void path_point_along(u8 *out, s32 *path, s32 segment) {
    if (segment < path[0] - 1) {
        vec_sub_ab(out, (u8 *)path + segment * 16 + 0x20, (u8 *)path + segment * 16 + 0x10);
    } else {
        vec_sub_ab(out, (u8 *)path + segment * 16 + 0x10, (u8 *)path + segment * 16);
    }
    ((void (*)(void *, void *))vec_set_length)(out, out);
    vec_add_ab(out, out, (u8 *)path + segment * 16 + 0x10);
}
/* localdecomp:end func_L06_00353210 */

/* localdecomp:start func_L06_003532B8 */
extern void vec_set_length(void *, void *, f32);
extern void vec3_lerp(void *, void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
typedef struct { s32 count; u8 pad[0xC]; vu0_v4 points[1]; } MegabotPath;
/* Writes to out path point i moved sideways by d: the offset is perpendicular to the path's
   flattened direction there (averaged over both neighbors inside the path) and to the axis k. */
void path_offset_point(void *vars_ptr, void *path_ptr, s32 point, s32 axis, f32 offset, void *out) {
    u8 *pvars = vars_ptr;
    MegabotPath *path = path_ptr;
    vu0_v4 dir_in;
    vu0_v4 dir_out;
    vu0_v4 tangent;
    vu0_v4 side;
    if (point == 0 && *(s32 *)(pvars + 0x340) == 0) {
        vec_sub_ab(&tangent, &path->points[1], &path->points[0]);
        tangent.z = 0.0f;
    } else if (point == path->count - 1 && *(s32 *)(pvars + 0x340) == 0) {
        vec_sub_ab(&tangent, &path->points[point], &path->points[point - 1]);
        tangent.z = 0.0f;
    } else {
        vec_sub_ab(&dir_in, &path->points[point], &path->points[(point + path->count - 1) % path->count]);
        dir_in.z = 0.0f;
        vec_set_length(&dir_in, &dir_in, 1.0f);
        vec_sub_ba(&dir_out, &path->points[(point + 1) % path->count], &path->points[point]);
        dir_out.z = 0.0f;
        vec_set_length(&dir_out, &dir_out, 1.0f);
        vec3_lerp(&tangent, &dir_in, &dir_out, 0.5f);
    }
    vec3_cross(&side, (void *)axis, &tangent);
    vec_set_length(out, &side, offset);
    vec_add_ab(out, out, &path->points[point]);
}
/* localdecomp:end func_L06_003532B8 */

/* localdecomp:start func_L06_00353480 */
extern void path_offset_point(void *, void *, s32, s32, f32, void *);
extern void vec3_lerp(void *, void *, void *, f32);
typedef struct { u8 pad[0xC]; f32 f; } __attribute__((aligned(16))) E_00353480;
typedef struct { s32 n; u8 pad[0xC]; E_00353480 e[1]; } P_00353480;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00353480;
/* Writes to out the position t units along segment i of the path, shifted sideways by d,
   interpolating between the offset points at both ends of the segment. */
void path_offset_position(u8 *pvars, P_00353480 *path, s32 segment, f32 t, f32 offset, s32 axis, void *out) {
    V_00353480 from_point;
    V_00353480 to_point;
    s32 from_index;
    s32 to_index;
    if (segment == path->n - 1) {
        if (*(s32 *)(pvars + 0x340) != 0) {
            from_index = segment;
            to_index = (segment + 1) % path->n;
        } else if (0.0001f < t) {
            from_index = path->n - 2;
            to_index = segment;
            t += path->e[from_index].f;
        } else {
            from_index = segment;
            t = 0.0f;
            to_index = from_index;
        }
    } else {
        from_index = segment;
        to_index = from_index + 1;
    }
    if (0.0001f < t) {
        path_offset_point(pvars, path, from_index, axis, offset, &from_point);
        path_offset_point(pvars, path, to_index, axis, offset, &to_point);
        vec3_lerp(out, &from_point, &to_point, t / path->e[from_index].f);
    } else {
        path_offset_point(pvars, path, from_index, axis, offset, out);
    }
}
/* localdecomp:end func_L06_00353480 */

/* localdecomp:start func_L06_00353610 */
#include "vu0.h"
extern void vec3_cross(void *, void *, void *);
/* Writes to out the cross product of segment i's flattened direction and the flattened vector
   from a3 to a4, probably to tell which side of the path a4 is on. */
void path_segment_side_cross(u8 *pvars, u32 path, s32 segment, void *from, void *to, void *out) {
    vu0_v4 seg_start;
    vu0_v4 seg_end;
    vu0_v4 seg_dir;
    vu0_v4 to_vec;
    s32 n = *(s32 *)path;
    if (segment < n - 1 || *(s32 *)(pvars + 0x340) != 0) {
        seg_start = *(vu0_v4 *)(path + segment * 16 + 0x10);
        seg_end = *(vu0_v4 *)(path + ((segment + 1) % n) * 16 + 0x10);
    } else {
        seg_start = *(vu0_v4 *)(path + segment * 16); seg_end = *(vu0_v4 *)(path + segment * 16 + 0x10);
    }
    vec_sub_ba(&seg_dir, &seg_end, &seg_start);
    seg_dir.z = 0.0f;
    vec_sub_ab(&to_vec, to, from);
    to_vec.z = 0.0f;
    vec3_cross(out, &seg_dir, &to_vec);
}
/* localdecomp:end func_L06_00353610 */

/* localdecomp:start func_L06_003536C0 */
extern f32 vec_length(void *);
extern f32 vec_distance_xy(void *, void *);
extern s32 segment_clip_vertical_cylinder(void *, void *, void *, void *, void *, void *, void *, f32);
extern void path_offset_point(void *, void *, s32, s32, f32, void *);
typedef struct { s32 n; u8 pad[0xC]; vu0_v4 e[1]; } P_003536C0;
typedef struct {
    u8 *pvars;
    s32 segment;
    vu0_v4 *start;
    vu0_v4 *center;
    s32 axis;
    f32 radius;
    f32 offset;
} PathCircleQuery;
typedef struct {
    vu0_v4 pos;
    s32 segment;
    f32 dist;
} PathCircleCrossing;

static __inline__ void vcopy_003536C0(void *d, void *s) { *(vu0_v4 *)d = *(vu0_v4 *)s; }

/* Finds where the path, shifted sideways, crosses a circle around the center point, searching
   forward and then backward from the start segment. h1 and h2 receive the two crossings; the
   result has bit 0 set if h1 was found and bit 1 if h2 was. Returns 0 at once when the start is
   already far outside. */
s32 path_circle_crossings(PathCircleQuery *query, PathCircleCrossing *entry, PathCircleCrossing *exit)
{
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 hit_a;
    vu0_v4 hit_b;
    vu0_v4 center;
    f32 t1;
    f32 t2;
    s32 flags;
    P_003536C0 *path;
    s32 segments_left;
    s32 i;

    flags = 0;
    path = *(P_003536C0 **)(query->pvars + 0x358);
    if (vec_distance_xy(query->center, query->start) > query->offset + query->radius) {
        entry->pos = *query->start;
        entry->segment = query->segment;
        vec_sub_ab(&hit_a, query->start, &path->e[query->segment]);
        entry->dist = vec_length(&hit_a);
        exit->pos = *query->start;
        exit->segment = query->segment;
        exit->dist = entry->dist;
        return 0;
    }
    if (*(s32 *)(query->pvars + 0x340) != 0) {
        segments_left = path->n;
    } else {
        segments_left = path->n - query->segment - 1;
    }
    for (i = query->segment; segments_left != 0; segments_left--) {
        if (0.0f < query->offset) {
            path_offset_point(query->pvars, path, i, query->axis, query->offset, &a);
            path_offset_point(query->pvars, path, i + 1, query->axis, query->offset, &b);
        } else {
            vcopy_003536C0(&a, &path->e[i]);
            vcopy_003536C0(&b, &path->e[i + 1]);
        }
        center = *query->center;
        if (segment_clip_vertical_cylinder(&hit_a, &hit_b, &t1, &t2, &a, &b, &center, query->radius) != 0) {
            if (0.0001f < t1 && t1 < 0.999f) {
                entry->pos = hit_a;
                entry->segment = i;
                flags |= 1;
                entry->dist = path->e[i].w * t1;
            }
            if (0.0001f < t2 && t2 < 0.999f) {
                exit->pos = hit_b;
                exit->segment = i;
                flags |= 2;
                exit->dist = path->e[i].w * t2;
                break;
            }
        }
        i = (i + 1) % path->n;
    }
    if ((flags ^ 1) & 1) {
        if (*(s32 *)(query->pvars + 0x340) != 0) {
            segments_left = path->n;
        } else {
            segments_left = query->segment;
        }
        for (i = query->segment - 1; segments_left != 0; segments_left--) {
            if (0.0f < query->offset) {
                path_offset_point(query->pvars, path, i, query->axis, query->offset, &a);
                path_offset_point(query->pvars, path, i + 1, query->axis, query->offset, &b);
            } else {
                vcopy_003536C0(&a, &path->e[i]);
                vcopy_003536C0(&b, &path->e[i + 1]);
            }
            center = *query->center;
            if (segment_clip_vertical_cylinder(&hit_a, &hit_b, &t1, &t2, &a, &b, &center, query->radius) != 0 && 0.0001f < t1 && t1 < 0.999f) {
                entry->pos = hit_a;
                entry->segment = i;
                flags |= 1;
                entry->dist = path->e[i].w * t1;
                break;
            }
            i = (i + path->n - 1) % path->n;
        }
    }
    return flags;
}
/* localdecomp:end func_L06_003536C0 */

/* localdecomp:start func_L06_00353AC8 */
extern f32 vec_length(void *);
/* Keeps point a0 between lo and hi units from a1 (with a 0.01 margin), moving it along the line
   between them. Returns 1 if it was moved. */
s32 vec_clamp_distance(void *point, void *center, f32 min_dist, f32 max_dist) {
    vu0_v4 offset;
    f32 dist;
    vec_sub_ab(&offset, point, center);
    dist = vec_length(&offset);
    if (dist < min_dist + 0.01f) {
        vec_set_length(&offset, &offset, min_dist + 0.01f);
    } else if (max_dist - 0.01f < dist) {
        vec_set_length(&offset, &offset, max_dist - 0.01f);
    } else {
        return 0;
    }
    vec_add_ab(point, center, &offset);
    return 1;
}
/* localdecomp:end func_L06_00353AC8 */

/* localdecomp:start func_L06_00353B90 */
extern void path_point_along(u8 *, s32 *, s32);
extern f32 vec_distance_xy(void *, void *);
extern void path_offset_position_00353B90(void *, void *, s32, f32, f32, s32, void *);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00353B90;
/* Keeps a destination within the path's maximum side offset (pvars +0x304) and inside the path's
   ends. When it has to change it, rewrites the position a1 and returns 1. */
s32 path_destination_clamp(u8 **query, void *pos, s32 *segment, f32 *segment_dist) {
    V_00353B90 path_pos;
    s32 *path = *(s32 **)(*(u8 **)(*query + 4) + 0x358);
    f32 side_dist;
    f32 max_side;
    s32 changed;
    ((void (*)(void *, void *, s32, f32))path_point_along)(&path_pos, path, *segment, *segment_dist);
    side_dist = vec_distance_xy(pos, &path_pos);
    max_side = *(f32 *)(*(u8 **)(*query + 4) + 0x304);
    changed = 0;
    if (max_side < side_dist) {
        side_dist = max_side;
        changed = 1;
    }
    if (*segment == path[0] - 1 && 0.0f < *segment_dist) {
        *segment_dist = 0.0f;
        changed = 1;
    } else if (*segment == 0 && *segment_dist < 0.0f) {
        *segment_dist = 0.0f;
        changed = 1;
    }
    if (changed) {
        path_offset_position_00353B90(*(void **)(*query + 4), path, *segment, *segment_dist, side_dist, *(s32 *)(query + 5), pos);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00353B90 */

/* localdecomp:start func_L06_00353CB8 */
/* localdecomp:start func_L06_00353CB8 */
extern s32 megabot_path_takeoff_point_00353CB8(void *, s32, s32, void *);
extern s32 vec_clamp_distance_00353CB8(void *a0, void *a1, f32 lo, f32 hi);
extern s32 path_destination_clamp_00353CB8(u8 **a0, void *a1, s32 *a2, f32 *a3);
extern void path_offset_position_00353CB8(void *, void *, s32, f32, f32, s32, void *);
extern void path_locate(void *, void *, void *, void *);
extern s32 spline_advance(void *, void *, void *, void *, s32, f32);
extern f32 path_segment_distance_00353CB8(void *, s32, s32, f32, f32);
extern f32 rand_range(f32, f32);
typedef struct { u8 pad[0x10]; s32 k; f32 t; } K_00353CB8;
typedef struct { u8 pad[0x340]; s32 n340; u8 pad344[0x358 - 0x344]; void *path; u8 pad35C[0x390 - 0x35C]; s32 f390; } Y_00353CB8;
typedef struct { u8 pad[4]; Y_00353CB8 *y; void *pos; u8 pad0C[0x14 - 0xC]; f32 lo; f32 hi; f32 lim; } O_00353CB8;
typedef struct { void *pos; s32 *k; f32 *t; } PathDestination;
typedef struct {
    O_00353CB8 *obj;
    PathDestination *q;
    s32 pad8;
    f32 fC;
    f32 f10;
    s32 k14;
    K_00353CB8 *a;
    K_00353CB8 *b;
} PathPickQuery;
/* Picks a random destination on the stretch of path between the two bounds, after pulling the
   bounds off raised stretches, with a random side offset, and keeps it in range of the reference
   point. Writes the position, segment and distance; returns 0 if the stretch is empty or the
   result lands on a raised stretch. */
s32 path_random_destination(PathPickQuery *query) {
    vu0_v4 out;
    vu0_v4 takeoff_pos;
    s32 clip_segment;
    f32 clip_dist;
    s32 pick_segment;
    f32 pick_dist;
    void *path;
    s32 k;
    s32 i;
    f32 d;
    f32 max_side;

    k = query->a->k;
    path = query->obj->y->path;
    if (0.0f < query->a->t) {
        k++;
    }
    if (megabot_path_takeoff_point_00353CB8(query->obj->y, -1, k, &takeoff_pos)) {
        path_locate(path, &takeoff_pos, &query->a->k, &query->a->t);
        spline_advance(path, query->a, &query->a->k, &query->a->t, query->obj->y->n340, 0.1f);
    } else if (0.0f < query->a->t) {
        k = query->a->k;
        if (megabot_path_takeoff_point_00353CB8(query->obj->y, -1, k, &takeoff_pos)) {
            path_locate(path, &takeoff_pos, &clip_segment, &clip_dist);
            if (clip_segment != k || !(clip_dist < query->a->t)) {
                query->a->k = clip_segment;
                query->a->t = clip_dist;
                spline_advance(path, query->a, &query->a->k, &query->a->t, query->obj->y->n340, 0.1f);
            }
        }
    }
    k = query->b->k;
    if (megabot_path_takeoff_point_00353CB8(query->obj->y, 1, k, &takeoff_pos)) {
        path_locate(path, &takeoff_pos, &query->b->k, &query->b->t);
        spline_advance(path, query->b, &query->b->k, &query->b->t, query->obj->y->n340, -0.1f);
    } else if (0.0f < query->b->t) {
        k = query->b->k + 1;
        if (megabot_path_takeoff_point_00353CB8(query->obj->y, 1, k, &takeoff_pos)) {
            path_locate(path, &takeoff_pos, &clip_segment, &clip_dist);
            if (clip_segment != k || !(query->b->t < clip_dist)) {
                query->b->k = clip_segment;
                query->b->t = clip_dist;
                spline_advance(path, query->b, &query->b->k, &query->b->t, query->obj->y->n340, -0.1f);
            }
        }
    }
    if (path_segment_distance_00353CB8(path, query->a->k, query->b->k, query->a->t, query->b->t) < 0.0f) {
        return 0;
    }
    d = rand_range(0.0f, path_segment_distance_00353CB8(path, query->a->k, query->b->k, query->a->t, query->b->t));
    pick_segment = query->a->k;
    pick_dist = query->a->t;
    spline_advance(path, &out, &pick_segment, &pick_dist, query->obj->y->n340, d);
    d = rand_range(query->fC, query->f10);
    max_side = query->obj->lim;
    if (max_side < d) {
        d = max_side;
    } else if (d < -max_side) {
        d = -max_side;
    }
    path_offset_position_00353CB8(query->obj->y, path, pick_segment, pick_dist, d, query->k14, query->q->pos);
    *query->q->k = pick_segment;
    *query->q->t = pick_dist;
    if (query->obj->y->f390 == 0) {
        for (i = 3; i > 0; i--) {
            if (!vec_clamp_distance_00353CB8(query->q->pos, query->obj->pos, query->obj->lo, query->obj->hi)) {
                break;
            }
            path_locate(path, query->q->pos, query->q->k, query->q->t);
            if (!path_destination_clamp_00353CB8((u8 **)query, query->q->pos, query->q->k, query->q->t)) {
                break;
            }
        }
    }
    return !megabot_path_takeoff_point_00353CB8(query->obj->y, -1, *query->q->k, &takeoff_pos);
}
/* localdecomp:end func_L06_00353CB8 */
/* localdecomp:end func_L06_00353CB8 */

/* localdecomp:start func_L06_00354118 */
extern void vec_set_length(void *, void *, f32);
extern f32 vec_distance(void *, void *);
typedef struct { u8 pad[0x358]; u8 *pts; } M_00354118;
typedef struct { u8 pad[4]; M_00354118 *m; vu0_v4 *to; s32 idx; vu0_v4 *from; u8 pad2[8]; f32 len; } A_00354118;
typedef struct { vu0_v4 *pos; s32 *idx; f32 *out; } B_00354118;
/* Fallback destination: the point a fixed distance from `from` towards `to`, with its segment
   and the distance to the next path point. */
void path_destination_toward_target(void *query_ptr, s32 out_ptr) {
    A_00354118 *query = query_ptr;
    B_00354118 *result = (B_00354118 *)out_ptr;
    vu0_v4 dir;
    vu0_v4 *points = (vu0_v4 *)query->m->pts;
    vec_sub_ab(&dir, query->to, query->from);
    vec_set_length(result->pos, &dir, query->len);
    vec_add_ab(result->pos, result->pos, query->from);
    *result->idx = query->idx;
    *result->out = vec_distance(&points[query->idx + 1], result->pos);
}
/* localdecomp:end func_L06_00354118 */

/* localdecomp:start func_L06_003541C8 */
typedef struct {
    u8 pad0[832];
    s32 unk340;
    u8 pad344[856 - 836];
    s32 *unk358;
} O3534C8;

typedef struct {
    s32 unk0;
    O3534C8 *unk4;
    s32 unk8;
    s32 unkC;
} S3534C8;

typedef struct {
    u8 pad0[16];
    s32 unk10;
    f32 unk14;
} T3534C8;

extern void path_destination_toward_target(void *, s32);

/* Completes the pair of path bounds after a circle search. With nothing found it writes the
   fallback destination and returns 0; otherwise a missing bound is filled from the start point
   on a looped path, or from the path's end, and it returns 1. */
s32 path_bounds_complete(s32 flags, f32 start_dist, S3534C8 *query, s32 result, T3534C8 *lower, T3534C8 *upper) {
    if (flags == 0) {
        path_destination_toward_target(query, result);
        return 0;
    }
    if (query->unk4->unk340 != 0) {
        if ((flags ^ 1) & 1) {
            lower->unk10 = query->unkC;
            lower->unk14 = start_dist;
        }
        if (!(flags & 2)) {
            upper->unk10 = query->unkC;
            upper->unk14 = start_dist;
        }
    } else {
        if ((flags ^ 1) & 1) {
            lower->unk10 = 0;
            lower->unk14 = 0.0f;
        }
        if (!(flags & 2)) {
            upper->unk10 = query->unk4->unk358[0] - 1;
            upper->unk14 = 0.0f;
        }
    }
    return 1;
}
/* localdecomp:end func_L06_003541C8 */

/* localdecomp:start func_L06_00354270 */
extern void path_destination_toward_target_00354270(void *, s32);
typedef struct {
    u8 pad[0x344];
    s32 k344;
    f32 t348;
    u8 pad34C[0x358 - 0x34C];
    MegabotPath *pts;
    u8 pad35C[0x390 - 0x35C];
    s32 f390;
} MegabotDestinationPvars;
typedef struct {
    u8 pad[4];
    MegabotDestinationPvars *m;
    vu0_v4 *to;
    s32 idx;
    vu0_v4 *from;
    f32 lo;
    f32 hi;
    f32 lim;
} MegabotDestinationQuery;
typedef struct {
    vu0_v4 pos;
    s32 k;
    f32 t;
} PathBound;
typedef struct {
    MegabotDestinationPvars *m;
    s32 idx;
    vu0_v4 *from;
    vu0_v4 *to;
    vu0_v4 *mid;
    f32 hi;
    f32 lim;
} P_00354270;
typedef struct {
    MegabotDestinationQuery *a;
    s32 b;
    f32 dist;
    f32 fC;
    f32 f10;
    vu0_v4 *mid;
    PathBound *k0;
    PathBound *k1;
} S_00354270;
extern f32 vec_length(void *);
extern f32 vec_distance(void *, void *);
extern f32 path_segment_distance_00354270(void *, s32, s32, f32, f32);
extern void path_segment_side_cross_00354270(void *, void *, s32, void *, void *, void *);
extern s32 path_circle_crossings_00354270(void *, void *, void *);
extern s32 megabot_path_takeoff_point_00354270(void *, s32, s32, void *);
extern f32 dist2_xy(void *, void *);
extern void copy_memory_aligned(void *, void *, s32);
extern void copy_qwords(void *, void *, s32);
extern s32 path_bounds_complete_00354270(s32, f32, S3534C8 *, s32, T3534C8 *, T3534C8 *);
extern s32 path_random_destination_00354270(PathPickQuery *);

/* Chooses a destination on the path at the wanted range from the target. Returns 1 with a
   destination, 0 if none was found, and -1 when the target is too far from the path, after
   writing a point towards it instead. */
s32 megabot_choose_path_destination(MegabotDestinationQuery *query, s32 result) {
    vu0_v4 start_offset;
    vu0_v4 mid;
    vu0_v4 v;
    PathBound lower;
    PathBound upper;
    PathBound save;
    P_00354270 circle;
    S_00354270 pick;
    PathBound tmp;
    MegabotPath *path;
    f32 start_dist;
    f32 target_dist;
    f32 travel;
    s32 flags;
    s32 k;

    path = query->m->pts;
    vec_sub_ab(&start_offset, query->from, &path->points[query->idx]);
    start_dist = vec_length(&start_offset);
    target_dist = vec_distance(query->to, query->from);
    travel = path_segment_distance_00354270(path, query->idx, query->m->k344, start_dist, query->m->t348);
    if (query->hi + query->lim < target_dist) {
        path_destination_toward_target_00354270(query, result);
        return -1;
    }
    path_segment_side_cross_00354270(query->m, path, query->idx, query->from, query->to, &mid);
    circle.m = query->m;
    circle.idx = query->idx;
    circle.from = query->from;
    circle.to = query->to;
    circle.mid = &mid;
    circle.hi = query->hi;
    circle.lim = query->lim;
    pick.a = query;
    pick.b = result;
    pick.dist = target_dist;
    pick.mid = &mid;
    pick.k0 = &lower;
    pick.k1 = &upper;
    if (query->m->f390 != 0) {
        lower.k = 0;
        lower.t = 0.0f;
        upper.k = path->count - 1;
        upper.t = 0.0f;
        return path_random_destination_00354270((PathPickQuery *)&pick) != 0;
    } else {
        if (query->lim < target_dist && target_dist - query->lim < query->lo * 0.5f && 0.0f < target_dist - query->lo) {
            flags = path_circle_crossings_00354270(&circle, &lower, &upper);
            if (!path_bounds_complete_00354270(flags, start_dist, (S3534C8 *)query, result, (T3534C8 *)&lower, (T3534C8 *)&upper)) {
                return 0;
            }
            if (travel < 0.0f) {
                k = lower.k;
                k -= 0 < k;
            } else {
                k = upper.k;
                k += k < path->count - 1;
            }
            if (megabot_path_takeoff_point_00354270(query->m, 0.0f < travel, k, &v) && dist2_xy(&v, query->to) < query->lo) {
                travel = -travel;
            }
            if (travel < 0.0f) {
                copy_memory_aligned(&save, &upper, 0x20);
                upper.k = query->idx;
                upper.t = start_dist;
            } else {
                copy_memory_aligned(&save, &lower, 0x20);
                lower.k = query->idx;
                lower.t = start_dist;
            }
            pick.fC = target_dist - query->hi;
            pick.f10 = query->lim;
            if (path_random_destination_00354270((PathPickQuery *)&pick)) {
                return 1;
            }
            if (travel < 0.0f) {
                copy_memory_aligned(&upper, &save, 0x20);
                lower.k = query->idx;
                lower.t = start_dist;
            } else {
                copy_memory_aligned(&lower, &save, 0x20);
                upper.k = query->idx;
                upper.t = start_dist;
            }
            if (path_random_destination_00354270((PathPickQuery *)&pick)) {
                return 1;
            }
        }
        if (target_dist < query->lo) {
            circle.lim = 0.0f;
            flags = path_circle_crossings_00354270(&circle, &lower, &upper);
            if (!path_bounds_complete_00354270(flags, start_dist, (S3534C8 *)query, result, (T3534C8 *)&lower, (T3534C8 *)&upper)) {
                return 0;
            }
            if (travel < 0.0f) {
                k = lower.k;
                k -= 0 < k;
            } else {
                k = upper.k;
                k += k < path->count - 1;
            }
            if (megabot_path_takeoff_point_00354270(query->m, 0.0f < travel, k, &v) && dist2_xy(&v, query->to) < query->lo) {
                travel = -travel;
            }
            if (travel < 0.0f) {
                copy_qwords(&tmp, &lower, 0x20);
            } else {
                copy_qwords(&tmp, &upper, 0x20);
            }
            circle.hi = query->lo;
            flags = path_circle_crossings_00354270(&circle, &lower, &upper);
            path_bounds_complete_00354270(flags, start_dist, (S3534C8 *)query, result, (T3534C8 *)&lower, (T3534C8 *)&upper);
            if (travel < 0.0f) {
                copy_qwords(&upper, &lower, 0x20);
                copy_qwords(&lower, &tmp, 0x20);
            } else {
                copy_qwords(&lower, &upper, 0x20);
                copy_qwords(&upper, &tmp, 0x20);
            }
            pick.fC = -query->lim;
            pick.f10 = query->lim;
            if (path_random_destination_00354270((PathPickQuery *)&pick)) {
                return 1;
            }
        }
        flags = path_circle_crossings_00354270(&circle, &lower, &upper);
        if (!path_bounds_complete_00354270(flags, start_dist, (S3534C8 *)query, result, (T3534C8 *)&lower, (T3534C8 *)&upper)) {
            return 0;
        }
        pick.fC = target_dist - query->hi;
        pick.f10 = query->lim;
        return path_random_destination_00354270((PathPickQuery *)&pick) != 0;
    }
}
/* localdecomp:end func_L06_00354270 */

/* localdecomp:start func_L06_00354828 */
/* from level 04's `galactic_ranger_ground_smoke_spawn` */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00354828;
typedef struct { u8 pad[0x5C]; u8 *p5C; } S_00354828;

extern S_00354828 D_L06_0021E4D8;
__asm__(".extern D_L06_0021E4D8, 16");
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Puffs dust on the ground below a point less than 20 units up: a3 particles, fainter the higher
   the point is. The moby and pvars arguments are unused. */
void megabot_spawn_ground_dust(u8 *a0, u8 *a1, void *pos, s32 count) {
    V4_00354828 probe;
    V4_00354828 ground_pos;
    V4_00354828 velocity;
    V4_00354828 *pp;
    V4_00354828 *qq;
    f32 height;
    f32 ratio;
    f32 ground_z;
    f32 z;
    s32 alpha;
    u8 *particle;

    probe = *(V4_00354828 *)pos;
    ground_pos = *(V4_00354828 *)pos;
    ground_z = raycast_down_height_front(&probe, 0, 0, 0.5f);
    height = probe.z - ground_z;
    ground_pos.z = ground_z;
    if (height > 0.0f && height < 20.0f) {
        ratio = (height - 10.0f) / 10.0f;
        if (ratio > 1.0f) {
            ratio = 1.0f;
        } else if (ratio < 0.0f) {
            ratio = 0.0f;
        }
        alpha = 64 - (s32)(ratio * 64.0f);
        if (alpha < 15) {
            return;
        }
        ratio = (height - 10.0f) / 10.0f;
        if (ratio > 1.0f) {
            ratio = 1.0f;
        } else if (ratio < 0.0f) {
            ratio = 0.0f;
        }
        if (count > 0) {
            z = 0.010000001f;
            pp = &ground_pos;
            qq = &velocity;
            do {
                ratio = rand_angle();
                velocity.x = fast_cos(ratio) * 0.060000002f;
                ratio = rand_angle();
                velocity.y = fast_sin(ratio) * 0.060000002f;
                velocity.z = z;
                particle = particle_spawn_flame(pp, qq, 0x32, 0x303234, rand_below(3), alpha, 0, 0, 157500.0f, 315000.0f, 0.0f);
                if (particle != 0) {
                    particle[2] = *D_L06_0021E4D8.p5C;
                    particle[3] = 0x48;
                }
                count--;
            } while (count != 0);
        }
    }
}
/* localdecomp:end func_L06_00354828 */

/* localdecomp:start func_L06_00354A40 */
extern void megabot_turret_points(s32, u8 *, void *, void *);
extern void particle_spawn_jet(s32, void *, void *, void *, s32);
extern void megabot_spawn_ground_dust(u8 *, u8 *, void *, s32);
__asm__(".extern D_L06_001DD2F8, 4");
extern u8 megabot_jet_effect;

/* Draws one frame of the thruster effect: a jet downwards from each of the two thruster joints,
   with a little dust below. */
void megabot_thruster_effect(u8 *moby, u8 *pvars) {
    u128_t vectors[3];
    vectors[2] = *(u128_t *)(pvars + 0x110);
    ((float *)&vectors[2])[2] += -0.36f;
    megabot_turret_points((s32)moby, pvars, &vectors[0], &vectors[1]);
    particle_spawn_jet(0, &vectors[0], &vectors[2], &megabot_jet_effect, 1);
    particle_spawn_jet(0, &vectors[1], &vectors[2], &megabot_jet_effect, 1);
    megabot_spawn_ground_dust(moby, pvars, &vectors[0], 1);
    megabot_spawn_ground_dust(moby, pvars, &vectors[1], 1);
}
/* localdecomp:end func_L06_00354A40 */

/* localdecomp:start func_L06_00354B08 */
extern void megabot_thruster_blast(u8 *, u8 *);
extern s32 megabot_burst_effect;
__asm__(".extern D_L06_001DD308, 4");
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00354B08;
/* Thruster burst: the ground blast, two jets from each thruster joint and a heavy puff of dust. */
void megabot_thruster_takeoff_burst(u8 *moby, u8 *pvars) {
    V_00354B08 left_joint;
    V_00354B08 right_joint;
    V_00354B08 jet_velocity;
    megabot_thruster_blast(moby, pvars);
    megabot_turret_points((s32)moby, pvars, &left_joint, &right_joint);
    jet_velocity = *(V_00354B08 *)(pvars + 0x110);
    jet_velocity.z += -0.36f;
    particle_spawn_jet(0, &left_joint, &jet_velocity, &megabot_burst_effect, 1);
    particle_spawn_jet(0, &right_joint, &jet_velocity, &megabot_burst_effect, 1);
    jet_velocity.z += -0.09f;
    particle_spawn_jet(0, &left_joint, &jet_velocity, &megabot_burst_effect, 1);
    particle_spawn_jet(0, &right_joint, &jet_velocity, &megabot_burst_effect, 1);
    megabot_spawn_ground_dust(moby, pvars, &left_joint, 20);
    megabot_spawn_ground_dust(moby, pvars, &right_joint, 20);
}
/* localdecomp:end func_L06_00354B08 */

/* localdecomp:start func_L06_00354C28 */
extern s32 megabot_burst_effect;
__asm__(".extern D_L06_001DD308, 4");
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00354C28;
/* Thruster burst, identical to `megabot_thruster_takeoff_burst` but used when the moby leaves animation
   sequence 7. */
void megabot_thruster_end_burst(u8 *moby, u8 *pvars) {
    V_00354C28 left_joint;
    V_00354C28 right_joint;
    V_00354C28 jet_velocity;
    megabot_thruster_blast(moby, pvars);
    megabot_turret_points((s32)moby, pvars, &left_joint, &right_joint);
    jet_velocity = *(V_00354C28 *)(pvars + 0x110);
    jet_velocity.z += -0.36f;
    particle_spawn_jet(0, &left_joint, &jet_velocity, &megabot_burst_effect, 1);
    particle_spawn_jet(0, &right_joint, &jet_velocity, &megabot_burst_effect, 1);
    jet_velocity.z += -0.09f;
    particle_spawn_jet(0, &left_joint, &jet_velocity, &megabot_burst_effect, 1);
    particle_spawn_jet(0, &right_joint, &jet_velocity, &megabot_burst_effect, 1);
    megabot_spawn_ground_dust(moby, pvars, &left_joint, 20);
    megabot_spawn_ground_dust(moby, pvars, &right_joint, 20);
}
/* localdecomp:end func_L06_00354C28 */

/* localdecomp:start func_L06_00354D48 */
extern void megabot_thruster_effect(u8 *a0, u8 *a1);
extern void megabot_thruster_end_burst(u8 *a0, u8 *a1);
extern void megabot_thruster_takeoff_burst(u8 *a0, u8 *a1);

/* Runs what are probably the thruster effects from the animation: a burst on entering sequence
   7, a steady jet while in it and a second burst on leaving. Pvars +0x360 records that they are
   on. */
void megabot_update_thrusters(u8 *moby, u8 *pvars) {
    if (*(s32 *)(pvars + 864) != 0) {
        if (moby[67] == 7) {
            megabot_thruster_effect(moby, pvars);
        } else {
            megabot_thruster_end_burst(moby, pvars);
            *(s32 *)(pvars + 864) = 0;
        }
    } else if (moby[67] == 7) {
        megabot_thruster_takeoff_burst(moby, pvars);
        *(s32 *)(pvars + 864) = 1;
    }
}
/* localdecomp:end func_L06_00354D48 */

/* localdecomp:start func_L06_00354DC0 */
extern void moby_anim_blend_with_part(u8 *a0, u8 *a1, s32 a2, s32 a3, s32 a4);
extern s32 megabot_should_wake(u8 *a0, s32 a1);
extern void moby_set_state(u8 *a0, s32 a1, s32 a2);
/* Idle check: when the hero is in the trigger area or range, or the moby's state is 2, goes to
   state 1 substate 1 with animation 1 and returns 1. */
s32 megabot_check_wake(u8 *moby) {
    s32 pvars = *(s32 *)(moby + 104);
    if (megabot_should_wake(moby, pvars) != 0 || moby[32] == 2) {
        moby_set_state(moby, 1, 1);
        ((void (*)(u8 *moby, s32 a1, s32 a2, s32 a3, s32 t0))moby_anim_blend_with_part)(moby, pvars, 1, 0, 10);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00354DC0 */

/* localdecomp:start func_L06_00354E38 */
/* When the animation has finished, either plays the queued sequence 0x11 (pvars +0x33C), or goes
   to state 1 with substate 3 (a distance is queued in pvars +0x338) or 5, returning 1. */
s32 megabot_wake_anim_done(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[0x60] & 2) {
        if (*(s32 *)(pvars + 0x33C) != 0) {
            moby_anim_blend_with_part(moby, pvars, 0x11, 0, 10);
            *(s32 *)(pvars + 0x33C) = 0;
        } else {
            if (0.0f < *(f32 *)(pvars + 0x338)) {
                moby_set_state(moby, 1, 3);
                moby_anim_blend_with_part(moby, pvars, 2, 0, 10);
            } else {
                moby_set_state(moby, 1, 5);
                moby_anim_blend_with_part(moby, pvars, 2, 0, 10);
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L06_00354E38 */
