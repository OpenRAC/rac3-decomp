#include "common.h"

/* localdecomp:start func_L04_003D0968 */
typedef struct V_003D0968 V_003D0968;
typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x68 - 0x21];
    V_003D0968 *vars;
    u8 pad6C[0x78 - 0x6C];
    s32 color;
    u8 pad7C[0x90 - 0x7C];
    s32 w90;
} M_003D0968;
struct V_003D0968 {
    u8 pad0[0x40];
    f32 f40;
    u8 pad44[0x70 - 0x44];
    s32 w70;
    u8 pad74[0x90 - 0x74];
    s32 w90;
    M_003D0968 *p94;
    u8 pad98[0x9C - 0x98];
    M_003D0968 *p9C;
    void *pA0;
    s32 wA4;
};
typedef void (*Fn_003D0968)(void *, s32);

extern s32 D_L04_001DF940;
extern s32 D_L04_001DEAE0; __asm__(".extern D_L04_001DEAE0, 4");
extern s32 D_L04_001DEAE4; __asm__(".extern D_L04_001DEAE4, 4");
extern s32 D_L04_001DEAE8; __asm__(".extern D_L04_001DEAE8, 4");
extern s32 D_L04_001DEAEC; __asm__(".extern D_L04_001DEAEC, 4");
extern s32 D_L04_001DEAF0; __asm__(".extern D_L04_001DEAF0, 4");
extern s32 D_L04_001DEAF4; __asm__(".extern D_L04_001DEAF4, 4");
extern s32 D_L04_001DEAF8; __asm__(".extern D_L04_001DEAF8, 4");
extern s32 D_L04_001DEAFC; __asm__(".extern D_L04_001DEAFC, 4");
extern s32 D_L04_001DEB00; __asm__(".extern D_L04_001DEB00, 4");
extern s32 func_L04_003D0C40(M_003D0968 *, V_003D0968 *);
extern s32 func_L01_004561B8(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_003824E0(f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void (**func_L01_0043B548(s32, s32))(u8 *);
extern void func_L01_00456230(void *, s32);
extern void func_L03_003B1DD0(void *);
extern s32 func_L01_004AA710(void *, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00404A10(void *, void *);
extern void func_L04_003D1420();

/* Update for one node of an ordered chain (pvar +0x90 is its place in it): waits its turn,
   watches its control object's progress, and once complete signals its neighbors, loops a sound
   and draws a beam to the next node. */
void func_L04_003D0968(M_003D0968 *moby) {
    V_003D0968 *pvars = moby->vars;
    V_003D0968 *control_pvars;

    if (moby->state == 0 && func_L04_003D0C40(moby, pvars) == 0) {
        return;
    }
    switch (moby->state) {
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            moby->color = D_L04_001DEAE0;
            if (pvars->w90 == -1) {
                func_L01_004450F0(moby, 3, -1);
            }
        }
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            if (pvars->w90 == -2) {
                func_L01_004450F0(moby, 3, -1);
            }
            if (pvars->p9C != 0) {
                pvars->p9C->state = 7;
            }
        }
        if (D_L04_001DF940 % D_L04_001DEAEC != 0) {
            break;
        }
        if (pvars->p9C == 0) {
            break;
        }
        moby->color = func_0038DBD8(D_L04_001DEAE4, D_L04_001DEAE8, func_003824E0(0.0f, 1.0f));
        control_pvars = pvars->p9C->vars;
        if (control_pvars->f40 > 0.0f) {
            s32 full_color = func_0038DBD8(D_L04_001DEAF0, D_L04_001DEAF4, func_003824E0(0.0f, 1.0f));
            moby->color = func_0038DBD8(moby->color, full_color, control_pvars->f40);
            if (control_pvars->f40 == 1.0f) {
                func_L01_004450F0(moby, 3, -1);
            }
        }
        break;
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            if (pvars->w70 != 0) {
                ((Fn_003D0968 *)func_L01_0043B548(6625, 108))[2](moby, 1);
            } else {
                func_L01_00456230(moby, 1);
            }
            if (pvars->pA0 != 0) {
                func_L03_003B1DD0(pvars->pA0);
            }
            if (pvars->p94 != 0) {
                if (pvars->p94->w90 == -2) {
                    func_L01_004450F0(pvars->p94, 3, -1);
                } else {
                    func_L01_004450F0(pvars->p94, 2, -1);
                }
            }
        }
        if (func_L01_004AA710(moby, pvars->wA4) == 0) {
            pvars->wA4 = func_003A52A0(0, 4, moby);
        }
        if (D_L04_001DF940 % D_L04_001DEB00 == 0) {
            moby->color = func_0038DBD8(D_L04_001DEAF8, D_L04_001DEAFC, func_003824E0(0.0f, 1.0f));
        }
        if (pvars->p94 != 0) {
            func_L01_00404A10(func_L04_003D1420, moby);
        }
        break;
    }
}
/* localdecomp:end func_L04_003D0968 */

