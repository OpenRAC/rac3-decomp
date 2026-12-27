#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"

#include "structs/moby.h"
#include "vu0.h"
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 moby_get_colour_packed(void *);

/* localdecomp:start func_L07_003B43D8 */
extern void jumping_boss_start(u8 *);
extern void jumping_boss_reset(struct Moby *);

/* One-time setup of the jumping boss: fills its movement and turning parameters, saves the base
   health values, registers the spawn and reset callbacks and resets it. */
void jumping_boss_init_us(struct Moby *a0) {
    struct JumpingBossVars *p = a0->pvar;
    u16 t;

    p->damage.unk_28 = 0x14;
    p->damage.unk_2A = 0xE;
    p->damage.aim_height = 1.0f;
    p->damage.life_state = 3;
    p->max_health = p->damage.max_health;
    p->damage.unk_0F = 0;
    p->damage.unk_34 = 0;
    t = a0->xp;
    p->damage.unk_09 = 0;
    p->unk_A0 = 3.0f;
    p->unk_A4 = 1.2f;
    p->unk_A8 = 1.2f;
    p->unk_AC = 1.2f;
    p->unk_B0 = 3.1415927f;
    p->unk_D0 = 0.7853982f;
    p->unk_CC = 0.0027222223579883575f;
    p->unk_D4 = 0.2f;
    p->base_health = t;
    walker_set_params(a0, 0.05000000074505806f, 0.3333333432674408f, 0.0008726646774448454f, 0.05235988274216652f);
    p->unk_194 = jumping_boss_start;
    p->unk_198 = jumping_boss_reset;
    p->unk_1AD = 0xFF;
    p->unk_19C = -1;
    p->saved = moby_get_colour_packed(a0);
    jumping_boss_reset(a0);
}
/* localdecomp:end func_L07_003B43D8 */
