#include "common.h"

/* localdecomp:start func_L07_003B7408 */
#include "vu0.h"
typedef union { vu0_q q; f32 f[4]; } V_003B7408;
__asm__(".extern D_L07_001DE480,4");
extern V_003B7408 D_L07_001DE480 __attribute__((section(".sdata")));
/* Sprays three jet particles from a joint of the moby: the direction is the reverse of the
   joint's third axis, turned by angle about its second axis, and the particles start offset
   units along it. */
void func_L07_003B7408(void *moby, s32 joint, f32 offset, f32 angle) {
    extern void func_003C2EC0(void *,s32,void *);
    extern void func_0038D890(void *,void *,void *,f32);
    extern void func_0038CF68(void *,void *,f32);
    extern void func_003C4C18(void *,f32);
    extern f32 func_003824E0(f32,f32);
    extern void func_0038CE20(void *,void *,f32);
    extern void func_L01_0046E078(s32,void *,void *,void *,s32);
    V_003B7408 matrix[4],direction,offset_vector,origin,position,velocity;
    V_003B7408 *config=&D_L07_001DE480;
    s32 i;
    func_003C2EC0(moby,joint,matrix);
    vec_neg(&direction,&matrix[2]);
    func_0038D890(&direction,&direction,&matrix[1],angle);
    func_0038CF68(&direction,&direction,1.0f);
    func_0038CE20(&offset_vector,&direction,offset);
    vec_add_ab(&origin,&matrix[3],&offset_vector);
    for(i=0;i<3;i++) {
        position.q=origin.q;
        func_003C4C18(&position,0.1f);
        func_0038CE20(&velocity,&direction,func_003824E0(0.20000001788139343f,0.24000000953674316f));
        func_L01_0046E078(0,&position,&velocity,config,i<2);
        config++;
    }
}
/* localdecomp:end func_L07_003B7408 */

