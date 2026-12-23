#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/light_add.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 p0[0xC];
    void *buf;
    s32 used;
    u8 p14[0x1C];
} LightPieceList;
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 f12;
    s128 q16;
} PointLight;
typedef struct {
    u8 b[1024];
} LightPieceBuffer;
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




extern LightPieceList light_piece_lists[];
extern PointLight light_slots[];
extern LightPieceBuffer light_piece_buffers[];
extern void zero_qwords(void *p, s32 n);

/* Takes the first free of the 8 light slots for a light at the given position with the packed
   color (red lowest, 0x80 = 1.0) and radius. Returns the slot, or -1 if all are used. */
s32 light_add(s128 *position, s32 color, f32 radius, f32 y) {
    s32 slot;
    PointLight *light;
    LightPieceList *record;

    for (slot = 0; slot < 8 && light_piece_lists[slot].used != 0; slot++) {
    }
    if (slot == 8) {
        return -1;
    }
    light = &light_slots[slot];
    light->q16 = *position;
    ((f32 *)light)[7] = radius;
    light->f0 = (s32)(color & 0xFF) * 0.0078125f;
    light->f4 = (s32)((color >> 8) & 0xFF) * 0.0078125f;
    light->f8 = (s32)((color >> 16) & 0xFF) * 0.0078125f;
    light->f12 = y;
    record = &light_piece_lists[slot];
    zero_qwords(record, 48);
    record->used = 1;
    record->buf = &light_piece_buffers[slot];
    return slot;
}
/* localdecomp:end func_L01_00424B88 */

/* localdecomp:start func_L01_00424CB0 */
extern void zero_qwords(void *p, s32 n);
extern LightPieceBuffer light_piece_buffers[];
extern PointLight light_slots[];
extern LightPieceList light_piece_lists[];





/* Like light_add, but with the color given as three floats (1.0 = 0x80 in light_add). Returns
   the slot, or -1 if all 8 are used. */
s32 light_add_floats(s128 *a0, f32 radius, f32 f13, f32 red, f32 green, f32 blue) {
    S_421F08r *light;
    S_421F08e *record;
    s32 slot;

    for (slot = 0; slot < 8 && ((S_421F08e *)&light_piece_lists)[slot].w10 != 0; slot++) {
    }
    if (slot == 8) {
        return -1;
    }
    light = &((S_421F08r *)&light_slots)[slot];
    light->q10 = *a0;
    *(f32 *)((u8 *)&light->q10 + 12) = radius;
    light->f0 = red;
    light->f4 = green;
    light->f8 = blue;
    light->fC = f13;
    record = &((S_421F08e *)&light_piece_lists)[slot];
    ((void (*)(S_421F08e *a0, s32 a1))zero_qwords)(record, 48);
    record->w10 = 1;
    record->wC = &((S_421F08b *)&light_piece_buffers)[slot];
    return slot;
}
/* localdecomp:end func_L01_00424CB0 */

/* localdecomp:start func_L01_00424D88 */
extern LightPieceList light_piece_lists[];
extern PointLight light_slots[];
extern void light_pieces_release(void);
extern void zero_qwords(void *p, s32 n);

/* Frees a light slot and zeroes its light and record. */
void light_remove(u32 slot)
{
    if (slot < 8) {
        light_pieces_release();
        zero_qwords(((u8 *)&light_slots) + slot * 32, 32);
        zero_qwords(((u8 *)&light_piece_lists) + slot * 48, 48);
    }
}
/* localdecomp:end func_L01_00424D88 */
