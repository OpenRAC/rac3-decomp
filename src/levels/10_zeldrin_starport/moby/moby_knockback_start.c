#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "names/variants/levels/10_zeldrin_starport/moby/moby_knockback_start.h"
#include "pvars/zeldrin_starport.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/zeldrin_starport_records.h"
#include "vu0.h"
#include "pvars/florana.h"
#include "structs/moby_types.h"

/* localdecomp:start func_L10_003B9570 */


extern s32 level_custom_gravity_annihilation;
__asm__(".extern D_001D673C, 4");

extern s32 moby_pick_reaction_sequence(void *, s32, void *, void *, void *, void *, void *, void *, void *, void *, void *);
extern void armed_walker_anim_blend(void *, s32, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern f32 vec_moby_space_z(void *, void *, s32);
extern void gravity_direction(void *, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void set_vector_length_xy(void *, void *, f32);
extern void vec_pack_scaled_bytes(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 vec_length_xy(void *);
extern void vec_scale(void *, void *, f32);
extern void steer_reaction_direction(void *, void *, void *, f32, f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);

/* Starts a knockback reaction of the given grade: picks an animation and its speeds (class data,
   or the fallbacks in knock), starts the hit flash and computes the launch velocity and facing
   from direction. Returns 1 if a reaction started. */
s32 moby_knockback_start(struct Moby *moby, struct MobyKnockbackStartKnock *knock, struct FloranaEnemyProjectileVars *direction, s32 grade) {
    vu0_v4 work[4];
    KnockbackMotion motion;
    s32 started;
    f32 f20;
    f32 f21;

    motion.c = knock->unk_24;
    motion.d = knock->unk_28;
    motion.a = knock->unk_1C;
    motion.b = knock->unk_20;
    started = 1;
    motion.g = knock->scale;
    switch (grade) {
    default:
    case 1:
        knock->unk_07 = 0xFF;
        break;
    case 2:
        knock->unk_07 = 0xFF;
        if (moby->behavior != 5) {
            if (moby_pick_reaction_sequence(moby, 0, &motion.sequence, &motion.a, &motion.b, &motion.c, &motion.d, &motion.minus_one, &motion.minus_one2, &motion.g, &work[0]) != 0) {
                armed_walker_anim_blend(moby, motion.sequence, 3, 2);
            } else if (moby_pick_reaction_sequence(moby, 1, &motion.sequence, &motion.a, &motion.b, &motion.c, &motion.d, &motion.minus_one, &motion.minus_one2, &motion.g, &work[0]) != 0) {
            } else if (knock->sequence_11 != 0xFF) {
                motion.a = motion.a * 0.5f;
                motion.b = motion.b * 0.5f;
                motion.minus_one = (f32) knock->loop_sound;
                motion.minus_one2 = (f32) knock->sound_slot;
                armed_walker_anim_blend(moby, knock->sequence_11, 3, 2);
            } else {
                started = 0;
            }
        } else {
            started = 0;
        }
        break;
    case 3:
        knock->unk_07 = 0xFF;
        if (moby->behavior != 5) {
            if (moby_pick_reaction_sequence(moby, 1, &motion.sequence, &motion.a, &motion.b, &motion.c, &motion.d, &motion.minus_one, &motion.minus_one2, &motion.g, &work[0]) != 0) {
                armed_walker_anim_blend(moby, motion.sequence, 0, 2);
            } else if (moby_pick_reaction_sequence(moby, 0, &motion.sequence, &motion.a, &motion.b, &motion.c, &motion.d, &motion.minus_one, &motion.minus_one2, &motion.g, &work[0]) != 0) {
                armed_walker_anim_blend(moby, motion.sequence, 3, 2);
            } else if (knock->sequence_12 != 0xFF) {
                motion.a = motion.a * 0.75f;
                motion.b = motion.b * 0.75f;
                motion.minus_one = (f32) knock->anim_trigger_count;
                motion.minus_one2 = (f32) knock->shadow_range;
                armed_walker_anim_blend(moby, knock->sequence_12, 3, 2);
            } else {
                started = 0;
            }
        } else {
            started = 0;
        }
        break;
    case 6:
        knock->unk_07 = 0xFF;
        if (moby->behavior != 5 && moby_pick_reaction_sequence(moby, 5, &motion.sequence, &motion.a, &motion.b, &motion.c, &motion.d, &motion.minus_one, &motion.minus_one2, &motion.g, &work[0]) != 0) {
            armed_walker_anim_blend(moby, motion.sequence, 0, 2);
        } else {
            started = 0;
        }
        break;
    case 4:
        knock->unk_38 |= 1;
        knock->unk_07 = 0xFF;
        moby->collision = 0;
        moby->mode_flags &= 0xEFFF;
        if (moby->behavior != 5) {
            if (moby_pick_reaction_sequence(moby, 3, &motion.sequence, &motion.a, &motion.b, &motion.c, &motion.d, &motion.minus_one, &motion.minus_one2, &motion.g, &work[0]) != 0) {
                armed_walker_anim_blend(moby, motion.sequence, 3, 2);
            } else if (knock->sequence_16 != 0xFF) {
                motion.minus_one = (f32) knock->unk_72;
                motion.minus_one2 = (f32) knock->unk_73;
                armed_walker_anim_blend(moby, knock->sequence_16, 3, 2);
            } else {
                started = 0;
            }
        } else {
            started = 0;
        }
        break;
    case 5:
        knock->unk_38 |= 2;
        knock->unk_07 = 0xFF;
        moby->collision = 0;
        moby->mode_flags &= 0xEFFF;
        if (moby->behavior != 5) {
            if (moby_pick_reaction_sequence(moby, 4, &motion.sequence, &motion.a, &motion.b, &motion.c, &motion.d, &motion.minus_one, &motion.minus_one2, &motion.g, &work[0]) != 0) {
                armed_walker_anim_blend(moby, motion.sequence, 0, 2);
            } else if (knock->sequence_17 != 0xFF) {
                motion.a = motion.a * 1.5f;
                motion.b = motion.b * 1.5f;
                motion.minus_one = (f32) knock->unk_72;
                motion.minus_one2 = (f32) knock->unk_73;
                armed_walker_anim_blend(moby, knock->sequence_17, 0, 2);
            } else {
                started = 0;
            }
        } else {
            started = 0;
        }
        knock->unk_90 = 0.12566371f;
        knock->unk_94 = 0.50265485f;
        break;
    }
    moby_hit_flash_start_front(moby, knock);
    if (grade != 1 && started != 0) {
    if (level_custom_gravity_annihilation != 0) {
        f21 = 1.0f;
        f20 = vec_moby_space_z(moby, direction, 0);
        if (f20 < f21) {
            f20 = f21;
        }
        gravity_direction(&moby->position, &work[1], 0);
        vec_set_length(&work[3], direction, -1.0f);
        vec_pack_scaled_bytes(&work[3], &knock->angle);
        {
            f32 d = vec3_dot(&work[1], direction);
            vec_set_length(&work[2], &work[1], d);
        }
        vec_sub_ab(direction, direction, &work[2]);
        if (vec_length(direction) < f21) {
            vec_set_length(direction, direction, f21);
        }
        vec_scale(&knock->bsphere_class, direction, motion.a);
        vec_set_length(&work[2], &work[1], -motion.b * f20);
        vec_add_ab(&knock->bsphere_class, &knock->bsphere_class, &work[2]);
    } else {
        steer_reaction_direction(moby, direction, direction, 5.0f, 0.7853982f, 4.0f);
        f20 = 1.0f;
        if (vec_length_xy(direction) < f20) {
            set_vector_length_xy(direction, direction, f20);
        }
        if (direction->from.z < f20) {
            direction->from.z = f20;
        }
        knock->bsphere_class.x = *(f32 *)direction * motion.a;
        knock->bsphere_class.y = direction->from.y * motion.a;
        knock->bsphere_class.z = direction->from.z * motion.b;
        knock->angle = angle_add(fast_atan2(*(f32 *)direction, direction->from.y), 3.14159f);
    }
    if (knock->unk_76 != 0 && grade < 4) {
        knock->anim_step = 0.0f;
        knock->unk_50 = 0.0f;
        knock->minus_one = -1.0f;
        knock->minus_one2 = -1.0f;
    } else {
        knock->minus_one = motion.minus_one;
        knock->minus_one2 = motion.minus_one2;
        knock->anim_step = motion.c;
        knock->unk_50 = motion.d;
        knock->scale = motion.g;
    }
    return 1;
    }
    return 0;
}

/* localdecomp:end func_L10_003B9570 */

/* localdecomp:start func_L10_003B9D28 */
extern void moby_point_position(void *, s32, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_line_hit_moby[];

/* Returns 1 if the line from the weapon moby to the target point is clear, or what it hits is
   the target itself. */
s32 armed_walker_has_line_of_fire(struct Moby *moby) {
    struct ArmedWalkerVars *pvars = moby->pvar;
    vu0_v4 muzzle;
    vu0_v4 target_point;
    s32 hit_moby;
    s32 r;

    moby_point_position(&pvars->held_moby->bsphere, 0, &muzzle);
    target_point = *(vu0_v4 *)&pvars->target_point;
    if (coll_line(&muzzle, &target_point, 0x10, moby, 0) == 0) {
        return 1;
    }
    hit_moby = coll_line_hit_moby[0];
    if (hit_moby != 0 && hit_moby == pvars->unk_230) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L10_003B9D28 */

/* localdecomp:start func_L10_003B9DB0 */
extern struct Hero hero;
extern u8 hero_position[];
extern u8 sound_stream_state[];
extern u8 wrench_pickup_long_range[];
extern MobyKnockbackStartView D_L10_001DF034;
extern f32 pickup_l10_scale;
extern s32 D_L10_001DEC5C;
__asm__(".extern D_L10_001DE780, 4");
__asm__(".extern D_L10_001DF034, 16");

void sparkle_burst_at_moby(void *);
void moby_hero_scene_start(void *);
void hero_orbit_camera_update(void *);
s32 stream_voice_play_preloaded(void);
void item_give(s32);
void hero_teleport(void *, void *, s32, s32);
void camera_end_current(s32, s32);
s32 autosave_request(s32, s32);
void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);


void message_show(s32, s32, s32);
void moby_remove(void *);
void hero_anim_set(s32, s32, f32);
s32 moby_state_entered(void *);
s32 timer_tick_short(void *);
s32 help_show(s32, s32);
f32 angle_add(f32, f32);
f32 dist2_xy(void *, void *);

/* Update for a collectable: it spins in place until the hero comes within 5 units, then follows
   the hero while it is collected, gives items 0x1A and 7, saves the game and finally shows a
   help message and removes itself. */
void item_l10_pickup_update(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    PickupL10Vars *pvars;
    struct SoundStreamState2 *stream;
    struct Hero *hero_block;

    pvars = *(PickupL10Vars **)&moby->pvar;
    if (moby->state == 0) {
        if (wrench_pickup_long_range[0] != 0) {
            moby_remove(moby);
            return;
        }
        moby->scale = ((PickupL10MobyUnk24 *)*(u8 **)&moby->pclass)->unk_24 * pickup_l10_scale;
        *(vu0_q *)pvars = *(vu0_q *)&moby->position;
        pvars->rotation_z = moby->rotation.z;
        moby_set_state(moby, 1, -1);
    }

    switch (moby->state) {
    case 1:
        moby->rotation.z = angle_add(moby->rotation.z, 0.090757132f);
        sparkle_burst_at_moby(moby);
        if (dist2_xy(hero_position, &moby->position) < 25.0f) {
            moby_hero_scene_start(moby);
        }
        break;
    case 2:
        stream = sound_stream_state;
        if ((s16)stream->unk_76 == 0) {
            if ((s16)stream->unk_9E == 3 && stream->unk_98 < 0x1B58) {
                if (moby_state_entered(moby)) {
                    stream_voice_play_preloaded();
                }
            }
        }
        hero_block = &hero;
        hero_block->invulnerable_frames = 3;
        D_L10_001DF034.unk_04 = 1;
        hero_orbit_camera_update(moby);
        moby->position = hero_block->pos;
        *(vu0_q *)&((struct Moby *)moby)->rotation = *(vu0_q *)&hero_block->rot;
        if (hero_block->anim_flags & 2) {
            hero_anim_set(0, 0, 25.0f);
        }
        if (moby->prev_seq == 1 && (moby->anim_flags & 2)) {
            if (moby->cur_seq != 0) {
                moby_anim_blend((u8 *)moby, 0, 0, 0);
            }
            moby->in_view = 0;
            moby->mode_flags = moby->mode_flags | 1;
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5:
        if (timer_tick_short(&pvars->timer) != 0) {
            item_give(0x1A);
            item_give(7);
            D_L10_001DEC5C = 0;
            hero_teleport(hero_position, hero_position + 0x10, 0, 0);
            camera_end_current(0, 0);
            autosave_request(0, -1);
            pvars->timer = 0x32;
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            message_show(0x1B82, 0x64, 0);
        }
        if (timer_tick_short(&pvars->timer) != 0 && help_show(0x1426, 0x114) != 0) {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L10_003B9DB0 */
