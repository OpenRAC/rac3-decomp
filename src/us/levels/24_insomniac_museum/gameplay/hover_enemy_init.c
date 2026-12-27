#include "common.h"
#include "names/us/levels/level_24.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

#include "vu0.h"
extern void hover_enemy_try_change_mode(void *);

/* localdecomp:start func_L24_00358D68 */
__asm__(".extern D_L24_001DD670, 4");
__asm__(".extern D_L24_001DD674, 4");
extern f32 D_L24_001DD670;
extern f32 D_L24_001DD674;
extern void hover_enemy_stagger_group_us(struct Moby *);

/* Sets up the hovering enemy's pvars on its first frame (damage reaction, hover and movement
   settings, health), records its spawn point and staggers the attack timers of its group. */
void hover_enemy_init_us(void *arg) {
    struct Moby *a0 = arg;
    struct HoverEnemyVars *p = a0->pvar;
    f32 f6;
    p->unk_B8 = 4;
    p->unk_86 = 7;
    p->unk_80 = 0xE;
    p->unk_E3 = 0xF;
    p->unk_E2 = 8;
    p->unk_A0 = 0.5f;
    p->unk_A4 = 0.5f;
    p->unk_AC = 0.15f;
    p->unk_E7 = 1;
    p->unk_8C = 0.25f;
    p->unk_90 = 0.016666668f;
    p->unk_94 = 0.0069444445f;
    p->unk_98 = 0.009722223f;
    p->unk_9C = 0.00055555557f;
    p->unk_EA = 3;
    p->unk_118 = 0.25f;
    p->damage.unk_28 = 0x14;
    p->damage.unk_2A = 0xE;
    if (p->damage.max_health == 0) {
        p->damage.max_health = 1;
        p->damage.health = 1.1f;
    }
    p->damage.unk_09 = 1;
    p->damage.damage = 1;
    f6 = p->unk_1A8;
    p->damage.aim_height = 0.5f;
    p->damage.hit_delay = 0x19;
    p->unk_1DC = 0.0027222224f;
    p->unk_1F0 = D_L24_001DD670;
    p->unk_1F4 = D_L24_001DD674;
    p->unk_1FC = -(f6 + 0.15f);
    p->unk_204 = 0.2f;
    p->unk_200 = 0.2f;
    p->unk_214 = 0.00100000005f;
    p->unk_1F8 = f6;
    a0->scale = a0->pclass->scale * 0.75f;
    p->position = a0->position;
    p->unk_198 = 1;
    p->unk_1BC = 0;
    p->unk_194 = 0;
    hover_enemy_try_change_mode(a0);
    hover_enemy_stagger_group_us(a0);
}
/* localdecomp:end func_L24_00358D68 */
