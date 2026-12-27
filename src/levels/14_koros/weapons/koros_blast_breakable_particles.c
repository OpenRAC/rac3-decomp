#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_14.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l14_001df71c.h"
#include "names/levels/single/d_l14_001df758.h"
#include "names/levels/single/d_l14_0021cce0.h"
#include "pvars/koros.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_render.h"
#include "structs/globals_weapons.h"
#include "structs/particle.h"

/* declared by functions of L14_0035C810.c, which this file was cut from */
extern s32 koros_carrier_raise_lift(s32, struct KorosCarrierRaiseLiftVars *);
extern void koros_carrier_show_group(void *, struct KorosCarrierVars *);
extern void koros_carrier_dismiss_group(void *, struct KorosCarrierVars *);
extern void moby_set_state(struct Moby *, s32, s32);
extern u8 *moby_array;

/* localdecomp:start func_L14_0035CBA0 */
__asm__(".extern D_L14_001DF71C, 16");
__asm__(".extern D_L14_001DD6D8, 4");
__asm__(".extern D_L14_001DD6DC, 4");
__asm__(".extern D_L14_001DD6D4, 4");
__asm__(".extern D_L14_001DD6CC, 4");
extern f32 koros_carrier_lift_acceleration;
extern const f32 koros_carrier_lift_raised_height;
extern f32 koros_carrier_lift_max_speed;
extern const f32 koros_carrier_arrive_tolerance;
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 unk_18;
} KorosBlastBreakableParticlesLift;

/* Eases the second moby's height up from its rest height. Returns 1 once it is fully raised. */
s32 koros_carrier_raise_lift(s32 unused, struct KorosCarrierRaiseLiftVars *pvars) {
    KorosBlastBreakableParticlesLift *lift = moby_array + (pvars->moby_index << 8);
    approach_eased(&pvars->pos_x, pvars->vel, koros_carrier_lift_raised_height, koros_carrier_lift_acceleration, koros_carrier_lift_acceleration, koros_carrier_lift_max_speed);
    lift->unk_18 = pvars->unk_24 + pvars->pos_x;
    if (fabs_asm(koros_carrier_lift_raised_height - pvars->pos_x) < koros_carrier_arrive_tolerance) {
        lift->unk_18 = pvars->unk_24 + koros_carrier_lift_raised_height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L14_0035CBA0 */

/* localdecomp:start func_L14_0035CC40 */
extern u16 *moby_groups[];
__asm__(".extern D_L14_001DF71C, 16");
extern s32 moby_group_total;
extern void megabot_show_koros(struct Moby *e);
extern void battledrone_show_koros(struct Moby *e);

/* Walks the moby group named at pvar +4 and shows each member of class 0x1699 or 0x16CA. */
void koros_carrier_show_group(void *unused, struct KorosCarrierVars *pvars) {
    u16 *entry;
    struct Moby *member;
    if (pvars->moby_group_index == -1)
        return;
    entry = moby_groups[pvars->moby_group_index];
    while ((pvars->moby_group_index & 0xFF) != 0xFF && pvars->moby_group_index <= moby_group_total && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == moby_groups[pvars->moby_group_index])) {
        member = moby_array + ((*entry & 0x7FFF) << 8);
        if (member == 0)
            return;
        switch (member->oclass) {
        case 0x1699:
            megabot_show_koros(member);
            break;
        case 0x16CA:
            battledrone_show_koros(member);
            break;
        }
        entry++;
    }
}
/* localdecomp:end func_L14_0035CC40 */

/* localdecomp:start func_L14_0035CD38 */
__asm__(".extern D_L14_001DF71C, 16");
extern void megabot_dismiss_signal_koros(struct Moby *);
extern void battledrone_dismiss_signal_koros(struct Moby *);
/* Walks the moby group named at pvar +4, sends each member of class 0x1699 or 0x16CA its dismiss
   signal, and forgets the group. */
void koros_carrier_dismiss_group(void *unused, struct KorosCarrierVars *pvars) {
    u16 *entry;
    struct Moby *member;
    if (pvars->moby_group_index == -1)
        return;
    entry = moby_groups[pvars->moby_group_index];
    while ((pvars->moby_group_index & 0xFF) != 0xFF && pvars->moby_group_index <= moby_group_total && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == moby_groups[pvars->moby_group_index])) {
        member = moby_array + ((*entry & 0x7FFF) << 8);
        if (member == 0)
            break;
        switch (member->oclass) {
        case 0x1699:
            megabot_dismiss_signal_koros(member);
            break;
        case 0x16CA:
            battledrone_dismiss_signal_koros(member);
            break;
        }
        entry++;
    }
    pvars->moby_group_index = -1;
}
/* localdecomp:end func_L14_0035CD38 */

/* localdecomp:start func_L14_0035CE38 */
void koros_blast_breakable_destroy(struct Moby *a0);
s32 damage_queue_get(struct Moby *a0, s32 a1, s32 a2);
void moby_class_bangles(struct Moby *a0, u16 *a1, s32 *a2);
void moby_set_state(struct Moby *a0, s32 a1, s32 a2);

/* Update of a breakable object: records its bangle mask, waits for a hit, then runs its
   destruction. */
void koros_blast_breakable_update(struct Moby *moby) {
    u16 bangle_mask;
    s32 bangle_count;
    s32 state;

    state = moby->state;
    switch (state) {
    case 0:
        moby_class_bangles(moby, &bangle_mask, &bangle_count);
        moby->bangles = bangle_mask;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        koros_blast_breakable_destroy(moby);
        break;
    }
    moby->hit = 0xFF;
}
/* localdecomp:end func_L14_0035CE38 */