/* localdecomp:start func_L07_003B7548 */
#include "vu0.h"
typedef struct { u8 b[16]; } Hit_003B7548;
extern u8 D_L07_001E1EC0[];
extern u8 *D_L07_001DF41C;
extern s32 D_L07_001D66B0;
__asm__(".extern D_L07_001D66B0, 16");
extern void func_L07_003B7E40(u8 *);
extern void func_L07_003B7F80(u8 *);
extern s32 func_L01_0045A9F0(void *);
extern s32 func_0038CB00(void *);
extern void func_L07_003B8690(void *, s32);
extern void func_L07_003B8C50(u8 *);
extern s32 func_L01_004561B8(void *);
extern void func_L07_003A2380(s32, void *, s32, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_L01_0044E1B8(void *, f32);
extern void func_L07_003B8D80(u8 *);
extern void func_L07_0030FFE8(void *, void *, s32, f32);
extern void func_L07_003B89E0(u8 *);
extern f32 func_L01_004395E0(void *);
extern void func_L07_003A7540(s32);
extern void func_L07_003A7488(s32, s32, s32);
extern s32 func_L01_004AAC98(s32, s32, void *, s32);
extern void func_L07_003B8BA0(u8 *);
extern void func_L07_003B8F88(void *);
extern void func_L07_003B88F0(u8 *);
extern s32 func_L01_0045A748(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern s32 func_00382468(s32);
extern void func_L07_003B8CE0(u8 *);
extern void func_L01_0043B9E8(void *, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32);
extern void func_L07_003315B0(void *);
extern void func_L07_003B89C0(int, void (*)(void));

/* Per-frame update of a large arena enemy with a three-phase health bar, probably a boss: runs
   setup and damage handling, then its state machine of attacks, leaps and death. */
void func_L07_003B7548(u8 *moby) {
    u8 *vars;

    if (moby[0x20] == 0) func_L07_003B7E40(moby);
    func_L07_003B7F80(moby);
    vars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 1:
        break;
    case 2:
        func_L01_0045A9F0(moby);
        if (func_0038CB00(vars + 0x19E)) func_L07_003B8690(moby, 3);
        break;
    case 3:
        vars[0x1AE] = 1;
        func_L07_003B8C50(moby);
        break;
    case 5:
        if (func_L01_004561B8(moby)) {
            *(u16 *)(moby + 0x34) |= 0x5000;
            if (*(s16 *)(vars + 0x29C) == 0) {
                ((s32 (*)(s32, void *, s32, s32))func_L07_003A2380)(16, moby, 0, 100);
                *(s16 *)(vars + 0x29C) = 333;
            }
        }
        if (moby[0x60] & 2) func_L07_003B8690(moby, 6);
        break;
    case 6:
        if (func_L01_004561B8(moby)) vars[0x29A] = 0;
        func_L01_0045A9F0(moby);
        *(f32 *)(vars + 0x218) = func_0038DB00(func_0038D160(*(f32 *)(vars + 0x70) - *(f32 *)(moby + 0x10),
                                                          *(f32 *)(vars + 0x74) - *(f32 *)(moby + 0x14)),
                                            *(f32 *)(moby + 0xF8));
        if (moby[0x42] == 6 && func_L01_0044E1B8(moby, 20.5f)) {
            vu0_v4 pos;
            {
                u8 *g = D_L07_001E1EC0;
                f32 a;
                vars[0x29A]++;
                *(f32 *)(g + 0x20) = 0.1f;
                *(s32 *)(g + 0x28) = 25;
                *(s32 *)(g + 0x2C) = 0;
                *(f32 *)(g + 0x40) = 0.1f;
                *(s32 *)(g + 0x48) = 25;
                func_L07_003B8D80(moby);
                pos = *(vu0_v4 *)(moby + 0x10);
                a = func_0038DAB8(*(f32 *)(moby + 0xF8), *(f32 *)(vars + 0x1F8));
                func_L07_0030FFE8(moby, &pos, vars[0x44], a);
            }
        }
        if (moby[0x60] & 2) {
            if (vars[0x296] == 0) {
                if (vars[0x29A] >= 4) func_L07_003B8690(moby, 7);
            } else if (vars[0x29A] >= 5) {
                func_L07_003B89E0(moby);
            }
        }
        break;
    case 7:
        func_L01_0045A9F0(moby);
        if (moby[0x60] & 2) func_L07_003B89E0(moby);
        break;
    case 8:
        if (moby[0x42] == 4) {
            f32 d = func_L01_004395E0(moby);
            if (d >= 30.0f && d <= 50.0f) func_L07_003A7540(*(s32 *)(vars + 0x288));
            if (func_L01_0044E1B8(moby, 20.0f)) func_L07_003A7488(*(s32 *)(vars + 0x288), 1, 8);
            if (func_L01_0044E1B8(moby, 45.0f)) {
                func_L01_004AAC98(10, 0, moby, 0x1A1F);
                func_L07_003A7488(*(s32 *)(vars + 0x288), 2, 8);
            }
        }
        func_L01_0045A9F0(moby);
        if (moby[0x60] & 2) {
            func_L07_003A7488(*(s32 *)(vars + 0x288), 0, 8);
            func_L07_003B8BA0(moby);
        }
        break;
    case 9:
        if (moby[0x42] == 5) {
            f32 d = func_L01_004395E0(moby);
            if (d >= 30.0f && d <= 90.0f) func_L07_003A7540(*(s32 *)(vars + 0x288));
            if (func_L01_0044E1B8(moby, 15.0f) || func_L01_0044E1B8(moby, 55.0f))
                func_L07_003A7488(*(s32 *)(vars + 0x288), 1, 8);
            if (func_L01_0044E1B8(moby, 45.0f) || func_L01_0044E1B8(moby, 80.0f)) {
                func_L01_004AAC98(10, 0, moby, 0x1A1F);
                func_L07_003A7488(*(s32 *)(vars + 0x288), 2, 8);
            }
        }
        func_L01_0045A9F0(moby);
        if (moby[0x60] & 2) {
            func_L07_003A7488(*(s32 *)(vars + 0x288), 0, 8);
            func_L07_003B8BA0(moby);
        }
        break;
    case 10:
        if (func_L01_004561B8(moby)) {
            u8 *q = vars + 0x90;
            *(s32 *)(q + 0x38) |= 0x415;
            *(f32 *)(q + 0x20) = 0.072000004f;
            *(f32 *)(q + 0x28) = 0.40000004f;
            *(f32 *)(q + 0x24) = 0.072000004f;
        }
        if (moby[0x42] == 1 && func_L01_004395E0(moby) > 5.0f) {
            func_L07_003B8F88(moby);
            func_L07_003B88F0(moby);
            func_L01_0045A748(moby, vars + 0x270);
        } else {
            func_L01_0045A9F0(moby);
        }
        if (moby[0x60] & 2) func_L07_003B8690(moby, 11);
        break;
    case 11: {
        vu0_v4 v;
        vu0_v4 *pv;
        f32 t;
        if (func_L01_004561B8(moby)) *(f32 *)(vars + 0x28C) = func_0038CF38(moby + 0x10, vars + 0x270);
        func_L07_003B8F88(moby);
        func_L07_003B89C0((s32)moby, *(void (**)(void))(vars + 0x290));
        func_L07_003B88F0(moby);
        pv = &v;
        *pv = *(vu0_v4 *)(vars + 0x270);
        t = func_0038CF38(moby + 0x10, pv);
        v.z += t * 20.0f / *(f32 *)(vars + 0x28C) + 2.0f;
        if (func_L01_0045A748(moby, pv) & 0x80) func_L07_003B8690(moby, 12);
        break;
    }
    case 12:
        func_L07_003B89C0((s32)moby, *(void (**)(void))(vars + 0x290));
        if (moby[0x42] != 3 || func_L01_004395E0(moby) <= 3.0f) {
            func_L07_003B8F88(moby);
            func_L07_003B88F0(moby);
            func_L01_0045A748(moby, vars + 0x270);
        } else {
            if (func_L01_004561B8(moby)) {
                if (vars[0x297] != 14) {
                    u8 *g = D_L07_001E1EC0;
                    *(s32 *)(g + 0x2C) = 0;
                    *(f32 *)(g + 0x20) = 0.05f;
                    *(s32 *)(g + 0x28) = 12;
                    *(s32 *)(g + 0x48) = 12;
                    *(f32 *)(g + 0x40) = 0.05f;
                }
                func_L07_003B8D80(moby);
            }
            *(s32 *)(vars + 0xC8) &= ~0x415;
            func_L01_0045A9F0(moby);
        }
        if (moby[0x60] & 2) {
            if (vars[0x296] == 0 && (vars[0x29B] & 1)) {
                ((s32 (*)(s32, void *, s32, s32))func_L07_003A2380)(9, moby, 0, 100);
                vars[0x29B] |= 1;
            }
            func_L07_003B8690(moby, vars[0x297]);
        }
        break;
    case 13:
        if (func_L01_004561B8(moby)) {
            *(s32 *)(vars + 0xC8) &= ~0x415;
            *(u16 *)(moby + 0x34) &= ~0x5000;
            if (*(f32 *)(vars + 0x138) > 0.0f) *(f32 *)(vars + 0x138) = 0.0f;
            if (vars[0x296] == 1) func_L07_003A2380(3, D_L07_001DF41C + (*(s32 *)(vars + 0x280) << 8), 0, 100);
        }
        func_L01_0045A9F0(moby);
        if (moby[0x60] & 2) func_L07_003B8C50(moby);
        break;
    case 14:
        if (func_L01_004561B8(moby)) *(s16 *)(vars + 0x294) = func_00382468(100) + 200;
        func_L01_0045A9F0(moby);
        func_0038CB00(vars + 0x294);
        if (moby[0xBC] == 3) {
            func_L07_003B8CE0(moby);
        } else if (*(s16 *)(vars + 0x294) == 0) {
            if (moby[0xBC] == 2) {
                func_L07_003B8690(moby, 15);
                moby[0xBC] = 0;
            } else if (moby[0xBC] == 1) {
                func_L07_003B8690(moby, 16);
                moby[0xBC] = 0;
            }
        }
        break;
    case 15:
    case 16:
        func_L01_0045A9F0(moby);
        if (moby[0x60] & 2) func_L07_003B8690(moby, 14);
        break;
    /* State 17 is death: recolor, announcer line, burst of debris, then remove the group. */
    case 17:
        func_L01_0045A9F0(moby);
        if (moby[0x60] & 2) {
            Hit_003B7548 saved = *(Hit_003B7548 *)(vars + 0x180);
            func_L01_0043B9E8(moby, saved.b[4], saved.b[5], saved.b[6]);
            func_L07_003A2380(7, D_L07_001DF41C + (*(s32 *)(vars + 0x280) << 8), 0, 100);
            func_L01_00451FE0(moby, 0x3FFF, &D_L07_001D66B0, 3.0f, 6.0f, 10.0f, 16.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                              255, 180, 0, 0, 35, 0, 3);
            func_L07_003315B0(moby);
        }
        break;
    }
}
/* localdecomp:end func_L07_003B7548 */

/* localdecomp:start func_L07_003B7E40 */
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern s32 func_L01_0044E7D8(void *);
extern void func_L07_003B8448(void *);
extern void func_L07_003B84C0(void *);

/* One-time setup of the boss: fills in the tuning values and walker speeds in its pvars, stores
   the reset and start callbacks and resets it. */
void func_L07_003B7E40(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u16 max_health;

    vars[0x58] = 0x14;
    vars[0x5A] = 0xE;
    *(f32 *)(vars + 0x40) = 1.0f;
    vars[0x3E] = 3;
    *(u16 *)(vars + 0x2A0) = *(u16 *)(vars + 0x34);
    vars[0x3F] = 0;
    vars[0x64] = 0;
    max_health = *(u16 *)(moby + 0xB6);
    vars[0x39] = 0;
    *(f32 *)(vars + 0x90) = 2.5f;
    *(f32 *)(vars + 0x94) = 1.2f;
    *(f32 *)(vars + 0x98) = 1.2f;
    *(f32 *)(vars + 0x9C) = 1.2f;
    *(f32 *)(vars + 0xA0) = 3.1415927f;
    *(f32 *)(vars + 0xC0) = 0.78539819f;
    *(f32 *)(vars + 0xBC) = 0.00392f;
    *(f32 *)(vars + 0xC4) = 0.5f;
    *(u16 *)(vars + 0x2A2) = max_health;
    func_L01_0045BD78(moby, 0.0028000002f, 0.14000002f, 0.0050265486f, 0.12566371f);
    *(void **)(vars + 0x194) = func_L07_003B84C0;
    *(void **)(vars + 0x198) = func_L07_003B8448;
    *(u8 *)(vars + 0x1AD) = 0xFF;
    *(s16 *)(vars + 0x19C) = -1;
    *(s32 *)(vars + 0x2A4) = func_L01_0044E7D8(moby);
    func_L07_003B8448(moby);
}
/* localdecomp:end func_L07_003B7E40 */

/* localdecomp:start func_L07_003B7F80 */
typedef struct { u8 pad[0x144]; u8 *owner; s32 ticks; } State_003B7F80;
typedef struct { u8 pad[0xBC]; u8 status; u8 padBD[0x100-0xBD]; } Row_003B7F80;
extern u8 D_L07_001E1EC0[];
extern u8 *D_L07_001DF41C;
/* Handles the boss's damage each frame: applies hits, moves to the next phase when health falls
   below 65% and then 30%, enters the death state at zero, updates the health display and
   probably the camera focus. */
void func_L07_003B7F80(u8 *moby) {
    extern u8 *func_L01_00447490(void *, s32, s32);
    extern f32 func_L01_004474E8(void *, void *);
    extern void func_L01_00459BE8(void *, s32, f32);
    extern void func_003C4A40(void *, void *);
    extern void func_L01_0044ABD0(void *, void *);
    extern void func_L01_0044E820(void *, s32);
    extern void func_L07_003A7488(s32, s32, s32);
    extern void func_L07_003B8690(void *, s32);
    extern void func_L07_003A2380(s32, void *, s32, s32);
    extern void func_L07_003315B0(void *);
    extern void func_L01_0047C990(s32, s32, s32, f32);
    extern void func_L01_00456BD0(void *, s32);
    extern s32 func_L07_00333D20(void *);
    extern void func_L01_00456C98(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern void func_L07_003B8870(u8 *);
    extern s32 func_L01_00456250(void *);
    extern s32 func_00382468(s32);
    extern void func_L01_00456230(void *, s32);
    extern s32 func_0038CB00(void *);
    extern void func_L07_004522E8(void *, s32, void *, f32);
    extern f32 func_L01_0040E548(void *, void *);
    extern void func_L01_004472C0(void *);
    u8 *vars;
    u8 *hit;
    s32 animation;
    f32 damage;
    vars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 1) return;
    hit = func_L01_00447490(moby, -1, 0);
    damage = func_L01_004474E8(moby, hit);
    moby[0xA8] = 255;
    if ((*(u16 *)(moby + 0x34) & 0x4000) && damage > 0.0f) {
        if (hit && *(u8 **)(hit + 0x20) && *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x1A1C) damage = 1.0f;
        *(f32 *)(vars + 0x30) -= damage;
        func_L01_00459BE8(moby, vars[0x47], damage);
        vars[0x187] = 255;
        func_003C4A40(moby, vars + 0x180);
        if (*(s16 *)(vars + 0x34) * 0.1f <= damage) {
            Row_003B7F80 *row = (Row_003B7F80 *)(D_L07_001DF41C + (*(s32 *)(vars + 0x280) << 8));
            if (!row->status) row->status = 2;
        }
    }
    func_L01_0044ABD0(moby, vars + 0x180);
    if (*(s16 *)(vars + 0x180) == 0) func_L01_0044E820(moby, *(s32 *)(vars + 0x2A4));
    if (vars[0x296] == 0) {
        if (*(f32 *)(vars + 0x30) < *(s16 *)(vars + 0x34) * 0.65f) {
            func_L07_003A7488(*(s32 *)(vars + 0x288), 0, 8);
            func_L07_003B8690(moby, 13);
            vars[0x296] = 1;
            {
                Row_003B7F80 *row = (Row_003B7F80 *)((*(s32 *)(vars + 0x280) << 8) + (s32)D_L07_001DF41C);
                *(f32 *)(vars + 0x30) = *(s16 *)(vars + 0x34) * 0.65f;
                row->status = 3;
            }
        }
    } else if (vars[0x296] == 1) {
        if (*(f32 *)(vars + 0x30) < *(s16 *)(vars + 0x34) * 0.3f) {
            func_L07_003A7488(*(s32 *)(vars + 0x288), 0, 8);
            vars[0x296] = 2;
            {
                Row_003B7F80 *row = (Row_003B7F80 *)((*(s32 *)(vars + 0x280) << 8) + (s32)D_L07_001DF41C);
                *(f32 *)(vars + 0x30) = *(s16 *)(vars + 0x34) * 0.3f;
                row->status = 4;
            }
            func_L07_003A2380(10, moby, 0, 100);
        }
    }
    if (*(f32 *)(vars + 0x30) <= 0.0f) {
        vars[0x299] = 0;
        func_L07_003A7488(*(s32 *)(vars + 0x288), 0, 8);
        func_L07_003B8690(moby, 17);
        return;
    }
    if (vars[0x5E]) {
        func_L07_003315B0(moby);
        vars[0x5E] = 0;
        return;
    }
    if (vars[0x60]) {
        func_L07_003315B0(moby);
        vars[0x60] = 0;
        return;
    }
    if (vars[0x299]) {
        if ((*(State_003B7F80 *)D_L07_001E1EC0).owner != moby && (*(State_003B7F80 *)D_L07_001E1EC0).owner == 0) {
            (*(State_003B7F80 *)D_L07_001E1EC0).owner = moby;
            (*(State_003B7F80 *)D_L07_001E1EC0).ticks = 0;
        }
    } else if ((*(State_003B7F80 *)D_L07_001E1EC0).owner == moby) (*(State_003B7F80 *)D_L07_001E1EC0).owner = 0;
    func_L01_0047C990(3, 2, (*(State_003B7F80 *)D_L07_001E1EC0).owner != moby, *(f32 *)(vars + 0x30) / *(s16 *)(vars + 0x34));
    func_L01_00456BD0(moby, 3);
    animation = func_L07_00333D20(*(void **)(vars + 0x190));
    func_L01_00456C98(moby, 0.0f, 0.0f, 1.0f, animation, 0, 0, 0, 0, 1, 0, 0, 0);
    func_L07_003B8870(moby);
    if (func_L01_00456250(moby)) {
        if (*(s16 *)(vars + 0x29E) == 0) {
            Row_003B7F80 *row = (Row_003B7F80 *)(D_L07_001DF41C + (*(s32 *)(vars + 0x280) << 8));
            if (!row->status) row->status = 1;
            if (func_00382468(2)) func_L07_003A2380(0, moby, 0, 100);
            else func_L07_003A2380(1, moby, 0, 100);
            *(s16 *)(vars + 0x29E) = 1000;
        }
        func_L01_00456230(moby, 0);
    }
    func_0038CB00(vars + 0x29C);
    func_L07_004522E8(moby, 4, vars + 0x230, 2.5f);
    if (func_L01_0040E548(D_L07_001E1EC0, moby + 0x10) < 5625.0f) {
        func_L01_004472C0(moby);
        moby[0x6F] = 70;
    }
}
/* localdecomp:end func_L07_003B7F80 */

/* localdecomp:start func_L07_003B8448 */
extern void func_003C2880(s32 p);
extern void func_L07_00334740(void *);
extern void func_L07_003B8690(void *, s32);
extern u8 D_L07_001E1EC0[];

/* Resets the boss: removes its attached effect moby, clears the camera's pointer to it and puts
   it back in state 1. */
void func_L07_003B8448(void *moby) {
    u8 *vars;
    s32 effect_moby;
    u8 *camera;

    vars = *(u8 **)((u8 *)moby + 0x68);
    effect_moby = *(s32 *)((u8 *)vars + 0x288);
    if (effect_moby != 0) {
        func_003C2880(effect_moby);
        *(s32 *)((u8 *)vars + 0x288) = 0;
    }
    *(u8 *)(vars + 0x187) = 0;
    *(u8 *)(vars + 0x188) = 0;
    *(u8 *)(vars + 0x189) = 0;
    camera = D_L07_001E1EC0;
    if (*(void **)(camera + 0x144) == moby) {
        *(void **)(camera + 0x144) = 0;
    }
    func_L07_00334740(moby);
    func_L07_003B8690(moby, 1);
}
/* localdecomp:end func_L07_003B8448 */

/* localdecomp:start func_L07_003B84C0 */
extern u8 D_001426E0[];
extern u8 D_00142660[];
extern s32 func_L07_003A7378(f32, u8 *, s32, void *, s32);
/* Starts the boss: scales its health by the hero's maximum health (fixed at 1000 in challenge
   mode), picks its tint, spawns the attached effect moby and enters state 2. */
void func_L07_003B84C0(void *moby_arg) {
    u8 *moby = moby_arg;
    extern s32 func_L01_0041A4F0(void);
    extern f32 func_L07_00334A98(s32);
    extern f32 func_L01_004DFE88(s32);
    extern void func_L07_00334800(u8 *);
    u8 *cached_hero_stats = D_001426E0;
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 ratio, health;
    u8 tint;
    vu0_v4 effect_offset;
    if (!cached_hero_stats[0x83]) {
        cached_hero_stats[0x83] = D_00142660[8];
        cached_hero_stats[0xD7] = D_00142660[0x40];
    }
    if (func_L01_0041A4F0()) {
        *(s16 *)(vars + 0x34) = 1000;
        *(f32 *)(vars + 0x30) = 1000.0f;
        ratio = 1000.0f / (f32)*(s16 *)(vars + 0x2A0);
    } else {
        ratio = func_L07_00334A98(cached_hero_stats[0x83]);
        *(s16 *)(vars + 0x34) = (f32)*(s16 *)(vars + 0x2A0) * ratio;
        *(f32 *)(vars + 0x30) = (f32)*(s16 *)(vars + 0x34);
    }
    health = ratio * (f32)*(s16 *)(vars + 0x2A2);
    if (health > 65535.0f) health = 65535.0f;
    *(s16 *)(moby + 0xB6) = health;
    tint = (u8)(((f32)D_001426E0[0x83] / func_L01_004DFE88(D_001426E0[0xD7])) * 0.125f);
    vars[0x296] = 0;
    vars[0x44] = tint;
    vars[0x45] = tint;
    vars[0x46] = tint;
    *(vu0_q *)&effect_offset = 0;
    effect_offset.z = 3.0f;
    *(s32 *)(vars + 0x288) = func_L07_003A7378(*(f32 *)(*(u8 **)(vars + 0x190) + 0x18), moby, 0, &effect_offset, vars[0x45]);
    vars[0x299] = 0;
    vars[0x29B] = 0;
    *(s16 *)(vars + 0x29C) = 0;
    *(s16 *)(vars + 0x29E) = 0;
    func_L07_00334800(moby);
    func_L07_003B8690(moby, 2);
}
/* localdecomp:end func_L07_003B84C0 */

/* localdecomp:start func_L07_003B8690 */
/* Starts the animation that goes with the new state, if it is not already playing, and sets the
   boss's state. */
void func_L07_003B8690(void *moby_arg, s32 state) {
    extern void func_003C3A10(void *, s32, s32, s32);
    extern void func_L01_004450F0(void *, s32, s32);
    u8 *moby=moby_arg;
    switch(state) {
    case 1: break;
    case 2:
        if(moby[0x43] != 12) func_003C3A10(moby,12,0,0);
        break;
    case 5:
        if(moby[0x43] != 9) func_003C3A10(moby,9,0,3);
        break;
    case 6:
        if(moby[0x43] != 6) func_003C3A10(moby,6,0,3);
        break;
    case 7:
        if(moby[0x43] != 10) func_003C3A10(moby,10,0,3);
        break;
    case 8:
        if(moby[0x43] != 4) func_003C3A10(moby,4,0,3);
        break;
    case 9:
        if(moby[0x43] != 5) func_003C3A10(moby,5,0,3);
        break;
    case 10:
        if(moby[0x43] != 1) func_003C3A10(moby,1,0,3);
        break;
    case 11:
        if(moby[0x43] != 2) func_003C3A10(moby,2,0,3);
        break;
    case 12:
        if(moby[0x43] != 3) func_003C3A10(moby,3,0,3);
        break;
    case 13:
        if(moby[0x43] != 15) func_003C3A10(moby,15,0,3);
        break;
    case 14:
        if(moby[0x43] != 12) func_003C3A10(moby,12,0,3);
        break;
    case 15:
        if(moby[0x43] != 14) func_003C3A10(moby,14,0,3);
        break;
    case 16:
        if(moby[0x43] != 13) func_003C3A10(moby,13,0,3);
        break;
    case 17:
        if(moby[0x43] != 16) func_003C3A10(moby,16,0,3);
        break;
    }
    func_L01_004450F0(moby,state,-1);
}
/* localdecomp:end func_L07_003B8690 */

/* localdecomp:start func_L07_003B8870 */
extern void func_L01_0044E850(void *, void *, s32, f32, f32);

/* Clamps the angle at pvars +0x218 to 80 degrees either way, then drives the joint layer that
   follows it. */
void func_L07_003B8870(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    if (*(f32 *)(vars + 0x218) > 1.3962634f) {
        *(f32 *)(vars + 0x218) = 1.3962634f;
    } else if (*(f32 *)(vars + 0x218) < -1.3962634f) {
        *(f32 *)(vars + 0x218) = -1.3962634f;
    }
    func_L01_0044E850(moby, vars + 0x1B0, 1, 0.0432f, 0.43200005f);
}
/* localdecomp:end func_L07_003B8870 */

/* localdecomp:start func_L07_003B88F0 */
extern u8 *D_L07_001DF41C_sda;
__asm__(".extern D_L07_001DF41C_sda, 4");

extern f32 func_0038D160(f32, f32);
extern void func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);

