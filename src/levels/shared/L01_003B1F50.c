#include "common.h"

/* localdecomp:start func_L01_003B1F50 */
typedef struct {
    u8 p0[0x1C];
    s32 (*f1C)(void);
    u8 p20[0xC];
    void (*f2C)(void *, f32);
    s32 (*f30)(s32);
    s32 (*f34)(void);
    s32 (*f38)(void);
    s32 (*f3C)(s32);
    s32 (*f40)(void);
} V_003B0780;

typedef struct {
    u8 p0[0x10];
    s32 w10;
    u8 p14[0x18];
    f32 f2C;
    s32 w30;
    s32 w34;
    u8 p38[4];
    s32 w3C;
    u8 p40[0x10];
    u8 b50;
    u8 p51[0x13];
    s32 w64;
} P_003B0780;

typedef struct {
    u8 p0[0x20];
    u8 state;
    u8 p21[0x13];
    u16 h34;
    u8 p36[0x32];
    P_003B0780 *p68;
} M_003B0780;

extern u8 *D_L01_001E001C_3B1F50;
__asm__(".extern D_L01_001E001C_3B1F50, 4");
extern f32 D_L01_001DF950;
__asm__(".extern D_L01_001DF950, 16");
extern u8 D_001A4BE0[];
/* Returns the address of the hero's data block. */
static __inline__ u8 *hero_base(void) {
    return D_001A4BE0;
}

