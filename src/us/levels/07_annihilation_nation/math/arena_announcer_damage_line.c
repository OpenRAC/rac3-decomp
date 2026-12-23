#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003BB840 (src/levels/07_annihilation_nation/L07_003BB360.c) */
/* localdecomp:start func_L07_003B9F50 */
typedef struct ArenaAnnouncerDamageHero {
    u8 pad0[0x2808];
    u8 *target;
    u8 pad280C[0x2850 - 0x280C];
    s32 health;
} ArenaAnnouncerDamageHero;
extern ArenaAnnouncerDamageHero hero_us;
extern s32 player_bolts_us[];
__asm__(".extern D_00142660, 16");
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern s32 sound_stream_queue_add(s32, void *, s32, s32);

/* Picks a random spoken line (`sound_stream_queue_add`) for the moby: low-health lines when the hero's
 * health drops under a fraction of the level value, otherwise lines keyed on the hero's target
 * class. Each line is tracked by a flag bit so it is said once. */
void arena_announcer_damage_line_us(void *arg0) {
    u8 *obj = (u8 *)arg0;
    u8 *vars = *(u8 **)(obj + 0x68);
    u8 *target;

    if ((player_bolts_us[2] >> 3) >= hero_us.health) {
        switch (func_0037E1D8(3)) {
        case 0:
            if (!(*(u16 *)(vars + 0xA4) & 0x40)) {
                sound_stream_queue_add(0x59, obj, 0, 0x78);
                *(u16 *)(vars + 0xA4) |= 0x40;
                return;
            }
        case 1:
            if (!(*(u16 *)(vars + 0xA4) & 0x80)) {
                sound_stream_queue_add(0x5A, obj, 0, 0x78);
                *(u16 *)(vars + 0xA4) |= 0x80;
                return;
            }
            break;
        }
    }
    if ((player_bolts_us[2] >> 2) >= hero_us.health) {
        switch (func_0037E1D8(3)) {
        case 0:
            if (!(*(u16 *)(vars + 0xA4) & 0x100)) {
                sound_stream_queue_add(0x57, obj, 0, 0x78);
                *(u16 *)(vars + 0xA4) |= 0x100;
                return;
            }
        case 1:
            if (!(*(u16 *)(vars + 0xA4) & 0x200)) {
                sound_stream_queue_add(0x58, obj, 0, 0x78);
                *(u16 *)(vars + 0xA4) |= 0x200;
                return;
            }
            break;
        }
    }
    target = hero_us.target;
    if (target != 0) {
        switch (*(s16 *)(target + 0xAA)) {
        case 0x197E:
            if (func_0037E1D8(5) == 0) {
                sound_stream_queue_add(0x5B, obj, 0, 0x78);
                return;
            }
        case 0x1A85:
        case 0x1ADB:
        case 0x1B36:
        case 0x1D88:
        case 0x1D89:
        case 0x1D8B:
            sound_stream_queue_add((u8)func_0037E208(0x54, 0x56), obj, 0, 0x78);
            return;
        }
    }
    sound_stream_queue_add((u8)func_0037E208(0x52, 0x53), obj, 0, 0x78);
}
/* localdecomp:end func_L07_003B9F50 */