/* localdecomp:start func_L04_003D0C40 */
#include "vu0.h"

extern u16 *D_L04_0021C9A0[];
__asm__(".extern D_L04_001DFD9C, 16");
extern u8 *D_L04_001DFD9C;
__asm__(".extern D_L04_001DFDD8, 4");
extern s32 D_L04_001DFDD8;
__asm__(".extern D_L04_001DEB10, 4");
extern f32 D_L04_001DEB10;
__asm__(".extern D_L04_001DEB20, 4");
extern f32 D_L04_001DEB20;
typedef void (*Fn_L04_003D0C40)(u8 *);
extern void func_L01_00456230(void *, s32);
extern Fn_L04_003D0C40 *func_L01_0043B548(s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern u8 *func_003C24B0(s32, s32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038D308(void *, void *);
extern void func_003C7C38(void *);
extern f32 func_0038DAB8(f32, f32);
extern u8 *func_L04_003E2390(void *, vu0_v4 *, vu0_v4 *, s32, s32, f32, f32, f32);
extern void func_L01_004450F0(void *, s32, s32);

/* Initializes a chain node: finds the next node in its moby group, then, unless it is an end
   marker (-1 or -2), spawns its control object (class 0xB57) and an automatic turret. Returns 0
   if class 0x19E1's handler takes over, else 1. */
s32 func_L04_003D0C40(M_003D0968 *node, V_003D0968 *node_pvars) {
    u8 *moby = (u8 *)node;
    u8 *pvars = (u8 *)node_pvars;
    u16 *member;
    u8 *other;
    u8 *moby_class;
    u8 *control_pvars;
    vu0_v4 turret_pos;
    vu0_v4 turret_angles;

    func_L01_00456230(moby, 0);
    pvars[0x38] = 1;
    *(s32 *)(pvars + 0xA4) = -1;
    if (*(s32 *)(pvars + 0x70) > 0) {
        Fn_L04_003D0C40 *handler = func_L01_0043B548(0x19E1, 0x6C);
        *(s32 *)(pvars + 0x70) = -1;
        pvars[0x7E] = 4;
        handler[0](moby);
        return 0;
    found2:
        *(u8 **)(pvars + 0x94) = other;
        goto test3;
    found13:
        *(u8 **)(pvars + 0x94) = other;
        goto join;
    }
    *(u8 **)(pvars + 0x94) = 0;
    /* Dead store: e is set again before any read, and flow deletes it with its test. gcse needs the
       test: it is the first QImode load of m[0x21], so that load takes the lowest index in gcse's
       expression table (dumps -da: index 2, before hi(D_L04_0021C9A0) and ze(m[0x21])). PRE inserts
       its copies at the end of each search's setup in index order, so retail's QI, hi, ze, and cse2
       then reads the QImode copy from the setup's lbu (memory_extend_rtx), not from the ze copy.
       Without it 16 differences. Precedent: func_L01_0036B670 (#254, dead initialisers that size
       gcse's expression table), func_L05_0032A4D8. */
    /* FAKEMATCH: dead store; its QImode read of m[0x21] orders gcse's PRE copies as retail. */
    if (moby[0x21] == 0xFF) {
        other = 0;
    }
    if (*(s32 *)(pvars + 0x90) == -1) {
        member = D_L04_0021C9A0[moby[0x21]];
        /* do { } while (0) as in rac2 src/game/0034CEA0-menu-g8.c: cse1 needs its loop-end note. After
           `goto join` the note sits between the barrier and the else-if's label, so
           cse_end_of_basic_block does not follow the -1 test's branch into the else-if test. That
           test then reloads +0x90, as retail does, and gcse copies the load to $t2 for the second
           search. A plain while with a fall-through end gives 28. */
        /* FAKEMATCH: do { } while (0) group; stops cse1 following the -1 test into the else-if. */
        do {
            while (moby[0x21] != 0xFF && moby[0x21] <= D_L04_001DFDD8 && member != 0 &&
                   ((s16)member[-1] >= 0 || member == D_L04_0021C9A0[moby[0x21]])) {
                other = D_L04_001DFD9C + ((*member & 0x7FFF) << 8);
                if (other == 0) {
                    break;
                }
                if (*(s32 *)(*(u8 **)(other + 0x68) + 0x90) == 1) {
                    goto found13;
                }
                member++;
            }
            goto join;
        } while (0);
    } else if (*(s32 *)(pvars + 0x90) >= -1) {
        member = D_L04_0021C9A0[moby[0x21]];
        while (moby[0x21] != 0xFF && moby[0x21] <= D_L04_001DFDD8 && member != 0 &&
               ((s16)member[-1] >= 0 || member == D_L04_0021C9A0[moby[0x21]])) {
            other = D_L04_001DFD9C + ((*member & 0x7FFF) << 8);
            if (other == 0) {
                break;
            }
            if (*(s32 *)(*(u8 **)(other + 0x68) + 0x90) == *(s32 *)(pvars + 0x90) + 1) {
                goto found2;
            }
            member++;
        }
    test3:
        if (*(u8 **)(pvars + 0x94) == 0) {
            member = D_L04_0021C9A0[moby[0x21]];
            while (moby[0x21] != 0xFF && moby[0x21] <= D_L04_001DFDD8 && member != 0 &&
                   ((s16)member[-1] >= 0 || member == D_L04_0021C9A0[moby[0x21]])) {
                other = D_L04_001DFD9C + ((*member & 0x7FFF) << 8);
                if (other == 0) {
                    break;
                }
                if (*(s32 *)(*(u8 **)(other + 0x68) + 0x90) == -2) {
                    goto found13;
                }
                member++;
            }
        }
    }
join:
    if (*(s32 *)(pvars + 0x90) == -2 || *(s32 *)(pvars + 0x90) == -1) {
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
        *(s32 *)(moby + 0x98) = 0;
        func_L01_004AA7E8(moby, 1);
        *(u8 **)(pvars + 0x9C) = 0;
        *(u8 **)(pvars + 0xA0) = 0;
    } else {
        moby_class = *(u8 **)(moby + 0x24);
        *(u16 *)(moby + 0x34) &= ~0x41;
        *(u16 *)(moby + 0x34) |= *(u16 *)(moby_class + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
        *(u8 **)(pvars + 0x9C) = func_003C24B0(0xB57, 0xA0);
        (*(u8 **)(pvars + 0x9C))[0x30] = moby[0x30];
        *(u16 *)(*(u8 **)(pvars + 0x9C) + 0x32) = *(u16 *)(moby + 0x32);
        control_pvars = *(u8 **)(*(u8 **)(pvars + 0x9C) + 0x68);
        *(s32 *)(control_pvars + 0x60) = *(s32 *)(pvars + 0x98);
        *(f32 *)(control_pvars + 0x68) = 1.0f;
        *(s32 *)(control_pvars + 0x74) = -1;
        *(s32 *)(control_pvars + 0x90) = -1;
        *(f32 *)(control_pvars + 0x70) = 3.5f;
        *(s32 *)(control_pvars + 0x6C) = 0;
        func_0038D000(*(u8 **)(pvars + 0x9C) + 0x10, &D_L04_001DEB10, moby + 0xC0);
        vec_add_ba(*(u8 **)(pvars + 0x9C) + 0x10, *(u8 **)(pvars + 0x9C) + 0x10, moby + 0x10);
        *(vu0_q *)(*(u8 **)(pvars + 0x9C) + 0xF0) = *(vu0_q *)(moby + 0xF0);
        func_0038D308(*(u8 **)(pvars + 0x9C) + 0xC0, *(u8 **)(pvars + 0x9C) + 0xF0);
        *(f32 *)(control_pvars + 0x7C) = *(f32 *)(*(u8 **)(pvars + 0x9C) + 0x18);
        *(s32 *)(control_pvars + 0x40) = 0;
        func_L01_00456230(*(u8 **)(pvars + 0x9C), 0);
        (*(u8 **)(pvars + 0x9C))[0x20] = 6;
        func_003C7C38(*(u8 **)(pvars + 0x9C));
        func_0038D000(&turret_pos, &D_L04_001DEB20, moby + 0xC0);
        vec_add_ab(&turret_pos, &turret_pos, moby + 0x10);
        *(vu0_q *)&turret_angles = *(vu0_q *)(moby + 0xF0);
        turret_angles.z = func_0038DAB8(turret_angles.z, 3.14159274f);
        *(u8 **)(pvars + 0xA0) = func_L04_003E2390(moby, &turret_pos, &turret_angles, *(s32 *)(pvars + 0x80), *(s32 *)(pvars + 0x88),
                                               *(f32 *)(pvars + 0x84), *(f32 *)(pvars + 0x8C), pvars[0x44]);
        (*(u8 **)(pvars + 0xA0))[0x30] = moby[0x30];
        *(u16 *)(*(u8 **)(pvars + 0xA0) + 0x32) = *(u16 *)(moby + 0x32);
        func_003C7C38(*(u8 **)(pvars + 0xA0));
    }
    if (*(s32 *)(pvars + 0x90) == -3) {
        func_L01_004450F0(moby, 2, -1);
    } else {
        func_L01_004450F0(moby, 1, -1);
    }
    return 1;
}
/* localdecomp:end func_L04_003D0C40 */
