#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_level_init.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/cuboid.h"

/* declared by functions of L30_00357DD8.c, which this file was cut from */
extern s16 *moby_groups[];
extern u8 *moby_array;
extern s32 moby_group_total;

/* localdecomp:start func_L30_00358380 */
#include "vu0.h"

typedef struct {
    u8 pad0[0xD4];
    s32 intro_playing;
    u8 pad1[0xE4 - 0xD8];
    s32 tokens_collected;
    u8 pad2[0xEC - 0xE8];
    void *unk_EC;
    u8 pad3[0xF4 - 0xF0];
    void *unk_F4;
    void *unk_F8;
    s32 moby_group_index;
    u8 pad4[0x120 - 0x100];
    s32 tokens_collected2;
    s32 unk_124;
    s32 checkpoint_ammo;
    s32 unk_12C;
    f32 unk_130;
    f32 unk_134;
    u8 pad5[0x13C - 0x138];
    s32 title_frames_left;
} VidcomicInitVars;


typedef struct {
    s32 number;
    s32 reached;
    s32 cuboid_index;
} VidcomicCheckpointRecord;


__asm__(".extern D_L30_001DDAD0, 4");
extern s32 vidcomic_intro_iris_frames;
extern vu0_q D_L30_001E1430 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001E1430, 16");
extern s32 vidcomic_hud_bar1_value;
extern s32 vidcomic_hud_bar1_max;
extern u8 vidcomic_level_request[];
/* the file declares `player_bolts` as S_00357DD8 (only x60): a per-function alias for the 0x70-0x77 fields */
extern struct PlayerBolts player_bolts;
extern struct Hero hero;
extern s16 music_primary_track[];
extern u8 *cuboid_table;
extern struct Moby *moby_list_first;
extern u8 D_001D546F;

extern s32 vidcomic_health_upgrade_count(void);
extern void stream_stop_all(void);
extern void music_restart_track(s32, s32, s32);
extern void vidcomic_tokens_init(u8 *);
extern void vidcomic_swap_hero_costume(s32);

/* Initialises a vid-comic level for its controller moby: resets the hero's health, numbers the
   tokens and checkpoints, restores the last checkpoint if there is one, finds the special mobys
   and resets the HUD state. */
void vidcomic_level_init(struct Moby *controller) {
    VidcomicInitVars *vars = controller->pvar;
    s16 *entry;
    s32 checkpoint_number = 1;
    struct Moby *other;
    struct Moby *checkpoint;
    VidcomicCheckpointRecord *checkpoint_vars;

    qzero(&D_L30_001E1430);
    controller->update_dist = 0xFF;
    vidcomic_level_request[0] = 0;
    player_bolts.checkpoint_flags &= 0xEF;
    vidcomic_hud_bar1_value = 0;
    vidcomic_hud_bar1_max = 0;
    hero.health = vidcomic_health_upgrade_count() * 20 + 100;
    if (music_primary_track[0] != 0) {
        stream_stop_all();
        music_restart_track(0, 1, 0x400);
    }
    vidcomic_tokens_init(controller);
    vars->intro_playing = 0;
    hero.vidcomic_weapon = 0;
    hero.vidcomic_ammo = 0;
    for (entry = moby_groups[vars->moby_group_index];
         (vars->moby_group_index & 0xFF) != 0xFF && vars->moby_group_index <= moby_group_total && entry != 0
         && (entry[-1] >= 0 || entry == moby_groups[vars->moby_group_index]); entry++) {
        checkpoint = (struct Moby *)(moby_array + ((*entry & 0x7FFF) << 8));
        if (checkpoint == 0) {
            break;
        }
        checkpoint_vars = checkpoint->pvar;
        checkpoint_vars->number = checkpoint_number;
        checkpoint_vars->reached = 0;
        checkpoint_number++;
        if (player_bolts.checkpoint_flags & 0x80) {
            vidcomic_swap_hero_costume(1);
            D_001D546F = 1;
        }
        if (player_bolts.checkpoint_id == checkpoint_vars->number) {
            checkpoint_vars->reached = 1;
            hero.vidcomic_weapon = player_bolts.checkpoint_weapon;
            hero.vidcomic_ammo = player_bolts.checkpoint_ammo;
            hero.vidcomic_flags = player_bolts.checkpoint_flags;
            *(vu0_q *)&hero.pos = *(vu0_q *)&((Cuboid *)cuboid_table)[checkpoint_vars->cuboid_index].position;
        }
    }
    player_bolts.checkpoint_time = player_bolts.level_time;
    for (other = moby_list_first; other != 0; other = other->next) {
        if (other->oclass == 0x1363) {
            vars->unk_F8 = other;
        }
        if (other->oclass == 0x1AB2) {
            vars->unk_EC = other;
        }
        if (other->oclass == 0x1F5D) {
            vars->unk_F4 = other;
        }
    }
    vars->unk_124 = -100;
    vars->tokens_collected2 = vars->tokens_collected;
    vars->checkpoint_ammo = player_bolts.checkpoint_ammo;
    vars->unk_130 = 1.0f;
    vars->unk_12C = -100;
    vars->unk_134 = 1.0f;
    vars->title_frames_left = vidcomic_intro_iris_frames;
}
/* localdecomp:end func_L30_00358380 */