/* Turns the boss's yaw toward a point: the position in its controller row, the target or its
   home point, chosen by the flags at pvars +0x298 and whether it is moving. */
void func_L07_003B88F0(u8 *moby) {
    u8 *vars;
    u8 *look_point;
    u8 *yaw;
    f32 goal_yaw;

    vars = *(u8 **)(moby + 0x68);
    if (vars[0x298] & 4) {
        look_point = D_L07_001DF41C_sda + (*(s32 *)(vars + 0x280) << 8) + 0x10;
    } else {
        u8 flag = vars[0x298];
        if (0.0f < *(f32 *)(vars + 0x138)) {
            if (flag & 1) {
                look_point = *(u8 **)(vars + 0x190) + 0x10;
            } else {
                look_point = vars + 0x70;
            }
        } else {
            if (flag & 2) {
                look_point = *(u8 **)(vars + 0x190) + 0x10;
            } else {
                look_point = vars + 0x70;
            }
        }
    }
    yaw = moby + 0xF8;
    goal_yaw = func_0038D160(*(f32 *)look_point - *(f32 *)(moby + 0x10),
                      *(f32 *)(look_point + 4) - *(f32 *)(moby + 0x14));
    func_L01_00448890((char *)yaw, (char *)vars + 0x144, 0, goal_yaw, *(f32 *)(vars + 0xA4),
                  *(f32 *)(vars + 0xA8), *(f32 *)(vars + 0xAC));
}
/* localdecomp:end func_L07_003B88F0 */

