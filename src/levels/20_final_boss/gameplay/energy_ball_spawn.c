#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_003F9C10 */
typedef struct {
    u8 b[16];
} __attribute__((aligned(16))) Q16;

typedef struct {
    Q16 a;
    Q16 b;
} __attribute__((aligned(16))) Q32;

extern struct Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(struct Moby *, u8 *);
extern void moby_sounds_stop(struct Moby *, s32);

/* Spawns a lobbed energy ball (class 0x1DF8) at position src2 with velocity src1 and gravity f,
   following self. It starts 1 unit up at size 0.35, with no collision. Returns the moby, or 0 if
   none was free. */
struct Moby *energy_ball_spawn(u8 *parent, Q16 *velocity, Q16 *position, f32 gravity) {
    Q32 args;
    struct Moby *ball;
    struct EnergyBallVars *pvars;

    args.a = *velocity;
    args.b = *position;
    ball = moby_spawn(0x1DF8, 0x20);
    if (ball != 0) {
        pvars = ball->pvar;
        moby_follow_parent(ball, parent);
        *(Q16 *)&ball->position = args.b;
        ball->mode_flags = (ball->mode_flags | 0x41) & 0xEFFF;
        ball->collision = 0;
        ball->position.z = ball->position.z + 1.0f;
        moby_sounds_stop(ball, 1);
        *(Q16 *)&pvars->unk_10 = args.a;
        pvars->gravity = gravity;
        pvars->unk_00 = 0.35f;
    }
    return ball;
}
/* localdecomp:end func_L20_003F9C10 */
