#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_13.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L13_003A1548 */
/* f78 is signed: a u32 store of 0xFFFF0000 stays a zero-extended constant that gcc never puts in a delay slot */
typedef struct { u8 p0[0x78]; s32 f78; u8 p7C[0x84]; } E_3A1548;
typedef struct { vu0_v4 v[8]; } Mat_3A1548;
typedef struct {
    s32 m0; f32 f4; s32 m8; s32 mC; s32 m10; f32 f14; f32 f18; f32 f1C;
    vu0_v4 v20; vu0_v4 v30; vu0_v4 v40; vu0_v4 v50;
    f32 f60; f32 f64; f32 f68; f32 f6C; f32 f70; s32 m74;
} PrecipitationBoxVars;
typedef struct {
    u8 p0[0x20]; u8 b20; u8 p21[0xF]; u8 b30; u8 p31; s16 h32; u8 p34[0x68 - 0x34];
    PrecipitationBoxVars *p68; u8 p6C[0x96 - 0x6C]; u16 h96;
} O_3A1548;
extern u8 hero_position[];
extern u8 hero[];
extern E_3A1548 *moby_array;
extern Mat_3A1548 *cuboid_table;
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
void precipitation_box_emitter_update(O_3A1548 *moby) {
    PrecipitationBoxVars *vars = moby->p68;
    Mat_3A1548 box;
    vu0_v4 axis, t90, ta0, tb0, tc0, td0;
    f32 across, along, speed;
    E_3A1548 *button, *first_button;
    s32 button_index, linked_button;

    if (vars->m74 != -1 && moby->b20 != 0 && point_in_shape_group(hero_position, vars->m74) == 0) {
        return;
    }
    switch (moby->b20) {
    case 0:
        moby->b30 = 0xFF;
        moby->h32 = 0x40;
        vars->f70 = vars->f4;
        button_index = vars->m8;
        if (button_index != -1) {
            first_button = moby_array + button_index;
            if (vars->m0 != 0) {
                first_button->f78 = 0xFFFF0000;
            } else {
                first_button->f78 = 0xFF00FF00;
            }
        }
        vars->mC = 0;
        if (vars->m0 >= 2) {
            vars->m0 = 1;
        } else if (vars->m0 < 0) {
            vars->m0 = 0;
        }
        if (vars->f4 > 2.0f) {
            vars->f4 = 2.0f;
        } else if (vars->f4 < 0.0f) {
            vars->f4 = 0.0f;
        }
        if (level_current == 0xD) {
            func_L13_003D2690(2, vars->m0, 0);
        }
        if (vars->m10 == -1) {
            moby_remove(moby);
            return;
        }
        box = cuboid_table[vars->m10];
        qzero(&axis);
        axis.x = 1.0f;
        vec_rotate_by_matrix(&vars->v20, &axis, &box);
        vars->f14 = vec_length(&vars->v20) * 2.0f;
        qzero(&axis);
        axis.y = 1.0f;
        vec_rotate_by_matrix(&vars->v30, &axis, &box);
        vars->f18 = vec_length(&vars->v30) * 2.0f;
        qzero(&axis);
        axis.z = 1.0f;
        vec_rotate_by_matrix(&vars->v40, &axis, &box);
        vars->f1C = vec_length(&vars->v40) * 2.0f;
        vec_add_ab(&vars->v50, &box.v[3], &vars->v40);
        vec_set_length(&t90, &vars->v30, -vec_length(&vars->v30));
        vec_add_ab(&vars->v50, &vars->v50, &t90);
        vec_set_length(&ta0, &vars->v20, -vec_length(&vars->v20));
        vec_add_ab(&vars->v50, &vars->v50, &ta0);
        moby_set_state(moby, 1, -1);
    case 1:
        linked_button = vars->m8;
        if (linked_button != -1) {
            u8 *cam = hero;
            button = *(E_3A1548 **)(cam + 0x35C);
            if (button == moby_array + linked_button && *(s32 *)(cam + 0x360) != 0) {
                if (vars->mC == 0) {
                    vars->mC = 1;
                    if (vars->m0 == 0) {
                        vars->m0 = 1;
                        button->f78 = 0xFFFF0000;
                    } else {
                        vars->m0 = 0;
                        button->f78 = 0xFF00FF00;
                    }
                    if (level_current == 0xD) {
                        func_L13_003D2690(2, vars->m0, 0);
                    }
                }
            } else if (vars->mC != 0) {
                vars->mC = 0;
            }
        }
        if (moby->h96 >= 11) {
            box = cuboid_table[vars->m10];
            vec_set_length(&axis, &vars->v40, -1.0f);
            along = 0.0f;
            vars->f4 = precipitation_box_density;
            if (along < vars->f14) {
                do {
                    *(vu0_q *)&t90 = *(vu0_q *)&vars->v50;
                    vec_set_length(&ta0, &vars->v20, along);
                    across = 0.0f;
                    vec_add_ab(&t90, &t90, &ta0);
                    if (across < vars->f18) {
                        do {
                            *(vu0_q *)&tc0 = *(vu0_q *)&t90;
                            vec_set_length(&tb0, &vars->v30, across);
                            vec_add_ab(&tc0, &tc0, &tb0);
                            tc0.x += rand_range(0.0f, 1.0f / vars->f4);
                            tc0.y += rand_range(0.0f, 1.0f / vars->f4);
                            if (vars->m0 != 0) {
                                speed = rand_range(vars->f68, vars->f6C);
                                vec_set_length(&td0, &axis, speed);
                                particle_spawn_snowflake(&tc0, 0, &td0, box.v[3].z - vars->f1C * 0.5f);
                            } else {
                                speed = rand_range(vars->f60, vars->f64);
                                vec_set_length(&td0, &axis, speed);
                                particle_spawn_rain_streak(&tc0, 1, &td0, box.v[3].z - vars->f1C * 0.5f);
                            }
                            if (vars->m0 == 0) {
                                if (((s32)across) & 1) {
                                    tc0.z -= vars->f1C;
                                    tc0.y += rand_range(-1.0f, 1.0f);
                                    tc0.y += rand_range(-1.0f, 1.0f);
                                    particle_spawn_fading_anim(&tc0, rand_int(0x40, 0x88), 0);
                                }
                            }
                            across += 1.0f / vars->f4;
                        } while (across < vars->f18);
                    }
                    along += 1.0f / vars->f4;
                } while (along < vars->f14);
            }
            moby->h96 = 0;
        }
        break;
    default:
        break;
    }
    moby->h96++;
}
/* localdecomp:end func_L13_003A1548 */
