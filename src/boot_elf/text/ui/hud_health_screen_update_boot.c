#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003E5898(s32);
extern void func_003E5428(f32 *, f32);
extern s32 func_003E5448(s32);
extern s32 func_003E55B0(s32);
extern s32 func_003E5718(s32);
/* --- end of declarations from other files --- */

/* declarations of 3E50C8.c's earlier functions */
extern s32 D_001D9550;
extern s32 func_003E7BF0(s32, s32, s32);
typedef struct { s32 x0, x4, x8, xC; } S_3DF038;
extern u8 D_001D9554;
extern S_3DF038 D_001DA938[];
extern void func_003E41F8(void);
extern u8 D_001D9566;
extern s32 func_003E52E8(s32);
extern void func_003E5260();

/* localdecomp:start func_003E5260 */
extern s32 D_001D9550;
extern u8 D_001D9566;
extern void func_003E5128(s32);
extern void func_003E41F8(void);
extern void func_003E47F8(void);
extern void func_003E48C0(void);
extern s32 func_003E7BF0(s32, s32, s32);
/* Update callback of the health HUD screen: while its timer runs and it is not disabled, counts
   the timer down and refreshes the display; otherwise hides element 0x90000. */
void func_003E5260(void) {
    if (D_001D9550 != 0 && D_001D9566 == 0) {
        D_001D9550--;
        func_003E5128(0x90000);
        func_003E41F8();
        func_003E47F8();
        func_003E48C0();
    } else {
        func_003E7BF0(0x90000, 1, 0);
    }
}
/* localdecomp:end func_003E5260 */

/* localdecomp:start func_003E52C8 */
extern u8 D_001D9554;
extern s32 func_003E8960();
/* Leave callback of the health HUD screen: marks it as gone and releases GUI slot 7. */
void func_003E52C8(void) {
    D_001D9554 = 0;
    func_003E8960(7);
}
/* localdecomp:end func_003E52C8 */

/* localdecomp:start func_003E52E8 */
typedef struct { u8 b[16]; } V16_3DF9E0;
extern void func_003E4940(s32);
extern void func_003E52C8(void);
extern void func_003E5260(void);
extern s32 func_003E7358(s32 *, s32, s32, s32, s32, s32);
extern s32 D_001DA780;
extern s32 D_001DA7A0;
extern s32 D_001DA7C0;
extern s32 D_001DA7E0;
extern s32 D_001DA768[2];
extern s32 D_001DA788[2];
extern s32 D_001DA7A8[2];
extern s32 D_001DA7C8[2];
extern V16_3DF9E0 D_001D9568[];
/* Sets up the four health HUD screen records on first use (func_003E4940 on enter, then the
   leave and update callbacks above) and returns the screen at the given index of a four-entry
   table. */
s32 func_003E52E8(s32 index) {
    V16_3DF9E0 screens;
    if (D_001DA780 == 0) {
        func_003E7358(D_001DA768, (s32)func_003E4940, (s32)func_003E52C8, (s32)func_003E5260, 0, 0);
        D_001DA780 = 1;
    }
    if (D_001DA7A0 == 0) {
        func_003E7358(D_001DA788, (s32)func_003E4940, (s32)func_003E52C8, (s32)func_003E5260, 0, 0);
        D_001DA7A0 = 1;
    }
    if (D_001DA7C0 == 0) {
        func_003E7358(D_001DA7A8, (s32)func_003E4940, (s32)func_003E52C8, (s32)func_003E5260, 0, 0);
        D_001DA7C0 = 1;
    }
    if (D_001DA7E0 == 0) {
        func_003E7358(D_001DA7C8, (s32)func_003E4940, (s32)func_003E52C8, (s32)func_003E5260, 0, 0);
        D_001DA7E0 = 1;
    }
    screens = D_001D9568[0];
    return *(s32 *)(screens.b + (index << 2));
}
/* localdecomp:end func_003E52E8 */

/* localdecomp:start func_003E5428 */
/* Lowers *p to the limit if it is above it. */
void func_003E5428(f32 *value, f32 limit) {
    *value = (limit < *value) ? limit : *value;
}
/* localdecomp:end func_003E5428 */

/* localdecomp:start func_003E5448 */
extern void *func_003E6FC0();
extern s32 func_003E71A0();
extern s32 func_003E7078();
extern s32 func_003E5CB0();
extern void func_003E6700(void **, s32, s32);
extern void *func_003F2060();
extern s32 func_003F2740();
extern void func_003E7758(s32);
extern s32 func_003E7760();
/* Creates a model element (0x48 bytes, from GUI heap 1) and adds it to the current context under
   the given id. Does nothing if the id is taken; frees the element again if it cannot be added.
   Returns 1 on success. */
s32 func_003E5448(s32 id) {
    S_3DF038 *p;
    S_3DF038 *q;
    s32 created = 0;
    s32 context;
    s32 memory;
    s32 element;
    s32 bytes;
    s32 heap;
    s32 heap_for_alloc;
    q = D_001DA938;
    if (!q->x4) q = func_003E6FC0();
    context = func_003E71A0(q);
    func_003E7758(0x48);
    bytes = func_003E7760();
    if (context != 0) {
        if (func_003E5CB0(context, id) == 0) {
            p = D_001DA938;
            if (p->x4) q = p;
            else q = func_003E6FC0(p);
            heap_for_alloc = func_003E7078(q, 1);
            memory = (*(s32 (**)(s32, s32))(*(s32 *)heap_for_alloc + 8))(heap_for_alloc, bytes);
            if (memory != 0) {
                element = (s32)func_003F2060(func_003F2740(0x48, memory));
                created = ((s32 (*)())func_003E6700)(context, element, id) != 0;
                if (created == 0) {
                    (*(void (**)(s32, s32))(*(s32 *)(element + 8) + 8))(element, 2);
                    p = D_001DA938;
                    if (p->x4) q = p;
                    else q = func_003E6FC0(p);
                    heap = func_003E7078(q, 1);
                    (*(s32 (**)(s32, s32))(*(s32 *)heap + 0xC))(heap, memory);
                }
            }
        }
    }
    return created;
}
/* localdecomp:end func_003E5448 */

