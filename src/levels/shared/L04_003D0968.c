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

void func_L04_003D0968(M_003D0968 *self) {
    V_003D0968 *v = self->vars;
    V_003D0968 *o;

    if (self->state == 0 && func_L04_003D0C40(self, v) == 0) {
        return;
    }
    switch (self->state) {
    case 1:
        if (func_L01_004561B8(self) != 0) {
            self->color = D_L04_001DEAE0;
            if (v->w90 == -1) {
                func_L01_004450F0(self, 3, -1);
            }
        }
        break;
    case 2:
        if (func_L01_004561B8(self) != 0) {
            if (v->w90 == -2) {
                func_L01_004450F0(self, 3, -1);
            }
            if (v->p9C != 0) {
                v->p9C->state = 7;
            }
        }
        if (D_L04_001DF940 % D_L04_001DEAEC != 0) {
            break;
        }
        if (v->p9C == 0) {
            break;
        }
        self->color = func_0038DBD8(D_L04_001DEAE4, D_L04_001DEAE8, func_003824E0(0.0f, 1.0f));
        o = v->p9C->vars;
        if (o->f40 > 0.0f) {
            s32 c = func_0038DBD8(D_L04_001DEAF0, D_L04_001DEAF4, func_003824E0(0.0f, 1.0f));
            self->color = func_0038DBD8(self->color, c, o->f40);
            if (o->f40 == 1.0f) {
                func_L01_004450F0(self, 3, -1);
            }
        }
        break;
    case 3:
        if (func_L01_004561B8(self) != 0) {
            if (v->w70 != 0) {
                ((Fn_003D0968 *)func_L01_0043B548(6625, 108))[2](self, 1);
            } else {
                func_L01_00456230(self, 1);
            }
            if (v->pA0 != 0) {
                func_L03_003B1DD0(v->pA0);
            }
            if (v->p94 != 0) {
                if (v->p94->w90 == -2) {
                    func_L01_004450F0(v->p94, 3, -1);
                } else {
                    func_L01_004450F0(v->p94, 2, -1);
                }
            }
        }
        if (func_L01_004AA710(self, v->wA4) == 0) {
            v->wA4 = func_003A52A0(0, 4, self);
        }
        if (D_L04_001DF940 % D_L04_001DEB00 == 0) {
            self->color = func_0038DBD8(D_L04_001DEAF8, D_L04_001DEAFC, func_003824E0(0.0f, 1.0f));
        }
        if (v->p94 != 0) {
            func_L01_00404A10(func_L04_003D1420, self);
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

s32 func_L04_003D0C40(M_003D0968 *mm, V_003D0968 *vv) {
    u8 *m = (u8 *)mm;
    u8 *v = (u8 *)vv;
    u16 *p;
    u8 *e;
    u8 *c;
    u8 *cv;
    vu0_v4 pos;
    vu0_v4 rot;

    func_L01_00456230(m, 0);
    v[0x38] = 1;
    *(s32 *)(v + 0xA4) = -1;
    if (*(s32 *)(v + 0x70) > 0) {
        Fn_L04_003D0C40 *t = func_L01_0043B548(0x19E1, 0x6C);
        *(s32 *)(v + 0x70) = -1;
        v[0x7E] = 4;
        t[0](m);
        return 0;
    found2:
        *(u8 **)(v + 0x94) = e;
        goto test3;
    found13:
        *(u8 **)(v + 0x94) = e;
        goto join;
    }
    *(u8 **)(v + 0x94) = 0;
    /* Dead store: e is set again before any read, and flow deletes it with its test. gcse needs the
       test: it is the first QImode load of m[0x21], so that load takes the lowest index in gcse's
       expression table (dumps -da: index 2, before hi(D_L04_0021C9A0) and ze(m[0x21])). PRE inserts
       its copies at the end of each search's setup in index order, so retail's QI, hi, ze, and cse2
       then reads the QImode copy from the setup's lbu (memory_extend_rtx), not from the ze copy.
       Without it 16 differences. Precedent: func_L01_0036B670 (#254, dead initialisers that size
       gcse's expression table), func_L05_0032A4D8. */
    /* FAKEMATCH: dead store; its QImode read of m[0x21] orders gcse's PRE copies as retail. */
    if (m[0x21] == 0xFF) {
        e = 0;
    }
    if (*(s32 *)(v + 0x90) == -1) {
        p = D_L04_0021C9A0[m[0x21]];
        /* do { } while (0) as in rac2 src/game/0034CEA0-menu-g8.c: cse1 needs its loop-end note. After
           `goto join` the note sits between the barrier and the else-if's label, so
           cse_end_of_basic_block does not follow the -1 test's branch into the else-if test. That
           test then reloads +0x90, as retail does, and gcse copies the load to $t2 for the second
           search. A plain while with a fall-through end gives 28. */
        /* FAKEMATCH: do { } while (0) group; stops cse1 following the -1 test into the else-if. */
        do {
            while (m[0x21] != 0xFF && m[0x21] <= D_L04_001DFDD8 && p != 0 &&
                   ((s16)p[-1] >= 0 || p == D_L04_0021C9A0[m[0x21]])) {
                e = D_L04_001DFD9C + ((*p & 0x7FFF) << 8);
                if (e == 0) {
                    break;
                }
                if (*(s32 *)(*(u8 **)(e + 0x68) + 0x90) == 1) {
                    goto found13;
                }
                p++;
            }
            goto join;
        } while (0);
    } else if (*(s32 *)(v + 0x90) >= -1) {
        p = D_L04_0021C9A0[m[0x21]];
        while (m[0x21] != 0xFF && m[0x21] <= D_L04_001DFDD8 && p != 0 &&
               ((s16)p[-1] >= 0 || p == D_L04_0021C9A0[m[0x21]])) {
            e = D_L04_001DFD9C + ((*p & 0x7FFF) << 8);
            if (e == 0) {
                break;
            }
            if (*(s32 *)(*(u8 **)(e + 0x68) + 0x90) == *(s32 *)(v + 0x90) + 1) {
                goto found2;
            }
            p++;
        }
    test3:
        if (*(u8 **)(v + 0x94) == 0) {
            p = D_L04_0021C9A0[m[0x21]];
            while (m[0x21] != 0xFF && m[0x21] <= D_L04_001DFDD8 && p != 0 &&
                   ((s16)p[-1] >= 0 || p == D_L04_0021C9A0[m[0x21]])) {
                e = D_L04_001DFD9C + ((*p & 0x7FFF) << 8);
                if (e == 0) {
                    break;
                }
                if (*(s32 *)(*(u8 **)(e + 0x68) + 0x90) == -2) {
                    goto found13;
                }
                p++;
            }
        }
    }
join:
    if (*(s32 *)(v + 0x90) == -2 || *(s32 *)(v + 0x90) == -1) {
        *(u16 *)(m + 0x34) = (*(u16 *)(m + 0x34) | 0x41) & ~0x1000;
        *(s32 *)(m + 0x98) = 0;
        func_L01_004AA7E8(m, 1);
        *(u8 **)(v + 0x9C) = 0;
        *(u8 **)(v + 0xA0) = 0;
    } else {
        c = *(u8 **)(m + 0x24);
        *(u16 *)(m + 0x34) &= ~0x41;
        *(u16 *)(m + 0x34) |= *(u16 *)(c + 0x44) & 0x1000;
        *(s32 *)(m + 0x98) = *(s32 *)(c + 0x10);
        *(u8 **)(v + 0x9C) = func_003C24B0(0xB57, 0xA0);
        (*(u8 **)(v + 0x9C))[0x30] = m[0x30];
        *(u16 *)(*(u8 **)(v + 0x9C) + 0x32) = *(u16 *)(m + 0x32);
        cv = *(u8 **)(*(u8 **)(v + 0x9C) + 0x68);
        *(s32 *)(cv + 0x60) = *(s32 *)(v + 0x98);
        *(f32 *)(cv + 0x68) = 1.0f;
        *(s32 *)(cv + 0x74) = -1;
        *(s32 *)(cv + 0x90) = -1;
        *(f32 *)(cv + 0x70) = 3.5f;
        *(s32 *)(cv + 0x6C) = 0;
        func_0038D000(*(u8 **)(v + 0x9C) + 0x10, &D_L04_001DEB10, m + 0xC0);
        vec_add_ba(*(u8 **)(v + 0x9C) + 0x10, *(u8 **)(v + 0x9C) + 0x10, m + 0x10);
        *(vu0_q *)(*(u8 **)(v + 0x9C) + 0xF0) = *(vu0_q *)(m + 0xF0);
        func_0038D308(*(u8 **)(v + 0x9C) + 0xC0, *(u8 **)(v + 0x9C) + 0xF0);
        *(f32 *)(cv + 0x7C) = *(f32 *)(*(u8 **)(v + 0x9C) + 0x18);
        *(s32 *)(cv + 0x40) = 0;
        func_L01_00456230(*(u8 **)(v + 0x9C), 0);
        (*(u8 **)(v + 0x9C))[0x20] = 6;
        func_003C7C38(*(u8 **)(v + 0x9C));
        func_0038D000(&pos, &D_L04_001DEB20, m + 0xC0);
        vec_add_ab(&pos, &pos, m + 0x10);
        *(vu0_q *)&rot = *(vu0_q *)(m + 0xF0);
        rot.z = func_0038DAB8(rot.z, 3.14159274f);
        *(u8 **)(v + 0xA0) = func_L04_003E2390(m, &pos, &rot, *(s32 *)(v + 0x80), *(s32 *)(v + 0x88),
                                               *(f32 *)(v + 0x84), *(f32 *)(v + 0x8C), v[0x44]);
        (*(u8 **)(v + 0xA0))[0x30] = m[0x30];
        *(u16 *)(*(u8 **)(v + 0xA0) + 0x32) = *(u16 *)(m + 0x32);
        func_003C7C38(*(u8 **)(v + 0xA0));
    }
    if (*(s32 *)(v + 0x90) == -3) {
        func_L01_004450F0(m, 2, -1);
    } else {
        func_L01_004450F0(m, 1, -1);
    }
    return 1;
}
/* localdecomp:end func_L04_003D0C40 */
