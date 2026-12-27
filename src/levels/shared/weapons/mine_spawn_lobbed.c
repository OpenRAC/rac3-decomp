#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L39_00537998 */

extern struct Moby *moby_spawn(s32, s32);
extern void moby_update_bounds(struct Moby *);
extern f32 rand_range_mp(f32, f32);
extern f32 mine_lobbed_scale;
__asm__(".extern D_L39_0024AD90, 4");
extern s32 frame_count_mp;

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2544];
    /* 0x2544 */ u16 unk_2544;
} MineSpawnLobbedPlayer;


/* Spawns a shot moby (class 0x1099, probably a mine) for player at position pos and returns it,
   or 0 if no moby is free. With lobbed set the shot is launched with the given velocity and
   start tick, as vehicles or turrets lob it. */
struct Moby *mine_spawn_lobbed(s32 owner, MineSpawnLobbedPlayer *player, vu0_q *pos, vu0_q *velocity, s32 lobbed, s32 start_tick) {
    struct Moby *moby;
    struct MineVars *pvars;

    moby = moby_spawn(0x1099, 0x80);
    if (moby != 0) {
        pvars = moby->pvar;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x7F;
        *(s32 *)&moby->parent = owner;
        moby->scale *= 0.5f;
        moby->in_view = 1;
        moby->state = 0;
        pvars->unk_36 = 0;
        if (lobbed != 0) {
            moby->scale = moby->pclass->scale * mine_lobbed_scale;
            *(vu0_q *)&pvars->unk_00 = *velocity;
            pvars->unk_51 = 1;
            pvars->start_tick = start_tick;
        }
        pvars->player_index = player->unk_2544;
        *(s32 *)&moby->guber = *(s32 *)player;
        moby->glow_color = 0;
        moby->mode_flags |= 0x10;
        *(vu0_q *)&moby->position = *pos;
        pvars->unk_38 = rand_range_mp(0.020943953f, 0.06283186f);
        {
            s32 d;
            f32 t = rand_range_mp(0.020943953f, 0.06283186f);
            f32 z = 0.0f;
            d = frame_count_mp;
            pvars->unk_64 = z;
            pvars->unk_3C = t;
            pvars->unk_60 = z;
            pvars->unk_70 = z;
            pvars->unk_6C = z;
            pvars->unk_5C = d;
            pvars->unk_68 = -1;
        }
        moby->collision = 0;
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L39_00537998 */
