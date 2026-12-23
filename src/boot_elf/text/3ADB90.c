#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003AB2B8(void *, s32);
/* --- end of declarations from other files --- */

/* declarations of 3AD6E0.c's earlier functions */
typedef struct { u8 p0[0x18]; f32 f18; s32 f1C; s32 f20; f32 f24; s8 b28; u8 p29[3]; s32 f2C; u8 p30[0x50]; s32 f80; s32 f84; } S_3A7E80;
typedef struct { u8 pad[0x30]; f32 m[4][4]; f32 v[4]; } S_3A7F90;
typedef struct { f32 a[3]; f32 b[3]; } V_7FC8;
extern void func_003AD7E0(S_3A7E80 *o);
extern void func_003AD8A0(void *p, s32 value);
extern void func_003AD8D8(void *p, s32 value);
extern u8 func_003AD8E0(void *p, u8 value);
extern void func_003AD8F0(S_3A7F90 *p, s32 i, f32 a, f32 b, f32 c, f32 d, f32 e);
extern void func_003AD928(V_7FC8 *s, s32 i, f32 x, f32 y);
extern void func_003AD940(void *p, s32 value);
extern void func_003AD948(u8 *p, s32 a);
extern void func_003AD988(void *p, s32 value);
extern void func_003AD990(void *p, f32 value);

/* localdecomp:start func_003ADB90 */
typedef struct { s32 pad0[0xE]; u8 pad38[2]; u8 flag3A; u8 pad3B; } T3C_003ADB90;
typedef struct { s32 pad0[0xC]; } T30_003ADB90;
typedef struct { s32 pad0[0x10]; } T40_003ADB90;
typedef struct { s32 pad0[0x22]; } T88_003ADB90;
typedef struct {
    T3C_003ADB90 ammo_back;
    T3C_003ADB90 ammo_outline;
    T3C_003ADB90 weapon_xp;
    u8 bufB4[0x18];
    u8 padCC[4];
    T40_003ADB90 ammo_text;
    T30_003ADB90 ammo_icon;
    T3C_003ADB90 bolt_back;
    T3C_003ADB90 bolt_outline;
    u8 buf1B8[0x18];
    T40_003ADB90 bolt_text;
    T30_003ADB90 bolt_icon;
    u8 pad240[4];
    T3C_003ADB90 wheel_back;
    T3C_003ADB90 wheel_border;
    T3C_003ADB90 slices[8];
    T3C_003ADB90 w49C;
    T3C_003ADB90 w4D8;
    T3C_003ADB90 w514;
    T3C_003ADB90 w550;
    T3C_003ADB90 w58C;
    T30_003ADB90 w5C8;
    T30_003ADB90 w5F8;
    T3C_003ADB90 wheel_highlight;
    T30_003ADB90 icons[8];
    f32 *wheel_visibility;
    T88_003ADB90 fx7E8;
    T88_003ADB90 fx870;
    T88_003ADB90 fx8F8;
    T88_003ADB90 fx980;
    T88_003ADB90 fxA08;
    T88_003ADB90 fxA90;
    void *fB18;
    void *fB1C;
    u8 padB20[8];
    s32 fB28;
    s32 fB2C;
    s32 fB30;
    s32 fB34;
    s32 fB38;
    s32 fB3C;
    u8 fB40;
    u8 padB41[3];
    s32 fB44;
} S_003ADB90;

extern u8 D_001D8530[];
extern u8 D_001D8540[];
extern u8 D_001D8550[];
extern u8 D_001D8558[];
extern u8 D_001D8568[];
extern u8 D_001D8578[];
extern u8 D_001D8588[];
extern u8 D_001D8598[];
extern u8 D_001D85A8[];
extern u8 D_001D85B8[];
extern u8 D_001D85C8[];
extern u8 D_001D85D8[];
extern u8 D_001D85E8[];
extern u8 D_001D85F8[];
extern u8 D_001D8608[];
extern u8 D_001D8618[];
extern u8 D_001D8630[];
extern u8 D_001D8640[];
extern u8 D_001D8650[];
extern u8 D_001D8660[];
extern u8 D_001D8670[];
extern s32 D_001D867C;
extern s32 D_001D8680;
extern f32 D_001D8684;
extern f32 D_001D8688;
extern f32 D_001D868C;
extern s32 D_001D8690;
extern s32 D_001D8694;
extern s32 D_001D8698;
extern s32 D_001D869C;
extern f32 D_001D86A0;
extern f32 D_001D86A4;
extern f32 D_001D86A8;
extern s32 D_001D86AC;
extern s32 D_001D86B0;
extern s32 D_001D86B4;
extern s32 D_00143950[];
__asm__(".extern D_001D867C, 4");
__asm__(".extern D_001D8680, 4");
__asm__(".extern D_001D8684, 4");
__asm__(".extern D_001D8688, 4");
__asm__(".extern D_001D868C, 4");
__asm__(".extern D_001D8690, 4");
__asm__(".extern D_001D8694, 4");
__asm__(".extern D_001D8698, 4");
__asm__(".extern D_001D869C, 4");
__asm__(".extern D_001D86A0, 4");
__asm__(".extern D_001D86A4, 4");
__asm__(".extern D_001D86A8, 4");
__asm__(".extern D_001D86AC, 4");
__asm__(".extern D_001D86B0, 4");
__asm__(".extern D_001D86B4, 4");


