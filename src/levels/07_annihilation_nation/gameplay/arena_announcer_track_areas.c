#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

typedef struct { f32 f0; s16 h4; } EnemyDamageRecord;

typedef struct ArenaAnnouncerVars {
    u8 pad[0xA4];
    u16 flags;
} ArenaAnnouncerVars;


/* localdecomp:start func_L07_003BB360 */
extern u8 hero_position[];
s32 point_in_cuboid(void *, s32, s32);

/* Records in pvars +0xA0 which of the 16 cuboids the hero has entered for the first time this
   frame, and adds them to the seen mask at +0xA2. */
void arena_announcer_track_areas(void *moby) {
    u8 *vars;
    s32 *cuboid_id;
    s32 i;

    vars = *(u8 **)((u8 *)moby + 0x68);
    *(u16 *)(vars + 0xA0) = 0;
    cuboid_id = (s32 *)(vars + 0x50);
    i = 0;
    do {
        do {
            if (((((*(s16 *)(vars + 0xA2)) >> i) ^ 1) & 1) != 0) {
                if (point_in_cuboid(hero_position, *cuboid_id, 0) != 0) {
                    *(u16 *)(vars + 0xA0) |= (1 << i);
                }
            }
        } while (0);
        i++;
        cuboid_id++;
    } while (i < 16);
    *(u16 *)(vars + 0xA2) |= *(u16 *)(vars + 0xA0);
}
/* localdecomp:end func_L07_003BB360 */
