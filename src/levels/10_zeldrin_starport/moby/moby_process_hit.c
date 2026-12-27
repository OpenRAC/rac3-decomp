#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_10.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"
#include "structs/zeldrin_starport_records.h"
#include "vu0.h"
#include "structs/weapon.h"

/* localdecomp:start func_L10_003B90E0 */
__asm__(".extern D_L10_001DF29C, 4");
extern u8 *moby_array;
extern s32 level_frame_count;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_zeldrin[];
extern u8 hero_position[];
extern void moby_colour_pulse_update(void *, void *);
extern struct MobyProcessHitDamage *damage_queue_get(void *, s32, s32);
extern s32 timer_tick_short(void *);
extern f32 moby_hit_damage(void *, void *);
extern void moby_bangles_break_by_health(void *, void *, void *);
extern f32 moby_vec_horizontal_length(void *, void *, s32);
extern void moby_vec_set_horizontal_length(void *, void *, void *, s32, f32);
extern void vec_scale(f32 *, void *, f32);
extern s32 moby_knockback_start(void *, void *, void *, s32);
extern void moby_set_state(void *, s32, s32);

/* Applies the moby's queued damage to its health and grades the hit: 0 none, 1 minor, 2 light, 3
   heavy, 4 fatal, 6 with use_alt_scale set. Starts the matching knockback and state change, and
   returns the grade. */
s32 moby_process_hit(struct Moby *moby, struct MobyKnockbackStartKnock *knock, s32 use_alt_scale) {
    s32 grade = 0;
    struct ArmedWalkerVars *pvars;
    struct MobyProcessHitHealth *health;
    u8 *bangles;
    struct MobyProcessHitDamage *damage;
    f32 amount;
    f32 raw_amount;
    f32 heavy_amount;
    s32 quiet_frames;
    f32 knock_dir[4];

    if (!(moby->mode_flags & 0x20)) {
        return 0;
    }
    pvars = moby->pvar;
    health = pvars->health;
    bangles = pvars->bangles;
    if (knock == 0) {
        return 0;
    }
    if (health == 0) {
        return 0;
    }
    moby_colour_pulse_update(moby, knock);
    raw_amount = 0.0f;
    damage = damage_queue_get(moby, 0x10000, 0);
    if (timer_tick_short(health->unk_06) == 0) {
        damage = 0;
    }
    if (damage != 0) {
        raw_amount = damage->raw_amount;
        if (knock->unk_A8 != 0.0f && damage->unk_20 != 0
            && moby->oclass == ((struct Moby *)damage->unk_20)->oclass) {
            damage->raw_amount = raw_amount * knock->unk_A8;
        }
        if (use_alt_scale != 0) {
            damage->raw_amount = damage->raw_amount * knock->unk_AC;
        }
    }
    amount = moby_hit_damage(moby, damage);
    moby->hit = 0xFF;
    health->health = health->health - amount;
    if (bangles != 0) {
        moby_bangles_break_by_health(moby, bangles, health);
    }
    if (amount == 0.0f) {
        return 0;
    }
    knock->unk_70 = -1;
    if (damage != 0 && damage->unk_20 != 0) {
        knock->unk_70 = ((u8 *)damage->unk_20 - moby_array) >> 8;
    }
    {
        s32 ix = health->unk_17;
        f32 k = ((struct WeaponRow *)(item_weapon_rows[ix] * 0xF0 + (u8 *)weapon_table_zeldrin))->shots_per_second;
        quiet_frames = 300;
        heavy_amount = (f32)(s16)health->unk_04 * knock->unk_58;
        if (heavy_amount <= amount * k) {
            quiet_frames = 90;
        }
    }
    if (knock->unk_77 == 0 && (quiet_frames * 5 + 2) / 6 < abs_asm(level_frame_count - knock->unk_44) && amount < heavy_amount) {
        amount = heavy_amount;
    }
    if (health->health <= 0.0f) {
        grade = 4;
    } else if ((f32)(s16)health->unk_04 * knock->unk_5C <= amount) {
        grade = 3;
    } else if ((f32)(s16)health->unk_04 * knock->unk_58 <= amount) {
        grade = 2;
    } else if (amount != 0.0f && knock->unk_77 == 0 && damage != 0 && damage->unk_20 != 0
               && ((struct Moby *)damage->unk_20)->oclass == 0x47) {
        grade = 2;
    } else if (raw_amount != 0.0f) {
        grade = 1;
    }
    if (use_alt_scale != 0 && (u32)(grade - 1) <= 2) {
        grade = 6;
    }
    if (grade >= 2 && damage != 0 && health->unk_17 == 9) {
        f32 f = moby_vec_horizontal_length(moby, &damage->length, 0);
        vec_sub_ab(&damage->length, &moby->position, hero_position);
        moby_vec_set_horizontal_length(moby, &damage->length, &damage->length, 0, f);
    }
    if (grade == 0) {
        return 0;
    }
    if (knock->unk_38 & 3) {
        return 0;
    }
    if (moby->behavior == knock->substate && grade < 4) {
        if (knock->unk_75 != 0) {
            return 0;
        }
        if (knock->unk_1A < 2) {
            return 0;
        }
    }
    if (damage != 0 && (damage->unk_30 & 1)) {
        *(vu0_q *)knock_dir = *(vu0_q *)&damage->length;
    } else {
        vec_scale(knock_dir, moby->matrix, -1.0f);
        knock_dir[2] = 1.0f;
        knock_dir[3] = 5627.925f;
    }
    if (moby_knockback_start(moby, knock, knock_dir, grade) != 0) {
        knock->unk_44 = level_frame_count;
        if (knock->substate != 0xFF && knock->substate != 0) {
            moby_set_state(moby, knock->state, knock->substate);
        } else if (knock->state != 0xFF && knock->state != 0) {
            moby_set_state(moby, knock->state, -1);
        }
        knock->unk_1A = 0;
    }
    return grade;
}
/* localdecomp:end func_L10_003B90E0 */
