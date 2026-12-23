#include "common.h"

/* localdecomp:start func_L01_0033C520 */
#include "vu0.h"
typedef struct Obj_33C520 Obj_33C520;
typedef struct Aux_33C520 Aux_33C520;
struct Aux_33C520 {
    u8 pad0[0xD0];
    Obj_33C520 *above;
    Obj_33C520 *below;
    u8 padd8[4];
    s32 flags;
    u8 pade0[0x1A];
    u8 bfa;
    u8 padfb[0x25];
    void *platform;
};
struct Obj_33C520 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x13];
    u16 mode_flags;
    u8 pad36[0x32];
    Aux_33C520 *aux;
    u8 pad6C[0x2C];
    s32 w98;
    u8 pad9C[0xE];
    s16 oclass;
    u8 padAC[0x10];
    u8 bbc;
    u8 padBD[0x23];
    vu0_v4 up_axis;
};
typedef struct {
    u8 pad0[0x234];
    s32 w234;
} Hero_33C520;
typedef struct {
    u8 pad0[0x40];
    s16 h40;
    u8 pad42[0x36];
    s32 w78;
} Cam_33C520;
typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 w28;
    s32 w2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 w48;
} Shake_33C520;
extern Hero_33C520 D_001A4BE0;
extern vu0_v4 D_L01_001E29C0;
extern Shake_33C520 D_L01_001E2A40;
extern Cam_33C520 D_00142660;
extern Obj_33C520 *D_001A71A0[];
extern u16 D_001A8A6C[];
extern s32 D_L01_001DAFEC;
extern s32 D_L01_001DFB40;
extern s32 D_L01_001DFF40;
extern s32 D_L01_001E1894;
extern s32 D_L01_001E1898;
extern s32 D_L01_001DCFAC;
__asm__(".extern D_L01_001DCFAC, 4");
extern s32 D_L01_001DCFB0;
__asm__(".extern D_L01_001DCFB0, 4");
extern void func_L01_0033C4B8(void *);
extern void func_L01_004AAC98(s32, s32, Obj_33C520 *, s32);
extern s32 func_003A52A0(s32, s32, Obj_33C520 *);
extern s32 func_003C4B50(void *);
extern u8 *func_L01_004653B8(void *, s32, s32, f32, f32, f32, f32, f32);
extern f32 func_L01_00448248(s32 *, s32, s32);
extern void func_L01_0044C870(Obj_33C520 *, void *, void *, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void *func_L01_003303B8(void *pos, s32 notify, s32 w20, s32 w24, s32 w28, s32 w2C, s16 h32, s16 h30,
                        f32 scale, f32 last, f32 f6C, f32 f68,
                        s16 h18, s16 h1C, s16 h1A, s16 h1E, s16 h16, s16 h3C, s32 w64, s32 owner,
                        s32 u0, s32 u1, s32 u2, s32 u3, s32 u4, s32 u5,
                        s32 w58, s32 w5C, s32 w60, s16 h36);
extern u8 *func_L01_00349998(s32, void *, void *, f32, s32);
extern void func_L01_00425A08(s32);
extern void func_L01_00451F60(s32, s32, s32);
extern void func_L01_0041A5B0(s32, s32);

/* Breaks a crate: plays its sound, unlinks it from its stack, throws dust and pieces, then hides
   it. If explode is set it also explodes, and class 0x1F8 starts Inferno Mode. breaker, when
   given, is the object that broke it. */
void func_L01_0033C520(Obj_33C520 *crate, s32 explode, Obj_33C520 *breaker) {
    vu0_v4 center;
    vu0_v4 away_dir;
    vu0_v4 offset;
    vu0_v4 to_camera;
    Aux_33C520 *vars;
    Obj_33C520 *stacked;
    vu0_v4 *dust_pos;
    s32 frames_since_break;
    s32 debris_level;
    s32 piece_mask;
    s32 i;

    vars = crate->aux;
    func_L01_0033C4B8(crate);
    if (abs_asm(D_L01_001DFB40 - D_L01_001E1894) >= 2) {
        switch (crate->oclass) {
        case 0x1FA:
            func_L01_004AAC98(0, 0, crate, 0x1F4);
            break;
        case 0x1FF:
            func_L01_004AAC98(1, 0, crate, 0x1FF);
            break;
        default:
            func_003A52A0(0, 0, crate);
            break;
        }
        D_L01_001E1894 = D_L01_001DFB40;
    }
    if (abs_asm(D_L01_001DFB40 - D_L01_001E1898) >= 2) {
        D_L01_001E1898 = D_L01_001DFB40;
    }
    if (vars->above != 0) {
        vars->above->aux->below = vars->below;
        vars->above->aux->flags |= 0x24;
    }
    if (vars->below != 0) {
        func_003C4B50(vars->below->aux->above);
        vars->below->aux->above = vars->above;
        vars->below->aux->flags |= 0x24;
    }
    stacked = crate;
    dust_pos = &center;
    do {
        Aux_33C520 *v = stacked->aux;
        v->flags |= 0x20;
        stacked = v->above;
    } while (stacked != 0);
    *(vu0_q *)&center = *(vu0_q *)&crate->pos;
    center.z += 0.3f;
    func_L01_004653B8(dust_pos, 1, 0x40808080, 0.3f, 1.01f, 1.075f, 0.05f, 50000.0f);
    for (i = 0; i < 5; i++) {
        func_L01_004653B8(&center, 1, 0x40808080, 0.3f, 1.01f, 1.07f, 0.05f, 50000.0f);
    }
    if (breaker != 0) {
        *(vu0_q *)&away_dir = *(vu0_q *)&breaker->pos;
    } else {
        vec_sub_ab(&away_dir, &crate->pos, &D_001A71A0[0]->pos);
    }
    frames_since_break = abs_asm(D_L01_001DFB40 - D_L01_001DCFAC);
    if (frames_since_break >= 0xC9) {
        D_L01_001DCFAC = D_L01_001DFB40;
        D_L01_001DCFB0 = 0;
    } else if (D_L01_001DFB40 != D_L01_001DCFAC) {
        func_L01_00448248(&D_L01_001DCFB0, 0, frames_since_break >> 2);
        D_L01_001DCFAC = D_L01_001DFB40;
    }
    /* Fewer pieces the more have been thrown recently; D_L01_001DCFB0 is that running count,
       decaying over time. */
    if (D_L01_001DFF40 >= 0xFB && D_L01_001DCFB0 < 5) {
        debris_level = 4;
    } else if (D_L01_001DFF40 >= 0xC9 && D_L01_001DCFB0 < 10) {
        debris_level = 3;
    } else if (D_L01_001DFF40 >= 0x97 && D_L01_001DCFB0 < 15) {
        debris_level = 2;
    } else {
        debris_level = 0;
        if (D_L01_001DFF40 >= 0x65) {
            debris_level = D_L01_001DCFB0 < 20;
        }
    }
    if (debris_level != 0) {
        piece_mask = 0;
        D_L01_001DCFB0 = D_L01_001DCFB0 + debris_level;
        switch (crate->oclass) {
        case 0x1F4:
        case 0x1FF:
            switch (debris_level) {
            case 1:
                piece_mask = 1;
                break;
            case 2:
                piece_mask = 5;
                break;
            case 3:
            default:
                piece_mask = 0x25;
                break;
            }
            break;
        case 0x1F5:
        case 0x200:
            piece_mask = (1 << (debris_level - 1)) - 1;
            if (piece_mask >= 0x10) {
                piece_mask = 15;
            }
            break;
        }
        if (piece_mask != 0) {
            qzero(&offset);
            if (vars->platform != 0 && D_L01_001DAFEC == 0) {
                func_L01_0044C870(crate, vars->platform, &crate->pos, &offset);
            }
            func_L01_00451FE0(crate, piece_mask, &offset, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        }
    }
    crate->state = 3;
    crate->bbc = 0xC;
    crate->mode_flags |= 1;
    crate->w98 = 0;
    if (explode != 0) {
        vars->bfa = 1;
        func_0038CF68(&offset, &crate->up_axis, 0.5f);
        vec_add_ab(&offset, &offset, &crate->pos);
        func_L01_003303B8(&offset, 0, 10, 10, 10, 10, 15, 0, 1.0f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 0, 0x1010000, 0,
                          0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    }
    if (crate->oclass != 0x1F8) {
        return;
    }
    vec_sub_ba(&to_camera, &D_L01_001E29C0, &offset);
    func_0038CF68(&to_camera, &to_camera, 1.0f);
    if (D_001A4BE0.w234 == 0) {
        D_00142660.w78 = D_00142660.h40;
        D_00142660.h40 = 4;
    }
    func_L01_00349998((s32)crate, &crate->pos, &to_camera, 5.0f, 1);
    D_L01_001E2A40.f40 = 0.2f;
    D_L01_001E2A40.w48 = 0x4B;
    D_L01_001E2A40.w28 = 0x32;
    D_001A4BE0.w234 = 0x3E8;
    D_L01_001E2A40.f20 = 0.3f;
    D_L01_001E2A40.w2C = 0;
    func_L01_00425A08(1);
    func_L01_00451F60(0x121A, -1, 0);
    if (D_001A8A6C[0] == 0) {
        func_L01_0041A5B0(0x1405, 0x107);
    }
}
/* localdecomp:end func_L01_0033C520 */

LINKER_REMNANT("asm/levels", func_L01_0033CBB8);
