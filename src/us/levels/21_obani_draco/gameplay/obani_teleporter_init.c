#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"
#include "pvars/obani_draco.h"

#include "vu0.h"
#include "structs/moby.h"
extern s32 obani_teleporter_init_us(struct Moby *);
extern void obani_teleporter_reset(void *);
extern void moby_anim_blend_us(u8 *, s32, s32, s32);

/* localdecomp:start func_L21_003ADC08 */

/* On the first frame (state 0), sets up the enemy's pvars (health 25 if none is set, movement and
   effect settings), resets it and returns 1. Returns 0 on later frames. */
s32 obani_teleporter_init_us(struct Moby *a0) {
    struct ObaniTeleporterVars *s;
    if (a0->state != 0) {
        return 0;
    }
    s = a0->pvar;
    s->unk_108 = 0;
    a0->collision = a0->pclass->collision;
    s->unk_100 = 0.5f;
    s->unk_104 = 0.5f;
    s->unk_E0 = 9;
    s->unk_E1 = 7;
    s->unk_10C = 0.15f;
    s->unk_118 = 0xFF;
    s->unk_E2 = 9;
    s->unk_E6 = 10;
    s->unk_EC = 0.25f;
    s->unk_F0 = 1.0f / 60.0f;
    s->unk_F4 = 0.0069444444961845875f;
    s->unk_F8 = 0.009722222574055195f;
    s->unk_FC = 0.0005555555690079927f;
    s->unk_14B = 0xFF;
    s->unk_147 = 0;
    s->unk_148 = 0;
    s->unk_149 = 0;
    s->unk_14A = 0;
    s->unk_142 = 0;
    s->unk_143 = 0;
    s->unk_110 = a0->position.z - 10.0f;
    s->unk_12C = 0.8f;
    s->unk_128 = 0.4f;
    s->unk_190 = 0.1f;
    s->unk_194 = 0.2f;
    s->unk_180 = 1.0f;
    s->unk_198 = 2.0f;
    s->unk_19C = 2.0f;
    s->unk_1A0 = 1.3089969f;
    s->unk_1C0 = 3.1415927f;
    s->unk_1BC = 0.0027222223579883575f;
    s->unk_1C4 = 1.0f;
    s->damage.aim_height = 1.0f;
    s->damage.life_state = 1;
    s->damage.unk_09 = 0;
    s->damage.unk_0F = 0;
    s->damage.unk_34 = 0;
    s->damage.infected = 0;
    if (s->damage.max_health == 0 || s->damage.health <= 0.0f) {
        s->damage.max_health = 25;
        s->damage.health = 25.0f;
    }
    if (s->damage.damage == 0) {
        s->damage.damage = 2;
    }
    s->damage.unk_28 = 0x28;
    s->damage.unk_2A = 0x60;
    if (a0->cur_seq != 0) {
        moby_anim_blend_us(a0, 0, 0, 0);
    }
    obani_teleporter_reset(a0);
    return 1;
}
/* localdecomp:end func_L21_003ADC08 */