extern void func_0011A264(void *, s32, s32);
extern s32 func_0011B2E8();
extern f32 func_0038DE98(f32, f32);
extern f32 func_0038D478(f32);
extern f32 func_0038D490(f32);
extern s32 func_003AB268(void *);
extern s32 func_003AB270();
extern void func_003AB288(void *, f32, f32, f32, f32);
extern void func_003AB2D8(void *, s32);
extern void func_003AB348(void *, s32);
extern void func_003AB3B0(void *, f32, f32, f32, f32);
extern void func_003AB608();
extern void func_003AB7E0(u8 *, u8 *, s32);
extern void func_003ABB30();
extern void func_003ABD40(u8 *, s32, s32);
extern void func_003ABDB0();
extern void func_003ABE38(void *, s32);
extern void func_003ABE40(void *, s32);
extern void *func_003AC270();
extern s32 func_003F2740(s32, s32);

extern void func_003AD7E0(S_3A7E80 *);
extern void func_003AD8A0(void *, s32);
extern void func_003AD8D8(void *, s32);
extern u8 func_003AD8E0(void *, u8);
extern void func_003AD8F0(S_3A7F90 *, s32, f32, f32, f32, f32, f32);
extern void func_003AD928(V_7FC8 *, s32, f32, f32);
extern void func_003AD940(void *, s32);
extern void func_003AD948(u8 *, s32);
extern void func_003AD988(void *, s32);
extern void func_003AD990(void *, f32);

typedef void (*Init_003ADB90)(void *, s32);

/* Initializes one weapon HUD panel from pool `pool`: the ammo, weapon XP and bolt readouts, the
   quick-select wheel with its 8 slices and icons, the weapon swap prompt, and the tweens that
   animate them. The models come from the archive inside `gui`. */
