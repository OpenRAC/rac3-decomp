#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003E3E08(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003E1418 */
typedef struct {
    s16 f0;
    u16 f2;
    s16 f4, f6, f8, fA, fC, fE;
    s16 f10;
    u16 f12;
    s16 f14, f16, f18, f1A;
} T_3DBEC8;
typedef struct {
    u8 pad0[0x40];
    s32 f40;
    s32 f44;
    u8 pad48[0x58 - 0x48];
    s32 f58;
    s32 f5C;
    s32 f60;
    u8 pad64[0x7C - 0x64];
    s16 f7C, f7E;
    s32 f80;
    u8 pad84[0x98 - 0x84];
} S_3DBEC8;

__asm__(".extern D_001D949C, 4");
__asm__(".extern D_001D94A0, 4");
__asm__(".extern D_001D94A4, 4");
__asm__(".extern D_001D94A8, 1");
__asm__(".extern D_001D94BC, 4");
__asm__(".extern D_001D94C0, 4");

extern S_3DBEC8 D_00306D00_003E1418;
extern T_3DBEC8 D_001D94D0;
extern T_3DBEC8 D_001D9510;
extern char D_001D94F0[];
extern char D_001D94F8[];
extern char D_001D9500[];
extern char D_001D9530[];
extern s32 D_001D9BC8;
extern u16 D_001D4BC4;
extern s32 D_001D5B90;
extern s32 D_001D4CE8;
extern u8 D_001D9FA0;
extern u8 D_001D5BDC;
extern u8 D_001D5BDD;
extern f32 D_001DA074;
extern s32 D_001DA070;
extern char *D_001D949C;
extern char *D_001D94A0;
extern char *D_001D94A4;
extern u8 D_001D94A8;
extern s32 D_001D94BC;
extern s32 D_001D94C0;
extern u8 D_003357E0[];

