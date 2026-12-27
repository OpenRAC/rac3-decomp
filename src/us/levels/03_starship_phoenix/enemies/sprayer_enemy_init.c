#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"

extern void sprayer_enemy_init_us(struct Moby *);

/* localdecomp:start func_L03_0039CF70 */
extern void sprayer_enemy_activate();
extern void sprayer_enemy_reset(void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
/* On the moby's first frame (state 0), fills in the enemy's pvars: walker settings, activate and
   reset callbacks and movement limits. */
void sprayer_enemy_init_us(struct Moby *a) {
    struct SprayerEnemyVars *p;
    if (a->state == 0) {
        p = a->pvar;
        p->unk_B8 = 0xFF;
        p->unk_39 = 0;
        p->unk_23C = 0;
        p->unk_26D = 0;
        p->unk_80 = 4;
        p->unk_81 = 3;
        p->unk_82 = 3;
        p->unk_E8 = 5;
        p->unk_E9 = 5;
        p->unk_AC = 0.150000006f;
        p->unk_EB = 0xFF;
        p->unk_86 = 0xFF;
        p->unk_8C = 0.25f;
        p->unk_90 = 0.01666666753590107f;
        p->unk_94 = 0.0069444444961845875f;
        p->unk_98 = 0.009722222574055195f;
        p->unk_9C = 0.0005555555690079927f;
        p->unk_58 = 0x14;
        p->unk_5A = 0xE;
        p->unk_40 = 1.0f;
        p->unk_160 = 1.57079637f;
        p->unk_180 = 0.244346097f;
        p->unk_17C = 0.16333334147930145f;
        p->unk_A0 = 0.5f;
        p->unk_A4 = 0.5f;
        p->unk_150 = 0.5f;
        p->unk_154 = 0.5f;
        p->unk_158 = 0.5f;
        p->unk_15C = 0.5f;
        p->unk_184 = 0.5f;
        p->unk_254 = sprayer_enemy_activate;
        p->unk_258 = sprayer_enemy_reset;
        walker_set_params(a, 0.0008333333535119891f, 0.05000000447034836f, 0.0008726646774448454f, 0.05235988274216652f);
        p->unk_188 |= 0x10;
        sprayer_enemy_reset(a);
        p->weapon = 0;
    }
}
/* localdecomp:end func_L03_0039CF70 */
