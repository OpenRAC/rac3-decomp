#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "structs/moby.h"
#include "structs/annihilation_nation_records.h"

/* localdecomp:start func_L07_00334B78 */
extern s32 rand_below_us(s32);
extern s32 sound_stream_queue_add(s32, u8 *, s32, s32);

/* Picks a one-shot voice line for a moby: if flag 0x10000 is set plays id 0x32 and clears it,
 * otherwise a random roll plays id 0x33, 0x34 or 0x35 once each (tracked by flag bits), the 0x34
 * and 0x35 cases depending on a1 or a field. */
void arena_announce_weapon_change_us(struct Moby *a0, s32 a1) {
    struct ArenaAnnounceWeaponChangeRecord *s = a0->pvar;
    s32 f;

    f = s->said_lines & 0xFFFF7FFF;
    s->said_lines = f;
    if ((f & 0x10000) != 0) {
        sound_stream_queue_add(0x32, a0, 0, 0x78);
        s->said_lines &= 0xFFFEFFFF;
    } else {
        switch (rand_below_us(6)) {
        case 0:
            if ((s->said_lines & 0x1000) == 0) {
                sound_stream_queue_add(0x33, a0, 0, 0x78);
                s->said_lines |= 0x1000;
            }
            break;
        case 1:
            switch (a1) {
            case 0x13:
            case 0x27:
            case 0x3F:
            case 0x97:
                if ((s->said_lines & 0x2000) == 0) {
                    sound_stream_queue_add(0x34, a0, 0, 0x78);
                    s->said_lines |= 0x2000;
                }
                break;
            }
            break;
        case 2:
            if (s->roulette_next >= 3) {
                if ((s->said_lines & 0x4000) == 0) {
                    sound_stream_queue_add(0x35, a0, 0, 0x78);
                    s->said_lines |= 0x4000;
                }
            }
            break;
        }
    }
}
/* localdecomp:end func_L07_00334B78 */
