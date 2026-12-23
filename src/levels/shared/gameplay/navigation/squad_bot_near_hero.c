#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct SquadOffsetVars {
    u8 pad0[0x10];
    u8 *ptr[5];
    u8 pad1[0xE0 - 0x24];
    u8 item[5][0x10];
} SquadOffsetVars;

/* localdecomp:start func_L39_00558DB8 */
typedef int Q_00558DB8 __attribute__((mode(TI)));
typedef struct SquadBotVector {
    f32 x, y, z, w;
} __attribute__((aligned(16))) SquadBotVector;

__asm__(".extern D_L39_0024B30C, 4");
extern f32 squad_bot_near_hero_distance;
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);

/* When a squad bot is within a set horizontal distance of the hero's moby, writes the flat unit
   vector pointing from the bot towards the hero and returns 1; else returns 0. */
s32 squad_bot_near_hero(u8 *ratchet, u8 *bot, SquadBotVector *direction) {
    if (vec_distance_xy(bot + 0x10, *(u8 **)(ratchet + 0x2524) + 0x10) < squad_bot_near_hero_distance) {
        SquadBotVector delta;
        SquadBotVector d;
        Q_00558DB8 qa, qb, qr;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(SquadBotVector *)(bot + 0x10)));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(SquadBotVector *)(*(u8 **)(ratchet + 0x2524) + 0x10)));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(d) : "j"(qr));
        delta = d;
        direction->x = -delta.x;
        direction->y = -delta.y;
        direction->z = 0.0f;
        vec_set_length(direction, direction, 1.0f);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00558DB8 */