void func_003ADB90(S_003ADB90 *panel, u8 *gui, s32 pool) {
    char widget_name[16];
    s32 j;
    f32 *block;
    f32 x, y, angle;
    s32 color;
    f32 key_color;

    panel->fB40 = 0;
    panel->fB44 = 0;
    func_003AB608(&panel->ammo_back, D_001D8530, pool);
    func_003AB7E0((u8 *)&panel->ammo_back, gui + 0x7090, 0);
    func_003AB288(&panel->ammo_back, 10.0f, 10.0f, 0.0f, 0.0f);
    panel->ammo_back.flag3A = 1;
    func_003AB608(&panel->ammo_outline, D_001D8540, pool);
    func_003AB288(&panel->ammo_outline, 10.0f, 10.0f, 0.0f, 0.0f);
    func_003AB7E0((u8 *)&panel->ammo_outline, gui + 0x7090, 0);
    panel->ammo_outline.flag3A = 1;
    func_003AB608(&panel->weapon_xp, D_001D8550, pool);
    func_003AB288(&panel->weapon_xp, 10.0f, 18.5f, 0.0f, 0.0f);
    func_003AB7E0((u8 *)&panel->weapon_xp, gui + 0x7090, 0);
    panel->weapon_xp.flag3A = 1;

    func_0011A264(panel->bufB4, 0, 0x18);
    func_003ABDB0(&panel->ammo_text, D_001D8558, pool);
    func_003AB3B0(&panel->ammo_text, 0.9f, 0.0f, 0.0f, 0.0f);
    func_003ABE40(&panel->ammo_text, (s32)panel->bufB4);
    func_003AB288(&panel->ammo_text, 64.0f, 15.0f, 0.0f, 0.0f);
    func_003ABE38(&panel->ammo_text, 0);
    func_003ABB30(&panel->ammo_icon, D_001D8568, pool);
    func_003AB3B0(&panel->ammo_icon, 32.0f, 32.0f, 0.0f, 0.0f);
    func_003AB288(&panel->ammo_icon, 20.0f, 15.0f, 0.0f, 0.0f);
    *(s32 *)func_003AB270(&panel->ammo_icon) = 0x60F0F0B0;

    func_003AB608(&panel->bolt_back, D_001D8578, pool);
    func_003AB288(&panel->bolt_back, 498.0f, 10.0f, 0.0f, 0.0f);
    func_003AB7E0((u8 *)&panel->bolt_back, gui + 0x7090, 0);
    func_003AB608(&panel->bolt_outline, D_001D8588, pool);
    func_003AB288(&panel->bolt_outline, 498.0f, 10.0f, 0.0f, 0.0f);
    func_003AB7E0((u8 *)&panel->bolt_outline, gui + 0x7090, 0);

    func_0011A264(panel->buf1B8, 0, 0x18);
    func_003ABDB0(&panel->bolt_text, D_001D8598, pool);
    func_003AB3B0(&panel->bolt_text, 0.9f, 0.0f, 0.0f, 0.0f);
    func_003ABE40(&panel->bolt_text, (s32)panel->buf1B8);
    func_003AB288(&panel->bolt_text, 440.0f, 15.0f, 0.0f, 0.0f);
    func_003ABE38(&panel->bolt_text, 2);
    func_003ABB30(&panel->bolt_icon, D_001D85A8, pool);
    func_003AB3B0(&panel->bolt_icon, 32.0f, 32.0f, 0.0f, 0.0f);
    func_003AB288(&panel->bolt_icon, 457.0f, 15.0f, 0.0f, 0.0f);
    func_003ABD40((u8 *)&panel->bolt_icon, 0x7567, 0);

    if (pool != 0) {
        block = (f32 *)func_003F2740(0x10, (s32)func_003AC270(pool));
        panel->wheel_visibility = block;
        block[1] = 0.0f;
        block[2] = 0.0f;
        block[3] = 0.0f;
        block[0] = 0.0f;
    }

    color = 0x1465B7;
    func_003AB608(&panel->wheel_back, D_001D85B8, pool);
    func_003AB7E0((u8 *)&panel->wheel_back, gui + 0x7090, 0x29);
    func_003AB3B0(&panel->wheel_back, 1.0f, 1.0f, 0.0f, 0.0f);
    func_003AB288(&panel->wheel_back, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)func_003AB270(&panel->wheel_back) = color;
    func_003AB348(&panel->wheel_back, (s32)panel->wheel_visibility);
    panel->wheel_back.flag3A = 1;

    color = 0x2299DE;
    func_003AB608(&panel->wheel_border, D_001D85C8, pool);
    func_003AB7E0((u8 *)&panel->wheel_border, gui + 0x7090, 0x25);
    func_003AB3B0(&panel->wheel_border, 1.0f, 1.0f, 0.0f, 0.0f);
    func_003AB288(&panel->wheel_border, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)func_003AB270(&panel->wheel_border) = color;
    func_003AB348(&panel->wheel_border, (s32)panel->wheel_visibility);
    panel->wheel_border.flag3A = 1;

    color = 0xFFFEED;
    func_003AB608(&panel->wheel_highlight, D_001D85D8, pool);
    func_003AB7E0((u8 *)&panel->wheel_highlight, gui + 0x7090, 0x2A);
    func_003AB288(&panel->wheel_highlight, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)func_003AB270(&panel->wheel_highlight) = color;
    func_003AB2B8(&panel->wheel_highlight, 0);
    panel->wheel_highlight.flag3A = 1;

    color = 0x8000FFFF;
    func_003AB608(&panel->w49C, D_001D85E8, pool);
    func_003AB7E0((u8 *)&panel->w49C, gui + 0x7090, 0x27);
    func_003AB288(&panel->w49C, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)func_003AB270(&panel->w49C) = color;
    func_003AB348(&panel->w49C, (s32)panel->wheel_visibility);
    panel->w49C.flag3A = 1;

    color = 0x80FFFF00;
    func_003AB608(&panel->w4D8, D_001D85F8, pool);
    func_003AB7E0((u8 *)&panel->w4D8, gui + 0x7090, 0x28);
    func_003AB288(&panel->w4D8, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)func_003AB270(&panel->w4D8) = color;
    func_003AB348(&panel->w4D8, (s32)panel->wheel_visibility);
    panel->w4D8.flag3A = 1;

    color = 0x800000FF;
    func_003AB608(&panel->w514, D_001D8608, pool);
    func_003AB7E0((u8 *)&panel->w514, gui + 0x7090, 0x26);
    func_003AB288(&panel->w514, 125.0f, 208.0f, 0.0f, 0.0f);
    *(s32 *)func_003AB270(&panel->w514) = color;
    func_003AB348(&panel->w514, (s32)panel->wheel_visibility);
    panel->w514.flag3A = 1;

    color = 0x800000FF;
    func_003AB608(&panel->w550, D_001D8618, pool);
    func_003AB7E0((u8 *)&panel->w550, gui + 0x7090, 0x8B);
    func_003AB288(&panel->w550, 52.0f, 281.0f, 0.0f, 0.0f);
    *(s32 *)func_003AB270(&panel->w550) = color;
    func_003AB348(&panel->w550, (s32)panel->wheel_visibility);
    panel->w550.flag3A = 1;
    block = (f32 *)func_003AB268(&panel->w550);
    *block = -*block;

    color = 0x800000FF;
    func_003AB608(&panel->w58C, D_001D8630, pool);
    func_003AB7E0((u8 *)&panel->w58C, gui + 0x7090, 0x8A);
    func_003AB288(&panel->w58C, 52.0f, 281.0f, 0.0f, 0.0f);
    *(s32 *)func_003AB270(&panel->w58C) = color;
    func_003AB348(&panel->w58C, (s32)panel->wheel_visibility);
    panel->w58C.flag3A = 1;
    block = (f32 *)func_003AB268(&panel->w58C);
    *block = -*block;

    func_003ABB30(&panel->w5C8, D_001D8640, pool);
    func_003AB3B0(&panel->w5C8, 32.0f, 32.0f, 0.0f, 0.0f);
    func_003AB288(&panel->w5C8, 24.0f, 278.0f, 0.0f, 0.0f);
    func_003ABD40((u8 *)&panel->w5C8, 0xED51, 0);
    func_003AB2B8(&panel->w5C8, 0);
    *(s32 *)func_003AB270(&panel->w5C8) = 0xF0F0B0;

    func_003ABB30(&panel->w5F8, D_001D8650, pool);
    func_003AB3B0(&panel->w5F8, 32.0f, 32.0f, 0.0f, 0.0f);
    func_003AB288(&panel->w5F8, 23.0f, 277.0f, 0.0f, 0.0f);
    func_003ABD40((u8 *)&panel->w5F8, 0xED56, 0);
    func_003AB2B8(&panel->w5F8, 0);
    *(s32 *)func_003AB270(&panel->w5F8) = 0xF0F0B0;

    {
    s32 i;
    for (i = 0; i < 8; i++) {
        color = 0x1465B7;
        func_0011B2E8(widget_name, D_001D8660, i);
        func_003AB608(&panel->slices[i], widget_name, pool);
        func_003AB7E0((u8 *)&panel->slices[i], gui + 0x7090, i + 3);
        func_003AB3B0(&panel->slices[i], 1.0f, 1.0f, 0.0f, 0.0f);
        func_003AB288(&panel->slices[i], 125.0f, 208.0f, 0.0f, 0.0f);
        func_003AB348(&panel->slices[i], (s32)panel->wheel_visibility);
        panel->slices[i].flag3A = 1;
        *(s32 *)func_003AB270(&panel->slices[i]) = color;

        color = 0xF0F0B0;
        func_0011B2E8(widget_name, D_001D8670, i);
        func_003ABB30(&panel->icons[i], widget_name, pool);
        func_003AB2B8(&panel->icons[i], 0);
        angle = func_0038DE98((f32)i * 2.0f * 3.1415927f * 0.125f - 3.1415927f, 1.5707964f);
        x = (f32)(D_001D8690 + D_001D867C + (s32)(D_001D8684 * func_0038D478(angle) * D_001D8688));
        y = (f32)(D_001D8694 + D_001D8680 + (s32)(D_001D8684 * func_0038D490(angle) * D_001D868C));
        func_003AB288(&panel->icons[i], x, y, 0.0f, 0.0f);
        func_003AB3B0(&panel->icons[i], 32.0f, 32.0f, 0.0f, 0.0f);
        *(s32 *)func_003AB270(&panel->icons[i]) = color;
    }
    }

    {
        s32 *q = (s32 *)func_003AB270(&panel->w5C8);
        *q = (*q & 0xFF000000) | 0x1465B7;
    }
    {
        s32 *q = (s32 *)func_003AB270(&panel->w5F8);
        *q = (*q & 0xFF000000) | 0x1465B7;
    }

    for (j = 0; j < 8; j++) {
        angle = func_0038DE98((f32)j * 2.0f * 3.1415927f * 0.125f - 3.1415927f, 1.5707964f);
        x = (f32)(D_001D86AC + D_001D8698 + (s32)(D_001D86A0 * func_0038D478(angle) * D_001D86A4));
        y = (f32)(D_001D86B0 + D_001D869C + (s32)(D_001D86A0 * func_0038D490(angle) * D_001D86A8));
        func_003AB288(&panel->icons[j], x, y, 0.0f, 0.0f);
        func_003AB3B0(&panel->icons[j], 32.0f, 32.0f, 0.0f, 0.0f);
        {
            s32 *q = (s32 *)func_003AB270(&panel->icons[j]);
            *q = (*q & 0xFF000000) | (D_001D86B4 & 0xFFFFFF);
        }
    }

    for (j = 1; j < 8; j++) {
        func_003AB2D8(&panel->slices[j], func_003AB268(&panel->slices[0]));
        func_003AB2D8(&panel->icons[j], func_003AB268(&panel->icons[0]));
    }
    func_003AB2D8(&panel->wheel_back, func_003AB268(&panel->slices[0]));

    ((Init_003ADB90)func_003AD7E0)(&panel->fx7E8, pool);
    func_003AD940(&panel->fx7E8, 3);
    *(u32 *)&key_color = 0x442D00;
    func_003AD8F0((S_3A7F90 *)&panel->fx7E8, 0, 0.0f, key_color, 0.0f, 0.0f, 0.0f);
    *(u32 *)&key_color = 0x331465B7;
    func_003AD8F0((S_3A7F90 *)&panel->fx7E8, 1, 0.3f, key_color, 0.0f, 0.0f, 0.0f);
    *(u32 *)&key_color = 0x331465B7;
    func_003AD8F0((S_3A7F90 *)&panel->fx7E8, 2, 1.0f, key_color, 0.0f, 0.0f, 0.0f);
    func_003AD928((V_7FC8 *)&panel->fx7E8, 1, 0.0f, 2.0f);
    func_003AD8A0(&panel->fx7E8, (s32)func_003AB270(&panel->slices[0]));
    func_003AD988(&panel->fx7E8, 0);
    func_003AD8D8(&panel->fx7E8, (s32)&panel->fB1C);
    func_003AD948((u8 *)&panel->fx7E8, -1);
    func_003AD990(&panel->fx7E8, D_00143950[0] ? 1.0f : 0.8333333f);
    func_003AD8E0(&panel->fx7E8, 0);

    ((Init_003ADB90)func_003AD7E0)(&panel->fx870, pool);
    func_003AD940(&panel->fx870, 3);
    func_003AD8F0((S_3A7F90 *)&panel->fx870, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    func_003AD8F0((S_3A7F90 *)&panel->fx870, 1, 0.3f, 1.0f, 1.0f, 0.0f, 0.0f);
    func_003AD8F0((S_3A7F90 *)&panel->fx870, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    func_003AD8A0(&panel->fx870, func_003AB268(&panel->slices[0]));
    func_003AD988(&panel->fx870, 0);
    func_003AD8D8(&panel->fx870, (s32)&panel->fB18);
    func_003AD948((u8 *)&panel->fx870, -1);
    func_003AD990(&panel->fx870, D_00143950[0] ? 1.0f : 0.8333333f);
    func_003AD8E0(&panel->fx870, 0);

    ((Init_003ADB90)func_003AD7E0)(&panel->fxA08, pool);
    func_003AD940(&panel->fxA08, 3);
    *(u32 *)&key_color = 0xF0F0B0;
    func_003AD8F0((S_3A7F90 *)&panel->fxA08, 0, 0.0f, key_color, 0.0f, 0.0f, 0.0f);
    *(u32 *)&key_color = 0xF0F0B0;
    func_003AD8F0((S_3A7F90 *)&panel->fxA08, 1, 0.5f, key_color, 0.0f, 0.0f, 0.0f);
    func_003AD928((V_7FC8 *)&panel->fxA08, 0, 0.0f, 0.0f);
    *(u32 *)&key_color = 0x80FFFFFF;
    func_003AD8F0((S_3A7F90 *)&panel->fxA08, 2, 1.0f, key_color, 0.0f, 0.0f, 0.0f);
    func_003AD928((V_7FC8 *)&panel->fxA08, 1, 0.0f, 0.0f);
    func_003AD8A0(&panel->fxA08, (s32)func_003AB270(&panel->icons[0]));
    func_003AD988(&panel->fxA08, 0);
    func_003AD8D8(&panel->fxA08, (s32)&panel->fB1C);
    func_003AD948((u8 *)&panel->fxA08, -1);
    func_003AD990(&panel->fxA08, D_00143950[0] ? 1.0f : 0.8333333f);
    func_003AD8E0(&panel->fxA08, 0);

    ((Init_003ADB90)func_003AD7E0)(&panel->fx8F8, pool);
    func_003AD940(&panel->fx8F8, 3);
    *(u32 *)&key_color = 0xF0C070;
    func_003AD8F0((S_3A7F90 *)&panel->fx8F8, 0, 0.0f, key_color, 0.0f, 0.0f, 0.0f);
    *(u32 *)&key_color = 0x332299DE;
    func_003AD8F0((S_3A7F90 *)&panel->fx8F8, 1, 0.3f, key_color, 0.0f, 0.0f, 0.0f);
    *(u32 *)&key_color = 0x332299DE;
    func_003AD8F0((S_3A7F90 *)&panel->fx8F8, 2, 1.0f, key_color, 0.0f, 0.0f, 0.0f);
    func_003AD928((V_7FC8 *)&panel->fx8F8, 1, 0.0f, 3.0f);
    func_003AD8A0(&panel->fx8F8, (s32)func_003AB270(&panel->wheel_border));
    func_003AD988(&panel->fx8F8, 0);
    func_003AD8D8(&panel->fx8F8, (s32)&panel->fB1C);
    func_003AD948((u8 *)&panel->fx8F8, -1);
    func_003AD990(&panel->fx8F8, D_00143950[0] ? 1.0f : 0.8333333f);
    func_003AD8E0(&panel->fx8F8, 0);

    ((Init_003ADB90)func_003AD7E0)(&panel->fx980, pool);
    func_003AD940(&panel->fx980, 3);
    func_003AD8F0((S_3A7F90 *)&panel->fx980, 0, 0.0f, 1.2f, 1.2f, 0.0f, 0.0f);
    func_003AD8F0((S_3A7F90 *)&panel->fx980, 1, 0.3f, 1.0f, 1.0f, 0.0f, 0.0f);
    func_003AD8F0((S_3A7F90 *)&panel->fx980, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    func_003AD8A0(&panel->fx980, func_003AB268(&panel->wheel_border));
    func_003AD988(&panel->fx980, 0);
    func_003AD8D8(&panel->fx980, (s32)&panel->fB18);
    func_003AD948((u8 *)&panel->fx980, -1);
    func_003AD990(&panel->fx980, D_00143950[0] ? 1.0f : 0.8333333f);
    func_003AD8E0(&panel->fx980, 0);

    ((Init_003ADB90)func_003AD7E0)(&panel->fxA90, pool);
    func_003AD940(&panel->fxA90, 3);
    func_003AD8F0((S_3A7F90 *)&panel->fxA90, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    func_003AD8F0((S_3A7F90 *)&panel->fxA90, 1, 0.01f, 1.0f, 1.0f, 0.0f, 0.0f);
    func_003AD8F0((S_3A7F90 *)&panel->fxA90, 2, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    func_003AD8A0(&panel->fxA90, (s32)panel->wheel_visibility);
    func_003AD988(&panel->fxA90, 0);
    func_003AD8D8(&panel->fxA90, (s32)&panel->fB18);
    func_003AD948((u8 *)&panel->fxA90, -1);
    func_003AD990(&panel->fxA90, D_00143950[0] ? 1.0f : 0.8333333f);
    func_003AD8E0(&panel->fxA90, 0);

    panel->fB28 = 0;
    panel->fB2C = -1;
    panel->fB30 = 0;
    panel->fB34 = -1;
    panel->fB38 = 0;
    panel->fB3C = -1;
}
/* localdecomp:end func_003ADB90 */
