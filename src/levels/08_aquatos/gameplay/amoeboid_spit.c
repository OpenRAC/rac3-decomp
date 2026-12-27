#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/aquatos_records.h"
#include "structs/sound.h"


/* localdecomp:start func_L08_00311438 */
extern struct Moby *moby_spawn(s32, s32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern u8 sound_slots_base[];

/* Spawns the projectile (class 0xB7F) for owner a0 with velocity a1 at position a2; a4 is kept
   in pvars for steering and a5 is the damage. Returns the moby, or 0. */
struct Moby *amoeboid_spit(struct Moby *owner, vu0_q *velocity, vu0_q *position, s32 unused, s32 target, f32 damage) {
    struct Moby *moby;
    struct AmoeboidSpitVars *pvars;
    struct SoundSlot *sound;
    s32 sound_slot;
    moby = moby_spawn(0xB7F, 0x80);
    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->state = 0;
        pvars = moby->pvar;
        moby->light = owner->light;
        *(vu0_q *)&moby->position = *position;
        *(vu0_q *)&pvars->unk_00 = *velocity;
        pvars->owner = owner;
        pvars->damage = damage;
        pvars->angle = rand_angle();
        pvars->unk_1C = rand_range(0.25132743f, 0.7539823f);
        pvars->unk_20 = 1.0f;
        pvars->target = target;
        moby->opacity = 0x5D;
        moby->mode_flags |= 0x100;
        moby->scale = rand_range(0.01f, 0.0125f) * pvars->unk_20;
        sound_slot = pvars->sound_slot;
        if (sound_slot != -1) {
            sound = sound_slots_base + (sound_slot << 7);
            if (sound->owner != moby || sound->state == 0) {
                pvars->sound_slot = moby_play_sound(0, 4, moby);
            }
        } else {
            pvars->sound_slot = moby_play_sound(0, 4, moby);
        }
    }
    return moby;
}
/* localdecomp:end func_L08_00311438 */

/* localdecomp:start func_L08_003115B0 */
extern s32 rand_int(s32, s32);
extern void glow_billboard_draw(void *, s32, f32, s32, f32, s32, s32, f32);

/* Draws the projectile's two glows, an orange one and a smaller dim one, sized by its scale.
   Both states draw the same thing. */
void fireball_draw_glow(struct Moby *moby) {
    struct FireballDrawGlowVars *pvars = moby->pvar;

    switch (moby->state) {
    case 0: {
        f32 size = moby->scale * 45.0f * pvars->unk_20;
        s32 alpha = rand_int(0x5F, 0x6F);
        f32 inner_size;
        s32 inner_alpha;
        glow_billboard_draw(&moby->position, 0x103080, size, alpha, rand_angle(), 0xB, 2, 1.0f);
        inner_size = moby->scale * 45.0f * 0.5f * pvars->unk_20;
        inner_alpha = rand_int(0x6F, 0x7F);
        glow_billboard_draw(&moby->position, 0x3F3F3F, inner_size, inner_alpha, rand_angle(), 0xB, 2, 1.0f);
        return;
    }
    case 1: {
        f32 size = moby->scale * 45.0f * pvars->unk_20;
        s32 alpha = rand_int(0x5F, 0x6F);
        f32 inner_size;
        s32 inner_alpha;
        glow_billboard_draw(&moby->position, 0x103080, size, alpha, rand_angle(), 0xB, 2, 1.0f);
        inner_size = moby->scale * 45.0f * 0.5f * pvars->unk_20;
        inner_alpha = rand_int(0x6F, 0x7F);
        glow_billboard_draw(&moby->position, 0x3F3F3F, inner_size, inner_alpha, rand_angle(), 0xB, 2, 1.0f);
        return;
    }
    }
}
/* localdecomp:end func_L08_003115B0 */
