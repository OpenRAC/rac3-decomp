#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"

/*
 * NTSC-U version of `tyhrranoid_init`: 60 Hz values (0.0027222223f against 0.00392f, 60 frames
 * against 50).
 */
/* localdecomp:start func_L13_003ABCE8 */


extern s32 frame_counter_holostar_us;
extern s32 tyhrranoid_infected_kill_count_us;
extern s32 level_current_us;
extern f32 tyhrranoid_default_health_us;
extern u8 tyhrranoid_default_damage_us;
extern f32 D_L13_001DE6CC;
extern f32 D_L13_001DE6D0;
__asm__(".extern D_L13_001DE680, 4");
__asm__(".extern D_L13_001DE684, 1");
__asm__(".extern D_L13_001DE6CC, 4");
__asm__(".extern D_L13_001DE6D0, 4");
extern TakeoverClassVtable *class_vtable_get_kind0(s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern void moby_sounds_stop(struct Moby *, s32);
extern u8 *moby_spawn_us(s32, s32);
extern void moby_follow_parent(u8 *, struct Moby *);
extern void tyhrranoid_reset(struct Moby *a, struct TyhrranoidVars *b);

/* Sets up the Tyhrranoid on its first update: health, damage, knockback and walker settings, the
   starting state and, when flying, the class 0x1C8E pack it wears. Returns 0 if class 0x19E1's
   routine takes the moby over instead. */
s32 tyhrranoid_init_us(struct Moby *self) {
    struct TyhrranoidVars *s0;
    TyhrranoidHitReaction *pa;
    TyhrranoidDamageRecord *pb;
    TyhrranoidWalker *pc;
    u8 *p;
    TakeoverClassVtable *t;
    s32 v;

    s0 = self->pvar;
    if (frame_counter_holostar_us == 0) {
        tyhrranoid_infected_kill_count_us = 0;
    }
    self->scale = self->pclass->scale;
    pa = (TyhrranoidHitReaction *)&s0->reaction.pulse.timer;
    pa->unk_30 = 1.5f;
    pa->unk_48 = 0xFF;
    pa->unk_10 = 0x22;
    pa->unk_77 = 1;
    pa->unk_34 = 0.5f;
    pa->unk_3C = 0.15f;
    pa->unk_B0 = 1.0f;
    s0->reaction.checks_ground = 1;
    if (level_current_us != 0xD) {
        s0->reaction.minimum_height = self->position.z - 32.0f;
    }
    if (level_current_us == 0xC) {
        pa->unk_4A = 0x280B;
    }
    pb = (TyhrranoidDamageRecord *)&s0->damage;
    pb->unk_28 = 0x14;
    pb->unk_2A = 0xE;
    pb->unk_10 = 1.5f;
    pb->unk_0E = 1;
    pb->unk_0F = 0;
    pb->unk_08 = 1;
    pb->unk_09 = 1;
    if (pb->unk_04 == 0) {
        pb->unk_04 = (s16)tyhrranoid_default_health_us;
        s0->damage.health = (f32)s0->damage.max_health;
    }
    p = &s0->damage.damage;
    for (v = 0; v < 2; v++) {
        if (p[v] == 0) {
            p[v] = tyhrranoid_default_damage_us;
        }
    }
    pc = (TyhrranoidWalker *)&s0->walker_record.radius;
    pc->unk_00 = 1.5f;
    pc->unk_04 = 0.5f;
    pc->unk_EC = 0;
    pc->unk_08 = 0.5f;
    pc->unk_0C = 0.5f;
    pc->unk_10 = DEG_TO_RAD(90.0f);
    pc->unk_2C = 0.0027222223f;
    pc->unk_34 = D_L13_001DE6CC;
    pc->unk_30 = D_L13_001DE6D0 * DEG_TO_RAD(1.0f);
    if (s0->unk_3AC != 0) {
        self->mode_flags = self->mode_flags | 0x8000;
    }
    s0->damage.swallowed = 0;
    s0->damage.infected = 0;
    if (s0->unk_260 > 0) {
        t = class_vtable_get_kind0(0x19E1, 0x6C);
        s0->unk_260 = -1;
        if (self->cur_seq != 0) {
            moby_anim_blend_us(self, 0, 0, 0);
        }
        s0->unk_26E = 0x24;
        s0->unk_26F = 4;
        t->unk_00(self);
        return 0;
    }
    if (s0->unk_3D4 != 0) {
        moby_set_state(self, 0x25, 0x25);
        self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
        self->collision = 0;
        moby_sounds_stop(self, 1);
    } else {
        tyhrranoid_reset(self, s0);
        if (s0->unk_3C0 != 0) {
            moby_set_state(self, 0x23, 3);
            if (self->cur_seq != 0xB) {
                moby_anim_blend_us(self, 0xB, 0, 0x3C);
            }
        }
    }
    if (self->behavior == 0) {
        p = moby_spawn_us(0x1C8E, 0x80);
        s0->unk_3E0 = p;
        if (p != 0) {
            moby_follow_parent(p, self);
            s0->unk_3E0->scale = s0->unk_3E0->pclass->scale * 1.25f;
        }
    }
    s0->unk_3E8 = 0;
    return 1;
}
/* localdecomp:end func_L13_003ABCE8 */
