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

/* localdecomp:start func_L01_004C17E8 */
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 dir;
    f32 alpha;
    s32 f20;
    f32 g;
    s32 state;
    u8 pad2C[4];
    f32 x;
    f32 y;
    s32 f38;
    s32 f3C;
} S_004C17E8;
extern S_004C17E8 D_L01_001E0F38 __attribute__((section(".sdata")));

/* Sets up the popup box: records the GUI ids of its text, button prompt and frame pieces and the
   frame's padding, and puts it in the idle state (1). */
void func_L01_004C17E8(s32 text_element, s32 prompt_element, s32 panel_element, s32 frame_element, s32 border_element, s32 extra_element, f32 padding) {
    D_L01_001E0F38.a = text_element;
    D_L01_001E0F38.c = panel_element;
    D_L01_001E0F38.d = frame_element;
    D_L01_001E0F38.e = border_element;
    D_L01_001E0F38.f = extra_element;
    D_L01_001E0F38.b = prompt_element;
    D_L01_001E0F38.g = padding;
    D_L01_001E0F38.state = 1;
}
/* localdecomp:end func_L01_004C17E8 */
