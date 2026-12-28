#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"
#include "vu0.h"

void moby_set_state(s32, s32, s32);

/* localdecomp:start func_L08_00399038 */
extern void fill_words_us(void *, s32, s32);
extern u8 *moby_spawn_us(s32, s32);
extern void moby_follow_parent(u8 *, struct Moby *);
extern void moby_update_bounds_us(void *);

/*
 * Sets the scripted actor up on its first frame: solid, with its speeds, full health and a child
 * moby. Returns 1 when it did.
 */
s32 aquatos_scripted_actor_init_us(struct Moby *a) {
    struct AquatosVars *p;
    struct MobyClass *c;

    if (a->state >= 2) {
        return 0;
    }
    if (a == 0) {
        return 0;
    }
    c = a->pclass;
    p = a->pvar;
    a->mode_flags &= 0xFFBC;
    a->mode_flags |= c->mode_flags & 0x1000;
    a->collision = c->collision;
    p->unk_108 = 0;
    p->unk_E0 = 0xFF;
    p->unk_118 = 0xFF;
    p->unk_E1 = 0xFF;
    p->unk_E2 = 0xFF;
    p->unk_100 = 0.5f;
    p->unk_147 = 1;
    p->damage.team = 1;
    p->unk_E6 = 0xFF;
    p->unk_104 = 0.5f;
    p->unk_10C = 0.15f;
    p->unk_190 = 0.4f;
    p->unk_194 = 0.3f;
    p->unk_198 = 2.2f;
    p->unk_19C = 2.0f;
    p->unk_1A0 = DEG_TO_RAD(75.0f);
    p->unk_1C0 = DEG_TO_RAD(180.0f);
    p->unk_1BC = 0.0027222223579883575f;
    p->unk_1C4 = 1.0f;
    p->unk_1C8 |= 2;
    p->damage.aim_height = 1.5f;
    p->damage.hit_sound = 1;
    p->damage.suckable = 0;
    if (p->damage.max_health == 0 || p->damage.health <= 0.0f) {
        p->damage.max_health = 100;
        p->damage.health = 100.0f;
    }
    p->damage.look_distance = 20;
    p->damage.look_height = 14;
    p->unk_3AC = 0;
    p->start_position = a->position;
    p->rotation = a->rotation;
    fill_words_us(p->unk_4D0, 0, 0x80);
    if (p->child == 0) {
        p->child = moby_spawn_us(0x1ADF, 0x80);
        moby_follow_parent(p->child, a);
    }
    moby_set_state((s32)a, 2, -1);
    moby_update_bounds_us(a);
    return 1;
}
/* localdecomp:end func_L08_00399038 */
