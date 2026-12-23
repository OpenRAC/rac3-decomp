#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 *func_003E5CD0(s32 *);
extern s32 func_003E5E58();
extern s32 func_003E5CB0();
/* --- end of declarations from other files --- */

typedef int u128_3E0190 __attribute__((mode(TI)));
typedef struct { u128_3E0190 q0; f32 f10; f32 f14; f32 f18; f32 f1C; } P_3E0190;
typedef struct { u8 pad[0x38]; s32 f38; u8 pad2[0x28]; u8 *f64; } G_3E0190;
typedef struct { u8 pad[0xB0]; f32 fB0; } H_3E0190;
typedef struct { f32 v[4]; } V4_3E0190;
typedef struct { V4_3E0190 v0; u8 pad[0x370]; f32 f380[4]; f32 f390[4]; f32 f3A0[4]; } M_3E0190;
extern G_3E0190 D_00225700;
extern H_3E0190 D_00225900;
extern M_3E0190 D_00222480;
extern u8 D_002224A0[];
extern f32 D_001D5BC8;
extern f32 D_001D5BCC;
extern void func_003877A0();
extern void func_12FF40(f32 *);
extern void func_130088(f32 *, f32 *, f32);
extern void func_130130(f32 *, f32 *, f32);
extern void func_12FFE0(f32 *, f32 *, f32);
extern void func_0038D348(void *, void *, f32);
extern void func_003850A8(s32);

LINKER_REMNANT("asm/boot_elf/remnants", func_003E5C60);

/* localdecomp:start func_003E5C78 */
/* Clamps *p to the range lo to hi. */
void func_003E5C78(f32 *value, f32 lo, f32 hi) {
    *value = (*value < lo) ? lo : *value;
    *value = (hi < *value) ? hi : *value;
}
/* localdecomp:end func_003E5C78 */

/* localdecomp:start func_003E5CB0 */
extern s32 func_003E6730();
 
/* Returns 1 if the context already has an element with the id passed through in the second
   argument register, else 0. */
s32 func_003E5CB0(void **context) {
    return func_003E6730(context) != 0;
}
/* localdecomp:end func_003E5CB0 */

/* localdecomp:start func_003E5CD0 */
/* Clears the word at p and returns p. */
s32 *func_003E5CD0(s32 *ref) {
    *ref = 0;
    return ref;
}
/* localdecomp:end func_003E5CD0 */

/* localdecomp:start func_003E5CE0 */
typedef struct { u8 p0[0x50]; s32 *arr[35]; u8 pad[0x41DC - 0xDC]; } O_3E03D8;
extern O_3E03D8 D_00306E00_003E5CE0[];
extern O_3E03D8 D_0031B74C[];
extern s32 func_003E74D0();
/* Exit handler: walks the four GUI contexts from last to first and releases every element
   reference held in their 35 slots. */
void func_003E5CE0(void) {
    O_3E03D8 *contexts = D_00306E00_003E5CE0;
    O_3E03D8 *context;
    s32 **slot;
    if (contexts != 0) {
        context = D_0031B74C;
        if (context != contexts) {
            do {
                context--;
                if (context->arr != 0) {
                    slot = context->arr + 35;
                    if (context->arr != slot) {
                        do {
                            slot--;
                            if (*slot) func_003E74D0(*slot);
                            *slot = 0;
                        } while (context->arr != slot);
                    }
                }
            } while (context != D_00306E00_003E5CE0);
        }
    }
}
/* localdecomp:end func_003E5CE0 */

/* localdecomp:start func_003E5D80 */
extern u8 D_00306E00[];
extern s32 D_001DA878;
extern void *func_003E6A28();
extern s32 func_116FD0();
extern void func_003E5CE0();
/* Returns GUI context number index of the four static ones (0x41DC bytes each). On first use
   clears their slots, constructs their two hash tables and registers the exit handler. */
void *func_003E5D80(s32 index) {
    u8 *context;
    s32 *slot;
    s32 contexts_left, i;
    if (D_001DA878 == 0) {
        context = D_00306E00;
        contexts_left = 4;
        do {
            slot = (s32 *)(context + 0x50);
            for (i = 0x22; i != -1; i--) *slot++ = 0;
            func_003E6A28(context + 0x1C4);
            func_003E6A28(context + 0x21CC);
            context += 0x41DC;
            contexts_left--;
        } while (contexts_left != -1);
        D_001DA878 = 1;
        func_116FD0(func_003E5CE0);
    }
    return D_00306E00 + index * 0x41DC;
}
/* localdecomp:end func_003E5D80 */

