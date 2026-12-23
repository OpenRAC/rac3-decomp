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
#include "vu0.h"

typedef struct {
    u8 p0[0xE];
    u8 b14;
} BreakApartDamageRecord;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
} MessageSlot;
typedef int s128_44FB80 __attribute__((mode(TI)));
typedef union {
    s128_44FB80 q;
    f32 f[4];
} GroundProbeVec;


/* localdecomp:start func_L01_00452310 */

extern BreakApartDamageRecord *moby_damage_record(void *m);
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                          f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                          s32 h, s32 k);

/* Throws the moby's pieces with crate_debris_spawn, unless byte +0xE of its damage record is 2. */
void moby_break_apart(void *moby, s32 piece_mask, void *base_velocity, s32 c, s32 d, f32 x0, f32 speed_min, f32 speed_max,
                   f32 rise_min, f32 rise_max, u8 e, f32 x5, f32 x6, s32 life, s32 g) {
    BreakApartDamageRecord *record = moby_damage_record(moby);

    if (record != 0 && record->b14 == 2) {
        return;
    }
    func_L01_00451FE0(moby, piece_mask, base_velocity, speed_min, speed_max, rise_min, rise_max, e, x5, x6, life, g, c, d, x0, 1.0f, 0, 3);
}
/* localdecomp:end func_L01_00452310 */

LINKER_REMNANT("asm/levels", func_L01_00452448);

/* localdecomp:start func_L01_00452460 */

extern u8 *moby_spawn(s32, s32);
extern void moby_update_bounds(u8 *);

/* Spawns a moby of a class at another moby's position and angles, scaled by that moby's size
   relative to its class, with type in byte +0x30. Returns it, or 0. */
