#include "common.h"

/* localdecomp:start func_L24_00356100 */
extern f32 func_L01_00448890(void *, void *, f32, f32, f32, f32, s32);
/* Turns the fighter's yaw toward the side it is attacking: half a turn if the stored direction
   (pvars +0x8E0) is positive, otherwise zero. */
void func_L24_00356100(u8 *moby, u8 *pvars) {
    if (*(s32 *)(pvars + 0x8E0) > 0) {
        *(f32 *)(pvars + 0x8EC) = 3.1415927f;
    } else {
        *(f32 *)(pvars + 0x8EC) = 0.0f;
    }
    func_L01_00448890(moby + 0xF8, pvars + 0x8E8, *(f32 *)(pvars + 0x8EC), 0.31415927f, 0.31415927f, 0.34906587f, 0);
}
/* localdecomp:end func_L24_00356100 */

/* localdecomp:start func_L24_00356168 */
#include "vu0.h"
typedef struct {
    u8 pad[0x1A0];
    u32 held;
    u32 pressed;
} __attribute__((aligned(16))) Pad_00356168;
extern Pad_00356168 D_001CD0C0;
extern s32 D_L24_002CF5B0[];
extern s32 D_L24_001DD574;
/* a button-code sequence: its step and its countdown (func_L24_00358D78 counts it down) */
typedef struct {
    s32 step;
    s32 timer;
} Code_00356168;
extern Code_00356168 D_L24_001E0FF0_00356168;
extern Code_00356168 D_L24_001E1000_00356168;
extern Code_00356168 D_L24_001E1010_00356168;
extern s32 D_L24_001E0FF8;
extern s32 D_L24_001E1008;
extern s32 D_L24_001E1018;
extern s32 func_L24_00357638(u8 *);
extern void func_L02_003FB148(s32, s32, f32);
extern s32 func_L24_00358D20(void *);
extern void func_003C2880(void *);
extern void func_L24_00357BB0(u8 *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_00454370(void *, void *);
extern s32 func_L01_004561B8(void *);
extern f32 func_L01_00448890(void *, void *, f32, f32, f32, f32, s32);
extern s32 func_L01_0044E1B8(void *, f32);
extern void func_L24_00357588(u8 *, s32, s32, s32, f32);
extern void func_L24_00356100(u8 *, u8 *);
extern void func_003C2F58(void *, s32, void *);
extern u8 *func_L01_003B1750(u8 *, void *, void *, s32, s32, s32, s32, f32, f32);
extern f32 func_L01_004395E0(void *);
extern void func_L24_003572D8(u8 *, u8 *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern f32 func_003C41A0(f32 *, f32, void *, f32, f32, f32);
extern void func_L24_00358D78(u8 *);

/* Per-frame update of the player-controlled fighter in a side-view fighting minigame: reads pad
   1 for walking, crouching, jumping, blocking and attacks, detects three motion-input special
   moves, takes hits, and runs the move for the current state. */
void func_L24_00356168(u8 *moby) {
    u8 *pvars;
    f32 jump_pos[4];
    f32 delta[4];
    f32 offset[4];
    f32 axis[4];
    s32 dir;
    s32 crouch;
    s32 knockback;
    u32 pressed;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        func_L24_00357638(moby);
        moby[0x20] = 1;
    }
    if (*(f32 *)(moby + 0x10) < 273.0f) {
        *(f32 *)(moby + 0x10) = 273.0f;
    }
    if (*(f32 *)(moby + 0x10) > 284.0f) {
        *(f32 *)(moby + 0x10) = 284.0f;
    }
    if (D_L24_002CF5B0[0] == 5) {
        dir = 0;
        if ((D_001CD0C0.held & 0x2000)) {
            dir = 1;
        }
        if ((D_001CD0C0.held & 0x8000)) {
            dir = -1;
        }
        crouch = 0;
        if ((D_001CD0C0.held & 0x4000)) {
            crouch = 1;
        }
        func_L02_003FB148(0, 0, *(f32 *)(pvars + 0x30) / (f32)*(s16 *)(pvars + 0x34));
        if (D_L24_001DD574 != 0) {
            func_L24_00357BB0(moby);
            func_L01_004450F0(moby, 1, 0);
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 3);
            }
            *(f32 *)(pvars + 0x30) = (f32)*(s16 *)(pvars + 0x34);
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            *(s16 *)(pvars + 0x198) = 0;
            return;
        }
        if (func_L24_00358D20(moby) != 0) {
            func_003C2880(moby);
            return;
        }
        /* Three motion inputs, each a step counter with a timeout: down, down-left, left,
           square; left, down, left, circle; down, down-right, right, cross. */
        pressed = D_001CD0C0.pressed;
        if (D_L24_001E0FF0_00356168.step == 0) {
            if (pressed & 0x4000) {
                D_L24_001E0FF0_00356168.step = 1;
                D_L24_001E0FF0_00356168.timer = 10;
            }
        } else if (D_L24_001E0FF0_00356168.step == 1) {
            if ((D_001CD0C0.held & 0x4000) && (D_001CD0C0.pressed & 0x8000)) {
                D_L24_001E0FF0_00356168.step = 2;
                D_L24_001E0FF0_00356168.timer = 10;
            }
        } else if (D_L24_001E0FF0_00356168.step == 2) {
            if ((D_001CD0C0.held & 0x8000)) {
                D_L24_001E0FF0_00356168.step = 3;
                D_L24_001E0FF0_00356168.timer = 10;
            }
        }
        if (D_L24_001E0FF0_00356168.step == 3) {
            if ((D_001CD0C0.pressed & 0x0080)) {
                D_L24_001E0FF8 = 1;
                D_L24_001E0FF0_00356168.timer = 8;
            }
        }
        if (D_L24_001E1010_00356168.step == 0) {
            if ((D_001CD0C0.pressed & 0x8000)) {
                D_L24_001E1010_00356168.step = 1;
                D_L24_001E1010_00356168.timer = 10;
            }
        } else if (D_L24_001E1010_00356168.step == 1) {
            if ((D_001CD0C0.held & 0x4000)) {
                D_L24_001E1010_00356168.step = 2;
                D_L24_001E1010_00356168.timer = 10;
            }
        } else if (D_L24_001E1010_00356168.step == 2) {
            if ((D_001CD0C0.held & 0x8000) && !(D_001CD0C0.held & 0x4000)) {
                D_L24_001E1010_00356168.step = 3;
                D_L24_001E1010_00356168.timer = 10;
            }
        }
        if (D_L24_001E1010_00356168.step == 3) {
            if ((D_001CD0C0.pressed & 0x0020)) {
                D_L24_001E1018 = 1;
                D_L24_001E1010_00356168.timer = 8;
            }
        }
        if (D_L24_001E1000_00356168.step == 0) {
            if ((D_001CD0C0.pressed & 0x4000)) {
                D_L24_001E1000_00356168.step = 1;
                D_L24_001E1000_00356168.timer = 10;
            }
        } else if (D_L24_001E1000_00356168.step == 1) {
            if ((D_001CD0C0.held & 0x4000) && (D_001CD0C0.pressed & 0x2000)) {
                D_L24_001E1000_00356168.step = 2;
                D_L24_001E1000_00356168.timer = 10;
            }
        } else if (D_L24_001E1000_00356168.step == 2) {
            if ((D_001CD0C0.held & 0x2000)) {
                D_L24_001E1000_00356168.step = 3;
                D_L24_001E1000_00356168.timer = 10;
            }
        }
        if (D_L24_001E1000_00356168.step == 3) {
            if ((D_001CD0C0.pressed & 0x0040)) {
                D_L24_001E1008 = 1;
                D_L24_001E1000_00356168.timer = 8;
            }
        }
        if (moby[0x95] == 3) {
            knockback = func_L01_00454370(moby, pvars + 0x160);
            if (moby[0x42] == 9 && (moby[0x60] & 2)) {
                D_L24_001DD574 = D_L24_001DD574 + 1;
                func_L24_00357BB0(moby);
                func_L01_004450F0(moby, 1, 0);
                if (moby[0x43] != 0) {
                    func_003C3A10(moby, 0, 0, 3);
                }
                *(f32 *)(pvars + 0x30) = (f32)*(s16 *)(pvars + 0x34);
                *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
                *(s16 *)(pvars + 0x198) = 0;
                return;
            }
            if ((knockback & 2) && *(f32 *)(pvars + 0x30) > 0.0f) {
                func_L01_004450F0(moby, 1, 0);
            }
        }
        switch (moby[0x20]) {
        case 10:
            if (func_L01_004561B8(moby) != 0 && moby[0x43] != 8) {
                func_003C3A10(moby, 8, 0, 2);
            }
        case 9:
            if (dir > 0 && D_L24_001E1000_00356168.timer == 0) {
                *(f32 *)(pvars + 0x8EC) = 3.1415927f;
            } else {
                *(f32 *)(pvars + 0x8EC) = 0.0f;
            }
            *(f32 *)(pvars + 0x1C4) = *(f32 *)(pvars + 0x8EC);
            func_L01_00448890(moby + 0xF8, pvars + 0x8E8, *(f32 *)(pvars + 0x8EC), 0.31415927f, 0.31415927f, 0.34906587f, 0);
            break;
        case 1:
            if (dir > 0 && D_L24_001E1000_00356168.timer == 0) {
                *(f32 *)(pvars + 0x8EC) = 3.1415927f;
            } else {
                *(f32 *)(pvars + 0x8EC) = 0.0f;
            }
            func_L01_00448890(moby + 0xF8, pvars + 0x8E8, *(f32 *)(pvars + 0x8EC), 0.31415927f, 0.31415927f, 0.34906587f, 0);
            if (dir != 0 && D_L24_001E0FF0_00356168.timer == 0 && D_L24_001E1000_00356168.timer == 0) {
                if (crouch) {
                    *(f32 *)(moby + 0x48) = 1.0f;
                    if (moby[0x43] != 3) {
                        func_003C3A10(moby, 3, 0, 5);
                    }
                    *(f32 *)(moby + 0x10) -= (f32)dir * 0.080000006f;
                } else {
                    if (moby[0x43] != 2) {
                        func_003C3A10(moby, 2, 0, 5);
                    }
                    *(f32 *)(moby + 0x10) -= (f32)dir * 0.20000002f;
                }
            } else if (!crouch) {
                if (moby[0x43] != 0) {
                    func_003C3A10(moby, 0, 0, 5);
                }
            }
            if (crouch && dir == 0) {
                if (moby[0x42] == 3) {
                    *(f32 *)(moby + 0x48) = 0.0f;
                }
                if (moby[0x43] != 3) {
                    func_003C3A10(moby, 3, 0, 5);
                }
            }
            if ((D_001CD0C0.pressed & 0x0020)) {
                *(s32 *)(pvars + 0x8E0) = dir;
                if (moby[0x43] != 4) {
                    func_003C3A10(moby, 4, 10, 2);
                }
                func_L01_004450F0(moby, 4, -1);
            } else if ((D_001CD0C0.pressed & 0x0080)) {
                *(s32 *)(pvars + 0x8E0) = dir;
                if (moby[0x43] != 7) {
                    func_003C3A10(moby, 7, 10, 2);
                }
                func_L01_004450F0(moby, 4, -1);
            } else if ((D_001CD0C0.pressed & 0x0040)) {
                *(s32 *)(pvars + 0x8E0) = dir;
                if (moby[0x43] != 11) {
                    func_003C3A10(moby, 11, 8, 2);
                }
                func_L01_004450F0(moby, 4, -1);
            } else if ((D_001CD0C0.pressed & 0x0010)) {
                *(s32 *)(pvars + 0x8E0) = dir;
                if (moby[0x43] != 5) {
                    func_003C3A10(moby, 5, 10, 2);
                }
                func_L01_004450F0(moby, 8, -1);
            }
            if ((D_001CD0C0.held & 0x1000)) {
                *(s32 *)(pvars + 0x8E0) = dir;
                *(s32 *)(pvars + 0x8DC) = 0;
                func_L01_004450F0(moby, 2, -1);
                if (moby[0x43] != 1) {
                    func_003C3A10(moby, 1, 7, 2);
                }
            }
            if (D_L24_001E0FF8 != 0) {
                func_L01_004450F0(moby, 5, -1);
                if (moby[0x43] != 6) {
                    func_003C3A10(moby, 6, 10, 2);
                }
            }
            if (D_L24_001E1008 != 0) {
                func_L01_004450F0(moby, 6, -1);
                if (moby[0x43] != 11) {
                    func_003C3A10(moby, 11, 8, 2);
                }
            }
            if (D_L24_001E1018 != 0) {
                func_L01_004450F0(moby, 7, -1);
                if (moby[0x43] != 10) {
                    func_003C3A10(moby, 10, 7, 2);
                }
            }
            break;
        case 6:
            if (*(s32 *)(pvars + 0x8E0) > 0) {
                *(f32 *)(pvars + 0x8EC) = 3.1415927f;
            } else {
                *(f32 *)(pvars + 0x8EC) = 0.0f;
            }
            if (func_L01_0044E1B8(moby, 19.0f) != 0 && moby[0x42] == 11 && *(u16 *)(moby + 0x96) < 50) {
                func_003C3A10(moby, 11, 12, 5);
            }
            func_L24_00357588(moby, (s32)pvars, 8, 11, 0.3f);
            *(f32 *)(moby + 0x10) += 0.053333338f;
            *(f32 *)(moby + 0x48) = 1.75f;
            if (func_L01_0044E1B8(moby, 30.0f) != 0) {
                *(f32 *)(moby + 0x48) = 1.0f;
                if (moby[0x43] != 0) {
                    func_003C3A10(moby, 0, 0, 8);
                }
                func_L01_004450F0(moby, 1, -1);
            }
            break;
        case 5:
            func_L24_00356100(moby, pvars);
            if (func_L01_0044E1B8(moby, 17.0f) != 0 && moby[0x42] == 6) {
                *(vu0_q *)jump_pos = *(vu0_q *)(moby + 0xC0);
                func_003C2F58(moby, 4, delta);
                func_L01_003B1750(moby, delta, jump_pos, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, 4.0f, 0.65f);
            }
            if (func_L01_0044E1B8(moby, 35.0f) != 0) {
                if (moby[0x43] != 0) {
                    func_003C3A10(moby, 0, 0, 8);
                }
                func_L01_004450F0(moby, 1, -1);
            }
            break;
        case 8:
            func_L24_00356100(moby, pvars);
            if (func_L01_0044E1B8(moby, 30.0f) != 0) {
                if (moby[0x43] != 0) {
                    func_003C3A10(moby, 0, 0, 8);
                }
                func_L01_004450F0(moby, 1, -1);
            }
            break;
        case 4:
            func_L24_00356100(moby, pvars);
            if (moby[0x60] & 2) {
                if (moby[0x43] != 0) {
                    func_003C3A10(moby, 0, 0, 8);
                }
                func_L01_004450F0(moby, 1, -1);
            }
            if (moby[0x42] == 11) {
                func_L24_00357588(moby, (s32)pvars, 8, 11, 0.3f);
                if (func_L01_0044E1B8(moby, 30.0f) != 0) {
                    if (moby[0x43] != 0) {
                        func_003C3A10(moby, 0, 0, 8);
                    }
                    func_L01_004450F0(moby, 1, -1);
                }
            } else if (moby[0x42] == 7) {
                f32 t = func_L01_004395E0(moby);
                if (t > 14.0f && t < 18.0f) {
                    func_L24_00357588(moby, (s32)pvars, 4, 11, 0.25f);
                }
                if (func_L01_0044E1B8(moby, 30.0f) != 0) {
                    if (moby[0x43] != 0) {
                        func_003C3A10(moby, 0, 0, 8);
                    }
                    func_L01_004450F0(moby, 1, -1);
                }
            } else if (moby[0x42] == 4) {
                func_L24_003572D8(moby, pvars);
                if (func_L01_0044E1B8(moby, 35.0f) != 0) {
                    if (moby[0x43] != 0) {
                        func_003C3A10(moby, 0, 0, 8);
                    }
                    func_L01_004450F0(moby, 1, -1);
                }
            }
            break;
        case 2:
            func_L24_00356100(moby, pvars);
            if (dir != 0) {
                *(f32 *)(moby + 0x10) -= (f32)dir * 0.21000001f;
            }
            if (moby[0x42] == 1 || moby[0x43] == 10) {
                f32 f = func_L01_004395E0(moby);
                if (f > 8.0f && f < 24.0f) {
                    axis[0] = 1.0f;
                    axis[2] = 0.0f;
                    axis[1] = 0.0f;
                    func_0038CF68(offset, axis, (f32)*(s32 *)(pvars + 0x8E0) * -0.09375f);
                    vec_add_ba(jump_pos, moby + 0x10, offset);
                }
                if (f > 8.0f && f < 16.0f) {
                    func_003C41A0(&jump_pos[2], func_003C3D30(moby + 0x10, 0, 0, 0.5f) + 3.5f, pvars + 0x8B4, 0.41666669f, 0.20833334f, 0.4375f);
                }
                if (f == 16.0f) {
                    *(f32 *)(pvars + 0x8B4) = 0.0f;
                    if (*(s32 *)(pvars + 0x8DC) != 0 && moby[0x43] != 10) {
                        func_003C3A10(moby, 10, 16, 0);
                    }
                }
                if (f > 16.0f && f < 24.0f) {
                    func_003C41A0(&jump_pos[2], func_003C3D30(moby + 0x10, 0, 0, 0.5f), pvars + 0x8B4, 0.036458332f, 0.21875f, 0.4375f);
                }
                if (f > 8.0f && f < 24.0f) {
                    vec_sub_ab(delta, jump_pos, moby + 0x10);
                    *(vu0_q *)(moby + 0x10) = *(vu0_q *)jump_pos;
                }
                if (moby[0x42] == 1 && func_L01_0044E1B8(moby, 26.0f) != 0) {
                    if (moby[0x43] != 0) {
                        func_003C3A10(moby, 0, 0, 8);
                    }
                    func_L01_004450F0(moby, 1, -1);
                } else if (moby[0x42] == 10 && func_L01_0044E1B8(moby, 30.0f) != 0) {
                    if (moby[0x43] != 0) {
                        func_003C3A10(moby, 0, 0, 8);
                    }
                    func_L01_004450F0(moby, 1, -1);
                }
            }
            break;
        case 7:
            func_L24_00356100(moby, pvars);
            func_L24_003572D8(moby, pvars);
            if (moby[0x42] == 1 || moby[0x43] == 10) {
                f32 f = func_L01_004395E0(moby);
                if (f > 8.0f && f < 24.0f) {
                    f32 z = 0.0f;
                    axis[0] = 1.0f;
                    axis[2] = z;
                    axis[1] = z;
                    func_0038CF68(offset, axis, z);
                    vec_add_ba(jump_pos, moby + 0x10, offset);
                }
                if (f > 8.0f && f < 16.0f) {
                    func_003C41A0(&jump_pos[2], func_003C3D30(moby + 0x10, 0, 0, 0.5f) + 3.5f, pvars + 0x8B4, 0.41666669f, 0.20833334f, 0.4375f);
                }
                if (f == 16.0f) {
                    *(f32 *)(pvars + 0x8B4) = 0.0f;
                    if (*(s32 *)(pvars + 0x8DC) != 0 && moby[0x43] != 10) {
                        func_003C3A10(moby, 10, 16, 0);
                    }
                }
                if (f > 16.0f && f < 24.0f) {
                    func_003C41A0(&jump_pos[2], func_003C3D30(moby + 0x10, 0, 0, 0.5f), pvars + 0x8B4, 0.036458332f, 0.21875f, 0.4375f);
                }
                if (f > 8.0f && f < 24.0f) {
                    vec_sub_ab(delta, jump_pos, moby + 0x10);
                    *(vu0_q *)(moby + 0x10) = *(vu0_q *)jump_pos;
                }
                if (moby[0x42] == 1 && func_L01_0044E1B8(moby, 26.0f) != 0) {
                    if (moby[0x43] != 0) {
                        func_003C3A10(moby, 0, 0, 8);
                    }
                    func_L01_004450F0(moby, 1, -1);
                } else if (moby[0x42] == 10 && func_L01_0044E1B8(moby, 30.0f) != 0) {
                    if (moby[0x43] != 0) {
                        func_003C3A10(moby, 0, 0, 8);
                    }
                    func_L01_004450F0(moby, 1, -1);
                }
            }
            break;
        }
    }
    func_L24_00358D78(moby);
}
/* localdecomp:end func_L24_00356168 */

