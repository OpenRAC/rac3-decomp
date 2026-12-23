#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L07_003344E8 */
typedef struct { u8 pad[8]; s32 w8; } S_G2660;
typedef struct { u8 pad0[0x2808]; u8 *target; u8 pad1[0x44]; s32 w2850; } S_G4BE0;
extern S_G2660 player_bolts_us;
extern S_G4BE0 hero_us;
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern s32 sound_stream_queue_add(s32, s32, s32, s32);

/* Picks and starts a line via `sound_stream_queue_add` (id, moby, 0, 0x78): uses health-based lines once
 * each (flags at +0xE0), else a line chosen by the class of the current target, else a random
 * 0x52-0x53 line. */
s32 arena_announce_hero_hurt_us(u8 *a0) {
    u8 *p;
    u8 *t;
    s32 r;

    p = *(u8 **)(a0 + 0x68);
    if ((player_bolts_us.w8 >> 3) >= hero_us.w2850) {
        switch (func_0037E1D8(3)) {
        case 0:
            if (!(*(s32 *)(p + 0xE0) & 0x40)) {
                r = sound_stream_queue_add(0x59, (s32)a0, 0, 0x78);
                *(s32 *)(p + 0xE0) |= 0x40;
                return r;
            }
        case 1:
            if (!(*(s32 *)(p + 0xE0) & 0x80)) {
                r = sound_stream_queue_add(0x5A, (s32)a0, 0, 0x78);
                *(s32 *)(p + 0xE0) |= 0x80;
                return r;
            }
            break;
        }
    }
    if ((player_bolts_us.w8 >> 2) >= hero_us.w2850) {
        switch (func_0037E1D8(3)) {
        case 0:
            if (!(*(s32 *)(p + 0xE0) & 0x100)) {
                r = sound_stream_queue_add(0x57, (s32)a0, 0, 0x78);
                *(s32 *)(p + 0xE0) |= 0x100;
                return r;
            }
        case 1:
            if (!(*(s32 *)(p + 0xE0) & 0x200)) {
                r = sound_stream_queue_add(0x58, (s32)a0, 0, 0x78);
                *(s32 *)(p + 0xE0) |= 0x200;
                return r;
            }
            break;
        }
    }
    t = hero_us.target;
    if (t != 0) {
        switch (*(s16 *)(t + 0xAA)) {
        case 0x1A18:
            if (func_0037E1D8(5) == 0) {
                sound_stream_queue_add(0x5B, (s32)a0, 0, 0x78);
                return;
            }
            sound_stream_queue_add((u8)func_0037E208(0x54, 0x56), (s32)a0, 0, 0x78);
            return;
        case 0x1769:
        case 0x195E:
        case 0x19BE:
        case 0x19D2:
        case 0x1D88:
        case 0x1D89:
        case 0x1D8B:
        case 0x1D8C:
            sound_stream_queue_add((u8)func_0037E208(0x54, 0x56), (s32)a0, 0, 0x78);
            return;
        }
    }
    sound_stream_queue_add((u8)func_0037E208(0x52, 0x53), (s32)a0, 0, 0x78);
}
/* localdecomp:end func_L07_003344E8 */
