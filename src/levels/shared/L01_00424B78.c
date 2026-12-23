#include "common.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 p0[0xC];
    void *buf;
    s32 used;
    u8 p14[0x1C];
} E_421DE0;
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 f12;
    s128 q16;
} C_421DE0;
typedef struct {
    u8 b[1024];
} B_421DE0;
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    s128 q10;
} S_421F08r;
typedef struct {
    u8 pad0[0xC];
    void *wC;
    s32 w10;
    u8 pad14[0x30 - 0x14];
} S_421F08e;
typedef struct {
    u8 pad0[0x400];
} S_421F08b;

/* localdecomp:start func_L01_00424B78 */
/* Does nothing. */
void func_L01_00424B78(void) {

}
/* localdecomp:end func_L01_00424B78 */

/* localdecomp:start func_L01_00424B80 */
/* Does nothing. */
void func_L01_00424B80(void) {

}
/* localdecomp:end func_L01_00424B80 */

/* localdecomp:start func_L01_00424B88 */




extern E_421DE0 D_L01_001F1C40[];
extern C_421DE0 D_L01_001F1B40[];
extern B_421DE0 D_L01_001F1DC0[];
extern void func_0038CBA0(void *p, s32 n);

/* Takes the first free of the 8 light slots for a light at the given position with the packed
   color (red lowest, 0x80 = 1.0) and radius. Returns the slot, or -1 if all are used. */
s32 func_L01_00424B88(s128 *position, s32 color, f32 radius, f32 y) {
    s32 slot;
    C_421DE0 *light;
    E_421DE0 *record;

    for (slot = 0; slot < 8 && D_L01_001F1C40[slot].used != 0; slot++) {
    }
    if (slot == 8) {
        return -1;
    }
    light = &D_L01_001F1B40[slot];
    light->q16 = *position;
    ((f32 *)light)[7] = radius;
    light->f0 = (s32)(color & 0xFF) * 0.0078125f;
    light->f4 = (s32)((color >> 8) & 0xFF) * 0.0078125f;
    light->f8 = (s32)((color >> 16) & 0xFF) * 0.0078125f;
    light->f12 = y;
    record = &D_L01_001F1C40[slot];
    func_0038CBA0(record, 48);
    record->used = 1;
    record->buf = &D_L01_001F1DC0[slot];
    return slot;
}
/* localdecomp:end func_L01_00424B88 */

/* localdecomp:start func_L01_00424CB0 */
extern void func_0038CBA0(void *p, s32 n);
extern B_421DE0 D_L01_001F1DC0[];
extern C_421DE0 D_L01_001F1B40[];
extern E_421DE0 D_L01_001F1C40[];





/* Like light_add, but with the color given as three floats (1.0 = 0x80 in light_add). Returns
   the slot, or -1 if all 8 are used. */
s32 func_L01_00424CB0(s128 *a0, f32 radius, f32 f13, f32 red, f32 green, f32 blue) {
    S_421F08r *light;
    S_421F08e *record;
    s32 slot;

    for (slot = 0; slot < 8 && ((S_421F08e *)&D_L01_001F1C40)[slot].w10 != 0; slot++) {
    }
    if (slot == 8) {
        return -1;
    }
    light = &((S_421F08r *)&D_L01_001F1B40)[slot];
    light->q10 = *a0;
    *(f32 *)((u8 *)&light->q10 + 12) = radius;
    light->f0 = red;
    light->f4 = green;
    light->f8 = blue;
    light->fC = f13;
    record = &((S_421F08e *)&D_L01_001F1C40)[slot];
    ((void (*)(S_421F08e *a0, s32 a1))func_0038CBA0)(record, 48);
    record->w10 = 1;
    record->wC = &((S_421F08b *)&D_L01_001F1DC0)[slot];
    return slot;
}
/* localdecomp:end func_L01_00424CB0 */

/* localdecomp:start func_L01_00424D88 */
extern E_421DE0 D_L01_001F1C40[];
extern C_421DE0 D_L01_001F1B40[];
extern void func_003D0E00_00424D88(void);
extern void func_0038CBA0(void *p, s32 n);

/* Frees a light slot and zeroes its light and record. */
void func_L01_00424D88(u32 slot)
{
    if (slot < 8) {
        func_003D0E00_00424D88();
        func_0038CBA0(((u8 *)&D_L01_001F1B40) + slot * 32, 32);
        func_0038CBA0(((u8 *)&D_L01_001F1C40) + slot * 48, 48);
    }
}
/* localdecomp:end func_L01_00424D88 */
