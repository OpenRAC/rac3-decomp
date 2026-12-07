#include "common.h"

/* NTSC-U counterpart of func_L01_004C99F8 (src/levels/shared/L01_004C6618.c): 16 -> 19, 10 -> 12, 2 -> 3 frames, frame counts not scaled by 5/6; case 1 stores the timer after the state */
typedef struct {
    u8 pad[80];
} Ent_4C4520;
typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    s32 w4;
    s32 w8;
    s32 w12;
    s32 w16;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w32;
    s32 w36;
    s32 w40;
    s32 w44;
    s32 w48;
    s32 w52;
    s32 w56;
    s32 w60;
    s32 owner;
    char pad44[0x50 - 0x44];
} Slot;
typedef struct {
    u8 pad[64];
    s32 handle;
    u8 pad2[12];
} Ent_004C45F8;
typedef struct {
    s32 w0;
    s32 w4;
    s32 pad8[2];
} E_4C46A8;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} Unk24FA60;
typedef int u128_4C4A18 __attribute__((mode(TI)));
typedef struct {
    u128_4C4A18 pos;
    f32 x10;
    f32 x14;
    f32 x18;
    u8 *x1C;
} E_4C4A18;
typedef struct {
    u8 pad0[872];
    s16 x368;
    u8 pad36A[8790];
    u8 *x25C0;
} S_4C4A18;
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4_004C4AD8;
typedef struct {
    u8 p0[0x10];
    Vec4_004C4AD8 x10;
} O_004C4AD8;
typedef struct {
    u8 p0[0xE0];
    Vec4_004C4AD8 xE0;
} P_004C4AD8;
typedef struct {
    Vec4_004C4AD8 x0;
    f32 x10;
    f32 x14;
    f32 x18;
    O_004C4AD8 *x1C;
} T_004C4AD8;
typedef struct {
    u8 p0[0x368];
    s16 x368;
    u8 p36A[0x25C0 - 0x36A];
    P_004C4AD8 *x25C0;
} S_004C4AD8;
typedef struct { u8 a; u8 b; u8 pad[238]; } Ent_004C4F88;
typedef struct {
    u8 pad0[4608];
    s32 f4608;
    u8 pad4612[36];
    s32 f4648;
} Game_004C5038;
typedef struct {
    u8 pad0[28];
    s32 f28;
} Ent_004C5038;
typedef struct {
    u8 pad0[16];
    f32 x;
    f32 y;
    f32 z;
    u8 pad1C[20];
    u8 b30;
    u8 pad31[3];
    u16 h34;
    u8 pad36[98];
    s32 f98;
} Obj_4C5DE0;
typedef struct {
    u8 pad0[336];
    s16 unk150;
    s16 unk152;
} G4C67B8;
typedef struct { u8 pad[336]; s16 a; s16 b; } Ent_004C6A70;
typedef struct {
    int a[64];
    int b[64];
    int c[8];
    int n220;
    int n224;
    int n228;
} S_4C7228;

