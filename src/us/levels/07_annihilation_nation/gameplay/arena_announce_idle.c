#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_00334780 */
extern void sound_stream_queue_add(u8, u8 *, s32, s32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xE0];
    /* 0xE0 */ s32 flags;
} ArenaAnnounceIdleData;


/* Picks a voice line for the moby by calling `sound_stream_queue_add`: lines 0x3D and 0x3E once when flag
 * 1 is set, line 0x3C when it is not, else a random line 0x62-0x68 half the time; returns 1 if one
 * was played, else 0. */
s32 arena_announce_idle_us(struct Moby *a0) {
    u8 *st = a0->pvar;
    s32 flags = ((ArenaAnnounceIdleData *)st)->flags;

    if (flags & 1) {
        if ((flags & 2) == 0) {
            sound_stream_queue_add(0x3D, a0, 0, 0x78);
            sound_stream_queue_add(0x3E, a0, 0, 0x2D0);
            ((ArenaAnnounceIdleData *)st)->flags |= 2;
            return 1;
        }
    }
    if (((st[0xE0] ^ 1) & 1) != 0) {
        sound_stream_queue_add(0x3C, a0, 0, 0x78);
        ((ArenaAnnounceIdleData *)st)->flags |= 1;
        return 1;
    }
    if (rand_below_us(2) != 0) {
        sound_stream_queue_add(rand_int_us(0x62, 0x69), a0, 0, 0x78);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L07_00334780 */
