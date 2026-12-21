#include "common.h"

/* localdecomp:start func_L41_00414A10 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00414A10;

typedef struct {
    u8 pad0[0x70];
    s32 x70[5];
    u8 pad84_[0x84 - 0x84];
    s32 x84;
    u8 pad88[0x90 - 0x88];
    s32 x90;
    u8 pad94[0x98 - 0x94];
    s32 x98;
    u8 pad9C[0xA0 - 0x9C];
    s32 xA0;
    s32 xA4[5];
    u8 padB8[0xBC - 0xB8];
    s32 xBC;
} P_00414A10;

typedef struct {
    u8 pad0[0x10];
    V_00414A10 x10;
    u8 x20;
    u8 pad21[0x30 - 0x21];
    u8 x30;
    u8 pad31[0x68 - 0x31];
    P_00414A10 *x68;
} A_00414A10;

typedef struct {
    u8 pad[0x100];
} M_00414A10;

typedef struct {
    u8 pad[0x168];
    u8 b168;
} G_00414A10;

extern void func_L40_0053D8C8(s32, void *, void *, void *);
extern void func_L40_003EFDE0(void);
extern void func_L40_003EE130(void);
extern void func_L41_003EDA60(void);
extern void func_L39_0061C1E0(M_00414A10 *, s32);
extern s32 func_003D4D00(void *, s32, f32, s32, void *);
extern void func_0038CAD0(s32 *);
extern void func_L41_00414900(s32 *, s32 *);
extern s32 func_L41_004149E0(P_00414A10 *);
extern s32 func_L41_00414980(A_00414A10 *);
extern void func_L41_003ED748(V_00414A10 *, s32, s32, s32 *, s32, s32, s32);
extern s16 *D_L41_0028EB60[];
extern s32 D_L41_00248698;
extern M_00414A10 *D_L41_0024865C;
extern s32 D_L41_0025BAD8 __attribute__((section(".data")));
extern G_00414A10 D_001A5CD0;

/* ranger_bot_spawner_update: update of the squad spawner moby (class 0x109D squads): the first frame registers the unit class callbacks (net_class_register, with ranger_bot_net_think) for each of the 5 slots, puts the spawn mobys of its group into the autoaim table and sets the respawn delay (+0x84, default 30 s).
 * On the host it runs the slot timers, and when a squad is dead, the delay (+0x90) is over and no player is within 3 of the spawner it sends a new squad (ranger_bot_squad_send_create); the delay restarts at the seconds x 50 frames.
 * @param moby the spawner */
void func_L41_00414A10(A_00414A10 *moby) {
    P_00414A10 *vars;
    s32 i;
    s16 *s;
    M_00414A10 *m;
    V_00414A10 tmp;

    moby->x30 = 0xFF;
    vars = moby->x68;
    if (moby->x20 == 0) {
        for (i = 0; i < 5; i++) {
            vars->x70[i] = 0;
            vars->xA4[i] = 0;
            func_L40_0053D8C8(0x109D, func_L40_003EFDE0, func_L40_003EE130, func_L41_003EDA60);
        }
        s = D_L41_0028EB60[vars->xBC];
        while ((vars->xBC & 0xFF) != 0xFF && vars->xBC <= D_L41_00248698 && s != 0
               && (s[-1] >= 0 || s == D_L41_0028EB60[vars->xBC])) {
            m = &D_L41_0024865C[*s & 0x7FFF];
            if (m == 0) break;
            func_L39_0061C1E0(m, -1);
            s++;
        }
        if (vars->x84 <= 0) {
            vars->x84 = 30;
        }
        if (func_003D4D00(&moby->x10, 1, 3.0f, 0, 0)) {
            vars->x98 = D_L41_0025BAD8;
        }
        moby->x20 = 1;
    }
    if (D_001A5CD0.b168 != 0) {
        for (i = 0; i < 5; i++) {
            func_L41_00414900(&vars->xA4[i], &vars->x70[i]);
        }
        if (func_L41_004149E0(vars)) {
            func_0038CAD0(&vars->x90);
        }
        if (vars->x90 > 0) return;
        if (!func_L41_00414980(moby)) return;
        if (func_003D4D00(&moby->x10, 1, 3.0f, vars->x98, 0)) return;
        tmp = moby->x10;
        func_L41_003ED748(&tmp, vars->xBC, -1, vars->x70, -1, vars->xA0, -1);
    }
    vars->x90 = (s32)((f32)vars->x84 * 50.0f);
}
/* localdecomp:end func_L41_00414A10 */
