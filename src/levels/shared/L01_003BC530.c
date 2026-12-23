#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} V_3B9B00;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3B9B00 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} M_3B9B00;
typedef struct { u8 b[256]; } C_3B9B00;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} V_3B9D08;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3B9D08 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} M_3B9D08;
typedef struct { u8 b[256]; } C_3B9D08;
typedef struct {
    u8 pad0[28];
    f32 f28;
    u8 pad1[104];
    f32 f136;
    u8 pad2[28];
    s32 i168;
    u8 pad3[4];
    u8 v176[16];
} V_003B9F08;
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 b33;
    u8 pad1[15];
    u8 b49;
    u8 pad2[2];
    u16 h52;
    u8 pad3[50];
    V_003B9F08 *vars;
    u8 pad4[62];
    s16 oclass;
    u8 pad5[84];
} M_003B9F08;
typedef struct {
    u8 pad0[28];
    f32 f28;
    u8 pad1[104];
    f32 f136;
    u8 pad2[28];
    s32 i168;
    u8 pad3[4];
    u8 v176[16];
} V_003BA0F8;
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 b33;
    u8 pad1[15];
    u8 b49;
    u8 pad2[2];
    u16 h52;
    u8 pad3[50];
    V_003BA0F8 *vars;
    u8 pad4[62];
    s16 oclass;
    u8 pad5[84];
} M_003BA0F8;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} V_3BA2E8;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3BA2E8 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} M_3BA2E8;
typedef struct { u8 b[256]; } C_3BA2E8;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} V_3BA4F0;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3BA4F0 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} M_3BA4F0;
typedef struct { u8 b[256]; } C_3BA4F0;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} V_3BA6D0;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3BA6D0 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} M_3BA6D0;
typedef struct { u8 b[256]; } C_3BA6D0;
typedef struct {
    u8 pad0[28];
    f32 phase;
    u8 pad20[136 - 32];
    f32 size;
    u8 pad8C[168 - 140];
    s32 range;
    u8 padAC[4];
    u8 trail0[32];
    u8 trail1[32];
} Vars_003BA8B0;
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 group;
    u8 pad22[49 - 34];
    u8 visible;
    u8 pad32[2];
    u16 flags;
    u8 pad36[104 - 54];
    Vars_003BA8B0 *vars;
    u8 pad6C[170 - 108];
    s16 oclass;
    u8 padAC[84];
} Moby_003BA8B0;
typedef struct {
    u8 pad[0x1C];
    f32 f1C;
    u8 pad2[0x88 - 0x20];
    f32 f88;
    u8 pad3[0xA8 - 0x8C];
    int xA8;
    u8 pad4[0xB0 - 0xAC];
    u8 xB0[4];
} S_3BAAD8v;
typedef struct {
    u8 pad[0x20];
    u8 b20;
    u8 b21;
    u8 pad2[0x31 - 0x22];
    u8 b31;
    u8 pad3[0x34 - 0x32];
    u16 h34;
    u8 pad4[0x68 - 0x36];
    S_3BAAD8v *v;
    u8 pad5[0xAA - 0x6C];
    s16 hAA;
} S_3BAAD8m;

typedef struct {
    u8 pad[0x24];
    f32 f24;
} P_003B8B50;
typedef struct {
    u8 pad[0xC];
    s32 iC;
    u8 pad2[0xAC - 0x10];
    s16 hAC;
} V_003B8B50;
typedef struct {
    u8 pad[0x20];
    u8 b20;
    u8 b21;
    u8 pad2[0x24 - 0x22];
    P_003B8B50 *p24;
    u8 pad3[0x2C - 0x28];
    f32 f2C;
    u8 pad4[0x34 - 0x30];
    u16 h34;
    u8 pad5[0x68 - 0x36];
    V_003B8B50 *v;
    u8 pad6[0xAA - 0x6C];
    s16 hAA;
} M_003B8B50;

