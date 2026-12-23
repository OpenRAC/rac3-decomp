#include "common.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6F78 - 0x4958];
    u8 f6F78[1];
} S_499898;
typedef struct Obj Obj;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj *);
} ObjVt;
struct Obj {
    s32 pad;
    ObjVt *vt;
};
typedef struct { s32 w0; s32 w4; s32 w8; s32 *list; s32 state; u8 flag; u8 pad15[3]; } E_4999A0;

/* localdecomp:start func_L01_0049CF68 */
extern void func_L01_0047DAD0(s32);
extern s32 func_L01_0047EBE0(void);
extern void func_L01_00517748(s32);
extern s32 func_L01_0049C630(void);
extern void func_L01_00516090_0049CF68(s32);
/* Leaves the menu titled with text 0x1C3 through the pause menu's exit screen, after storing 8
   with func_L01_0047DAD0. */
void func_L01_0049CF68(void) {
    func_L01_0047DAD0(8);
    func_L01_00517748(func_L01_0047EBE0());
    func_L01_00516090_0049CF68(func_L01_0049C630());
}
/* localdecomp:end func_L01_0049CF68 */

/* localdecomp:start func_L01_0049CFA8 */
__asm__(".extern D_L01_001D9474, 4");
__asm__(".extern D_L01_001D9478, 4");
extern s32 D_L01_001D9474;
extern s32 D_L01_001D9478;
extern u8 D_L01_001EA7C0_0049CFA8[];
extern E_4999A0 D_L01_002EC368[];
extern s32 func_003B9BD0(s32);
extern s32 func_003B9C58(s32);
extern s32 func_00392B20(u8 *, s32);
/* Activates the selected row of the menu titled with text 0x1C3, if it is unlocked: queues its
   one entry (type 0) or its zero-terminated list of entries (type 1), remembers the list
   position and leaves the menu. */
void func_L01_0049CFA8(void) {
    s32 i = 0;
    s32 row_type;
    if (D_L01_002EC368[D_L01_001D9478].flag != 0) {
        row_type = D_L01_002EC368[D_L01_001D9478].state;
        if (row_type != 1) {
            if (row_type < 2) {
                if (row_type == 0) {
                    D_L01_001D9474 = func_003B9C58(func_003B9BD0(0));
                    func_00392B20(D_L01_001EA7C0_0049CFA8, (s32)D_L01_002EC368[D_L01_001D9478].list);
                    func_L01_0049CF68();
                }
            }
        } else {
            D_L01_001D9474 = func_003B9C58(func_003B9BD0(0));
            if (D_L01_002EC368[D_L01_001D9478].list[0] != 0) {
                do {
                    func_00392B20(D_L01_001EA7C0_0049CFA8, D_L01_002EC368[D_L01_001D9478].list[i]);
                    i++;
                } while (D_L01_002EC368[D_L01_001D9478].list[i] != 0);
            }
            func_L01_0049CF68();
        }
    }
}
/* localdecomp:end func_L01_0049CFA8 */

/* localdecomp:start func_L01_0049D0F8 */
__asm__(".extern D_L01_001D947C, 4");
__asm__(".extern D_L01_001D9480, 4");
extern S_499898 D_00160C40[];
extern void *D_L01_001D947C;
extern void *D_L01_001D9480;
extern void *func_003BB3A8(s32);
extern void *func_003B42F8(s32);
extern s32 func_003B4528(void *, s32, s32, s32, s32);
/* Takes two pooled buffers and gives them, with the level's disc table, to image loader 1. */
void func_L01_0049D0F8(void) {
    D_L01_001D947C = func_003BB3A8(0);
    D_L01_001D9480 = func_003BB3A8(0);
    func_003B4528(func_003B42F8(1), (s32)D_L01_001D947C, (s32)D_L01_001D9480, D_00160C40->f4954, (s32)D_00160C40->f6F78);
}
/* localdecomp:end func_L01_0049D0F8 */

/* localdecomp:start func_L01_0049D150 */
extern void *func_003B42F8(s32);
extern void *D_L01_001D9480;
extern void *D_L01_001D947C;

