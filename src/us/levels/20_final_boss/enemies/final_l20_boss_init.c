#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"

#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void final_boss_anim_blend(void *, s32, s32, s32);
#include "vu0.h"
extern s32 final_l20_boss_init_us(struct Moby *);

/* localdecomp:start func_L20_003B0A30 */
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_follow_parent(u8 *, struct Moby *);
extern void walker_set_params(struct Moby *, f32, f32, f32, f32);
extern s32 challenge_mode_active(void);

/* Sets up the boss: spawns its two part mobys (classes 0x199B and 0x199C), fills in health
   (32000), movement and reaction settings, hides all three and puts the boss in its waiting
   state. Returns 0. */
s32 final_l20_boss_init_us(struct Moby *a0) {
    struct FinalL20BossVars *p;
    struct Moby *o;

    a0->update_dist = 0xFF;
    a0->draw_dist = 0xFF;
    p = a0->pvar;
    o = moby_spawn_us(0x199B, 0x80);
    p->cannon = o;
    if (o != 0) moby_follow_parent(o, a0);
    o = moby_spawn_us(0x199C, 0x80);
    p->turret = o;
    if (o != 0) moby_follow_parent(o, a0);
    a0->draw_dist = 500;
    ((struct Moby *)p->turret)->draw_dist = 500;
    p->cannon->draw_dist = 500;
    p->reaction.finish_frame = 0xFF;
    p->reaction.unk_77 = 1;
    p->reaction.unk_78 = 0;
    p->reaction.unk_79 = 0;
    p->reaction.unk_7A = 0;
    p->reaction.state = 0x10;
    p->reaction.behavior = 3;
    p->reaction.repel = 0.15f;
    p->unk_70 = 0.7f;
    p->unk_78 = p->unk_74 = p->reaction.probe_offset = p->reaction.probe_range = 0.5f;
    p->unk_7C = 1.0f;
    p->unk_80 = 0.7853982f;
    p->unk_A0 = 0.34906584f;
    p->unk_9C = 0.002722222358f;
    walker_set_params(a0, 0.004444444552f, 0.1000000089f, 0.00698131742f, 0.209439531f);
    p->damage.unk_28 = 0x14;
    p->damage.unk_2A = 0xE;
    if (p->damage.max_health == 0) {
        p->damage.max_health = 32000;
        p->damage.health = 32000.0f;
    }
    if (challenge_mode_active() != 0) {
        p->damage.max_health = 32000;
        p->damage.health = 32000.0f;
    }
    if (p->damage.damage == 0) {
        p->damage.damage = 0x2D;
        p->damage.damage2 = 0x2D;
        p->damage.unk_16 = 0x2D;
    }
    p->damage.unk_09 = 1;
    p->damage.aim_height = 2.0f;
    p->damage.life_state = 1;
    a0->collision = 0;
    a0->mode_flags = (a0->mode_flags | 0x41) & ~0x1000;
    moby_sounds_stop(a0, 1);
    ((struct Moby *)p->turret)->mode_flags |= 0x41;
    ((struct Moby *)p->turret)->mode_flags &= ~0x1000;
    ((struct Moby *)p->turret)->collision = 0;
    moby_sounds_stop(p->turret, 1);
    p->cannon->mode_flags |= 0x41;
    p->cannon->mode_flags &= ~0x1000;
    p->cannon->collision = 0;
    moby_sounds_stop(&p->cannon->bsphere, 1);
    moby_set_state(a0, 1, 0);
    final_boss_anim_blend(a0, 1, 0, 0);
    moby_set_state(a0, 0x11, 4);
    return 0;
}
/* localdecomp:end func_L20_003B0A30 */
