#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/strand_holder_update.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L19_003BA380 */
#include "vu0.h"

extern u8 hero_position[];
extern s32 frame_counter;
extern s32 moby_group_total;
extern u8 *moby_array;
__asm__(".extern D_L19_001DF71C, 16");
extern u8 *moby_groups[];
extern void moby_set_state(void *, s32, s32);
extern s32 rand_below(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_spark_burst(void *, void *, void *, void *, void *, s32, s32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void sliding_segments_extend(void *);
extern void vec_set_length(void *, void *, f32);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_remove(void *);


/* Update of a breakable switch. It pulses its color and throws sparks until hit, then bursts,
   extends the sliding segments and sets a flag on the other mobys in its group, hides, and is
   removed after 101 frames. */
void sliding_segments_switch_update(struct Moby *moby) {
    vu0_v4 pos_min;
    vu0_v4 pos_max;
    vu0_v4 vel_min;
    vu0_v4 vel_max;
    u16 *member;
    struct Moby *other;
    s32 frame;
    s32 colour;
    u16 flags;
    u8 state;

    state = moby->state;
    if (state == 0) {
        moby->mode_flags |= 0x10;
        moby_set_state(moby, 1, -1);
    } else if (state == 1) {
        if (moby->in_view != 0 && rand_below(0x3C) == 0) {
            moby_play_sound(0, 0, moby);
            *(vu0_q *)&vel_min = 0;
            *(vu0_q *)&pos_min = 0;
            *(vu0_q *)&pos_max = 0;
            *(vu0_q *)&vel_max = 0;
            pos_min.y = -0.4f;
            pos_min.z = 11.44f;
            pos_max.z = 15.67f;
            vel_min.x = -2.0f;
            vel_min.y = -3.5f;
            pos_min.w = 1.0f;
            pos_max.y = -0.5f;
            pos_max.w = 1.0f;
            vel_min.z = 2.0f;
            vel_min.w = 1.0f;
            vel_max.x = 2.0f;
            vel_max.y = -0.5f;
            vel_max.w = 1.0f;
            moby_spark_burst(moby, &pos_min, &pos_max, &vel_min, &vel_max, 5, 0);
        }
        frame = frame_counter;
        colour = colour_lerp(0xA0000080, 0x40000040, fast_sin((f32)(frame % 50) / 50.0f * 6.2831855f - 3.1415927f) * 0.5f + 0.5f);
        moby->glow_color = colour;
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_set_state(moby, 2, -1);
        }
    } else if (state == 2) {
        if (moby_state_entered(moby) != 0) {
            moby_play_sound(1, 0, moby);
            flags = moby->mode_flags & 0xFFEF;
            *(vu0_q *)&vel_min = 0;
            *(vu0_q *)&vel_max = 0;
            *(vu0_q *)&pos_min = 0;
            *(vu0_q *)&pos_max = 0;
            moby->mode_flags = flags;
            pos_min.y = -0.4f;
            pos_min.z = 11.44f;
            pos_max.z = 15.67f;
            vel_min.x = -4.0f;
            vel_min.y = -7.0f;
            pos_min.w = 1.0f;
            pos_max.y = -0.5f;
            pos_max.w = 1.0f;
            vel_min.z = 4.0f;
            vel_min.w = 1.0f;
            vel_max.x = 4.0f;
            vel_max.y = -0.5f;
            vel_max.z = -1.0f;
            vel_max.w = 1.0f;
            moby_spark_burst(moby, &pos_min, &pos_max, &vel_min, &vel_max, 0x28, 0);
            /* Walk the moby's group; an entry's high bit marks the end of the list. */
            if (moby->group != 0xFF) {
                member = (u16 *)moby_groups[moby->group];
                while (moby->group != 0xFF && moby_group_total >= moby->group && member != 0 && (((s16 *)member)[-1] >= 0 || member == (u16 *)moby_groups[moby->group])) {
                    other = moby_array + ((*member & 0x7FFF) << 8);
                    if (other == 0) {
                        break;
                    }
                    if (other->oclass == 0x1A8E) {
                        sliding_segments_extend(other);
                        member++;
                    } else {
                        member++;
                        if (other->oclass == 0x1A77) {
                            ((SlidingSegmentsSwitchUpdateVars *)other->pvar)->unk_0C = 1;
                        }
                    }
                }
            }
            vec_sub_ba(&pos_min, &moby->position, hero_position);
            vec_set_length(&pos_min, &pos_min, 0.080000006f);
            crate_debris_spawn(moby, 0xFF, &pos_min, 1.0f, 2.0f, 0.5f, 1.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby->mode_flags |= 0x41;
            moby->collision = 0;
        }
        if (moby->state_time >= 0x65) {
            moby_remove(moby);
            return;
        }
    }
    moby->state_time = moby->state_time + 1;
}
/* localdecomp:end func_L19_003BA380 */

/* localdecomp:start func_L19_003BA7F8 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    s32 collision;
    u8 pad14[0x30];
    u16 unk_44;
} StrandHolderClass;


typedef struct StrandHolderVars {
    struct Moby *child;
} StrandHolderVars;


extern s32 game_mode_thran;
extern struct StrandHolderStrands strand_holder_strands[];
extern f32 strand_holder_trigger_distance;
extern f32 strand_holder_height_offset;
extern f32 strand_holder_scale;
extern struct Moby *strand_holder_strands_owner;
extern s32 strand_holder_curve_params;
__asm__(".extern D_L19_001DE740, 4");
__asm__(".extern D_L19_001DE780, 4");
__asm__(".extern D_L19_001DE784, 4");
__asm__(".extern D_L19_001DE788, 4");
__asm__(".extern D_L19_001DE78C, 4");

extern void moby_sounds_stop(void *, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 dist2_xy(void *, void *);
extern void fx_curve_wobble_init(void *, void *);
extern void moby_point_position(void *, s32, void *);
extern void vec_scale(void *, void *, f32);
extern void moby_set_triggered(void *, s32);
extern void curve_handles_wobble(void *, void *);
extern void draw_callback2_add(void *, void *);
extern void strand_holder_strands_draw(void);

/* Update of a holder that carries a child moby. When the hero comes near it plays its opening
   animations, releases the child from three curved effect strands and returns to the open pose. */
void strand_holder_update(struct Moby *moby) {
    StrandHolderVars *pvars = moby->pvar;
    struct StrandHolderStrands *strand;
    struct Moby *child;
    vu0_v4 center;
    vu0_v4 *point;
    s32 i;
    f32 f;

    if (game_mode_thran == 2) {
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    } else {
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= ((StrandHolderClass *)moby->pclass)->unk_44 & 0x1000;
        moby->collision = ((StrandHolderClass *)moby->pclass)->collision;
    }

    switch (moby->state) {
    case 0:
        f = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
        moby->scale = moby->scale * strand_holder_scale;
        moby->position.z = f + strand_holder_height_offset * strand_holder_scale;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 0);
            }
            child = pvars->child;
            if (child != 0) {
                child->mode_flags |= 0x41;
                pvars->child->mode_flags &= 0xEFFF;
                pvars->child->collision = 0;
                moby_sounds_stop(pvars->child, 1);
                pvars->child->mode_flags |= 2;
            }
        } else if (dist2_xy(hero_position, &moby->position) < strand_holder_trigger_distance) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 0);
            }
        } else if (moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2)) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 0);
            }
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 0);
            }
        } else {
            child = pvars->child;
            if (child != 0) {
                child->mode_flags |= 0x41;
                pvars->child->mode_flags &= 0xEFFF;
                pvars->child->collision = 0;
                moby_sounds_stop(pvars->child, 1);
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    /* The three strands run from joints of this moby to their common midpoint; when the
       animation ends the child is released. */
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 0);
            }
            qzero(&center);
            for (i = 0; i < 3; i++) {
                strand = &strand_holder_strands[i];
                fx_curve_wobble_init(strand, &strand_holder_curve_params);
                *(u32 *)&strand->unk_20 = 0x40606060;
                strand->unk_24 = 0x40706020;
                *(u32 *)&strand->unk_28 = 0x40606000;
                strand->unk_2C = 0x40403040;
                moby_point_position(moby, i, strand);
                point = &strand->pts;
                vec_add_ab(&center, &center, point);
            }
            vec_scale(&center, &center, 0.33333334f);
            for (i = 0; i < 3; i++) {
                point = &strand_holder_strands[i].unk_10;
                *point = center;
            }
            strand_holder_strands_owner = moby;
        } else if (moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2)) {
            moby_point_position(moby, 3, &pvars->child->position);
            pvars->child->mode_flags &= 0xFFBE;
            pvars->child->mode_flags |= ((StrandHolderClass *)pvars->child->pclass)->unk_44 & 0x1000;
            pvars->child->collision = ((StrandHolderClass *)pvars->child->pclass)->collision;
            pvars->child->mode_flags &= 0xFFFD;
            pvars->child = 0;
            moby_set_triggered(moby, 1);
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 0);
            }
            moby_set_state(moby, 3, -1);
        } else if (strand_holder_strands_owner == moby) {
            strand = strand_holder_strands;
            for (i = 0; i < 3; i++) {
                moby_point_position(moby, i, strand);
                curve_handles_wobble(strand, &strand_holder_curve_params);
                strand++;
            }
            draw_callback2_add(strand_holder_strands_draw, moby);
        }
        break;
    }
}
/* localdecomp:end func_L19_003BA7F8 */

