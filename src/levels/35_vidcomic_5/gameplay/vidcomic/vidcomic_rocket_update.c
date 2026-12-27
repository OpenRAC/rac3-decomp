#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_35.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_5.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vidcomic_5_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L35_003A53F8 */
#include "vu0.h"
typedef struct {
    u8 pad00[0x18];
    u8 *unk_18;
} VidcomicRocketHit;
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_remove(void *);
extern f32 angle_add(f32, f32);
extern f32 vec_length(void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void vidcomic_falling_piece_spawn(void *, vu0_v4 *, s32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void damage_record_init(void *, void *, void *, s32, s32, f32);
extern void damage_queue(void *, void *);
extern void vidcomic_ball_damage(void *, void *, s32, s32, void *, s32, f32, f32);
extern void explosion_l04_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern s32 timer_tick(void *);
extern void vidcomic_rocket_trail_effects(s32);
extern u8 sound_slots_base[];
extern struct Hero hero;
extern u8 vidcomic_zero_vector[] __attribute__((section(".sdata")));
extern VidcomicRocketHit vidcomic_coll_line_result;
extern u8 vidcomic_coll_hit_point[];
__asm__(".extern D_L35_001DEA78, 4");
extern f32 vidcomic_rocket_damage;
__asm__(".extern D_L35_001DEA7C, 4");
extern f32 D_L35_001DEA7C;
__asm__(".extern D_L35_001DEA80_003A53F8, 4");
extern f32 D_L35_001DEA80_003A53F8;
__asm__(".extern D_L35_001DEA88, 4");
extern f32 vidcomic_rocket_debris_rise_speed;
__asm__(".extern D_L35_001DEA8C_003A53F8, 4");
extern f32 D_L35_001DEA8C_003A53F8;
__asm__(".extern D_L35_001DEA90, 4");
extern f32 vidcomic_rocket_roll_speed;
__asm__(".extern D_L35_001DEA94, 4");
extern f32 vidcomic_rocket_max_speed;

/* Rocket update. In flight it accelerates, rolls, keeps its engine sound and trail going, and
   blows up on hitting something, damaging what it touched; it is removed far from the hero or
   when its lifetime runs out. State 1 stops the sound and removes it. */
void vidcomic_rocket_update(struct Moby *moby) {
    struct VidcomicRocketVars *pvars = moby->pvar;
    u8 state = moby->state;
    s32 hit;
    struct SoundSlot *sound_slot;
    vu0_v4 piece_velocity;
    u8 hit_record[0x30];

    if (state != 0) {
        if (state == 1) {
            if (pvars->unk_28 != -1) {
                sound_slot = sound_slots_base + pvars->unk_28 * 0x80;
                if (sound_slot->owner == moby && sound_slot->state != 0) {
                    sound_stop(pvars->unk_28);
                }
            }
            pvars->unk_28 = -1;
            moby_play_sound(1, 0, moby);
            moby_remove(moby);
        }
    } else {
        moby->rotation.y = -pvars->angle;
        moby->rotation.x = angle_add(moby->rotation.x, vidcomic_rocket_roll_speed);
        if (vec_length(&pvars->push) < vidcomic_rocket_max_speed) {
            vec_add_ab(&pvars->push, &pvars->push, pvars);
        }
        vec_add_ab(&moby->position, &moby->position, &pvars->push);
        hit = coll_sphere_push(&moby->position, 0, 0, D_L35_001DEA80_003A53F8) != 0;
        if (pvars->unk_28 == -1
            || (sound_slot = sound_slots_base + (pvars->unk_28 << 7), sound_slot->owner != moby) || sound_slot->state == 0) {
            pvars->unk_28 = moby_play_sound(0, 4, moby);
        }
        vidcomic_rocket_trail_effects((s32)moby);
        /* Hit level geometry while climbing: drop a falling piece (`vidcomic_falling_piece_spawn`) instead of
           exploding. */
        if (hit && vidcomic_coll_line_result.unk_18 == 0 && 0.0f < pvars->push.z) {
            qzero(&piece_velocity);
            piece_velocity.z += vidcomic_rocket_debris_rise_speed;
            vidcomic_falling_piece_spawn(&moby->position, &piece_velocity, 1, 1.0f, D_L35_001DEA8C_003A53F8);
            moby_set_state(moby, 1, -1);
            return;
        }
        if (hit) {
            struct Moby *hit_moby = vidcomic_coll_line_result.unk_18;
            if (hit_moby != 0) {
                /* Rockets fly through other rockets (class 0x19FB) and class 0x19EC. */
                if (hit_moby->oclass == 0x19FB || hit_moby->oclass == 0x19EC) {
                    goto far;
                }
                if (hit_moby->oclass == 0x1D67 || hit_moby->oclass == 0x1D68) {
                    damage_record_init(hit_record, moby, vidcomic_zero_vector, 0, 0, vidcomic_rocket_damage);
                    damage_queue(vidcomic_coll_line_result.unk_18, hit_record);
                }
            }
            vidcomic_ball_damage(moby, &pvars->push, 1, -1, vidcomic_coll_hit_point, 1, D_L35_001DEA7C, D_L35_001DEA80_003A53F8);
            vidcomic_ball_damage(moby, &pvars->push, 0, -1, vidcomic_coll_hit_point, 0, vidcomic_rocket_damage, D_L35_001DEA80_003A53F8);
            explosion_l04_spawn(&moby->position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, D_L35_001DEA80_003A53F8, 20.0f, 1, 0, 0, 0);
            moby_remove(moby);
        } else {
            struct Hero *ratchet;

        far:
            ratchet = &hero;

            if (fabs_asm(moby->position.z - ratchet->pos.z) > 64.0f
                || fabs_asm(moby->position.x - ratchet->pos.x) > 64.0f) {
                moby_remove(moby);
            }
        }
        if (timer_tick(&pvars->unk_24) != 0) {
            moby_remove(moby);
        }
    }
}
/* localdecomp:end func_L35_003A53F8 */