/* localdecomp:start func_L14_0035CF00 */
typedef struct {
    vu0_v4 momentum;
    u8 *attacker;
    s32 flags;
    s32 f28;
    f32 damage;
    s32 f30;
} KorosBlastDamage;
extern u8 zero_vector;
extern s32 koros_breakables_broken_count;
extern void crate_debris_spawn(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 ball_damage(void *, s32, void *, void *, f32);
extern void skill_point_award(s32);
extern void bolts_drop_level(void *, s32, f32);
extern void koros_blast_breakable_particles(struct Moby *, f32, f32);
extern void moby_remove(void *);
/* Destroys the object: throws debris, deals area damage if it stands upright, counts it towards
   skill point 0x11 (100 destroyed), drops bolts, spawns effects and removes the moby. */
void koros_blast_breakable_destroy(struct Moby *moby) {
    KorosBlastDamage damage;
    vu0_v4 center;
    vu0_v4 *center_ptr;
    KorosBlastDamage *damage_ptr;
    crate_debris_spawn(moby, 0x7FFF, &zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    if (moby->matrix[2].z == 1.0f) {
        center_ptr = &center;
        damage_ptr = &damage;
        damage.damage = 2.0f;
        damage.momentum = moby->matrix[0];
        damage.attacker = moby;
        damage.f30 = 0;
        vec_set_length(center_ptr, &moby->matrix[2], 0.5f);
        *center_ptr = moby->position;
        damage.flags = 0x8000000;
        center.z += 1.1f;
        ball_damage(center_ptr, 0x10, moby, damage_ptr, 1.4f);
    }
    koros_breakables_broken_count = koros_breakables_broken_count + 1;
    if (koros_breakables_broken_count >= 100) {
        skill_point_award(0x11);
    }
    bolts_drop_level(moby, 1, 0.0f);
    koros_blast_breakable_particles(moby, -0.080000006f, -0.20000002f);
    moby_remove(moby);
}
/* localdecomp:end func_L14_0035CF00 */

/* localdecomp:start func_L14_0035D088 */
extern struct Hero hero;
extern struct CameraViews camera_views_koros;
extern struct KorosParticleTextureLists koros_particle_texture_lists;
extern f32 fast_atan2(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
/* Spawns the particles of the destruction: 15 sprites flying out in random horizontal
   directions, and 40 more when the moby stands upright. */
void koros_blast_breakable_particles(struct Moby *moby, f32 unused_f12, f32 unused_f13) {
    vu0_v4 up;
    vu0_v4 velocity;
    vu0_v4 position;
    f32 camera_bearing;
    f32 speed;
    f32 angle;
    s32 i;
    u32 color;
    s32 life;
    s32 spin;
    struct Particle *particle;
    s32 i2;
    u32 color2;
    s32 life2;
    f32 angle2;
    up = *(vu0_v4 *)&moby->matrix[0];
    camera_bearing = fast_atan2(hero.pos.x - camera_views_koros.x, hero.pos.y - camera_views_koros.y);
    for (i = 14; i >= 0; i--) {
        color = 0x625D34;
        speed = rand_range(0.0050000003539025784f, 0.012000001035630703f);
        angle = angle_add(camera_bearing, rand_range_signed(0.0f, -6.2831855f));
        velocity.x = fast_cos(angle) * speed;
        velocity.y = fast_sin(angle) * speed;
        velocity.z = 0.0f;
        position.x = moby->position.x + rand_range(-1.0f, 1.0f);
        position.y = moby->position.y + rand_range(-1.0f, 1.0f);
        position.z = moby->position.z + 0.5f;
        if (rand_below(4) != 0) {
            color = 0x4F5C8DC0;
        }
        life = (rand_int(40, 60) * 5 + 2) / 6;
        /* BUG: the limits are the wrong way round, so this is always -1. */
        spin = rand_int(-1, -3);
        particle = particle_spawn_sprite(&position, &velocity, life, color, spin, 0x3F, 0, 63000.004f, 336000.0f, rand_range(-0.5f, -3.0f) * 0.00040000002f, 0);
        if (particle != 0) {
            particle->blend = 0x44;
            particle->texture = koros_particle_texture_lists.unk_5C[0];
        }
    }
    if (moby->matrix[2].z == 1.0f) {
        for (i2 = 39; i2 >= 0; i2--) {
            color2 = 0x625D34;
            position.x = moby->position.x + rand_range_signed(0.0f, 0.15f);
            position.y = moby->position.y + rand_range_signed(0.0f, 0.15f);
            position.z = moby->position.z + 0.2f;
            angle2 = angle_add(camera_bearing, rand_range_signed(0.0f, -6.2831855f));
            velocity.x = fast_cos(angle2) * 0.12000000476837158f;
            velocity.y = fast_sin(angle2) * 0.12000000476837158f;
            velocity.z = 0.0f;
            if (rand_below(3) != 0) {
                color2 = 0x4C777C;
            }
            life2 = (rand_int(50, 70) * 5 + 2) / 6;
            /* BUG: the limits are the wrong way round, so this is always -2. */
            spin = rand_int(-2, -4);
            particle = particle_spawn_sprite(&position, &velocity, life2, color2, spin, 0x40, 0, 63000.004f, 168000.0f, 0.0f, 0);
            if (particle != 0) {
                particle->texture = koros_particle_texture_lists.unk_5C[0];
            }
        }
    }
}
/* localdecomp:end func_L14_0035D088 */
