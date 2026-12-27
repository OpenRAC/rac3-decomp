#include "common.h"
#include "names/us/levels/level_35.h"
#include "names/us/levels/shared.h"
#include "structs/vidcomic_5_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L35_003A45E8 */
extern struct Moby *vidcomic_moby_base_l35_us;
extern u8 *cuboid_table_vidcomic_l35_us;
__asm__(".extern D_L35_001DFA00, 4");
extern s32 vidcomic_spline_table_l35_us[];
extern void moby_set_state(void *, s32, s32);

/* Initializes the rising hazard: scales its four rise speeds by 0.01667, sets the start height,
   activates the linked moby, resolves its linked cuboid and second table entry, and moves to
   state 1. */
void vidcomic_hazard_init_us(struct VidcomicHazardRecord2 *a0) {
    struct VidcomicHazardRecord *v;
    f32 *p;
    s32 i;
    struct Moby *m;
    f32 f;

    a0->unk_30 = 0xFF;
    v = a0->unk_68;
    a0->unk_32 = 0;
    p = (f32 *)&v->unk_00[16];
    for (i = 3; i >= 0; i--) {
        *p = *p * 0.0166666675f;
        p++;
    }
    f = v->unk_54;
    m = &vidcomic_moby_base_l35_us[v->vidcomic_moby_base_index];
    v->unk_48 = f;
    v->unk_58 = 0;
    m->in_view = 1;
    m->mode_flags &= ~1;
    if (v->unk_5C != -1) {
        v->unk_60 = cuboid_table_vidcomic_l35_us + v->unk_5C * 0x80;
    }
    if (v->unk_64 != -1) {
        v->unk_68 = vidcomic_spline_table_l35_us[v->unk_64];
    }
    moby_set_state(a0, 1, -1);
}
/* localdecomp:end func_L35_003A45E8 */