/* localdecomp:start func_L07_003B89C0 */
/* Calls fn if it is set; the first argument is not used. */
void func_L07_003B89C0(int unused, void (*callback)(void)) {
    if (callback)
        callback();
}
/* localdecomp:end func_L07_003B89C0 */

/* localdecomp:start func_L07_003B89E0 */
extern void func_L07_003A2380(s32, void *, s32, s32);

extern f32 func_L01_0040E4C0(void *);
extern void func_L07_003B8690(void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L07_003B8AE0(u8 *);

/* Sends the boss into its next attack (state 8, or 9 after the first phase). If it is 12 or more
   units from its home point it first leaps to a spot 7 units from home toward its current
   position. */
void func_L07_003B89E0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 from_home;
    s32 next_state;

    if (*(s16 *)(vars + 0x29E) == 0) {
        ((s32 (*)(s32, void *, s32, s32))func_L07_003A2380)(8, moby, 0, 100);
        *(s16 *)(vars + 0x29E) = 0x3E8;
    }
    vec_sub_ba(&from_home, moby + 0x10, vars + 0x70);
    from_home.z = 0.0f;
    next_state = 8;
    if (vars[0x296] != 0) {
        next_state = 9;
    }
    if (func_L01_0040E4C0(&from_home) < 144.0f) {
        func_L07_003B8690(moby, next_state);
        return;
    }
    func_0038CF68(&from_home, &from_home, 7.0f);
    vec_add_ab(vars + 0x270, vars + 0x70, &from_home);
    *(f32 *)(vars + 0x278) = *(f32 *)(*(u8 **)(vars + 0x190) + 0x18);
    vars[0x297] = next_state;
    vars[0x298] = 0;
    *(void **)(vars + 0x290) = func_L07_003B8AE0;
    func_L07_003B8690(moby, 10);
}
/* localdecomp:end func_L07_003B89E0 */