typedef struct {
    s32 x,y,z;
    u16 width,height;
} Box_004C6620;
typedef struct {
    f32 x,y;
    u8 pad8[0x1E - 8];
    u16 mask;
    u8 pad20[0x1190-0x20];
} Sector_004C6620;
#include "vu0.h"
typedef struct {
    f32 grid[16][16];
    f32 s[16];
    f32 e[16];
    f32 n[16];
    f32 w[16];
    f32 n2[16];
    f32 w2[16];
    f32 c[6];
    u8 pad598[0x28];
} Layer_004C67A0;
typedef struct {
    f32 x, y, z;
    u8 nb[8];
    u8 pad14[0x3C];
    Layer_004C67A0 b[3];
} Tile_004C67A0;
typedef struct {
    f32 grid[16][16];
    u8 pad400[0x80];
    f32 edgeY[16];
    f32 edgeX[16];
    u8 pad500[0x8C];
    f32 corner;
    u8 pad590[0x30];
} Layer_004C6D40;
typedef struct {
    f32 x, y, z;
    u8 padC[0x50 - 0xC];
    Layer_004C6D40 cells[3];
    u8 pad[0x1190 - 0x50 - 3 * 0x5C0];
} Tile_004C6D40;
#include "vu0.h"
typedef int Q_004C70A8 __attribute__((mode(TI)));
typedef struct {
    Vec4_004C4AD8 v[4];
    u32 color[4];
    f32 uv[4][2];
    unsigned long zero, texture, tag, prim;
} Work_004C70A8;
#include "vu0.h"
typedef struct { u8 pad[0x368]; s16 state; u8 gap[0x25C0-0x36A]; u8 *camera; s32 mode; u8 gap2[0x25ED-0x25C8]; u8 disabled; } Hero_004C7438;
#include "vu0.h"
typedef struct {
    u8 pad0[0x18];
    s32 hit;
    s32 count;
    Vec4_004C4AD8 position;
    u8 pad30[0x10];
    Vec4_004C4AD8 normal;
} Hit_004C7A18;
#include "vu0.h"
#include "vu0.h"
typedef struct {
    Vec4_004C4AD8 direction, position, velocity;
    u8 *target;
    s32 *ignore;
    s32 ignore_count;
    f32 radius, blend, min_dot;
    s32 unused48, mask, allow_type5, stamp, offset_enabled;
    f32 offset;
} State_004C7E70;
typedef struct {
    u8 pad[0x18];
    u8 *target;
    u8 pad1C[4];
    Vec4_004C4AD8 near_pos, hit_pos, direction;
} Collision_004C7E70;
#include "vu0.h"
extern f32 fe_func_0038D0B0(f32);
extern f32 fe_func_0038D098(f32);
typedef struct { u8 pad[0x400]; s32 count; } Table_004C88C8;
typedef struct { u8 pad[0xD4]; u8 state; } State_004C88C8;
extern Ent_004C4F88 D_L01_002C5640[];
extern void fe_func_00382810(s32, s32, s32, f32, f32, f32, f32);
extern void func_L01_004AD960(s32);
#include "vu0.h"
#include "vu0.h"
typedef struct { u8 pad[0x164]; u8 *color; } Info_004C9030;
extern s32 fe_func_003A0EC0(s32, s32, s32, s32, u8 *);
typedef int Q_004C9500 __attribute__((mode(TI)));
typedef struct { u8 p0[0x24]; s32 f24; u8 p28[0x44]; s32 f6C; u8 p70[0x24]; s32 f94; } S_004C9500;
extern s32 D_L01_001DB044;
extern s32 D_L01_001DB028_004C5E38;
extern s32 D_L01_001DB024_004C5E38;
typedef struct {
    s16 state;
    s16 timer;
    f32 step;
    s16 item;
    s16 item2;
    u8 flag0C;
    u8 flag0D;
    s16 flag0E;
    Q_004C9500 position;
    Q_004C9500 rotation;
    u8 *moby;
    u8 flag34;
    u8 flag35;
    s16 fade;
} Ctl_004C9500;
extern u8 D_001425C0[];
extern Ent_004C4F88 D_L01_002C5640[];
#include "vu0.h"

/* localdecomp:start func_L01_004C5E38 */
typedef int Q_004C99F8 __attribute__((mode(TI)));
typedef struct {
    u8 pad00[0x140];
    f32 position[4];
    f32 rotation[4];
    f32 forward[4];
} Cam_004C99F8;
typedef struct {
    u8 pad00[0x34];
    u16 x34;
    u8 pad36[0xF0 - 0x36];
    f32 rot[4];
} Moby_004C99F8;
typedef struct {
    u8 pad[0x76];
    s16 mode0;
    u8 pad78[0x20];
    s16 position;
    u8 pad9A[4];
    s16 mode1;
} Stream_004C99F8;