extern void func_003BB468(s32);

/* Shuts down image loader 1 and returns its two buffers to the pool. */
void func_L01_0049D150(void) {
    Obj *loader = ((Obj * (*)(s32))func_003B42F8)(1);
    loader->vt->fn(loader);
    func_003BB468((*(s32 *)&D_L01_001D947C));
    func_003BB468((*(s32 *)&D_L01_001D9480));
}
/* localdecomp:end func_L01_0049D150 */

/* localdecomp:start func_L01_0049D190 */
typedef struct { u8 pad0[0x1C4]; u32 w1C4; } S_0049D190;
extern S_0049D190 *D_001D52FC_0049D190;
extern void func_L01_0049CFA8(void);
extern s32 func_L01_0049B550(void);
extern void func_L01_00517748(s32);
extern void func_L01_00516090_0049D190(void *);

/* Input handling of the menu titled with text 0x1C3: cross activates the selected row; triangle,
   select or start goes to the screen from func_L01_0049B550. */
void func_L01_0049D190(void *screen) {
    if (D_001D52FC_0049D190->w1C4 & 0x40) {
        func_L01_0049CFA8();
    }
    if (D_001D52FC_0049D190->w1C4 & 0x910) {
        func_L01_00517748(func_L01_0049B550());
        func_L01_00516090_0049D190(screen);
    }
}
/* localdecomp:end func_L01_0049D190 */

/* localdecomp:start func_L01_0049D200 */
__asm__(".extern D_L01_001D946C, 4");
__asm__(".extern D_L01_001D9478, 4");
__asm__(".extern D_L01_001D9468, 4");
__asm__(".extern D_L01_001D94B4, 4");
extern s32 D_L01_001D946C;
extern s32 D_L01_001D9478;
extern s32 D_L01_001D9468;
extern s32 D_L01_001D94B4;
extern s32 D_L01_002EC1D8[];
extern E_4999A0 D_L01_002EC368[];
extern s32 func_003B9BD0(s32);
extern s32 func_003B9C58(s32);
extern s32 func_00381FF0(s32);
extern s32 func_L01_00516FD8(s32, s32);
extern void func_L01_00517190(s32, s32);
extern void func_L01_00516D60(s32, s32);
/* Follows the list selection: shows the selected row's label at once and, after it has stayed
   selected for 30 frames, shows its picture. */
void func_L01_0049D200(void) {
    s32 *row_of_list_line;
    if (D_L01_001D946C != 0) {
        row_of_list_line = D_L01_002EC1D8;
        D_L01_001D9478 = row_of_list_line[func_003B9C58(func_003B9BD0(0))];
    }
    if (D_L01_001D9478 < 0) {
        return;
    }
    if (D_L01_001D9468 != D_L01_001D9478) {
        func_L01_00516FD8(0x4E0006, func_00381FF0(((E_4999A0 *)(D_L01_001D9478 * 24 + (s32)D_L01_002EC368))->w0));
        D_L01_001D94B4 = 30;
    }
    if (D_L01_001D94B4 != 0 && --D_L01_001D94B4 == 0) {
        func_L01_00517190(0x4E0003, D_L01_002EC368[D_L01_001D9478].w8 + 1);
        func_L01_00516D60(0x4E0003, 1);
    }
    D_L01_001D9468 = D_L01_001D9478;
}
/* localdecomp:end func_L01_0049D200 */

/* localdecomp:start func_L01_0049D2E8 */
typedef struct { s32 buffer_size; s32 cell_buffer; s32 parent_id; s32 row_count; s32 visible_rows; s32 column_count; f32 text_scale; f32 top_y; f32 row_spacing; f32 column_x[4]; f32 a34[4]; f32 a44[4]; } S_0049D2E8;
__asm__(".extern D_L01_001D946C, 4");
extern s32 D_L01_001D946C;
extern s32 D_L01_002EC1D8[];
extern E_4999A0 D_L01_002EC368[];
extern char D_L01_001D94B8[];
extern s32 func_L01_0047DAE0(void);
extern s32 func_003BB118(s32);
extern s32 func_003B9BD0(s32);
extern s32 func_003B9C68();
extern void func_003BABB0(void *, f32, f32, f32, f32, f32, s32);
extern void func_003BABD0(void *, f32, f32, f32, f32);
extern void func_003BA4E0(void *, s32, f32, f32, f32);
extern s32 func_003B9E30(void *, s32, s32);
extern s32 func_00381FF0(s32);
extern void func_11B2E8();

