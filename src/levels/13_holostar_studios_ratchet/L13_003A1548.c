#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L13_003A1548 */
/* f78 is signed: a u32 store of 0xFFFF0000 stays a zero-extended constant that gcc never puts in a delay slot */
typedef struct { u8 p0[0x78]; s32 f78; u8 p7C[0x84]; } E_3A1548;
typedef struct { vu0_v4 v[8]; } Mat_3A1548;
typedef struct {
    s32 m0; f32 f4; s32 m8; s32 mC; s32 m10; f32 f14; f32 f18; f32 f1C;
    vu0_v4 v20; vu0_v4 v30; vu0_v4 v40; vu0_v4 v50;
    f32 f60; f32 f64; f32 f68; f32 f6C; f32 f70; s32 m74;
} P_3A1548;
typedef struct {
    u8 p0[0x20]; u8 b20; u8 p21[0xF]; u8 b30; u8 p31; s16 h32; u8 p34[0x68 - 0x34];
    P_3A1548 *p68; u8 p6C[0x96 - 0x6C]; u16 h96;
} O_3A1548;
extern u8 D_001A4C60[];
extern u8 D_001A4BE0[];
extern E_3A1548 *D_L13_001DF59C;
extern Mat_3A1548 *D_L13_001DF680;
extern s32 D_001D545C;
__asm__(".extern D_L13_001DE2FC, 4");
extern f32 D_L13_001DE2FC;
extern s32 func_L01_00456500(void *, s32);
extern void func_L13_003D2690(s32, s32, s32);
extern void func_003C2880(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_L13_0044DB78(void *, s32, void *, f32);
extern void func_L13_004429F0(void *, s32, void *, f32);
extern void func_L01_00463218(void *, s32, s32);
/* Update of a particle emitter filling a box (the cuboid at pvar +0x10): every 11th frame it
   drops particles on a jittered grid. Stepping on its button moby toggles between two particle
   kinds and recolors the button. */
void func_L13_003A1548(O_3A1548 *moby) {
    P_3A1548 *vars = moby->p68;
    Mat_3A1548 box;
    vu0_v4 axis, t90, ta0, tb0, tc0, td0;
    f32 across, along, speed;
    E_3A1548 *button, *first_button;
    s32 button_index, linked_button;

    if (vars->m74 != -1 && moby->b20 != 0 && func_L01_00456500(D_001A4C60, vars->m74) == 0) {
        return;
    }
    switch (moby->b20) {
    case 0:
        moby->b30 = 0xFF;
        moby->h32 = 0x40;
        vars->f70 = vars->f4;
        button_index = vars->m8;
        if (button_index != -1) {
            first_button = D_L13_001DF59C + button_index;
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
        if (D_001D545C == 0xD) {
            func_L13_003D2690(2, vars->m0, 0);
        }
        if (vars->m10 == -1) {
            func_003C2880(moby);
            return;
        }
        box = D_L13_001DF680[vars->m10];
        qzero(&axis);
        axis.x = 1.0f;
        func_0038D000(&vars->v20, &axis, &box);
        vars->f14 = func_0038CEA8(&vars->v20) * 2.0f;
        qzero(&axis);
        axis.y = 1.0f;
        func_0038D000(&vars->v30, &axis, &box);
        vars->f18 = func_0038CEA8(&vars->v30) * 2.0f;
        qzero(&axis);
        axis.z = 1.0f;
        func_0038D000(&vars->v40, &axis, &box);
        vars->f1C = func_0038CEA8(&vars->v40) * 2.0f;
        vec_add_ab(&vars->v50, &box.v[3], &vars->v40);
        func_0038CF68(&t90, &vars->v30, -func_0038CEA8(&vars->v30));
        vec_add_ab(&vars->v50, &vars->v50, &t90);
        func_0038CF68(&ta0, &vars->v20, -func_0038CEA8(&vars->v20));
        vec_add_ab(&vars->v50, &vars->v50, &ta0);
        func_L01_004450F0(moby, 1, -1);
    case 1:
        linked_button = vars->m8;
        if (linked_button != -1) {
            u8 *cam = D_001A4BE0;
            button = *(E_3A1548 **)(cam + 0x35C);
            if (button == D_L13_001DF59C + linked_button && *(s32 *)(cam + 0x360) != 0) {
                if (vars->mC == 0) {
                    vars->mC = 1;
                    if (vars->m0 == 0) {
                        vars->m0 = 1;
                        button->f78 = 0xFFFF0000;
                    } else {
                        vars->m0 = 0;
                        button->f78 = 0xFF00FF00;
                    }
                    if (D_001D545C == 0xD) {
                        func_L13_003D2690(2, vars->m0, 0);
                    }
                }
            } else if (vars->mC != 0) {
                vars->mC = 0;
            }
        }
        if (moby->h96 >= 11) {
            box = D_L13_001DF680[vars->m10];
            func_0038CF68(&axis, &vars->v40, -1.0f);
            along = 0.0f;
            vars->f4 = D_L13_001DE2FC;
            if (along < vars->f14) {
                do {
                    *(vu0_q *)&t90 = *(vu0_q *)&vars->v50;
                    func_0038CF68(&ta0, &vars->v20, along);
                    across = 0.0f;
                    vec_add_ab(&t90, &t90, &ta0);
                    if (across < vars->f18) {
                        do {
                            *(vu0_q *)&tc0 = *(vu0_q *)&t90;
                            func_0038CF68(&tb0, &vars->v30, across);
                            vec_add_ab(&tc0, &tc0, &tb0);
                            tc0.x += func_003824E0(0.0f, 1.0f / vars->f4);
                            tc0.y += func_003824E0(0.0f, 1.0f / vars->f4);
                            if (vars->m0 != 0) {
                                speed = func_003824E0(vars->f68, vars->f6C);
                                func_0038CF68(&td0, &axis, speed);
                                func_L13_0044DB78(&tc0, 0, &td0, box.v[3].z - vars->f1C * 0.5f);
                            } else {
                                speed = func_003824E0(vars->f60, vars->f64);
                                func_0038CF68(&td0, &axis, speed);
                                func_L13_004429F0(&tc0, 1, &td0, box.v[3].z - vars->f1C * 0.5f);
                            }
                            if (vars->m0 == 0) {
                                if (((s32)across) & 1) {
                                    tc0.z -= vars->f1C;
                                    tc0.y += func_003824E0(-1.0f, 1.0f);
                                    tc0.y += func_003824E0(-1.0f, 1.0f);
                                    func_L01_00463218(&tc0, func_00382498(0x40, 0x88), 0);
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
