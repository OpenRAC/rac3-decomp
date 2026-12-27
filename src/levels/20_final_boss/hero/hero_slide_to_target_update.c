#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "names/variants/levels/20_final_boss/hero/hero_slide_to_target_update.h"
#include "pvars/final_boss.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L20_003F4CC8 */
#include "vu0.h"
extern s32 final_boss_defeated;
extern void moby_sounds_stop(void *, s32);
extern s32 moby_is_triggered(void *);
extern void vec_set_length(void *, void *, f32);
/* A moby that can be hidden, restored and slid away. A flag in its pvars hides it until the
   level flag `final_boss_defeated` is set; when triggered it slides back along its forward axis for
   about 50 frames, waits for that level flag, and slides out again. */
void final_boss_retracting_moby_update(struct Moby *moby) {
    struct FinalBossL20Vars *pvars;
    struct MobyClass *moby_class;
    vu0_v4 step;
    pvars = moby->pvar;
    if (pvars->unk_00 != 0 && moby->state == 0) {
        moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
        moby->collision = 0;
        moby_sounds_stop(moby, 1);
        moby->state = 1;
    }
    if (moby->state == 1 && final_boss_defeated != 0) {
        moby_class = moby->pclass;
        moby->mode_flags &= ~0x41;
        moby->mode_flags |= moby_class->mode_flags & 0x1000;
        moby->collision = moby_class->collision;
        pvars->unk_00 = 0;
        moby->state = 0;
    }
    if (moby_is_triggered(moby) != 0) {
        moby->state = 2;
    }
    if (moby->state == 2) {
        vec_set_length(&step, moby->matrix, -0.16000001f);
        vec_add_ba(&moby->position, &step, &moby->position);
        if (++moby->state_time > 50) {
            moby->state = 3;
        }
    }
    if (moby->state == 3 && final_boss_defeated != 0) {
        moby->state = 4;
    }
    if (moby->state == 4) {
        vec_set_length(&step, moby->matrix, 0.16000001f);
        vec_add_ba(&moby->position, &step, &moby->position);
        if (--moby->state_time == 0) {
            moby->state = 5;
        }
    }
}
/* localdecomp:end func_L20_003F4CC8 */

/* localdecomp:start func_L20_003F4E60 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s16 unk_34;
} HeroSlideLinkedMobyPvars;
extern s32 game_mode_current;
__asm__(".extern D_L20_001D6694, 16");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern f32 hero_slide_reference_decel;
__asm__(".extern D_L20_001DBD2C, 16");
extern f32 hero_slide_reference_distance;
__asm__(".extern D_L20_001DBD28, 16");
extern struct Hero hero;
extern u8 sound_stream_state[];
extern Cuboid *cuboid_table_003F4E60;
__asm__(".extern D_L20_001E0380_003F4E60, 16");
extern struct Moby *moby_array_003F4E60;
__asm__(".extern D_L20_001E029C_003F4E60, 16");
void hero_slide_to_target_point(struct Moby *self, vu0_v4 *out);
extern f32 vec_distance_xy(void *, void *);
extern void set_vector_length_xy(void *, void *, f32);
extern f32 vec_length_xy(void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_atan2(f32, f32);
extern void camera_volume_remove(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void stream_voice_play_preloaded(void);

typedef struct {
    /* 0x000 */ u8 pad_00[0x400];
    /* 0x400 */ vu0_q unk_400;
} HeroSlideToTargetUpdateVars;


/* While the hero is in state 0x86, slides him horizontally to a target point, slowing steadily
   so that he stops there. It also keeps two helper mobys in step and ends the slide when the
   hero leaves that state. */
