#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L39_00607498 */
extern void *func_L01_004CD738(void *);
extern u8 *hud_gui_construct_mp(u8 *);
extern void mp_debug_printf(void *, ...);
extern void disc_read(void *, s32, s32);
extern void pool_init(s32 *, u32, s32, s32);
extern void mp_memset(void *, s32, s32);
extern void mp_flush_cache(s32);
extern s16 stream_pump_mp(s32);
extern void model_table_relocate(s32 *);
extern void hud_gui_init_mp(u8 *, s32, s32);
extern void *mp_gui_image_buffer_get(void);
extern s32 image_unpacker_get(s32);
extern s32 image_unpacker_set_source_mp(s32 *, s32, s32);
extern s32 *func_L39_0059E7C8(void);
typedef struct {
    /* 0x00 */ u8 c[8];
} MpWidgetArchiveName;
extern struct MpDiscDirectory mp_disc_directory;
extern MpWidgetArchiveName D_L39_00245718[];
extern u8 mp_gui_construct_log_format[];
extern s32 current_level_mp;
extern s32 mp_split_view_count;
extern struct MpHudGui *mp_hud_gui;

/* Constructs the multiplayer GUI in the buffer obj: clears its memory, constructs the pool and
   widgets, loads the 3D widget archive, initializes the GUI and loads further images from disc
   for the level. Returns obj. */
struct MpHudGui *gui_memory_map_construct_mp(struct MpHudGui *gui, void *log_value) {
    s32 i;
    s32 *words;
    s32 nmaps;
    s32 unpacker;
    MpWidgetArchiveName name;
    u32 j;
    s32 arena_end;
    s32 retry;

    words = &gui->zero;
    for (i = 0x707; i != -1; i--) {
        words[0] = 0;
        words[1] = 0;
        words[2] = 0;
        words[3] = 0;
        words += 4;
    }
    func_L01_004CD738(gui->unk_1FC90);
    hud_gui_construct_mp(gui->rooms);
    mp_debug_printf(mp_gui_construct_log_format, log_value);
    mp_hud_gui = gui;
    arena_end = (s32)gui + 0x24EE0;
    gui->unk_00 = (u8 *)((arena_end + 3) & ~3);
    gui->unk_24D98 = 0x24EE0;
    disc_read(gui->pool, mp_disc_directory.offset_61C8 + mp_disc_directory.base_4954, mp_disc_directory.size);
    pool_init((s32 *)gui->unk_1FC90, 0x10, (s32)(&gui->zero), 0x7080);
    gui->unk_24D9C = 0;
    gui->unk_24DA0 = 0;
    gui->unk_24DA4 = 0;
    gui->unk_24DA8 = 0;
    gui->unk_24DB4 = 0;
    gui->unk_24DB8 = 0;
    gui->unk_24DBC = 0;
    mp_memset(gui->tbl_a, 0, 0x20);
    mp_memset(gui->tbl_b, 0, 0x100);
    mp_flush_cache(0);
    do {
        retry = 0;
        name = D_L39_00245718[0];
        for (j = 0; j < 8; j++) {
        }
        stream_pump_mp(1);
        model_table_relocate((s32 *)gui->pool);
    } while (retry);
    nmaps = 10;
    hud_gui_init_mp(gui->rooms, (s32)gui, (s32)gui->unk_1FC90);
    if (mp_disc_directory.tbl[current_level_mp % nmaps].size != 0) {
        disc_read(((void *(*)(s32))mp_gui_image_buffer_get)(mp_disc_directory.tbl[current_level_mp % nmaps].size << 11), mp_disc_directory.tbl[current_level_mp % nmaps].offset + mp_disc_directory.base_4954, mp_disc_directory.tbl[current_level_mp % nmaps].size);
        unpacker = image_unpacker_get(0);
        image_unpacker_set_source_mp((s32 *)unpacker, (s32)((void *(*)(s32))mp_gui_image_buffer_get)(0), 0);
    } else {
        image_unpacker_set_source_mp((s32 *)image_unpacker_get(0), 0, 0);
    }
    if (mp_split_view_count >= 2) {
        disc_read(((s32 *(*)(s32))func_L39_0059E7C8)(mp_disc_directory.size_73A4 << 11), mp_disc_directory.offset_73A0 + mp_disc_directory.base_4954, mp_disc_directory.size_73A4);
        unpacker = image_unpacker_get(1);
        image_unpacker_set_source_mp((s32 *)unpacker, (s32)((s32 *(*)(s32))func_L39_0059E7C8)(0), 0);
        unpacker = image_unpacker_get(2);
        image_unpacker_set_source_mp((s32 *)unpacker, (s32)((s32 *(*)(s32))func_L39_0059E7C8)(0), 0);
    } else {
        image_unpacker_set_source_mp((s32 *)image_unpacker_get(1), 0, 0);
        image_unpacker_set_source_mp((s32 *)image_unpacker_get(2), 0, 0);
    }
    return gui;
}
/* localdecomp:end func_L39_00607498 */

LINKER_REMNANT("asm/levels", func_L39_006077E0);
