#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/light_add.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_render.h"

typedef struct {
    u8 b[1024];
} LightPieceBuffer;
typedef struct {
    u8 pad0[0x400];
} S_421F08b;

/* localdecomp:start func_L01_00424B78 */
/* Does nothing. */
void moby_empty_update_14(void) {

}
/* localdecomp:end func_L01_00424B78 */

/* localdecomp:start func_L01_00424B80 */
/* Does nothing. */
void func_L01_00424B80(void) {

}
/* localdecomp:end func_L01_00424B80 */

/* localdecomp:start func_L01_00424B88 */


extern struct LightPieceLists light_piece_lists[];
extern struct LightSlots light_slots[];
extern LightPieceBuffer light_piece_buffers[];
extern void zero_qwords(void *p, s32 n);

/* Takes the first free of the 8 light slots for a light at the given position with the packed
   color (red lowest, 0x80 = 1.0) and radius. Returns the slot, or -1 if all are used. */
s32 light_add(vu0_q *position, s32 color, f32 radius, f32 y) {
    s32 slot;
    struct LightSlots *light;
    struct LightPieceLists *record;

    for (slot = 0; slot < 8 && light_piece_lists[slot].unk_10 != 0; slot++) {
    }
    if (slot == 8) {
        return -1;
    }
    light = &light_slots[slot];
    *(vu0_q *)&light->pos = *position;
    light->w = radius;
    light->red = (s32)(color & 0xFF) * 0.0078125f;
    light->green = (s32)((color >> 8) & 0xFF) * 0.0078125f;
    light->blue = (s32)((color >> 16) & 0xFF) * 0.0078125f;
    *(f32 *)&light->x = y;
    record = &light_piece_lists[slot];
    zero_qwords(record, 48);
    record->unk_10 = 1;
    record->unk_0C = &light_piece_buffers[slot];
    return slot;
}
/* localdecomp:end func_L01_00424B88 */

/* localdecomp:start func_L01_00424CB0 */

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 radius;
} LightAddUnk10;


/* Like light_add, but with the color given as three floats (1.0 = 0x80 in light_add). Returns
   the slot, or -1 if all 8 are used. */
s32 light_add_floats(vu0_q *a0, f32 radius, f32 f13, f32 red, f32 green, f32 blue) {
    struct LightSlots *light;
    struct LightPieceLists *record;
    s32 slot;

    for (slot = 0; slot < 8 && ((struct LightPieceLists *)&light_piece_lists)[slot].unk_10 != 0; slot++) {
    }
    if (slot == 8) {
        return -1;
    }
    light = &((struct LightSlots *)&light_slots)[slot];
    *(vu0_q *)&light->pos = *a0;
    ((LightAddUnk10 *)(&*(vu0_q *)&light->pos))->radius = radius;
    light->red = red;
    light->green = green;
    light->blue = blue;
    *(f32 *)&light->x = f13;
    record = &((struct LightPieceLists *)&light_piece_lists)[slot];
    ((void (*)(struct LightPieceLists *a0, s32 a1))zero_qwords)(record, 48);
    record->unk_10 = 1;
    record->unk_0C = &((S_421F08b *)&light_piece_buffers)[slot];
    return slot;
}
/* localdecomp:end func_L01_00424CB0 */

/* localdecomp:start func_L01_00424D88 */
extern void light_pieces_release(void);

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