extern void func_0038AE20(s32, s32, s32, s32);
extern void func_00389240(s32);
extern void func_003A9440(s32, unsigned long);
extern char *func_00382088(s32);
extern s32 func_11BB58(void *, void *, s32);
extern s32 func_11B868(void *);
extern void func_0038FA18(T_3DBEC8 *, unsigned long, void *, s32, unsigned long, f32, f32);
extern void func_003AF408(T_3DBEC8 *, u32, void *, s32, s32, s32, s32, void *, void *, s32);
extern s32 func_00396968(s32, s32);
extern void func_00396C60(s32, s32, s32, s32, s32, s32);
extern unsigned long func_00396A38(s32);
extern void func_00397638(f32, f32, f32, f32, f32, s32, s32, unsigned long);
extern s32 func_0011A264(void *, s32, s32);
extern void func_0038E150(s32);
extern void func_003820B0(void);
extern void func_11B2E8();
extern void func_0038C3B0(s32, s32, s32, s32, s32, s32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_00390DB8(s32, s32, s32, void *, s32);
extern long func_00389598(s32);
extern void func_003910E0(T_3DBEC8 *, s32, void *, s32, long, void *);
extern void func_003910C0(T_3DBEC8 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00389370(void);

/* Draws the game-mode overlay for the current overlay state: message boxes with their button
   prompts, the yes/no prompt, the percentage progress boxes and the video mode messages. Draws
   nothing while the blank-frame counter runs. */
void func_003E1418(void) {
    char text_buffer[0x200];
    T_3DBEC8 box;
    T_3DBEC8 message_box;
    T_3DBEC8 choice_box;
    char progress_text[0x100];
    s32 tmp;
    T_3DBEC8 *box_ptr;

    if (D_00306D00_003E1418.f7E == 0) {
        func_0038AE20(0, 0, 0, 0x30);
    }
    if (D_00306D00_003E1418.f7C != 0) {
        return;
    }
    func_00389240(0);
    func_003A9440(0x42, 0x8000000044UL);
    func_003A9440(0x47, 0x5360B);
    switch (D_00306D00_003E1418.f40) {
    case 2: {
        u8 *s = (u8 *)0x70000000;
        u8 *p;
        s32 n, k, x, y;
        f32 w;
        char *prompt;
        f32 a, fx;
        unsigned long r;
        box = D_001D94D0;
        func_11BB58(s, func_00382088(0xB75), 0x400);
        p = s;
        while (*p >= 2) p++;
        while (*p == 1) { *p = 0; p++; }
        box.f12 |= 4;
        func_0038FA18(&box, 0x80000000UL, s, -1, 0x80000000UL, 1.0f, 1.0f);
        box.f12 ^= 4;
        tmp = box.fE;
        n = func_11B868(s);
        for (k = 4; k >= 0; k--) s[n + k] = 1;
        s[n + 5] = 0;
        if (D_00306D00_003E1418.f5C >= 0x65) {
            prompt = func_00382088(0x8DE);
        } else {
            prompt = D_001D94F0;
        }
        w = 272.0f;
        func_003AF408(&box, 0x8066CCFF, s, 1, 1, -1, 1, prompt, 0, 0);
        x = box.f0 + tmp;
        func_003A9440(0x47, 0x3004B);
        y = x + 8;
        func_00396C60(func_00396968(0x755D, 0), 0xE0, y, 0x40, 0x40, 0x80);
        a = (f32)(D_001D9BC8 % 0x37) * -6.2831855f / 55.0f;
        fx = (x + 0x28) << 4;
        r = func_00396A38(func_00396968(0x755D, 1));
        func_00397638(4096.0f, fx, w, w, a, 0x40, 0x40, r);
        break;
    }
    case 4: {
        u8 *s = (u8 *)0x70000000;
        u8 *p;
        s32 id;
        char *prompt;
        if (D_00306D00_003E1418.f5C <= 0) break;
        func_11BB58(s, func_00382088(0x194), 0x400);
        p = s;
        while (*p >= 2) p++;
        while (*p == 1) { *p = 0; p++; }
        id = D_00306D00_003E1418.f44 ? 0 : 0x8DE;
        func_0011A264(&message_box, 0, 0x1C);
        message_box.f2 = D_001D4BC4;
        message_box.f4 = 0x4C;
        message_box.f6 = 0x1B4;
        message_box.f8 = 0x100;
        message_box.fA = 0x68;
        message_box.f10 = 0x10;
        message_box.f12 = 1;
        box = message_box;
        prompt = id ? func_00382088(id) : 0;
        func_0038E150(1);
        func_003AF408(&box, 0x8066CCFF, p, 1, 1, -1, 0, prompt, 0, 0);
        break;
    }
    case 5: {
        char *t;
        s32 id;
        char *prompt;
        if (D_00306D00_003E1418.f5C <= 0) break;
        t = func_00382088(D_00306D00_003E1418.f80 ? 0x1B3 : 0x1B2);
        id = D_00306D00_003E1418.f44 ? 0 : 0x8DE;
        func_0011A264(&choice_box, 0, 0x1C);
        choice_box.f2 = D_001D4BC4;
        choice_box.f4 = 0x4C;
        choice_box.f6 = 0x1B4;
        choice_box.f8 = 0x100;
        choice_box.fA = 0x68;
        choice_box.f10 = 0x10;
        choice_box.f12 = 1;
        box = choice_box;
        prompt = id ? func_00382088(id) : 0;
        func_0038E150(1);
        func_003AF408(&box, 0x8066CCFF, t, 1, 1, -1, 0, prompt, 0, 0);
        break;
    }
    case 1: {
        s32 ok, prompt_id, second_prompt_id, a;
        char *text;
        char *first_prompt;
        char *second_prompt;
        if (D_001D5B90 != -2) break;
        ok = 1;
        if (D_00306D00_003E1418.f5C <= 0) break;
        prompt_id = 0;
        second_prompt_id = 0;
        text = D_001D94F8;
        func_003820B0();
        switch (D_001D4CE8) {
        case 8:
            a = 0x1A3;
            prompt_id = 0x8E3;
            second_prompt_id = 0x8DF;
            text = func_00382088(a);
            break;
        case 14:
            if (D_001D9FA0) {
                a = 0x196;
                prompt_id = 0x197;
                text = func_00382088(a);
                break;
            }
        case 15:
            a = 0x1A0;
            prompt_id = 0x8E3;
            second_prompt_id = 0x8DF;
            text = func_00382088(a);
            break;
        case 33:
            a = 0x1A9;
            prompt_id = 0x8E3;
            second_prompt_id = 0x8DF;
            text = func_00382088(a);
            break;
        case 12: case 13: case 31: case 32:
            text = func_00382088(0x1AF);
            break;
        case 9: case 10:
            text = func_00382088(0x1AD);
            break;
        case 16: case 17:
            text = func_00382088(0x1AE);
            break;
        case 25: case 29:
            text = func_00382088(0x1AB);
            break;
        case 23: case 30:
            text = func_00382088(0x1AC);
            break;
        case 19:
            prompt_id = 0x8DE;
            text = func_00382088(0x1B0);
            break;
        case 20:
            prompt_id = 0x8DE;
            text = func_00382088(0x1B2);
            break;
        case 3:
            text = func_00382088(0x194);
            prompt_id = D_00306D00_003E1418.f44 ? 0 : 0x8DE;
            break;
        case 21:
            if (D_001D9FA0) {
                prompt_id = 0x197;
                text = func_00382088(0x196);
                break;
            }
            if (D_001D5BDC) {
                char *fmt = D_001D9500;
                text = func_00382088(0x199);
                prompt_id = 0x8E2;
                second_prompt_id = 0x8DF;
                func_11B2E8(text_buffer, fmt, text, 1, 1, func_00382088(0x19A));
                text = text_buffer;
                break;
            } else {
                char *fmt = D_001D9500;
                text = func_00382088(0x199);
                prompt_id = 0x8E2;
                func_11B2E8(text_buffer, fmt, text, 1, 1, func_00382088(0x19A));
                text = text_buffer;
                break;
            }
        case 24:
            prompt_id = 0x8DE;
            text = func_00382088(0x1B3);
            break;
        case 22:
            prompt_id = 0x8DE;
            text = func_00382088(0x1B1);
            break;
        case 27: {
            char *fmt = D_001D9500;
            text = func_00382088(0x1A2);
            prompt_id = 0x8E2;
            second_prompt_id = 0x8DF;
            func_11B2E8(text_buffer, fmt, text, 1, 1, func_00382088(0x11E8));
            text = text_buffer;
            break;
        }
        case 26:
            prompt_id = 0x8E2;
            second_prompt_id = 0x8DF;
            text = func_00382088(0x1A5);
            break;
        case 4: case 5: case 6:
            if (D_001D5BDC && !D_001D9FA0) {
                prompt_id = 0x8E2;
                second_prompt_id = 0x8DF;
                text = func_00382088(0x19C);
                break;
            }
            if (D_001D5BDD) {
                prompt_id = 0x8E2;
                text = func_00382088(0x19C);
                break;
            }
            if (D_001D9FA0) {
                prompt_id = 0x197;
                text = func_00382088(0x196);
                break;
            }
            prompt_id = 0x197;
            text = func_00382088(0x19E);
            break;
        case 7:
            prompt_id = 0x197;
            text = func_00382088(0x196);
            break;
        default:
            ok = 0;
            break;
        }
        if (!ok) break;
        func_0011A264(&message_box, 0, 0x1C);
        message_box.f2 = D_001D4BC4;
        message_box.f4 = 0x4C;
        message_box.f6 = 0x1B4;
        message_box.f8 = 0x100;
        message_box.fA = 0x68;
        message_box.f10 = 0x10;
        message_box.f12 = 1;
        box = message_box;
        first_prompt = prompt_id ? func_00382088(prompt_id) : 0;
        second_prompt = second_prompt_id ? func_00382088(second_prompt_id) : 0;
        func_0038E150(1);
        func_003AF408(&box, 0x8066CCFF, text, 1, 1, -1, 0, first_prompt, second_prompt, 1);
        break;
    }
    case 3: {
        f32 t;
        s32 c1, id, col;
        t = 1.0f - (f32)D_00306D00_003E1418.f44 / 25.0f;
        box = D_001D9510;
        func_0038C3B0(0x64, 0x12C, 0x60, 0x1A0, (s32)(t * 80.0f), 0x40404);
        c1 = func_0038DBD8(D_001D94BC, D_001D94C0, t);
        id = func_0038DBD8(0x20FFFF, 0x8020FFFF, t);
        switch (D_00306D00_003E1418.f58) {
        case 0:
        case 1:
            col = id;
            func_00390DB8(0xCA, 0x118, col, func_00382088(0x8E2), -1);
            func_00390DB8(0x135, 0x118, col, func_00382088(0x8DF), -1);
            id = 0x24C;
            break;
        case 2:
            col = id;
            func_00390DB8(0xCA, 0x118, col, func_00382088(0x8E2), -1);
            func_00390DB8(0x135, 0x118, col, func_00382088(0x8DF), -1);
            id = 0x24D;
            break;
        case 3:
            col = id;
            func_00390DB8(0x100, 0x118, col, func_00382088(0x8DE), -1);
            id = 0x24E;
            break;
        default:
            id = 0;
            break;
        }
        box_ptr = &box;
        if (id == 0) break;
        col = c1;
        c1 = (s32)func_00382088(id);
        func_003910E0(box_ptr, col, (void *)c1, -1, func_00389598(1), D_003357E0);
        break;
    }
    case 9: {
        s32 v;
        char *a, *b, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(D_001DA074 * 100.0f + 0.5f + (D_001DA070 == 1 ? z0 : z1)); }
        tmp = (s32)&box;
        func_003910C0((T_3DBEC8 *)tmp, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        if ((a = D_001D949C) == 0) a = func_00382088(0x8E2);
        if ((b = D_001D94A0) == 0) b = func_00382088(0x8DF);
        if ((c = D_001D94A4) == 0) c = func_00382088(0x17C);
        func_0038E150(1);
        func_003AF408((T_3DBEC8 *)tmp, 0x80F0F0F0, c, 1, 1, -1, 0, a, b, D_001D94A8);
        break;
    }
    case 10: {
        s32 v;
        char *a, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(D_001DA074 * 100.0f + 0.5f + (D_001DA070 == 1 ? z0 : z1)); }
        box_ptr = &box;
        func_003910C0(box_ptr, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        if ((a = D_001D949C) == 0) a = func_00382088(0x8E2);
        if ((c = D_001D94A4) == 0) c = func_00382088(0x17C);
        func_0038E150(1);
        func_003AF408(box_ptr, 0x80F0F0F0, c, 1, 1, -1, 0, a, 0, D_001D94A8);
        break;
    }
    case 11: {
        s32 v;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(D_001DA074 * 100.0f + 0.5f + (D_001DA070 == 1 ? z0 : z1)); }
        func_003910C0(&box, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        switch (D_00306D00_003E1418.f58) {
        case 0:
            break;
        case 1: {
            char *t1, *first_prompt;
            t1 = func_00382088(0x8DE);
            first_prompt = func_00382088(0x8C1);
            func_11B2E8(progress_text, func_00382088(0x50A), 0xF);
            func_0038E150(1);
            func_003AF408(&box, 0x8066CCFF, progress_text, 1, 1, -1, 0, t1, first_prompt, 0);
            break;
        }
        case 2:
            break;
        case 3: {
            char *t1, *first_prompt, *second_prompt;
            char *fmt = D_001D9530;
            tmp = (s32)progress_text;
            D_00306D00_003E1418.f60 = D_00306D00_003E1418.f5C / 50 + 1;
            t1 = func_00382088(0x511);
            first_prompt = func_00382088(0x512);
            second_prompt = func_00382088(0x513);
            func_11B2E8((char *)tmp, fmt, t1, first_prompt, D_00306D00_003E1418.f60, second_prompt);
            t1 = func_00382088(0x8E3);
            first_prompt = func_00382088(0x8DF);
            func_0038E150(1);
            func_003AF408(&box, 0x8066CCFF, (char *)tmp, 1, 1, -1, 0, t1, first_prompt, 0);
            break;
        }
        }
        break;
    }
    case 6: case 7: case 8:
        break;
    }
    func_00389370();
}
/* localdecomp:end func_003E1418 */

/* localdecomp:start func_003E2258 */
#include "vu0.h"
/* func_003E2258 (frontbin): modal / dialog state machine. Prep draft: shape from rac2's func_00286738,
 * switch tables read from retail (jtbl_0031CB30/CB60/CBF0/CC10). */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003E2258;
typedef struct {
    V4_003E2258 v0;
    V4_003E2258 v10;
    V4_003E2258 v20;
    V4_003E2258 v30;
    s32 state;
    s32 input_delay;
    s32 f48, f4C, f50;
    s32 f54;
    s32 step;
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
    f32 f6C;
    f32 f70;
    s32 f74, f78;
    s16 f7C, f7E;
    s32 f80;
    s16 answer, f86;
    s32 f88, f8C, f90, f94;
} S_003E2258;
typedef struct {
    u8 pad0[0x100];
    s32 f100;
    u8 pad104[0x148 - 0x104];
    f32 f148;
    f32 f14C;
    u8 pad150[0x1A4 - 0x150];
    s32 f1A4;
    u8 pad1A8[0x1C0 - 0x1A8];
    s32 f1C0;
    s32 f1C4;
} P_003E2258;
typedef struct { u8 pad[0x64]; void (*f64)(void *); u8 pad68[0xAA - 0x68]; s16 fAA; u8 padAC[0x100 - 0xAC]; } E_003E2258;
typedef struct { u8 pad[8]; s32 f8; s32 fC; s32 f10; } M_003E2258;

/* globals the retail reaches with lui (or $gp in a delay slot) */
__asm__(".extern D_001D52FC_003E2258, 16");
__asm__(".extern D_001D4CE8_003E2258, 16");
__asm__(".extern D_001D4CEC_003E2258, 16");
__asm__(".extern D_001D545C_003E2258, 16");
__asm__(".extern D_001D5520_003E2258, 16");
__asm__(".extern D_001D5B90_003E2258, 16");
__asm__(".extern D_001D5BDC_003E2258, 16");
__asm__(".extern D_001D5BDD_003E2258, 16");
__asm__(".extern D_001D9FA0_003E2258, 16");
__asm__(".extern D_001DA1E8_003E2258, 16");
__asm__(".extern D_001D9D50_003E2258, 16");
__asm__(".extern D_001D9D54_003E2258, 16");
__asm__(".extern D_001D9E10_003E2258, 16");
__asm__(".extern D_001DA4A0_003E2258, 16");

extern P_003E2258 *D_001D52FC_003E2258;
extern s32 D_001D4CE8_003E2258;
extern s32 D_001D4CEC_003E2258;
extern s32 D_001D545C_003E2258;
extern s32 D_001D5520_003E2258;
extern s32 D_001D5B90_003E2258;
extern u8 D_001D5BDC_003E2258;
extern u8 D_001D5BDD_003E2258;
extern u8 D_001D9FA0_003E2258;
extern u8 D_001DA1E8_003E2258;
extern s32 D_001D9D50_003E2258;
extern s32 D_001D9D54_003E2258;
extern f32 D_001D9E10_003E2258;
extern E_003E2258 *D_001DA4A0_003E2258;

/* $gp in retail */
__asm__(".extern D_001D9490, 4");
__asm__(".extern D_001D9494, 4");
__asm__(".extern D_001D9498, 4");
__asm__(".extern D_001D94B0, 4");
__asm__(".extern D_001D94C4, 4");
__asm__(".extern D_001D94C8, 4");
__asm__(".extern D_001DA49C_003E2258, 4");
extern s32 D_001D9490;
extern s32 D_001D9494;
extern s32 D_001D9498;
extern s32 D_001D94B0;
extern s32 D_001D94C4;
extern f32 D_001D94C8;
extern E_003E2258 *D_001DA49C_003E2258;

extern S_003E2258 D_00306D00;
extern M_003E2258 D_142430_003E2258;
extern u16 D_1A7E18_003E2258[];
extern s32 D_001425AC[];
extern u8 D_001A71C4[];
typedef struct { V4_003E2258 position; V4_003E2258 angles; f32 matrix[16]; } Cam_003E2258;
extern Cam_003E2258 D_00222400_003E2258;


extern s32 func_003A4288(void);
extern s32 func_003A0EC0(s32, s32, s32, s32, s32);
extern void func_003A0EA0(s32);
extern void func_003A0F98(s32, s32);
extern void func_003A5348(s32, s32, s32);
extern void func_003B8A38(s32);
extern void func_003A8F50(void);
extern void func_0038A238(s32);
extern s32 func_003BB678(void);
extern void func_0039BE90(void);
extern void func_0039BFD8(void);
extern void func_0039BFF0(void);
extern void func_0039C300(void);
extern f32 func_0038CEA8(void *);
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_003C4BB0(void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003E38F8(f32 *);
extern void func_003E37B0(f32 *, s32);
extern void func_003E3980(f32 *);
extern void func_003E1370(void);
extern void func_0038CE90(void *, void *, void *); /* stand-in for the inline vsub.xyz / vadd.xyz */
extern void func_0038D5B0(void *, void *);
extern void func_003C48A8(void *, void *);
extern void func_0038CDF8(void *, void *, void *, f32);
extern void func_003C3FC0(void *, void *);
extern void func_0038D6C8(void *, void *, void *, f32);
extern void func_0038D810(void *, void *);
extern s32 func_00381D58(void);
extern void func_00397BD0(void);
extern s32 func_00393348(s32, s32, void *, void *, void *, s32, s32);
extern void func_003AF838(void);
extern void func_00397C88(void);
extern void func_00397C80(void);
extern void func_00384D88(void);
extern void func_003E3AB0(void);
extern void func_00393BE8(void);
extern void func_00393C40(void);
extern void func_00394620(void);
extern void func_00394F48(void);
extern void func_00394F90(void);
extern void func_00395478(void);
extern void func_003E4D10(s32);
extern void func_003E54E0(s32);
extern void func_003E3E20(void);

/* Advances the game-mode overlay by one frame according to its state: answers message boxes and
   prompts from the pad, records the choice, and drives the camera moves of the quick-select
   pause. */
void func_003E2258(void) {
    f32 delta[4] __attribute__((aligned(16)));
    f32 target[4] __attribute__((aligned(16)));
    f32 transform[16];
    f32 distance;
    S_003E2258 *dialog, *dlg3;

    func_003A4288();
    D_001D9D50_003E2258 = D_00306D00.f94;
    if (D_00306D00.input_delay)
        --D_00306D00.input_delay;
    if (D_00306D00.f7C)
        --D_00306D00.f7C;
    switch (D_00306D00.state) {
    case 2:
        ++D_00306D00.f5C;
        if (D_00306D00.f5C > 0x4B && D_00306D00.f60)
            --D_00306D00.f60;
        if (D_001D4CE8_003E2258 == 3) {
            func_003A0EC0(4, 2, 1, 0, 0);
            break;
        }
        if (D_00306D00.f5C >= 0x65 && (D_001D52FC_003E2258->f1A4 & 0x40)) {
            if (!D_1A7E18_003E2258[0x120 / 2])
                D_1A7E18_003E2258[0x120 / 2] = 1;
            func_003A5348(4, 0, 0);
            func_003A0F98(0, 0);
            break;
        }
        break;
    case 5:
        ++D_00306D00.f5C;
        if (D_00306D00.f5C > 0x19 && D_00306D00.f60)
            --D_00306D00.f60;
        if (!D_00306D00.f60 && (D_001D52FC_003E2258->f1A4 & 0x40)) {
            D_001D4CEC_003E2258 &= ~0x40;
            D_001425AC[0] = 0;
            func_003B8A38(-1);
            func_003A8F50();
            break;
        }
        break;
    case 4:
        ++D_00306D00.f5C;
        if (D_00306D00.f5C > 0x19 && D_00306D00.f60)
            --D_00306D00.f60;
        if (!D_00306D00.f60 && (D_001D52FC_003E2258->f1A4 & 0x40)) {
            D_001425AC[0] = 0;
            func_003B8A38(-1);
            func_003A8F50();
            break;
        }
        break;
    case 3:
        switch (D_00306D00.step) {
        case 0:
            if (!D_00306D00.input_delay)
                D_00306D00.step = 1;
            break;
        case 1:
            if (D_001D52FC_003E2258->f1A4 & 0x10) {
                func_003A0F98(0, 0);
                break;
            }
            if (D_001D52FC_003E2258->f1A4 & 0x40) {
                func_0038A238(4);
                D_001DA1E8_003E2258 = 0;
                D_00306D00.step = 2;
                D_00306D00.f5C = 0x1F4;
            }
            break;
        case 2:
            if (!D_00306D00.f5C || --D_00306D00.f5C == 0) {
                D_001DA1E8_003E2258 = 1;
                D_00306D00.step = 3;
                break;
            }
            if (D_001D52FC_003E2258->f1A4 & 0x10) {
                func_0038A238(4);
                D_001DA1E8_003E2258 = 1;
                func_003A0F98(0, 0);
                break;
            } else if (D_001D52FC_003E2258->f1A4 & 0x40) {
                D_001DA1E8_003E2258 = 0;
                func_003A0F98(0, 0);
                break;
            }
            break;
        case 3:
            if (!(D_001D52FC_003E2258->f1A4 & 0x40))
                break;
        default:
            func_003A0F98(0, 0);
            break;
        }
        break;
    case 1:
        if (D_001D5B90_003E2258 != -2)
            break;
        ++D_00306D00.f5C;
        if (D_00306D00.f5C > 0x19 && D_00306D00.f60)
            --D_00306D00.f60;
        switch (D_001D4CE8_003E2258) {
        case 3:
            if (D_00306D00.f60 || !(D_001D52FC_003E2258->f1A4 & 0x40))
                break;
            D_001D4CEC_003E2258 &= ~1;
            D_00306D00.answer = 2;
            if (D_001D5BDD_003E2258) {
                func_003A0EA0(5);
                func_003A0EC0(3, 2, 7, 0, 0);
                break;
            }
            func_003A0F98(0, 0);
            break;
        case 8:
            if (!D_00306D00.f60 && (D_001D52FC_003E2258->f1A4 & 0x20)) {
                D_001D4CEC_003E2258 |= 8;
                D_00306D00.answer = 2;
                break;
            }
            if (D_00306D00.input_delay || !(D_001D52FC_003E2258->f1A4 & 0x10))
                break;
            if (D_001D5BDD_003E2258) {
                D_00306D00.answer = 2;
                func_003A8F50();
                break;
            }
            D_001D4CEC_003E2258 |= 0x20;
            if (!func_003BB678())
                D_001D4CEC_003E2258 &= ~2;
            D_001D4CEC_003E2258 &= ~4;
            D_00306D00.answer = 1;
            if (!D_001D5BDC_003E2258) {
                func_003A0F98(0, 0);
                break;
            }
            break;
        case 15:
            if (!D_00306D00.f60 && (D_001D52FC_003E2258->f1A4 & 0x20)) {
                func_0039BE90();
                D_00306D00.answer = 2;
                break;
            }
            if (D_00306D00.input_delay || !(D_001D52FC_003E2258->f1A4 & 0x10))
                break;
            if (D_001D5BDD_003E2258) {
                D_00306D00.answer = 2;
                func_003A8F50();
                break;
            }
            D_001D4CEC_003E2258 |= 0x20;
            D_001D4CEC_003E2258 &= ~2;
            D_001D4CEC_003E2258 &= ~4;
            D_00306D00.answer = 1;
            if (!D_001D5BDC_003E2258) {
                func_003A0F98(0, 0);
                break;
            }
            break;
        case 33:
            if (D_001D52FC_003E2258->f1A4 & 0x20) {
                func_0039BE90();
                break;
            }
            if (D_001D52FC_003E2258->f1A4 & 0x10) {
                func_0039BFD8();
                func_0039BFF0();
            }
            break;
        case 22:
            if (D_00306D00.f60 || !(D_001D52FC_003E2258->f1A4 & 0x40))
                break;
            D_001D4CEC_003E2258 &= ~0x40;
            D_001D4CEC_003E2258 &= ~0x400;
            D_001D4CEC_003E2258 &= ~2;
            D_001D4CEC_003E2258 &= ~4;
            D_00306D00.answer = 2;
            if (D_001D5BDC_003E2258) {
                func_003A0F98(0, 0);
            } else {
                func_003A0F98(0, 0);
            }
            break;
        case 19:
        case 20:
        case 24:
            if (D_00306D00.f68 > 0) {
                if (--D_00306D00.f68 <= 0) {
                    if (D_142430_003E2258.f8 == 2) {
                        if (!D_142430_003E2258.f10) {
                            D_001D4CE8_003E2258 = 0xB;
                        } else if (D_142430_003E2258.f10 == -1) {
                            D_001D4CE8_003E2258 = 0xB;
                            D_142430_003E2258.f10 = 0;
                        } else if (D_142430_003E2258.f10 == -2) {
                            D_001D4CE8_003E2258 = 7;
                        } else {
                            D_001D4CE8_003E2258 = 0xE;
                        }
                        func_003A0F98(0, 0);
                    } else {
                        D_00306D00.answer = 2;
                        func_003A8F50();
                    }
                    break;
                }
            } else {
                if (D_00306D00.f60 || !(D_001D52FC_003E2258->f1A4 & 0x40))
                    break;
                if (D_001D5BDD_003E2258) {
                    D_00306D00.f68 = 0xC;
                } else {
                    D_001D4CEC_003E2258 &= ~0x40;
                    D_001D4CEC_003E2258 &= ~0x400;
                    D_001D4CEC_003E2258 &= ~2;
                    D_001D4CEC_003E2258 &= ~4;
                    D_00306D00.answer = 2;
                    func_003A0F98(0, 0);
                }
            }
            break;
        case 1:
        case 18:
            if (!(D_001D4CEC_003E2258 & 6))
                func_003A0F98(0, 0);
            break;
        case 14:
            if (!D_001D9FA0_003E2258)
                break;
        case 4:
        case 5:
        case 7:
            if (!D_00306D00.f60 && (D_001D52FC_003E2258->f1A4 & 0x10)) {
                D_00306D00.answer = 1;
                D_001D4CEC_003E2258 &= ~2;
                D_001D4CEC_003E2258 &= ~4;
                func_003A0F98(0, 0);
                break;
            }
            break;
        case 21:
            if (D_001D5BDC_003E2258 && !D_001D9FA0_003E2258) {
                
                if (D_00306D00.f60)
                    break;
                if (D_001D52FC_003E2258->f1A4 & 0x40) {
                    func_0039C300();
                    D_00306D00.answer = 2;
                    D_001D4CEC_003E2258 &= ~2;
                    D_001D4CEC_003E2258 &= ~4;
                    D_001D4CEC_003E2258 |= 0x20;
                    func_003A8F50();
                    break;
                }
                if (!(D_001D52FC_003E2258->f1A4 & 0x10))
                    break;
                D_00306D00.answer = 1;
                D_001D4CEC_003E2258 &= ~2;
                D_001D4CEC_003E2258 &= ~4;
                func_003A0F98(0, 0);
                break;
            }
            if (D_001D5BDD_003E2258) {
                if (!D_00306D00.f60 && (D_001D52FC_003E2258->f1A4 & 0x40)) {
                    D_00306D00.answer = 2;
                    func_003A8F50();
                }
                break;
            }
            if (D_00306D00.f60)
                break;
            if (!(D_001D52FC_003E2258->f1A4 & 0x10))
                break;
            D_00306D00.answer = 1;
            D_001D4CEC_003E2258 &= ~2;
            D_001D4CEC_003E2258 &= ~4;
            func_003A0F98(0, 0);
            break;
        case 26:
        case 27:
            dialog = &D_00306D00;
            if (dialog->f60)
                break;
            if (D_001D52FC_003E2258->f1A4 & 0x40) {
                func_0039C300();
                dialog->answer = 2;
                D_001D4CEC_003E2258 &= ~2;
                D_001D4CEC_003E2258 &= ~4;
                D_001D4CEC_003E2258 |= 0x20;
                func_003A8F50();
                break;
            }
            if (D_001D52FC_003E2258->f1A4 & 0x10) {
                dialog->answer = 1;
                D_001D4CEC_003E2258 |= 0x20;
                func_003A0F98(0, 0);
            }
            break;
        case 6:
            if (D_001D5BDC_003E2258) {
                if (!D_001D9FA0_003E2258) {
                    dlg3 = &D_00306D00;
                    if (dlg3->f60)
                        break;
                    if (D_001D52FC_003E2258->f1A4 & 0x40) {
                        func_0039C300();
                        dlg3->answer = 2;
                        D_001D4CEC_003E2258 &= ~2;
                        D_001D4CEC_003E2258 &= ~4;
                        func_003A8F50();
                    }
                    if (!dlg3->f60 && (D_001D52FC_003E2258->f1A4 & 0x10)) {
                        dlg3->answer = 1;
                        D_001D4CEC_003E2258 |= 0x20;
                        D_001D4CEC_003E2258 &= ~2;
                        D_001D4CEC_003E2258 &= ~4;
                        func_003A0F98(0, 0);
                    }
                    break;
                }
            } else if (D_001D5BDD_003E2258) {
                if (!D_00306D00.f60 && (D_001D52FC_003E2258->f1A4 & 0x20)) {
                    D_00306D00.answer = 2;
                    func_003A8F50();
                }
                break;
            }
            if (!D_00306D00.f60 && (D_001D52FC_003E2258->f1A4 & 0x10)) {
                D_00306D00.answer = 1;
                D_001D4CEC_003E2258 |= 0x20;
                D_001D4CEC_003E2258 &= ~2;
                D_001D4CEC_003E2258 &= ~4;
                func_003A0F98(0, 0);
            }
            break;
        case 11:
            if (!(D_001D4CEC_003E2258 & 6))
                func_003A0F98(0, 0);
            break;
        }
        break;
    case 6:
        switch (D_00306D00.step) {
        case 0:
            D_00306D00.v0 = D_00222400_003E2258.position;
            D_00306D00.v10 = D_00222400_003E2258.angles;
            D_00306D00.step = 1;
            if (D_001D545C_003E2258 == 0xB) {
                if (D_001D9E10_003E2258 == 200.0f)
                    D_001D94C4 = 0xAF;
                else
                    D_001D94C4 = 0x7D;
            }
            break;
        case 1:
            if (D_001D545C_003E2258 != 0xB)
                D_001D9D50_003E2258 = 3;
            /* VU0 in retail: vsub.xyz */
            vec_sub_ab(delta, &D_00222400_003E2258.position, &D_001D9E10_003E2258);
            distance = func_0038CEA8(delta);
            func_003C41A0(&distance, &D_00306D00.f6C, (f32)D_001D94C4, 0.060000002f, 0.060000002f, 6.0000005f);
            func_0038CF68(delta, delta, distance);
            /* VU0 in retail: vadd.xyz */
            vec_add_ab(&D_00222400_003E2258.position, delta, &D_001D9E10_003E2258);
            func_003E37B0(&D_00306D00.f70, 0);
            if ((f32)D_001D94C4 <= distance)
                D_00306D00.step = 2;
            break;
        case 2:
            if (D_001D545C_003E2258 != 0xB)
                D_001D9D50_003E2258 = 3;
            if (D_001D52FC_003E2258->f148 != 0.0f || D_001D52FC_003E2258->f14C != 0.0f) {
                *(vu0_q *)target = 0;
                target[1] = D_001D52FC_003E2258->f148;
                target[2] = D_001D52FC_003E2258->f14C;
                *(vu0_q *)delta = *(vu0_q *)target;
                func_0038D000(delta, delta, D_00222400_003E2258.matrix);
                func_003C4BB0(delta, 1.0f);
                func_0038CE20(delta, delta, (f32)-D_001D94C4 * (D_001D94C8 * 0.017453292f * 0.020000001f));
                func_003E3980(delta);
            }
            func_003E37B0(&D_00306D00.f70, 1);
            func_003E38F8((f32 *)((u8 *)D_001D52FC_003E2258 + 0x100));
            break;
        case 3: {
            f32 speed;
            if (D_001D545C_003E2258 != 0xB)
                D_001D9D50_003E2258 = 3;
            speed = (f32)D_001D94C4 * (D_001D94C8 * 0.017453292f * 0.020000001f);
            /* VU0 in retail: vsub.xyz */
            vec_sub_ab(target, &D_00306D00, &D_001D9E10_003E2258);
            func_0038CF68(target, target, (f32)D_001D94C4);
            /* vadd.xyz, vsub.xyz */
            vec_add_ab(target, target, &D_001D9E10_003E2258);
            vec_sub_ab(delta, target, &D_00222400_003E2258.position);
            func_0038D5B0(transform, D_00222400_003E2258.matrix);
            func_0038D000(delta, delta, transform);
            delta[0] = 0.0f;
            if (delta[1] == 0.0f && delta[2] == 0.0f)
                delta[1] = 1.0f;
            func_003C4BB0(delta, speed);
            func_0038D000(delta, delta, D_00222400_003E2258.matrix);
            func_003E3980(delta);
            func_003E37B0(&D_00306D00.f70, 1);
            if (func_0038CEA8(delta) < speed - 0.01f) {
                D_001D9D54_003E2258 = 2;
                *(vu0_q *)&D_00306D00.v20 = *(vu0_q *)&D_00222400_003E2258.position;
                func_003C48A8(D_00222400_003E2258.matrix, &D_00306D00.v30);
                D_00306D00.step = 4;
            }
            break;
        }
        case 4:
            if (D_001D545C_003E2258 != 0xB)
                D_001D9D50_003E2258 = 3;
            func_003C41A0(&D_00306D00.f6C, &D_00306D00.f70, 1.0f, 0.00080000004f, 0.00080000004f, 0.030000001f);
            func_0038CDF8(&D_00222400_003E2258, &D_00306D00.v20, &D_00306D00, D_00306D00.f6C);
            func_003C3FC0(delta, &D_00306D00.v30);
            func_003C3FC0(target, &D_00306D00.v10);
            func_0038D6C8(transform, delta, target, D_00306D00.f6C);
            func_0038D810(transform, D_00222400_003E2258.matrix);
            if (D_00306D00.f6C >= 1.0f)
                func_003A0F98(0, 0);
            break;
        }
        D_00306D00.f7E = 1;
        if ((D_001D52FC_003E2258->f1A4 & 0x500) && D_00306D00.step == 2) {
            D_00306D00.f6C = 0.0f;
            D_00306D00.step = 3;
            D_00306D00.f70 = 0.0f;
        }
        if ((unsigned)(D_001D545C_003E2258 - 22) < 2) {
            E_003E2258 *moby = D_001DA49C_003E2258;
            if (moby < D_001DA4A0_003E2258) {
                do {
                    if (moby->fAA == 0xD3D && moby->f64)
                        moby->f64(moby);
                    ++moby;
                } while (moby < D_001DA4A0_003E2258);
            }
        }
        break;
    case 7:
        switch (D_00306D00.step) {
        case 0:
            D_00306D00.f7E = 1;
            D_00306D00.step = 1;
            if (D_001A71C4[0] != 1)
                func_00381D58();
            D_001D9498 = 0;
            D_001D9490 = D_001D9494;
            func_00397BD0();
            func_003E3E08();
            break;
        case 1:
            if (D_001A71C4[0] != 1) {
                func_00381D58();
                func_00393348(0x23, 0, func_00393BE8, func_00393C40, func_00394620, 0, 0);
            } else {
                func_00393348(0x23, 0, func_00394F48, func_00394F90, func_00395478, 0, 0);
            }
            func_003AF838();
            func_003E3AB0();
            func_003E4D10(0x12C);
            func_003E54E0(0x96);
            func_00397BD0();
            {
                int remaining = D_001D9490;
                if (remaining > 0) {
                    D_001D9490 = remaining - 1;
                    remaining = D_001D9490;
                }
                D_001D9490 = remaining;
            }
            --D_001D94B0;
            if (D_001D94B0 < 0)
                D_001D94B0 = 0;
            if (!D_001D94B0)
                ++D_00306D00.step;
            break;
        case 2:
            if (D_001A71C4[0] != 1) {
                func_00381D58();
                func_00393348(0x23, 0, func_00393BE8, func_00393C40, func_00394620, 0, 0);
            } else {
                func_00393348(0x23, 0, func_00394F48, func_00394F90, func_00395478, 0, 0);
            }
            func_003AF838();
            func_003E4D10(0x12C);
            func_003E54E0(0x96);
            func_00397BD0();
            {
                int remaining = D_001D9490;
                if (remaining > 0) {
                    D_001D9490 = remaining - 1;
                    remaining = D_001D9490;
                }
                D_001D9490 = remaining;
            }
            if (D_001D9490 <= 0) {
                D_001D9490 = 0;
                ++D_00306D00.step;
            }
            break;
        case 3:
            if (D_001A71C4[0] != 1)
                func_00381D58();
            func_00397C88();
            func_00397C80();
            func_003A0F98(0, 0);
            break;
        }
        break;
    case 8:
        dialog = &D_00306D00;
        if (dialog->step != 2) {
            if (dialog->step >= 3)
                break;
            if (dialog->step < 0)
                break;
            ++dialog->step;
            break;
        }
        func_003A0EC0(3, 2, dialog->f54, 0, 0);
        func_003A0EA0(3);
        goto advance;
    case 9:
        dialog = &D_00306D00;
        switch (dialog->step) {
        case 1:
            if (D_001D52FC_003E2258->f1C4 & dialog->f8C) {
                dialog->answer = 2;
                func_003A0F98(0, 0);
            } else if (D_001D52FC_003E2258->f1C4 & dialog->f90) {
                dialog->answer = 1;
                func_003A0F98(0, 0);
            }
            break;
        case 0:
            goto initialize;
        }
        break;
    case 10:
        dialog = &D_00306D00;
        switch (dialog->step) {
        case 0:
initialize:
            func_003E3E20();
advance:
            ++dialog->step;
            break;
        case 1:
            if (D_001D52FC_003E2258->f1C4 & dialog->f8C) {
                dialog->answer = 2;
                func_003A5348(0x12, 0, 0);
                func_003A0F98(0, 0);
            }
            break;
        default:
            break;
        }
        break;
    case 11:
        switch (D_00306D00.step) {
        case 0:
            func_003E3E20();
            ++D_00306D00.step;
            if (D_001D5520_003E2258) {
                D_001D5520_003E2258 = !D_001D5520_003E2258;
                func_003E1370();
                func_003A0F98(D_00306D00.f54, 0);
                break;
            }
            break;
        case 1:
            if (D_001D52FC_003E2258->f1C4 & 0x40) {
                D_00306D00.answer = 2;
                ++D_00306D00.step;
            } else if (D_001D52FC_003E2258->f1C0 & 0x10) {
                D_00306D00.answer = 1;
                func_003A0F98(D_00306D00.f54, 0);
                break;
            }
            break;
        case 2:
            D_00306D00.f5C = 0x2EE;
            D_00306D00.f60 = 0;
            ++D_00306D00.step;
            D_00306D00.answer = 0;
            D_001D5520_003E2258 = !D_001D5520_003E2258;
            func_003E1370();
            break;
        case 3:
            if (D_001D52FC_003E2258->f1C4 & 0x20)
                D_00306D00.answer = 2;
            else if (D_001D52FC_003E2258->f1C4 & 0x10)
                D_00306D00.answer = 1;
            --D_00306D00.f5C;
            if (D_00306D00.f5C <= 0)
                goto advanceConfirm;
            if (!D_00306D00.answer)
                break;
            goto advanceConfirm;
        case 4:
            if (D_00306D00.answer < 0)
                goto advanceConfirm;
            if (D_00306D00.answer < 2) {
                D_001D5520_003E2258 = !D_001D5520_003E2258;
                func_003E1370();
            }
advanceConfirm:
            ++D_00306D00.step;
            break;
        case 5:
            func_003A0F98(D_00306D00.f54, 0);
            break;
        }
        break;
    case 12:
        func_00384D88();
        break;
    }
}
/* localdecomp:end func_003E2258 */

/* localdecomp:start func_003E37B0 */
#include "vu0.h"
typedef struct { char pad[48]; } Block48_003E37B0;
typedef struct { char pad[16]; } __attribute__((aligned(16))) Block16_003E37B0;
extern f32 D_001D9E10;
__asm__(".extern D_001D9E10, 16");
extern f32 D_00222400_003E37B0[];
extern s32 D_001D9540;
__asm__(".extern D_001D9540, 4");
extern f32 D_00222420[];
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_003C4CE8(void *, void *, f32);
extern void func_003C4360(void *, f32, f32, f32, f32);
extern void func_0038D810(void *, void *);

/* Tilts the camera matrix at D_00222420 using the angle between the camera and the focus point
   D_001D9E10. With arg1 set it turns by the whole angle at once; otherwise it eases the angle
   kept in arg0 towards it. */
void func_003E37B0(f32 *angle, s32 snap)
{
    Block48_003E37B0 a;
    Block48_003E37B0 b;
    Block48_003E37B0 c;
    Block16_003E37B0 d;
    Block16_003E37B0 e;
    f32 target_angle;
    vec_sub_ba(&e, D_00222400_003E37B0, &D_001D9E10);
    func_0038CF68(&e, &e, 1.0f);
    func_0038D308(&c, &D_001D9540);
    func_0038D5F0(&b, D_00222400_003E37B0 + 8, &c);
    func_0038CE90(&d, &b, &e);
    target_angle = func_0038CEA8(&d) * 0.5f;
    if (snap != 0) {
        func_003C4CE8(&d, &d, -target_angle);
    } else {
        func_003C4360(angle, target_angle, 0.00083775812f, 0.00083775812f, 0.062831856f);
        func_003C4CE8(&d, &d, -*angle);
    }
    func_0038D810(&d, &a);
    func_0038D5F0(D_00222420, &a, D_00222420);
}
/* localdecomp:end func_003E37B0 */

typedef int Q_3DCD08 __attribute__((mode(TI)));
typedef struct { Q_3DCD08 a, b; } V2_3DCD08;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3DCD08;
typedef struct {
    V4_3DCD08 v0;
    V4_3DCD08 v10;
    V4_3DCD08 v20;
    V4_3DCD08 v30;
    s32 f40;
    s32 f44;
    s32 f48, f4C, f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
    f32 f6C;
    s32 f70;
    s32 f74, f78;
    s16 f7C, f7E;
    s32 f80;
    s16 f84, f86;
    s32 f88, f8C, f90, f94;
} S_3DCD08;
typedef struct {
    u8 pad0[0x100];
    s32 f100;
    u8 pad104[0x148 - 0x104];
    f32 f148;
    f32 f14C;
    u8 pad150[0x1A4 - 0x150];
    s32 f1A4;
    u8 pad1A8[0x1C0 - 0x1A8];
    s32 f1C0;
    s32 f1C4;
} P_3DCD08;
typedef struct { u8 pad[0x120]; u16 f120; } T_3DCD08;
typedef struct { u8 pad[8]; s32 f8; s32 fC; s32 f10; } M_3DCD08;
typedef struct { u8 pad[0x64]; void (*f64)(void *); u8 pad68[0xAA - 0x68]; s16 fAA; u8 padAC[0x100 - 0xAC]; } E_3DCD08;
extern S_3DCD08 D_00306D00_003DCD08;
extern P_3DCD08 *D_001D52FC;
extern s32 D_001D4CEC;
extern s32 D_001D4CE8;
extern s32 D_001D545C;
extern s32 D_001D5B90;
extern u8 D_001D5BDC;
extern u8 D_001D5BDD;
extern s32 D_001D9D50;
extern s32 D_001D9D54;
extern f32 D_001D9E10;
extern u8 D_001D9FA0;
extern u8 D_001DA1E8;
extern E_3DCD08 *D_001DA49C;
extern E_3DCD08 *D_001DA4A0;
extern s32 D_001D5520_003DCD08;
extern s32 D_001D9490;
extern s32 D_001D9494;
extern s32 D_001D9498;
extern s32 D_001D94B0;
extern s32 D_001D94C4;
extern f32 D_001D94C8;
extern u8 D_001A71C4[];
extern T_3DCD08 D_1A7E18;
extern M_3DCD08 D_142430;
extern s32 D_001425AC[];
extern V4_3DCD08 D_00222400[];
extern void func_003A5348(s32, s32, s32);
extern void func_003B8A38(s32);
extern void func_003A8F50(void);
extern void func_0038A238(s32);
extern void func_003A0EA0(s32);
extern s32 func_003A0EC0(s32, s32, s32, s32, s32);
extern void func_003A0F98(s32, s32);
extern s32 func_003BB678(void);
extern void func_0039BE90(void);
extern void func_0039BFD8(void);
extern void func_0039BFF0(void);
extern void func_0039C300(void);
extern f32 func_0038CEA8(void *);
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_003C4BB0(void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003E38F8(f32 *);
extern void func_0038D5B0(void *, void *);
extern void func_003C48A8(void *, void *);
extern void func_0038CDF8(void *, void *, void *, f32);
extern void func_003C3FC0(void *, void *);
extern void func_0038D6C8(void *, void *, void *, f32);
extern void func_0038D810(void *, void *);
extern s32 func_00381D58(void);
extern void func_00397BD0(void);
extern s32 func_00393348(s32, s32, void *, void *, void *, s32, s32);
extern void func_003AF838(void);
extern void func_00397C88(void);
extern void func_00397C80(void);
extern void func_003E1370(void);
extern void func_00384D88(void);
extern void func_00393BE8(void);
extern void func_00394620(void);
extern void func_00394F48(void);
extern void func_00394F90(void);
extern void func_00395478(void);
extern s32 D_001D9540;
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_0038CE90(void *, void *, void *);
extern void func_003C4CE8(void *, void *, f32);
extern void func_003C4360(void *, f32, f32, f32, f32);
extern f32 D_00222420[];
extern f32 D_001D94CC;
extern f32 D_00222420[];
extern void func_003C4CE8();
extern void func_0038D810();
extern void func_0038D5F0();
/* localdecomp:start func_003E38F8 */
/* US draft of func_003E38F8 (rac3-uya-decomp func_003E3B68, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


extern void func_003E38F8(f32 *);
__asm__(".extern D_001D94CC_003E38F8, 4");
extern f32 D_001D94CC_003E38F8;
extern f32 D_00222420_003E38F8[];
extern void func_003C4CE8_003E38F8();
extern void func_0038D810_003E38F8();
extern void func_0038D5F0_003E38F8();
/* Rotates the camera matrix at D_00222420 about its own first axis by the value in arg0 times
   D_001D94CC degrees times 0.02. */
void func_003E38F8(f32 *stick) {
    f32 a[4];
    f32 b[12];
    ((void (*)(f32 *, f32 *, f32))func_003C4CE8_003E38F8)(a, D_00222420_003E38F8, *stick * (D_001D94CC_003E38F8 * 0.017453292f * 0.020000001f));
    func_0038D810_003E38F8(a, b);
    func_0038D5F0_003E38F8(D_00222420_003E38F8, b, D_00222420_003E38F8);
}
/* localdecomp:end func_003E38F8 */

/* localdecomp:start func_003E3980 */
/* log: from boot_elf's twin func_003E3D38 (callee renamed through the pairs table, its body extern
   replaced by the file's own prototype of func_0038CF68) */
#include "vu0.h"
__asm__(".extern D_001D94C4, 4");
/* Moves the camera by offset while keeping it D_001D94C4 units from the focus point D_001D9E10.
   Same code as boot_elf's func_003E3D38. */
void func_003E3980(f32 *offset) {
    vec_sub_ba(D_00222400_003E37B0, D_00222400_003E37B0, &D_001D9E10);
    vec_add_ba(D_00222400_003E37B0, D_00222400_003E37B0, offset);
    func_0038CF68(D_00222400_003E37B0, D_00222400_003E37B0, (f32)D_001D94C4);
    vec_add_ab(D_00222400_003E37B0, D_00222400_003E37B0, &D_001D9E10);
}
/* localdecomp:end func_003E3980 */

/* localdecomp:start func_003E39F0 */
/* log:
   v1: the boot_elf twin func_003E3DA8 (3E17D0.c) with frontbin's callees, externs at file scope
*/
#include "vu0.h"
extern f32 D_00222400_003E39F0[];
extern f32 D_00306DD0[];
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
/* Points the camera at a position: writes the forward, side and up rows of the camera matrix,
   using D_00306DD0 as the world up. */
void func_003E39F0(f32 *target) {
    vu0_v4 delta;
    vec_sub_ba(&delta, target, D_00222400_003E39F0);
    func_0038CF68(D_00222400_003E39F0 + 8, &delta, 1.0f);
    func_0038CE90(D_00222400_003E39F0 + 12, D_00222400_003E39F0 + 8, D_00306DD0);
    func_0038CF68(D_00222400_003E39F0 + 12, D_00222400_003E39F0 + 12, 1.0f);
    func_0038CE90(D_00222400_003E39F0 + 16, D_00222400_003E39F0 + 8, D_00222400_003E39F0 + 12);
    func_0038CF68(D_00222400_003E39F0 + 16, D_00222400_003E39F0 + 16, -1.0f);
}
/* localdecomp:end func_003E39F0 */

LINKER_REMNANT("asm/remnants", func_003E3AA8);

/* localdecomp:start func_003E3AB0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003E3AB0;
typedef struct {
    V4_003E3AB0 v0;
    V4_003E3AB0 v10;
    V4_003E3AB0 v20;
    V4_003E3AB0 v30;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4C;
    s32 f50;
    f32 f54;
} S_003E3AB0;
__asm__(".extern D_001D9D0C_003E3AB0, 16");
__asm__(".extern D_001D9D10_003E3AB0, 16");
extern f32 D_001D9D0C_003E3AB0;
extern f32 D_001D9D10_003E3AB0;
extern u8 D_001D5470[8];
__asm__(".extern D_001D5470, 16");
extern S_003E3AB0 D_00306DA0;
extern f32 D_001A4C60[];
extern f32 func_0038DB48(f32);
extern void func_0038D890(void *, void *, void *, f32);
extern s32 func_003E3DF0(void);

/* Orbits the camera around the hero during the quick-select pause: speeds the turn up each frame
   to a limit, eases the distance back, and points the camera at him. */
void func_003E3AB0(void) {
    V4_003E3AB0 axis;
    V4_003E3AB0 next_point;
    V4_003E3AB0 point;
    f32 scale;
    s32 i;
    S_003E3AB0 *orbit;

    if (1.0f < D_001D9D0C_003E3AB0 || 1.0f < D_001D9D10_003E3AB0)
        scale = 2.0f;
    else
        scale = 1.0f;
    vec_sub_ab(&axis, &D_00222400_003E2258, &D_00306DA0.v10);
    func_0038CF68(&axis, &axis, D_00306DA0.f54);
    /* The ten points computed here are not used afterwards. */
    for (i = 0; i < 10; i++) {
        func_0038D890(&point, &axis, &D_00306DA0.v30, func_0038DB48((f32)i * 6.2831855f / 10.0f));
        vec_add_ba(&point, &point, &D_00306DA0.v10);
        func_0038D890(&next_point, &axis, &D_00306DA0.v30, func_0038DB48((f32)(i + 1) * 6.2831855f / 10.0f));
        vec_add_ab(&next_point, &next_point, &D_00306DA0.v10);
    }
    if (!func_003E3DF0() || !D_001D5470[4] || D_00306DA0.f50)
        return;
    if (D_00306DA0.f48 < 0.03141592815518379f)
        D_00306DA0.f48 += scale * 0.00020943953131791204f;
    else
        D_00306DA0.f48 = 0.03141592815518379f;
    orbit = &D_00306DA0;
    orbit->f4C = orbit->f48 / 0.03141592815518379f;
    {
        f32 d = orbit->f54 - orbit->f40;
        if (fabs_asm(d) > 0.1f) {
            vec_sub_ba(&D_00222400_003E2258, &D_00222400_003E2258, &orbit->v10);
            orbit->f40 = orbit->f40 + orbit->f4C * 0.04200005531311035f * d;
            func_0038CF68(&D_00222400_003E2258, &D_00222400_003E2258, orbit->f40);
            vec_add_ab(&D_00222400_003E2258, &D_00222400_003E2258, &orbit->v10);
        }
    }
    vec_sub_ba(&D_00222400_003E2258, &D_00222400_003E2258, &orbit->v10);
    func_0038D890(&D_00222400_003E2258, &D_00222400_003E2258, &orbit->v30, scale * orbit->f48 * orbit->f44);
    vec_add_ba(&D_00222400_003E2258, &D_00222400_003E2258, &orbit->v10);
    func_0038CDF8(orbit, orbit, D_001A4C60, orbit->f4C * 0.02399998903274536f);
    func_003E39F0((f32 *)orbit);
}
/* localdecomp:end func_003E3AB0 */
