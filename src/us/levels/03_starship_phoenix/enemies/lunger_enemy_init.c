#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"

#include "vu0.h"
extern void lunger_enemy_init_us(struct Moby *);

/* localdecomp:start func_L03_0039E188 */
void lunger_enemy_reset(void *);
void lunger_enemy_activate(void *);
void walker_set_params(struct Moby *a0, f32 a, f32 b, f32 c, f32 d);

/* On the moby's first frame (state 0), fills in the lunger's pvars: walker settings, activate and
   reset callbacks and movement limits. */
void lunger_enemy_init_us(struct Moby *moby) {
    struct LungerEnemyVars *s;
    if (moby->state == 0) {
        s = moby->pvar;
        s->unk_80 = 4;
        s->unk_B8 = 255;
        s->unk_81 = 9;
        s->unk_E8 = 5;
        s->unk_82 = 9;
        s->unk_EB = 255;
        s->unk_E9 = 5;
        s->unk_AC = 0.15f;
        s->unk_86 = 255;
        s->unk_A0 = 0.5f;
        s->unk_A4 = 0.5f;
        s->unk_8C = 0.25f;
        s->unk_90 = 0.01666666753590107f;
        s->unk_94 = 0.0069444444961845875f;
        s->unk_98 = 0.009722222574055195f;
        s->unk_9C = 0.0005555555690079927f;
        s->unk_118 = 0.25f;
        s->unk_58 = 20;
        s->unk_150 = 0.5f;
        s->unk_5A = 14;
        s->unk_39 = 0;
        s->unk_40 = 1.0f;
        s->unk_160 = 1.5707964f;
        s->unk_23C = 0;
        s->unk_180 = 0.2443461f;
        s->unk_154 = 0.5f;
        s->unk_158 = 0.5f;
        s->unk_17C = 0.16333334147930145f;
        s->unk_15C = 0.5f;
        s->unk_184 = 0.5f;
        s->unk_254 = lunger_enemy_activate;
        s->unk_258 = lunger_enemy_reset;
        s->unk_26D = 2;
        walker_set_params(moby, 0.0008333333535119891f, 0.05000000447034836f, 0.0008726646774448454f, 0.05235988274216652f);
        s->unk_26A = -1;
        lunger_enemy_reset(moby);
        s->weapon = 0;
    }
}
/* localdecomp:end func_L03_0039E188 */
