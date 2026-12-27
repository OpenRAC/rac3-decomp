#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/moby/moby_break_apart.h"
#include "structs/enemy.h"
#include "structs/moby.h"
#include "structs/shared_moby_records.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby_types.h"
#include "structs/particle.h"

typedef struct {
    s32 owner;
    s32 text;
    s32 frames;
    s32 counter;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
} MessageSlot;
typedef union {
    vu0_q q;
    f32 f[4];
} GroundProbeVec;


/* localdecomp:start func_L01_00452310 */

extern struct DamageRecord *moby_damage_record(void *m);
extern void crate_debris_spawn(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                          f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                          s32 h, s32 k);

/* Throws the moby's pieces with crate_debris_spawn, unless byte +0xE of its damage record is 2. */
void moby_break_apart(struct Moby *moby, s32 piece_mask, void *base_velocity, s32 c, s32 d, f32 x0, f32 speed_min, f32 speed_max,
                   f32 rise_min, f32 rise_max, u8 e, f32 x5, f32 x6, s32 life, s32 g) {
    struct DamageRecord *record = moby_damage_record(moby);

    if (record != 0 && record->life_state == 2) {
        return;
    }
    crate_debris_spawn(moby, piece_mask, base_velocity, speed_min, speed_max, rise_min, rise_max, e, x5, x6, life, g, c, d, x0, 1.0f, 0, 3);
}
/* localdecomp:end func_L01_00452310 */

LINKER_REMNANT("asm/levels", func_L01_00452448);

/* localdecomp:start func_L01_00452460 */

extern struct Moby *moby_spawn(s32, s32);
extern void moby_update_bounds(struct MobySpawnAtRecord *);

/* Spawns a moby of a class at another moby's position and angles, scaled by that moby's size
   relative to its class, with type in byte +0x30. Returns it, or 0. */
struct MobySpawnAtRecord *moby_spawn_at_moby(struct Moby *source, s32 class_id, s32 type) {
    struct Moby *m;
    long t;

    m = moby_spawn(class_id, 128);
    if (m != 0) {
        m->draw_dist = 255;
        m->in_view = 1;
        m->scale *= source->scale / source->pclass->scale;
        m->position = source->position;
        m->rotation = source->rotation;
        t = source->light;
        m->update_dist = type;
        m->mode_flags = 0;
        m->light = t;
        moby_update_bounds(m);
        return m;
    }
    return 0;
}
/* localdecomp:end func_L01_00452460 */

/* localdecomp:start func_L01_00452508 */
extern MessageSlot message_slots[];

/* Ticks the first message slot: counts its idle frames (up to 10) while it is free, and frees it
   when its time runs out. */
void message_slot_tick(void) {
    MessageSlot *slot = message_slots;
    if (slot->owner == 0) {
        slot->counter += 1;
        if (slot->counter > 10) {
            slot->counter = 10;
        }
    } else {
        slot->counter = 0;
    }
    if (slot->frames != 0) {
        slot->frames -= 1;
        if (slot->frames == 0) {
            slot->owner = 0;
        }
    }
}
/* localdecomp:end func_L01_00452508 */

/* localdecomp:start func_L01_00452560 */


extern s32 text_get(s32);
extern void hud_message_show(s32, s32);

/* Shows a text for a number of frames in a message slot. Returns 2 when the same owner, text and
   keys already hold it (its time restarts), 1 when the slot was free and 0 when it is busy. */
