/* NTSC-U near match for func_L01_004BDF78. The VU0 load, add and store
 * declare their memory operands and clobbers together. With the native
 * division padding (2 2 0 1 1), four instructions differ because the object
 * info pointer and the scale flag use the opposite allocation of v0 and v1. The single-block read/write-memory form,
 * typed info pointer, and explicit scale flag kept those four differences.
 */
/* NTSC-U counterpart of func_L01_004BDF78 (src/levels/shared/L01_004BDF08.c). */
#include "common.h"

/* localdecomp:start func_L01_004BA3E0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004BDF78;
typedef struct {
    u8 pad0[0x10];
    V4_004BDF78 pos;
    u8 pad20[3];
    u8 alpha;
    u8 *info;
    u8 pad28[4];
    f32 scale;
    u8 pad30[0xAA - 0x30];
    s16 kind;
    u8 padAC[0xF0 - 0xAC];
    f32 rx;
    f32 ry;
    f32 rz;
    u8 padFC[4];
} Obj_004BDF78;
typedef struct {
    s32 type;
    s32 timer;
    s32 pending;
    u8 pad0C[0x28 - 0x0C];
    u8 *anchor;
    Obj_004BDF78 *objs;
    u8 pad30[4];
    s32 nobjs;
    u8 pad38[0x50 - 0x38];
    s32 mode;
    u8 pad54[0x60 - 0x54];
    s32 f60;
    u8 pad64[0x6C - 0x64];
    s32 scroll;
    u8 pad70[0x84 - 0x70];
    s32 active;
    u8 shown;
    u8 locked;
    u8 pad8A[2];
    s32 fade;
    s32 alpha;
    f32 spin;
    s32 f98;
    s32 choice;
    s32 idle;
    f32 goalx;
    f32 goaly;
    f32 goalz;
    f32 rotx;
    f32 roty;
    f32 rotz;
    u8 padBC[4];
    u8 matrix[0x10];
    u8 xD0[0x10];
    u8 xE0[0x10];
} UI_004BDF78;
typedef struct {
    u8 pad0[0x140];
    f32 stickx;
    f32 sticky;
    u8 pad148[0x1C0 - 0x148];
    s32 held;
    s32 pressed;
} Pad_004BDF78;
extern UI_004BDF78 D_L01_00244740;
extern Pad_004BDF78 *D_001D52FC;
__asm__(".extern D_001D52FC, 16");
extern Pad_004BDF78 *D_001D52FC_004BA3E0;
__asm__(".extern D_001D52FC_004BA3E0, 4");
extern f32 D_L01_001DAC90;
extern f32 D_L01_001DAD9C;
extern s32 D_L01_001DABE0;
extern s32 D_L01_001DABE8;
extern s32 D_L01_001DAC18;
extern s32 D_L01_001D7BE0;
extern s32 D_L01_001E1008_004BA3E0;
extern s32 D_L01_001E100C;
extern s32 D_L01_001E1010;
__asm__(".extern D_L01_001DAC90, 4");
__asm__(".extern D_L01_001DAD9C, 4");
__asm__(".extern D_L01_001DABE0, 4");
__asm__(".extern D_L01_001DABE8, 4");
__asm__(".extern D_L01_001DAC18, 4");
__asm__(".extern D_L01_001D7BE0, 4");
__asm__(".extern D_L01_001E1010, 4");
extern s32 D_L01_001E0FFC;
__asm__(".extern D_L01_001E0FFC, 16");
extern u8 D_00143950[];
typedef struct { s32 id; u8 pad4[16]; } Item_004BDF78;
typedef struct { u8 pad0[0x4590]; Item_004BDF78 items[64]; } Toc_004BDF78;
extern Toc_004BDF78 D_00160C40_004BA3E0;
extern s16 D_0016C6A4[];

static __inline__ f32 stick_004BDF78(f32 v) {
    return v / 100.0f;
}

void func_L01_004BA3E0(void) {
    extern void func_L01_004BD8B8(s32);
    extern void func_L01_004BFC98(s32);
    extern void func_L01_004C0728(s32);
    extern void func_L01_004C11E8(s32);
    extern void func_L01_004BEB00(void);
    extern void func_0039D6C8(s32);
    extern void func_00395C48(s32);
    extern void func_L01_0042A300(s32);
    extern void func_003DFFD0(void);
    extern void func_003C7AE8(void);
    extern void func_L01_004A76F0(void);
    extern void func_L01_004DE348_004BA3E0(void);
    extern void func_003C7DE0(void);
    extern void func_0039BF98(s32, s32);
    extern void func_00391D08(s32);
    extern void func_L01_003E94A0(s32, void *);
    extern void func_L01_003E9510(s32, void *);
    extern void func_003CB5B0(void);
    extern void func_003E0068(void);
    extern void func_003888C8(void *, void *, void *);
    extern f32 func_L01_0040BA38(f32);
    extern f32 func_00389380(f32, f32);
    extern void func_003C26C8(void *);
    extern void func_003886E8(void *, void *, f32);
    extern void func_L01_004BBDD8(void);
    extern void func_L01_004BA370(void);
    extern void func_L01_004B9910(void);
    extern void func_L01_004BE2F8(void);
    extern void func_003A9EF0(void);
    extern void func_L01_00475040(void);
    extern void func_L01_00475078(s32);
    extern void func_0039EE68(void);
    extern double fabs(double);
    V4_004BDF78 t;
    Obj_004BDF78 *o;
    s32 i;
    s32 v;
    s32 c;
    s32 w;
    f32 sx;
    f32 sy;
    f32 s;

    if (D_L01_001DAC90 < 1.0f) D_L01_001DAC90 = 1.0f;
    switch (D_L01_00244740.type) {
    case 0:
        D_L01_001DAC90 += 0.1f;
        if (1.0f <= D_L01_001DAC90) {
            D_L01_00244740.type = 1;
            D_L01_001DAC90 = 1.0f;
            D_L01_00244740.timer = 0;
        }
        break;
    case 2:
        if (D_L01_00244740.mode == 0) func_L01_004BD8B8(1);
        else if (D_L01_00244740.mode == 3) func_L01_004BFC98(1);
        else if (D_L01_00244740.mode == 2) func_L01_004C0728(1);
        else if (D_L01_00244740.mode == 5) func_L01_004C11E8(1);
        D_L01_001DAC90 += 0.1f;
        D_L01_001E0FFC++;
        if (D_L01_001E0FFC >= 12) {
            func_L01_004BEB00();
            D_L01_001DAC90 = 1.0f;
            if (D_L01_00244740.pending != 0) {
                c = D_L01_00244740.choice;
                D_L01_00244740.pending = 0;
                if (c >= 0) {
                    v = D_00160C40_004BA3E0.items[c].id;
                    func_0039D6C8(1);
                    func_00395C48(v);
                    func_0039D6C8(1);
                    func_L01_0042A300(v);
                } else {
                    D_0016C6A4[0] = -1;
                }
            }
            D_L01_00244740.timer = 0;
            w = D_L01_00244740.f60;
            if (w == 0) {
                func_003DFFD0();
                func_003C7AE8();
                func_L01_004A76F0();
                func_L01_004DE348_004BA3E0();
                func_003C7DE0();
            }
            if (D_L01_001DAC18 > 0) func_0039BF98(D_L01_001DAC18, 0);
            else func_0039BF98(0, 0);
            func_00391D08(1);
            w = D_L01_00244740.f60;
            if (w == 0) {
                func_L01_003E94A0(0, D_L01_00244740.xD0);
                func_L01_003E9510(0, D_L01_00244740.xE0);
            }
            func_003CB5B0();
            func_003E0068();
            if (D_L01_00244740.mode == 5) D_L01_001D7BE0 = D_L01_001DABE8;
        }
        break;
    case 1:
        if (D_001D52FC->held & 0x8000) D_L01_001E1008_004BA3E0++;
        else D_L01_001E1008_004BA3E0 = 0;
        if (D_001D52FC->held & 0x2000) D_L01_001E100C++;
        else D_L01_001E100C = 0;
        if (D_L01_00244740.fade == 0) {
            D_L01_00244740.alpha += 3;
            if (D_L01_00244740.alpha >= 0x80) {
                D_L01_00244740.alpha = 0x80;
                D_L01_00244740.fade = 2;
            }
        } else if (D_L01_00244740.fade == 1) {
            D_L01_00244740.spin *= 0.9f;
            D_L01_00244740.alpha -= 16;
            if (D_L01_00244740.alpha <= 0) {
                D_L01_001DABE0--;
                if (D_L01_001DABE0 <= 0) {
                    D_L01_00244740.fade = 3;
                    D_L01_001DABE0 = 5;
                }
                D_L01_00244740.alpha = 0;
                D_L01_00244740.spin = 0.0f;
            }
        }
        if (D_L01_00244740.shown && D_L01_00244740.mode != 0) {
            for (i = 0; i < D_L01_00244740.nobjs; i++) {
                o = &D_L01_00244740.objs[i];
                func_003888C8(&o->pos, D_L01_00244740.matrix, D_L01_00244740.anchor + 0xC0);
                __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\t"
                        "vadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                        : "=m"(o->pos)
                        : "m"(o->pos), "m"(*(V4_004BDF78 *)(D_L01_00244740.anchor + 0x10))
                        : "vf1", "vf2");
                s = *(f32 *)(o->info + 0x24) * D_L01_00244740.spin;
                if (D_00143950[0xAD]) s = s * D_L01_001DAD9C;
                o->scale = s;
                if (o->kind == 0x10E3) o->alpha = D_L01_00244740.alpha / 2;
                else o->alpha = D_L01_00244740.alpha;
                if (D_L01_00244740.mode != 2) {
                    o->rz = func_00389380(o->rz, func_L01_0040BA38(0.01f));
                } else {
                    sy = stick_004BDF78(D_001D52FC_004BA3E0->stickx);
                    sx = stick_004BDF78(D_001D52FC_004BA3E0->sticky);
                    if (D_L01_00244740.idle <= 0 || D_L01_00244740.active != 0) {
                        D_L01_00244740.rotx = func_00389380(D_L01_00244740.rotx,
                            (D_L01_00244740.goalx - D_L01_00244740.rotx) / 150.0f);
                        D_L01_00244740.roty = func_00389380(D_L01_00244740.roty,
                            (D_L01_00244740.goaly - D_L01_00244740.roty) / 150.0f);
                        D_L01_00244740.rotz = func_00389380(D_L01_00244740.rotz,
                            (D_L01_00244740.goalz - D_L01_00244740.rotz) / 150.0f);
                    } else {
                        D_L01_00244740.rotz = func_00389380(D_L01_00244740.rotz, sy);
                        D_L01_00244740.roty = func_00389380(D_L01_00244740.roty, sx);
                    }
                    o->rx = D_L01_00244740.rotx;
                    o->ry = D_L01_00244740.roty;
                    o->rz = D_L01_00244740.rotz;
                    if (fabs(sy) > 0.0001f || fabs(sx) > 0.0001f) D_L01_00244740.idle = 180;
                }
                func_003C26C8(o);
                if (D_L01_00244740.mode != 2 && D_L01_00244740.mode != 5
                    && D_L01_00244740.mode != 3) {
                    func_003886E8(&t, o, 0.0009765625f);
                    o->pos.x = o->pos.x + (o->pos.x - t.x);
                    o->pos.y = o->pos.y + (o->pos.y - t.y);
                    func_003C26C8(o);
                }
            }
            if (D_L01_00244740.idle > 0) D_L01_00244740.idle--;
        }
        if (!D_L01_00244740.locked && D_L01_00244740.fade == 3
            && D_L01_00244740.active == 0 && D_L01_00244740.scroll == 0) {
            func_L01_004BBDD8();
        }
        D_L01_00244740.timer++;
        func_L01_004BA370();
        func_L01_004B9910();
        func_L01_004BE2F8();
        D_L01_001E1010 = D_001D52FC->pressed;
        func_00391D08(1);
        func_003A9EF0();
        func_L01_00475040();
        func_L01_00475078(0);
        break;
    }
    func_0039EE68();
}
/* localdecomp:end func_L01_004BA3E0 */
