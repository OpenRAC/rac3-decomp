#include "common.h"

typedef struct Eff_00423528 {
    f32 f0;
    u8 pad4[0x1A];
    u16 f1E;
} Eff_00423528;
typedef struct Mob_00423528 {
    f32 p0[3];
    f32 pad0C;
    f32 p10[3];
    u8 pad1C[0x15];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x62];
    s32 f98;
    u8 pad9C[0x5C];
    f32 fF8;
} Mob_00423528;
typedef struct Aux_00423528 {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} Aux_00423528;
typedef struct Self_00423528 {
    u8 pad0[0x24];
    Aux_00423528 *f24;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[0x62];
    s32 f98;
} Self_00423528;
typedef struct Obj_00423528 {
    u8 pad0[0x30];
    f32 f30;
    u8 pad34[0x3C];
    s32 respawn_delay;
    s32 taken_frame;
    Mob_00423528 *held_model;
    u8 pad7C[8];
    s32 f84;
    s32 collector_uid;
} Obj_00423528;

/* localdecomp:start func_L40_00423528 */
#include "vu0.h"

__asm__(".extern D_L40_00241640, 16");
__asm__(".extern D_L40_002412DC, 16");
__asm__(".extern D_L40_00241120, 16");
extern s8 *D_L40_00241640;
extern s32 D_L40_002412DC;
extern s32 *D_L40_00241120;
extern s32 D_001A5DF8[];

