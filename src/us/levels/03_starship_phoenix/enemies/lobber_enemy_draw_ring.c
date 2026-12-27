#include "common.h"
#include "names/us/levels/level_03.h"
#include "vu0.h"
#include "structs/starship_phoenix_records.h"
#include "structs/enemies_types.h"

extern void func_U_L03_003F9820(void *, f32);
extern void func_U_L03_003F75F8(void *, s32, s32, s32, s32, f32);

/* localdecomp:start func_U_L03_0039FEF0 */
typedef struct {
    /* 0x000 */ unsigned char pad0[0x308];
    /* 0x308 */ float t;
    /* 0x30C */ unsigned char pad30C[6];
    /* 0x312 */ unsigned char a;
} LobberRingVars;

/* Draw callback: draws a ring on the ground under the lobber, scrolling its texture; opacity
   follows the counter at pvars+0x312. */
void lobber_enemy_draw_ring_us(struct LobberEnemyDrawRingArg0 *arg0) {
    LobberRingVars *s = arg0->unk_68;
    LobberEnemyApproachView l;
    float t;
    func_U_L03_003F9820(&l, 0.75f);
    l.pos = arg0->pos;
    l.unk_28 = -0.85f;
    l.pos.z += 0.85f;
    t = s->t + 0.08f;
    s->t = t;
    if (1.0f < t) {
        s->t = t - 1.0f;
    }
    func_U_L03_003F75F8(&l, 0x28, ((int)(s->a / 15.0f * 255.0f) << 24) | 0xFF4040, 5, 1, s->t);
}
/* localdecomp:end func_U_L03_0039FEF0 */
