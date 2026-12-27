#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_13.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L13_003A1548 */
/* f78 is signed: a u32 store of 0xFFFF0000 stays a zero-extended constant that gcc never puts in a delay slot */
typedef struct {
    /* 0x00 */ vu0_v4 v[8];
} Mat;
typedef struct {
    /* 0x00 */ s32 mode;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 cuboid_index;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ vu0_v4 unk_30;
    /* 0x40 */ vu0_v4 unk_40;
    /* 0x50 */ vu0_v4 unk_50;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ s32 zone;
} PrecipitationBoxVars;
extern u8 hero_position[];
extern struct Hero hero;
extern struct Moby *moby_array;
extern Mat *cuboid_table;
extern s32 level_current;
__asm__(".extern D_L13_001DE2FC, 4");
extern f32 precipitation_box_density;
extern s32 point_in_shape_group(void *, s32);
extern void func_L13_003D2690(s32, s32, s32);
extern void moby_remove(void *);
extern void moby_set_state(void *, s32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_snowflake(void *, s32, void *, f32);
extern void particle_spawn_rain_streak(void *, s32, void *, f32);
extern void particle_spawn_fading_anim(void *, s32, s32);
/* Update of a particle emitter filling a box (the cuboid at pvar +0x10): every 11th frame it
   drops particles on a jittered grid. Stepping on its button moby toggles between two particle
   kinds and recolors the button. */
void precipitation_box_emitter_update(struct Moby *moby) {
    PrecipitationBoxVars *vars = moby->pvar;
    Mat box;
    vu0_v4 axis, t90, ta0, tb0, tc0, td0;
    f32 across, along, speed;
    struct Moby *button, *first_button;
    s32 button_index, linked_button;

    if (vars->zone != -1 && moby->state != 0 && point_in_shape_group(hero_position, vars->zone) == 0) {
        return;
    }
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x40;
        vars->unk_70 = vars->unk_04;
        button_index = vars->unk_08;
        if (button_index != -1) {
            first_button = moby_array + button_index;
            if (vars->mode != 0) {
                first_button->glow_color = 0xFFFF0000;
            } else {
                first_button->glow_color = 0xFF00FF00;
            }
        }
        vars->unk_0C = 0;
        if (vars->mode >= 2) {
            vars->mode = 1;
        } else if (vars->mode < 0) {
            vars->mode = 0;
        }
        if (vars->unk_04 > 2.0f) {
            vars->unk_04 = 2.0f;
        } else if (vars->unk_04 < 0.0f) {
            vars->unk_04 = 0.0f;
        }
        if (level_current == 0xD) {
            func_L13_003D2690(2, vars->mode, 0);
        }
        if (vars->cuboid_index == -1) {
            moby_remove(moby);
            return;
        }
        box = cuboid_table[vars->cuboid_index];
        qzero(&axis);
        axis.x = 1.0f;
        vec_rotate_by_matrix(&vars->unk_20, &axis, &box);
        vars->unk_14 = vec_length(&vars->unk_20) * 2.0f;
        qzero(&axis);
        axis.y = 1.0f;
        vec_rotate_by_matrix(&vars->unk_30, &axis, &box);
        vars->unk_18 = vec_length(&vars->unk_30) * 2.0f;
        qzero(&axis);
        axis.z = 1.0f;
        vec_rotate_by_matrix(&vars->unk_40, &axis, &box);
        vars->unk_1C = vec_length(&vars->unk_40) * 2.0f;
        vec_add_ab(&vars->unk_50, &box.v[3], &vars->unk_40);
        vec_set_length(&t90, &vars->unk_30, -vec_length(&vars->unk_30));
        vec_add_ab(&vars->unk_50, &vars->unk_50, &t90);
        vec_set_length(&ta0, &vars->unk_20, -vec_length(&vars->unk_20));
        vec_add_ab(&vars->unk_50, &vars->unk_50, &ta0);
        moby_set_state(moby, 1, -1);
    case 1:
        linked_button = vars->unk_08;
        if (linked_button != -1) {
            struct Hero *cam = &hero;
            button = cam->ground_moby;
            if (button == moby_array + linked_button && cam->ground_frames != 0) {
                if (vars->unk_0C == 0) {
                    vars->unk_0C = 1;
                    if (vars->mode == 0) {
                        vars->mode = 1;
                        button->glow_color = 0xFFFF0000;
                    } else {
                        vars->mode = 0;
                        button->glow_color = 0xFF00FF00;
                    }
                    if (level_current == 0xD) {
                        func_L13_003D2690(2, vars->mode, 0);
                    }
                }
            } else if (vars->unk_0C != 0) {
                vars->unk_0C = 0;
            }
        }
        if (moby->state_time >= 11) {
            box = cuboid_table[vars->cuboid_index];
            vec_set_length(&axis, &vars->unk_40, -1.0f);
            along = 0.0f;
            vars->unk_04 = precipitation_box_density;
            if (along < vars->unk_14) {
                do {
                    t90 = vars->unk_50;
                    vec_set_length(&ta0, &vars->unk_20, along);
                    across = 0.0f;
                    vec_add_ab(&t90, &t90, &ta0);
                    if (across < vars->unk_18) {
                        do {
                            tc0 = t90;
                            vec_set_length(&tb0, &vars->unk_30, across);
                            vec_add_ab(&tc0, &tc0, &tb0);
                            tc0.x += rand_range(0.0f, 1.0f / vars->unk_04);
                            tc0.y += rand_range(0.0f, 1.0f / vars->unk_04);
                            if (vars->mode != 0) {
                                speed = rand_range(vars->unk_68, vars->unk_6C);
                                vec_set_length(&td0, &axis, speed);
                                particle_spawn_snowflake(&tc0, 0, &td0, box.v[3].z - vars->unk_1C * 0.5f);
                            } else {
                                speed = rand_range(vars->unk_60, vars->unk_64);
                                vec_set_length(&td0, &axis, speed);
                                particle_spawn_rain_streak(&tc0, 1, &td0, box.v[3].z - vars->unk_1C * 0.5f);
                            }
                            if (vars->mode == 0) {
                                if (((s32)across) & 1) {
                                    tc0.z -= vars->unk_1C;
                                    tc0.y += rand_range(-1.0f, 1.0f);
                                    tc0.y += rand_range(-1.0f, 1.0f);
                                    particle_spawn_fading_anim(&tc0, rand_int(0x40, 0x88), 0);
                                }
                            }
                            across += 1.0f / vars->unk_04;
                        } while (across < vars->unk_18);
                    }
                    along += 1.0f / vars->unk_04;
                } while (along < vars->unk_14);
            }
            moby->state_time = 0;
        }
        break;
    default:
        break;
    }
    moby->state_time++;
}
/* localdecomp:end func_L13_003A1548 */
