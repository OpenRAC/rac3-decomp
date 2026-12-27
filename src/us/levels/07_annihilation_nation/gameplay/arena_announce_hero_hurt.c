#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L07_003344E8 */
extern struct PlayerBolts player_bolts_us;
extern struct Hero hero_us;
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern s32 sound_stream_queue_add(s32, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xE0];
    /* 0xE0 */ s32 unk_E0;
} ArenaAnnounceHeroHurtData;


/*
 * Picks and starts a line via `sound_stream_queue_add` (id, moby, 0, 0x78): uses health-based
 * lines once each (flags), else a line chosen by the class of the current target, else a random
 * 0x52-0x53 line.
 */
s32 arena_announce_hero_hurt_us(struct Moby *a0) {
    ArenaAnnounceHeroHurtData *p;
    struct Moby *t;
    s32 r;

    p = a0->pvar;
    if ((player_bolts_us.max_health >> 3) >= hero_us.health) {
        switch (rand_below_us(3)) {
        case 0:
            if (!(p->unk_E0 & 0x40)) {
                r = sound_stream_queue_add(0x59, (s32)a0, 0, 0x78);
                p->unk_E0 |= 0x40;
                return r;
            }
        case 1:
            if (!(p->unk_E0 & 0x80)) {
                r = sound_stream_queue_add(0x5A, (s32)a0, 0, 0x78);
                p->unk_E0 |= 0x80;
                return r;
            }
            break;
        }
    }
    if ((player_bolts_us.max_health >> 2) >= hero_us.health) {
        switch (rand_below_us(3)) {
        case 0:
            if (!(p->unk_E0 & 0x100)) {
                r = sound_stream_queue_add(0x57, (s32)a0, 0, 0x78);
                p->unk_E0 |= 0x100;
                return r;
            }
        case 1:
            if (!(p->unk_E0 & 0x200)) {
                r = sound_stream_queue_add(0x58, (s32)a0, 0, 0x78);
                p->unk_E0 |= 0x200;
                return r;
            }
            break;
        }
    }
    t = hero_us.attacker;
    if (t != 0) {
        switch (t->oclass) {
        case 0x1A18:
            if (rand_below_us(5) == 0) {
                sound_stream_queue_add(0x5B, (s32)a0, 0, 0x78);
                return;
            }
            sound_stream_queue_add((u8)rand_int_us(0x54, 0x56), (s32)a0, 0, 0x78);
            return;
        case 0x1769:
        case 0x195E:
        case 0x19BE:
        case 0x19D2:
        case 0x1D88:
        case 0x1D89:
        case 0x1D8B:
        case 0x1D8C:
            sound_stream_queue_add((u8)rand_int_us(0x54, 0x56), (s32)a0, 0, 0x78);
            return;
        }
    }
    sound_stream_queue_add((u8)rand_int_us(0x52, 0x53), (s32)a0, 0, 0x78);
}
/* localdecomp:end func_L07_003344E8 */
