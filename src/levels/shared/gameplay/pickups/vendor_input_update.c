#include "common.h"

typedef struct {
    s32 id;
    u8 pad4[12];
    u8 b16;
    u8 b17;
    u8 pad18[2];
} Slot_004B6C98;
typedef struct {
    u8 pad0[128];
    s32 cur;
    u8 pad84[188];
    Slot_004B6C98 slots[79];
    u8 pad76C[16];
    s32 unk77C;
} S_00244740;
typedef struct {
    u8 pad0[124];
    s32 value;
    u8 pad80[112];
} S_002C5640;
typedef struct {
    u8 pad0[124];
    s32 value;
    u8 pad80[112];
} Info_004B6C98;
typedef struct {
    u8 active;
    u8 pad[0xEF];
} Ent4B6DF8;
typedef struct {
    s32 id;
    s32 val;
    s32 idx;
    s32 pad;
} Item_004B7420;
typedef struct {
    u8 pad0[320];
    Item_004B7420 items[96];
    s32 count;
} List_004B7420;
typedef struct {
    s32 v[5];
} Tbl_004B7420;
typedef struct { u8 p0[72]; s32 f72; } A_4BBAF0;
typedef struct {
    s32 type;
    u8 b4;
    u8 p5[11];
    u8 b16;
    u8 p17[2];
    u8 b19;
} E_4BBAF0;
typedef struct {
    u8 p0[320];
    E_4BBAF0 e[76];
    u8 p1[1856 - 320 - 76 * 20];
    s32 count;
    u8 p2[44];
    s32 f1904;
    u8 p3[4];
    s32 f1912;
} B_4BBAF0;
typedef struct {
    char pad[1916];
    s32 v;
} Unk244740;
typedef struct {
    s32 id;
    s32 f4;
    s32 kind;
    s32 color;
    u8 pad[32];
} Ent4BD808;

/* declared by functions of L01_004BA278.c, which this file was cut from */
extern S_00244740 D_L01_002446C0[];
extern void func_0011B2E8(s32, u8 *, s32);

/* localdecomp:start func_L01_004BDF08 */
extern s32 D_L01_00244710[];
extern void func_L01_004BD618(void);
extern void func_L01_004BDBA0(void);

/* Runs the button handling for the vendor's current mode. */
void func_L01_004BDF08(void) {
    s32 mode = D_L01_00244710[0];
    switch (mode) {
    case 0:
    case 2:
        func_L01_004BD618();
        break;
    case 3:
        func_L01_004BD618();
        break;
    case 5:
        func_L01_004BDBA0();
        break;
    }
}
/* localdecomp:end func_L01_004BDF08 */

/* localdecomp:start func_L01_004BDF78 */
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
extern UI_004BDF78 D_L01_002446C0_004BDF78;
extern Pad_004BDF78 *D_001D52FC;
__asm__(".extern D_001D52FC, 16");
extern Pad_004BDF78 *D_001D52FC_sda;
__asm__(".extern D_001D52FC_sda, 4");
extern f32 D_L01_001DAC50;
extern f32 D_L01_001DAD5C;
extern s32 D_L01_001DABA0;
extern s32 D_L01_001DABA8;
extern s32 D_L01_001DABD8;
extern s32 D_L01_001D7BE0;
extern s32 D_L01_001E0F88;
extern s32 D_L01_001E0F8C;
extern s32 D_L01_001E0F90;
__asm__(".extern D_L01_001DAC50, 4");
__asm__(".extern D_L01_001DAD5C, 4");
__asm__(".extern D_L01_001DABA0, 4");
__asm__(".extern D_L01_001DABA8, 4");
__asm__(".extern D_L01_001DABD8, 4");
__asm__(".extern D_L01_001D7BE0, 4");
__asm__(".extern D_L01_001E0F90, 4");
extern s32 D_L01_001E0F7C;
__asm__(".extern D_L01_001E0F7C, 16");
extern u8 D_00143950[];
typedef struct { s32 id; u8 pad4[16]; } Item_004BDF78;
typedef struct { u8 pad0[0x4590]; Item_004BDF78 items[64]; } Toc_004BDF78;
extern Toc_004BDF78 D_00160C40_004BDF78;
extern s16 D_0016C6A4[];

/* Scales a raw analog stick value down by 100. */
static __inline__ f32 stick_004BDF78(f32 raw) {
    return raw / 100.0f;
}

/* Per-frame update of the vendor menu: runs the opening, active and closing states, counts how
   long Left and Right are held, fades and turns the preview models (the analog stick turns the
   ship), and runs input, purchase and line updates. */
