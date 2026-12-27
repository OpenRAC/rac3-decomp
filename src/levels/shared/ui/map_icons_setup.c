#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/map_icons_setup.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"





extern struct MapState map_state;
extern s32 level_current;
extern u8 level_visited[];
extern s32 map_level_icon_lists[];
extern struct Hero hero;
extern struct MapSavedIconPositions map_saved_icon_positions[];
extern u8 map_saved_icon_flags[];
extern struct Moby *map_icon_mobys[];
typedef struct {
    u8 *p;
} P_001DFF38;
extern P_001DFF38 D_L01_001DFF38;
extern u8 map_hero_override_enabled;
__asm__(".extern D_L01_001D7B6C, 1");
extern u8 map_icon_override_enabled;
__asm__(".extern D_L01_001D7B78, 1");
extern f32 map_fixed_icon_1000_x;
__asm__(".extern D_L01_001D76E0, 4");
extern f32 map_fixed_icon_1000_y;
__asm__(".extern D_L01_001D76E4, 4");
extern f32 map_fixed_icon_999_x;
__asm__(".extern D_L01_001D76E8, 4");
extern f32 map_fixed_icon_999_y;
__asm__(".extern D_L01_001D76EC, 4");
extern f32 map_fixed_icon_998_x;
__asm__(".extern D_L01_001D76F0, 4");
extern f32 map_fixed_icon_998_y;
__asm__(".extern D_L01_001D76F4, 4");
extern f32 map_fixed_icon_997_x;
__asm__(".extern D_L01_001D76F8, 4");
extern f32 map_fixed_icon_997_y;
__asm__(".extern D_L01_001D76FC, 4");
extern f32 map_fixed_icon_996_x;
__asm__(".extern D_L01_001D7700, 4");
extern f32 map_fixed_icon_996_y;
__asm__(".extern D_L01_001D7704, 4");
extern f32 map_fixed_icon_995_x;
__asm__(".extern D_L01_001D7708, 4");
extern f32 map_fixed_icon_995_y;
__asm__(".extern D_L01_001D770C, 4");
extern f32 map_fixed_icon_994_x;
__asm__(".extern D_L01_001D7710, 4");
extern f32 map_fixed_icon_994_y;
__asm__(".extern D_L01_001D7714, 4");
extern f32 map_fixed_icon_993_x;
__asm__(".extern D_L01_001D7718, 4");
extern f32 map_fixed_icon_993_y;
__asm__(".extern D_L01_001D771C, 4");
extern f32 map_fixed_icon_992_x;
__asm__(".extern D_L01_001D7720, 4");
extern f32 map_fixed_icon_992_y;
__asm__(".extern D_L01_001D7724, 4");
extern f32 map_fixed_icon_991_x;
__asm__(".extern D_L01_001D7728, 4");
extern f32 map_fixed_icon_991_y;
__asm__(".extern D_L01_001D772C, 4");
extern f32 map_fixed_icon_990_x;
__asm__(".extern D_L01_001D7730, 4");
extern f32 map_fixed_icon_990_y;
__asm__(".extern D_L01_001D7734, 4");
extern f32 map_fixed_icon_989_x;
__asm__(".extern D_L01_001D7738, 4");
extern f32 map_fixed_icon_989_y;
__asm__(".extern D_L01_001D773C, 4");
extern f32 map_fixed_icon_988_x;
__asm__(".extern D_L01_001D7740, 4");
extern f32 map_fixed_icon_988_y;
__asm__(".extern D_L01_001D7744, 4");
extern f32 map_fixed_icon_987_x;
__asm__(".extern D_L01_001D7748, 4");
extern f32 map_fixed_icon_987_y;
__asm__(".extern D_L01_001D774C, 4");
extern f32 map_fixed_icon_986_x;
__asm__(".extern D_L01_001D7750, 4");
extern f32 map_fixed_icon_986_y;
__asm__(".extern D_L01_001D7754, 4");
extern f32 map_fixed_icon_985_x;
__asm__(".extern D_L01_001D7758, 4");
extern f32 map_fixed_icon_985_y;
__asm__(".extern D_L01_001D775C, 4");
extern f32 map_fixed_icon_984_x;
__asm__(".extern D_L01_001D7760, 4");
extern f32 map_fixed_icon_984_y;
__asm__(".extern D_L01_001D7764, 4");
extern f32 map_fixed_icon_983_x;
__asm__(".extern D_L01_001D7768, 4");
extern f32 map_fixed_icon_983_y;
__asm__(".extern D_L01_001D776C, 4");
extern f32 map_fixed_icon_982_x;
__asm__(".extern D_L01_001D7770, 4");
extern f32 map_fixed_icon_982_y;
__asm__(".extern D_L01_001D7774, 4");
extern f32 map_fixed_icon_980_x;
__asm__(".extern D_L01_001D7780, 4");
extern f32 map_fixed_icon_980_y;
__asm__(".extern D_L01_001D7784, 4");
extern f32 map_fixed_icon_979_x;
__asm__(".extern D_L01_001D7788, 4");
extern f32 map_fixed_icon_979_y;
__asm__(".extern D_L01_001D778C, 4");
extern f32 map_fixed_icon_977_x;
__asm__(".extern D_L01_001D7798, 4");
extern f32 map_fixed_icon_977_y;
__asm__(".extern D_L01_001D779C, 4");
extern f32 map_fixed_icon_976_x;
__asm__(".extern D_L01_001D77A0, 4");
extern f32 map_fixed_icon_976_y;
__asm__(".extern D_L01_001D77A4, 4");
extern f32 map_fixed_icon_965_x;
__asm__(".extern D_L01_001D77A8, 4");
extern f32 map_fixed_icon_965_y;
__asm__(".extern D_L01_001D77AC, 4");
extern f32 map_fixed_icon_964_x;
__asm__(".extern D_L01_001D77B0, 4");
extern f32 map_fixed_icon_964_y;
__asm__(".extern D_L01_001D77B4, 4");
extern f32 map_fixed_icon_963_x;
__asm__(".extern D_L01_001D77B8, 4");
extern f32 map_fixed_icon_963_y;
__asm__(".extern D_L01_001D77BC, 4");
extern f32 map_fixed_icon_954_x;
__asm__(".extern D_L01_001D77C0, 4");
extern f32 map_fixed_icon_954_y;
__asm__(".extern D_L01_001D77C4, 4");
extern f32 map_fixed_icon_953_x;
__asm__(".extern D_L01_001D77C8, 4");
extern f32 map_fixed_icon_953_y;
__asm__(".extern D_L01_001D77CC, 4");
extern f32 map_fixed_icon_950_x;
__asm__(".extern D_L01_001D77D0, 4");
extern f32 map_fixed_icon_950_y;
__asm__(".extern D_L01_001D77D4, 4");
extern f32 map_fixed_icon_946_x;
__asm__(".extern D_L01_001D77D8, 4");
extern f32 map_fixed_icon_946_y;
__asm__(".extern D_L01_001D77DC, 4");
extern f32 map_fixed_icon_942_x;
__asm__(".extern D_L01_001D77E0, 4");
extern f32 map_fixed_icon_942_y;
__asm__(".extern D_L01_001D77E4, 4");
extern f32 map_fixed_icon_941_x;
__asm__(".extern D_L01_001D77E8, 4");
extern f32 map_fixed_icon_941_y;
__asm__(".extern D_L01_001D77EC, 4");
extern f32 map_fixed_icon_943_x;
__asm__(".extern D_L01_001D77F0, 4");
extern f32 map_fixed_icon_943_y;
__asm__(".extern D_L01_001D77F4, 4");
extern f32 map_fixed_icon_940_x;
__asm__(".extern D_L01_001D77F8, 4");
extern f32 map_fixed_icon_940_y;
__asm__(".extern D_L01_001D77FC, 4");
extern f32 map_fixed_icon_939_x;
__asm__(".extern D_L01_001D7800, 4");
extern f32 map_fixed_icon_939_y;
__asm__(".extern D_L01_001D7804, 4");
extern f32 map_fixed_icon_937_x;
__asm__(".extern D_L01_001D7808, 4");
extern f32 map_fixed_icon_937_y;
__asm__(".extern D_L01_001D780C, 4");
extern f32 map_fixed_icon_938_x;
__asm__(".extern D_L01_001D7810, 4");
extern f32 map_fixed_icon_938_y;
extern f32 map_icon_override_x;
__asm__(".extern D_L01_001D7818, 4");
extern f32 map_icon_override_y;
__asm__(".extern D_L01_001D781C, 4");
extern f32 map_hero_override_x;
__asm__(".extern D_L01_001D7B70, 4");
extern f32 map_hero_override_y;
__asm__(".extern D_L01_001D7B74, 4");
extern f32 hud_weapon_ammo_text_x;
__asm__(".extern D_L01_001D8170, 4");
extern f32 hud_weapon_ammo_text_y;
__asm__(".extern D_L01_001D8174, 4");

