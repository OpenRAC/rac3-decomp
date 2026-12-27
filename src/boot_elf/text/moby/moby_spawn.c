#include "common.h"
#include "names/boot_elf.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void moby_init();

extern void moby_init(struct Moby *, s32);

extern f32 results_emblem_back_size, results_emblem_front_size, results_emblem_front_angle, results_box_bottom_inset, results_box_left_inset, results_box_right_inset;
extern f32 results_panel_height_ratio, results_icon_size_ratio, results_text_left_inset, results_text_right_inset, results_text_bottom_inset, results_panel_aspect;
extern f32 results_divider_height_ratio, results_text_scale_ratio;
extern char results_time_format[], results_blank_value_format[], results_value_format[];
extern u32 moby_dynamic_start;
extern u32 D_001DA4A4;
extern s32 level_frame_counter;
extern s32 D_001DA3C0;
extern s32 moby_pvar_alloc();
extern void fill_words();
extern int moby_array_last_class();
/* localdecomp:start func_003C2868 */
__asm__(".extern D_001DA4A0, 16");
__asm__(".extern D_001DA4A4, 16");
__asm__(".extern D_001D9D00, 16");
__asm__(".extern D_001DA3C0, 16");
__asm__(".extern D_001D90C8_003C2868, 1");
extern u8 D_001D90C8_003C2868[];

/* Takes the first free moby slot that may be reused, gives it pvar_size bytes of zeroed pvars
   and initializes it as class oclass. Returns the moby, or 0 when no slot or pvar block is
   available. */
struct Moby *moby_spawn(s32 oclass, s32 pvar_size) {
    struct Moby *moby;
    s32 pvars;

    moby = (struct Moby *)moby_dynamic_start;
    if (moby < (struct Moby *)D_001DA4A4) do {
        if (moby->state < 0xFE) continue;
        if (level_frame_counter < moby->free_until) continue;
        pvars = 0;
        if (pvar_size) pvars = moby_pvar_alloc(pvar_size);
        if (pvars == 0 && pvar_size) break;
        /* State 0xFF marks the end of the used slots, so the mark moves on to the next moby. */
        if (moby->state == 0xFF) *((u8 *)moby + 0x120) = moby->state;
        moby_init(moby, oclass);
        moby->pvar = pvars;
        if (pvar_size) fill_words(pvars, 0, pvar_size);
        if (D_001DA3C0) D_001DA3C0 = D_001DA3C0 - 1;
        return moby;
    } while (++moby < (struct Moby *)D_001DA4A4);
    if (D_001D90C8_003C2868[0]) moby_array_last_class();
    return 0;
}
/* localdecomp:end func_003C2868 */
