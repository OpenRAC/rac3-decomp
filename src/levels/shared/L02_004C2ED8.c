#include "common.h"

/* localdecomp:start func_L02_004C2ED8 */
/* from rac2-decomp's func_L03_002B8708 */
/* log:
 * v1: rewrite from retail (j-form VU0, no in-body externs): 294 diff (default as: .lit4 constants)
 * v2: --as ps2as, switch (form), sb 0x5A/0x5B order: 55 diff
 * v4: one shared return 1 at the end (if (apply) ... else if (!timer)): VU tail lines up
 * v5: two vec_add_ba (hero.F0 += move, hero.110 += move; CSE'd lqc2 + spill as retail)
 * v6: `other` local for the 0x4EB/0x558/0x1C5F test (rac2's form): 20 diff, early returns only
 * v7: state tests in one if, 0x74 and 0x31 separate: 2 diff; plain small D_L02_001D6694: MATCH
 *     with divs row [1], --flags=-mvu0-use-vf0-vf2 --as ps2as (levels 02 and 09)
 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    vu0_v4 pos;
    u8 pad90[0x60];
    vu0_v4 vel;
    u8 pad100[0x10];
    vu0_v4 vel2;
    u8 pad120[0xBC];
    s16 timer;
    u8 pad1DE[0x3E];
    s16 timer2;
    u8 pad21E[0x16];
    s32 blocked;
    u8 pad238[0x1241];
    u8 grounded;
    u8 pad147A[0x236];
    s32 camera;
    u8 pad16B4[0xF0C];
    u8 *target;
    s32 mode;
    s32 pad25C8;
    s32 state;
    u8 pad25D0[0x14];
    u8 form;
    u8 pad25E5[0x223];
    u8 *interacted;
    u8 pad280C[0x44];
    s32 active;
} Hero_004C2ED8;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 direction;
    u8 *target;
    u32 flags;
    u8 kind;
    u8 pad29[3];
    f32 amount;
    u32 flags30;
    s32 pad34;
    u8 *owner;
    s32 pad3C;
} Contact_004C2ED8;

extern Hero_004C2ED8 D_001A4BE0;
extern vu0_v4 D_001A4CD0[];
extern s32 D_L02_001D6694;
extern Contact_004C2ED8 D_L02_001EC2C0[];
extern u8 D_00142660[];
extern s16 D_001426A0 __attribute__((section(".data")));
extern s32 func_L01_0041A4F0(void);
extern f32 func_L01_004C93D8(void);
extern f32 func_L01_004C9360(f32);
extern f32 func_L01_004DFE88(s32);
extern void func_L01_004E1560(void);
extern void func_L01_005110E8(void *, s32, f32, f32, f32);
extern void func_L02_004D36C0(s32, s32);
extern u8 *func_L01_00447490(void *, s32, s32);
extern void func_L01_004DFEA0(s32);
extern void func_L01_003F1F20(s32, s32);
extern void func_L01_004F4E70(s32, s32);
extern void func_L01_004ED838(void *, s32, f32, f32);
extern void func_L01_00511618(void *, void *, f32);

/* Handles a hit queued on the hero: returns 0 if he cannot be hurt now or nothing hits. Scales
   the damage by shield or armor; with apply set, picks the reaction state and adds the knockback
   to his velocity, else only takes the health. */
