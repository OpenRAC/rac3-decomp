#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "pvars/florana.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
extern u8 moby_kill_counts_us[];
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_attach_to_joint(void *, s32, s32, s32);
extern s32 florana_thrower_init_us(void *);

/* localdecomp:start func_L02_0034E8F8 */
extern void moby_follow_parent(s32, void *);
extern void florana_thrower_groups_hide(void *);
extern s32 moby_spawn_us(s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern struct MobySpentByUid moby_spent_by_uid_florana_us;
__asm__(".extern D_L02_002348C0, 16");
__asm__(".extern D_001BBE90, 16");
extern s32 level_current_us;

/* Sets up the enemy's pvars (health, hit reaction, walker limits), spawns its class 0x1743
   projectile on joint 0 and hides it if its pvars ask for a delayed entrance. Returns 1 if it was
   already defeated, so the caller removes it. */
s32 florana_thrower_init_us(void *self)
{
    struct Moby *a0 = self;
    struct FloranaThrowerVars *p;
    s32 v;
    s32 id;
    s32 one;

    p = a0->pvar;
    p->position = a0->position;
    p->unk_920 = 0;
    a0->update_dist = 0xFF;
    if (p->part_938 != 0) {
        moby_follow_parent(p->part_938, a0);
        ((struct Moby *)p->part_938)->draw_dist = a0->draw_dist;
    }
    p->reaction.finish_frame = 0xFF;
    p->reaction.behavior = 3;
    p->reaction.death_sequence = 0;
    p->reaction.light_hit_key = 0;
    p->reaction.heavy_hit_key = 0;
    p->reaction.death_key = 0;
    p->reaction.light_hit_sequence = 1;
    p->reaction.heavy_hit_sequence = 1;
    p->reaction.repel = 0.15f;
    p->reaction.no_flinch = 1;
    one = 1;
    p->reaction.unk_B8 = one;
    p->unk_74 = 0;
    p->reaction.light_hit_share = 0.01f;
    p->reaction.collision_id = p->collision_id;
    p->walker_radius = 1.5f;
    p->reaction.state = 0x17;
    p->reaction.probe_range = 0.5f;
    p->reaction.probe_offset = 0.5f;
    p->step_up = 0.5f;
    p->step_down = 1.0f;
    p->max_slope = DEG_TO_RAD(85.0f);
    p->turn_limit = DEG_TO_RAD(20.0f);
    p->gravity = 0.00272222236f;
    walker_set_params(a0, 0.00222222228f, 0.0500000045f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    p->collision_id2 = p->collision_id;
    florana_thrower_groups_hide(a0);
    p->damage.look_distance = 0x14;
    p->damage.look_height = 0xE;
    if (p->damage.max_health == 0) {
        p->damage.max_health = 100;
        p->damage.health = 100.0f;
    }
    p->damage.hit_sound = one;
    p->damage.life_state = 3;
    p->damage.suckable = 0;
    p->damage.aim_height = 2.0f;
    p->part_2EC = moby_spawn_us(0x1743, 0x80);
    moby_follow_parent(p->part_2EC, a0);
    ((struct Moby *)p->part_2EC)->parent = a0;
    moby_attach_to_joint(a0, p->part_2EC, 0, 0);
    moby_set_state(a0, 3, 0);
    if (a0->cur_seq != 0xC) moby_anim_blend_us(a0, 0xC, 0, 0);
    if (p->zone != -1) {
        moby_set_state(a0, 0x16, 7);
        a0->collision = 0;
        a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(a0, 1);
    }
    id = a0->uid;
    if (moby_spent_by_uid_florana_us.bits[(s16)id] == 0) {
        v = moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)];
        if (id & 1) {
            if (((v >> 4) & 7) == 0) return 0;
        } else {
            if ((v & 7) == 0) goto fail;
        }
    }
    return 1;
fail:
    return 0;
}
/* localdecomp:end func_L02_0034E8F8 */
