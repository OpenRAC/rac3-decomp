#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_critter_body_tick.h"
#include "structs/hero.h"

/* localdecomp:start func_L02_004B7370 */
extern struct Hero hero;
extern void hero_anim_update(void);
extern void hero_update(void);
extern void hero_floor_material_florana(void);
extern void hero_transitions_florana(void);
extern void hero_enemy_roster_swap(void);
extern void UpdateDelayedSounds(void);
extern void hero_joint_springs_update(void);
extern void hero_alt_body_moby_sync(void);
extern void camera_pulse_update(void);
extern void hero_camera_update(void);
extern void hero_scale_update(void);
extern void map_reveal_around(void *);
extern void hero_shadow_update(void);
extern void moby_env_transition_apply(u8 *);
/* Per-frame hero update while he controls another body: runs the usual animation, camera, sound
   and scale updates on it, stopping early if the body is left. */
void hero_critter_body_tick(void) {
    hero_anim_update();
    hero_update();
    hero_floor_material_florana();
    hero.look_lockout = 3;
    hero_transitions_florana();
    hero_enemy_roster_swap();
    if (hero.body_kind == 0) return;
    UpdateDelayedSounds();
    hero_joint_springs_update();
    if (hero.body_kind == 0) return;
    hero_alt_body_moby_sync();
    camera_pulse_update();
    hero_camera_update();
    hero_scale_update();
    map_reveal_around(&hero.pos);
    if (hero.body_kind == 3) {
        if (hero.pending_item_0 != 0 && hero.pending_item_0 != 30) {
            if (hero.guise_timer == 0) {
                hero.unk_2888 = 1;
                hero.guise_timer = 18;
                hero.scale_step = 1;
            }
        } else {
            hero.pending_item_0 = 0;
        }
    }
    hero_shadow_update();
    moby_env_transition_apply((u8 *)hero.body_moby);
}
/* localdecomp:end func_L02_004B7370 */