/* localdecomp:start func_003E5E58 */
typedef struct { u8 b[16]; } B16_003E0550;
typedef struct { B16_003E0550 hdr; s32 a[16]; s32 b[16]; u8 p90[0x4C]; s32 c[16]; s32 d[16]; s32 e[16]; u8 f[16]; u8 g[16]; s32 f1BC; u32 f1C0; u8 p1C4[0x41D4 - 0x1C4]; s32 f41D4; s32 f41D8; } O_003E0550;
extern void func_003E6238();
/* Binds *context_ref to static GUI context number index (0-4), clears its slot and screen
   tables, records its index and resets it. Returns 0 for an index of 5 or more. The 16-byte
   header is copied from an unset local before the reset overwrites it. */
s32 func_003E5E58(O_003E0550 **context_ref, u32 index) {
    B16_003E0550 header;
    s32 i;
    if (index < 5) {
        *context_ref = func_003E5D80(index);
        (*context_ref)->hdr = header;
        for (i = 0; i < 16; i++) (*context_ref)->a[i] = 0;
        for (i = 0; i < 16; i++) *(s32 *)((u8 *)(*context_ref) + i * 4 + 0x50) = 0;
        for (i = 0; i < 16; i++) {
            (*context_ref)->c[i] = 0;
            (*context_ref)->d[i] = 0;
            (*context_ref)->e[i] = 0;
            (*context_ref)->f[i] = 0;
            (*context_ref)->g[i] = 0;
        }
        (*context_ref)->f1BC = 0;
        (*context_ref)->f1C0 = 0;
        (*context_ref)->f41D4 = 0;
        (*context_ref)->f1C0 = index;
        (*context_ref)->f41D8 = 0;
        func_003E6238(context_ref);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003E5E58 */

/* localdecomp:start func_003E5F88 */
/* Returns the context's own index (+0x1C0). */
s32 func_003E5F88(void **context_ref) {
    return *(s32 *)((u8 *)*context_ref + 0x1C0);
}
/* localdecomp:end func_003E5F88 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E5F98);

/* localdecomp:start func_003E5FA8 */
typedef struct { u8 pad[0x10]; s32 a[16]; } S_3E06A0;
/* Clears the 16 words at +0x10 of the context. */
void func_003E5FA8(S_3E06A0 **context_ref) {
    s32 i;
    for (i = 0; i < 16; i++) (*context_ref)->a[i] = 0;
}
/* localdecomp:end func_003E5FA8 */

/* localdecomp:start func_003E5FD8 */
extern void func_003E7398(void *);

/* Empties the context's 16 screen places: resets the state of each running screen, then clears
   the running, queued and drawn entries and the two per-place flag bytes. */
void func_003E5FD8(s32 *context_ref) {
    s32 offset;
    s32 screen;
    s32 i;
    void *byte_base;

    i = 0;
    do {
        offset = i * 4;
        screen = (*(s32 *)((u8 *)((*context_ref + offset)) + 0xDC));
        if (screen != 0) {
            func_003E7398(screen);
        }
        (*(s32 *)((u8 *)((*context_ref + offset)) + 0xDC)) = 0;
        (*(s32 *)((u8 *)((*context_ref + offset)) + 0x11C)) = 0;
        (*(s32 *)((u8 *)((*context_ref + offset)) + 0x15C)) = 0;
        (*(s8 *)((u8 *)((*context_ref + i)) + 0x1AC)) = 0;
        byte_base = *context_ref + i;
        i += 1;
        (*(s8 *)((u8 *)(byte_base) + 0x19C)) = 0;
    } while (i < 0x10);
}
/* localdecomp:end func_003E5FD8 */

/* localdecomp:start func_003E6078 */
/* Returns the index of the screen place currently being run (+0x1BC), -1 when none is. */
s32 func_003E6078(void **context_ref) {
    return *(s32 *)((u8 *)*context_ref + 0x1BC);
}
/* localdecomp:end func_003E6078 */

/* localdecomp:start func_003E6088 */
typedef struct { u8 pad[0xDC]; s32 arr[1]; } S_3E0780;
 
/* Returns the running screen in place i of the context. */
s32 func_003E6088(S_3E0780 **context_ref, s32 place) {
    return (*context_ref)->arr[place];
}
/* localdecomp:end func_003E6088 */