s32 func_L02_004C2ED8(s32 apply) {
    Contact_004C2ED8 *contact;
    vu0_v4 knockback;
    u8 *other;
    s32 armor;
    s32 marked_push;
    f32 lift;

    if (D_001A4BE0.state == 20 || D_001A4BE0.state == 7) {
        return 0;
    }
    if (D_001A4BE0.mode == 0x74) {
        return 0;
    }
    if (D_001A4BE0.mode == 0x31) {
        return 0;
    }
    if (D_001A4BE0.timer != 0) {
        return 0;
    }
    if (D_L02_001D6694 != 0) {
        return 0;
    }
    D_001A4BE0.interacted = 0;
    if (D_001A4BE0.target[0xA8] == 0xFF) {
        return 0;
    }
    contact = &D_L02_001EC2C0[D_001A4BE0.target[0xA8]];
    if (contact->owner != D_001A4BE0.target) {
        return 0;
    }
    if (!(contact->flags & 9)) {
        return 0;
    }
    if (D_001A4BE0.blocked != 0) {
        return 0;
    }
    if (contact->amount != 0.0f && func_L01_0041A4F0() != 0 && D_001A4BE0.form != 5) {
        D_00142660[0x5A] = 0;
        D_00142660[0x5B] = 0;
    }
    if (func_L01_004C93D8() != 0.0f && D_001A4BE0.form == 0 && !(contact->flags & 0x20000000)) {
        contact->amount = func_L01_004C9360(contact->amount);
        if (contact->amount == 0.0f) {
            return 0;
        }
    }
    if ((contact->flags & 0x20000000) && D_001A4BE0.form == 0) {
        armor = D_001426A0;
        if (armor > 4) {
            armor = 4;
        }
        if (armor < 0) {
            armor = 0;
        }
        contact->amount /= func_L01_004DFE88(armor);
    }
    D_001A4BE0.interacted = contact->target;
    if (apply) {
        func_L01_004E1560();
        marked_push = 0;
        if (contact->flags30 & 1) {
            knockback = contact->direction;
            if (contact->direction.w == 5627.9248046875f) {
                marked_push = 1;
            }
        } else if (contact->target) {
            vec_sub_ba(&knockback, &D_001A4BE0.pos, contact->target + 0x10);
        } else {
            func_L01_005110E8(&knockback, 0, -1.0f, 0.0f, 0.0f);
        }
        switch (D_001A4BE0.form) {
        case 0:
            other = D_001A4BE0.interacted;
            if (other != 0 && (*(s16 *)(other + 0xAA) == 0x4EB || *(s16 *)(other + 0xAA) == 0x558 || *(s16 *)(other + 0xAA) == 0x1C5F)) {
                func_L02_004D36C0(0x82, 1);
                return 1;
            }
            if ((D_001A4BE0.mode == 1 || D_001A4BE0.mode == 0x1D || D_001A4BE0.camera == 2) && !(contact->flags & 8)) {
                other = func_L01_00447490(D_001A4BE0.target, 1, 0);
                if (other) {
                    func_L01_004DFEA0(*(f32 *)(other + 0x2C));
                }
                if (D_001A4BE0.active == 0) {
                    func_L02_004D36C0(0x16, 1);
                } else {
                    func_L01_003F1F20(0x12, 0);
                }
                D_001A4BE0.timer = 0x40;
                if (D_001A4BE0.timer2 == 0) {
                    D_001A4BE0.timer2 = 15;
                }
                func_L01_004F4E70(20, 0);
                return 0;
            }
            if (D_001A4BE0.state == 18) {
                func_L02_004D36C0(0x77, 1);
            } else if (D_001A4BE0.state == 17) {
                func_L02_004D36C0(0x78, 1);
            } else if (contact->flags & 8) {
                func_L02_004D36C0(0x91, 1);
            } else {
                func_L02_004D36C0(0x16, 1);
            }
            if (D_001A4BE0.mode == 0x91) {
                qzero(&knockback);
            } else {
                lift = 0.066000007f;
                if (D_001A4BE0.grounded) {
                    lift = 0.0f;
                }
                func_L01_004ED838(&knockback, marked_push, lift, 0.034000002f);
                if (marked_push && contact->kind == 4) {
                    func_L01_00511618(&knockback, &knockback, 2.0f);
                }
            }
            break;
        case 3:
            func_L02_004D36C0(0x55, 1);
            func_L01_004ED838(&knockback, marked_push, 0.10000001f, 0.048000004f);
            break;
        }
        vec_add_ba(&D_001A4BE0.vel, &D_001A4BE0.vel, &knockback);
        vec_add_ba(&D_001A4BE0.vel2, &D_001A4BE0.vel2, &knockback);
    } else if (D_001A4BE0.timer == 0) {
        other = func_L01_00447490(D_001A4BE0.target, 1, 0);
        if (other) {
            func_L01_004DFEA0(*(f32 *)(other + 0x2C));
        } else {
            func_L01_004DFEA0(1);
        }
        D_001A4BE0.timer = 0x40;
    }
    return 1;
}
/* localdecomp:end func_L02_004C2ED8 */
