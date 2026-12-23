#include "common.h"

typedef struct {
    s32 pad[3];
    s32 val;
} S_48DA70;
typedef struct { u8 b[16]; } V16_48DCD8;
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6EC0 - 0x4958];
    u8 fX[1];
} S_func_0048E5D8;
typedef struct O_49A988 O_49A988;
typedef struct { u8 p0[0xC]; void (*fn)(O_49A988 *); } VT_49A988;
struct O_49A988 { s32 w0; VT_49A988 *vt; };
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} E_002EB338;
typedef struct {
    s32 w0;
    u8 b4;
    u8 pad5[3];
    void (*fn)(void);
    s32 wC;
} S_48F880e;
typedef struct {
    u8 pad0[0x1C4];
    s32 w1C4;
} S_48F880;
typedef struct O_490778 O_490778;
typedef struct {
    u8 pad0[12];
    void (*fn)(O_490778 *);
} V_490778;
struct O_490778 {
    u8 pad0[4];
    V_490778 *vt;
};

/* localdecomp:start func_L01_00491290 */
extern u8 D_00143950[];
extern s32 func_003A5348(s32, s32, s32);
extern s32 func_0013BFE0(s32);
/* Options row handler: on left, right or Cross toggles the setting at +8 and sends its new value
   to the sound server (probably stereo or mono). */
void func_L01_00491290(s32 buttons) {
    if (buttons & 0xA040) {
        s32 *settings;
        func_003A5348(4, 0, 0);
        settings = (s32 *)D_00143950;
        settings[2] = settings[2] == 0;
        func_0013BFE0(settings[2] ^ 1);
    }
}
/* localdecomp:end func_L01_00491290 */

/* localdecomp:start func_L01_004912D8 */
extern u8 D_00143950[];
extern s32 func_003A5348(s32, s32, s32);
/* Options row handler: on left, right or Cross flips the settings byte at +6. */
void func_L01_004912D8(s32 buttons) {
    if (buttons & 0xA040) {
        u8 *settings = D_00143950;
        settings[6] = settings[6] == 0;
        func_003A5348(4, 0, 0);
    }
}
/* localdecomp:end func_L01_004912D8 */

/* localdecomp:start func_L01_00491318 */
extern u8 D_00143950[];
extern s32 func_003A5348(s32 a0, s32 a1, s32 a2);
/* Options slider handler: left and right lower or raise the setting at +0xC by 30, held within 0
   to 1024 (probably a volume). */
void func_L01_00491318(s32 buttons) {
    s32 level;
    if (buttons & 0x8000) {
        S_48DA70 *settings = &(*(S_48DA70 *)&D_00143950);
        level = settings->val - 30;
        settings->val = (level < 0) ? 0 : level;
    } else if (buttons & 0x2000) {
        S_48DA70 *settings = &(*(S_48DA70 *)&D_00143950);
        level = settings->val + 30;
        settings->val = (level > 1024) ? 1024 : level;
    }
    func_003A5348(3, 0, 0);
}
/* localdecomp:end func_L01_00491318 */

/* localdecomp:start func_L01_00491390 */
typedef struct {
    s32 pad[4];
    s32 val;
} S_491390;
extern u8 D_00143950[];
extern s32 func_003A5348(s32 a0, s32 a1, s32 a2);
/* Options slider handler: left and right lower or raise the setting at +0x10 by 30, held within
   0 to 1024 (probably a volume). */
void func_L01_00491390(s32 buttons) {
    s32 level;
    if (buttons & 0x8000) {
        S_491390 *settings = &(*(S_491390 *)&D_00143950);
        level = settings->val - 30;
        settings->val = (level < 0) ? 0 : level;
    } else if (buttons & 0x2000) {
        S_491390 *settings = &(*(S_491390 *)&D_00143950);
        level = settings->val + 30;
        settings->val = (level > 1024) ? 1024 : level;
    }
    func_003A5348(3, 0, 0);
}
/* localdecomp:end func_L01_00491390 */