/* localdecomp:start func_L07_003B8AE0 */
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);

/* Travel callback: recomputes the leap destination 7 units from home toward the boss and adds
   the change in distance to the stored total. */
void func_L07_003B8AE0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 from_home;
    f32 old_distance;
    f32 new_distance;

    old_distance = func_0038CF38(moby + 0x10, vars + 0x270);
    vec_sub_ba(&from_home, moby + 0x10, vars + 0x70);
    from_home.z = 0.0f;
    func_0038CF68(&from_home, &from_home, 7.0f);
    vec_add_ab(vars + 0x270, vars + 0x70, &from_home);
    *(f32 *)(vars + 0x278) = *(f32 *)(*(u8 **)(vars + 0x190) + 0x18);
    new_distance = func_0038CF38(moby + 0x10, vars + 0x270);
    *(f32 *)(vars + 0x28C) += new_distance - old_distance;
}
/* localdecomp:end func_L07_003B8AE0 */

/* localdecomp:start func_L07_003B8BA0 */
extern f32 func_0038D160(f32, f32);
extern void func_L03_0032FAF0(f32 *, f32 *, f32, f32);
extern void func_L07_003B8690(void *, s32);

/* Leaps to a point 20 units from the target, on the side given by the angle from home to the
   target snapped to 45 degrees; state 6 follows. */
