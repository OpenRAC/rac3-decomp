#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_0021b460.h"
#include "names/variants/levels/02_florana/gameplay/swamp_monster_spit_update.h"
#include "pvars/florana.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/sound.h"
#include "structs/globals_weapons.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L02_0039C730 */
#include "vu0.h"
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 *D_L02_0021E27C[];
extern u8 *collision_hit_moby[];


/* Update of the Swamp Monster's spit: flies with a two-color ember trail, damages what it
   strikes (or a Holo Shield in the way) and then bursts into a shower of particles before
   removing itself. It also bursts after 240 frames. */
void swamp_monster_spit_update(struct Moby *moby) {
    extern void moby_set_state(void *, s32, s32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void ball_damage_pushed(void *, void *, f32, s32, f32, f32, s32, s32, s32);
    extern void moby_list_coll_on(void);
    extern void moby_list_coll_off(void);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    extern void ball_damage(void *, s32, void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern void moby_remove(void *);
    extern void vec_jitter(void *, f32);
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern s32 colour_lerp(s32, s32, f32);
    extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
    struct SwampMonsterSpitVars *pvars = moby->pvar;
    vu0_v4 next_pos;
    SwampMonsterSpitUpdateView hit;
    vu0_v4 dir;
    SwampMonsterSpitUpdateView info;
    u8 *particle;
    struct Moby *hit_moby;
    s32 i, j;
    f32 angle, spread, lift;
    s32 m1, m2;

    pvars->counter += 1;
    if (pvars->counter > 0xF0) {
        ball_damage_pushed(moby, &moby->position, 0.6f, 0x10001, pvars->damage, 0.0f, 0, 1, 0);
        moby_set_state(moby, 1, -1);
    }
    switch (moby->state) {
    case 0:
        particle = particle_spawn_ember(&moby->position, zero_vector, 5, 0x4F, 0xFF90, (s32)rand_angle(), 472500.0f, -1000.0f, 0.95f, 0.0f, 0.0f);
        if (particle != 0) {
            particle[2] = *D_L02_0021E27C[0];
        }
        particle = particle_spawn_ember(&moby->position, zero_vector, 5, 0x4F, 0x10A182, (s32)rand_angle(), 168000.0f, -1000.0f, 0.95f, 0.0f, 0.0f);
        if (particle != 0) {
            particle[2] = *D_L02_0021E27C[0];
        }
        vec_add_ba(&next_pos, &moby->position, pvars);
        damage_info_fill(&hit, moby, 1, pvars->damage, pvars);
        ((SwampMonsterSpitUpdateHit *)&hit)->oclass = moby->oclass;
        moby_list_coll_on();
        i = coll_line(&moby->position, &next_pos, 0, moby, &hit);
        if (i != 0) {
            hit_moby = collision_hit_moby[0];
            if (hit_moby != 0 && hit_moby->oclass == 0x186D && hit_moby->state != 2 && hit_moby->state != 5) {
                hit_moby->state = 4;
            }
        }
        moby_list_coll_off();
        if (i != 0) {
            if (collision_hit_moby[0] != 0) {
                if (collision_hit_moby[0] == pvars->unk_10) {
                    goto fail;
                }
                dir = pvars->push;
                vec_scale(&dir, &dir, 1.5f);
                dir.z = 1.0f;
                dir.w = 5627.925f;
                damage_info_fill(&info, moby, 0x10001, pvars->damage, &dir);
                *((u8 *)&info + 0x19) = 1;
                ((SwampMonsterSpitUpdateInfo *)&info)->oclass = moby->oclass;
                *((u8 *)&info.b.z) = 0;
                ball_damage(&moby->position, 0, pvars->unk_10, &info, 0.6f);
                moby_set_state(moby, 1, -1);
                return;
            } else {
                dir = pvars->push;
                vec_scale(&dir, &dir, 3.0f);
                dir.z = 1.0f;
                dir.w = 5627.925f;
                damage_info_fill(&info, moby, 0x10001, pvars->damage, &dir);
                *((u8 *)&info + 0x19) = 1;
                ((SwampMonsterSpitUpdateInfo *)&info)->oclass = moby->oclass;
                *((u8 *)&info.b.z) = 0;
                ball_damage(&moby->position, 0, pvars->unk_10, &info, 0.6f);
                moby_set_state(moby, 1, -1);
                return;
            }
        }
    fail:
        moby->position = next_pos;
        vec_scale(&dir, pvars, -0.5f);
        break;
    case 1:
        for (i = 0; i < 45; i++) {
            vu0_v4 *pp = &next_pos;
            next_pos = moby->position;
            vec_jitter(pp, 0.25f);
            next_pos.z += 0.25f;
            angle = rand_angle();
            spread = rand_range(1.0f, 8.0f);
            lift = rand_range(2.0f, 6.0f);
            /* BUG: both limits are the same, so this is always 0.0. */
            vec_scale(&hit.a, pvars, rand_range(0.0f, 0.0f) * 0.020000001f);
            hit.a.x += fast_cos(angle) * (spread * 0.020000001f);
            hit.a.y += fast_sin(angle) * (spread * 0.020000001f);
            hit.a.z += lift * 0.020000001f;
            hit.b = hit.a;
            hit.b.z -= 0.2f;
            for (j = 14; j >= 0; j--) {
                f32 s = rand_range(0.5f, 1.5f);
                hit.a.w = s * 0.125f;
                hit.b.w = s * 0.065f;
                vec_jitter(&next_pos, 0.125f);
                vec_jitter(&hit.b, 0.010000001f);
                m1 = colour_lerp(0x8000EEEE, 0x8000FF90, rand_range(0.0f, 1.0f));
                m2 = colour_lerp(0xFFEE, 0xFFEE, rand_range(0.0f, 1.0f));
                particle_spawn_three_phase(&next_pos, &hit.a, &hit.b, m1, m2, 8, 0x19, (s32)((rand_range(5.0f, 25.0f) * 5.0f + 2.0f) / 6.0f), -1);
            }
        }
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L02_0039C730 */

/* localdecomp:start func_L02_0039CD18 */
typedef struct SwampMonsterSpitVarsLocal {
    vu0_v4 v;
    struct SwampMonsterSpit *owner;
    float damage;
    char pad18[8];
    float unk_20;
    int unk_24;
} SwampMonsterSpitVars;
typedef struct SwampMonsterSpit {
    char pad0[0x10];
    vu0_v4 unk_10;
    unsigned char unk_20;
    char pad21[2];
    unsigned char unk_23;
    char pad24[8];
    float unk_2C;
    unsigned char unk_30;
    unsigned char unk_31;
    short unk_32;
    unsigned short flags;
    char pad36[2];
    long unk_38;
    char pad40[0x28];
    SwampMonsterSpitVars *pvars;
    char pad6C[0x54];
    vu0_v4 unk_C0;
    char padD0[0x20];
    vu0_v4 unk_F0;
} SwampMonsterSpit;
extern SwampMonsterSpit *moby_spawn(int a, int b);
extern void mat3_from_euler_vu0(vu0_v4 *a, vu0_v4 *b);
/* Spawns the Swamp Monster's spit (class 0x18A5) at `position` with the given velocity and
   damage, owned by the monster. Returns the new moby, or 0 if no slot was free. */
SwampMonsterSpit *swamp_monster_spit(SwampMonsterSpit *owner, vu0_v4 *velocity, vu0_v4 *position, float damage) {
    SwampMonsterSpit *shot = moby_spawn(0x18A5, 0x80);
    SwampMonsterSpitVars *pvars;
    vu0_v4 tmp;
    if (shot != 0) {
        shot->unk_30 = 255;
        shot->unk_32 = 255;
        shot->unk_31 = 1;
        shot->unk_20 = 0;
        pvars = shot->pvars;
        shot->unk_38 = owner->unk_38;
        shot->unk_10 = *position;
        pvars->v = *velocity;
        pvars->damage = damage;
        pvars->unk_20 = 0.15f;
        pvars->owner = owner;
        shot->flags |= 0x208;
        shot->unk_F0 = owner->unk_F0;
        mat3_from_euler_vu0(&shot->unk_C0, &shot->unk_F0);
        shot->flags |= 0x100;
        shot->unk_23 = 0x80;
        shot->unk_2C = 1.0f;
        pvars->unk_24 = 0;
        tmp = *position;
    }
    return shot;
}
/* localdecomp:end func_L02_0039CD18 */

/* localdecomp:start func_L02_0039CE20 */
extern struct Hero hero_39CE20;
__asm__(".extern D_001A4BE0_39CE20, 16");
extern void tipping_platform_init();
extern int sound_slot_active_for_moby(void *, int);
extern int moby_play_sound(int, int, void *);
extern int timer_tick_short(void *);
extern void vec_random_direction_length(vu0_v4 *v, float a, float b);
extern float cosine_ease(float a, float b, float c);

/* Update of a tipping platform. Once the hero has stood on it (probably) it shakes, swings down
   to 75 degrees, stays there for 250 frames and swings back more slowly. */
void tipping_platform_update(TippingPlatform *self) {
    SwampMonsterSpitUpdateTippingPlatformVars *pvars = self->pvars;
    vu0_v4 jitter;
    tipping_platform_init(self);
    if (self->state != 0) {
        if (sound_slot_active_for_moby(self, pvars->unk_74) == 0) {
            pvars->unk_74 = moby_play_sound(0, 4, self);
        }
    }
    switch (self->state) {
    case 1:
        if ((TippingPlatform *)hero_39CE20.ground_moby == self && hero_39CE20.ground_frames >= 2) {
            self->state = 2;
            pvars->unk_78 = (pvars->unk_7C * 5 + 2) / 6;
            pvars->unk_70 = 1.0f / pvars->unk_78;
            moby_play_sound(2, 0, self);
        }
        break;
    case 2:
        if (timer_tick_short(&pvars->unk_78)) {
            pvars->unk_6C &= -2;
            self->state = 3;
            pvars->unk_78 = (pvars->unk_7E * 5 + 2) / 6;
            pvars->unk_70 = 1.0f / pvars->unk_78;
            self->unk_10 = pvars->unk_80;
            self->unk_14 = pvars->unk_84;
            self->unk_18 = pvars->unk_88;
            self->unk_1C = pvars->unk_8C;
            pvars->unk_7A = 1;
            moby_play_sound(3, 0, self);
        } else if (pvars->unk_7A != 0) {
            pvars->unk_80 = self->unk_10;
            pvars->unk_84 = self->unk_14;
            pvars->unk_88 = self->unk_18;
            pvars->unk_8C = self->unk_1C;
            vec_random_direction_length(&jitter, 0.0f, 0.1f);
            vec_add_ab(&self->unk_10, &self->unk_10, &jitter);
            pvars->unk_7A = 0;
        } else {
            self->unk_10 = pvars->unk_80;
            self->unk_14 = pvars->unk_84;
            self->unk_18 = pvars->unk_88;
            self->unk_1C = pvars->unk_8C;
            pvars->unk_7A = 1;
        }
        break;
    case 3:
        if (timer_tick_short(&pvars->unk_78)) {
            pvars->unk_78 = 250;
            self->state = 4;
        } else {
            self->unk_F0 = cosine_ease(1.3089969f, 0.0f, pvars->unk_78 * pvars->unk_70);
        }
        break;
    case 4:
        if (timer_tick_short(&pvars->unk_78)) {
            moby_play_sound(3, 0, self);
            pvars->unk_78 = (pvars->unk_7E * 15 + 2) / 6;
            pvars->unk_70 = 1.0f / pvars->unk_78;
            self->state = 5;
        }
        break;
    case 5:
        if (timer_tick_short(&pvars->unk_78)) {
            self->state = 1;
        } else {
            self->unk_F0 = cosine_ease(0.0f, 1.3089969f, pvars->unk_78 * pvars->unk_70);
        }
        break;
    case 6:
        break;
    }
}
/* localdecomp:end func_L02_0039CE20 */

/* localdecomp:start func_L02_0039D160 */
typedef struct {
    u8 pad0[0x6C];
    u32 flags6C;
    u8 pad70[0xA];
    s16 unk_7A;
    u16 unk_7C;
} B_39D160;
typedef struct {
    u8 pad0[0x20];
    u8 unk_20;
    u8 pad21[0x47];
    B_39D160 *pvars;
    u8 pad6C[0x44];
    u8 unk_B0;
} S_39D160;
extern s32 area_deaths[][16];
__asm__(".extern D_001C5290, 16");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");

/* First-frame setup of the tipping platform: moves to state 1 and scales the shake time by the
   hero's deaths in this area (capped at 3). */
void tipping_platform_init(S_39D160 *self) {
    B_39D160 *pvars;
    s32 deaths;
    if (self->unk_20 == 0) {
        pvars = self->pvars;
        pvars->unk_7A = 1;
        pvars->flags6C |= 1;
        self->unk_20 = 1;
        deaths = area_deaths[level_current][self->unk_B0];
        if (deaths >= 4) deaths = 3;
        /* The factor truncates to 1 for every count from 0 to 3, so the shake time does not
           change. */
        pvars->unk_7C = pvars->unk_7C * (s32)(deaths * 0.3f + 1.0f);
    }
}
/* localdecomp:end func_L02_0039D160 */

/* localdecomp:start func_L02_0039D200 */
extern s32 level_current_sda;
__asm__(".extern D_001D545C_sda, 4");
extern u8 progress_flags[][16];
__asm__(".extern D_001BBC40, 16");
extern u8 hero_position[];
extern s16 *moby_groups[];
extern u8 sound_slots_base[];
extern void joint_layer_drive(void *a, void *b, int c, float x, float y);
extern void swinging_structure_init();
extern s32 point_in_shape_group(void *, s32);
extern void func_003C5D60(s32);
extern s32 moby_group_count(s32, s32, s32);
extern float cosine_ease(float, float, float);
extern void sound_stop(s32);
extern s32 point_in_cuboid(void *, s32, s32);

/* Update of a two-pose moving structure: waits for the hero to enter a shape group (or for a
   moby group to be cleared, or a saved progress flag), then over 100 frames swings 90 degrees,
   optionally dropping or rising 10 units. One variant swings back when the hero enters a cuboid. */
void swinging_structure_update(SwingingStructure *self) {
    SwingingStructureVars *pvars = self->pvars;
    float gain, damping, time_left;
    struct SoundSlot *slot;
    s32 sound_slot;
    swinging_structure_init(self);
    switch (self->state) {
    case 1:
        if (pvars->zone == -1) break;
        if (point_in_shape_group(hero_position, pvars->zone) == 0) break;
        if (pvars->unk_A4 != 0 && (progress_flags[level_current_sda][self->unk_B0] & 0x80)) break;
        if (pvars->record_index != -1) func_003C5D60(pvars->record_index);
        self->state = 3;
        pvars->damping = 0;
        pvars->unk_04 = 100;
        gain = 1.0f;
        damping = pvars->damping;
        joint_layer_drive(self, pvars->layer, 0, gain, damping);
        break;
    case 2:
        if (pvars->zone != -1 && point_in_shape_group(hero_position, pvars->zone) != 0) {
            self->state = 4;
            pvars->damping = 0;
            pvars->unk_04 = 100;
            gain = 1.0f;
            damping = pvars->damping;
            joint_layer_drive(self, pvars->layer, 0, gain, damping);
        }
        if (pvars->unk_98 != 0xFF && moby_groups[pvars->unk_98] != 0) {
            if (moby_group_count(pvars->unk_98, -1, 0) == 0) {
                self->state = 4;
                pvars->damping = 0;
                pvars->unk_04 = 100;
                gain = 1.0f;
                damping = pvars->damping;
                joint_layer_drive(self, pvars->layer, 0, gain, damping);
            } else {
                if (progress_flags[level_current_sda][self->unk_B0] & 0x80) {
                    self->state = 4;
                    pvars->damping = 0;
                    pvars->unk_04 = 100;
                    gain = 1.0f;
                    damping = pvars->damping;
                    joint_layer_drive(self, pvars->layer, 0, gain, damping);
                }
                break;
            }
        }
        if (progress_flags[level_current][self->unk_B0] & 0x80) {
            self->state = 4;
            pvars->damping = 0;
            pvars->unk_04 = 100;
            gain = 1.0f;
            damping = pvars->damping;
            joint_layer_drive(self, pvars->layer, 0, gain, damping);
        }
        break;
    case 3:
        if (timer_tick_short(&pvars->unk_04)) {
            self->state = 6;
            break;
        }
        time_left = (float)pvars->unk_04 * pvars->unk_08;
        if (pvars->unk_90 != 0) {
            pvars->damping = cosine_ease(6.2831855f, 0.0f, time_left);
            joint_layer_drive(self, pvars->layer, 0, 1.0f, 0.0f);
            self->unk_F4 = cosine_ease(-1.5707964f, 0.0f, time_left);
            self->unk_18 = cosine_ease(pvars->unk_0C + 10.0f, pvars->unk_0C, time_left);
        } else {
            self->unk_F4 = cosine_ease(1.5707964f, 0.0f, time_left);
        }
        goto tail;
    case 4:
        if (timer_tick_short(&pvars->unk_04)) {
            self->state = 5;
            break;
        }
        time_left = (float)pvars->unk_04 * pvars->unk_08;
        if (pvars->unk_90 != 0) {
            pvars->damping = cosine_ease(0.0f, 6.2831855f, time_left);
            joint_layer_drive(self, pvars->layer, 0, 1.0f, 0.0f);
            self->unk_F4 = cosine_ease(0.0f, -1.5707964f, time_left);
            self->unk_18 = cosine_ease(pvars->unk_0C, pvars->unk_0C + 10.0f, time_left);
        } else {
            self->unk_F4 = cosine_ease(0.0f, 1.5707964f, time_left);
        }
    tail:
        if (sound_slot_active_for_moby(self, pvars->unk_94) == 0) {
            pvars->unk_94 = moby_play_sound(0, 4, self);
        }
        break;
    case 5:
    case 6:
        pvars->damping = 0;
        gain = 1.0f;
        damping = pvars->damping;
        joint_layer_drive(self, pvars->layer, 0, gain, damping);
        sound_slot = pvars->unk_94;
        if (sound_slot != -1) {
            slot = (struct SoundSlot *)&sound_slots_base[sound_slot << 7];
            if (slot->owner == self && slot->state != 0) sound_stop(sound_slot);
        }
        pvars->unk_94 = -1;
        if (self->state == 6) {
            if (point_in_cuboid(hero_position, pvars->cuboid_index, 0) != 0) {
                self->state = 4;
                pvars->damping = 0;
                pvars->unk_04 = 100;
                gain = 1.0f;
                damping = pvars->damping;
                joint_layer_drive(self, pvars->layer, 0, gain, damping);
            }
        }
        break;
    }
}
/* localdecomp:end func_L02_0039D200 */

/* localdecomp:start func_L02_0039D680 */
typedef struct {
    u8 pad0[4];
    s16 unk_04;
    s16 unk_06;
    float unk_08;
    float unk_0C;
    float layer[4];
    u8 pad20[0x54];
    float damping;
    u8 pad78[0x18];
    s32 unk_90;
    u8 pad94[0x10];
    s32 unk_A4;
} B_39D680;
typedef struct {
    u8 pad0[0x18];
    float unk_18;
    u8 pad1C[4];
    u8 state;
    u8 pad21[0x47];
    B_39D680 *pvars;
    u8 pad6C[0x44];
    u8 unk_B0;
    u8 padB1[0x43];
    float unk_F4;
} S_39D680;
__asm__(".extern D_001D545C_sda, 4");
__asm__(".extern D_001BBC40, 16");

/* First-frame setup of the two-pose structure: remembers its height and resets its joint spring.
   One that starts deployed is placed in the swung pose, unless its saved progress flag says it
   already moved back. */
void swinging_structure_init(S_39D680 *self) {
    B_39D680 *pvars;
    float damping;
    u8 state;
    float gain;
    if (self->state == 0) {
        pvars = self->pvars;
        pvars->unk_0C = self->unk_18;
        pvars->damping = 0;
        pvars->unk_08 = 0.01f;
        gain = 1.0f;
        damping = pvars->damping;
        joint_layer_drive(self, pvars->layer, 0, gain, damping);
        pvars->damping = damping;
        joint_layer_drive(self, pvars->layer, 0, gain, damping);
        if (pvars->unk_06 != 0) {
            if (pvars->unk_A4 == 0 || (progress_flags[level_current_sda][self->unk_B0] & 0x80) == 0) {
                if (pvars->unk_90 != 0) {
                    self->unk_F4 = -1.5707964f;
                    self->unk_18 = pvars->unk_0C + 10.0f;
                } else {
                    self->unk_F4 = 1.5707964f;
                }
            }
            state = 2;
        } else state = 1;
        self->state = state;
    }
}
/* localdecomp:end func_L02_0039D680 */

LINKER_REMNANT("asm/levels", func_L02_0039D7C0);

/* localdecomp:start func_L02_0039D7D0 */
typedef struct {
    s32 zone;
    s32 timer;
    f32 unk_08;
    u8 caught_hero;
    u8 padD;
    u8 unk_0E;
    u8 triggered;
    vu0_v4 home;
    s32 sound_slot;
    s32 unk_24;
} LungingHeadTrapVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x47];
    LungingHeadTrapVars *pvars;
    u8 pad6C[0x3E];
    s16 unk_AA;
    u8 padAC[0xC];
    void *unk_B8;
    u8 padBC[4];
    vu0_v4 axis;
    vu0_v4 unk_D0;
    vu0_v4 unk_E0;
    vu0_v4 rot;
} LungingHeadTrap;
typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ s32 owner;
    /* 0x14 */ s32 mode;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
} SwampMonsterSpitUpdateDamageInfo;
typedef struct {
    /* 0x00 */ u8 pad[0x9C];
    /* 0x9C */ s32 unk_9C;
} C_39D7D0;

extern struct Hero hero;
extern f32 lunging_head_trap_hit_radius;
__asm__(".extern D_L02_001DDBF8, 4");
extern LungingHeadTrap *collision_sphere_hits[];
extern u8 camera_transform_florana[];
extern f32 challenge_mode_damage_by_level[];
extern struct ParticleTypeTextures particle_type_textures;

extern void lunging_head_trap_init();
extern s32 challenge_mode_active(void);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern s32 timer_tick(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 lerp(f32, f32, f32);
extern f32 cosine_ease(f32, f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void hero_change_state_florana(s32, s32);
extern f32 vec3_dot(void *, void *);
extern f32 angle_add(f32, f32);
extern s32 ball_damage(void *, f32, s32, void *, s32);
extern s32 hero_play_sound(s32, s32);
extern s32 rumble_start_id(s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_wrap(f32);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void vec_jitter(void *, f32);
extern void particle_spawn_glare(void *, void *, s32, f32);
extern s32 sound_slot_active_for_moby(void *, s32);

/* Update of a trap that waits to be triggered, shoots a head out 4.6 units along its facing,
   damages what is in front of it, holds, and draws back. A hero caught by it is forced into
   another state and carried until it has mostly retracted. */
void lunging_head_trap_update(LungingHeadTrap *self) {
    LungingHeadTrapVars *pvars;
    s32 i;
    s32 j;
    s32 slot;
    s32 hit_count;
    s32 hit_something;
    struct SoundSlot *slot_record;

    lunging_head_trap_init(self);
    pvars = self->pvars;

    if ((LungingHeadTrap *)hero.ground_moby == self && hero.ground_frames >= 2) {
        SwampMonsterSpitUpdateDamageInfo s;
        {
        damage_info_fill_unpushed(&s, self, 0x10001, challenge_mode_active() != 0 ? challenge_mode_damage_by_level[level_current_sda] : 1.0f);
        s.unk_18 = 0;
        s.unk_19 = 1;
        s.unk_1A = self->unk_AA;
        damage_queue(hero.body_moby, &s);
        }
    }
    switch (self->state) {
    case 2:
        if (timer_tick(&pvars->timer)) {
            self->state = 3;
            pvars->timer = 30;
        }
        break;
    case 3:
        if (timer_tick(&pvars->timer)) {
            self->state = 4;
            pvars->caught_hero = 0;
            pvars->timer = 20;
            pvars->unk_08 = 0.05f;
            pvars->sound_slot = moby_play_sound(0, 4, self);
        }
        break;
    case 4:
        if (timer_tick(&pvars->timer)) {
            self->state = 5;
            pvars->timer = 90;
            pvars->unk_08 = 0.011111111f;
        } else {
            vu0_v4 w;
            vu0_v4 v;
            {
            *(vu0_q *)&v = 0;
            v.x = lerp(4.6f, 0.0f, (f32)pvars->timer * pvars->unk_08);
            w = v;
            vec_rotate_by_matrix(&w, &w, &self->axis);
            vec_add_ab(&self->pos, &pvars->home, &w);
            }
            if (pvars->unk_24 != 0 && pvars->caught_hero != 0) {
                hero_change_state_florana(0x31, 1);
                hero.body_moby->ray_coll = -1;
                if (vec3_dot(&self->rot, &hero.rot) > 0.0f) {
                    hero.rot.z = angle_add(self->rot.z, 1.5707964f);
                } else {
                    hero.rot.z = angle_add(self->rot.z, -1.5707964f);
                }
                hero.unk_2888 = 1;
                hero.unk_22D0 = hero.unk_22D8 = 1.3f;
                hero.hero_glow = 0.2f;
            }
        }
        if (pvars->unk_24 != 0) {
            vu0_v4 v;
            vu0_v4 u;
            vu0_v4 d;
            SwampMonsterSpitUpdateDamageInfo s;
            {
            *(vu0_q *)&v = 0;
            v.x = 7.5f;
            v.z = 1.5f;
            vec_rotate_by_matrix(&v, &v, &self->axis);
            hit_something = 0;
            vec_add_ab(&u, &pvars->home, &v);
            if (pvars->caught_hero == 0 && pvars->timer < 2 && pvars->zone != -1) {
                hit_count = ball_damage(&u, lunging_head_trap_hit_radius, 0, self->unk_B8, 0);
                if (hit_count != 0) {
                    *(vu0_q *)&d = 0;
                    d.x = -1.0f;
                    d.y = 1.0f;
                    d.w = 5627.9248f;
                    for (j = 0; j < hit_count; j++) {
                        if (collision_sphere_hits[j]->unk_AA == 0x18BD) continue;
                        if (point_in_shape_group(&collision_sphere_hits[j]->pos, pvars->zone) == 0) continue;
                        if (collision_sphere_hits[j]->unk_AA == 0) pvars->caught_hero = 1;
                        damage_info_fill(&s, self, 0x10001, challenge_mode_active() != 0 ? challenge_mode_damage_by_level[level_current_sda] : 1.0f, &d);
                        s.unk_18 = 0;
                        s.unk_19 = 1;
                        s.unk_1A = self->unk_AA;
                        damage_queue(collision_sphere_hits[j], &s);
                        hit_something = 1;
                    }
                }
            }
            if (hit_something) {
                moby_play_sound(3, 0, self);
                if (pvars->caught_hero != 0) {
                    hero_play_sound(0x14, 0);
                    rumble_start_id(0x12, 0);
                    hero.unk_20E = 0x25;
                }
            }
            }
        }
        if (self->state == 5) {
            vu0_v4 v;
            vu0_v4 u;
            vu0_v4 w;
            vu0_v4 q;
            f32 size;
            u8 *particle;
            s32 count;
            s32 r;
            {
            *(vu0_q *)&v = 0;
            v.x = 3.2f;
            v.z = 1.5f;
            count = 75;
            vec_rotate_by_matrix(&v, &v, &self->axis);
            vec_add_ba(&v, &self->pos, &v);
            if (vec_distance_xy(&self->pos, camera_transform_florana) > 20.0f) count = 25;
            for (i = 0; i < count; i++) {
                size = rand_range(0.25f, 1.5f) * 210000.0f;
                quaternion_from_axis_angle(&q, &self->axis, angle_wrap((f32)i * 0.41887903f + rand_range_signed(0.0f, 0.06981317f)));
                quat_rotate_vec(&w, &self->unk_E0, &q);
                vec_add_ab(&u, &v, &w);
                vec_scale(&w, &w, rand_range(3.0f, 5.0f) * 0.020000001f);
                r = rand_below(3) - 1;
                particle = particle_spawn_flame(&u, &w, (rand_int(40, 70) * 5 + 2) / 6, 0x7F7F7F, r, 0x40, 0, size, size, 0.0f, 0);
                if (particle != 0) {
                    particle[2] = particle_type_textures.id[0];
                    particle[3] = 0x44;
                }
                if (rand_below(3) == 0) {
                    vec_scale(&w, &w, 4.0f);
                    vec_jitter(&w, 0.040000003f);
                    particle_spawn_glare(&u, &w, (rand_int(10, 20) * 5 + 2) / 6, 0.0f);
                }
            }
            if (sound_slot_active_for_moby(self, pvars->sound_slot) != 0) {
                slot = pvars->sound_slot;
                if (slot != -1) {
                    slot_record = (struct SoundSlot *)&sound_slots_base[slot << 7];
                    if (slot_record->owner == self && slot_record->state != 0) sound_stop(slot);
                }
                pvars->sound_slot = -1;
            }
            moby_play_sound(1, 0, self);
            }
        }
        break;
    case 5:
        if (timer_tick(&pvars->timer)) {
            if (pvars->triggered != 0) {
                self->state = 3;
                pvars->timer = 30;
            } else {
                self->state = 1;
            }
            if (sound_slot_active_for_moby(self, pvars->sound_slot) != 0) {
                slot = pvars->sound_slot;
                if (slot != -1) {
                    slot_record = (struct SoundSlot *)&sound_slots_base[slot << 7];
                    if (slot_record->owner == self && slot_record->state != 0) sound_stop(slot);
                }
                pvars->sound_slot = -1;
            }
        } else {
            vu0_v4 w;
            vu0_v4 v;
            if (sound_slot_active_for_moby(self, pvars->sound_slot) == 0) {
                pvars->sound_slot = moby_play_sound(2, 4, self);
            }
            *(vu0_q *)&v = 0;
            v.x = cosine_ease(0.0f, 4.6f, (f32)pvars->timer * pvars->unk_08);
            w = v;
            vec_rotate_by_matrix(&w, &w, &self->axis);
            vec_add_ab(&self->pos, &pvars->home, &w);
        }
        if (pvars->unk_24 != 0 && pvars->caught_hero != 0) {
            if (pvars->timer < 50) {
                if (pvars->timer >= 34) {
                    f32 t;
                    hero_change_state_florana(0x74, 1);
                    hero.body_moby->ray_coll = -1;
                    t = 1.0f / (f32)(pvars->timer - 33);
                    hero.unk_2888 = 1;
                    hero.unk_22D0 = hero.unk_22D8 = 1.3f - t * 0.3f;
                    hero.hero_glow = t * 0.8f + 0.2f;
                } else {
                    hero_change_state_florana(0, 1);
                    hero.body_moby->ray_coll = 0;
                    hero.unk_2888 = 0;
                    pvars->caught_hero = 0;
                }
            } else {
                hero_change_state_florana(0x31, 1);
                hero.body_moby->ray_coll = -1;
                if (vec3_dot(&self->rot, &hero.rot) > 0.0f) {
                    hero.rot.z = angle_add(self->rot.z, 1.5707964f);
                } else {
                    hero.rot.z = angle_add(self->rot.z, -1.5707964f);
                }
                hero.unk_2888 = 1;
                hero.unk_22D0 = hero.unk_22D8 = 1.3f;
                hero.hero_glow = 0.2f;
            }
        }
        break;
    case 1:
        if (pvars->triggered != 0) {
            if (pvars->unk_0E == 0) {
                pvars->timer = 0;
            } else if (pvars->unk_0E == 1) {
                pvars->timer = 30;
            } else {
                pvars->timer = 60;
            }
            self->state = 2;
            pvars->triggered = 0;
        }
        break;
    }
}
/* localdecomp:end func_L02_0039D7D0 */

/* localdecomp:start func_L02_0039E208 */
typedef struct B_39E208 {
    char pad0[4];
    int timer;
    char pad1[6];
    unsigned char kind;
    char pad2[1];
    vu0_v4 v;
} B_39E208;

/* First-frame setup of the trap: saves its home position, sets the start delay (0, 30 or 60
   frames by its kind) and moves to state 1. */
void lunging_head_trap_init(struct Moby *moby) {
    B_39E208 *pvars;
    if (moby->state == 0) {
        pvars = moby->pvar;
        pvars->v = moby->position;
        if (pvars->kind == 0) {
            pvars->timer = 0;
        } else if (pvars->kind == 1) {
            pvars->timer = 30;
        } else {
            pvars->timer = 60;
        }
        moby->update_dist = 255;
        moby->state = 1;
    }
}
/* localdecomp:end func_L02_0039E208 */