typedef struct {
    s16 state;
    s16 timer;
    f32 step;
    s16 item;
    s16 item2;
    u8 flag0C;
    u8 flag0D;
    s16 flag0E;
    u8 pad10[0x20];
    u8 *moby;
    u8 flag34;
    u8 flag35;
    s16 fade;
} Ctl_004C99F8;
extern Ctl_004C99F8 D_L01_001E1180 __attribute__((section(".sdata")));
extern s32 D_L01_001DB024_004C5E38;
__asm__(".extern D_L01_001DB024_004C5E38, 4");
extern s32 D_L01_001DB028_004C5E38;
__asm__(".extern D_L01_001DB028_004C5E38, 4");
extern s32 D_L01_001DB044;
__asm__(".extern D_L01_001DB044, 4");
extern s32 D_L01_001DB048;
__asm__(".extern D_L01_001DB048, 4");
extern s32 D_L01_001DB04C;
__asm__(".extern D_L01_001DB04C, 4");
extern s32 D_L01_001DB050;
__asm__(".extern D_L01_001DB050, 4");
extern s32 D_L01_001D7B88;
__asm__(".extern D_L01_001D7B88, 4");
extern Cam_004C99F8 D_L01_001E2900;
extern f32 D_L01_001E76B0[];
extern Stream_004C99F8 D_001CCFD0;
extern u8 D_001425C0[];
extern s16 D_001A4DC0[];
extern Ent_004C4F88 D_L01_002C5640[];

extern s32 fe_func_0038CB00(void *);
extern void func_L01_00402768(void *, s32);
extern void func_L01_004C67B8(void);
extern void func_L01_004C6A70(void);
extern void fe_func_003A1798(void);
extern void fe_func_0038D278(void *);
extern f32 fe_func_0038DAB8(f32, f32);
extern f32 fe_func_0038D0B0(f32);
extern f32 fe_func_0038D098(f32);
extern void fe_func_003873C0(void);
extern void func_L01_004CA088_004C99F8(void *);
extern void func_L01_004CA478_004C99F8(void *);
extern u8 *func_L01_004C6638(u8 *);
extern void func_L01_004C7720(u8 *, s32, s32);
extern void func_L01_004C5DE0(void);
extern void func_L01_00416640(s32, s32);
extern void func_L01_00416CC8(s32);
extern s32 func_L01_00449AE8(s32);
extern s32 fe_func_003A0EC0(s32, s32, s32, s32, u8 *);
extern void fe_func_00382810(s32, s32, s32, f32, f32, f32, f32);
extern void func_L01_004AD960(s32);