extern s32 func_L01_004561B8(u8 *);
extern s32 func_L40_00422608(u8 *);
extern s32 func_L40_00545BF0(void);
extern s32 func_L40_004224F8(u8 *);
extern s32 func_L39_00672208(s32);
extern s32 func_L39_00672190(s32);
extern void func_003C2880(u8 *);
extern s32 func_L39_0066C828(u8 *, s32, s32);
extern s32 func_L40_00422D58(u8 *);
extern s32 func_L40_00422BC8(s32);
extern void func_L40_004224A0(u8 *, s32);
extern void func_L40_00423BD8(u8 *);
extern void func_L39_0061C1E0(u8 *, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern s32 func_L40_00422550(u8 *);
extern void func_L40_00423CB0(u8 *);
extern void func_L39_005F2FF8(void *, s32);
extern s32 func_L40_005406C0(u8 *);
extern u8 *func_L01_00447490(u8 *, s32, s32);
extern void func_L40_00424540(u8 *, s32, void *);
extern u8 *func_L39_0061CF40(s32);
extern s32 func_L47_0041F2F0(u8 *);
extern void func_L40_00422870(u8 *, u8 *);
extern s32 func_L40_004224E0(u8 *);
extern s32 func_L40_00422560(u8 *);
extern s32 func_L40_00422540(u8 *);
extern f32 func_0038DAB8(f32, f32);
extern void func_003C4840(void *, void *, f32);
extern void func_0038D850(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L40_00424920(u8 *);
extern u8 *func_L39_0061BF38(s32);
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_L40_00422D80(u8 *, u8 *);
extern u8 *func_L39_0061BFB0(s32);
extern s32 func_L40_00423E90(u8 *, u8 *);
extern void func_L40_00422570(u8 *);


static __inline__ void setf_00423528(Eff_00423528 *e) {
    e->f1E |= 1;
}


/* pickup_update: Moby update of an item pickup. State 0 boots it (removed when it does not belong in this mode or map, otherwise made a guber, its item chosen and put on the ground by pickup_drop_to_ground);
 * 1 waits to be shot or touched; 2 reappears after 0x4C frames; 3 and 4 are the idle spinning states (the held item model turns about its pole); 5 is being picked up; 6 waits for the respawn.
 * @param self the pickup moby.
 */
void func_L40_00423528(u8 *moby) {
    Obj_00423528 *pvar;
    u8 *hit;
    u8 *attacker;
    s32 i;
    s32 a;
    s32 b;
    s32 is_structure_pickup;
    s32 send_use;

    pvar = *(Obj_00423528 **)(moby + 0x68);
    if ((*(u16 *)(moby + 0x34) & 0x80) && D_L40_002412DC == 4) {
        return;
    }
    setf_00423528((Eff_00423528 *)&pvar->f30);
    switch (moby[0x20]) {
    case 0:
        if (func_L01_004561B8(moby) != 0) {
            if (func_L40_00422608(moby) != 0) {
                a = func_L40_00545BF0();
                is_structure_pickup = func_L40_004224F8(moby);
                if (is_structure_pickup == 0 || (a != 0 && (a != 1 || func_L39_00672208(1) == 0))) {
                    goto L1C;
                }
            }
            func_003C2880(moby);
            return;
        L1C:
            func_L39_0066C828(moby, -1, 1);
            pvar->respawn_delay = pvar->respawn_delay * 1000;
            if (is_structure_pickup != 0) {
                s32 new_class = 0x1F1E;
                s32 item_slot;
                item_slot = func_L40_00422D58(moby);
                if (func_L40_00545BF0() == 1) {
                    for (i = 0; i < 8; i++) {
                        a = func_L39_00672190(i);
                        if (func_L39_00672208(a) != 0) {
                            new_class = func_L40_00422BC8(a);
                            break;
                        }
                    }
                }
                if (((D_L40_00241640[0x199] >> item_slot) & 1) == 0) {
                    func_L40_004224A0(moby, new_class);
                }
            }
            func_L40_00423BD8(moby);
            func_L39_0061C1E0(moby, -1);
            moby[0xBE] &= 0xE7;
            pvar->f30 = 0;
            *(u16 *)(moby + 0x34) &= 0xEFFF;
        }
        if (pvar->f84 != 0) {
            func_L01_004450F0(moby, 1, -1);
            pvar->f30 = 1.0f;
            *(u16 *)(moby + 0x34) |= 0x1000;
            if (func_L40_00422550(moby) != 0) {
                func_L40_00423CB0(moby);
            }
        } else {
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            *(s32 *)(moby + 0x98) = 0;
            func_L39_005F2FF8(moby, 1);
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    case 1:
        if (func_L40_005406C0(moby) == 0) {
            hit = func_L01_00447490(moby, 0x0B030001, 0);
            if (hit != 0) {
                if (*(u32 *)(hit + 0x24) == 0x2000000) {
                    hit = 0;
                }
            }
            moby[0xA8] = 0xFF;
            send_use = 0;
            attacker = 0;
            if (hit != 0 && *(f32 *)(hit + 0x2C) > 0.0f) {
                func_L40_00424540(moby, 0, hit);
                func_L01_004450F0(moby, 2, -1);
                if (*(s32 *)(hit + 0x20) != 0) {
                    attacker = func_L39_0061CF40(*(s32 *)(hit + 0x20));
                    if (attacker != 0) {
                        send_use = attacker[0x1A14] != 0;
                    }
                }
            }
            if (send_use != 0 && func_L47_0041F2F0(moby) == 0) {
                func_L40_00422870(moby, attacker);
            }
        }
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            func_L39_005F2FF8(moby, 1);
        }
        *(u16 *)(moby + 0x96) += 1;
        if (*(u16 *)(moby + 0x96) >= 0x4C) {
            func_L01_004450F0(moby, 1, -1);
            *(u16 *)(moby + 0x34) &= 0xFFBE;
            ((Self_00423528 *)moby)->f34 |= ((Self_00423528 *)moby)->f24->f44 & 0x1000;
            ((Self_00423528 *)moby)->f98 = ((Self_00423528 *)moby)->f24->f10;
        }
        break;
    case 3:
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L39_005F2FF8(moby, 1);
        func_L01_004450F0(moby, 4, -1);
        moby[0xA8] = 0xFF;
        break;
    case 4:
        if (func_L40_004224E0(moby) != 0 || func_L40_00422560(moby) != 0 || func_L40_00422540(moby) != 0) {
            if (pvar->held_model != 0) {
                vu0_v4 spin;
                vu0_v4 up_axis;
                vu0_v4 offset;
                up_axis = *(vu0_v4 *)(moby + 0xE0);
                pvar->held_model->fF8 = func_0038DAB8(pvar->held_model->fF8, 0.094247788f);
                func_003C4840(&spin, &up_axis, 0.094247788f);
                offset.x = pvar->held_model->p10[0] - pvar->held_model->p0[0] * 0.0009765625f;
                offset.y = pvar->held_model->p10[1] - pvar->held_model->p0[1] * 0.0009765625f;
                offset.z = pvar->held_model->p10[2] - pvar->held_model->p0[2] * 0.0009765625f;
                func_0038D850(&offset, &offset, &spin);
                vec_add_ab(pvar->held_model->p10, moby + 0x10, &offset);
                func_0038CF68(&up_axis, &up_axis, 0.75f);
                vec_add_ba(pvar->held_model->p10, pvar->held_model->p10, &up_axis);
            }
        }
        if (pvar->held_model == 0 || pvar->held_model->f31 != 0) {
            func_L40_00424920(moby);
        }
        for (a = 0; a < *D_L40_00241120; a++) {
            u8 *player = func_L39_0061BF38(a);
            if (player != 0 && func_L01_0040E548(player + 0xA0, moby + 0x10) < 4.0f && func_L40_00422D80(player, moby) != 0) {
                if (pvar->held_model != 0) {
                    pvar->held_model->f34 |= 0x41;
                    pvar->held_model->f34 &= 0xEFFF;
                    pvar->held_model->f98 = 0;
                    func_L39_005F2FF8(pvar->held_model, 1);
                }
                pvar->collector_uid = *(s32 *)player;
                func_L01_004450F0(moby, 5, -1);
                return;
            }
        }
        break;
    case 5:
        *(u16 *)(moby + 0x96) += 1;
        if (*(u16 *)(moby + 0x96) >= 0x4C) {
            u8 *player = func_L39_0061BFB0(pvar->collector_uid);
            if (player != 0 && player[0x1A14] != 0 && func_L40_00423E90(moby, player) != 0) {
                *(s32 *)(moby + 0x98) = 0;
                *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                func_L39_005F2FF8(moby, 1);
                func_L40_00422570(moby);
                pvar->taken_frame = D_001A5DF8[0];
                func_L01_004450F0(moby, 6, -1);
            } else {
                func_L01_004450F0(moby, 4, -1);
            }
        }
        break;
    case 6:
    default:
        break;
    }
}
/* localdecomp:end func_L40_00423528 */

/* localdecomp:start func_L40_00423BD8 */
#include "vu0.h"

typedef struct G_00423BD8 {
    u8 pad0[0x18];
    s32 w18;
    u8 pad1C[0x20 - 0x1C];
    vu0_q q20;
} G_00423BD8;

extern G_00423BD8 D_L40_0025B980;
extern s32 func_L40_00422550(u8 *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
extern s32 func_L40_00422AE8(s32);

/* Puts an item pickup on the ground: when it is not a health pickup, casts a line down and snaps
   it to the hit point; then stores its item index (pickup_class_to_item_index) in pVar +0x7C.
   @param moby the pickup moby */
void func_L40_00423BD8(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    vu0_v4 from;
    vu0_v4 to;

    if (func_L40_00422550(moby) == 0) {
        func_0038CF68(&from, moby + 0xE0, 0.5f);
        vec_add_ba(&from, &from, moby + 0x10);
        func_0038CF68(&to, moby + 0xE0, -20.0f);
        vec_add_ab(&to, &to, moby + 0x10);
        if (func_003D3CB0(&from, &to, 0x22, 0, 0) != 0 && D_L40_0025B980.w18 == 0) {
            *(vu0_q *)(moby + 0x10) = D_L40_0025B980.q20;
        }
    }
    *(s32 *)(pvar + 0x7C) = func_L40_00422AE8(*(s16 *)(moby + 0xAA));
}
/* localdecomp:end func_L40_00423BD8 */
