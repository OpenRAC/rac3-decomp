#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/level_state_reset_mp.h"

/* localdecomp:start func_L39_0059DB38 */
extern s32 mp_vram_texture_base[];
extern s32 texture_allocation_base_mp;
__asm__(".extern D_L39_002402F4, 16");
extern s32 vram_alloc_next_mp;
extern s32 D_001D5BCC_sda;
extern s32 current_level_mp;
__asm__(".extern D_L39_002412DC, 16");
extern u8 D_L39_0024BBC0[];
extern u8 mp_moby_class_slot_by_id[];
extern u8 moby_class_remaps_mp[];
extern u8 D_L39_00275030[];
extern u8 tie_class_slot_table[];
extern u8 tie_class_remaps_mp[];
extern u8 tie_class_scales_mp[];
extern u8 shrub_class_slot_table[];
extern u8 shrub_class_remaps_mp[];
extern u8 shrub_class_scales_mp[];
extern s32 D_L39_002431F0;
__asm__(".extern D_L39_002431F0, 16");
extern void fill_words(void *, s32, s32);
extern void screen_params_init(void);
extern void stream_set_disc_callback_mp(void);
extern void mp_video_buffers_init(void);
extern void mem_slots_init_mp(void);
extern void view_projection_setup_mp(void);
extern void pixel_queries_clear(void);
extern void packet_buffers_reset(void);
extern void particle_update_table_init_mp(void);
extern void dmac_vif1_enable(void);
extern void moby_groups_reset(void);
extern s32 mp_level_has_class_106a(void);
extern void vidcomic_level31_update_stub(void);
extern void mp_flag_set_and_list(s32 a);
extern void func_L08_004EE6F8_0059DB38(void);

/* from rac2-decomp's func_00290758 */
void level_state_reset_mp(void) {
    s32 v;
    s32 a;
    stream_set_disc_callback_mp();
    mp_video_buffers_init();
    mem_slots_init_mp();
    v = mp_vram_texture_base[0];
    vram_alloc_next_mp = v;
    texture_allocation_base_mp = v;
    fill_words(D_L39_0024BBC0, 0x87654321, 0x10);
    fill_words(mp_moby_class_slot_by_id, -1, 0x2000);
    fill_words(moby_class_remaps_mp, -1, 0xF00);
    fill_words(D_L39_00275030, 0, 0xF0);
    fill_words(tie_class_slot_table, -1, 0x2000);
    fill_words(tie_class_remaps_mp, -1, 0x800);
    fill_words(tie_class_scales_mp, 0, 0x80);
    fill_words(shrub_class_slot_table, -1, 0x1000);
    fill_words(shrub_class_remaps_mp, -1, 0x400);
    fill_words(shrub_class_scales_mp, 0, 0x40);
    screen_params_init();
    view_projection_setup_mp();
    pixel_queries_clear();
    packet_buffers_reset();
    particle_update_table_init_mp();
    dmac_vif1_enable();
    moby_groups_reset();
    if (mp_level_has_class_106a() != 0) {
        a = D_001D5BCC_sda;
    } else {
        vidcomic_level31_update_stub();
        a = current_level_mp;
    }
    if (a != 0) {
        mp_flag_set_and_list(a % 0x3C);
        func_L08_004EE6F8_0059DB38();
    }
    D_L39_002431F0 = 0;
}
/* localdecomp:end func_L39_0059DB38 */