extern void map_world_to_map(f32 *a, f32 *b, s32 idx, s32 m, f32 x, f32 y);

typedef struct {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ s16 unk_2C;
    /* 0x2E */ u8 pad_2E[0x2];
} MapIconsSetupDataEntry;


/* localdecomp:start func_L01_00438028 */
/* Sets up level `level`'s map icons: picks its icon list, centers the view on the hero when
   `center` is set and this is the current level, then places every icon (fixed spots for the
   negative ids, otherwise the matching moby's position) and marks which are shown. */
void map_icons_setup(s32 level, s32 center) {
    struct MapStateList *icon;
    struct MapStateList *shown_icon;
    s32 i;
    s32 j;
    f32 hero_pos[2];
    s32 flags;

    if (level < 61 && level_visited[level] != 0) {
        map_state.list = (struct MapStateList *)map_level_icon_lists[level];
    } else {
        map_state.list = 0;
    }
    if (hero.pos.z != 0.0f && level == level_current && center != 0) {
        map_world_to_map(&hero_pos[0], &hero_pos[1], level, -1, hero.pos.x, hero.pos.y);
        if (map_hero_override_enabled != 0) {
            hero_pos[0] = map_hero_override_x;
            hero_pos[1] = map_hero_override_y;
        }
        map_state.unk_1A8[level] = (s32)(hero_pos[0] * 4096.0f) << 16;
        map_state.unk_29C[level] = (s32)(hero_pos[1] * 4096.0f) << 16;
    } else if (map_state.unk_1A8[level] == 0) {
        map_state.unk_1A8[level] = 0x8000000;
        map_state.unk_29C[level] = 0x8000000;
    }
    if (map_state.list != 0) {
        if (!(map_state.list[0].flags & 4)) {
            i = 0;
            do {
                icon = &map_state.list[i];
                if (map_icon_override_enabled != 0) {
                    icon->x = map_icon_override_x;
                    icon->y = map_icon_override_y;
                }
                else if (icon->id == -1000) { icon->x = map_fixed_icon_1000_x; icon->y = map_fixed_icon_1000_y; }
                else if (icon->id == -999) { icon->x = map_fixed_icon_999_x; icon->y = map_fixed_icon_999_y; }
                else if (icon->id == -998) { icon->x = map_fixed_icon_998_x; icon->y = map_fixed_icon_998_y; }
                else if (icon->id == -997) { icon->x = map_fixed_icon_997_x; icon->y = map_fixed_icon_997_y; }
                else if (icon->id == -996) { icon->x = map_fixed_icon_996_x; icon->y = map_fixed_icon_996_y; }
                else if (icon->id == -995) { icon->x = map_fixed_icon_995_x; icon->y = map_fixed_icon_995_y; }
                else if (icon->id == -994) { icon->x = map_fixed_icon_994_x; icon->y = map_fixed_icon_994_y; }
                else if (icon->id == -993) { icon->x = map_fixed_icon_993_x; icon->y = map_fixed_icon_993_y; }
                else if (icon->id == -992) { icon->x = map_fixed_icon_992_x; icon->y = map_fixed_icon_992_y; }
                else if (icon->id == -991) { icon->x = map_fixed_icon_991_x; icon->y = map_fixed_icon_991_y; }
                else if (icon->id == -990) { icon->x = map_fixed_icon_990_x; icon->y = map_fixed_icon_990_y; }
                else if (icon->id == -989) { icon->x = map_fixed_icon_989_x; icon->y = map_fixed_icon_989_y; }
                else if (icon->id == -988) { icon->x = map_fixed_icon_988_x; icon->y = map_fixed_icon_988_y; }
                else if (icon->id == -987) { icon->x = map_fixed_icon_987_x; icon->y = map_fixed_icon_987_y; }
                else if (icon->id == -986) { icon->x = map_fixed_icon_986_x; icon->y = map_fixed_icon_986_y; }
                else if (icon->id == -985) { icon->x = map_fixed_icon_985_x; icon->y = map_fixed_icon_985_y; }
                else if (icon->id == -984) { icon->x = map_fixed_icon_984_x; icon->y = map_fixed_icon_984_y; }
                else if (icon->id == -983) { icon->x = map_fixed_icon_983_x; icon->y = map_fixed_icon_983_y; }
                else if (icon->id == -982) { icon->x = map_fixed_icon_982_x; icon->y = map_fixed_icon_982_y; }
                else if (icon->id == -980) { icon->x = map_fixed_icon_980_x; icon->y = map_fixed_icon_980_y; }
                else if (icon->id == -979) { icon->x = map_fixed_icon_979_x; icon->y = map_fixed_icon_979_y; }
                else if (icon->id == -977) { icon->x = map_fixed_icon_977_x; icon->y = map_fixed_icon_977_y; }
                else if (icon->id == -976) { icon->x = map_fixed_icon_976_x; icon->y = map_fixed_icon_976_y; }
                else if (icon->id == -975) { icon->x = 0.31f; icon->y = 0.185f; }
                else if (icon->id == -974) { icon->x = 0.19f; icon->y = 0.21f; }
                else if (icon->id == -972) { icon->x = 0.765f; icon->y = 0.89f; }
                else if (icon->id == -973) { icon->x = 0.46f; icon->y = 0.145f; }
                else if (icon->id == -971) { icon->x = 0.54f; icon->y = 0.76f; }
                else if (icon->id == -970) { icon->x = 0.747f; icon->y = 0.04f; }
                else if (icon->id == -969) { icon->x = 0.747f; icon->y = 0.95f; }
                else if (icon->id == -968) { icon->x = 0.465f; icon->y = 0.71f; }
                else if (icon->id == -967) { icon->x = 0.61f; icon->y = 0.65f; }
                else if (icon->id == -966) { icon->x = 0.118f; icon->y = 0.62f; }
                else if (icon->id == -965) { icon->x = map_fixed_icon_965_x; icon->y = map_fixed_icon_965_y; }
                else if (icon->id == -964) { icon->x = map_fixed_icon_964_x; icon->y = map_fixed_icon_964_y; }
                else if (icon->id == -963) { icon->x = map_fixed_icon_963_x; icon->y = map_fixed_icon_963_y; }
                else if (icon->id == -962) { icon->x = 0.485f; icon->y = 0.582f; }
                else if (icon->id == -961) { icon->x = 0.785f; icon->y = 0.145f; }
                else if (icon->id == -960) { icon->x = 0.46f; icon->y = 0.145f; }
                else if (icon->id == -959) { icon->x = 0.0925f; icon->y = 0.575f; }
                else if (icon->id == -958) { icon->x = 0.7f; icon->y = 0.053f; }
                else if (icon->id == -957) { icon->x = 0.68f; icon->y = 0.135f; }
                else if (icon->id == -936) { icon->x = 0.865f; icon->y = 0.603f; }
                else if (icon->id == -935) { icon->x = 0.05f; icon->y = 0.56f; }
                else if (icon->id == -956) { icon->x = 0.55f; icon->y = 0.77f; }
                else if (icon->id == -955) { icon->x = 0.61f; icon->y = 0.74f; }
                else if (icon->id == -954) { icon->x = map_fixed_icon_954_x; icon->y = map_fixed_icon_954_y; }
                else if (icon->id == -953) { icon->x = map_fixed_icon_953_x; icon->y = map_fixed_icon_953_y; }
                else if (icon->id == -952) { icon->x = 0.44f; icon->y = 0.266f; }
                else if (icon->id == -951) { icon->x = 0.63f; icon->y = 0.266f; }
                else if (icon->id == -950) { icon->x = map_fixed_icon_950_x; icon->y = map_fixed_icon_950_y; }
                else if (icon->id == -940) { icon->x = map_fixed_icon_940_x; icon->y = map_fixed_icon_940_y; }
                else if (icon->id == -937) { icon->x = map_fixed_icon_937_x; icon->y = map_fixed_icon_937_y; }
                else if (icon->id == -938) { icon->x = map_fixed_icon_938_x; icon->y = map_fixed_icon_938_y; }
                else if (icon->id == -949) { icon->x = 0.62f; icon->y = 0.34f; }
                else if (icon->id == -948) { icon->x = 0.92f; icon->y = 0.08f; }
                else if (icon->id == -947) { icon->x = 0.89f; icon->y = 0.96f; }
                else if (icon->id == -946) { icon->x = map_fixed_icon_946_x; icon->y = map_fixed_icon_946_y; }
                else if (icon->id == -944) { icon->x = 0.5f; icon->y = 0.0655f; }
                else if (icon->id == -943) { icon->x = map_fixed_icon_943_x; icon->y = map_fixed_icon_943_y; }
                else if (icon->id == -942) { icon->x = map_fixed_icon_942_x; icon->y = map_fixed_icon_942_y; }
                else if (icon->id == -941) { icon->x = map_fixed_icon_941_x; icon->y = map_fixed_icon_941_y; }
                else if (icon->id == -939) { icon->x = map_fixed_icon_939_x; icon->y = map_fixed_icon_939_y; }
                else if (icon->id == -945) { icon->x = 0.712f; icon->y = 0.13f; }
                else {
                        if (level == level_current) {
                            struct Moby *u = map_icon_mobys[icon->id];
                            if (u != 0) {
                                map_world_to_map(&map_state.list[i].x, &map_state.list[i].y, level, -1, u->position.x, u->position.y);
                                map_state.list[i].z = map_icon_mobys[icon->id]->rotation.z;
                            }
                        } else {
                            map_world_to_map(&map_state.list[i].x, &map_state.list[i].y, level, -1, map_saved_icon_positions[icon->id].x, map_saved_icon_positions[icon->id].y);
                            map_state.list[i].z = map_saved_icon_positions[icon->id].z;
                        }
                    }
                i++;
            } while (!(map_state.list[i].flags & 4));
        }
        {
            for (j = 0; !(map_state.list[j].flags & 4); j++) {
                shown_icon = &map_state.list[j];
                shown_icon->unk_24 = 0;
                flags = shown_icon->flags;
                shown_icon->flags = flags & ~0x10;
                if (shown_icon->unk_02 == -1) {
                    shown_icon->unk_24 = 1;
                } else {
                    shown_icon->unk_24 = ((MapIconsSetupDataEntry *)D_L01_001DFF38.p)[shown_icon->unk_02].unk_2C == 1;
                }
                if (shown_icon->flags & 0x1000) {
                    if ((map_saved_icon_flags[shown_icon->id * 16] ^ 1) & 1) {
                        shown_icon->unk_24 = 0;
                    }
                }
                if (map_state.list[j].text_id != 0) {
                    map_state.list[j].flags |= 0x10;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00438028 */
