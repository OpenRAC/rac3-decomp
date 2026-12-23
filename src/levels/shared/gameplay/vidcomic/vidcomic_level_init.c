#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_level_init.h"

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
    void *xEC;
    u8 pad3[0xF4 - 0xF0];
    void *xF4;
    void *xF8;
    s32 xFC;
    u8 pad4[0x120 - 0x100];
    s32 x120;
    s32 x124;
    s32 x128;
    s32 x12C;
    f32 x130;
    f32 x134;
    u8 pad5[0x13C - 0x138];
    s32 title_frames_left;
} VidcomicInitVars;

typedef struct {
    u8 pad0[0x70];
    u16 level_time;
    u16 checkpoint_time;
    u8 checkpoint_ammo;
    u8 checkpoint_id;
    u8 checkpoint_weapon;
    u8 checkpoint_flags;
} VidcomicCheckpointSave;

typedef struct {
    u8 pad0[0x80];
    vu0_q hero_pos;
    u8 pad1[0x1B04 - 0x90];
    s32 weapon;
    s32 ammo;
    u8 pad2[0x1B38 - 0x1B0C];
    s32 x1B38;
    u8 pad3[0x2850 - 0x1B3C];
    s32 health;
} VidcomicHeroRestore;

typedef struct {
    s32 number;
    s32 reached;
    s32 x8;
} VidcomicCheckpointRecord;

typedef struct VidcomicListMoby {
    u8 pad0[0x28];
    struct VidcomicListMoby *x28;
    u8 pad1[0xAA - 0x2C];
    s16 xAA;
} VidcomicListMoby;

__asm__(".extern D_L30_001DDAD0, 4");
extern s32 vidcomic_intro_iris_frames;
extern vu0_q D_L30_001E1430 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001E1430, 16");
extern s32 vidcomic_hud_bar1_value;
extern s32 vidcomic_hud_bar1_max;
extern u8 vidcomic_level_request[];
/* the file declares `player_bolts` as S_00357DD8 (only x60): a per-function alias for the 0x70-0x77 fields */
extern VidcomicCheckpointSave player_bolts;
extern VidcomicHeroRestore hero;
extern s16 music_primary_track[];
extern s16 *moby_groups[];
extern u8 *moby_array;
extern u8 *cuboid_table;
extern VidcomicListMoby *moby_list_first;
extern s32 moby_group_total;
extern u8 D_001D546F;

extern s32 vidcomic_health_upgrade_count(void);
extern void stream_stop_all(void);
extern void music_restart_track(s32, s32, s32);
extern void vidcomic_tokens_init(u8 *);
extern void vidcomic_swap_hero_costume(s32);

/* Initialises a vid-comic level for its controller moby: resets the hero's health, numbers the
   tokens and checkpoints, restores the last checkpoint if there is one, finds the special mobys
   and resets the HUD state. */
void vidcomic_level_init(u8 *controller) {
    VidcomicInitVars *vars = *(VidcomicInitVars **)(controller + 0x68);
    s16 *entry;
    s32 checkpoint_number = 1;
    VidcomicListMoby *other;
    u8 *checkpoint;
    VidcomicCheckpointRecord *checkpoint_vars;

    qzero(&D_L30_001E1430);
    controller[0x30] = 0xFF;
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
    hero.weapon = 0;
    hero.ammo = 0;
    for (entry = moby_groups[vars->xFC];
         (vars->xFC & 0xFF) != 0xFF && vars->xFC <= moby_group_total && entry != 0
         && (entry[-1] >= 0 || entry == moby_groups[vars->xFC]); entry++) {
        checkpoint = moby_array + ((*entry & 0x7FFF) << 8);
        if (checkpoint == 0) {
            break;
        }
        checkpoint_vars = *(VidcomicCheckpointRecord **)(checkpoint + 0x68);
        checkpoint_vars->number = checkpoint_number;
        checkpoint_vars->reached = 0;
        checkpoint_number++;
        if (player_bolts.checkpoint_flags & 0x80) {
            vidcomic_swap_hero_costume(1);
            D_001D546F = 1;
        }
        if (player_bolts.checkpoint_id == checkpoint_vars->number) {
            checkpoint_vars->reached = 1;
            hero.weapon = player_bolts.checkpoint_weapon;
            hero.ammo = player_bolts.checkpoint_ammo;
            hero.x1B38 = player_bolts.checkpoint_flags;
            hero.hero_pos = *(vu0_q *)(cuboid_table + checkpoint_vars->x8 * 128 + 0x30);
        }
    }
    player_bolts.checkpoint_time = player_bolts.level_time;
    for (other = moby_list_first; other != 0; other = other->x28) {
        if (other->xAA == 0x1363) {
            vars->xF8 = other;
        }
        if (other->xAA == 0x1AB2) {
            vars->xEC = other;
        }
        if (other->xAA == 0x1F5D) {
            vars->xF4 = other;
        }
    }
    vars->x124 = -100;
    vars->x120 = vars->tokens_collected;
    vars->x128 = player_bolts.checkpoint_ammo;
    vars->x130 = 1.0f;
    vars->x12C = -100;
    vars->x134 = 1.0f;
    vars->title_frames_left = vidcomic_intro_iris_frames;
}
/* localdecomp:end func_L30_00358380 */
