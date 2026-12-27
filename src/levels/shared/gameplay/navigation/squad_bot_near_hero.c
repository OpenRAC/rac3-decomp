#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/hero.h"


/* localdecomp:start func_L39_00558DB8 */

__asm__(".extern D_L39_0024B30C, 4");
extern f32 squad_bot_near_hero_distance;
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);


typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
} SquadBotNearHeroRatchetUnk2524;


/* When a squad bot is within a set horizontal distance of the hero's moby, writes the flat unit
   vector pointing from the bot towards the hero and returns 1; else returns 0. */
s32 squad_bot_near_hero(struct Hero *ratchet, struct Moby *bot, vu0_v4 *direction) {
    if (vec_distance_xy(&bot->position, *(u8 **)&ratchet->unk_2524 + 0x10) < squad_bot_near_hero_distance) {
        vu0_v4 delta;
        vu0_v4 d;
        vu0_q qa, qb, qr;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(bot->position));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(((SquadBotNearHeroRatchetUnk2524 *)*(u8 **)&ratchet->unk_2524)->unk_10));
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