u8 *moby_spawn_at_moby(u8 *source, s32 class_id, s32 type) {
    u8 *m;
    long t;

    m = moby_spawn(class_id, 128);
    if (m != 0) {
        *(s16 *)(m + 50) = 255;
        m[49] = 1;
        *(f32 *)(m + 44) *= *(f32 *)(source + 44) / *(f32 *)(*(u8 **)(source + 36) + 36);
        *(u128_t *)(m + 16) = *(u128_t *)(source + 16);
        *(u128_t *)(m + 240) = *(u128_t *)(source + 240);
        t = *(long *)(source + 56);
        m[48] = type;
        *(s16 *)(m + 52) = 0;
        *(long *)(m + 56) = t;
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
    if (slot->x0 == 0) {
        slot->xC += 1;
        if (slot->xC > 10) {
            slot->xC = 10;
        }
    } else {
        slot->xC = 0;
    }
    if (slot->x8 != 0) {
        slot->x8 -= 1;
        if (slot->x8 == 0) {
            slot->x0 = 0;
        }
    }
}
/* localdecomp:end func_L01_00452508 */

/* localdecomp:start func_L01_00452560 */

extern MessageSlot message_slots[];

extern s32 text_get(s32);
extern void hud_message_show(s32, s32);

/* Shows a text for a number of frames in a message slot. Returns 2 when the same owner, text and
   keys already hold it (its time restarts), 1 when the slot was free and 0 when it is busy. */
s32 message_slot_show(s32 slot_index, s32 owner, s32 text, s32 frames, s32 t0, s32 key1, s32 key2) {
    MessageSlot *slot = &message_slots[slot_index];

    if (slot->x0 == owner && slot->x14 == key1 && slot->x18 == key2 && slot->x4 == text) {
        if (text != 0) {
            hud_message_show(text_get(text), frames);
        }
        slot->x8 = frames;
        slot->x4 = text;
        slot->x14 = key1;
        slot->x18 = key2;
        return 2;
    }
    if (slot->x0 == 0) {
        if (text != 0) {
            hud_message_show(text_get(text), frames);
        }
        slot->x8 = frames;
        slot->x0 = owner;
        slot->x4 = text;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00452560 */

/* localdecomp:start func_L01_00452658 */
extern MessageSlot message_slots[];
extern void hud_message_hide(void);

/* Frees the message slot and hides its text if this owner holds it. Returns 1 if it did. */
s32 message_slot_release(s32 slot_index, s32 owner) {
    MessageSlot *slot = &message_slots[slot_index];
    if (slot->x0 == owner) {
        slot->x8 = 0;
        slot->x0 = 0;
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
extern s32 titanium_bolts_found(void);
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
typedef union { u8 b[0x1B0]; u8 *ptr[0x6C]; } ParticleTypeTextures;
extern ParticleTypeTextures particle_type_textures;
extern s32 zero_vector[2];
extern u8 *moby_target_info(void *);
extern s32 timer_tick(void *);
extern f32 rand_range(f32, f32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern void damage_queue(void *, void *);
extern s32 func_003C2B88(void *, s32);
extern s32 rand_below(s32);
extern void rand_direction(void *, f32, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_smoke_puff(void *, void *, u32, u32, s32, s32, s32, s32);
extern s32 moby_random_volume_points(void *, s32, void *, s32, f32);
extern void gravity_up(void *, void *);
extern void vec3_lerp(void *, void *, void *, f32);
extern void vec_scale(void *, void *, f32);

/* Runs one frame of the infection on a moby while byte +0x2F of its damage record is set: counts
   its timer down until cured, damages the moby, drains its health after a delay and spawns smoke
   puffs over its body. Returns 0 when there is nothing to work on, else 1. */
s32 enemy_infection_update(u8 *moby, u8 *damage_record, u8 *target_override) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 arr[10];
    u8 *target;
    u8 *spheres;
    u8 *puff;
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
    if (damage_record[0x2F] == 0) {
        return 1;
    }
    *(u16 *)(target + 0x1E) = *(u16 *)(target + 0x1E) + 1;
    if (timer_tick(damage_record + 0x38) != 0) {
        *(u16 *)(target + 0x1E) = 0;
        damage_record[0x35] = 1;
        damage_record[0x2F] = 0;
    }
    if (*(u8 **)(target + 0x10) != 0 && *(s16 *)(*(u8 **)(target + 0x10) + 0xAA) != 0 && *(s16 *)(target + 0x16) == 0) {
        *(s16 *)(target + 0x16) = 1;
    }
    if (*(s16 *)(target + 0x16) > 0 || (*(u8 **)(target + 0x10) != 0 && *(s16 *)(*(u8 **)(target + 0x10) + 0xAA) == 0)) {
        *(u16 *)(target + 0x16) = *(u16 *)(target + 0x16) + 1;
    }
    if (0.0f < *(f32 *)damage_record) {
        if (*(u8 **)(target + 0x10) != 0 && *(s16 *)(*(u8 **)(target + 0x10) + 0xAA) == 0) {
            f = (f32)*(s16 *)(target + 0x16);
            if ((rand_range(90.0f, 150.0f) * 5.0f + 2.0f) / 6.0f < f) {
                damage_info_fill_unpushed(&a, moby, 0x10000, 1500.0f);
                damage_queue(moby, &a);
            }
        }
        if (*(f32 *)damage_record <= 1.0f) {
            damage_info_fill_unpushed(&a, moby, 0x10000, 1500.0f);
            damage_queue(moby, &a);
        }
        if (*(s16 *)(target + 0x1E) >= 0xFB) {
            *(f32 *)damage_record = *(f32 *)damage_record - (f32)*(s16 *)(damage_record + 4) * 0.002f;
        }
    } else {
        damage_info_fill_unpushed(&a, moby, 0x10000, 1500.0f);
        damage_queue(moby, &a);
    }
    n = func_003C2B88(moby, 0);
    if (n != 0) {
        spheres = (u8 *)0x70000000;
        for (i = 0; i < n; i++, spheres += 0x20) {
            if (rand_below(2) == 0) {
                continue;
            }
            if (*(f32 *)(spheres + 0x1C) == 0.0f) {
                a = *(vu0_v4 *)spheres;
                a.w = 1.0f;
                rand_direction(&b, 0.0f, *(f32 *)(spheres + 0xC));
                vec_add_ab(&a, &a, &b);
                puff = particle_spawn_smoke_puff(&a, zero_vector, 0x3005A182, 0x5A182, (rand_int(10, 0x12) * 5 + 2) / 6, 0x4B, 0x78, 1);
                if (puff != 0) {
                    puff[3] = 0x44;
                    k = rand_below(4);
                    if (k == 0) {
                        puff[2] = *particle_type_textures.ptr[0x5C / 4];
                    } else if (k == 1) {
                        puff[2] = *particle_type_textures.ptr[0x1A4 / 4];
                    } else {
                        puff[2] = *particle_type_textures.ptr[0x88 / 4];
                    }
                }
            } else {
                a = *(vu0_v4 *)spheres;
                b = *(vu0_v4 *)(spheres + 0x10);
                a.w = 1.0f;
                b.w = 1.0f;
                vec3_lerp(&c, &a, &b, rand_range(0.0f, 1.0f));
                c.x = c.x + rand_range(-*(f32 *)(spheres + 0xC) * 0.4f, *(f32 *)(spheres + 0xC) * 0.4f);
                c.y = c.y + rand_range(-*(f32 *)(spheres + 0xC) * 0.4f, *(f32 *)(spheres + 0xC) * 0.4f);
                c.z = c.z + rand_range(-*(f32 *)(spheres + 0xC) * 0.4f, *(f32 *)(spheres + 0xC) * 0.4f);
                puff = particle_spawn_smoke_puff(&c, zero_vector, 0x3005A182, 0x5A182, (rand_int(10, 0x12) * 5 + 2) / 6, 0x4B, 0x78, 1);
                if (puff != 0) {
                    puff[3] = 0x44;
                    k = rand_below(4);
                    if (k == 0) {
                        puff[2] = *particle_type_textures.ptr[0x5C / 4];
                    } else if (k == 1) {
                        puff[2] = *particle_type_textures.ptr[0x1A4 / 4];
                    } else {
                        puff[2] = *particle_type_textures.ptr[0x88 / 4];
                    }
                }
            }
        }
        return 1;
    }
    n = moby_random_volume_points(moby, 10, arr, 0xFFFF, 7.0f);
    if (n != 0) {
        for (j = 0; j < n; j++) {
            gravity_up(moby + 0x10, &a);
            vec_scale(&a, &a, rand_range(-0.05f, 0.05f));
            puff = particle_spawn_smoke_puff(&arr[j], &a, 0x3005A182, 0x5A182, (rand_int(10, 0x19) * 5 + 2) / 6, 0x2D, 0x5A, 1);
            if (puff != 0) {
                puff[3] = 0x44;
                k = rand_below(4);
                if (k == 0) {
                    puff[2] = *particle_type_textures.ptr[0x5C / 4];
                } else if (k == 1) {
                    puff[2] = *particle_type_textures.ptr[0x1A4 / 4];
                } else {
                    puff[2] = *particle_type_textures.ptr[0x88 / 4];
                }
            }
        }
    }
    return 1;
}
/* localdecomp:end func_L01_00452860 */

/* localdecomp:start func_L01_00452E60 */


extern s32 coll_line(GroundProbeVec *, GroundProbeVec *, s32, u8 *, s32);
extern u16 collision_hit_material(void);

/* Records at +0x3A of the hit block the material of the ground under the moby, or -1, when byte
   +0x49 is set. It uses the moby's ground probe if it has one, else casts a short line down. */
void enemy_record_ground_material(u8 *moby, u8 *react) {
    GroundProbeVec top;
    GroundProbeVec bottom;
    u8 *ground_probe;

    *(s16 *)(react + 58) = -1;
    if (react[73] == 0) {
        return;
    }
    ground_probe = *(u8 **)(*(u8 **)(moby + 104) + 28);
    if (ground_probe != 0) {
        if (*(f32 *)(moby + 24) - *(f32 *)(ground_probe + 144) < 0.5f) {
            *(s16 *)(react + 58) = *(u16 *)(ground_probe + 216);
        }
        return;
    }
    bottom.q = top.q = *(s128_44FB80 *)(moby + 16);
    top.f[2] += 1.0f;
    bottom.f[2] -= 0.5f;
    if (coll_line(&top, &bottom, 31, moby, 0) != 0) {
        *(s16 *)(react + 58) = collision_hit_material();
    }
}
/* localdecomp:end func_L01_00452E60 */

/* localdecomp:start func_L01_00452F30 */
/* Returns 1 when the recorded ground material is one of those in the mask at +0x4A of the hit
   block; enemy_take_hit then kills the moby. */
s32 enemy_ground_material_is_lethal(s32 moby, u8 *react) {
    s32 material;
    if (react[0x49] != 0 && *(u16 *)(react + 0x4A) != 0) {
        material = *(s16 *)(react + 0x3A);
        if (material != -1 && ((*(u16 *)(react + 0x4A) >> material) & 1)) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00452F30 */

/* localdecomp:start func_L01_00452F78 */
extern s32 func_L01_00452FB0();

/* Calls enemy_take_hit with the hit block that the moby's pvars point to at +0x10. */
void enemy_take_hit_from_pvars(char *moby, int special, int flag, int delayed) {
    func_L01_00452FB0(moby, *(int *)(*(char **)(moby + 104) + 16), special, flag, delayed);
}
/* localdecomp:end func_L01_00452F78 */

/* localdecomp:start func_L01_00452FB0 */
/* Applies a hit to an object: subtracts the damage from its health, grades the hit and starts the
 * hit reaction. rac2's moby_apply_damage_to_object_pal (src/pal/game/002B1A50-cc-g8.c) plus rac3's
 * extras (the 0xA hit type, the 0x1B39/0x19DB/0x1843 special cases, the record 0x37 check,
 * `item_damage_tally_add`, the 0xB4/0xBC/delayed gate). */
typedef struct { u8 pad0; u8 active; u8 pad2[0x4E]; f32 scale; u8 pad54[0x9C]; } HitWeaponEntry;

extern u8 item_weapon_rows[];
extern HitWeaponEntry weapon_table_l01[];
extern u8 hero_position[];
extern s32 frame_counter;
extern s32 frame_counter_00452FB0;
__asm__(".extern D_L01_001DFB40_00452FB0, 16");
extern u8 *moby_array __attribute__((section(".sdata")));
extern void moby_colour_pulse_update(void *, void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern s32 timer_tick(void *);
extern f32 moby_hit_damage(void *, void *);
extern void moby_bangles_break_by_health(void *, void *, void *);
extern void item_damage_tally_add(void *, f32, s32);
extern f32 moby_vec_horizontal_length(void *, void *, s32);
extern void moby_vec_set_horizontal_length(void *, void *, void *, s32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 moby_start_hit_reaction(void *, void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void enemy_knockback_update(void *, void *);
extern void moby_hit_flash_start_front(void *, void *);

#define F(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define I(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define P(p, o) (*(u8 **)((u8 *)(p) + (o)))
#define H(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define UH(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define U(p, o) (*(u8 *)((u8 *)(p) + (o)))

s32 func_L01_00452FB0(u8 *object, u8 *state, s32 special, s32 flag, s32 delayed) {
    f32 vector[4] __attribute__((aligned(16)));
    u8 *health, *callback, *hit;
    f32 original, damage;
    s32 result = 0;
    s32 timeout;
    s32 fatal;
    s32 apply;

    if (!(UH(object, 0x34) & 0x20)) return 0;
    health = P(P(object, 0x68), 0);
    callback = P(P(object, 0x68), 0x20);
    if (!state || !health) return 0;
    moby_colour_pulse_update(object, state);
    enemy_record_ground_material(object, state);
    original = 0.0f;
    hit = damage_queue_get(object, flag ? 1 : 0x10000, 0);
    if (!timer_tick_short(health + 6)) hit = 0;
    timer_tick(state + 0xBC);
    fatal = 0;
    if (hit) {
        original = F(hit, 0x2C);
        if (U(hit, 0x28) == 0xA) fatal = 1;
        if (fatal && H(object, 0xAA) == 0x1B39 && F(health, 0) <= 0.0f) fatal = 0;
        if (F(state, 0xA8) != 0.0f && P(hit, 0x20) && H(object, 0xAA) == H(P(hit, 0x20), 0xAA))
            F(hit, 0x2C) *= F(state, 0xA8);
        if (special) F(hit, 0x2C) *= F(state, 0xAC);
    }
    damage = moby_hit_damage(object, hit);
    U(object, 0xA8) = 255;
    if (enemy_ground_material_is_lethal((s32)object, state) || F(object, 0x18) < F(state, 0x40)) {
        damage = F(health, 0);
        hit = 0;
    }
    if (!fatal) F(health, 0) -= damage;
    if ((weapon_table_l01 + item_weapon_rows[0x37])->active && hit) {
        u8 *attacker = P(hit, 0x20);
        if (attacker && (UH(attacker, 0x34) & 0x20) && P(attacker, 0x68)) {
            u8 *other = P(P(attacker, 0x68), 0);
            if (other && U(other, 0x2F) && F(health, 0) <= H(health, 4) * 0.75f) U(health, 0x2F) = 1;
        }
    }
    if (callback) moby_bangles_break_by_health(object, callback, health);
    if (damage == 0.0f) return 0;
    item_damage_tally_add(object, damage, U(health, 0x17));
    H(state, 0x70) = -1;
    if (hit && P(hit, 0x20)) H(state, 0x70) = (P(hit, 0x20) - moby_array) >> 8;
    if (damage * (weapon_table_l01 + item_weapon_rows[U(health, 0x17)])->scale >= H(health, 4) * F(state, 0x58)) timeout = 90;
    else timeout = 300;
    if (!U(state, 0x77) && abs_asm(frame_counter_00452FB0 - I(state, 0x44)) > (timeout * 5 + 2) / 6) {
        if (damage < H(health, 4) * F(state, 0x58)) damage = H(health, 4) * F(state, 0x58);
    }
    if (fatal) {
        result = 3;
    } else {
        if (F(health, 0) <= 0.0f) result = 4;
        else if (damage >= H(health, 4) * F(state, 0x5C)) result = 3;
        else if (damage >= H(health, 4) * F(state, 0x58)) result = 2;
        else if (damage != 0.0f && !U(state, 0x77) && hit && P(hit, 0x20) && H(P(hit, 0x20), 0xAA) == 0x47) result = 2;
        else if (original != 0.0f) result = 1;
        if (F(health, 0) <= 0.0f && H(object, 0xAA) == 0x19DB) result = 5;
        if (hit && P(hit, 0x20) && H(P(hit, 0x20), 0xAA) == 0x1843 && !I(state, 0xB8)) {
            if (F(health, 0) <= 0.0f) result = 4;
            else result = 2;
        }
        if (special && (u32)(result - 1) <= 2) result = 6;
    }
    if (result >= 2 && hit && U(health, 0x17) == 9) {
        damage = moby_vec_horizontal_length(object, hit + 0x10, 0);
        vec_sub_ab(hit + 0x10, object + 0x10, hero_position);
        moby_vec_set_horizontal_length(object, hit + 0x10, hit + 0x10, 0, damage);
    }
    if (!result || (UH(state, 0x38) & 3)) return 0;
    if (U(object, 0x95) == U(state, 0x48) && result < 4) {
        if (U(state, 0x75)) return 0;
        if (U(state, 0x1A) < 2) return 0;
    }
    if (hit && (I(hit, 0x30) & 1)) {
        *(vu0_q *)vector = *(vu0_q *)(hit + 0x10);
    } else {
        vec_scale(vector, object + 0xC0, -1.0f);
        vector[2] = 1.0f;
        vector[3] = 5627.925f;
    }
    apply = 1;
    if (I(state, 0xB4) & 1) {
        if ((U(state, 0x10) == 255 || U(object, 0x20) == U(state, 0x10)) &&
            (U(state, 0x48) == 255 || U(object, 0x95) == U(state, 0x48))) {
            if (result != 4) apply = 0;
        }
    }
    if ((I(state, 0xBC) || delayed) && !(F(health, 0) <= 0.0f)) goto rejected;
    if (apply) {
        if (moby_start_hit_reaction(object, state, vector, result, -1)) {
            I(state, 0x44) = frame_counter;
            if (U(state, 0x48) != 255 && U(state, 0x48) != 0) {
                moby_set_state(object, U(state, 0x10), U(state, 0x48));
            } else if (U(state, 0x10) != 255 && U(state, 0x10) != 0) {
                moby_set_state(object, U(state, 0x10), -1);
            }
            U(state, 0x1A) = 0;
            enemy_knockback_update(object, state);
        }
    } else {
    rejected:
        U(state, 7) = 255;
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
