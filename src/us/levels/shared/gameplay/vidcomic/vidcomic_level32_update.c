#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/* NTSC-U version of `vidcomic_level32_update`. Constants changed from PAL to NTSC-U: 101 -> 121. */
/* localdecomp:start func_L30_00358310 */
extern u8 *D_L30_001DF71C_00358310;
extern s32 D_L30_001DF2C0_00358310;
extern u8 hero_position_us[];
extern u8 sound_slots_base_us[];
extern void moby_set_triggered(void *, s32);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void vidcomic_help_show_once(int, int);
extern s32 level_l01_sound_play(s32, s32, void *, s32);
extern void sound_stop_us(s32);

/* Per-frame update of a controller moby: sets a linked moby's flag once a counter reaches 121,
 * calls `vidcomic_help_show_once` when the hero is inside a box, plays or stops a sound by the hero's mode
 * 0xAD, and sets two hero fields in another box. */
void vidcomic_level32_update_us(struct Moby *moby) {
    struct ClassL30_00358310Vars *v = moby->pvar;
    struct VidcomicLevel32Ratchet *h;
    s32 id;
    if (v->gate_moby != 0) {
        if (v->watched_moby != 0 && D_L30_001DF71C_00358310[(v->watched_moby << 8) + 0x20] >= 0xFD) {
            if (v->counter < 0x79) {
                v->counter++;
            }
        }
        if (v->counter >= 0x79) {
            moby_set_triggered(D_L30_001DF71C_00358310 + (v->gate_moby << 8), 1);
        } else {
            moby_set_triggered(D_L30_001DF71C_00358310 + (v->gate_moby << 8), 0);
        }
    }
    if (point_in_cuboid_us(hero_position_us, v->help_cuboid, 0)) {
        vidcomic_help_show_once(0xCA3, 0x66);
    }
    h = hero_position_us - 0x80;
    if (h->state == 0xAD) {
        if (v->sound == -1 || sound_slots_base_us[v->sound * 0x80 + 0xD0] == 0) {
            v->sound = level_l01_sound_play(0x11, 4, h->body_moby, 0);
        }
    } else {
        id = v->sound;
        if (id != -1 && sound_slots_base_us[id * 0x80 + 0xD0] != 0) {
            sound_stop_us(id);
            v->sound = -1;
        }
    }
    if (point_in_cuboid_us(hero_position_us, v->weapon_cuboid, 0) && D_L30_001DF2C0_00358310 < 0x1E) {
        struct VidcomicLevel32HeroData *g = hero_position_us - 0x80;
        g->vidcomic_weapon = 3;
        g->vidcomic_ammo = 0x14;
    }
}
/* localdecomp:end func_L30_00358310 */
