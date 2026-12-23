#include "common.h"

typedef struct Ent_00359D78 {
    u8 pad[0x20];
    u8 type;
    u8 pad2[0xDF];
} Ent_00359D78;
typedef struct Obj_00359D78 {
    u8 pad[4];
    s32 i4;
    s32 i8;
    u8 pad2[0x94];
    s32 fA0[3];
} Obj_00359D78;

/* localdecomp:start func_L30_00359A08 */
#include "vu0.h"

typedef struct Obj_00359A08 {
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
} Obj_00359A08;
typedef struct Ent_00359A08 {
    u8 pad[0x30];
    vu0_v4 v30;
    u8 pad40[0x40];
} Ent_00359A08;
typedef struct Cam_00359A08 {
    u8 pad[0x80];
    vu0_v4 v80;
} Cam_00359A08;
extern Cam_00359A08 D_001A4BE0;
__asm__(".extern D_L30_001E1440, 16");
__asm__(".extern D_L30_001E1450, 16");
extern vu0_v4 D_L30_001E1440 __attribute__((section(".sdata")));
extern vu0_v4 D_L30_001E1450 __attribute__((section(".sdata")));
extern Ent_00359A08 *D_L30_001DF800;
__asm__(".extern D_L30_001DDB08, 4");
extern f32 D_L30_001DDB08;
extern u8 D_00142660[];
extern u8 D_L30_001E2240[];
extern Ent_00359D78 *D_L30_001DF71C;
extern void func_L30_00359D78(u8 *);
extern void func_L30_00358A18(void);
extern void func_L01_00404A10(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00456230(void *, s32);

/* Level 36 routine for controller state 1, the iris transition after a target is destroyed. Past
   the halfway point, while the screen is closed, it moves the hero and the view to the new
   place, triggers the matching moby and records the progress in the checkpoint flags. */
void func_L30_00359A08(u8 *controller) {
    Obj_00359A08 *vars = *(Obj_00359A08 **)(controller + 0x68);
    vu0_v4 offset __attribute__((aligned(16)));
    f32 y;

    if (vars->iAC != 0) {
        func_L30_00359D78(controller);
        return;
    }
    *(vu0_q *)&D_L30_001E1440 = *(vu0_q *)D_L30_001E2240;
    D_L30_001E1440.y = D_001A4BE0.v80.y;
    if (vars->first_event == 1 || vars->second_event == 1) {
        func_L01_00404A10(func_L30_00358A18, controller);
        vars->iris_amount = 1.2f - fabs_asm((f32)(vars->iris_duration / 2 - vars->iris_frames_left)) / 150.0f;
        *(vu0_q *)&D_L30_001E1440 = *(vu0_q *)&D_001A4BE0.v80;
        if (vars->iris_amount > 1.0f) {
            vars->iris_amount = 1.0f;
        } else if (vars->iris_amount < 0.0f) {
            vars->iris_amount = 0.0f;
        }
        if (vars->iris_frames_left < (s32)((f32)vars->iris_duration * 0.5f)) {
            vec_sub_ba(&offset, &D_L30_001E1450, &vars->iris_point);
            y = D_001A4BE0.v80.y;
            func_0038CE20(&offset, &offset,
                fabs_asm(D_L30_001DF800[vars->i44].v30.y - y + D_L30_001DDB08) /
                fabs_asm(vars->iris_point.y - y + D_L30_001DDB08));
            vec_add_ba(&D_L30_001E1450, &D_L30_001DF800[vars->i44].v30, &offset);
            vars->iris_point = D_L30_001DF800[vars->i44].v30;
            if (vars->first_event == 1) {
                vars->first_event = 2;
                func_L01_00456230(&D_L30_001DF71C[vars->iC], 1);
                D_00142660[0x77] |= 2;
            }
            if (vars->second_event == 1) {
                vars->second_event = 2;
                func_L01_00456230(&D_L30_001DF71C[vars->i10], 1);
                D_00142660[0x77] |= 4;
            }
            D_001A4BE0.v80 = D_L30_001DF800[vars->i40].v30;
        }
    } else if (vars->first_event == 2 || vars->second_event == 2) {
        if (vars->iris_frames_left >= 3) {
            func_L01_00404A10(func_L30_00358A18, controller);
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
