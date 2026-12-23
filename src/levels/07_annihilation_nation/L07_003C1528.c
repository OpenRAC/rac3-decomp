#include "common.h"

typedef struct { u8 pad0[0x68]; struct { u8 pad[4]; s32 idx; } *p68; } O_B;

/* declared by functions of L07_003C0710.c, which this file was cut from */
extern u8 *D_001DE550_sda;
extern void func_L07_003C17C0(void *);
extern void func_L07_003C0F40(u8 *);
typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    u8 pad4[0x20];
} E_003C0F40;
extern E_003C0F40 D_L07_002BC920_003C0F40[];
extern u8 D_L07_001DE554;
extern u8 D_L07_001DE555;

/* localdecomp:start func_L07_003C1528 */
/* from rac3-decomp's func_L03_0032FE70 */
extern u8 *D_001D52FC;
extern u8 D_00142CA0[];
__asm__(".extern D_001DE550_sda, 4");
__asm__(".extern D_L07_001DE554, 1");
__asm__(".extern D_L07_001DE555, 1");
extern s32 func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_003A5348(s32, s32, s32);
extern void func_003A2CD8(void *);
extern void func_L01_00516558(s32, f32 *, f32 *);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_L01_005170B8(s32, s32);

/* Handles one frame of the arena menu: up and down move the cursor in a five-row window, back
   closes the menu and confirm starts the selection. Returns 0 while browsing, 1 on closing, 2 if
   a needed item is missing, 3 on starting. */
s32 func_L07_003C1528(void) {
    u8 *moby;
    u8 *vars;
    s32 result;
    u32 buttons;
    s32 row_element;
    f32 phase;
    f32 blend;
    f32 next_phase;
    f32 row_pos[2];

    moby = D_001DE550_sda;
    vars = *(u8 **)(moby + 0x68);
    result = 0;
    func_L01_00452560(0, 5, 0, 1, 0, 0, 0);
    buttons = *(u32 *)(D_001D52FC + 0x1C4);
    if (buttons & 0x1000) {
        if (D_L07_001DE554 != 0) {
            func_003A5348(3, 0, 0);
            D_L07_001DE554 = D_L07_001DE554 - 1;
            if (D_L07_001DE554 < D_L07_001DE555) {
                D_L07_001DE555 = D_L07_001DE555 - 1;
            }
            func_L07_003C17C0(moby);
        }
        func_003A2CD8(D_001D52FC);
    } else if (buttons & 0x4000) {
        if (D_L07_001DE554 < vars[0x39] + vars[0x3A] - 1) {
            func_003A5348(3, 0, 0);
            D_L07_001DE554 = D_L07_001DE554 + 1;
            if (D_L07_001DE554 - D_L07_001DE555 >= 5) {
                D_L07_001DE555 = D_L07_001DE555 + 1;
            }
            func_L07_003C17C0(moby);
        }
        func_003A2CD8(D_001D52FC);
    } else if (buttons & 0x10) {
        result = 1;
        func_L07_003C0D00((s32)moby);
        func_003A2CD8(D_001D52FC);
    } else if (buttons & 0x40) {
        E_003C0F40 *entry = &D_L07_002BC920_003C0F40[vars[0x38]];
        if (entry->b0 == 0) {
            s32 item = func_L07_00334A70(entry->h2);
            if (item != -1 && D_00142CA0[item] == 0) {
                func_003A5348(5, 0, 0);
                return 2;
            }
        }
        func_003A5348(4, 0, 0);
        func_L07_003C0F40(moby);
        func_003A2CD8(D_001D52FC);
        result = 3;
    }
    next_phase = *(f32 *)(vars + 0x28) + 0.060000002f;
    *(f32 *)(vars + 0x28) = next_phase;
    if (2.0f < next_phase) {
        *(f32 *)(vars + 0x28) = next_phase - 2.0f;
    }
    row_element = 0x470024 + (D_L07_001DE554 - D_L07_001DE555);
    func_L01_00516558(row_element, &row_pos[0], &row_pos[1]);
    func_L01_00516470(0x470023, row_pos[0], row_pos[1]);
    phase = *(f32 *)(vars + 0x28);
    blend = (phase <= 1.0f) ? phase : 2.0f - phase;
    func_L01_005170B8(row_element, func_0038DBD8(0x66D6EEFA, 0x80FFFFFF, blend));
    return result;
}
/* localdecomp:end func_L07_003C1528 */