void hero_slide_to_target_update(struct Moby *moby) {
    HeroSlideToTargetPvars *pvars;
    f32 scale;
    f32 decel;
    struct Hero *ratchet;
    vu0_v4 v;
    struct SoundStreamState2 *camera_data;
    pvars = moby->pvar;
    if (game_mode_current == 2) {
        return;
    }
    switch (moby->state) {
    case 0:
        pvars->unk_30 = -1;
        moby->update_dist = 0xFF;
        hero_slide_to_target_point(moby, &pvars->unk_20);
        moby_set_state(moby, 1, -1);
        break;
    case 1: {
        Cuboid *spot;
        struct Moby *marker;
        struct Moby *other;
        HeroSlideLinkedMobyPvars *other_pvars;
        vu0_v4 to_target;
        f32 distance;
        ratchet = &hero;
        if (ratchet->state != 0x86) {
            break;
        }
        hero_slide_to_target_point(moby, &pvars->unk_20);
        if (++pvars->counter >= 3) {
            pvars->counter = 0;
        }
        scale = 0.5f;
        spot = &cuboid_table_003F4E60[pvars->unk_40[pvars->counter]];
        v = spot->position;
        marker = &moby_array_003F4E60[pvars->moby_index2];
        marker->position = v;
        *(vu0_q *)&((HeroSlideToTargetUpdateVars *)marker->pvar)->unk_400 = *(vu0_q *)&v;
        other = &moby_array_003F4E60[pvars->moby_index];
        other_pvars = other->pvar;
        other_pvars->unk_30 = other_pvars->unk_34;
        if (level_current == 0x10) {
            scale = 0.3f;
        }
        distance = vec_distance_xy(&ratchet->pos, &pvars->unk_20);
        vec_sub_ba(&to_target, &pvars->unk_20, &ratchet->pos);
        to_target.z = 0.0f;
        decel = hero_slide_reference_decel * 0.00040000002f * distance * scale / hero_slide_reference_distance;
        set_vector_length_xy(&pvars->unk_10, &to_target, sqrt_asm((decel + decel) * distance));
        set_vector_length_xy(&ratchet->intended_vel, &ratchet->intended_vel, 0.0f);
        pvars->decel = decel;
        moby_set_state(moby, 2, -1);
        break;
    }
    case 2:
        camera_data = sound_stream_state;
        if ((s16)camera_data->unk_76 == 0 && (s16)camera_data->unk_9E == 3 && camera_data->unk_98 < 7000) {
            pvars->unk_58 = 1;
            stream_voice_play_preloaded();
        }
        ratchet = &hero;
        if (ratchet->state == 0x86) {
            struct Hero *hero_data;
            scale = vec_length_xy(&pvars->unk_10);
            if (vec_distance_xy(&ratchet->pos, &pvars->unk_20) < 0.5f) {
                scale = 0.0f;
            } else if (scale != 0.0f) {
                vec_sub_ba(&v, &pvars->unk_20, &ratchet->pos);
                v.z = 0.0f;
                if (vec3_dot(&v, &pvars->unk_10) < 0.0f) {
                    scale = 0.0f;
                }
            }
            scale -= pvars->decel;
            set_vector_length_xy(&pvars->unk_10, &pvars->unk_10, scale);
            set_vector_length_xy(&hero.intended_vel, &hero.intended_vel, 0.0f);
            *(vu0_q *)&hero.carry_accum = *(vu0_q *)&pvars->unk_10;
            hero_data = &hero;
            hero_data->carry_accum.w = 0.0f;
            if (scale != 0.0f) {
                hero_data->move_angle = fast_atan2(pvars->unk_10.x, pvars->unk_10.y);
            }
            hero_data->invulnerable_frames = 8;
        } else {
            if (pvars->unk_38 != 0) {
                ((HeroSlideToTargetPvarsVolume *)pvars->volume)->unk_1A = 0;
                camera_volume_remove(0, (s32)pvars->volume);
                pvars->unk_38 = 0;
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L20_003F4E60 */

/* localdecomp:start func_L20_003F51F8 */
#include "vu0.h"
extern struct CuboidTable *cuboid_table;
__asm__(".extern D_L20_001E0380, 16");
extern struct Moby *moby_array;
__asm__(".extern D_L20_001E029C, 16");
/* Writes the slide's target point to out: the position of a cuboid, or, when a moby is given
   instead, that moby's position moved 5 units along its second matrix row. */
void hero_slide_to_target_point(struct Moby *moby, vu0_v4 *out) {
    struct HeroSlideToTargetVars *pvars;
    vu0_v4 offset;
    pvars = moby->pvar;
    if (pvars->moby_index == -1) {
        *(vu0_q *)out = cuboid_table[pvars->cuboid_index].pos;
    } else {
        *(vu0_q *)out = *(vu0_q *)&moby_array[pvars->moby_index].position;
        vec_set_length(&offset, (&moby_array[pvars->moby_index].matrix[1]), 5.0f);
        vec_add_ab(out, out, &offset);
    }
}
/* localdecomp:end func_L20_003F51F8 */
