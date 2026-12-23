#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

typedef struct VidcomicTargetMoby {
    u8 pad[0x20];
    u8 type;
    u8 pad2[0xDF];
} VidcomicTargetMoby;
typedef struct VidcomicTargetEventVars {
    u8 pad[4];
    s32 i4;
    s32 i8;
    u8 pad2[0x94];
    s32 fA0[3];
} VidcomicTargetEventVars;

/* localdecomp:start func_L30_00359A08 */
#include "vu0.h"

typedef struct VidcomicIrisVars {
    u8 pad[4];
    s32 i4;
    s32 i8;
    s32 iC;
    s32 i10;
    u8 pad14[0x40 - 0x14];
    s32 i40;
    s32 i44;
    u8 pad48[0xA4 - 0x48];
    s32 first_event;
    s32 second_event;
    s32 iAC;
    u8 padB0[0xC0 - 0xB0];
    vu0_v4 iris_point;
    f32 iris_amount;
    u8 padD4[4];
    s32 iris_duration;
    s32 iris_frames_left;
} VidcomicIrisVars;
typedef struct VidcomicIrisCuboid {
    u8 pad[0x30];
    vu0_v4 v30;
    u8 pad40[0x40];
} VidcomicIrisCuboid;
typedef struct VidcomicIrisHeroView {
    u8 pad[0x80];
    vu0_v4 v80;
} VidcomicIrisHeroView;
extern VidcomicIrisHeroView hero;
__asm__(".extern D_L30_001E1440, 16");
__asm__(".extern D_L30_001E1450, 16");
extern vu0_v4 vidcomic_iris_center __attribute__((section(".sdata")));
extern vu0_v4 D_L30_001E1450 __attribute__((section(".sdata")));
extern VidcomicIrisCuboid *cuboid_table;
__asm__(".extern D_L30_001DDB08, 4");
extern f32 D_L30_001DDB08;
extern u8 player_bolts[];
extern u8 camera_position[];
extern VidcomicTargetMoby *moby_array;
extern void vidcomic_level36_check_targets(u8 *);
extern void vidcomic_iris_draw(void);
extern void draw_callback_add(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void moby_set_triggered(void *, s32);

/* Level 36 routine for controller state 1, the iris transition after a target is destroyed. Past
   the halfway point, while the screen is closed, it moves the hero and the view to the new
   place, triggers the matching moby and records the progress in the checkpoint flags. */
void vidcomic_level36_iris_update(u8 *controller) {
    VidcomicIrisVars *vars = *(VidcomicIrisVars **)(controller + 0x68);
    vu0_v4 offset __attribute__((aligned(16)));
    f32 y;

    if (vars->iAC != 0) {
        vidcomic_level36_check_targets(controller);
        return;
    }
    *(vu0_q *)&vidcomic_iris_center = *(vu0_q *)camera_position;
    vidcomic_iris_center.y = hero.v80.y;
    if (vars->first_event == 1 || vars->second_event == 1) {
        draw_callback_add(vidcomic_iris_draw, controller);
        vars->iris_amount = 1.2f - fabs_asm((f32)(vars->iris_duration / 2 - vars->iris_frames_left)) / 150.0f;
        *(vu0_q *)&vidcomic_iris_center = *(vu0_q *)&hero.v80;
        if (vars->iris_amount > 1.0f) {
            vars->iris_amount = 1.0f;
        } else if (vars->iris_amount < 0.0f) {
            vars->iris_amount = 0.0f;
        }
        if (vars->iris_frames_left < (s32)((f32)vars->iris_duration * 0.5f)) {
            vec_sub_ba(&offset, &D_L30_001E1450, &vars->iris_point);
            y = hero.v80.y;
            vec_scale(&offset, &offset,
                fabs_asm(cuboid_table[vars->i44].v30.y - y + D_L30_001DDB08) /
                fabs_asm(vars->iris_point.y - y + D_L30_001DDB08));
            vec_add_ba(&D_L30_001E1450, &cuboid_table[vars->i44].v30, &offset);
            vars->iris_point = cuboid_table[vars->i44].v30;
            if (vars->first_event == 1) {
                vars->first_event = 2;
                moby_set_triggered(&moby_array[vars->iC], 1);
                player_bolts[0x77] |= 2;
            }
            if (vars->second_event == 1) {
                vars->second_event = 2;
                moby_set_triggered(&moby_array[vars->i10], 1);
                player_bolts[0x77] |= 4;
            }
            hero.v80 = cuboid_table[vars->i40].v30;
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