/* localdecomp:start func_L07_003C17C0 */
typedef struct { u8 kind; u8 pad; s16 id; u8 pad4[0x10]; s32 name, desc; u8 tail[8]; } Entry_3C17C0;
typedef struct { u8 pad[0x68]; u8 *state; } Object_3C17C0;
extern Entry_3C17C0 D_L07_002BC920_003C17C0[];
extern u8 D_001426E0[];
typedef struct { u8 pad[0x20]; s32 f20; s32 f24; u8 pad28[0x10]; u8 b38; } St_3C17C0;
extern u8 D_L07_001DE590[];
extern u8 D_L07_001E1708[] __attribute__((section(".sdata")));
extern u8 D_L07_001E1710[] __attribute__((section(".sdata")));
extern void func_L07_003C19C8();
extern s32 func_L07_003C1B88(s32);
extern s32 func_L07_003C1C08(s32);
extern s32 func_00381FF0(s32);
extern void func_L01_00516FD8(s32, void *);
extern s32 func_0011B2E8(void *, void *, ...);
extern s32 func_L07_003C1360(s32);
extern void func_L07_00334878(s32, s32 *, s32 *, s32 *);
extern void func_L01_00516AA0(s32, s32, s32);
extern void func_L01_00517190(s32, s32);
/* Redraws the arena menu: lists the open then the completed challenges, and shows the selected
   one's name, description, win count, prize, up to three icons and number. */
void func_L07_003C17C0(void *moby_ptr) {
    u8 *moby = moby_ptr;
    s32 icons[3];
    s32 count;
    St_3C17C0 *vars;
    Entry_3C17C0 *entry;
    s32 text_id;
    s32 i;
    s32 icon_element;
    count = 0;
    vars = (St_3C17C0 *)((Object_3C17C0 *)moby)->state;
    func_L07_003C19C8(moby, vars->f24, &count, 0x8066CCFF);
    func_L07_003C19C8(moby, vars->f20, &count, 0x80808080);
    entry = &D_L07_002BC920_003C17C0[vars->b38];
    text_id = func_L07_003C1B88(vars->b38);
    if (text_id == -1) {
        func_L01_00516FD8(0x47000F, (void *)func_00381FF0(entry->name));
    } else {
        func_L01_00516FD8(0x47000F, (void *)func_00381FF0(text_id));
    }
    text_id = func_L07_003C1C08(vars->b38);
    if (text_id == -1) {
        func_L01_00516FD8(0x470012, (void *)func_00381FF0(entry->desc));
    } else {
        func_L01_00516FD8(0x470012, (void *)func_00381FF0(text_id));
    }
    func_0011B2E8(D_L07_001E1708, D_L07_001DE590, D_001426E0[vars->b38 + 0x8E]);
    text_id = func_L07_003C1360(vars->b38);
    func_0011B2E8(D_L07_001E1710, D_L07_001DE590, text_id);
    if (entry->kind == 0) {
        func_L07_00334878(entry->id, &icons[0], &icons[1], &icons[2]);
    } else {
        icons[2] = 0;
        icons[1] = 0;
        icons[0] = 0;
    }
    icon_element = 0x470014;
    for (i = 0; i < 3; i++) {
        if (icons[i] == 0) {
            func_L01_00516AA0(icon_element, 1, 0);
        } else {
            func_L01_00516AA0(icon_element, 1, 1);
            func_L01_00517190(icon_element, icons[i]);
        }
        icon_element++;
    }
    func_L01_00517190(0x47001C, vars->b38 + 10);
}
/* localdecomp:end func_L07_003C17C0 */
