#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L30_00359418 */
typedef struct {
    /* 0x00 */ s32 gate_moby;
    /* 0x04 */ s32 watched_moby;
    /* 0x08 */ char unk_08[0x3C];
    /* 0x44 */ s32 help_cuboid;
    /* 0x48 */ s32 weapon_cuboid;
    /* 0x4C */ char unk_4C[0x54];
    /* 0xA0 */ s32 delay_frames;
    /* 0xA4 */ char unk_A4[0x18];
    /* 0xBC */ s32 sound_slot;
} VidcomicLevel32EventVars;
extern u8 *moby_array;
extern s32 frame_counter;
extern u8 hero_position[];
extern u8 sound_slots_base[];
extern void moby_set_triggered(void *, s32);
extern s32 point_in_cuboid(void *, s32, s32);
extern void vidcomic_help_show_once(int, int);
extern s32 level_l01_sound_play(s32, s32, void *, s32);
extern void sound_stop(s32);
/* Level 32 events: triggers one moby after another has been gone for 100 frames, shows a help
   message in a cuboid, plays a sound while the hero is in state 0xAD, and hands him weapon 3
   with 20 ammo if he is in a second cuboid during the first frames. */
void vidcomic_level32_update(struct Moby *controller) {
    VidcomicLevel32EventVars *vars = controller->pvar;
    struct VidcomicLevel32Ratchet *ratchet;
    s32 sound_slot;
    if (vars->gate_moby != 0) {
        if (vars->watched_moby != 0 && moby_array[(vars->watched_moby << 8) + 0x20] >= 0xFD) {
            if (vars->delay_frames < 0x65) {
                vars->delay_frames++;
            }
        }
        if (vars->delay_frames >= 0x65) {
            moby_set_triggered(moby_array + (vars->gate_moby << 8), 1);
        } else {
            moby_set_triggered(moby_array + (vars->gate_moby << 8), 0);
        }
    }
    if (point_in_cuboid(hero_position, vars->help_cuboid, 0)) {
        vidcomic_help_show_once(0xCA3, 0x66);
    }
    ratchet = hero_position - 0x80;
    if (ratchet->state == 0xAD) {
        if (vars->sound_slot == -1 || sound_slots_base[vars->sound_slot * 0x80 + 0xD0] == 0) {
            vars->sound_slot = level_l01_sound_play(0x11, 4, ratchet->body_moby, 0);
        }
    } else {
        sound_slot = vars->sound_slot;
        if (sound_slot != -1 && sound_slots_base[sound_slot * 0x80 + 0xD0] != 0) {
            sound_stop(sound_slot);
            vars->sound_slot = -1;
        }
    }
    if (point_in_cuboid(hero_position, vars->weapon_cuboid, 0) && frame_counter < 0x1E) {
        struct VidcomicLevel32HeroData *hero_data = hero_position - 0x80;
        hero_data->vidcomic_weapon = 3;
        hero_data->vidcomic_ammo = 0x14;
    }
}
/* localdecomp:end func_L30_00359418 */