void func_L07_003B8BA0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *target = *(u8 **)(vars + 0x190);
    f32 angle;

    angle = func_0038D160(*(f32 *)(target + 0x10) - *(f32 *)(vars + 0x70),
                      *(f32 *)(target + 0x14) - *(f32 *)(vars + 0x74));
    func_L03_0032FAF0((f32 *)(vars + 0x270), (f32 *)(*(u8 **)(vars + 0x190) + 0x10),
                      (f32)(s32)(angle / 0.785398f) * 0.785398f, 20.0f);
    *(s32 *)(vars + 0x290) = 0;
    *(u8 *)(vars + 0x298) = 0;
    *(u8 *)(vars + 0x297) = 6;
    func_L07_003B8690(moby, 10);
}
/* localdecomp:end func_L07_003B8BA0 */

/* localdecomp:start func_L07_003B8C50 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *D_L07_001DF500_003B8C50;
extern void func_L07_003A2380(s32, void *, s32, s32);
extern void func_L07_003B8690(void *, s32);

/* Leaps to the position of the cuboid whose index is at pvars +0x284; state 14 follows. After
   the first phase it also queues announcer line 15. */
void func_L07_003B8C50(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    if (vars[0x296] == 1) {
        func_L07_003A2380(0xF, moby, 0, 0x64);
    }
    vars[0x299] = 0;
    *(u128_t *)(vars + 0x270) = *(u128_t *)(&D_L07_001DF500_003B8C50[(*(s32 *)(vars + 0x284) << 7) + 0x30]);
    vars[0x298] = 2;
    vars[0x297] = 0xE;
    *(s32 *)(vars + 0x290) = 0;
    func_L07_003B8690(moby, 10);
}
/* localdecomp:end func_L07_003B8C50 */