/* localdecomp:start func_L24_003572D8 */
#include "vu0.h"
extern void func_003C2F58(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern void func_L01_0044C280(void *, void *, void *, s32, f32);
__asm__(".extern D_L24_001DD594, 4");
extern s32 D_L24_001DD594;

/* Sweeps the fighter's weapon for hits: casts collision lines carrying damage from joint 0 to
   joint 1, to four directions blended toward the previous trail point, and to that trail point. */
void func_L24_003572D8(u8 *moby, u8 *pvars) {
    f32 base[4];
    f32 tip[4];
    f32 push[4];
    u8 damage_info[0x30];
    f32 to_tip[4];
    f32 out[4];
    f32 to_prev[4];
    s32 prev_index;
    s32 trail_length;
    s32 t;

    func_003C2F58(moby, 0, base);
    func_003C2F58(moby, 1, tip);
    trail_length = D_L24_001DD594;
    t = trail_length - 2;
    prev_index = (*(s32 *)(pvars + 0x8B0) + t) % trail_length;
    vec_sub_ab(push, pvars + 0x2A0 + *(s32 *)(pvars + 0x8B0) * 16, pvars + 0x2A0 + prev_index * 16);
    func_0038CF68(push, push, 2.5f);
    push[2] = 1.0f;
    push[3] = 5627.9248f;
    func_L01_00446760(damage_info, moby, 0x10000, 10.0f, push);
    damage_info[0x18] = 0;
    damage_info[0x19] = 1;
    *(u16 *)(damage_info + 0x1A) = *(u16 *)(moby + 0xAA);
    func_003D3CB0(base, tip, 9, moby, damage_info);
    vec_sub_ab(to_prev, pvars + 0x2A0 + prev_index * 16, moby + 0x10);
    vec_sub_ab(to_tip, tip, moby + 0x10);
    func_L01_0044C280(out, to_prev, to_tip, 0, 0.2f);
    vec_add_ab(out, out, moby + 0x10);
    func_003D3CB0(base, out, 9, moby, damage_info);
    func_L01_0044C280(out, to_prev, to_tip, 0, 0.4f);
    vec_add_ab(out, out, moby + 0x10);
    func_003D3CB0(base, out, 9, moby, damage_info);
    func_L01_0044C280(out, to_prev, to_tip, 0, 0.6f);
    vec_add_ab(out, out, moby + 0x10);
    func_003D3CB0(base, out, 9, moby, damage_info);
    func_L01_0044C280(out, to_prev, to_tip, 0, 0.8f);
    vec_add_ba(out, out, moby + 0x10);
    func_003D3CB0(base, out, 9, moby, damage_info);
    func_003D3CB0(base, pvars + 0x2A0 + prev_index * 16, 9, moby, damage_info);
}
/* localdecomp:end func_L24_003572D8 */

/* localdecomp:start func_L24_00357588 */
extern void func_003C2F58(void *, s32, void *);
extern void func_L01_00446780(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);

/* Applies a damaging sphere at one of the moby's joints, with the given damage and radius. */
void func_L24_00357588(u8 *moby, s32 pvars, s32 joint, s32 damage, f32 radius) {
    u8 pos[16];

    func_003C2F58(moby, joint, pos);
    func_L01_00446780(moby, pos, 0x10000, 0, 1, 0, radius, (f32)damage, 1.0f);
}
/* localdecomp:end func_L24_00357588 */

/* localdecomp:start func_L24_00357600 */
/* Sets the fighter's beam and trail colors in its pvars (+0x8C0 to +0x8CC). */
void func_L24_00357600(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    *(s32 *)(pvars + 0x8C0) = 0x7F96006B;
    *(s32 *)(pvars + 0x8C4) = 0x6FFFFFFF;
    *(s32 *)(pvars + 0x8C8) = 0x2096006B;
    *(s32 *)(pvars + 0x8CC) = 0x450030;
}
/* localdecomp:end func_L24_00357600 */

/* localdecomp:start func_L24_00357638 */
#include "vu0.h"
extern s32 D_L24_001E0FF0;
extern s32 D_L24_001E0FF4;
extern s32 D_L24_001E0FF8;
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L24_00357600(u8 *);

/* Initializes the fighter: clears the first special-move input, saves the home position, sets
   its damage and movement settings, gives it 100 health if none is set, and enters state 1.
   Returns 0. */
s32 func_L24_00357638(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.9f;
    D_L24_001E0FF0 = 0;
    D_L24_001E0FF4 = 0;
    D_L24_001E0FF8 = 0;
    *(vu0_q *)(pvars + 0x8A0) = *(vu0_q *)(moby + 0x10);
    *(u8 *)(pvars + 0x170) = 9;
    *(u8 *)(pvars + 0x1A8) = 3;
    *(f32 *)(pvars + 0x1BC) = 0.5f;
    *(f32 *)(pvars + 0x74) = 0.5f;
    *(f32 *)(pvars + 0x1B8) = 0.01f;
    *(u8 *)(pvars + 0x171) = 8;
    *(u8 *)(pvars + 0x176) = 9;
    *(s32 *)(pvars + 0x20C) = 0;
    *(f32 *)(pvars + 0x70) = 0.7f;
    *(f32 *)(pvars + 0x78) = 0.5f;
    *(f32 *)(pvars + 0x7C) = 1.0f;
    *(f32 *)(pvars + 0x80) = 0.7853982f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.0039200001f;
    func_L01_0045BD78(moby, 0.004f, 0.16000001f, 0.010053097f, 0.25132742f);
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(s16 *)(pvars + 0x34) = 100;
        *(f32 *)(pvars + 0x30) = 100.0f;
    }
    *(u8 *)(pvars + 0x39) = 0;
    *(f32 *)(pvars + 0x40) = 2.0f;
    func_L24_00357600(moby);
    *(s32 *)(pvars + 0x8E4) = -1;
    func_L01_004450F0(moby, 1, 0);
    if (*(u8 *)(moby + 0x43) != 0) {
        func_003C3A10(moby, 0, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L24_00357638 */

/* localdecomp:start func_L24_003577D0 */
#include "vu0.h"
extern void func_003C2F58(void *, s32, void *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);
__asm__(".extern D_L24_001DD598, 4");
__asm__(".extern D_L24_001DD59C, 4");
__asm__(".extern D_L24_001DD5A0, 4");
__asm__(".extern D_L24_001DD5A4, 4");
__asm__(".extern D_L24_001DD5A8, 4");
__asm__(".extern D_L24_001DD5AC, 4");
__asm__(".extern D_L24_001DD5B0, 4");
__asm__(".extern D_L24_001DD5B4, 4");
extern u32 D_L24_001DD598;
extern f32 D_L24_001DD59C;
extern f32 D_L24_001DD5A0;
extern u32 D_L24_001DD5A4;
extern f32 D_L24_001DD5A8;
extern f32 D_L24_001DD5AC;
extern u32 D_L24_001DD5B0;
extern f32 D_L24_001DD5B4;

/* Draw callback that puts a glow sprite at joint 5 and at points offset from joints 6 and 7,
   scaled with the moby. */
void func_L24_003577D0(u8 *moby) {
    f32 pos_a[4];
    f32 pos_b[4];
    f32 pos_c[4];
    f32 mtx_b[16];
    f32 mtx_c[16];
    f32 scale;

    func_003C2F58(moby, 5, pos_a);
    func_003C2EC0(moby, 6, mtx_b);
    func_003C2EC0(moby, 7, mtx_c);
    func_0038CF68(pos_b, mtx_b, D_L24_001DD5A0);
    vec_add_ab(pos_b, pos_b, &mtx_b[12]);
    func_0038CF68(pos_c, mtx_c, D_L24_001DD5AC);
    vec_add_ab(pos_c, pos_c, &mtx_c[12]);
    scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    func_003D9508(pos_a, 0xB, D_L24_001DD5B0, 1, scale * D_L24_001DD5B4, 0.08f, 0.0f);
    func_003D9508(pos_b, 0xB, D_L24_001DD598, 1, scale * D_L24_001DD59C, 0.08f, 0.0f);
    func_003D9508(pos_c, 0xB, D_L24_001DD5A4, 1, scale * D_L24_001DD5A8, 0.08f, 0.0f);
}
/* localdecomp:end func_L24_003577D0 */

/* localdecomp:start func_L24_00357930 */
#include "vu0.h"
extern void func_003C2F58(void *, s32, void *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0040A8C0(void *, void *, u32, s32, u32, u32, u32, u32, f32, f32, f32);
extern void func_L01_00408C98(void *, s32, void *, void *, s32, s32, f32, s32, s32, s32);
__asm__(".extern D_L24_001DD590, 4");
__asm__(".extern D_L24_001DD594, 4");
extern u32 D_L24_001DD590;
extern s32 D_L24_001DD594;

/* Draw callback that draws two layered scrolling beams between joints 0 and 1 and between joints
   2 and 3, then the trail built from the recorded points. */
void func_L24_00357930(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 joint0[4];
    f32 joint2[4];
    f32 joint1[4];
    f32 joint3[4];
    f32 joint_matrix[16];
    f32 end_offset[4];
    f32 scroll;
    u8 *trail_ends;

    scroll = *(f32 *)(pvars + 0x8B8) - 0.1f;
    *(f32 *)(pvars + 0x8B8) = scroll;
    if (scroll <= -8.0f) {
        *(f32 *)(pvars + 0x8B8) = scroll + 8.0f;
    }
    func_003C2F58(moby, 0, joint0);
    func_003C2F58(moby, 2, joint2);
    func_003C2F58(moby, 1, joint1);
    func_003C2F58(moby, 3, joint3);
    trail_ends = pvars + 0x6A0;
    func_003C2EC0(moby, 1, joint_matrix);
    *(vu0_q *)end_offset = *(vu0_q *)joint_matrix;
    func_0038CF68(end_offset, end_offset, -2.25f);
    *(vu0_q *)(pvars + 0x6B0) = *(vu0_q *)end_offset;
    *(f32 *)(pvars + 0x6BC) = 1.0f;
    *(vu0_q *)end_offset = *(vu0_q *)joint_matrix;
    func_0038CF68(end_offset, end_offset, 0.45f);
    *(vu0_q *)(pvars + 0x6A0) = *(vu0_q *)end_offset;
    *(f32 *)(pvars + 0x6AC) = 1.0f;
    func_L01_0040A8C0(joint0, joint1, D_L24_001DD590, 1, *(u32 *)(pvars + 0x8C0), *(u32 *)(pvars + 0x8C0), *(u32 *)(pvars + 0x8C0), *(u32 *)(pvars + 0x8C0), 0.08f, 0.75f, *(f32 *)(pvars + 0x8B8));
    func_L01_0040A8C0(joint2, joint3, D_L24_001DD590, 1, *(u32 *)(pvars + 0x8C0), *(u32 *)(pvars + 0x8C0), *(u32 *)(pvars + 0x8C0), *(u32 *)(pvars + 0x8C0), 0.08f, 0.75f, *(f32 *)(pvars + 0x8B8));
    func_L01_0040A8C0(joint0, joint1, D_L24_001DD590, 1, *(u32 *)(pvars + 0x8C4), *(u32 *)(pvars + 0x8C4), *(u32 *)(pvars + 0x8C4), *(u32 *)(pvars + 0x8C4), 0.035f, 0.75f, *(f32 *)(pvars + 0x8B8));
    func_L01_0040A8C0(joint2, joint3, D_L24_001DD590, 1, *(u32 *)(pvars + 0x8C4), *(u32 *)(pvars + 0x8C4), *(u32 *)(pvars + 0x8C4), *(u32 *)(pvars + 0x8C4), 0.035f, 0.75f, *(f32 *)(pvars + 0x8B8));
    func_L01_00408C98(trail_ends, D_L24_001DD594, pvars + 0x2A0, pvars + 0x4A0, *(s32 *)(pvars + 0x8B0), *(s32 *)(pvars + 0x8D8), *(f32 *)(pvars + 0x8D0), *(s32 *)(pvars + 0x8C8), *(s32 *)(pvars + 0x8CC), 5);
}
/* localdecomp:end func_L24_00357930 */

/* localdecomp:start func_L24_00357BB0 */
typedef int u128_t __attribute__((mode(TI)));
/* Moves the moby back to the home position saved in its pvars (+0x8A0). */
void func_L24_00357BB0(u8 *moby) {
    *(u128_t *)(moby + 0x10) = *(u128_t *)(*(u8 **)(moby + 0x68) + 0x8A0);
}
/* localdecomp:end func_L24_00357BB0 */

/* localdecomp:start func_L24_00357BC0 */
#include "vu0.h"
extern void func_003C2F58(void *, s32, void *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_L01_0044C280(void *, void *, void *, s32, f32);
extern void func_003C3FC0(void *, void *);
__asm__(".extern D_L24_001DD594, 4");
extern s32 D_L24_001DD594;

/* Appends the current joint 1 position to the trail history ring, first adding a midpoint curved
   around the moby once the fighter has existed for two frames. */
void func_L24_00357BC0(void *moby_arg) {
    u8 *moby = moby_arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 tip[4];
    f32 joint_matrix[16];
    s32 angles[4];
    f32 to_tip[4];
    f32 to_prev[4];
    f32 mid[4];
    s32 prev_index;
    s32 n;
    s32 t;

    *(f32 *)(pvars + 0x8D0) = 0.0f;
    func_003C2F58(moby, 1, tip);
    func_003C2EC0(moby, 1, joint_matrix);
    if (*(f32 *)(pvars + 0x8D0) == 0.0f) {
        s32 n = D_L24_001DD594;
        *(s32 *)(pvars + 0x8B0) = (*(s32 *)(pvars + 0x8B0) + 1) % n;
        if (*(s32 *)(pvars + 0x8D8) < n) {
            *(s32 *)(pvars + 0x8D8) = *(s32 *)(pvars + 0x8D8) + 1;
        }
    }
    angles[0] = 0;
    angles[1] = 0;
    angles[2] = 0;
    angles[3] = 0;
    if (*(s32 *)(pvars + 0x8BC) >= 2) {
        n = D_L24_001DD594;
        t = n - 1;
        prev_index = (*(s32 *)(pvars + 0x8B0) + t) % n;
        vec_sub_ab(to_tip, tip, moby + 0x10);
        vec_sub_ba(to_prev, pvars + 0x2A0 + prev_index * 16, moby + 0x10);
        func_L01_0044C280(mid, to_prev, to_tip, 0, 0.5f);
        func_003C3FC0(pvars + 0x4A0 + *(s32 *)(pvars + 0x8B0) * 16, angles);
        vec_add_ba(pvars + 0x2A0 + *(s32 *)(pvars + 0x8B0) * 16, mid, moby + 0x10);
        *(s32 *)(pvars + 0x8B0) = (*(s32 *)(pvars + 0x8B0) + 1) % D_L24_001DD594;
    }
    func_003C3FC0(pvars + 0x4A0 + *(s32 *)(pvars + 0x8B0) * 16, angles);
    *(vu0_q *)(pvars + 0x2A0 + *(s32 *)(pvars + 0x8B0) * 16) = *(vu0_q *)tip;
}
/* localdecomp:end func_L24_00357BC0 */

/* localdecomp:start func_L24_00357D50 */
#include "vu0.h"
extern void func_003C2F58(void *, s32, void *);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382468(s32);
extern void func_L01_0046B458(f32 *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);

/* Spawns four sparks around joint 7, scattered and drifting along the moby's forward axis. */
void func_L24_00357D50(u8 *moby) {
    f32 velocity[4];
    f32 pos[4];
    f32 forward[4];
    f32 size;
    s32 sparks_left;
    s32 spin;

    sparks_left = 3;
    do {
        func_003C2F58(moby, 7, pos);
        sparks_left--;
        pos[0] += func_003824E0(-0.15f, 0.15f);
        pos[1] += func_003824E0(-0.15f, 0.15f);
        pos[2] += func_003824E0(-0.15f, 0.15f);
        *(vu0_q *)forward = *(vu0_q *)(moby + 0xC0);
        func_0038CF68(forward, forward, 0.5f);
        vec_add_ab(pos, pos, forward);
        *(vu0_q *)velocity = *(vu0_q *)(moby + 0xC0);
        velocity[0] += func_003824E0(-0.07f, 0.07f);
        velocity[1] += func_003824E0(-0.07f, 0.07f);
        velocity[2] += func_003824E0(0.0f, 0.3f);
        func_0038CF68(velocity, velocity, func_003824E0(0.05f, 0.2f));
        size = func_003824E0(0.15f, 0.3f);
        spin = func_00382468(2);
        if (spin == 0)
            spin = spin - 1;
        func_L01_0046B458(pos, 0x96, 0x7F007FFF, 0, spin, velocity, size * 0.1f, size, 0.0028800003f, 0);
    } while (sparks_left >= 0);
}
/* localdecomp:end func_L24_00357D50 */

/* localdecomp:start func_L24_00357F70 */
#include "vu0.h"
extern void func_003C62C8(void *, s32, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, u8 *);
extern s32 func_003C6068(void *, s32, s32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, u8 *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_003C4A40(void *, void *);
extern s32 func_L24_00358D10(void *);
extern void func_L24_00357D50(u8 *);
extern f32 func_003C50E8(void *, void *, s32);
extern void func_003C5180(void *, void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4E80(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038CE20(f32 *, void *, f32);
extern void fe_func_003C6368(void *, void *, void *, f32, f32, f32);
extern f32 func_0038CED8(void *);
extern void func_0038CFB8(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 D_L24_001D673C;

/* Starts a hit reaction of the given strength: picks and plays a hurt, knockdown or death
   animation and sets the knockback velocity and timing in the record. Returns 1 if a reaction
   started, 0 if none is available. */
s32 func_L24_00357F70(void *moby_arg, void *record, void *push, s32 level, s32 anim) {
    u8 *moby = moby_arg;
    u8 *knockback = record;
    f32 *dir = push;
    f32 *t;
    s32 started;
    s32 found_anim;
    f32 x0;
    f32 x1;
    f32 x2;
    f32 x3;
    f32 x4;
    f32 x5;
    f32 x6;
    u8 tmp[16];
    f32 v30[4] __attribute__((aligned(16)));
    f32 v40[4] __attribute__((aligned(16)));
    f32 v50[4] __attribute__((aligned(16)));
    f32 k;
    f32 k2;

    t = *(f32 **)(*(u8 **)(moby + 0x68) + 0x1C);
    if (anim != -1) {
        found_anim = anim;
    }
    x2 = *(f32 *)(knockback + 0x24);
    x3 = *(f32 *)(knockback + 0x28);
    x0 = *(f32 *)(knockback + 0x1C);
    x1 = *(f32 *)(knockback + 0x20);
    x6 = *(f32 *)(knockback + 0x2C);
    if (t != 0) {
        *(f32 *)(knockback + 0x30) = *t;
        *(f32 *)(knockback + 0x34) = *t;
    }
    knockback[0x14] = 0;
    started = 1;
    switch (level) {
    default:
    case 1:
        started = 0;
        knockback[7] = 0xFF;
        break;
    case 2:
        knockback[7] = 0xFF;
        if (anim != -1) {
            func_003C62C8(moby, anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, knockback + 0x78);
            func_003C3A10(moby, anim, knockback[0x78], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else if (func_003C6068(moby, 0, &found_anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, knockback + 0x78)) {
            func_003C3A10(moby, found_anim, knockback[0x78], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else if (func_003C6068(moby, 1, &found_anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, knockback + 0x78)) {
        } else if (knockback[0x11] != 0xFF) {
            x0 *= 0.5f;
            x1 *= 0.5f;
            x4 = (s8)knockback[0x6C];
            x5 = (s8)knockback[0x6D];
            func_003C3A10(moby, knockback[0x11], knockback[0x78], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else {
            started = 0;
        }
        break;
    case 3:
        knockback[7] = 0xFF;
        if (anim != -1) {
            func_003C62C8(moby, anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, knockback + 0x79);
            func_003C3A10(moby, anim, knockback[0x79], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else if (func_003C6068(moby, 1, &found_anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, knockback + 0x79)) {
            func_003C3A10(moby, found_anim, knockback[0x79], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else if (func_003C6068(moby, 0, &found_anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, knockback + 0x79)) {
            func_003C3A10(moby, found_anim, knockback[0x79], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else if (knockback[0x12] != 0xFF) {
            x0 *= 0.75f;
            x1 *= 0.75f;
            x4 = (s8)knockback[0x6E];
            x5 = (s8)knockback[0x6F];
            func_003C3A10(moby, knockback[0x12], knockback[0x79], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else {
            started = 0;
        }
        break;
    case 4:
        knockback[7] = 0xFF;
        *(u16 *)(knockback + 0x38) |= 1;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) &= ~0x1000;
        if (anim != -1) {
            func_003C62C8(moby, anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, knockback + 0x7A);
            func_003C3A10(moby, found_anim, knockback[0x7A], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else if (func_003C6068(moby, 3, &found_anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, knockback + 0x7A)) {
            func_003C3A10(moby, found_anim, knockback[0x7A], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else if (knockback[0x16] != 0xFF) {
            x4 = (s8)knockback[0x72];
            x5 = (s8)knockback[0x73];
            func_003C3A10(moby, knockback[0x16], knockback[0x7A], 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else {
            started = 0;
        }
        break;
    case 6:
        started = 0;
        break;
    case 5:
        knockback[7] = 0xFF;
        *(u16 *)(knockback + 0x38) |= 2;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) &= ~0x1000;
        if (anim != -1) {
            func_003C62C8(moby, anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, tmp);
            func_003C3A10(moby, found_anim, 0, 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else if (func_003C6068(moby, 4, &found_anim, &x0, &x1, &x2, &x3, &x4, &x5, &x6, tmp)) {
            func_003C3A10(moby, found_anim, 0, 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else if (knockback[0x17] != 0xFF) {
            x0 *= 1.5f;
            x1 *= 1.5f;
            x4 = (s8)knockback[0x72];
            x5 = (s8)knockback[0x73];
            func_003C3A10(moby, knockback[0x17], 0, 2);
            *(f32 *)(moby + 0x44) = *(f32 *)(moby + 0x4C);
        } else {
            started = 0;
        }
        *(f32 *)(knockback + 0x90) = 0.12566371f;
        *(f32 *)(knockback + 0x94) = 0.50265485f;
        break;
    }
    if (func_L24_00358D10(moby) == 0) {
        func_003C4A40(moby, knockback);
    } else {
        func_L24_00357D50(moby);
    }
    if (started != 0) {
    if (level != 1) {
        if (D_L24_001D673C != 0) {
            k = func_003C50E8(moby, dir, 0);
            if (k < 1.0f) {
                k = 1.0f;
            }
            func_003C5180(moby + 0x10, v30, 0);
            func_0038CF68(v50, dir, -1.0f);
            func_003C4E80(v50, knockback + 0x64);
            k2 = func_0038CE68(v30, dir);
            func_0038CF68(v40, v30, k2);
            vec_sub_ab(dir, dir, v40);
            if (func_0038CEA8(dir) < 1.0f) {
                func_0038CF68(dir, dir, 1.0f);
            }
            func_0038CE20((f32 *)(knockback + 0x80), dir, x0);
            func_0038CF68(v40, v30, -x1 * k);
            vec_add_ab(knockback + 0x80, knockback + 0x80, v40);
        } else {
            fe_func_003C6368(moby, dir, dir, 5.0f, 0.7853982f, 4.0f);
            if (func_0038CED8(dir) < 1.0f) {
                func_0038CFB8(dir, dir, 1.0f);
            }
            if (dir[2] < 1.0f) {
                dir[2] = 1.0f;
            }
            *(f32 *)(knockback + 0x80) = dir[0] * x0;
            *(f32 *)(knockback + 0x84) = dir[1] * x0;
            *(f32 *)(knockback + 0x88) = dir[2] * x1;
            *(f32 *)(knockback + 0x64) = func_0038DAB8(func_0038D160(dir[0], dir[1]), 3.14159f);
        }
        if (knockback[0x76] != 0 && level < 4) {
            *(f32 *)(knockback + 0x4C) = 0.0f;
            *(f32 *)(knockback + 0x50) = 0.0f;
            *(f32 *)(knockback + 0x54) = -1.0f;
            *(f32 *)(knockback + 0x60) = -1.0f;
        } else {
            *(f32 *)(knockback + 0x54) = x4;
            *(f32 *)(knockback + 0x60) = x5;
            *(f32 *)(knockback + 0x4C) = x2;
            *(f32 *)(knockback + 0x50) = x3;
            *(f32 *)(knockback + 0x2C) = x6;
        }
    }
    return 1;
    }
    return 0;
}
/* localdecomp:end func_L24_00357F70 */

/* localdecomp:start func_L24_00358860 */
#include "vu0.h"
typedef struct { u8 pad[0x50]; f32 f50; u8 pad2[0x9C]; } T_358860;
__asm__(".extern D_L24_001DF51C, 4");
extern u8 *D_L24_001DF51C;
extern s32 D_L24_001DF0C0;
extern u8 D_001425C0[];
extern T_358860 D_L24_002C35C0[];
extern u8 D_001A4C60[];
extern void func_L01_0044ABD0(void *, void *);
extern u8 *func_L01_00447490(void *, s32, s32);
extern s32 func_0038CB00(void *);
extern f32 func_L01_004474E8(void *, void *);
extern void func_L01_00455E18(void *, void *, void *);
extern f32 func_L01_004510F8(void *, void *, s32);
extern void func_L01_00451048(void *, void *, void *, s32, f32);
extern void func_0038CE20(f32 *, void *, f32);
extern s32 func_L24_00357F70(void *, void *, void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Takes any queued damage: subtracts it from health, grades the hit, and starts the matching hit
   reaction. When blocking is set the damage is scaled and the hit is graded as blocked (6).
   Returns the hit level, 0 if nothing reacts. */
s32 func_L24_00358860(u8 *moby, u8 *knockback, s32 blocking) {
    s32 level = 0;
    u8 *pvars;
    u8 *health;
    u8 *t21;
    u8 *damage;
    f32 amount;
    f32 raw_amount;
    f32 flinch_threshold;
    s32 repeat_ticks;
    f32 push[4];

    if (!(*(u16 *)(moby + 0x34) & 0x20)) {
        return 0;
    }
    pvars = *(u8 **)(moby + 0x68);
    health = *(u8 **)pvars;
    t21 = *(u8 **)(pvars + 0x20);
    if (knockback == 0) {
        return 0;
    }
    if (health == 0) {
        return 0;
    }
    func_L01_0044ABD0(moby, knockback);
    raw_amount = 0.0f;
    damage = func_L01_00447490(moby, 0x10000, 0);
    if (func_0038CB00(health + 6) == 0) {
        damage = 0;
    }
    if (damage != 0) {
        raw_amount = *(f32 *)(damage + 0x2C);
        if (*(f32 *)(knockback + 0xA8) != 0.0f && *(u8 **)(damage + 0x20) != 0
            && *(s16 *)(moby + 0xAA) == *(s16 *)(*(u8 **)(damage + 0x20) + 0xAA)) {
            *(f32 *)(damage + 0x2C) = raw_amount * *(f32 *)(knockback + 0xA8);
        }
        if (blocking != 0) {
            *(f32 *)(damage + 0x2C) = *(f32 *)(damage + 0x2C) * *(f32 *)(knockback + 0xAC);
        }
    }
    amount = func_L01_004474E8(moby, damage);
    moby[0xA8] = 0xFF;
    *(f32 *)health = *(f32 *)health - amount;
    if (t21 != 0) {
        func_L01_00455E18(moby, t21, health);
    }
    if ((blocking == 0 || damage == 0) && amount == 0.0f) {
        return 0;
    }
    *(s16 *)(knockback + 0x70) = -1;
    if (damage != 0 && *(u8 **)(damage + 0x20) != 0) {
        *(s16 *)(knockback + 0x70) = (*(u8 **)(damage + 0x20) - D_L24_001DF51C) >> 8;
    }
    {
        s32 ix = health[0x17];
        f32 k = ((T_358860 *)(D_001425C0[ix] * 0xF0 + (u8 *)D_L24_002C35C0))->f50;
        repeat_ticks = 300;
        flinch_threshold = (f32)*(s16 *)(health + 4) * *(f32 *)(knockback + 0x58);
        if (flinch_threshold <= amount * k) {
            repeat_ticks = 90;
        }
    }
    if (knockback[0x77] == 0 && (repeat_ticks * 5 + 2) / 6 < abs_asm(D_L24_001DF0C0 - *(s32 *)(knockback + 0x44)) && amount < flinch_threshold) {
        amount = flinch_threshold;
    }
    if (*(f32 *)health <= 0.0f) {
        level = 4;
    } else if ((f32)(s16)*(u16 *)(health + 4) * *(f32 *)(knockback + 0x5C) <= amount) {
        level = 3;
    } else if ((f32)(s16)*(u16 *)(health + 4) * *(f32 *)(knockback + 0x58) <= amount) {
        level = 2;
    } else if (amount != 0.0f && knockback[0x77] == 0 && damage != 0 && *(u8 **)(damage + 0x20) != 0
               && *(s16 *)(*(u8 **)(damage + 0x20) + 0xAA) == 0x47) {
        level = 2;
    } else if (raw_amount != 0.0f) {
        level = 1;
    }
    if (blocking != 0 && (u32)(level - 1) <= 2) {
        level = 6;
    }
    if (level >= 2 && damage != 0 && health[0x17] == 9) {
        f32 f = func_L01_004510F8(moby, damage + 0x10, 0);
        vec_sub_ab(damage + 0x10, moby + 0x10, D_001A4C60);
        func_L01_00451048(moby, damage + 0x10, damage + 0x10, 0, f);
    }
    if (level == 0) {
        return 0;
    }
    if (*(u16 *)(knockback + 0x38) & 3) {
        return 0;
    }
    if (moby[0x95] == knockback[0x48] && level < 4) {
        if (knockback[0x75] != 0) {
            return 0;
        }
        if (knockback[0x1A] < 2) {
            return 0;
        }
    }
    if (damage != 0 && (*(s32 *)(damage + 0x30) & 1)) {
        *(vu0_q *)push = *(vu0_q *)(damage + 0x10);
    } else {
        func_0038CE20(push, moby + 0xC0, -1.0f);
        push[2] = 1.0f;
        push[3] = 5627.925f;
    }
    if (func_L24_00357F70(moby, knockback, push, level, -1) != 0) {
        *(s32 *)(knockback + 0x44) = D_L24_001DF0C0;
        if (blocking == 0) {
            if (knockback[0x48] != 0xFF && knockback[0x48] != 0) {
                func_L01_004450F0(moby, knockback[0x10], knockback[0x48]);
            } else if (knockback[0x10] != 0xFF && knockback[0x10] != 0) {
                func_L01_004450F0(moby, knockback[0x10], -1);
            }
        }
        knockback[0x1A] = 0;
    }
    return level;
}
/* localdecomp:end func_L24_00358860 */

/* localdecomp:start func_L24_00358D10 */
/* from rac2-decomp's func_00312B58, renamed (constants adapted) */
s32 func_L24_00358D10(void *p)
{
    return *((u8 *)p + 0x20) == 8;
}
/* localdecomp:end func_L24_00358D10 */

/* localdecomp:start func_L24_00358D20 */
extern s32 func_L24_00358D10(void *);
extern s32 func_L24_00358860(u8 *, u8 *, s32);

/* Runs the damage check for the fighter with the record at pvars +0x160, flagged as blocking
   when the fighter is in its block state. Always returns 0. */
s32 func_L24_00358D20(void *moby) {
    if (func_L24_00358D10(moby) != 0) {
        func_L24_00358860(moby, (u8 *)(*(s32 *)((u8 *)moby + 0x68) + 0x160), 1);
    } else {
        func_L24_00358860(moby, (u8 *)(*(s32 *)((u8 *)moby + 0x68) + 0x160), 0);
    }
    return 0;
}
/* localdecomp:end func_L24_00358D20 */

/* localdecomp:start func_L24_00358D78 */
extern s32 func_0038CAD0(void *);
extern void func_L01_00404808(void *, void *);
extern void func_L24_00357930(u8 *);
extern void func_L24_00357BC0(void *);
extern void func_L24_003577D0(u8 *);
extern s32 D_L24_001E0FF0;
extern s32 D_L24_001E0FF4;
extern s32 D_L24_001E0FF8;
extern s32 D_L24_001E1000;
extern s32 D_L24_001E1004;
extern s32 D_L24_001E1008;
extern s32 D_L24_001E1010;
extern s32 D_L24_001E1014;
extern s32 D_L24_001E1018;

/* End of the fighter's frame: advances its frame counters, resets special-move inputs whose
   timer ran out, updates the trail and queues the beam and glow draws. */
void func_L24_00358D78(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (*(u16 *)(moby + 0x96) <= 0xFFFE) {
        *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
    }
    if (*(s32 *)(pvars + 0x8BC) < 10) {
        *(s32 *)(pvars + 0x8BC) = *(s32 *)(pvars + 0x8BC) + 1;
    }
    if (func_0038CAD0(&D_L24_001E0FF4) != 0) {
        D_L24_001E0FF0 = 0;
        D_L24_001E0FF4 = 0;
        D_L24_001E0FF8 = 0;
    }
    if (func_0038CAD0(&D_L24_001E1004) != 0) {
        D_L24_001E1000 = 0;
        D_L24_001E1004 = 0;
        D_L24_001E1008 = 0;
    }
    if (func_0038CAD0(&D_L24_001E1014) != 0) {
        D_L24_001E1010 = 0;
        D_L24_001E1014 = 0;
        D_L24_001E1018 = 0;
    }
    if (*(s32 *)(pvars + 0x8BC) != 0) {
        func_L01_00404808(func_L24_00357930, moby);
        func_L24_00357BC0(moby);
    }
    func_L01_00404808(func_L24_003577D0, moby);
}
/* localdecomp:end func_L24_00358D78 */
