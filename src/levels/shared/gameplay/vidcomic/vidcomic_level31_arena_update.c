#include "common.h"

/* localdecomp:start func_L30_00359058 */
typedef struct {
    u8 pad0[0xC];
    f32 fC;
    u8 pad10[0x10];
} E_00359058;

typedef struct {
    u8 pad0[0x40];
    E_00359058 e[16];
} V_00359058;

typedef struct {
    u8 pad0[0x20];
    u8 type;
    u8 pad21[0x47];
    V_00359058 *vars;
    u8 pad6C[0x94];
} M_00359058;

typedef struct {
    s32 start_moby;
    s32 end_moby;
    s32 camera_moby;
    s32 watched_moby;
    s32 removed_moby;
    u8 pad14[0x2C];
    s32 trigger_cuboid;
    u8 pad44[0x5C];
    s32 timer;
    s32 state;
    s32 iA8;
    s32 iAC;
} P_00359058;

extern u8 D_001A4C60[];
typedef struct {
    u8 pad0[0x80];
    f32 x;
    u8 pad84[0x6C];
    f32 fF0;
    u8 padF4[0xC];
    f32 f100;
    u8 pad104[0x1A34];
    s32 f1B38;
} H_00359058;

extern H_00359058 D_001A4BE0;
extern M_00359058 *D_L30_001DF71C;
extern M_00359058 *D_L30_001DF71C_00359058;
extern s32 D_L30_001DEAB0;
extern s32 func_00382380(void *, s32, s32);
extern void func_L01_00456230(void *, s32);
extern void func_L30_0034CDC0(f32 *, f32 *, f32 *, f32 *, f32);
extern s32 func_0038CAD0(void *);
extern void func_L30_004CF4B0(s32, s32);
extern void func_003C2880(void *);

/* Level 31 event: when the hero enters a cuboid, locks him into the screen for a timed section
   (a warning, then 600 frames) by cancelling movement past the view's edges and re-weighting
   entries in another moby's pvars (probably the camera), then releases him. It also removes one
   moby once another reaches state 0x42. */
void func_L30_00359058(u8 *controller) {
    P_00359058 *vars = *(P_00359058 **)(controller + 0x68);
    f32 view_x[2];

    if (func_00382380(D_001A4C60, vars->trigger_cuboid, 0) && ((D_001A4C60[0x1AB8] ^ 1) & 1) && vars->state == 0) {
        vars->state = 1;
        vars->timer = 0xF0;
        if (vars->start_moby != -1) {
            func_L01_00456230(&D_L30_001DF71C[vars->start_moby], 1);
        }
        D_L30_001DF71C[vars->camera_moby].vars->e[vars->iA8].fC = 1.0f;
        D_L30_001DF71C[vars->camera_moby].vars->e[vars->iAC].fC = 0.0f;
        D_L30_001DF71C[vars->camera_moby].vars->e[8].fC = 0.0f;
        D_L30_001DF71C[vars->camera_moby].vars->e[14].fC = 0.0f;
        D_L30_001DEAB0 = 0;
    }
    if (vars->state == 1) {
        func_L30_0034CDC0(&view_x[0], &view_x[1], 0, 0, 0.9f);
        if (D_001A4BE0.x < view_x[0] || view_x[1] < D_001A4BE0.x) {
            D_001A4BE0.f100 -= D_001A4BE0.fF0;
        }
        if (func_0038CAD0(&vars->timer)) {
            vars->state = 2;
            vars->timer = 600;
            if (vars->end_moby != -1) {
                func_L01_00456230(&D_L30_001DF71C[vars->end_moby], 1);
            }
            func_L30_004CF4B0(0x9A, 1);
        }
    }
    if (vars->state == 2) {
        func_L30_0034CDC0(&view_x[0], &view_x[1], 0, 0, 0.9f);
        if (D_001A4BE0.x < view_x[0] || view_x[1] < D_001A4BE0.x) {
            D_001A4BE0.f100 -= D_001A4BE0.fF0;
        }
        if (func_0038CAD0(&vars->timer)) {
            D_L30_001DF71C[vars->camera_moby].vars->e[vars->iA8].fC = 0.0f;
            D_L30_001DF71C[vars->camera_moby].vars->e[vars->iAC].fC = 1.0f;
            D_L30_001DF71C[vars->camera_moby].vars->e[8].fC = 1.0f;
            D_L30_001DF71C[vars->camera_moby].vars->e[14].fC = 1.0f;
            D_L30_001DEAB0 = 1;
            vars->state = 0;
            D_001A4BE0.f1B38 |= 1;
        }
    }
    if (vars->watched_moby != 0 && D_L30_001DF71C_00359058[vars->watched_moby].type == 0x42) {
        if (vars->removed_moby != 0 && D_L30_001DF71C_00359058[vars->removed_moby].type < 0xFD) {
            func_003C2880(&D_L30_001DF71C_00359058[vars->removed_moby]);
        }
    }
}
/* localdecomp:end func_L30_00359058 */