/* localdecomp:start func_L07_003B8CE0 */
extern void func_0038CF68(void *, void *, f32);
extern void func_L07_003B8690(void *, s32);

/* Leaps to a point 20 units from the target on the boss's side of it, at the target's height;
   state 5 follows. */
void func_L07_003B8CE0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    vars[0x299] = 1;
    vec_sub_ab(vars + 0x270, moby + 0x10, *(u8 **)(vars + 0x190) + 0x10);
    *(s32 *)(vars + 0x278) = 0;
    func_0038CF68(vars + 0x270, vars + 0x270, 20.0f);
    vec_add_ba(vars + 0x270, *(u8 **)(vars + 0x190) + 0x10, vars + 0x270);
    vars[0x298] = 1;
    *(s32 *)(vars + 0x290) = 0;
    vars[0x297] = 5;
    func_L07_003B8690(moby, 10);
    moby[0xBC] = 0;
}
/* localdecomp:end func_L07_003B8CE0 */

/* localdecomp:start func_L07_003B8D80 */
/* localdecomp:start func_L07_003B8D80 */
typedef int Q_003B8D80 __attribute__((mode(TI)));
extern u8 *D_L07_0021EC98[];
/* Throws a burst of 120 flame particles in random directions from above the moby. */
void func_L07_003B8D80(u8 *moby) {
    extern void func_003C4C18(void *, f32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern void func_00382760(void *, f32, f32, f32);
    extern s32 func_00382498(s32, s32);
    extern s32 func_0038DBD8(s32, s32, f32);
    extern s32 func_00382468(s32);
    extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    Q_003B8D80 position, velocity;
    f32 speed, angle, pitch, x, y, z;
    s32 life, color;
    s32 i;
    u8 *particle;
    i = 119;
    do {
        position=*(Q_003B8D80 *)(moby+0x10);
        func_003C4C18(&position, 2.0f);
        speed=func_003824E0(0.10000000894069672f,0.20000001788139343f);
        angle=func_00382538();
        pitch=func_003824E0(0.0f,0.785398006439209f);
        func_00382760(&velocity,speed,angle,pitch);
        func_003C4C18(&velocity,0.06000000238418579f);
        life=func_00382498(40,80);
        color=func_0038DBD8(0x808080,0xFFFFFF,func_003824E0(0.0f,1.0f));
        x=func_003824E0(210000.0f,315000.0f);
        y=func_003824E0(630000.0f,1050000.0f);
        z=func_003824E0(0.0020000000949949026f,0.004000000189989805f);
        particle=func_L01_0046FB40(&position,&velocity,life,color,func_00382468(2)?3:-3,96,0,x,y,z,0);
        if (particle) {
            u8 value=D_L07_0021EC98[0x7C][1];
            particle[3]=68;
            particle[2]=value;
        }
    } while (--i >= 0);
}
/* localdecomp:end func_L07_003B8D80 */
/* localdecomp:end func_L07_003B8D80 */

/* localdecomp:start func_L07_003B8F88 */
void func_L07_003B8FC0(void *, s32);

/* Sprays the jet particles from joints 2 and 3. */
void func_L07_003B8F88(void *moby) {
    func_L07_003B8FC0(moby, 2);
    func_L07_003B8FC0(moby, 3);
}
/* localdecomp:end func_L07_003B8F88 */

/* localdecomp:start func_L07_003B8FC0 */
typedef union { u128_t q; f32 f[4]; } V_003B8FC0;
__asm__(".extern D_L07_001DE4B0,4");
extern V_003B8FC0 D_L07_001DE4B0 __attribute__((section(".sdata")));
/* Sprays three jet particles from a joint of the moby, back along the joint's third axis tilted
   by 45 degrees. */
void func_L07_003B8FC0(void *moby,s32 joint) {
    extern void func_003C2EC0(void *,s32,void *);
    extern void func_0038D890(void *,void *,void *,f32);
    extern void func_0038CF68(void *,void *,f32);
    extern void func_003C4C18(void *,f32);
    extern f32 func_003824E0(f32,f32);
    extern void func_0038CE20(void *,void *,f32);
    extern void func_L01_0046E078(s32,void *,void *,void *,s32);
    V_003B8FC0 matrix[4],direction,position,velocity;
    V_003B8FC0 *config=&D_L07_001DE4B0;
    s32 i;
    f32 speed;
    func_003C2EC0(moby,joint,matrix);
    vec_neg(&direction,&matrix[2]);
    func_0038D890(&direction,&direction,&matrix[1],0.7853981852531433f);
    func_0038CF68(&direction,&direction,1.0f);
    for(i=0;i<3;i++) {
        position.q=matrix[3].q;
        func_003C4C18(&position,0.1f);
        speed=func_003824E0(0.20000001788139343f,0.24000000953674316f);
        func_0038CE20(&velocity,&direction,speed);
        func_L01_0046E078(0,&position,&velocity,config,i<2);
        config++;
    }
}
/* localdecomp:end func_L07_003B8FC0 */
