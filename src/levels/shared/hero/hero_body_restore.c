#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_004C2D20 */
typedef int u128_4BEAD0 __attribute__((mode(TI)));
typedef struct {
    u8 p0[0x10];
    u128_4BEAD0 v10;
    u8 p20[0x14];
    u16 h34;
    u8 p36[0xA];
    u8 b40, b41, b42, b43;
    u8 p44[0x14];
    s32 w58;
    s32 w5C;
    u8 p60[0x3C];
    s32 w9C;
} RestoreBodyMoby;
typedef struct {
    u8 p0[0x80];
    u128_4BEAD0 q80;
    u8 p90[0xB64];
    RestoreBodyMoby *wBF4;
    RestoreBodyMoby *wBF8;
    s32 wBFC;
    u8 pC00[4];
    f32 fC04;
    u8 pC08[0x19B8];
    RestoreBodyMoby *w25C0;
    s32 w25C4;
    u8 p25C8[0x1C];
    u8 b25E4;
} HeroBodyRestore;
extern HeroBodyRestore hero;
extern s32 game_mode_current;
extern u8 hero_keyframe_from[];
extern u8 hero_keyframe_to[];
extern void quick_select_ring_init();
extern void quick_select_ring_update();
extern void quick_select_ring_draw();
extern void hero_joint_springs_reset(void);
extern void front_hud_widget_set(s32, s32, void *, void *, void *, s32, s32);
extern s32 hud_run_slot_callback(s32);
extern void moby_remove(s32);
extern void hero_sounds_stop(void);
extern void hero_clear_queued_sequence(void);
extern s32 moby_anim_frame(RestoreBodyMoby *, s32, s32, void *);
extern s32 hero_change_state_florana(s32, s32);
/* Returns the hero to Ratchet's own body: restores the quick-select ring, frees the other body's
   extra moby, puts Ratchet at the hero position with his animation frames reloaded and resets
   his state. */
void hero_body_restore(void) {
    HeroBodyRestore *ratchet_data;
    RestoreBodyMoby *ratchet;
    hero_joint_springs_reset();
    ratchet_data = &hero;
    ratchet_data->b25E4 = 0;
    front_hud_widget_set(35, 0, quick_select_ring_init, quick_select_ring_update, quick_select_ring_draw, 0, 0);
    hud_run_slot_callback(3);
    if (ratchet_data->wBF4 != 0) {
        ratchet_data->wBF4->h34 &= ~6;
    }
    ratchet_data->wBF4 = 0;
    if (ratchet_data->wBFC != 0) {
        moby_remove(ratchet_data->wBFC);
        ratchet_data->wBFC = 0;
    }
    hero_sounds_stop();
    ratchet_data->w25C0 = ratchet_data->wBF8;
    ratchet_data->w25C0->v10 = ratchet_data->q80;
    ratchet_data->w25C0->w9C = 0;
    ratchet_data->fC04 = 1.0f;
    hero_clear_queued_sequence();
    ratchet = ratchet_data->w25C0;
    if (ratchet->b42 != 0xFF) {
        ratchet_data->w25C0->w58 = moby_anim_frame(ratchet, ratchet->b42, ratchet->b40, hero_keyframe_from);
    }
    ratchet = ratchet_data->w25C0;
    ratchet_data->w25C0->w5C = moby_anim_frame(ratchet, ratchet->b43, ratchet->b41, hero_keyframe_to);
    if (ratchet_data->w25C4 != 101 || (game_mode_current != 2 && game_mode_current != 6)) {
        hero_change_state_florana(0, 1);
    }
}
/* localdecomp:end func_L02_004C2D20 */
