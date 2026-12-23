#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003BA500 (src/levels/07_annihilation_nation/L07_003B9A90.c): the random timer is 60 + 120 frames, not 50 + 100 */
/* localdecomp:start func_L07_003B8C10 */
typedef struct { u8 pad[0x2850]; s32 health; } ArenaChallengeHero;
extern ArenaChallengeHero hero_us;
extern void floor_switch_reset(u8 *, s32);
extern void extending_platform_reset(u8 *);
extern void arena_sliding_block_attach(u8 *, s32, u8 *);
extern void arena_object_placer_start(u8 *, s32, u8 *);
extern void arena_hover_enemy_start(u8 *, s32, u8 *);
extern void laser_bot_respawn(u8 *, s32, u8 *);
extern void arena_blade_enemy_start(u8 *, s32, u8 *);
extern void beam_turret_activate(u8 *, s32, u8 *);
extern void arena_enemy_161e_revive(u8 *, s32, u8 *);
extern void blade_bot_respawn(u8 *, s32, u8 *);
extern void moby_enable_if_flagged(u8 *, s32, u8 *);
extern void camera_volume_trigger_start(u8 *, s32);
extern void hover_drone_activate(u8 *, s32);
extern s32 func_0037E1D8(s32);
extern void arena_announcer_random_line_us(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern s16 *annihilation_group_members_us[];
extern u8 *annihilation_moby_base_us;
extern u8 *annihilation_moby_end_us;
extern s32 annihilation_last_group_id_us;
extern s32 player_bolts_us[];
void arena_l07_challenge_start_us(u8 *obj, s32 state) {
    u8 *vars = *(u8 **)(obj + 0x68);
    u8 *m;
    s32 index = *(s32 *)(vars + 0x40);
    s16 *list;
    vars[0xAE] = state;
    list = annihilation_group_members_us[index];
    while ((*(s32 *)(vars + 0x40) & 0xFF) != 0xFF &&
           *(s32 *)(vars + 0x40) <= annihilation_last_group_id_us &&
           list != 0 &&
           (list[-1] >= 0 || list == annihilation_group_members_us[*(s32 *)(vars + 0x40)])) {
        m = annihilation_moby_base_us + ((list[0] & 0x7FFF) << 8);
        if (m == 0) break;
        floor_switch_reset(m, vars[0xAE]);
        list++;
    }
    { s16 *second = annihilation_group_members_us[*(s32 *)(vars + 0x44)];
    while ((*(s32 *)(vars + 0x44) & 0xFF) != 0xFF &&
           *(s32 *)(vars + 0x44) <= annihilation_last_group_id_us &&
           second != 0 &&
           (second[-1] >= 0 || second == annihilation_group_members_us[*(s32 *)(vars + 0x44)])) {
        m = annihilation_moby_base_us + ((second[0] & 0x7FFF) << 8);
        if (m == 0) break;
        extending_platform_reset(m);
        second++;
    }
    }
    for (m = annihilation_moby_base_us; m < annihilation_moby_end_us; m += 0x100) {
        if (m[0xB0] == *(s32 *)(vars + 0x4C)) continue;
        switch (*(s16 *)(m + 0xAA)) {
        case 0x1982: arena_sliding_block_attach(m, vars[0xAE], obj); break;
        case 0x1A4A: arena_object_placer_start(m, vars[0xAE], obj); break;
        case 0x19D2:
        case 0x1A85:
        case 0x1D88: arena_hover_enemy_start(m, vars[0xAE], obj); break;
        case 0x19BD:
        case 0x1ADB:
        case 0x1D8A: laser_bot_respawn(m, vars[0xAE], obj); break;
        case 0x19BE:
        case 0x1A9B:
        case 0x1D89: arena_blade_enemy_start(m, vars[0xAE], obj); break;
        case 0x19DA: beam_turret_activate(m, vars[0xAE], obj); break;
        case 0x161E: arena_enemy_161e_revive(m, vars[0xAE], obj); break;
        case 0x1769:
        case 0x1B36:
        case 0x1D8B: blade_bot_respawn(m, vars[0xAE], obj); break;
        case 0x1C34: moby_enable_if_flagged(m, vars[0xAE], obj); break;
        case 0x1A58: camera_volume_trigger_start(m, vars[0xAE]); break;
        case 0x1E26: hover_drone_activate(m, vars[0xAE]); break;
        }
    }
    *(s16 *)(vars + 0xA0) = 0;
    *(s16 *)(vars + 0xA2) = 0;
    *(s16 *)(vars + 0xA4) = 0;
    *(s32 *)(vars + 0x94) = 0;
    *(s32 *)(vars + 0x98) = 0;
    *(s16 *)(vars + 0xA6) = 0;
    *(s16 *)(vars + 0xAA) = 0;
    *(s16 *)(vars + 0xA8) = func_0037E1D8(60) + 120;
    *(s16 *)(vars + 0xAC) = 0;
    hero_us.health = player_bolts_us[2];
    arena_announcer_random_line_us(obj);
    moby_set_state(obj, 2, -1);
}
/* localdecomp:end func_L07_003B8C10 */