/* localdecomp:start func_L19_003BACA0 */
typedef struct {
    f32 v[4];
} HolderStrandPoint;
extern struct StrandHolderStrands strand_holder_strands_003BACA0[];
extern s32 strand_holder_glow_texture;
extern f32 strand_holder_glow_height;
extern f32 strand_holder_glow_width;
__asm__(".extern D_L19_001DE740, 4");
__asm__(".extern D_L19_001DE790, 4");
__asm__(".extern D_L19_001DE794, 4");
__asm__(".extern D_L19_001DE798, 4");
extern void jagged_curve_draw(void *, void *);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);

/* Draw callback for the three strands: draws each jagged curve and two randomly sized glow
   billboards on it. */
void strand_holder_strands_draw(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        jagged_curve_draw(&strand_holder_strands_003BACA0[i], &strand_holder_curve_params);
        for (j = 0; j < 2; j++) {
            u32 colour = colour_lerp((&strand_holder_strands_003BACA0[i])->unk_20, (&strand_holder_strands_003BACA0[i])->unk_28, rand_range(0.0f, 1.0f)) | 0x60000000;
            f32 size = strand_holder_glow_width * rand_range(0.75f, 1.25f);

            fx_billboard(&((HolderStrandPoint *)&strand_holder_strands_003BACA0[i].pts)[j], strand_holder_glow_texture, colour, 1, size, strand_holder_glow_height, rand_angle());
        }
    }
}
/* localdecomp:end func_L19_003BACA0 */