void func_L01_004C5E38(void) {
    Moby_004C99F8 *m;
    Stream_004C99F8 *s;
    f32 t;

    switch (D_L01_001E1180.state) {
    case 0:
        if (fe_func_0038CB00(&D_L01_001E1180.timer)) {
            if (D_L01_001DB024_004C5E38 != 0) {
                s = &D_001CCFD0;
                if (!(s->mode0 == 0 && s->mode1 == 3 && s->position < 7000)) {
                    if (D_L01_001DB028_004C5E38++ < 19) goto wait;
                }
            }
            s = &D_001CCFD0;
            if (s->mode0 == 0 && s->mode1 == 3 && s->position < 7000 && D_L01_001DB024_004C5E38 != 0) {
                fe_func_003A1798();
                D_L01_001DB024_004C5E38 = 0;
            }
            D_L01_001DB028_004C5E38 = 0;
            D_L01_001E2900.position[0] = 25.0f;
            D_L01_001E2900.position[1] = 25.0f;
            D_L01_001E2900.position[2] = 900.0f;
            fe_func_0038D278(D_L01_001E2900.forward);
            D_L01_001E1180.state = 1;
            D_L01_001E1180.timer = D_L01_001DB048;
            D_L01_001E1180.flag0E = 0;
            m = (Moby_004C99F8 *)D_L01_001E1180.moby;
            D_L01_001E2900.rotation[0] = D_L01_001E2900.rotation[1] = D_L01_001E2900.rotation[2] = 0.0f;
            *(Q_004C99F8 *)m->rot = *(Q_004C99F8 *)D_L01_001E2900.rotation;
            if (D_L01_001E1180.flag35) {
                m->rot[1] = fe_func_0038DAB8(m->rot[1], -1.5707964f);
            }
            t = fe_func_0038D0B0(0.55501467f);
            D_L01_001E76B0[0] = t / fe_func_0038D098(0.55501467f);
            fe_func_003873C0();
            m->x34 &= 0xFFBE;
            break;
        }
    wait:
        func_L01_00402768(func_L01_004C67B8, 0);
        break;
    case 1:
        func_L01_004CA088_004C99F8(D_L01_001E1180.moby);
        if (fe_func_0038CB00(&D_L01_001E1180.timer)) {
            D_L01_001E1180.state = 2;
            D_L01_001E1180.timer = D_L01_001DB04C;
            D_L01_001E1180.flag34 = 0;
            D_L01_001E1180.step = 1.0f / D_L01_001E1180.timer;
        }
        break;
    case 2: {
        u8 *m2 = D_L01_001E1180.moby;
        func_L01_004CA088_004C99F8(m2);
        func_L01_004CA478_004C99F8(m2);
        if (fe_func_0038CB00(&D_L01_001E1180.timer)) {
            D_L01_001E1180.timer = 2;
            D_L01_001E1180.state = 3;
            D_L01_001E1180.fade = 0x80;
            func_L01_00402768(func_L01_004C6A70, 0);
        }
        break;
    }
    case 3: {
        u8 *m3 = D_L01_001E1180.moby;
        func_L01_00402768(func_L01_004C6A70, 0);
        if (fe_func_0038CB00(&D_L01_001E1180.timer)) {
            D_L01_001E1180.timer = 12;
            D_L01_001E1180.state = 4;
            D_L01_001E1180.moby = func_L01_004C6638(m3);
            func_L01_004C7720(D_L01_001E1180.moby, D_L01_001E1180.item, (D_001425C0[D_L01_001E1180.item] + D_L01_002C5640)->b + 1);
        }
        break;
    }
    case 4:
        if (D_L01_001E1180.moby) func_L01_004CA088_004C99F8(D_L01_001E1180.moby);
        func_L01_00402768(func_L01_004C6A70, 0);
        D_L01_001E1180.fade = (f32)D_L01_001E1180.timer / 12.0f * 128.0f;
        if (fe_func_0038CB00(&D_L01_001E1180.timer)) {
            D_L01_001E1180.fade = 0;
            D_L01_001E1180.state = 5;
            D_L01_001E1180.timer = D_L01_001DB050;
        }
        break;
    case 5:
        if (D_L01_001E1180.moby) func_L01_004CA088_004C99F8(D_L01_001E1180.moby);
        if (fe_func_0038CB00(&D_L01_001E1180.timer)) {
            D_L01_001E1180.timer = 3;
            D_L01_001E1180.state = 6;
        }
        break;
    case 6:
        if (D_L01_001E1180.moby) func_L01_004CA088_004C99F8(D_L01_001E1180.moby);
        func_L01_00402768(func_L01_004C67B8, 0);
        if (fe_func_0038CB00(&D_L01_001E1180.timer)) {
            Stream_004C99F8 *s6;
            D_L01_001E1180.timer = 0;
            D_L01_001E1180.step = 1.0f / (D_L01_001DB044);
            D_001A4DC0[0] = (D_L01_001DB044 + 5);
            D_L01_001E1180.flag0D = D_L01_001E1180.flag0E = 1;
            func_L01_004C5DE0();
            D_L01_001E1180.moby = 0;
            func_L01_00416640(D_L01_001E1180.item, 0);
            s6 = &D_001CCFD0;
            if (s6->mode0 != 6 && s6->mode0 != 7) s6->mode0 = 5;
            if (s6->mode1 != 6 && s6->mode1 != 7) s6->mode1 = 5;
            func_L01_00416CC8(D_L01_001E1180.item);
            func_L01_00449AE8(D_L01_001E1180.item);
            D_L01_001E1180.state = 7;
        }
        break;
    case 7:
        if (D_L01_001E1180.timer++ >= D_L01_001DB044) {
            fe_func_003A0EC0(0, 2, 0, 0, 0);
            fe_func_00382810(0, 0, 3, 1.11002934f, 0.00499999989f, 0.200000003f, 0.0f);
            D_L01_001D7B88 = 0xE0;
            func_L01_004AD960(1);
        } else {
            func_L01_00402768(func_L01_004C67B8, 0);
        }
        break;
    }
}
/* localdecomp:end func_L01_004C5E38 */