/* localdecomp:start func_L01_00491408 */
extern u8 D_00143950[];
extern s32 func_003A5348(s32, s32, s32);
/* Options row handler: on left, right or Cross flips the settings byte at +5. */
void func_L01_00491408(s32 buttons) {
    if (buttons & 0xA040) {
        u8 *settings;
        func_003A5348(4, 0, 0);
        settings = D_00143950;
        settings[5] = settings[5] == 0;
    }
}
/* localdecomp:end func_L01_00491408 */

/* localdecomp:start func_L01_00491448 */
extern u8 D_00143950[];
extern s32 func_003A5348(s32, s32, s32);
/* Options row handler: on left, right or Cross flips the settings byte at +4. */
void func_L01_00491448(s32 buttons) {
    if (buttons & 0xA040) {
        u8 *settings;
        func_003A5348(4, 0, 0);
        settings = D_00143950;
        settings[4] = settings[4] == 0;
    }
}
/* localdecomp:end func_L01_00491448 */

/* localdecomp:start func_L01_00491488 */
extern u8 D_00143950[];
extern s32 func_003A5348(s32, s32, s32);
extern void func_003873C0(void);
/* Options row handler: on left, right or Cross toggles the widescreen setting and recomputes the
   view projection. */
void func_L01_00491488(s32 buttons) {
    if (buttons & 0xA040) {
        u8 *settings;
        func_003A5348(3, 0, 0);
        settings = D_00143950;
        settings[173] = settings[173] == 0;
        func_003873C0();
    }
}
/* localdecomp:end func_L01_00491488 */

/* localdecomp:start func_L01_004914D0 */
extern void func_L01_00491630(void);
extern void func_L01_00491A30_004914D0(void);
extern void func_L01_00491938(s32);
extern void func_L01_00491AB0_004914D0(void);
extern void func_L01_00491AD0_004914D0(void);
extern s32 func_003E6FA0(s32 *, s32, s32, s32, s32, s32);
extern s32 D_L01_001E0A18;
extern s32 D_L01_001E0A38;
extern s32 D_L01_001E0A58;
extern s32 D_L01_001E0A78;
extern s32 D_L01_001E0A00[2];
extern s32 D_L01_001E0A20[2];
extern s32 D_L01_001E0A40[2];
extern s32 D_L01_001E0A60[2];
extern V16_48DCD8 D_L01_001D8E28[];
/* Returns the pause options menu's screen record for a GUI context (0 to 3), constructing all
   four on first use. */
s32 func_L01_004914D0(s32 context) {
    V16_48DCD8 screens;
    if (D_L01_001E0A18 == 0) {
        func_003E6FA0(D_L01_001E0A00, (s32)func_L01_00491630, (s32)func_L01_00491A30_004914D0, (s32)func_L01_00491938, (s32)func_L01_00491AB0_004914D0, (s32)func_L01_00491AD0_004914D0);
        D_L01_001E0A18 = 1;
    }
    if (D_L01_001E0A38 == 0) {
        func_003E6FA0(D_L01_001E0A20, (s32)func_L01_00491630, (s32)func_L01_00491A30_004914D0, (s32)func_L01_00491938, (s32)func_L01_00491AB0_004914D0, (s32)func_L01_00491AD0_004914D0);
        D_L01_001E0A38 = 1;
    }
    if (D_L01_001E0A58 == 0) {
        func_003E6FA0(D_L01_001E0A40, (s32)func_L01_00491630, (s32)func_L01_00491A30_004914D0, (s32)func_L01_00491938, (s32)func_L01_00491AB0_004914D0, (s32)func_L01_00491AD0_004914D0);
        D_L01_001E0A58 = 1;
    }
    if (D_L01_001E0A78 == 0) {
        func_003E6FA0(D_L01_001E0A60, (s32)func_L01_00491630, (s32)func_L01_00491A30_004914D0, (s32)func_L01_00491938, (s32)func_L01_00491AB0_004914D0, (s32)func_L01_00491AD0_004914D0);
        D_L01_001E0A78 = 1;
    }
    screens = D_L01_001D8E28[0];
    return *(s32 *)(screens.b + (context << 2));
}
/* localdecomp:end func_L01_004914D0 */