void func_L01_004BDF78(void) {
    extern void func_L01_004C1460(s32);
    extern void func_L01_004C3840(s32);
    extern void func_L01_004C42D0(s32);
    extern void func_L01_004C4D90(s32);
    extern void func_L01_004C26A8(void);
    extern void func_003A2750(s32);
    extern void func_0039AA38(s32);
    extern void func_L01_0042D110(s32);
    extern void func_003E5520(void);
    extern void func_003CD058(void);
    extern void func_L01_004AB0E0(void);
    extern void func_L01_004E20E8(void);
    extern void func_003CD350(void);
    extern void func_003A0F98(s32, s32);
    extern void func_00396568(s32);
    extern void func_L01_003EB350(s32, void *);
    extern void func_L01_003EB3C0(s32, void *);
    extern void func_003D0B20(void);
    extern void func_003E55B8(void);
    extern void func_0038D000(void *, void *, void *);
    extern f32 func_L01_0040DF68(f32);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_003C7C38(void *);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_L01_004BF980(void);
    extern void func_L01_004BDF08(void);
    extern void func_L01_004BD4A8(void);
    extern void func_L01_004C1EA0(void);
    extern void func_003AF498(void);
    extern void func_L01_00478898(void);
    extern void func_L01_004788D0(s32);
    extern void func_003A4288(void);
    extern double fabs(double);
    V4_004BDF78 scaled_pos;
    Obj_004BDF78 *preview_moby;
    s32 i;
    s32 gadget_class;
    s32 choice;
    s32 w;
    f32 stick_tilt;
    f32 stick_turn;
    f32 scale;

    if (D_L01_001DAC50 < 1.0f) D_L01_001DAC50 = 1.0f;
    switch (D_L01_002446C0_004BDF78.type) {
    case 0:
        D_L01_001DAC50 += 0.1f;
        if (1.0f <= D_L01_001DAC50) {
            D_L01_002446C0_004BDF78.type = 1;
            D_L01_001DAC50 = 1.0f;
            D_L01_002446C0_004BDF78.timer = 0;
        }
        break;
    case 2:
        if (D_L01_002446C0_004BDF78.mode == 0) func_L01_004C1460(1);
        else if (D_L01_002446C0_004BDF78.mode == 3) func_L01_004C3840(1);
        else if (D_L01_002446C0_004BDF78.mode == 2) func_L01_004C42D0(1);
        else if (D_L01_002446C0_004BDF78.mode == 5) func_L01_004C4D90(1);
        D_L01_001DAC50 += 0.1f;
        D_L01_001E0F7C++;
        if (D_L01_001E0F7C >= 12) {
            func_L01_004C26A8();
            D_L01_001DAC50 = 1.0f;
            if (D_L01_002446C0_004BDF78.pending != 0) {
                choice = D_L01_002446C0_004BDF78.choice;
                D_L01_002446C0_004BDF78.pending = 0;
                if (choice >= 0) {
                    gadget_class = D_00160C40_004BDF78.items[choice].id;
                    func_003A2750(1);
                    func_0039AA38(gadget_class);
                    func_003A2750(1);
                    func_L01_0042D110(gadget_class);
                } else {
                    D_0016C6A4[0] = -1;
                }
            }
            D_L01_002446C0_004BDF78.timer = 0;
            w = D_L01_002446C0_004BDF78.f60;
            if (w == 0) {
                func_003E5520();
                func_003CD058();
                func_L01_004AB0E0();
                func_L01_004E20E8();
                func_003CD350();
            }
            if (D_L01_001DABD8 > 0) func_003A0F98(D_L01_001DABD8, 0);
            else func_003A0F98(0, 0);
            func_00396568(1);
            w = D_L01_002446C0_004BDF78.f60;
            if (w == 0) {
                func_L01_003EB350(0, D_L01_002446C0_004BDF78.xD0);
                func_L01_003EB3C0(0, D_L01_002446C0_004BDF78.xE0);
            }
            func_003D0B20();
            func_003E55B8();
            if (D_L01_002446C0_004BDF78.mode == 5) D_L01_001D7BE0 = D_L01_001DABA8;
        }
        break;
    case 1:
        if (D_001D52FC->held & 0x8000) D_L01_001E0F88++;
        else D_L01_001E0F88 = 0;
        if (D_001D52FC->held & 0x2000) D_L01_001E0F8C++;
        else D_L01_001E0F8C = 0;
        if (D_L01_002446C0_004BDF78.fade == 0) {
            D_L01_002446C0_004BDF78.alpha += 3;
            if (D_L01_002446C0_004BDF78.alpha >= 0x80) {
                D_L01_002446C0_004BDF78.alpha = 0x80;
                D_L01_002446C0_004BDF78.fade = 2;
            }
        } else if (D_L01_002446C0_004BDF78.fade == 1) {
            D_L01_002446C0_004BDF78.spin *= 0.9f;
            D_L01_002446C0_004BDF78.alpha -= 16;
            if (D_L01_002446C0_004BDF78.alpha <= 0) {
                D_L01_001DABA0--;
                if (D_L01_001DABA0 <= 0) {
                    D_L01_002446C0_004BDF78.fade = 3;
                    D_L01_001DABA0 = 4;
                }
                D_L01_002446C0_004BDF78.alpha = 0;
                D_L01_002446C0_004BDF78.spin = 0.0f;
            }
        }
        if (D_L01_002446C0_004BDF78.shown && D_L01_002446C0_004BDF78.mode != 0) {
            for (i = 0; i < D_L01_002446C0_004BDF78.nobjs; i++) {
                preview_moby = &D_L01_002446C0_004BDF78.objs[i];
                func_0038D000(&preview_moby->pos, D_L01_002446C0_004BDF78.matrix, D_L01_002446C0_004BDF78.anchor + 0xC0);
                __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %1" : : "m"(preview_moby->pos), "m"(*(V4_004BDF78 *)(D_L01_002446C0_004BDF78.anchor + 0x10)) : "vf1", "vf2");
                __asm__("vadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(preview_moby->pos) : : "vf1");
                scale = *(f32 *)(preview_moby->info + 0x24) * D_L01_002446C0_004BDF78.spin;
                if (D_00143950[0xAD]) scale = scale * D_L01_001DAD5C;
                preview_moby->scale = scale;
                if (preview_moby->kind == 0x10E3) preview_moby->alpha = D_L01_002446C0_004BDF78.alpha / 2;
                else preview_moby->alpha = D_L01_002446C0_004BDF78.alpha;
                if (D_L01_002446C0_004BDF78.mode != 2) {
                    preview_moby->rz = func_0038DAB8(preview_moby->rz, func_L01_0040DF68(0.01f));
                } else {
                    stick_turn = stick_004BDF78(D_001D52FC_sda->stickx);
                    stick_tilt = stick_004BDF78(D_001D52FC_sda->sticky);
                    if (D_L01_002446C0_004BDF78.idle <= 0 || D_L01_002446C0_004BDF78.active != 0) {
                        D_L01_002446C0_004BDF78.rotx = func_0038DAB8(D_L01_002446C0_004BDF78.rotx,
                            (D_L01_002446C0_004BDF78.goalx - D_L01_002446C0_004BDF78.rotx) / 150.0f);
                        D_L01_002446C0_004BDF78.roty = func_0038DAB8(D_L01_002446C0_004BDF78.roty,
                            (D_L01_002446C0_004BDF78.goaly - D_L01_002446C0_004BDF78.roty) / 150.0f);
                        D_L01_002446C0_004BDF78.rotz = func_0038DAB8(D_L01_002446C0_004BDF78.rotz,
                            (D_L01_002446C0_004BDF78.goalz - D_L01_002446C0_004BDF78.rotz) / 150.0f);
                    } else {
                        D_L01_002446C0_004BDF78.rotz = func_0038DAB8(D_L01_002446C0_004BDF78.rotz, stick_turn);
                        D_L01_002446C0_004BDF78.roty = func_0038DAB8(D_L01_002446C0_004BDF78.roty, stick_tilt);
                    }
                    preview_moby->rx = D_L01_002446C0_004BDF78.rotx;
                    preview_moby->ry = D_L01_002446C0_004BDF78.roty;
                    preview_moby->rz = D_L01_002446C0_004BDF78.rotz;
                    if (fabs(stick_turn) > 0.0001f || fabs(stick_tilt) > 0.0001f) D_L01_002446C0_004BDF78.idle = 180;
                }
                func_003C7C38(preview_moby);
                if (D_L01_002446C0_004BDF78.mode != 2 && D_L01_002446C0_004BDF78.mode != 5
                    && D_L01_002446C0_004BDF78.mode != 3) {
                    func_0038CE20(&scaled_pos, preview_moby, 0.0009765625f);
                    preview_moby->pos.x = preview_moby->pos.x + (preview_moby->pos.x - scaled_pos.x);
                    preview_moby->pos.y = preview_moby->pos.y + (preview_moby->pos.y - scaled_pos.y);
                    func_003C7C38(preview_moby);
                }
            }
            if (D_L01_002446C0_004BDF78.idle > 0) D_L01_002446C0_004BDF78.idle--;
        }
        if (!D_L01_002446C0_004BDF78.locked && D_L01_002446C0_004BDF78.fade == 3
            && D_L01_002446C0_004BDF78.active == 0 && D_L01_002446C0_004BDF78.scroll == 0) {
            func_L01_004BF980();
        }
        D_L01_002446C0_004BDF78.timer++;
        func_L01_004BDF08();
        func_L01_004BD4A8();
        func_L01_004C1EA0();
        D_L01_001E0F90 = D_001D52FC->pressed;
        func_00396568(1);
        func_003AF498();
        func_L01_00478898();
        func_L01_004788D0(0);
        break;
    }
    func_003A4288();
}
/* localdecomp:end func_L01_004BDF78 */

/* localdecomp:start func_L01_004BE6B8 */
typedef struct {
    u8 u;
    u8 v;
    s8 yoff;
    s8 width;
} Glyph_004BE6B8;
typedef struct {
    u8 pad0[0x50];
    s32 mode;
} Menu_004BE6B8;
extern S_00244740 D_L01_002446C0[];
extern Glyph_004BE6B8 D_L01_002EF780[];
extern long func_00389598(s32);
extern s32 func_L01_00406210(f32, f32, f32, f32, s32, s32, s32, s32, u32 *, long);

/* Draws text with the vendor's glyph table, fading each glyph by its distance from the screen
   center line. Characters below 32 are wider button icons drawn in gray; n limits the number of
   characters (-1 for no limit). */
void func_L01_004BE6B8(unsigned long rgb, u8 *text, s32 max_chars, f32 x, f32 y, f32 scale) {
    u32 colors[4];
    u32 gray[4];
    long tex;
    f32 glyph_size;
    s32 i;
    s32 alpha_left;
    s32 alpha_right;
    u32 color_left;
    u32 color_right;
    s32 is_icon;
    f32 y_offset;
    Glyph_004BE6B8 *glyphs;

    tex = func_00389598(2);
    glyphs = D_L01_002EF780;
    glyph_size = scale * 16.0f;
    rgb &= 0xFFFFFF;
    for (i = 0; i != max_chars && text[i] != 0; i++) {
        if (glyphs[text[i]].width != 0) {
            y_offset = glyphs[text[i]].yoff * scale;
            if (((Menu_004BE6B8 *)D_L01_002446C0)->mode == 2) {
                alpha_left = 128 - (s32)__builtin_fabs(215.0f - x);
                alpha_right = 128 - (s32)__builtin_fabs(215.0f - (x + glyph_size));
            } else {
                alpha_left = 128 - (s32)(__builtin_fabs(256.0f - x) * 0.75);
                alpha_right = 128 - (s32)(__builtin_fabs(256.0f - (x + glyph_size)) * 0.75);
            }
            is_icon = text[i] < 32;
            if (alpha_left < 0) {
                alpha_left = 0;
            }
            if (alpha_right < 0) {
                alpha_right = 0;
            }
            alpha_left <<= 24;
            color_left = alpha_left | (s32)rgb;
            alpha_right <<= 24;
            color_right = alpha_right | (s32)rgb;
            colors[0] = color_left;
            colors[1] = color_right;
            colors[2] = color_left;
            colors[3] = color_right;
            if (is_icon) {
                s32 g;
                u32 c;
                c = (u8)color_left + (u8)(color_left >> 8) + (u8)(color_left >> 16);
                g = (s32)c / 3;
                c = g + ((color_left & 0xFF000000) + (g << 16) + (g << 8));
                gray[0] = c;
                gray[1] = c;
                gray[2] = c;
                gray[3] = c;
                func_L01_00406210(x, y + y_offset, scale * 24.0f, scale * 16.0f, glyphs[text[i]].u, glyphs[text[i]].v, 24, 16, gray, tex);
            } else if (text[i] > 32) {
                func_L01_00406210(x, y + y_offset, glyph_size, glyph_size, glyphs[text[i]].u, glyphs[text[i]].v, 16, 16, colors, tex);
            }
            x += glyphs[text[i]].width * scale;
        }
    }
}
/* localdecomp:end func_L01_004BE6B8 */
