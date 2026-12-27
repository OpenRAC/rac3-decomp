#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/hero_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `hero_floor_material` in
 * src/levels/shared/hero/hero_joint_and_point_effects.c. Constants changed from PAL to NTSC-U: 75
 * -> 90.
 */
/* localdecomp:start func_L01_004E3EF0 */
extern struct Hero hero_us;
extern s32 hero_max_health_us[];
extern u8 gravity_boots_owned_us[];
extern void zero_qwords_us(void *p, s32 n);
extern void hero_guise_end(void);
extern void hero_damage_us(s32 damage);
extern void hero_change_state_us(s32 state, s32 flag);


typedef struct {
    /* 0x000 */ u8 pad_00[0x1A8];
    /* 0x1A8 */ s32 unk_1A8;
} HeroBodyMobyViewUnk24;


/*
 * Reacts to the ground's collision material (the ground probe's s16 at hero+0x1470): 1 lava, 3
 * quicksand, 4 slide, 7, 11, 13, 14 puddle, 0 water, 17 hazard; sets the surface flags the hero's
 * states read, and changes state when the material says so.
 */
void hero_floor_material_us(void) {
    struct Hero *hero = &hero_us;
    s32 material = hero->ground_type;
    u8 keep = hero->ground_sound_class;
    s32 landed;
    s32 state;
    f32 pz;
    f32 water;
    f32 depth;

    /* clear the material's flags; the material and the byte at 0x147F are kept */
    zero_qwords_us(&hero->ground_type, 16);
    hero->ground_sound_class = keep;
    hero->ground_type = material;
    hero->wading = 0; /* wading */
    hero->gravity_boots_on = 0;
    if (hero->tilt_disabled != 0) {
        return;
    }
    /* landed: on the ground this frame, or a landing from state 128 */
    landed = 0;
    if (hero->ground_frames != 0 || (hero->state == 0x80 && hero->ground_clearance < 0.4f)) {
        landed = 1;
    }
    if (material == -1) {
        return;
    }

    /* materials 2, 0x11, 0x12: walking slow in some cases */
    if (material == 2 || material == 0x11 || material == 0x12) {
        struct Hero *h = &hero_us;
        if (h->unk_1DE == 0 && (h->frames_off_any == 0 || h->ground_clearance < 2.5f)) {
            h->walk_slow_flag = 1;
            if (h->body_kind == 0 && gravity_boots_owned_us[0] != 0) {
                h->gravity_boots_on = 1;
            }
        }
    }

    /* material 17: a hazard hurts him, once per 90 frames, and holds him (state 177) */
    if (material == 0x11) {
        struct Hero *h = &hero_us;
        if (h->invulnerable_frames == 0 && h->frames_off_any == 0 && h->state_type != 7) {
            hero_damage_us(hero_max_health_us[0] / 8);
            h->invulnerable_frames = 90;
            hero_change_state_us(0xB1, 1);
        }
    }

    /* material 14: a puddle, 0.2 u deep */
    if (material == 0xE) {
        struct Hero *h = &hero_us;
        h->in_puddle = 1;
        h->water_depth = 0.2f;
        h->water_height = h->ground_z + 0.2f;
    }

    /* material 0: water; wading when it is 0.25 to 0.85 u deep */
    if (material == 0) {
        struct Hero *h = &hero_us;
        depth = h->water_height - h->ground_z;
        h->water_depth = depth;
        if (depth < 0.85f && 0.25f < depth) {
            h->wading = 1;
        }
        hero_us.in_puddle = 1;
    }

    if (material == 3) {
        struct Hero *h = &hero_us;
        h->on_material_3 = 1;
    }
    if (material == 0xB) {
        struct Hero *h = &hero_us;
        h->on_material_11 = 1;
    }
    if (material == 4) {
        struct Hero *h = &hero_us;
        h->on_burning_ground = 1;
    }
    if (material == 7) {
        struct Hero *h = &hero_us;
        h->strafe_flag_wade = 1;
    }
    if (material == 0xD) {
        struct Hero *h = &hero_us;
        h->on_material_13 = 1;
    }
    if (material == 1) {
        struct Hero *h = &hero_us;
        h->on_material_1 = material;
    }
    if (material == 8 || material == 0x12) {
        struct Hero *h = &hero_us;
        h->on_no_jump_ground = 1;
    }
    if (material == 0xC) {
        struct Hero *h = &hero_us;
        h->on_no_jump_ground = 1;
    }

    /* material 4: the slide, unless he is in a state that can't slide */
    if (hero_us.on_burning_ground != 0 && landed) {
        s32 type = hero_us.state_type;
        if (type != 0x10 && type != 0x14 && type != 7) {
            hero_change_state_us(0x30, 1);
            return;
        }
    }

    /* lava */
    if (hero_us.on_material_1 != 0 && landed) {
        struct Hero *h = &hero_us;
        if (h->body_kind == 1 && h->state != 0x7F) {
            hero_change_state_us(0x7F, 1);
            return;
        }
    }
    if (hero_us.on_material_1 != 0 && landed) {
        struct Hero *h = &hero_us;
        if (h->state != 0x38 || h->past_jump_apex != 0) {
            hero_guise_end();
            if (h->health != 0) {
                hero_change_state_us(0x38, 1);
                return;
            }
            if (((HeroBodyMobyViewUnk24 *)*(u8 **)&((struct Moby *)h->body_moby)->pclass)->unk_1A8 != 0) {
                hero_change_state_us(0x7E, 1);
                return;
            }
            hero_change_state_us(0x39, 1);
            return;
        }
    }

    if (hero_us.body_kind == 1) {
        /* critter mode: 0x50 */
        struct Hero *h = &hero_us;
        if (h->on_material_13 != 0 && h->state != 0x50) {
            pz = h->pos.z;
            water = h->water_height;
            if (__builtin_fabsf(water - (pz + 0.15f)) < 0.5f && 0.0f < water - pz) {
                if (h->vel.z < 0.0f || h->state == 0x80) {
                    hero_change_state_us(0x50, 1);
                    return;
                }
            }
        }
    } else {
        /* other: 0x81 */
        struct Hero *h = &hero_us;
        if (h->on_material_13 != 0 && h->state != 0x81) {
            pz = h->pos.z;
            water = h->water_height;
            if (__builtin_fabsf(water - (pz + 0.25f)) < 1.0f && 0.0f < water - pz) {
                if (h->vel.z < 0.0f || h->state == 0x80) {
                    hero_guise_end();
                    hero_change_state_us(0x81, 1);
                    return;
                }
            }
        }
    }

    /* quicksand: state 106, or 125 when health is gone (two whole calls: retail merges their
       tails and keeps one `jal`) */
    if (hero_us.on_material_3 != 0 && hero_us.state != 0x6A && hero_us.state != 0x7D) {
        struct Hero *h = &hero_us;
        pz = h->pos.z;
        water = h->quicksand_height;
        if (__builtin_fabsf(water - (pz + 0.25f)) < 1.0f && 0.0f < water - pz) {
            if (h->state != 0x6B || h->past_jump_apex != 0) {
                if (h->vel.z < 0.0f || h->state == 0x80) {
                    hero_guise_end();
                    if (h->health == 0) {
                        hero_change_state_us(0x7D, 1);
                    } else {
                        hero_change_state_us(0x6A, 1);
                    }
                    return;
                }
            }
        }
    }

    /* material 11: sink in quicksand */
    if (hero_us.on_material_11 != 0) {
        struct Hero *h = &hero_us;
        state = h->state;
        if (state != 0x7D && state != 0x79) {
            pz = h->pos.z;
            water = h->quicksand_height;
            if (__builtin_fabsf(water - (pz + 0.25f)) < 1.0f && 0.0f < water - pz) {
                if (h->vel.z < 0.0f || state == 0x80) {
                    hero_guise_end();
                    hero_change_state_us(0x7D, 1);
                }
            }
        }
    }
}
/* localdecomp:end func_L01_004E3EF0 */