typedef struct {
    u8 pad0[0x84];
    s16 h84;
    u8 pad86[0x9C - 0x86];
    s32 i9C;
} V_003BB258;
typedef struct {
    u8 pad0[0x68];
    V_003BB258 *vars;
    u8 pad6C[0x78 - 0x6C];
    s32 i78;
    u8 pad7C[0xAA - 0x7C];
    s16 hAA;
} M_003BB258;


/* localdecomp:start func_L01_003BC530 */
extern void (**func_L01_0043B568(s32, s32, s32))(void *, void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern u8 D_L01_001E2A40[];
extern u8 D_L01_002BB070[];

/* Moby update by state. State 0 passes the moby and the block D_L01_002BB070 to entry 0 of class
   0x194C's function table, then goes to state 1, which stops its sounds and sets mode bits
   (probably switching it off). State 2 probes the ground under it while it is visible and the
   camera is within 32 units. State 3 counts 501 frames and then goes back to state 1. */
void func_L01_003BC530(u8 *moby) {
    void (**interface)(void *, void *);
    s32 frames;

    switch (moby[0x20]) {
    case 0:
        interface = func_L01_0043B568(0x194C, 0, 4);
        if (interface != 0) {
            (*interface)(moby, D_L01_002BB070);
        }
        goto call;
    case 1:
        goto body;
    case 2:
        if (moby[0x31] != 0) {
            if (func_L01_0040E548(D_L01_001E2A40, moby + 0x10) < 1024.0f) {
                func_L01_004472C0(moby);
                moby[0x6F] = 0x1E;
            }
        }
        break;
    case 3:
        frames = *(u16 *)(moby + 0x96) + 1;
        *(u16 *)(moby + 0x96) = frames;
        if ((u16)frames < 0x1F5) {
            break;
        }
    call:
        func_L01_004450F0(moby, 1, -1);
    body:
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        func_L01_004AA7E8(moby, 1);
        *(u16 *)(moby + 0x34) |= 2;
        break;
    }
}
/* localdecomp:end func_L01_003BC530 */

/* localdecomp:start func_L01_003BC658 */
/* Returns D_L01_002BB070, the block that the state-0 setup above passes to class 0x194C. */
u8 *func_L01_003BC658(void) {
    return D_L01_002BB070;
}
/* localdecomp:end func_L01_003BC658 */

/* localdecomp:start func_L01_003BC668 */
extern u8 D_L01_001D66B0[8];
extern u8 *func_L01_0045B958(void *);
extern void func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00452310(void *m, s32 a, void *b, s32 c, s32 d, f32 x0, f32 x1, f32 x2, f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 f, s32 g);
extern s32 func_003A52A0(s32, s32, void *);

/* Destruction effects for the moby: an explosion at its position, a call to func_L01_00452310
   (probably throwing its pieces) with the walker's current step as their velocity, or zero if it
   is not a walker, and its class sound 3. */
void func_L01_003BC668(u8 *moby) {
    vu0_q velocity;
    vu0_q *velocity_ptr;
    u8 *walker;

    velocity_ptr = &velocity;
    velocity = *(vu0_q *)D_L01_001D66B0;
    walker = func_L01_0045B958(moby);
    if (walker != 0) {
        velocity = *(vu0_q *)(walker + 0xA0);
    }
    func_L01_003303B8(moby + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.5f, 0.0f, 0.0f, 2.0f, 1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    func_L01_00452310(moby, 0x1FFF, velocity_ptr, 1, 0x14, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
    func_003A52A0(3, 0, moby);
}
/* localdecomp:end func_L01_003BC668 */

/* localdecomp:start func_L01_003BC7D0 */
extern void func_003C2880(void *);
extern s32 func_L01_003BC920(void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_00404A10_003BC7D0(void *, void *);
extern void func_L01_003BC978(u8 *);
extern f32 D_L01_001DE9AC;
__asm__(".extern D_L01_001DE9AC, 4");
extern f32 D_L01_001DE9B4;
__asm__(".extern D_L01_001DE9B4, 4");
extern f32 D_L01_001DE9C4;
__asm__(".extern D_L01_001DE9C4, 4");
extern f32 D_L01_001DE9C8;
__asm__(".extern D_L01_001DE9C8, 4");

/* Update of what is probably an arrow that points at a target. Fades it in, or out and removes
   the moby once the flag at pvars +0x14 is set; eases the blend at pvars +0x18 towards 1 while
   the target is wholly in view and towards 0 otherwise; spins the moby about its x axis and
   queues its draw callback. */
void func_L01_003BC7D0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 fade;
    f32 fade_step;

    if (*(s32 *)(pvars + 0x14) != 0) {
        fade_step = D_L01_001DE9AC;
        *(f32 *)(pvars + 0x10) = *(f32 *)(pvars + 0x10) - fade_step;
        if (*(f32 *)(pvars + 0x10) < fade_step) {
            func_003C2880(moby);
            return;
        }
    } else if (*(f32 *)(pvars + 0x10) < 1.0f) {
        fade = *(f32 *)(pvars + 0x10) + D_L01_001DE9AC;
        *(f32 *)(pvars + 0x10) = fade;
        if (1.0f < fade) {
            *(f32 *)(pvars + 0x10) = 1.0f;
        }
    }
    if (func_L01_003BC920(moby, pvars) != 0) {
        *(f32 *)(pvars + 0x18) = *(f32 *)(pvars + 0x18) + ((1.0f - *(f32 *)(pvars + 0x18)) * D_L01_001DE9C4 + D_L01_001DE9C8);
    } else {
        *(f32 *)(pvars + 0x18) = *(f32 *)(pvars + 0x18) - (*(f32 *)(pvars + 0x18) * D_L01_001DE9C4 + D_L01_001DE9C8);
    }
    if (*(f32 *)(pvars + 0x18) > 1.0f) {
        *(f32 *)(pvars + 0x18) = 1.0f;
    } else if (*(f32 *)(pvars + 0x18) < 0.0f) {
        *(f32 *)(pvars + 0x18) = 0.0f;
    }
    *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), D_L01_001DE9B4);
    func_L01_00404A10_003BC7D0(func_L01_003BC978, moby);
}
/* localdecomp:end func_L01_003BC7D0 */

/* localdecomp:start func_L01_003BC920 */
extern f32 func_0038CF00(void *, void *);
extern s32 func_0038DC20(void *, f32);
extern u8 D_L01_001E29C0[];
extern f32 D_L01_001DE9B8;
__asm__(".extern D_L01_001DE9B8, 4");
extern f32 D_L01_001DE9BC;
__asm__(".extern D_L01_001DE9BC, 4");
extern f32 D_L01_001DE9C0;
__asm__(".extern D_L01_001DE9C0, 4");

/* Sets the target point's w (+0xC) from its distance to the camera (a base plus a per-unit
   amount), then returns 1 if a sphere of radius D_L01_001DE9C0 about the point is wholly inside
   the view. */
s32 func_L01_003BC920(void *moby, void *target) {
    f32 distance = func_0038CF00(target, D_L01_001E29C0);
    f32 radius = D_L01_001DE9C0;
    *(f32 *)((u8 *)target + 0xC) = D_L01_001DE9B8 + distance * D_L01_001DE9BC;
    return func_0038DC20(target, radius) == 1;
}
/* localdecomp:end func_L01_003BC920 */

/* localdecomp:start func_L01_003BC978 */
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(f32, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_0038D308(void *, void *);
extern void func_0038D328(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern void func_003A9440(s32, unsigned long);
extern long func_00389598(s32);
extern void func_0038C750(void);
extern void func_003D3A24(s32, void *, void *, void *, s32);
extern u8 D_L01_001E29E0_003BC978[];
__asm__(".extern D_L01_001DE990, 8");
extern u8 D_L01_001DE990;
__asm__(".extern D_L01_001DE9E0, 8");
extern u8 D_L01_001DE9E0;
extern u8 D_L01_002BB0F0[];
extern u8 D_L01_002BB170[];
extern u8 D_L01_002BB260[];
extern f32 D_L01_002A2D70[];
extern s32 D_L01_001E2178;
__asm__(".extern D_L01_001E2178, 64");
extern u8 D_L01_001E2880_003BC978[];
extern u8 D_001A4BE0[];
__asm__(".extern D_L01_001DE980, 4");
extern f32 D_L01_001DE980;
__asm__(".extern D_L01_001DE984, 4");
extern f32 D_L01_001DE984;
__asm__(".extern D_L01_001DE9A0, 4");
extern f32 D_L01_001DE9A0;
__asm__(".extern D_L01_001DE9A4, 4");
extern f32 D_L01_001DE9A4;
__asm__(".extern D_L01_001DE9A8, 4");
extern f32 D_L01_001DE9A8;
__asm__(".extern D_L01_001DE9CC, 4");
extern f32 D_L01_001DE9CC;
__asm__(".extern D_L01_001DE9D0, 4");
extern f32 D_L01_001DE9D0;
__asm__(".extern D_L01_001DE9D4, 4");
extern s32 D_L01_001DE9D4;

/* Draw callback of the arrow. Places the moby at a fixed distance from the camera, blending from
   a fixed spot on screen (blend 0) to the direction of the target (blend 1), scales it by the
   fade, turns it to face from the hero to the target, then builds its matrix and draws two
   textured strips. */
void func_L01_003BC978(u8 *moby) {
    f32 screen_point[4];
    f32 target_point[4];
    f32 offset[4];
    f32 arrow_pos[4];
    f32 vertex[4];
    f32 row_x[4];
    f32 row_y[4];
    f32 row_z[4];
    f32 row_pos[4];
    u8 *pvars;
    f32 scale;
    f32 fade;
    f32 blend;
    f32 pitch;
    f32 g;
    f32 min_scale;
    s32 i;
    u8 *view_data;
    s32 count_a;
    s32 count_b;
    u8 *verts_a;
    u8 *verts_b;
    u8 *uvs_a;
    u8 *uvs_b;
    f32 *o;
    s32 *color_ptr;
    s32 color;
    f32 x;
    f32 y;
    f32 z;
    u8 *s;

    pvars = *(u8 **)(moby + 0x68);
    view_data = D_L01_001E2880_003BC978;
    func_0038D000(offset, &D_L01_001DE990, D_L01_001E29E0_003BC978);
    func_0038CF68(D_L01_001DE9A0, screen_point, offset);
    vec_add_ab(screen_point, screen_point, (D_L01_001E29E0_003BC978 - 0x20));
    vec_sub_ba(offset, pvars, (D_L01_001E29E0_003BC978 - 0x20));
    func_0038CF68(D_L01_001DE9A0, target_point, offset);
    vec_add_ab(target_point, target_point, (D_L01_001E29E0_003BC978 - 0x20));
    vec_sub_ba(offset, target_point, screen_point);
    func_0038CE20(arrow_pos, offset, *(f32 *)(pvars + 0x18));
    vec_add_ba(arrow_pos, arrow_pos, screen_point);
    vec_sub_ba(offset, arrow_pos, (D_L01_001E29E0_003BC978 - 0x20));
    func_0038CF68(D_L01_001DE9A0, arrow_pos, offset);
    vec_add_ab(arrow_pos, arrow_pos, (D_L01_001E29E0_003BC978 - 0x20));
    fade = *(f32 *)(pvars + 0x10);
    blend = *(f32 *)(pvars + 0x18);
    min_scale = fade * D_L01_001DE9A4;
    scale = fade * D_L01_001DE9A8;
    scale -= min_scale;
    scale *= blend;
    scale += min_scale;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * scale;
    vec_sub_ba(offset, pvars, D_001A4BE0 + 0x80);
    *(f32 *)(moby + 0xF8) = func_0038D160(offset[0], offset[1]);
    pitch = func_0038DBA0(*(f32 *)(moby + 0xF8), *(f32 *)(D_L01_001E29E0_003BC978 - 8));
    pitch -= 1.5707964f;
    pitch *= 0.63661975f;
    pitch *= D_L01_001DE9CC;
    *(f32 *)(moby + 0xF4) = (D_L01_001DE9D0 - pitch) * *(f32 *)(pvars + 0x18) + pitch;
    func_0038D308(moby + 0xC0, moby + 0xF0);
    func_0038CE20(offset, moby + 0xC0, (*(f32 *)(pvars + 0x18) * 0.5f + 0.5f) * scale * D_L01_001DE980);
    vec_sub_ab(arrow_pos, arrow_pos, offset);
    func_0038D328(row_x, moby + 0xF0);
    func_0038CE20(row_x, row_x, D_L01_001DE980 * scale);
    func_0038CE20(row_y, row_y, D_L01_001DE984 * scale);
    func_0038CE20(row_z, row_z, D_L01_001DE984 * scale);
    *(vu0_q *)row_pos = *(vu0_q *)arrow_pos;
    row_pos[3] = 1.0f;
    func_003A9440(8, 0);
    func_003A9440(0x14, 0xFF9000000260UL);
    func_003A9440(0x47, 0x5360B);
    func_003A9440(6, func_00389598(D_L01_001DE9D4));
    func_003A9440(0x42, 0x8000000044UL);
    func_0038C750();
    /* Give all 16 vertex colors the same value. */
    color_ptr = &D_L01_001E2178 + 15;
    color = 0x411465B7;
    for (i = 15; i >= 0; i--) {
        *color_ptr = color;
        color_ptr--;
    }
    /* The order of the two strips depends on whether the arrow points away from the camera (yaws
       within 90 degrees), probably so the nearer one is drawn last. */
    if (func_0038DBA0(*(f32 *)(moby + 0xF8), *(f32 *)(view_data + 0x158)) < 1.5707964f) {
        uvs_a = &D_L01_001DE9E0;
        verts_a = D_L01_002BB0F0;
        count_a = 8;
        verts_b = D_L01_002BB170;
        count_b = 15;
        uvs_b = D_L01_002BB260;
    } else {
        uvs_b = &D_L01_001DE9E0;
        verts_a = D_L01_002BB170;
        count_a = 15;
        uvs_a = D_L01_002BB260;
        count_b = 8;
        verts_b = D_L01_002BB0F0;
    }
    for (i = 0; i < count_a; i++) {
        func_0038D028(vertex, verts_a + i * 0x10, row_x);
        x = vertex[0];
        y = vertex[1];
        z = vertex[2];
        D_L01_002A2D70[i * 3] = x;
        D_L01_002A2D70[i * 3 + 1] = y;
        D_L01_002A2D70[i * 3 + 2] = z;
    }
    func_003D3A24(count_a, D_L01_002A2D70, &D_L01_001E2178, uvs_a, 1);
    for (i = 0; i < count_b; i++) {
        func_0038D028(vertex, verts_b + i * 0x10, row_x);
        x = vertex[0];
        y = vertex[1];
        z = vertex[2];
        D_L01_002A2D70[i * 3] = x;
        D_L01_002A2D70[i * 3 + 1] = y;
        D_L01_002A2D70[i * 3 + 2] = z;
    }
    func_003D3A24(count_b, D_L01_002A2D70, &D_L01_001E2178, uvs_b, 1);
}
/* localdecomp:end func_L01_003BC978 */
