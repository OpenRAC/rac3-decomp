#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_ui_records.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L01_003482F8 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ vu0_q a,b;
    /* 0x20 */ vu0_v4 c;
    /* 0x30 */ vu0_q d,e;
    /* 0x50 */ s16 active;
    /* 0x52 */ s16 timer;
    /* 0x54 */ f32 u,v;
    /* 0x5C */ s32 tail;
} Row;
__asm__(".extern D_L01_001DD39C, 4");
__asm__(".extern D_L01_001DD3D4, 4");
__asm__(".extern D_L01_001DD3B0, 4");
extern f32 flux_tube_ring_scroll_speed_us __attribute__((section(".sdata")));
extern f32 flux_tube_glow_scroll_speed_us __attribute__((section(".sdata")));
extern f32 flux_sprite_end_size_min __attribute__((section(".sdata")));
/* Ages the current trail tube by a frame: returns 0 once it is inactive or its life runs out,
   otherwise moves its third point to the moby, scrolls its two texture coordinates (wrapping at
   4), drifts the first two points along the pvars direction and returns 1. */
s32 flux_trail_tube_update_us(struct Moby *self) {
    extern char *entity_slot_data(s32, s32);
    extern Info *entity_slot_header(s32, s32);
    extern s32 timer_tick_short_us(void *);
    extern void vec_set_length_us(void *, void *, f32);
    struct LevelUpEffectD001A4EA0 *p = self->pvar;
    Row *rows;
    vu0_v4 v;
    rows = (Row *)(entity_slot_data(0xC04, p->slot) + entity_slot_header(0xC04, p->slot)->unk_00);
    if (!rows[p->row_index].active) return 0;
    if (timer_tick_short_us(&rows[p->row_index].timer)) {
        rows[p->row_index].active = 0;
        return 0;
    }
    *(vu0_q *)&(&rows[p->row_index])->c = *(vu0_q *)&self->position;
    rows[p->row_index].u += flux_tube_ring_scroll_speed_us;
    if (rows[p->row_index].u >= 4.0f) rows[p->row_index].u -= 4.0f;
    rows[p->row_index].v += flux_tube_glow_scroll_speed_us;
    if (rows[p->row_index].v >= 4.0f) rows[p->row_index].v -= 4.0f;
    vec_set_length_us(&v, p, flux_sprite_end_size_min * 0.0166666675f);
    vec_add_ba(&rows[p->row_index].a, &rows[p->row_index].a, &v);
    vec_add_ba(&rows[p->row_index].b, &rows[p->row_index].b, &v);
    return 1;
}
/* localdecomp:end func_L01_003482F8 */
