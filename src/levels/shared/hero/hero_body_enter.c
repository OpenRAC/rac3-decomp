#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_004C2BA0 */
extern struct Hero hero;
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
void hero_body_enter(s32 body_mode, s32 new_state, struct Moby *body)
{
    struct Hero *ratchet = &hero;
    struct Moby *body_moby;

    if (ratchet->body_kind == body_mode)
        return;
    if (ratchet->body_kind != 0)
        hero_body_restore(0);
    body->mode_flags &= 0xFFBE;
    hero_fire_stop();
    ratchet->unk_25E6 = 1;
    hand_slots_update();
    ratchet->body_moby = ratchet->own_moby;
    clear_moby_transform_history(&ratchet->unk_1B74[28]);
    clear_moby_transform_history(&ratchet->unk_1B74[364]);
    ratchet->body_moby->ray_coll = -1;
    set_hero_item_moby_flag_bit0(1);
    hero_sounds_stop();
    hero_joint_springs_reset();
    ratchet->body_kind = body_mode;
    ratchet->body_set = body;
    ratchet->body_moby = body;
    if ((body_mode & 0xFF) == 2)
        ratchet->look_eye_height = giant_clank_eye_height;
    hero_collision_capsule_update(1);
    body_moby = ratchet->body_moby;
    body_moby->mode_flags |= 6;
    ratchet->anim_rate = 1.0f;
    ratchet->anim_key_rate = 1.0f;
    hero_clear_queued_sequence();
    moby_env_transition_apply(ratchet->body_moby);
    hero_scale_update();
    hero_change_state_florana(new_state, 2);
}
/* localdecomp:end func_L02_004C2BA0 */
