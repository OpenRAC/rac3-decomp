#include "common.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x5628 - 0x4958];
    u8 fX[1];
} S_func_00496AB0;
typedef struct O_49A988 O_49A988;
typedef struct { u8 p0[0xC]; void (*fn)(O_49A988 *); } VT_49A988;
struct O_49A988 { s32 w0; VT_49A988 *vt; };
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
} E_496DC0;
typedef struct {
    s32 id;
    s32 pad[3];
} Ent_497BC8;
typedef struct { s32 a; s32 b; s32 c; s32 d; } Ent_00497C30;

/* localdecomp:start func_L01_0049A010 */
/* from the matched twin func_L01_0049E710 (L01_0049E710.c) */
typedef struct {
    s32 element_id;
    s32 parent_id;
    s32 type;
    s32 colour;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    s32 align;
    s32 content;
    f32 f28;
    s32 flags;
} E_0049A010;
extern s32 func_L01_00518D40_0049A010(s32);
extern void func_L01_00518590(s32, s32, s32);
extern void func_L01_00516470(s32, f32, f32);
extern void func_L01_00517538(s32, f32, f32);
extern void func_003E8EF0(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E9138(s32, s32, f32, f32, f32, f32, s32);
extern s32 func_003E9270(s32, s32, f32, f32, f32, f32, f32, f32);
extern void func_003E90B8(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void func_003E9358(s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_L01_00516818(s32, f32);
extern void func_L01_00516728(s32, f32, f32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern void func_L01_00518670(s32, s32, s32);
extern void func_L01_00516B90(s32, s32, s32);
extern s32 func_003E8630(s32, s32);
extern s32 func_00381FF0(s32);

/* Creates the GUI elements described by a table ending in id 0: containers, models, sprites,
   outlines, shadowed texts and text boxes, with optional alignment, hiding and parent for each. */
void func_L01_0049A010(E_0049A010 *table) {
    s32 align_x = 3;
    s32 align_y = 3;
    s32 i = 0;
    E_0049A010 *entry;

    while (table[i].element_id != 0) {
        entry = &table[i];
        switch (entry->type) {
        case 0:
            func_L01_00518D40_0049A010(entry->element_id);
            if (entry->flags & 1) {
                func_L01_00518590(entry->element_id, 1, 1);
                func_L01_00516470(entry->element_id, entry->x, entry->y);
                func_L01_00517538(entry->element_id, entry->width, entry->height);
            }
            break;
        case 1:
            func_003E8EF0(entry->element_id, entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 0.0f);
            break;
        case 2:
            func_003E9138(entry->element_id, entry->colour, entry->x, entry->y, entry->width, entry->height, entry->content);
            break;
        case 3:
            func_003E9270(entry->element_id, entry->colour, entry->x, entry->y, entry->width, entry->height, entry->f28, entry->f28);
            break;
        case 4:
            func_003E90B8(entry->element_id, (entry->flags & 4) ? func_00381FF0(entry->content) : entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 0.005f, 0.005f);
            break;
        case 5:
            func_003E9358(entry->element_id, (entry->flags & 4) ? func_00381FF0(entry->content) : entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 1.0f);
            func_L01_00516818(entry->element_id, entry->f28);
            func_L01_00516728(entry->element_id, entry->f28 * 0.005f, entry->f28 * 0.005f);
            func_L01_00516AA0(entry->element_id, 0x40, 1);
            if (entry->flags & 8) func_L01_00518670(entry->element_id, 1, 1);
            break;
        }
        /* The alignments carry over to later entries that set only one of them. */
        if (entry->align != 0) {
            if (entry->align & 1) align_x = 1;
            else if (entry->align & 2) align_x = 2;
            if (entry->align & 8) align_y = 1;
            else if (entry->align & 0x10) align_y = 2;
            func_L01_00516B90(entry->element_id, align_x, align_y);
        }
        if (entry->flags & 2) func_L01_00516AA0(entry->element_id, 1, 0);
        if (entry->parent_id != 0) func_003E8630(entry->parent_id, entry->element_id);
        i++;
    }
}
/* localdecomp:end func_L01_0049A010 */
