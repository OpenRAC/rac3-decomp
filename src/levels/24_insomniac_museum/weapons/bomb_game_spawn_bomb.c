#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L24_003B87F0 */
extern struct Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(struct Moby *, u8 *);
extern void moby_set_state(struct Moby *, s32, s32);

/* Spawns a bomb (class 0x1B9B) at the owner's position, with the given blast size, and starts it
   in state 2. Returns it, or 0 if no moby slot is free. */
struct Moby *bomb_game_spawn_bomb(struct Moby *owner, float blast_size) {
    struct Moby *bomb = moby_spawn(0x1B9B, 0x80);
    struct BombGameBombVars *pvars;

    if (bomb != 0) {
        pvars = bomb->pvar;
        moby_follow_parent(bomb, owner);
        bomb->position = owner->position;
        pvars->blast_size = blast_size;
        bomb->parent = owner;
        moby_set_state(bomb, 2, -1);
    }
    return bomb;
}
/* localdecomp:end func_L24_003B87F0 */
