/* NTSC-U near miss for func_L39_006D9878, based on func_L39_006DC3D0 in
 * src/levels/39_multiplayer_menu/L39_006DC228.c without the two PAL stores
 * (`arg0[0x168] = 0; p->f10 = 0;`), which NTSC-U does not have.
 *
 * Check using the PAL function name for its source file context and flags.
 * python3 tools/check.py --version us nonmatching/levels/func_U_L39_006D9878.c func_L39_006DC3D0
 *
 * 7 words differ: v0 and v1 sit in each other's stack slots (retail has v0
 * at 0x80 and v1 at 0x84). The check also prints the two calls to
 * func_00195410, which NTSC-U has at 0x00195500, and one word past the
 * shorter NTSC-U function.
 *
 * The registers come from global-alloc's order. With PAL's body minus the
 * stores, arg0 has 18 references over 173 insns (priority 4161) and p 11
 * over 80 (4125), so arg0 is allocated first and takes $s1; retail gives $s1
 * to p. Setting pb before p in the loop body (this draft) puts p's hoisted
 * set second in the loop preheader, p lives 79 insns (4177) and the
 * registers are retail's. But a scalar gets its stack slot at the first `&`
 * parsed, so v1 is now placed first. arg0 would lose the same way if its
 * parameter copy were first in the entry block (175 insns, 4114): sched1
 * puts it after the load of D_L39_0024D760 and `r = 1`.
 *
 * Tried: declaration order (no effect), pb set at its declaration, p set
 * before the loop, a pointer of its own for &v0 (its priority is too low),
 * the addresses written into the calls (not hoisted), the values in a
 * two- or three-element array (a 16-byte slot moves the spills), a pair
 * struct aligned to 8 (right slots, but its address becomes a pseudo of
 * its own and p loses the loop), and a while for the first wait.
 */
/* localdecomp:start func_L39_006DC3D0 */
s32 func_0011FFA8(char *, s32, const char *, ...);
s32 func_L39_006DA680(s32, s32, s32);
typedef struct {
    char _p0[0x10];
    u8 f10;
    char _p11[0x1C - 0x11];
    u8 f1C;
} P_006DC3D0;
typedef struct {
    char _p0[0x1];
    u8 f1;
    char _p2[0x8 - 0x2];
    s32 f8;
    char _pC[0x70 - 0xC];
    P_006DC3D0 *f70;
} G_006DC3D0;
typedef struct {
    char _p0[0x1C];
    s32 f1C;
    u16 f20;
    char _p22[0x3C - 0x22];
    u8 f3C[2];
    char f3E[1];
} O_006DC3D0;
typedef struct {
    s32 f0;
    s32 count;
    O_006DC3D0 **items;
} E_006DC3D0;

__asm__(".extern D_L39_0024D760, 16");
extern void *D_L39_0024D760;
extern char D_L39_00249EF0[];
extern char D_L39_00249EF8[];
extern char D_L39_00249F30[];
s32 func_0012DCB0(void);
long func_00130760(s32, long);
void func_00195410(void);
s32 func_001200E0(void *, void *, ...);
void func_L39_006DC1D8(s32);
s32 func_L39_006DAFC8(void *);
void func_L06_004FCCF8(void);

s32 func_L39_006DC3D0(s32 *a0, s32 *arg1) {
    u8 *arg0 = (u8 *)a0;
    G_006DC3D0 *g;
    P_006DC3D0 *p;
    E_006DC3D0 *e;
    O_006DC3D0 *o;
    u8 *c;
    S_006DC228 m;
    s32 v1;
    s32 v0;
    s32 v2;
    s32 *out;
    s32 r;
    s32 t;
    s32 j;
    s32 n;
    s32 best;

    g = (G_006DC3D0 *)D_L39_0024D760;
    r = 1;
    g->f1 = 1;
    p = g->f70;
    g->f8 = func_00130760(func_0012DCB0(), 0x24000);
    t = func_00130760(func_0012DCB0(), 0x24000);
    if (arg0[0x199] != 0 && p->f1C != 0 && arg0[0x15D] != 0) {
        do {
            func_00195410();
            if ((s32)func_00130760(func_0012DCB0(), 0x24000) - t > 15000) {
                r = 0;
                break;
            }
        } while (arg0[0x199] != 0 && p->f1C != 0 && arg0[0x15D] != 0);
    }
    if (r != 0) {
        r = ((s32 (*)(void *))func_L39_006DC1D8)(arg0);
        if (r != 0) {
            r = func_L39_006DAFC8(arg0);
            if (r != 0) {
                t = func_00130760(func_0012DCB0(), 0x24000);
                while (arg0[0x199] != 0) {
                    func_00195410();
                    if ((s32)func_00130760(func_0012DCB0(), 0x24000) - t > 15000) {
                        r = 0;
                        break;
                    }
                }
            }
        }
    }
    if (r != 0) {
        n = 0;
        best = 1;
        e = 0;
        if (*(s32 *)(arg0 + 0x1AC) >= 0) {
            e = (E_006DC3D0 *)(arg0 + 0x1B4 + *(s32 *)(arg0 + 0x1AC) * 12);
        }
        if (e != 0) {
            if (e->count > 0) {
                r = 0;
                for (j = 0; j < e->count; j++) {
                    s32 *pb;

                    pb = &v1;
                    p = (P_006DC3D0 *)&v0;
                    o = e->items[j];
                    c = o->f3C;
                    if (c[0] == 'C') {
                        if (c[1] == 'Y' || c[1] == 'R') {
                            func_001200E0(o->f3E, D_L39_00249EF0, (s32 *)p);
                        } else if (c[1] == 'C') {
                            func_001200E0(o->f3E, D_L39_00249EF8, (s32 *)p, pb);
                        }
                    } else if (c[0] == 'H') {
                        func_001200E0(o->f3E, D_L39_00249EF0, (s32 *)p);
                    }
                    best = v0 >= best ? v0 + 1 : best;
                    if (o->f20 < 0xAE) {
                        r = func_L39_006DA680((s32)arg0, o->f1C, 0);
                        break;
                    }
                }
                if (r == 0) {
                    n = best;
                    r = 1;
                }
            } else {
                n = 1;
            }
        } else {
            n = 1;
        }
        if (n != 0) {
            m.type = 0xE0;
            m.name[0] = 0;
            m.size = 6;
            m.min = 0;
            m.max = 0;
            m.a = 0;
            func_0011FFA8(m.text, 0x40, D_L39_00249F30, n);
            out = &v2;
            if (arg1 != 0) {
                out = arg1;
            }
            m.c = 0x20;
            if (func_L39_006DA3F8((s32)arg0, &m, out) != 0 || *(s32 *)(arg0 + 0xDC) == -0x3CE) {
                func_L39_006DA680((s32)arg0, *out, 0);
            }
        }
    }
    ((void (*)(void *))func_L06_004FCCF8)(arg0);
    g->f1 = 0;
    return r;
}
/* localdecomp:end func_L39_006DC3D0 */
