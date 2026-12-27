#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003B9F50 */
extern struct Hero hero_us;
extern s32 player_bolts_us[];
__asm__(".extern D_00142660, 16");
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern s32 sound_stream_queue_add(s32, void *, s32, s32);

/* Picks a random spoken line (`sound_stream_queue_add`) for the moby: low-health lines when the hero's
 * health drops under a fraction of the level value, otherwise lines keyed on the hero's target
 * class. Each line is tracked by a flag bit so it is said once. */
void arena_announcer_damage_line_us(void *moby) {
    struct Moby *obj = moby;
    struct ArenaAnnouncerVars *vars = obj->pvar;
    struct Moby *target;

    if ((player_bolts_us[2] >> 3) >= hero_us.health) {
        switch (rand_below_us(3)) {
        case 0:
            if (!(vars->flags & 0x40)) {
                sound_stream_queue_add(0x59, obj, 0, 0x78);
                vars->flags |= 0x40;
                return;
            }
        case 1:
            if (!(vars->flags & 0x80)) {
                sound_stream_queue_add(0x5A, obj, 0, 0x78);
                vars->flags |= 0x80;
                return;
            }
            break;
        }
    }
    if ((player_bolts_us[2] >> 2) >= hero_us.health) {
        switch (rand_below_us(3)) {
        case 0:
            if (!(vars->flags & 0x100)) {
                sound_stream_queue_add(0x57, obj, 0, 0x78);
                vars->flags |= 0x100;
                return;
            }
        case 1:
            if (!(vars->flags & 0x200)) {
                sound_stream_queue_add(0x58, obj, 0, 0x78);
                vars->flags |= 0x200;
                return;
            }
            break;
        }
    }
    target = hero_us.attacker;
    if (target != 0) {
        switch (target->oclass) {
        case 0x197E:
            if (rand_below_us(5) == 0) {
                sound_stream_queue_add(0x5B, obj, 0, 0x78);
                return;
            }
        case 0x1A85:
        case 0x1ADB:
        case 0x1B36:
        case 0x1D88:
        case 0x1D89:
        case 0x1D8B:
            sound_stream_queue_add((u8)rand_int_us(0x54, 0x56), obj, 0, 0x78);
            return;
        }
    }
    sound_stream_queue_add((u8)rand_int_us(0x52, 0x53), obj, 0, 0x78);
}
/* localdecomp:end func_L07_003B9F50 */
