#include "common.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 w12;
} E_488750;
typedef struct VT_00489FA8 { u8 p0[12]; void (*f12)(void *); } VT_00489FA8;
typedef struct O_00489FA8 { u8 p0[4]; VT_00489FA8 *vt; } O_00489FA8;
typedef struct Obj_0048B530 Obj_0048B530;
typedef struct {
    void *pad0[3];
    void (*fn)(Obj_0048B530 *);
} ObjVtbl_0048B530;
struct Obj_0048B530 {
    s32 pad0;
    ObjVtbl_0048B530 *vtbl;
};
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6F30 - 0x4958];
    u8 f6F30[1];
} S_48D030;
typedef struct Obj Obj;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj *);
} ObjVt;
struct Obj {
    s32 pad;
    ObjVt *vt;
};
typedef struct {
    s32 w0;
    void (*fn)(u32);
    s32 w8;
} E_0048D0C8;
typedef struct { u8 b[16]; } V16_48DCD8;

/* localdecomp:start func_L01_0048B738 */
typedef struct {
    s32 w0;
    s32 w4;
} P_0048B738;
typedef struct {
    u8 pad0[0xA8];
    P_0048B738 *pA8;
    u8 padAC[4];
} S_0048B738;

extern S_0048B738 D_L01_00233DD8_0048B738[];
extern f32 D_L01_001E0890[] __attribute__((section(".sdata")));
extern f32 D_L01_001E08A0_0048B738[] __attribute__((section(".sdata")));
extern s32 D_L01_001E08D0[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D8A5C, 4");
__asm__(".extern D_L01_001D8A60_0048B738, 4");
__asm__(".extern D_L01_001D8A58, 4");
__asm__(".extern D_L01_001D8A14, 4");
__asm__(".extern D_L01_001D8A1C, 4");
__asm__(".extern D_L01_001D8A20, 4");
__asm__(".extern D_L01_001D8A24, 4");
__asm__(".extern D_L01_001D8A2C, 4");
__asm__(".extern D_L01_001D8A34, 4");
__asm__(".extern D_L01_001D8A38, 4");
__asm__(".extern D_L01_001D8A6C, 4");
extern f32 D_L01_001D8A5C;
extern f32 D_L01_001D8A60_0048B738;
extern f32 D_L01_001D8A58;
extern s32 D_L01_001D8A14;
extern s32 D_L01_001D8A1C;
extern s32 D_L01_001D8A20;
extern s32 D_L01_001D8A24;
extern s32 D_L01_001D8A2C;
extern s32 D_L01_001D8A34;
extern s32 D_L01_001D8A38;
extern s32 D_L01_001D8A6C;
extern s32 func_L01_00516D60_0048B738(s32, s32);
extern void func_L01_00517190(s32 id, s32 v);
extern s32 func_003A5348(s32, s32, s32);
extern void func_003A4F28(s32);
extern O_00489FA8 *func_003B42F8(s32);
extern void func_L01_0048BA38(s32);

/* Advances the planet map's animation one frame: applies the zoom and pan steps, then runs the
   state machine that zooms out, pans to the newly selected planet, waits for its image and zooms
   back in. */
void func_L01_0048B738(void) {
    D_L01_001D8A5C += D_L01_001D8A60_0048B738;
    D_L01_001E0890[0] += D_L01_001E08A0_0048B738[0];
    D_L01_001E0890[1] += D_L01_001E08A0_0048B738[1];
    switch (D_L01_001E08D0[0]) {
    case 0:
        if (D_L01_001D8A1C <= 0) {
            D_L01_001D8A1C = 0;
            if (D_L01_00233DD8_0048B738[D_L01_001D8A2C].pA8->w4) {
                func_L01_00516D60_0048B738(0x130027, 1);
                func_L01_00517190(0x130027, D_L01_00233DD8_0048B738[D_L01_001D8A2C].pA8->w4 + 1);
            } else {
                func_L01_00516D60_0048B738(0x130027, 0);
            }
        } else {
            D_L01_001D8A1C--;
        }
        if (D_L01_001D8A2C != D_L01_001D8A34) {
            D_L01_001D8A6C = func_003A5348(0x16, 4, 0);
            func_L01_0048BA38(1);
        }
        break;
    case 1:
        if (D_L01_001D8A34 == D_L01_001D8A2C && D_L01_001D8A38 == D_L01_001D8A34) {
            func_L01_0048BA38(4);
        } else if (D_L01_001D8A5C <= D_L01_001D8A58) {
            D_L01_001D8A5C = D_L01_001D8A58;
            func_L01_0048BA38(2);
        }
        break;
    case 2:
        if (D_L01_001D8A38 != D_L01_001D8A34) {
            func_L01_0048BA38(2);
        } else if (--D_L01_001D8A24 <= 0) {
            func_L01_0048BA38(3);
        }
        break;
    case 3:
        if (D_L01_001D8A38 != D_L01_001D8A34) {
            func_L01_0048BA38(2);
        } else if (D_L01_001D8A14 == D_L01_001D8A20) {
            if (D_L01_00233DD8_0048B738[D_L01_001D8A34].pA8->w0) {
                func_L01_00516D60_0048B738(0x13000F, 1);
                func_L01_00517190(0x13000F, D_L01_00233DD8_0048B738[D_L01_001D8A34].pA8->w0);
            } else {
                func_L01_00516D60_0048B738(0x13000F, 0);
            }
        } else if (D_L01_001D8A14 == 0) {
            s32 done = *(s32 *)func_003B42F8(1) == 2;
            if (done) {
                if (D_L01_001D8A6C != -1) {
                    func_003A4F28(D_L01_001D8A6C);
                    D_L01_001D8A6C = -1;
                }
                func_L01_0048BA38(4);
            }
        }
        if (D_L01_001D8A14 != 0) {
            D_L01_001D8A14--;
        }
        break;
    case 4:
        if (D_L01_001D8A38 != D_L01_001D8A34) {
            func_L01_0048BA38(1);
        } else if (D_L01_001D8A5C >= D_L01_001D8A58) {
            D_L01_001D8A5C = D_L01_001D8A58;
            func_L01_0048BA38(0);
        }
        break;
    }
}
/* localdecomp:end func_L01_0048B738 */

/* localdecomp:start func_L01_0048BA38 */
typedef struct {
    s32 w0;
    s32 w4;
    f32 x;
    f32 y;
    f32 z;
} T_0048BA38;

typedef struct {
    u8 pad0[0xA8];
    T_0048BA38 *t;
    u8 padAC[4];
} S_0048BA38;

__asm__(".extern D_L01_001D8A34, 4");
__asm__(".extern D_L01_001D8A2C, 4");
__asm__(".extern D_L01_001D8A30, 4");
__asm__(".extern D_L01_001D8A38, 4");
__asm__(".extern D_L01_001D8A18, 4");
__asm__(".extern D_L01_001D8A1C, 4");
__asm__(".extern D_L01_001D8A14, 4");
__asm__(".extern D_L01_001D8A20, 4");
__asm__(".extern D_L01_001D8A24, 4");
__asm__(".extern D_L01_001D8A58, 4");
__asm__(".extern D_L01_001D8A5C, 4");
__asm__(".extern D_L01_001D8A60, 4");
extern S_0048BA38 D_L01_00233DD8_0048BA38[];
extern f32 D_L01_001E0890[] __attribute__((section(".sdata")));
extern f32 D_L01_001E08A0[] __attribute__((section(".sdata")));
extern f32 D_L01_001E08A0_0048BA38;
extern s32 D_L01_001E08D0_0048BA38;
extern s32 D_L01_001D8A34;
extern s32 D_L01_001D8A2C;
extern s32 D_L01_001D8A30;
extern s32 D_L01_001D8A38;
extern s32 D_L01_001D8A18;
extern s32 D_L01_001D8A1C;
extern s32 D_L01_001D8A14;
extern s32 D_L01_001D8A20;
extern s32 D_L01_001D8A24;
extern f32 D_L01_001D8A58;
extern f32 D_L01_001D8A5C;
extern f32 D_L01_001D8A60;
extern void func_L01_0048BF00(void);
extern void func_L01_00517190(s32, s32);
extern f32 func_0038CEA8(void *);

/* Enters a planet map animation state: 0 rests on the selected planet, 1 zooms out, 2 pans to
   the selection, 3 waits at the new point and 4 zooms in. Sets up that state's steps and frame
   counts. */
void func_L01_0048BA38(s32 state) {
    f32 sign = 1.0f;

    switch (state) {
    case 0: {
        T_0048BA38 *planet;
        s32 index;
        func_L01_0048BF00();
        index = D_L01_001D8A34;
        D_L01_001D8A2C = index;
        planet = D_L01_00233DD8_0048BA38[index].t;
        D_L01_001E0890[0] = planet->x;
        D_L01_001E0890[1] = planet->y;
        D_L01_001E0890[2] = 0.0f;
        D_L01_001E0890[3] = 0.0f;
        D_L01_001D8A5C = planet->z;
        func_L01_00517190(0x13000F, planet->w0);
        index = D_L01_001D8A18;
        D_L01_001D8A1C = index;
        break;
    }
    case 1:
    case 4: {
        f32 distance;
        func_L01_0048BF00();
        if (state == 1) {
            D_L01_001D8A58 = 3.5f;
        } else {
            s32 index = D_L01_001D8A34;
            D_L01_001D8A30 = index;
            D_L01_001D8A58 = D_L01_00233DD8_0048BA38[index].t->z;
        }
        distance = D_L01_001D8A58 - D_L01_001D8A5C;
        if (distance < 0.0f) {
            distance = -distance;
            sign = -1.0f;
        }
        if ((s32)(distance / 0.1f) >= 16) {
            D_L01_001D8A60 = sign * (distance / 15.0f);
        } else {
            D_L01_001D8A60 = sign * 0.1f;
        }
        break;
    }
    case 2: {
        f32 target[4];
        f32 length;
        s32 frames;
        T_0048BA38 *planet;
        s32 index;
        func_L01_0048BF00();
        index = D_L01_001D8A34;
        D_L01_001D8A38 = index;
        planet = D_L01_00233DD8_0048BA38[index].t;
        target[0] = planet->x;
        target[1] = planet->y;
        target[2] = 0.0f;
        target[3] = 1.0f;
        D_L01_001E08A0[0] = target[0] - D_L01_001E0890[0];
        D_L01_001E08A0[1] = target[1] - D_L01_001E0890[1];
        D_L01_001E08A0[2] = 0.0f;
        D_L01_001E08A0[3] = 0.0f;
        length = func_0038CEA8(D_L01_001E08A0);
        frames = length / 0.01f;
        D_L01_001D8A24 = frames;
        if (frames >= 16) {
            D_L01_001D8A24 = 15;
            D_L01_001D8A14 = 15;
            D_L01_001E08A0[0] = D_L01_001E08A0[0] / 15.0f;
            D_L01_001E08A0[1] = D_L01_001E08A0[1] / 15.0f;
        } else {
            f32 scale = 0.01f / length;
            D_L01_001D8A14 = (30 - frames) >> 1;
            D_L01_001E08A0_0048BA38 = D_L01_001E08A0[0] * scale;
            D_L01_001E08A0[1] = D_L01_001E08A0[1] * scale;
        }
        break;
    }
    case 3: {
        T_0048BA38 *planet;
        func_L01_0048BF00();
        planet = D_L01_00233DD8_0048BA38[D_L01_001D8A38].t;
        D_L01_001E0890[0] = planet->x;
        D_L01_001E0890[1] = planet->y;
        D_L01_001E0890[2] = 0.0f;
        D_L01_001E0890[3] = 0.0f;
        D_L01_001D8A20 = D_L01_001D8A14 - 2;
        break;
    }
    }
    D_L01_001E08D0_0048BA38 = state;
}
/* localdecomp:end func_L01_0048BA38 */

/* localdecomp:start func_L01_0048BD78 */
typedef struct {
    u8 pad0[0x10];
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
} P_0048BD78;
typedef struct {
    u8 pad0[0xA8];
    P_0048BD78 *pA8;
    u8 padAC[4];
} S_0048BD78;
extern S_0048BD78 D_L01_00233DD8[];
extern s32 D_L01_001D8A30;
extern f32 D_L01_001D8A5C;
extern f32 D_L01_001D8B1C;
extern f32 D_L01_001D8B20;
extern f32 D_L01_001D8B24;
extern f32 D_L01_001D8B28;
extern u32 D_L01_001D8B8C;
extern f32 D_L01_001E0890[] __attribute__((section(".sdata")));

__asm__(".extern D_L01_001D8A30, 4");
__asm__(".extern D_L01_001D8A5C, 4");
__asm__(".extern D_L01_001D8B1C, 4");
__asm__(".extern D_L01_001D8B20, 4");
__asm__(".extern D_L01_001D8B24, 4");
__asm__(".extern D_L01_001D8B28, 4");
__asm__(".extern D_L01_001D8B8C, 4");
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_005170B8(s32, s32);

/* Draws the planet map: sizes the map image by the zoom and places it so the current map point
   is centered, and places the selected planet's overlay on it, fading it with the zoom. */
void func_L01_0048BD78(void) {
    f32 scale = D_L01_001D8A5C;
    f32 w = D_L01_001D8B24 * scale;
    f32 h = D_L01_001D8B28 * scale;
    f32 dx = (0.5f - D_L01_001E0890[0]) * w;
    f32 dy = (0.5f - D_L01_001E0890[1]) * h;

    func_L01_00517538(0x13000E, w, h);
    func_L01_00516470(0x13000E, D_L01_001D8B1C + dx, D_L01_001D8B20 + dy);
    func_L01_005170B8(0x13000F, ((s32)((D_L01_001D8A5C - 3.5f) * 128.0f / (D_L01_00233DD8[D_L01_001D8A30].pA8->f10 - 3.5f)) << 24) | (D_L01_001D8B8C & 0xFFFFFF));
    func_L01_00517538(0x13000F, D_L01_00233DD8[D_L01_001D8A30].pA8->f1C * w, D_L01_00233DD8[D_L01_001D8A30].pA8->f20 * h);
    func_L01_00516470(0x13000F, D_L01_00233DD8[D_L01_001D8A30].pA8->f14 + D_L01_001D8B1C, D_L01_00233DD8[D_L01_001D8A30].pA8->f18 + D_L01_001D8B20);
}
/* localdecomp:end func_L01_0048BD78 */