s32 message_slot_show(s32 slot_index, s32 owner, s32 text, s32 frames, s32 t0, s32 key1, s32 key2) {
    MessageSlot *slot = &message_slots[slot_index];

    if (slot->owner == owner && slot->unk_14 == key1 && slot->unk_18 == key2 && slot->text == text) {
        if (text != 0) {
            hud_message_show(text_get(text), frames);
        }
        slot->frames = frames;
        slot->text = text;
        slot->unk_14 = key1;
        slot->unk_18 = key2;
        return 2;
    }
    if (slot->owner == 0) {
        if (text != 0) {
            hud_message_show(text_get(text), frames);
        }
        slot->frames = frames;
        slot->owner = owner;
        slot->text = text;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00452560 */

/* localdecomp:start func_L01_00452658 */
extern void hud_message_hide(void);

/* Frees the message slot and hides its text if this owner holds it. Returns 1 if it did. */
s32 message_slot_release(s32 slot_index, s32 owner) {
    MessageSlot *slot = &message_slots[slot_index];
    if (slot->owner == owner) {
        slot->frames = 0;
        slot->owner = 0;
        hud_message_hide();
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00452658 */

/* localdecomp:start func_L01_004526A0 */
extern u8 story_flags[];
extern s32 titanium_bolts_found(void);

/* Adds n to the spent count if that stays within the number found, and returns 1; otherwise
   returns 0. Probably spends titanium bolts. */
s32 titanium_bolts_spend(s32 amount) {
    s32 found = titanium_bolts_found();
    s32 spent = story_flags[69] + amount;
    if (found < spent) {
        return 0;
    }
    story_flags[69] = spent;
    return 1;
}
/* localdecomp:end func_L01_004526A0 */

/* localdecomp:start func_L01_004526E8 */
extern u8 titanium_bolts_spent_count __attribute__((section(".data")));

/* from rac2-decomp's func_002B0D60, renamed */
s32 titanium_bolts_spent(void) { return titanium_bolts_spent_count; }
/* localdecomp:end func_L01_004526E8 */

/* localdecomp:start func_L01_004526F8 */
extern s32 titanium_bolts_spent(void);

/* Returns the number found less the number spent, kept within 0 to 40: probably the titanium
   bolts in hand. */
s32 titanium_bolts_left(void) {
    s32 left = titanium_bolts_found();
    left -= titanium_bolts_spent();
    if (left < 0) {
        left = 0;
    }
    if (left > 40) {
        left = 40;
    }
    return left;
}
/* localdecomp:end func_L01_004526F8 */

/* localdecomp:start func_L01_00452740 */
extern s32 titanium_bolts_found_in_level(s32);

/* Returns the total of set flags over the 37 rows of eight, at most 40: probably the titanium
   bolts found. */
s32 titanium_bolts_found(void) {
    s32 i;
    s32 total = 0;
    for (i = 0; i < 37; i++) {
        total += titanium_bolts_found_in_level(i);
    }
    if (total < 0) {
        total = 0;
    }
    if (total > 40) {
        total = 40;
    }
    return total;
}
/* localdecomp:end func_L01_00452740 */

/* localdecomp:start func_L01_004527A0 */
extern u8 D_001BBB18[][8];
/* Returns how many of the eight flag bytes in row a0 (probably a level's titanium bolts) are
   set. */
s32 titanium_bolts_found_in_level(s32 level) {
    u8 *flag = D_001BBB18[level];
    s32 count = 0;
    s32 i;
    for (i = 7; i >= 0; i--) {
        if (*flag++) count++;
    }
    if (count < 0) count = 0;
    if (count > 40) count = 40;
    return count;
}
/* localdecomp:end func_L01_004527A0 */

/* localdecomp:start func_L01_004527F0 */
extern s32 titanium_bolts_per_level[];

/* Returns entry a0 of a 36-entry table, probably the number of titanium bolts in that level; 0
   past the end. */
s32 titanium_bolts_in_level(u32 level) {
    if (level < 36) {
        return titanium_bolts_per_level[level];
    }
    return 0;
}
/* localdecomp:end func_L01_004527F0 */

/* localdecomp:start func_L01_00452818 */
extern u8 skill_point_flags[] __attribute__((section(".sdata")));

/* from rac2-decomp's func_002B0E90, renamed */
int skill_points_earned(void)
{
    int count = 0;
    int i;
    for (i = 0; i < 32; i++) {
        if (skill_point_flags[i] != 0) {
            count++;
        }
    }
    if (count < 0) {
        count = 0;
    }
    if (count > 30) {
        count = 30;
    }
    return count;
}
/* localdecomp:end func_L01_00452818 */

/* localdecomp:start func_L01_00452860 */
extern MobyBreakApartParticleTypeTextures particle_type_textures;
extern s32 zero_vector[2];
extern struct TargetInfo *moby_target_info(void *);
extern s32 timer_tick(void *);
extern f32 rand_range(f32, f32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern void damage_queue(void *, void *);
extern s32 moby_shadow_shapes_build_to(void *, s32);
extern s32 rand_below(s32);
extern void rand_direction(void *, f32, f32);
extern s32 rand_int(s32, s32);
extern struct Particle *particle_spawn_smoke_puff(void *, void *, u32, u32, s32, s32, s32, s32);
extern s32 moby_random_volume_points(void *, s32, void *, s32, f32);
extern void gravity_up(void *, void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern void vec_scale(void *, void *, f32);

/* Runs one frame of the infection on a moby while byte +0x2F of its damage record is set: counts
   its timer down until cured, damages the moby, drains its health after a delay and spawns smoke
   puffs over its body. Returns 0 when there is nothing to work on, else 1. */
s32 enemy_infection_update(struct Moby *moby, struct DamageRecord *damage_record, u8 *target_override) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 arr[10];
    struct TargetInfo *target;
    struct EnemyInfectionSpheres *spheres;
    struct Particle *puff;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    f32 f;

    if (damage_record == 0) {
        return 0;
    }
    if (moby == 0) {
        return 0;
    }
    target = moby_target_info(moby);
    if (target == 0 && target_override == 0) {
        return 0;
    }
    if (target_override != 0) {
        target = target_override;
    }
    if (damage_record->infected == 0) {
        return 1;
    }
    target->infected_frames = target->infected_frames + 1;
    if (timer_tick(&damage_record->infection_timer) != 0) {
        target->infected_frames = 0;
        damage_record->infection_ended = 1;
        damage_record->infected = 0;
    }
    if (target->target != 0 && target->target->oclass != 0 && target->hunt_frames == 0) {
        target->hunt_frames = 1;
    }
    if (target->hunt_frames > 0 || (target->target != 0 && target->target->oclass == 0)) {
        target->hunt_frames = target->hunt_frames + 1;
    }
    if (0.0f < damage_record->health) {
        if (target->target != 0 && target->target->oclass == 0) {
            f = (f32)target->hunt_frames;
            if ((rand_range(90.0f, 150.0f) * 5.0f + 2.0f) / 6.0f < f) {
                damage_info_fill_unpushed(&a, moby, 0x10000, 1500.0f);
                damage_queue(moby, &a);
            }
        }
        if (damage_record->health <= 1.0f) {
            damage_info_fill_unpushed(&a, moby, 0x10000, 1500.0f);
            damage_queue(moby, &a);
        }
        if (target->infected_frames >= 0xFB) {
            damage_record->health = damage_record->health - (f32)damage_record->max_health * 0.002f;
        }
    } else {
        damage_info_fill_unpushed(&a, moby, 0x10000, 1500.0f);
        damage_queue(moby, &a);
    }
    n = moby_shadow_shapes_build_to(moby, 0);
    if (n != 0) {
        spheres = (struct EnemyInfectionSpheres *)0x70000000;
        for (i = 0; i < n; i++, spheres++) {
            if (rand_below(2) == 0) {
                continue;
            }
            if (spheres->unk_10.w == 0.0f) {
                a = *(vu0_v4 *)spheres;
                a.w = 1.0f;
                rand_direction(&b, 0.0f, spheres->unk_0C);
                vec_add_ab(&a, &a, &b);
                puff = particle_spawn_smoke_puff(&a, zero_vector, 0x3005A182, 0x5A182, (rand_int(10, 0x12) * 5 + 2) / 6, 0x4B, 0x78, 1);
                if (puff != 0) {
                    puff->blend = 0x44;
                    k = rand_below(4);
                    if (k == 0) {
                        puff->texture = *particle_type_textures.ptr[0x5C / 4];
                    } else if (k == 1) {
                        puff->texture = *particle_type_textures.ptr[0x1A4 / 4];
                    } else {
                        puff->texture = *particle_type_textures.ptr[0x88 / 4];
                    }
                }
            } else {
                a = *(vu0_v4 *)spheres;
                b = spheres->unk_10;
                a.w = 1.0f;
                b.w = 1.0f;
                vec3_lerp(&c, &a, &b, rand_range(0.0f, 1.0f));
                c.x = c.x + rand_range(-spheres->unk_0C * 0.4f, spheres->unk_0C * 0.4f);
                c.y = c.y + rand_range(-spheres->unk_0C * 0.4f, spheres->unk_0C * 0.4f);
                c.z = c.z + rand_range(-spheres->unk_0C * 0.4f, spheres->unk_0C * 0.4f);
                puff = particle_spawn_smoke_puff(&c, zero_vector, 0x3005A182, 0x5A182, (rand_int(10, 0x12) * 5 + 2) / 6, 0x4B, 0x78, 1);
                if (puff != 0) {
                    puff->blend = 0x44;
                    k = rand_below(4);
                    if (k == 0) {
                        puff->texture = *particle_type_textures.ptr[0x5C / 4];
                    } else if (k == 1) {
                        puff->texture = *particle_type_textures.ptr[0x1A4 / 4];
                    } else {
                        puff->texture = *particle_type_textures.ptr[0x88 / 4];
                    }
                }
            }
        }
        return 1;
    }
    n = moby_random_volume_points(moby, 10, arr, 0xFFFF, 7.0f);
    if (n != 0) {
        for (j = 0; j < n; j++) {
            gravity_up(&moby->position, &a);
            vec_scale(&a, &a, rand_range(-0.05f, 0.05f));
            puff = particle_spawn_smoke_puff(&arr[j], &a, 0x3005A182, 0x5A182, (rand_int(10, 0x19) * 5 + 2) / 6, 0x2D, 0x5A, 1);
            if (puff != 0) {
                puff->blend = 0x44;
                k = rand_below(4);
                if (k == 0) {
                    puff->texture = *particle_type_textures.ptr[0x5C / 4];
                } else if (k == 1) {
                    puff->texture = *particle_type_textures.ptr[0x1A4 / 4];
                } else {
                    puff->texture = *particle_type_textures.ptr[0x88 / 4];
                }
            }
        }
    }
    return 1;
}
/* localdecomp:end func_L01_00452860 */

/* localdecomp:start func_L01_00452E60 */


extern s32 coll_line(GroundProbeVec *, GroundProbeVec *, s32, struct Moby *, s32);
extern u16 collision_hit_material(void);

/*
 * Records of the hit block the material of the ground under the moby, or -1, when byte +0x49 is
 * set. It uses the moby's ground probe if it has one, else casts a short line down.
 */
void enemy_record_ground_material(struct Moby *moby, struct HitReaction *react) {
    GroundProbeVec top;
    GroundProbeVec bottom;
    struct EnemyRecordGroundMaterialGroundProbe *ground_probe;

    react->ground_material = -1;
    if (react->checks_ground == 0) {
        return;
    }
    ground_probe = ((struct EnemyRecordGroundMaterialVars2 *)moby->pvar)->ground_probe;
    if (ground_probe != 0) {
        if (moby->position.z - ground_probe->unk_90 < 0.5f) {
            react->ground_material = ground_probe->ground_material;
        }
        return;
    }
    bottom.q = top.q = *(vu0_q *)&moby->position;
    top.f[2] += 1.0f;
    bottom.f[2] -= 0.5f;
    if (coll_line(&top, &bottom, 31, moby, 0) != 0) {
        react->ground_material = collision_hit_material();
    }
}
/* localdecomp:end func_L01_00452E60 */

/* localdecomp:start func_L01_00452F30 */
/*
 * Returns 1 when the recorded ground material is one of those in the mask of the hit block;
 * enemy_take_hit then kills the moby.
 */
s32 enemy_ground_material_is_lethal(s32 moby, struct HitReaction *react) {
    s32 material;
    if (react->checks_ground != 0 && react->lethal_materials != 0) {
        material = react->ground_material;
        if (material != -1 && ((react->lethal_materials >> material) & 1)) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00452F30 */

/* localdecomp:start func_L01_00452F78 */
extern s32 enemy_take_hit();

/* Calls enemy_take_hit with the hit block that the moby's pvars point to. */
void enemy_take_hit_from_pvars(struct Moby *moby, int special, int flag, int delayed) {
    enemy_take_hit(moby, ((struct EnemyRecordGroundMaterialVars2 *)moby->pvar)->state, special, flag, delayed);
}
/* localdecomp:end func_L01_00452F78 */

/* localdecomp:start func_L01_00452FB0 */
/* Applies a hit to an object: subtracts the damage from its health, grades the hit and starts the
 * hit reaction. rac2's moby_apply_damage_to_object_pal (src/pal/game/002B1A50-cc-g8.c) plus rac3's
 * extras (the 0xA hit type, the 0x1B39/0x19DB/0x1843 special cases, the record 0x37 check,
 * `item_damage_tally_add`, the 0xB4/0xBC/delayed gate). */

extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern u8 hero_position[];
extern s32 frame_counter;
extern s32 frame_counter_00452FB0;
__asm__(".extern D_L01_001DFB40_00452FB0, 16");
extern u8 *moby_array __attribute__((section(".sdata")));
extern void moby_colour_pulse_update(void *, void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern f32 moby_hit_damage(void *, void *);
extern void moby_bangles_break_by_health(void *, void *, void *);
extern void item_damage_tally_add(void *, f32, s32);
extern f32 moby_vec_horizontal_length(void *, void *, s32);
extern void moby_vec_set_horizontal_length(void *, void *, void *, s32, f32);
extern s32 moby_start_hit_reaction(void *, void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void enemy_knockback_update(void *, void *);
extern void moby_hit_flash_start_front(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x2F];
    /* 0x2F */ u8 unk_2F;
} MobyBreakApartOther;


/* Takes a hit from the damage queue for an enemy: counts its health down and starts its reaction.
   Returns whether it was hit. */
s32 enemy_take_hit(struct Moby *object, struct HitReaction *state, s32 special, s32 flag, s32 delayed) {
    f32 vector[4] __attribute__((aligned(16)));
    struct ClassL01_00452fb0Health *health;
 u8 *callback;
 struct MobyHit *hit;
    f32 original, damage;
    s32 result = 0;
    s32 timeout;
    s32 fatal;
    s32 apply;

    if (!(object->mode_flags & 0x20)) return 0;
    health = ((struct EnemyRecordGroundMaterialVars2 *)object->pvar)->health;
    callback = ((struct EnemyRecordGroundMaterialVars2 *)object->pvar)->callback;
    if (!state || !health) return 0;
    moby_colour_pulse_update(object, state);
    enemy_record_ground_material(object, state);
    original = 0.0f;
    hit = damage_queue_get(object, flag ? 1 : 0x10000, 0);
    if (!timer_tick_short(health->unk_06)) hit = 0;
    timer_tick(&state->timer);
    fatal = 0;
    if (hit) {
        original = hit->damage;
        if (hit->unk_28 == 0xA) fatal = 1;
        if (fatal && object->oclass == 0x1B39 && health->damage_0 <= 0.0f) fatal = 0;
        if (state->same_class_scale != 0.0f && (u8 *)hit->attacker && object->oclass == hit->attacker->oclass)
            hit->damage *= state->same_class_scale;
        if (special) hit->damage *= state->special_scale;
    }
    damage = moby_hit_damage(object, hit);
    object->hit = 255;
    if (enemy_ground_material_is_lethal(object, state) || object->position.z < state->minimum_height) {
        damage = health->damage_0;
        hit = 0;
    }
    if (!fatal) health->damage_0 -= damage;
    if ((weapon_table_l01 + item_weapon_rows[0x37])->level && hit) {
        struct Moby *attacker = hit->attacker;
        if (attacker && (attacker->mode_flags & 0x20) && (u8 *)attacker->pvar) {
            MobyBreakApartOther *other = ((struct EnemyRecordGroundMaterialVars2 *)attacker->pvar)->health;
            if (other && other->unk_2F && health->damage_0 <= health->unk_04 * 0.75f) health->unk_2F = 1;
        }
    }
    if (callback) moby_bangles_break_by_health(object, callback, health);
    if (damage == 0.0f) return 0;
    item_damage_tally_add(object, damage, health->damage_17);
    state->attacker = -1;
    if (hit && (u8 *)hit->attacker) state->attacker = ((u8 *)hit->attacker - moby_array) >> 8;
    if (damage * (weapon_table_l01 + item_weapon_rows[health->damage_17])->shots_per_second >= health->unk_04 * state->light_hit_share) timeout = 90;
    else timeout = 300;
    if (!state->no_flinch && abs_asm(frame_counter_00452FB0 - state->last_hit_frame) > (timeout * 5 + 2) / 6) {
        if (damage < health->unk_04 * state->light_hit_share) damage = health->unk_04 * state->light_hit_share;
    }
    if (fatal) {
        result = 3;
    } else {
        if (health->damage_0 <= 0.0f) result = 4;
        else if (damage >= health->unk_04 * state->heavy_hit_share) result = 3;
        else if (damage >= health->unk_04 * state->light_hit_share) result = 2;
        else if (damage != 0.0f && !state->no_flinch && hit && (u8 *)hit->attacker && hit->attacker->oclass == 0x47) result = 2;
        else if (original != 0.0f) result = 1;
        if (health->damage_0 <= 0.0f && object->oclass == 0x19DB) result = 5;
        if (hit && (u8 *)hit->attacker && hit->attacker->oclass == 0x1843 && !state->unk_B8) {
            if (health->damage_0 <= 0.0f) result = 4;
            else result = 2;
        }
        if (special && (u32)(result - 1) <= 2) result = 6;
    }
    if (result >= 2 && hit && health->damage_17 == 9) {
        damage = moby_vec_horizontal_length(object, &hit->momentum, 0);
        vec_sub_ab(&hit->momentum, &object->position, hero_position);
        moby_vec_set_horizontal_length(object, &hit->momentum, &hit->momentum, 0, damage);
    }
    if (!result || (state->flags & 3)) return 0;
    if (object->behavior == state->behavior && result < 4) {
        if (state->ignores_repeats) return 0;
        if (state->mode < 2) return 0;
    }
    if (hit && (hit->pushed & 1)) {
        *(vu0_q *)vector = *(vu0_q *)&hit->momentum;
    } else {
        vec_scale(vector, object->matrix, -1.0f);
        vector[2] = 1.0f;
        vector[3] = 5627.925f;
    }
    apply = 1;
    if (state->guard_flags & 1) {
        if ((state->state == 255 || object->state == state->state) &&
            (state->behavior == 255 || object->behavior == state->behavior)) {
            if (result != 4) apply = 0;
        }
    }
    if ((state->timer || delayed) && !(health->damage_0 <= 0.0f)) goto rejected;
    if (apply) {
        if (moby_start_hit_reaction(object, state, vector, result, -1)) {
            state->last_hit_frame = frame_counter;
            if (state->behavior != 255 && state->behavior != 0) {
                moby_set_state(object, state->state, state->behavior);
            } else if (state->state != 255 && state->state != 0) {
                moby_set_state(object, state->state, -1);
            }
            state->mode = 0;
            enemy_knockback_update(object, state);
        }
    } else {
    rejected:
        state->pulse.to[0] = 255;
        moby_hit_flash_start_front(object, state);
    }
    return result;
}
#undef F
#undef I
#undef P
#undef H
#undef UH
#undef U
/* localdecomp:end func_L01_00452FB0 */

LINKER_REMNANT("asm/levels", func_L01_004536E8);
