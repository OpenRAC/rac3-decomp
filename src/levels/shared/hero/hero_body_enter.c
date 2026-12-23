#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_004C2BA0 */
extern u8 hero[];
extern f32 giant_clank_eye_height;
extern void hero_body_restore(s32);
extern void hero_fire_stop(void);
extern void hand_slots_update(void);
extern void clear_moby_transform_history(void *);
extern void set_hero_item_moby_flag_bit0(s32);
extern void hero_sounds_stop(void);
extern void hero_joint_springs_reset(void);
extern void hero_collision_capsule_update(s32);
extern void hero_clear_queued_sequence(void);
extern void moby_env_transition_apply(void *);
extern void hero_scale_update(void);
extern s32 hero_change_state_florana(s32, s32);

/* Puts the hero in control of another body: stops firing and sounds, hides Ratchet's state,
   makes obj the body moby for the given body mode, snaps the collision capsule and changes to
   the given hero state. */
void hero_body_enter(s32 body_mode, s32 new_state, u8 *body)
{
    u8 *ratchet = hero;
    u8 *body_moby;

    if (ratchet[0x25E4] == body_mode)
        return;
    if (ratchet[0x25E4] != 0)
        hero_body_restore(0);
    *(u16 *)(body + 0x34) &= 0xFFBE;
    hero_fire_stop();
    ratchet[0x25E6] = 1;
    hand_slots_update();
    *(u8 **)(ratchet + 0x25C0) = *(u8 **)(ratchet + 0xBF8);
    clear_moby_transform_history(ratchet + 0x1B90);
    clear_moby_transform_history(ratchet + 0x1CE0);
    *(s32 *)(*(u8 **)(ratchet + 0x25C0) + 0x9C) = -1;
    set_hero_item_moby_flag_bit0(1);
    hero_sounds_stop();
    hero_joint_springs_reset();
    ratchet[0x25E4] = body_mode;
    *(u8 **)(ratchet + 0xBF4) = body;
    *(u8 **)(ratchet + 0x25C0) = body;
    if ((body_mode & 0xFF) == 2)
        *(f32 *)(ratchet + 0x16CC) = giant_clank_eye_height;
    hero_collision_capsule_update(1);
    body_moby = *(u8 **)(ratchet + 0x25C0);
    *(u16 *)(body_moby + 0x34) |= 6;
    *(f32 *)(ratchet + 0xC00) = 1.0f;
    *(f32 *)(ratchet + 0xC04) = 1.0f;
    hero_clear_queued_sequence();
    moby_env_transition_apply(*(u8 **)(ratchet + 0x25C0));
    hero_scale_update();
    hero_change_state_florana(new_state, 2);
}
/* localdecomp:end func_L02_004C2BA0 */
