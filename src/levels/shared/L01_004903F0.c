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

/* declared by functions of L01_0048B738.c, which this file was cut from */
extern char *func_00381FF0(s32 id);
extern s32 func_003BB118(s32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517538(s32, f32, f32);

/* localdecomp:start func_L01_004903F0 */
typedef struct {
    s32 id;
    s32 parent_id;
    s32 type;
    s32 colour;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    s32 align;
    s32 content;
    f32 thickness;
    s32 flags;
} E_004903F0;
extern s32 func_L01_00518D40_004903F0(s32);
extern void func_L01_00518590(s32, s32, s32);
extern void func_L01_00516470_004903F0(s32, f32, f32);
extern void func_L01_00517538_004903F0(s32, f32, f32);
extern void func_003E8EF0(s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_003E9138(s32, s32, f32, f32, f32, f32, s32);
extern void func_003E9270(s32, s32, f32, f32, f32, f32, f32, f32);
extern void func_003E90B8(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void func_003E9358(s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_L01_00516818(s32, f32);
extern void func_L01_00516728(s32, f32, f32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern void func_L01_00518670(s32, s32, s32);
extern void func_L01_00516B90_004903F0(s32, s32, s32);
extern void func_003E8630(s32, s32);
extern s32 func_00381FF0_004903F0(s32);

/* Creates the GUI elements listed in a table ended by a zero id (the options screen's): by type
   a container (0), model (1), sprite (2), outline (3), shadowed text (4) or text box (5). It
   then applies each entry's alignment, hides those with flag 2 and adds each to its parent
   container. Flag 4 means the content is a text number. */
void func_L01_004903F0(E_004903F0 *table) {
    s32 align_x = 3;
    s32 align_y = 3;
    s32 i = 0;
    E_004903F0 *entry;

    while (table[i].id != 0) {
        entry = &table[i];
        switch (entry->type) {
        case 0:
            func_L01_00518D40_004903F0(entry->id);
            if (entry->flags & 1) {
                func_L01_00518590(entry->id, 1, 1);
                func_L01_00516470_004903F0(entry->id, entry->x, entry->y);
                func_L01_00517538_004903F0(entry->id, entry->width, entry->height);
            }
            break;
        case 1:
            func_003E8EF0(entry->id, entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 0.0f);
            break;
        case 2:
            func_003E9138(entry->id, entry->colour, entry->x, entry->y, entry->width, entry->height, entry->content);
            break;
        case 3:
            func_003E9270(entry->id, entry->colour, entry->x, entry->y, entry->width, entry->height, entry->thickness, entry->thickness);
            break;
        case 4:
            func_003E90B8(entry->id, (entry->flags & 4) ? func_00381FF0_004903F0(entry->content) : entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 0.005f, 0.005f);
            break;
        case 5:
            func_003E9358(entry->id, (entry->flags & 4) ? func_00381FF0_004903F0(entry->content) : entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 1.0f);
            func_L01_00516818(entry->id, entry->thickness);
            func_L01_00516728(entry->id, entry->thickness * 0.005f, entry->thickness * 0.005f);
            func_L01_00516AA0(entry->id, 0x40, 1);
            if (entry->flags & 8) func_L01_00518670(entry->id, 1, 1);
            break;
        }
        /* The two alignments are not reset between entries, so an axis with no bit set keeps the
           previous value. */
        if (entry->align != 0) {
            if (entry->align & 1) align_x = 1;
            else if (entry->align & 2) align_x = 2;
            if (entry->align & 8) align_y = 1;
            else if (entry->align & 0x10) align_y = 2;
            func_L01_00516B90_004903F0(entry->id, align_x, align_y);
        }
        if (entry->flags & 2) func_L01_00516AA0(entry->id, 1, 0);
        if (entry->parent_id != 0) func_003E8630(entry->parent_id, entry->id);
        i++;
    }
}
/* localdecomp:end func_L01_004903F0 */

/* localdecomp:start func_L01_004906D0 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
} S_004906D0;
extern s32 D_L01_001D8D60;
extern f32 D_L01_001D8D7C;
extern f32 D_L01_001D8D80;
extern f32 D_L01_001D8D84;
extern f32 D_L01_001D8D88;
extern f32 D_L01_001D8D8C;
extern f32 D_L01_001D8D90;
__asm__(".extern D_L01_001D8D60, 4");
__asm__(".extern D_L01_001D8D7C, 4");
__asm__(".extern D_L01_001D8D80, 4");
__asm__(".extern D_L01_001D8D84, 4");
__asm__(".extern D_L01_001D8D88, 4");
__asm__(".extern D_L01_001D8D8C, 4");
__asm__(".extern D_L01_001D8D90, 4");
extern s32 func_L01_0047DAE0(void);
extern s32 *func_003B9BD0(s32);
extern void func_003B9C68(s32 *, void *);
extern void func_003BABB0(s32 *, s32, f32, f32, f32, f32, f32);
extern void func_003BABD0(s32 *, f32, f32, f32, f32);
extern void func_003BA4E0(s32 *, s32, f32, f32, f32);
extern void func_003BA358(s32 *, s32, s32, s32);
extern void func_L01_00490A50(void);

/* Sets up the options screen's list of seven rows from a descriptor, with its highlight,
   rectangle, panel style and column alignment, then fills the rows. */
void func_L01_004906D0(void) {
    S_004906D0 desc;
    s32 visible_rows;
    s32 row_count;

    visible_rows = 7;
    D_L01_001D8D60 = visible_rows;
    desc.f0 = func_L01_0047DAE0();
    desc.f4 = func_003BB118(0);
    row_count = D_L01_001D8D60;
    visible_rows = row_count < 9 ? row_count : 8;
    desc.f18 = 1.0f;
    desc.f1C = D_L01_001D8D7C;
    desc.f8 = 0x14;
    D_L01_001D8D84 = (f32)(row_count + 1) * 0.0532f / (f32)row_count;
    desc.f20 = D_L01_001D8D84;
    desc.f24 = D_L01_001D8D88;
    desc.f28 = D_L01_001D8D8C;
    desc.f2C = 1.0f;
    desc.f30 = 1.0f;
    desc.f34 = D_L01_001D8D90;
    desc.f10 = visible_rows;
    desc.f14 = 2;
    desc.fC = row_count;
    desc.f38 = desc.f28 - desc.f24 - desc.f34;
    desc.f3C = 0;
    desc.f40 = 0;
    desc.f44 = 0;
    desc.f48 = 0;
    desc.f4C = 0;
    desc.f50 = 0;
    func_003B9C68(func_003B9BD0(0), &desc);
    func_003BABB0(func_003B9BD0(0), 0, 0.5f, 0.817342f, 0.045f, 0.0425f, 0.35f);
    func_003BABD0(func_003B9BD0(0), 0.5f, 0.632204f, 0.817342f, 0.439128f);
    func_003BA4E0(func_003B9BD0(0), 1, D_L01_001D8D80, 0.00666f, 0.03f);
    func_003BA358(func_003B9BD0(0), 0, 1, 3);
    func_003BA358(func_003B9BD0(0), 1, 2, 3);
    func_L01_00490A50();
}
/* localdecomp:end func_L01_004906D0 */
