#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L20_003F9C10 */
typedef struct {
    u8 b[16];
} __attribute__((aligned(16))) Q16;

typedef struct {
    Q16 a;
    Q16 b;
} __attribute__((aligned(16))) Q32;

extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void moby_sounds_stop(u8 *, s32);

/* Spawns a lobbed energy ball (class 0x1DF8) at position src2 with velocity src1 and gravity f,
   following self. It starts 1 unit up at size 0.35, with no collision. Returns the moby, or 0 if
   none was free. */
u8 *energy_ball_spawn(u8 *parent, Q16 *velocity, Q16 *position, f32 gravity) {
    Q32 args;
    u8 *ball;
    u8 *pvars;

    args.a = *velocity;
    args.b = *position;
    ball = moby_spawn(0x1DF8, 0x20);
    if (ball != 0) {
        pvars = *(u8 **)(ball + 0x68);
        moby_follow_parent(ball, parent);
        *(Q16 *)(ball + 0x10) = args.b;
        *(s16 *)(ball + 0x34) = (*(u16 *)(ball + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(ball + 0x98) = 0;
        *(f32 *)(ball + 0x18) = *(f32 *)(ball + 0x18) + 1.0f;
        moby_sounds_stop(ball, 1);
        *(Q16 *)(pvars + 0x10) = args.a;
        *(f32 *)(pvars + 4) = gravity;
        *(f32 *)(pvars + 0) = 0.35f;
    }
    return ball;
}
/* localdecomp:end func_L20_003F9C10 */