/* localdecomp:start func_003E55B0 */
extern void *func_003E6FC0();
extern s32 func_003E71A0();
extern s32 func_003E7078();
extern s32 func_003E5CB0();
extern void func_003E6700(void **, s32, s32);
extern void *func_003EF4C8();
extern s32 func_003F2740();
extern void func_003E7758(s32);
extern s32 func_003E7760();
/* Creates a sprite element (0x54 bytes, from GUI heap 1) and adds it to the current context
   under the given id. Does nothing if the id is taken; frees the element again if it cannot be
   added. Returns 1 on success. */
s32 func_003E55B0(s32 id) {
    S_3DF038 *p;
    S_3DF038 *q;
    s32 created = 0;
    s32 context;
    s32 memory;
    s32 element;
    s32 bytes;
    s32 heap;
    s32 heap_for_alloc;
    q = D_001DA938;
    if (!q->x4) q = func_003E6FC0();
    context = func_003E71A0(q);
    func_003E7758(0x54);
    bytes = func_003E7760();
    if (context != 0) {
        if (func_003E5CB0(context, id) == 0) {
            p = D_001DA938;
            if (p->x4) q = p;
            else q = func_003E6FC0(p);
            heap_for_alloc = func_003E7078(q, 1);
            memory = (*(s32 (**)(s32, s32))(*(s32 *)heap_for_alloc + 8))(heap_for_alloc, bytes);
            if (memory != 0) {
                element = (s32)func_003EF4C8(func_003F2740(0x54, memory));
                created = ((s32 (*)())func_003E6700)(context, element, id) != 0;
                if (created == 0) {
                    (*(void (**)(s32, s32))(*(s32 *)(element + 8) + 8))(element, 2);
                    p = D_001DA938;
                    if (p->x4) q = p;
                    else q = func_003E6FC0(p);
                    heap = func_003E7078(q, 1);
                    (*(s32 (**)(s32, s32))(*(s32 *)heap + 0xC))(heap, memory);
                }
            }
        }
    }
    return created;
}
/* localdecomp:end func_003E55B0 */

/* localdecomp:start func_003E5718 */
typedef struct { u8 pad[8]; s32 (*f8)(); s32 (*fC)(); } VT_3DFE10;
typedef struct { VT_3DFE10 *vt; } O_3DFE10;
typedef struct { u8 pad[8]; VT_3DFE10 *vt; } D_3E5718;
extern void *func_003E6FC0();
extern s32 func_003E71A0();
extern void func_003E7758(s32);
extern s32 func_003E7760(void);
extern s32 func_003E5CB0();
extern s32 func_003E7078();
extern s32 func_003F2740(s32, s32);
extern void *func_003F02D0();
extern void func_003E6700(void **, s32, s32);
/* Creates a text element (0x64 bytes, from GUI heap 1) and adds it to the current context under
   the given id. Does nothing if the id is taken; frees the element again if it cannot be added.
   Returns 1 on success. */
s32 func_003E5718(s32 id) {
    S_3DF038 *p;
    S_3DF038 *q;
    s32 context, bytes, memory, created;
    D_3E5718 *element;
    O_3DFE10 *heap;
    created = 0;
    q = D_001DA938;
    if (!q->x4) q = func_003E6FC0();
    context = func_003E71A0(q);
    func_003E7758(0x64);
    bytes = func_003E7760();
    if (context != 0) {
        if (func_003E5CB0(context, id) == 0) {
            p = D_001DA938;
            if (p->x4) q = p; else q = func_003E6FC0(p);
            heap = (O_3DFE10 *)func_003E7078(q, 1);
            memory = heap->vt->f8(heap, bytes);
            if (memory != 0) {
                element = func_003F02D0(func_003F2740(0x64, memory));
                created = ((s32 (*)())func_003E6700)(context, element, id) != 0;
                if (created == 0) {
                    ((void (*)())element->vt->f8)(element, 2);
                    p = D_001DA938;
                    if (p->x4) q = p; else q = func_003E6FC0(p);
                    heap = (O_3DFE10 *)func_003E7078(q, 1);
                    heap->vt->fC(heap, memory);
                }
            }
        }
    }
    return created;
}
/* localdecomp:end func_003E5718 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E5880);

/* localdecomp:start func_003E5898 */
extern u8 D_001D9580;
extern s32 D_001D9578;
extern s32 func_003E7BF0(s32, s32, s32);
/* If the bolt HUD is available (D_001D9580), sets its stay-on timer to the given number of
   frames and shows element 0x10000 when that is non-zero. */
void func_003E5898(s32 frames) {
    if (D_001D9580 != 0) {
        D_001D9578 = frames;
        func_003E7BF0(0x10000, 1, frames != 0);
    }
}
/* localdecomp:end func_003E5898 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E58C8);
