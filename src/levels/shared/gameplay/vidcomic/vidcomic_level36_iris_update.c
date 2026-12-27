#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/cuboid.h"


/* localdecomp:start func_L30_00359A08 */
#include "vu0.h"

extern struct Hero hero;
__asm__(".extern D_L30_001E1440, 16");
__asm__(".extern D_L30_001E1450, 16");
extern vu0_v4 vidcomic_iris_center __attribute__((section(".sdata")));
extern vu0_v4 D_L30_001E1450 __attribute__((section(".sdata")));
extern Cuboid *cuboid_table;
__asm__(".extern D_L30_001DDB08, 4");
extern f32 D_L30_001DDB08;
extern u8 player_bolts[];
extern u8 camera_position[];
extern struct Moby *moby_array;
extern void vidcomic_level36_check_targets(struct Moby *);
extern void vidcomic_iris_draw(void);
extern void draw_callback_add(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void moby_set_triggered(void *, s32);

/* Level 36 routine for controller state 1, the iris transition after a target is destroyed. Past
   the halfway point, while the screen is closed, it moves the hero and the view to the new
   place, triggers the matching moby and records the progress in the checkpoint flags. */
void vidcomic_level36_iris_update(struct Moby *controller) {
    struct Vidcomic2Vars *vars = controller->pvar;
    vu0_v4 offset __attribute__((aligned(16)));
    f32 y;

    if (vars->unk_AC != 0) {
        vidcomic_level36_check_targets(controller);
        return;
    }
    *(vu0_q *)&vidcomic_iris_center = *(vu0_q *)camera_position;
    vidcomic_iris_center.y = hero.pos.y;
    if (vars->first_event == 1 || vars->second_event == 1) {
        draw_callback_add(vidcomic_iris_draw, controller);
        vars->iris_amount = 1.2f - fabs_asm((f32)(vars->iris_duration / 2 - vars->iris_frames_left)) / 150.0f;
        vidcomic_iris_center = hero.pos;
        if (vars->iris_amount > 1.0f) {
            vars->iris_amount = 1.0f;
        } else if (vars->iris_amount < 0.0f) {
            vars->iris_amount = 0.0f;
        }
        if (vars->iris_frames_left < (s32)((f32)vars->iris_duration * 0.5f)) {
            vec_sub_ba(&offset, &D_L30_001E1450, &vars->iris_point);
            y = hero.pos.y;
            vec_scale(&offset, &offset,
                fabs_asm(cuboid_table[vars->cuboid_index2].position.y - y + D_L30_001DDB08) /
                fabs_asm(vars->iris_point.y - y + D_L30_001DDB08));
            vec_add_ba(&D_L30_001E1450, &cuboid_table[vars->cuboid_index2].position, &offset);
            vars->iris_point = cuboid_table[vars->cuboid_index2].position;
            if (vars->first_event == 1) {
                vars->first_event = 2;
                moby_set_triggered(&moby_array[vars->moby_index], 1);
                player_bolts[0x77] |= 2;
            }
            if (vars->second_event == 1) {
                vars->second_event = 2;
                moby_set_triggered(&moby_array[vars->moby_index2], 1);
                player_bolts[0x77] |= 4;
            }
            hero.pos = cuboid_table[vars->cuboid_index].position;
        }
    } else if (vars->first_event == 2 || vars->second_event == 2) {
        if (vars->iris_frames_left >= 3) {
            draw_callback_add(vidcomic_iris_draw, controller);
        }
        vars->iris_amount = 1.2f - fabs_asm((f32)(vars->iris_duration / 2 - vars->iris_frames_left)) / 150.0f;
        if (vars->iris_amount > 1.0f) {
            vars->iris_amount = 1.0f;
        } else if (vars->iris_amount < 0.0f) {
            vars->iris_amount = 0.0f;
        }
    }
}
/* localdecomp:end func_L30_00359A08 */
