#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 *func_003E5918(s32 *);
extern s32 func_003E5AA0();
extern s32 func_003E58F8();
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
extern void func_003873C0();
extern void func_12FF40(f32 *);
extern void func_130088(f32 *, f32 *, f32);
extern void func_130130(f32 *, f32 *, f32);
extern void func_12FFE0(f32 *, f32 *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_00384CC8(s32);

LINKER_REMNANT("asm/remnants", func_003E58A8);

/* localdecomp:start func_003E58C0 */
/* Clamps *p to the range lo to hi. */
void func_003E58C0(f32 *value, f32 lo, f32 hi) {
    *value = (*value < lo) ? lo : *value;
    *value = (hi < *value) ? hi : *value;
}
/* localdecomp:end func_003E58C0 */

/* localdecomp:start func_003E58F8 */
extern s32 func_003E6378();
 
/* Returns 1 when the GUI page has an element with the given id (the id is passed through to
   func_003E6378). */
s32 func_003E58F8(void **page) {
    return func_003E6378(page) != 0;
}
/* localdecomp:end func_003E58F8 */

/* localdecomp:start func_003E5918 */
/* Sets *p to 0 and returns p; probably a null-initializing constructor for a handle. */
s32 *func_003E5918(s32 *handle) {
    *handle = 0;
    return handle;
}
/* localdecomp:end func_003E5918 */

/* localdecomp:start func_003E5928 */
typedef struct { u8 p0[0x50]; s32 *arr[35]; u8 pad[0x41DC - 0xDC]; } O_3E03D8;
extern O_3E03D8 D_00306E00_003E5928[];
extern O_3E03D8 D_0031B74C[];
extern s32 func_003E7118();
/* Exit handler for the five GUI pages: releases every element held in their 35 root slots, last
   page and last slot first. */
void func_003E5928(void) {
    O_3E03D8 *pages = D_00306E00_003E5928;
    O_3E03D8 *page;
    s32 **slot;
    if (pages != 0) {
        page = D_0031B74C;
        if (page != pages) {
            do {
                page--;
                if (page->arr != 0) {
                    slot = page->arr + 35;
                    if (page->arr != slot) {
                        do {
                            slot--;
                            if (*slot) func_003E7118(*slot);
                            *slot = 0;
                        } while (page->arr != slot);
                    }
                }
            } while (page != D_00306E00_003E5928);
        }
    }
}
/* localdecomp:end func_003E5928 */

/* localdecomp:start func_003E59C8 */
extern u8 D_00306E00[];
extern s32 D_001DA878;
extern void *func_003E6670();
extern s32 func_116FD0();
extern void func_003E5928();
/* Returns GUI page idx, constructing all five pages (empty root slots and element tables) and
   registering their exit handler on first use. */
void *func_003E59C8(s32 index) {
    u8 *page;
    s32 *slot;
    s32 n, j;
    if (D_001DA878 == 0) {
        page = D_00306E00;
        n = 4;
        do {
            slot = (s32 *)(page + 0x50);
            for (j = 0x22; j != -1; j--) *slot++ = 0;
            func_003E6670(page + 0x1C4);
            func_003E6670(page + 0x21CC);
            page += 0x41DC;
            n--;
        } while (n != -1);
        D_001DA878 = 1;
        func_116FD0(func_003E5928);
    }
    return D_00306E00 + index * 0x41DC;
}
/* localdecomp:end func_003E59C8 */

/* localdecomp:start func_003E5AA0 */
typedef struct { u8 b[16]; } B16_003E0550;
typedef struct { B16_003E0550 hdr; s32 a[16]; s32 b[16]; u8 p90[0x4C]; s32 c[16]; s32 d[16]; s32 e[16]; u8 f[16]; u8 g[16]; s32 f1BC; u32 f1C0; u8 p1C4[0x41D4 - 0x1C4]; s32 f41D4; s32 f41D8; } O_003E0550;
extern void func_003E5E80();
/* Initializes GUI page number mode (below 5) and stores it in *o: clears its slots and screen
   tables, records its index and resets it. Returns 1, or 0 for a bad index. */
s32 func_003E5AA0(O_003E0550 **page, u32 index) {
    B16_003E0550 tmp;
    s32 i;
    if (index < 5) {
        *page = func_003E59C8(index);
        (*page)->hdr = tmp;
        for (i = 0; i < 16; i++) (*page)->a[i] = 0;
        for (i = 0; i < 16; i++) *(s32 *)((u8 *)(*page) + i * 4 + 0x50) = 0;
        for (i = 0; i < 16; i++) {
            (*page)->c[i] = 0;
            (*page)->d[i] = 0;
            (*page)->e[i] = 0;
            (*page)->f[i] = 0;
            (*page)->g[i] = 0;
        }
        (*page)->f1BC = 0;
        (*page)->f1C0 = 0;
        (*page)->f41D4 = 0;
        (*page)->f1C0 = index;
        (*page)->f41D8 = 0;
        func_003E5E80(page);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003E5AA0 */

/* localdecomp:start func_003E5BD0 */
/* Returns the page's index (+0x1C0). */
s32 func_003E5BD0(void **page) {
    return *(s32 *)((u8 *)*page + 0x1C0);
}
/* localdecomp:end func_003E5BD0 */

LINKER_REMNANT("asm/remnants", func_003E5BE0);

/* localdecomp:start func_003E5BF0 */
typedef struct { u8 pad[0x10]; s32 a[16]; } S_3E06A0;
/* Zeroes the 16 words at +0x10 of the page. */
void func_003E5BF0(S_3E06A0 **page) {
    s32 i;
    for (i = 0; i < 16; i++) (*page)->a[i] = 0;
}
/* localdecomp:end func_003E5BF0 */

/* localdecomp:start func_003E5C20 */
extern void func_003E6FE0(void *);

/* Empties all 16 screen places of the page: marks each running screen stopped, then clears the
   current, pending and close-request entries of the place. */
void func_003E5C20(s32 *page) {
    s32 offset;
    s32 screen;
    s32 i;
    void *base;

    i = 0;
    do {
        offset = i * 4;
        screen = (*(s32 *)((u8 *)((*page + offset)) + 0xDC));
        if (screen != 0) {
            func_003E6FE0(screen);
        }
        (*(s32 *)((u8 *)((*page + offset)) + 0xDC)) = 0;
        (*(s32 *)((u8 *)((*page + offset)) + 0x11C)) = 0;
        (*(s32 *)((u8 *)((*page + offset)) + 0x15C)) = 0;
        (*(s8 *)((u8 *)((*page + i)) + 0x1AC)) = 0;
        base = *page + i;
        i += 1;
        (*(s8 *)((u8 *)(base) + 0x19C)) = 0;
    } while (i < 0x10);
}
/* localdecomp:end func_003E5C20 */

/* localdecomp:start func_003E5CC0 */
/* Returns the screen place currently being run (+0x1BC), or -1 outside the page's update and
   draw. */
s32 func_003E5CC0(void **page) {
    return *(s32 *)((u8 *)*page + 0x1BC);
}
/* localdecomp:end func_003E5CC0 */

/* localdecomp:start func_003E5CD0 */
typedef struct { u8 pad[0xDC]; s32 arr[1]; } S_3E0780;
 
/* Returns the screen running in place i of the page. */
s32 func_003E5CD0(S_3E0780 **page, s32 place) {
    return (*page)->arr[place];
}
/* localdecomp:end func_003E5CD0 */