extern void func_L01_003B2688(void *, void *);
extern void func_L01_003B2AA0(void *, void *);
extern void func_L01_003B2DE8(void *, void *);
extern s32 func_0038CAD0(void *);
extern V_003B0780 *func_L01_0043B548(s32, s32);
extern s32 func_L01_00327408(void);
extern void func_L01_00456230(void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004BA800(void);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_00511A98(void);

/* Update of a challenge terminal: runs the confirmation, loading and fade states that lead into
   the challenge, using the class 0x19E1 interface, and drives the screen fade from a frame
   timer. */
void func_L01_003B1F50(M_003B0780 *moby) {
    P_003B0780 *vars;
    V_003B0780 *iface;
    s32 scene_id;
    u8 *linked_moby;

    vars = moby->p68;
    if (moby->state == 0) {
        func_L01_003B2688(moby, vars);
    }
    switch (moby->state) {
    case 1:
        moby->h34 |= 2;
        break;
    case 2:
        if (vars->w64 != 0) {
            if (func_0038CAD0(&vars->w64)) {
                D_L01_001DF950 = 0.0f;
            } else {
                D_L01_001DF950 = (f32)vars->w64 / 17.0f * 1.1f;
            }
        }
        iface = func_L01_0043B548(0x19E1, 0x6C);
        if (!iface->f38()) {
            return;
        }
        if (!func_L01_00327408() && vars->w3C != -1) {
            linked_moby = D_L01_001E001C_3B1F50 + (vars->w3C << 8);
            linked_moby[0x30] = 0xFF;
            *(u16 *)(linked_moby + 0x34) &= 0xFFFD;
            func_L01_00456230(linked_moby, 1);
            func_L01_004450F0(moby, 4, -1);
            D_L01_001DF950 = 2.0f;
            break;
        }
        scene_id = -2;
        if (vars->w30 != 0) {
            scene_id = -3;
            if (vars->b50 == 0) {
                scene_id = vars->w34;
            }
        }
        if (scene_id == -3 || iface->f30(scene_id)) {
            func_L01_003B2AA0(moby, vars);
            return;
        }
        if (iface->f3C(scene_id)) {
            D_L01_001DF950 = 2.0f;
            vars->w64 = 0x11;
            func_L01_004450F0(moby, 3, -1);
            return;
        }
        func_L01_003B2AA0(moby, vars);
        return;
    case 3:
        if (vars->w64 != 0) {
            if (func_0038CAD0(&vars->w64)) {
                D_L01_001DF950 = 0.0f;
            } else {
                D_L01_001DF950 = (f32)vars->w64 / 17.0f * 1.1f;
            }
        }
        if (func_L01_0043B548(0x19E1, 0x6C)->f40()) {
            D_L01_001DF950 = 2.0f;
            func_L01_003B2AA0(moby, vars);
            return;
        }
        break;
    case 4:
        if (func_L01_004BA800()) {
            return;
        }
        D_L01_001DF950 = 2.0f;
        if (func_L01_00327408()) {
            scene_id = -2;
            if (vars->w30 != 0) {
                scene_id = -3;
                if (vars->b50 == 0) {
                    scene_id = vars->w34;
                }
            }
            iface = func_L01_0043B548(0x19E1, 0x6C);
            if (!iface->f30(scene_id)) {
                if (iface->f34()) {
                    vars->w64 = 0x11;
                    func_L01_004450F0(moby, 2, -1);
                    return;
                }
            }
        }
        func_L01_003B2AA0(moby, vars);
        return;
    case 5:
        if (func_L01_004561B8(moby)) {
            vars->w64 = 0x11;
        }
        iface = func_L01_0043B548(0x19E1, 0x6C);
        if (*(s32 *)(hero_base() + 0x25C4) != 0xB0 && iface->f1C() && !func_L01_00511A98()) {
            iface->f2C(0, -100.0f);
        }
        if (func_0038CAD0(&vars->w64)) {
            D_L01_001DF950 = 0.0f;
            if (*(s32 *)(hero_base() + 0x25C4) != 0xB0 && iface->f1C()) {
                func_L01_004450F0(moby, 6, -1);
            } else {
                func_L01_004450F0(moby, 9, -1);
            }
            return;
        }
        D_L01_001DF950 = (f32)vars->w64 / 17.0f * 1.1f;
        break;
    case 6:
        if (func_L01_004561B8(moby)) {
            vars->w64 = 0x32;
        }
        if (!func_L01_00511A98()) {
            func_L01_0043B548(0x19E1, 0x6C)->f2C(0, -100.0f);
        }
        if (func_0038CAD0(&vars->w64)) {
            func_L01_0043B548(0x19E1, 0x6C)->f2C(0, vars->f2C);
            func_L01_004450F0(moby, 9, -1);
            return;
        }
        break;
    case 7:
        if (func_L01_004561B8(moby)) {
            vars->w64 = 0x11;
        }
        if (vars->w10 == -1) {
            iface = func_L01_0043B548(0x19E1, 0x6C);
            if (iface->f1C() && !func_L01_00511A98()) {
                iface->f2C(0, -100.0f);
            }
        }
        if (func_0038CAD0(&vars->w64)) {
            D_L01_001DF950 = 0.0f;
            iface = func_L01_0043B548(0x19E1, 0x6C);
            if (vars->w10 == -1 && iface->f1C()) {
                func_L01_004450F0(moby, 8, -1);
            } else {
                func_L01_004450F0(moby, 9, -1);
            }
            func_L01_003B2DE8(moby, vars);
            return;
        }
        D_L01_001DF950 = (f32)vars->w64 / 17.0f * 1.1f;
        break;
    case 8:
        if (func_L01_004561B8(moby)) {
            vars->w64 = 0x32;
        }
        if (!func_L01_00511A98()) {
            func_L01_0043B548(0x19E1, 0x6C)->f2C(0, -100.0f);
        }
        if (!func_0038CAD0(&vars->w64)) {
            return;
        }
        if (vars->w30 == 0 || vars->f2C != 0.0f) {
            func_L01_0043B548(0x19E1, 0x6C)->f2C(0, vars->f2C);
        }
        func_L01_004450F0(moby, 9, -1);
        return;
    case 11:
        if (func_L01_004561B8(moby)) {
            vars->w64 = 0x11;
        }
        iface = func_L01_0043B548(0x19E1, 0x6C);
        if (*(s32 *)(hero_base() + 0x25C4) != 0xB0 && iface->f1C() && !func_L01_00511A98()) {
            iface->f2C(0, -100.0f);
        }
        if (func_0038CAD0(&vars->w64)) {
            D_L01_001DF950 = 0.0f;
            if (*(s32 *)(hero_base() + 0x25C4) != 0xB0 && iface->f1C()) {
                func_L01_004450F0(moby, 0xC, -1);
            } else {
                func_L01_004450F0(moby, 0xA, -1);
            }
            return;
        }
        D_L01_001DF950 = (f32)vars->w64 / 17.0f * 1.1f;
        break;
    case 12:
        if (func_L01_004561B8(moby)) {
            vars->w64 = 0x32;
        }
        if (!func_L01_00511A98()) {
            func_L01_0043B548(0x19E1, 0x6C)->f2C(0, -100.0f);
        }
        if (func_0038CAD0(&vars->w64)) {
            func_L01_0043B548(0x19E1, 0x6C)->f2C(D_001A4BE0, vars->f2C);
            func_L01_004450F0(moby, 0xA, -1);
            return;
        }
        break;
    }
}
/* localdecomp:end func_L01_003B1F50 */
