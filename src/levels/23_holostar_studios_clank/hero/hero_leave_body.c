#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L23_004CF810 */
extern u8 hero[];
extern u8 hero_keyframe_from[];
extern u8 hero_keyframe_to[];
extern s32 game_mode_current;
__asm__(".extern D_L23_001D6694, 16");
extern void moby_remove(s32);
extern void moby_anim_layer_free(s32, void *);
extern void set_animation_parameter_copy(s32, s32);
extern void hero_joint_springs_reset(void);
extern void quick_select_ring_init(void);
extern void quick_select_ring_update(void);
extern void quick_select_ring_draw(void);
extern s32 front_hud_widget_set(s32, s32, void *, void *, void *, s32, s32);
extern void hud_run_slot_callback(s32);
extern void hero_sounds_stop(void);
extern void hero_clear_queued_sequence(void);
extern s32 moby_anim_frame(u8 *, s32, s32, void *);
extern void hero_change_state_holostar_clank(s32, s32);

/* Returns control to the hero's own body: removes the extra mobys of the body being left,
   restores the saved item, moves the hero moby to the hero position and normally restarts its
   state. */
void hero_leave_body(void) {
    u8 *ratchet = hero;
    u8 *hero2, *hero3;
    u8 *own_moby, *hero_pos;
    s32 mode;

    if (ratchet[0x25E4] == 1) {
        *(s32 *)(ratchet + 0x2854) = *(s32 *)(ratchet + 0x2850);
        *(s32 *)(ratchet + 0x2850) = *(s16 *)(ratchet + 0x2858);
        if (*(s32 *)(ratchet + 0x1A20) != 0) {
            moby_remove(*(s32 *)(ratchet + 0x1A20));
            *(s32 *)(ratchet + 0x1A20) = 0;
        }
        if (*(s32 *)(ratchet + 0x1A24) != 0) {
            moby_remove(*(s32 *)(ratchet + 0x1A24));
            *(s32 *)(ratchet + 0x1A24) = 0;
        }
        if (*(s32 *)(ratchet + 0x1A50) != 0) {
            moby_remove(*(s32 *)(ratchet + 0x1A50));
            *(s32 *)(ratchet + 0x1A50) = 0;
        }
        if (*(s32 *)(ratchet + 0x1A58) != 0) {
            moby_remove(*(s32 *)(ratchet + 0x1A58));
            *(s32 *)(ratchet + 0x1A58) = 0;
        }
        if (*(s32 *)(ratchet + 0x1A10) != 0) {
            moby_anim_layer_free(*(s32 *)(ratchet + 0x25C0), ratchet + 0x1A10);
        }
    }
    hero2 = hero;
    if (hero2[0x25E4] == 2) {
        if (*(s16 *)(hero2 + 0x1A88) != -1) {
            set_animation_parameter_copy(*(s16 *)(hero2 + 0x1A88), 0);
            *(s16 *)(hero2 + 0x1A88) = -1;
        }
    }
    hero_joint_springs_reset();
    hero3 = hero;
    hero3[0x25E4] = 0;
    front_hud_widget_set(0x23, 0, quick_select_ring_init, quick_select_ring_update, quick_select_ring_draw, 0, 0);
    hud_run_slot_callback(3);
    if (*(u8 **)(hero3 + 0xBF4) != 0)
        *(u16 *)(*(u8 **)(hero3 + 0xBF4) + 0x34) &= 0xFFF9;
    *(s32 *)(hero3 + 0xBF4) = 0;
    if (*(s32 *)(hero3 + 0xBFC) != 0) {
        moby_remove(*(s32 *)(hero3 + 0xBFC));
        *(s32 *)(hero3 + 0xBFC) = 0;
    }
    hero_sounds_stop();
    own_moby = *(u8 **)(hero3 + 0xBF8);
    hero_pos = hero3 + 0x80;
    *(u8 **)(hero3 + 0x25C0) = own_moby;
    *(u128_t *)(own_moby + 0x10) = *(u128_t *)hero_pos;
    *(s32 *)(*(u8 **)(hero3 + 0x25C0) + 0x9C) = 0;
    *(float *)(hero3 + 0xC04) = 1.0f;
    hero_clear_queued_sequence();
    if (*(u8 *)(*(u8 **)(hero3 + 0x25C0) + 0x42) != 0xFF)
        *(s32 *)(*(u8 **)(hero3 + 0x25C0) + 0x58) = moby_anim_frame(*(u8 **)(hero3 + 0x25C0), *(u8 *)(*(u8 **)(hero3 + 0x25C0) + 0x42), *(u8 *)(*(u8 **)(hero3 + 0x25C0) + 0x40), hero_keyframe_from);
    *(s32 *)(*(u8 **)(hero3 + 0x25C0) + 0x5C) = moby_anim_frame(*(u8 **)(hero3 + 0x25C0), *(u8 *)(*(u8 **)(hero3 + 0x25C0) + 0x43), *(u8 *)(*(u8 **)(hero3 + 0x25C0) + 0x41), hero_keyframe_to);
    if (*(s32 *)(hero3 + 0x25C4) != 0x65 || ((mode = game_mode_current) != 2 && mode != 6))
        hero_change_state_holostar_clank(0, 1);
}
/* localdecomp:end func_L23_004CF810 */
