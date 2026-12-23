#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
typedef struct { u8 pad[0x58]; s32 w; s32 h; union { s32 flags; u8 c; } u; } S_38EDE8;
extern s32 D_001D5CAC;
extern u8 D_001425C0[];
extern s32 func_00393620(S_38EDE8 *p, s32 *x, s32 *y);

typedef struct {
    u8 pad0[0x64];
    s32 f64;
    u8 pad68[4];
    s32 f6C;
    u8 st[4];
    s32 f74;
    s32 f78;
    s32 f7C;
} O_38F3F8;
typedef struct {
    u8 pad0[0x148];
    f32 f148;
    f32 f14C;
    u8 pad150[0x1C0 - 0x150];
    s32 f1C0;
    s32 f1C4;
    u8 pad1C8[4];
    s32 f1CC;
    u8 pad1D0[8];
    s32 f1D8;
} PAD_38F3F8;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
} E_38F3F8;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x84 - 0x14];
    u16 f84;
    u8 pad86[4];
    u16 f8A;
    u8 pad8C[0xF0 - 0x8C];
} T_38F3F8;
typedef struct { u8 pad[0xB6]; u8 b; } B6_38F3F8;
typedef struct { u8 pad0[0x1228]; s32 f1228; u8 pad122C[0x25F8 - 0x122C]; s32 f25F8; } W_38F3F8;
typedef struct { u8 pad0[0xF0]; u16 fF0; u8 padF2[2]; u32 fF4; s32 fF8; } X_38F3F8;
extern s32 D_0031D050[];
extern u8 D_00143950_b[];
extern s32 D_001D5C98;
extern s32 D_001D5D5C;
extern u8 D_001D5D58;
extern f32 D_001D5D54;
extern s32 D_001D5CAC;
extern PAD_38F3F8 *D_001D52FC;
extern u8 D_1A745E[];
extern s32 D_001D9EE8_0038F3F8;
extern s32 D_001D9EF0_0038F3F8;
extern volatile s32 D_001D5D00;
extern volatile s32 D_001D5D04;
extern volatile s32 D_001D5D08;
extern volatile s32 D_001D5D0C;
extern u8 D_1425C0[];
extern T_38F3F8 D_001DAA40_0038F3F8[];
extern s16 D_001CCFD4[];
extern u8 D_1A4BE0[];
extern u8 D_1A7C10[];
extern s32 D_1427F0[];
extern u32 D_001D4C38;
extern s32 D_001D9F2C;
extern s32 D_001D9F30;
extern s32 D_001D9F28;
extern s32 D_001D9BC8_0038F3F8;
extern s32 func_003E3DF0(void);
extern void func_003E3E08(void);
extern void func_003E3DC0(void);
extern void func_003AEB48(void *, s32);
extern s32 func_003A3BB8(s32, s32);
extern s32 func_003A5348(s32, s32, s32);
extern s32 func_0038CB00(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038DB48(f32);
extern void func_003A2558(void);
extern s32 func_0039AC08(s32);
extern void func_0039AA38(s32);
extern s32 func_00381CA8(s32);
extern s32 func_00381D70(s32);
extern s32 func_003934B8(s32);
#define ROW_38F3F8 ((E_38F3F8 *)((s32 *)D_001D9EF0_0038F3F8)[D_001D5CAC])
/* localdecomp:start func_00394620 */
typedef struct {
    u8 pad0[0x50];
    s32 x;
    s32 y;
    s32 f58;
    u8 pad5C[0x70 - 0x5C];
    u8 st[2];
    u8 pad72[2];
    s32 sel;
} P_00394620;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 id;
} E_00394620;
typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0x44 - 2];
    s16 msg;
    u8 pad46[0x68 - 0x46];
    s32 f68;
    u8 pad6C[0x84 - 0x6C];
    u16 f84;
    u8 pad86[0xF0 - 0x86];
} __attribute__((aligned(16))) T_00394620;
extern s32 D_001D9EE8[];
extern s32 D_001D9EE8_00394620;
extern E_00394620 **D_001D9EF0_00394620;
extern s32 D_001D5CAC;
extern s32 D_001D5C78;
extern s32 D_001D55E8;
extern s32 D_0031D050[];
extern u8 D_001425C0[];
extern s32 D_001427F0[];
extern s32 D_00142DE0[];
extern T_00394620 D_001DAA40_00394620[];
extern char D_001D5D60[];
extern s32 D_001D5D68;
extern s32 D_001D5D6C;
extern s32 D_001D5D70;
extern s32 D_001D5D74;
extern s32 D_001D5D78;
extern f32 D_001D5D7C;
extern s32 D_001D5D80;
__asm__(".extern D_001D5CAC, 4");
__asm__(".extern D_001D5C78, 4");
__asm__(".extern D_001D55E8, 4");
__asm__(".extern D_001D5D68, 4");
__asm__(".extern D_001D5D78, 4");
__asm__(".extern D_001D5D7C, 4");
__asm__(".extern D_001D5D80, 4");
extern void func_003AEC40(u8 *, s32, f32);
extern s32 func_00397CA8(void);
extern s32 func_11B2E8(void *, char *, s32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_00390DB8_00394620(s32, s32, unsigned long, void *, s32);
extern s32 func_00381D80_00394620(s32, s32);
extern void func_0038AF30(s32, s32, s32, s32, unsigned long);
extern s32 func_00381FF0(s32);
extern s32 func_11B868(u8 *);
extern void func_0038E150(s32);
extern void func_00391308_00394620(u8 *, s32, s32, f32);
extern void func_00390CC8(void);
extern void func_00390CA8(void);
extern void func_00391240_00394620(s32, s32, unsigned long, u8 *, s32, s32, f32);

/* Draws the quick-select ring's details for the selected weapon: ammo, XP bar, name (split over
   two lines at a hyphen or space) and level text, and drives the ring's highlight and alpha.
   Returns the widget's width. */
s32 func_00394620(P_00394620 *ring) {
    s32 color;
    char buf[0x50];
    u8 *fade;
    T_00394620 weapon_row;
    s32 x;
    s32 y;
    f32 open_fraction;
    f32 name_fraction;
    f32 text_fade;
    s32 ring_alpha;
    s32 i;
    s32 sel;
    s32 id;
    s32 saved_font;
    s32 n;
    s32 xp_needed;
    s32 has_level;
    f32 xp_needed_f;
    f32 xp;
    f32 xp_fraction;
    s32 level_start_xp;
    u32 shadow_color;
    u8 *name;
    u8 *second_line;
    s32 j;
    s32 name_length;
    s32 split_at;
    s32 name_y;
    s32 level_text;

    fade = ring->st;
    open_fraction = fade[0] * 0.125f;
    if (open_fraction > 1.0f) {
        open_fraction = 1.0f;
    } else if (open_fraction < 0.0f) {
        open_fraction = 0.0f;
    }
    name_fraction = fade[1] * 0.125f;
    if (name_fraction > 1.0f) {
        name_fraction = 1.0f;
    } else if (name_fraction < 0.0f) {
        name_fraction = 0.0f;
    }
    x = ring->x;
    y = ring->y;
    ring_alpha = open_fraction * 128.0f;
    func_00393620((S_38EDE8 *)ring, &x, &y);
    for (i = 0; i < D_001D9EE8_00394620; i++) {
        if (ring->sel == i && D_001D9EF0_00394620[D_001D5CAC][i].f0 != 0 && D_001D5C78 != 0) {
            f32 f = i;
            if (f > 7.0f) {
                f -= 8.0f;
            }
            {
                u8 *h = (u8 *)(D_001D5C78 + 0x1FCA8);
                func_003AEC40(h + 0x18A0, 1, f);
            }
        }
        if (D_001D9EF0_00394620[D_001D5CAC][i].f0 != 0 && D_001D5C78 != 0) {
            *(s32 *)(D_001D5C78 + 0x24DD4) = func_00397CA8() ? (s32)(ring_alpha * 0.5f) : 0;
        }
    }
    sel = ring->sel;
    if (sel >= 0 && D_001D9EF0_00394620[D_001D5CAC][sel].f0 != 0 && D_0031D050[0] == 0) {
        id = D_001D9EF0_00394620[0][sel].id;
        text_fade = open_fraction * name_fraction;
        if (D_001DAA40_00394620[D_001425C0[id]].b0 != 0) {
            if (D_001DAA40_00394620[D_001425C0[id]].f84 != 0) {
                n = D_001427F0[id];
                func_11B2E8(buf, D_001D5D60, n);
                {
                    s32 c;
                    u32 al;
                    if (n != 0) {
                        c = func_0038DBD8(0x8066CCFF, 0x8066CCFF, text_fade);
                    } else {
                        c = func_0038DBD8(0x004040FF, 0x804040FF, text_fade);
                    }
                    al = c & 0xFF000000;
                    if (al > 0x80000000) {
                        al = 0x80000000;
                    }
                    func_00390DB8_00394620(x + 0x6B, y + 0x79, al, buf, -1);
                    func_00390DB8_00394620(x + 0x69, y + 0x77, c, buf, -1);
                }
            }
            n = D_001DAA40_00394620[D_001425C0[id]].b1;
            xp_needed = D_001DAA40_00394620[D_001425C0[id]].f68;
            has_level = n != 0;
            if (xp_needed != 0 || has_level) {
                xp_needed_f = xp_needed;
                xp = D_00142DE0[id] >> 5;
                xp_fraction = 0.0f;
                if (xp_needed > 0) {
                    if (xp_needed_f != 0.0f) {
                        level_start_xp = 0;
                        if (n != 0) {
                            func_00381D80_00394620(id, n - 1);
                            level_start_xp = D_001DAA40_00394620[D_001425C0[id]].f68;
                            func_00381D80_00394620(id, n);
                        }
                        xp_fraction = (xp - level_start_xp) / (xp_needed_f - level_start_xp);
                    }
                } else {
                    xp_fraction = 1.0f;
                }
                {
                    s32 bar_top = D_001D5D6C + 0x86;
                    s32 bar_bottom = D_001D5D74 + 0x86;
                    s32 bar_left = D_001D5D68 + 0x69;
                    s32 bar_right = D_001D5D70 + 0x69;
                    func_0038AF30(y + bar_top, y + bar_bottom, x + bar_left, x + bar_right + (s32)(xp_fraction * 92.0f), 0x706EC8FF);
                }
            }
        }
        split_at = 0;
        color = func_0038DBD8(0x8066CCFF, 0x8066CCFF, text_fade);
        weapon_row = D_001DAA40_00394620[D_001425C0[D_001D9EF0_00394620[D_001D5CAC][sel].id]];
        name = (u8 *)func_00381FF0(weapon_row.msg);
        name_length = func_11B868(name);
        if (name != 0 && name_length != 0) {
            second_line = name;
            for (j = 0; j < name_length; j++) {
                second_line++;
                if (*second_line == '-') {
                    second_line++;
                    split_at = j + 2;
                    break;
                }
            }
            if (split_at == 0) {
                second_line = name;
                for (j = 0; j < name_length; j++) {
                    second_line++;
                    if (*second_line == ' ') {
                        second_line++;
                        split_at = j + 1;
                        break;
                    }
                }
            }
            shadow_color = color & 0xFF000000;
            if (shadow_color > 0x80000000) {
                shadow_color = 0x80000000;
            }
            name_y = y + 0x50;
            if (split_at != 0) {
                name_y = y + 0x40;
            }
            saved_font = D_001D55E8;
            func_0038E150(1);
            level_text = -1;
            if (weapon_row.b0 != 0) {
                switch (weapon_row.b1) {
                case 0: level_text = 0x18B8; break;
                case 1: level_text = 0x18B9; break;
                case 2: level_text = 0x18BA; break;
                case 3: level_text = 0x18BB; break;
                case 4: level_text = 0x18BC; break;
                case 5: level_text = 0x18BD; break;
                case 6: level_text = 0x18BE; break;
                case 7: level_text = 0x18BF; break;
                }
            }
            if (level_text != -1) {
                func_0038E150(0);
                func_00390DB8_00394620(x + 0x6B, D_001D5D80 + name_y - 0xE, shadow_color, (void *)func_00381FF0(level_text), -1);
                {
                    s32 o = D_001D5D80 - 0x10;
                    func_00390DB8_00394620(x + 0x69, name_y + o, color, (void *)func_00381FF0(level_text), -1);
                }
                func_0038E150(1);
            }
            if (split_at != 0) {
                func_00391308_00394620(name, split_at, 0x50, 0.8f);
                func_00390CC8();
                func_00391240_00394620(x + 0x6B, name_y + D_001D5D80 + 2, shadow_color, name, split_at, D_001D5D78, D_001D5D7C);
                func_00390CA8();
                func_00391240_00394620(x + 0x69, name_y + D_001D5D80, color, name, split_at, D_001D5D78, D_001D5D7C);
                name_y += 0x10;
                func_00391308_00394620(second_line, -1, 0x50, 0.8f);
                func_00390CC8();
                func_00391240_00394620(x + 0x6B, name_y + D_001D5D80 + 2, shadow_color, second_line, -1, D_001D5D78, D_001D5D7C);
                func_00390CA8();
                func_00391240_00394620(x + 0x69, name_y + D_001D5D80, color, second_line, -1, D_001D5D78, D_001D5D7C);
            } else {
                func_00390CC8();
                func_00391240_00394620(x + 0x6B, name_y + D_001D5D80 + 2, shadow_color, name, -1, D_001D5D78, D_001D5D7C);
                func_00390CA8();
                func_00391240_00394620(x + 0x69, name_y + D_001D5D80, color, name, -1, D_001D5D78, D_001D5D7C);
            }
            func_0038E150(saved_font);
        }
    }
    return ring->f58;
}
/* localdecomp:end func_00394620 */
