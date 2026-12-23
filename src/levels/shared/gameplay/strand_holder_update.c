#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/strand_holder_update.h"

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
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_remove(void *);

/* Update of a breakable switch. It pulses its color and throws sparks until hit, then bursts,
   extends the sliding segments and sets a flag on the other mobys in its group, hides, and is
   removed after 101 frames. */
void sliding_segments_switch_update(u8 *moby) {
    vu0_v4 pos_min;
    vu0_v4 pos_max;
    vu0_v4 vel_min;
    vu0_v4 vel_max;
    u16 *member;
    u8 *other;
    s32 frame;
    s32 colour;
    u16 flags;
    u8 state;

    state = moby[0x20];
    if (state == 0) {
        *(u16 *)(moby + 0x34) |= 0x10;
        moby_set_state(moby, 1, -1);
    } else if (state == 1) {
        if (moby[0x31] != 0 && rand_below(0x3C) == 0) {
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
        *(s32 *)(moby + 0x78) = colour;
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_set_state(moby, 2, -1);
        }
    } else if (state == 2) {
        if (moby_state_entered(moby) != 0) {
            moby_play_sound(1, 0, moby);
            flags = *(u16 *)(moby + 0x34) & 0xFFEF;
            *(vu0_q *)&vel_min = 0;
            *(vu0_q *)&vel_max = 0;
            *(vu0_q *)&pos_min = 0;
            *(vu0_q *)&pos_max = 0;
            *(u16 *)(moby + 0x34) = flags;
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
            if (moby[0x21] != 0xFF) {
                member = (u16 *)moby_groups[moby[0x21]];
                while (moby[0x21] != 0xFF && moby_group_total >= moby[0x21] && member != 0 && (((s16 *)member)[-1] >= 0 || member == (u16 *)moby_groups[moby[0x21]])) {
                    other = moby_array + ((*member & 0x7FFF) << 8);
                    if (other == 0) {
                        break;
                    }
                    if (*(s16 *)(other + 0xAA) == 0x1A8E) {
                        sliding_segments_extend(other);
                        member++;
                    } else {
                        member++;
                        if (*(s16 *)(other + 0xAA) == 0x1A77) {
                            *(s32 *)(*(u8 **)(other + 0x68) + 0xC) = 1;
                        }
                    }
                }
            }
            vec_sub_ba(&pos_min, moby + 0x10, hero_position);
            vec_set_length(&pos_min, &pos_min, 0.080000006f);
            func_L01_00451FE0(moby, 0xFF, &pos_min, 1.0f, 2.0f, 0.5f, 1.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            *(u16 *)(moby + 0x34) |= 0x41;
            *(s32 *)(moby + 0x98) = 0;
        }
        if (*(u16 *)(moby + 0x96) >= 0x65) {
            moby_remove(moby);
            return;
        }
    }
    *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
}
/* localdecomp:end func_L19_003BA380 */

/* localdecomp:start func_L19_003BA7F8 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} StrandHolderClass;

typedef struct StrandHolderMoby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[3];
    StrandHolderClass *info;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[4];
    u16 f34;
    u8 pad36[0xC];
    u8 f42;
    u8 f43;
    u8 pad44[0x1C];
    u8 f60;
    u8 pad61[7];
    struct StrandHolderVars *vars;
    u8 pad6C[0x2C];
    s32 f98;
} StrandHolderMoby;

typedef struct StrandHolderVars {
    StrandHolderMoby *child;
} StrandHolderVars;

typedef struct {
    vu0_v4 pos;
    vu0_v4 mid;
    u32 col[4];
    u8 pad30[0x80];
} HolderStrand;

extern s32 game_mode_thran;
extern u8 hero_position[];
extern HolderStrand strand_holder_strands[];
extern f32 strand_holder_trigger_distance;
extern f32 strand_holder_height_offset;
extern f32 strand_holder_scale;
extern StrandHolderMoby *strand_holder_strands_owner;
extern s32 strand_holder_curve_params;
__asm__(".extern D_L19_001DE740, 4");
__asm__(".extern D_L19_001DE780, 4");
__asm__(".extern D_L19_001DE784, 4");
__asm__(".extern D_L19_001DE788, 4");
__asm__(".extern D_L19_001DE78C, 4");

extern void moby_sounds_stop(void *, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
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
void strand_holder_update(StrandHolderMoby *moby) {
    StrandHolderVars *pvars = moby->vars;
    HolderStrand *strand;
    StrandHolderMoby *child;
    vu0_v4 center;
    vu0_v4 *point;
    s32 i;
    f32 f;

    if (game_mode_thran == 2) {
        moby->f98 = 0;
        moby->f34 = (moby->f34 | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
    } else {
        moby->f34 &= 0xFFBE;
        moby->f34 |= moby->info->f44 & 0x1000;
        moby->f98 = moby->info->f10;
    }

    switch (moby->state) {
    case 0:
        f = raycast_down_height_front(&moby->pos, 0, 0, 0.5f);
        moby->f2C = moby->f2C * strand_holder_scale;
        moby->pos.z = f + strand_holder_height_offset * strand_holder_scale;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            if (moby->f43 != 0) {
                moby_anim_blend(moby, 0, 0, 0);
            }
            child = pvars->child;
            if (child != 0) {
                child->f34 |= 0x41;
                pvars->child->f34 &= 0xEFFF;
                pvars->child->f98 = 0;
                moby_sounds_stop(pvars->child, 1);
                pvars->child->f34 |= 2;
            }
        } else if (dist2_xy(hero_position, &moby->pos) < strand_holder_trigger_distance) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (moby->f43 != 1) {
                moby_anim_blend(moby, 1, 0, 0);
            }
        } else if (moby->f42 == moby->f43 && (moby->f60 & 2)) {
            if (moby->f43 != 2) {
                moby_anim_blend(moby, 2, 0, 0);
            }
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            if (moby->f43 != 2) {
                moby_anim_blend(moby, 2, 0, 0);
            }
        } else {
            child = pvars->child;
            if (child != 0) {
                child->f34 |= 0x41;
                pvars->child->f34 &= 0xEFFF;
                pvars->child->f98 = 0;
                moby_sounds_stop(pvars->child, 1);
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    /* The three strands run from joints of this moby to their common midpoint; when the
       animation ends the child is released. */
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (moby->f43 != 3) {
                moby_anim_blend(moby, 3, 0, 0);
            }
            qzero(&center);
            for (i = 0; i < 3; i++) {
                strand = &strand_holder_strands[i];
                fx_curve_wobble_init(strand, &strand_holder_curve_params);
                strand->col[0] = 0x40606060;
                strand->col[1] = 0x40706020;
                strand->col[2] = 0x40606000;
                strand->col[3] = 0x40403040;
                moby_point_position(moby, i, strand);
                point = &strand->pos;
                vec_add_ab(&center, &center, point);
            }
            vec_scale(&center, &center, 0.33333334f);
            for (i = 0; i < 3; i++) {
                point = &strand_holder_strands[i].mid;
                *point = center;
            }
            strand_holder_strands_owner = moby;
        } else if (moby->f42 == moby->f43 && (moby->f60 & 2)) {
            moby_point_position(moby, 3, &pvars->child->pos);
            pvars->child->f34 &= 0xFFBE;
            pvars->child->f34 |= pvars->child->info->f44 & 0x1000;
            pvars->child->f98 = pvars->child->info->f10;
            pvars->child->f34 &= 0xFFFD;
            pvars->child = 0;
            moby_set_triggered(moby, 1);
            if (moby->f43 != 2) {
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
/* log: one e pointer: 66 diff (both i*0xB0 mults CSEd into one); pts[j] indexed off the table: 2 diff (a0/s2 swap);
   vperm: the table element written out again in each use, (&`strand_holder_strands_003BACA0`[i])->: MATCH */
typedef struct {
    f32 v[4];
} HolderStrandPoint;
typedef union {
    HolderStrandPoint pts[11];
    struct {
        u8 pad0[0x20];
        s32 x20;
        u8 pad24[4];
        s32 x28;
    } s;
} S_003BACA0;
extern S_003BACA0 strand_holder_strands_003BACA0[];
extern s32 strand_holder_curve_params;
extern s32 strand_holder_glow_texture;
extern f32 strand_holder_glow_height;
extern f32 strand_holder_glow_width;
__asm__(".extern D_L19_001DE740, 4");
__asm__(".extern D_L19_001DE790, 4");
__asm__(".extern D_L19_001DE794, 4");
__asm__(".extern D_L19_001DE798, 4");
extern void jagged_curve_draw(void *, void *);
extern f32 rand_range(f32, f32);
extern s32 colour_lerp(s32, s32, f32);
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
            u32 colour = colour_lerp((&strand_holder_strands_003BACA0[i])->s.x20, (&strand_holder_strands_003BACA0[i])->s.x28, rand_range(0.0f, 1.0f)) | 0x60000000;
            f32 size = strand_holder_glow_width * rand_range(0.75f, 1.25f);

            fx_billboard(&strand_holder_strands_003BACA0[i].pts[j], strand_holder_glow_texture, colour, 1, size, strand_holder_glow_height, rand_angle());
        }
    }
}
/* localdecomp:end func_L19_003BACA0 */