/* Counts the unlocked rows and, if there are any, creates the list widget with one line per
   unlocked row, recording which table row each line stands for. */
void func_L01_0049D2E8(void) {
    S_0049D2E8 desc;
    s32 row_count = 0;
    s32 line_count = 0;
    s32 row;
    f32 center_x = 0.500369f;
    f32 list_width = 0.816536f;
    f32 top_y = 0.572f;
    f32 row_spacing = 0.06356f;

    D_L01_001D946C = 0;
    for (; D_L01_002EC368[row_count].w0 > 0; row_count++) {
        if (D_L01_002EC368[row_count].flag) {
            D_L01_001D946C++;
        }
    }
    if (D_L01_001D946C == 0) {
        return;
    }
    desc.buffer_size = func_L01_0047DAE0();
    desc.cell_buffer = func_003BB118(0);
    desc.parent_id = 0x14;
    desc.row_count = D_L01_001D946C;
    desc.visible_rows = D_L01_001D946C < 6 ? D_L01_001D946C : 5;
    desc.column_count = 1;
    desc.text_scale = 1.0f;
    desc.top_y = top_y;
    desc.row_spacing = row_spacing;
    desc.column_x[0] = 0.5f;
    desc.column_x[1] = 1.0f;
    desc.column_x[2] = 1.0f;
    desc.column_x[3] = 1.0f;
    desc.a34[0] = 0.795206f;
    desc.a34[1] = 0.0f;
    desc.a34[2] = 0.0f;
    desc.a34[3] = 0.0f;
    desc.a44[0] = 0.0f;
    desc.a44[1] = 0.0f;
    desc.a44[2] = 0.0f;
    desc.a44[3] = 0.0f;
    func_003B9C68(func_003B9BD0(0), &desc);
    func_003BABB0(func_003B9BD0(0), center_x, list_width, 0.045f, 0.0425f, 0.35f, 0);
    func_003BABD0(func_003B9BD0(0), center_x, 0.698703f, list_width, 0.314706f);
    func_003BA4E0(func_003B9BD0(0), 1, 0.033f, 0.00666f, 0.03f);
    for (row = 0; row < row_count; row++) {
        if (D_L01_002EC368[row].flag) {
            D_L01_002EC1D8[line_count] = row;
            func_11B2E8(func_003B9E30(func_003B9BD0(0), 0, line_count++), D_L01_001D94B8, func_00381FF0(D_L01_002EC368[row].w0));
        }
    }
}
/* localdecomp:end func_L01_0049D2E8 */

/* localdecomp:start func_L01_0049D590 */
__asm__(".extern D_L01_001E0C30, 4");
__asm__(".extern D_L01_001E0C18, 8");
extern s32 func_L01_0049D590(void);

extern s32 func_003E6FA0(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 D_L01_001E0C30;
extern s32 D_L01_001E0C18[2];
extern void func_L01_0049D5E8();
extern void func_L01_0049DAB8();
extern void func_L01_0049D9E8();
extern void func_L01_0049DAF0_0049D590(void);
extern void func_L01_0049DB10_0049D590();
/* Returns the screen record of the menu titled with text 0x1C4, constructing it with its enter,
   exit, update, pre-draw and post-draw callbacks on first use. */
s32 func_L01_0049D590(void) {
    if (D_L01_001E0C30 == 0) {
        func_003E6FA0(D_L01_001E0C18, (s32)func_L01_0049D5E8, (s32)func_L01_0049DAB8, (s32)func_L01_0049D9E8, (s32)func_L01_0049DAF0_0049D590, (s32)func_L01_0049DB10_0049D590);
        D_L01_001E0C30 = 1;
    }
    return (s32)D_L01_001E0C18;
}
/* localdecomp:end func_L01_0049D590 */
