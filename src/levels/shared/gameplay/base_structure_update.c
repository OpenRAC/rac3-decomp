#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/base_structure_update.h"

/* localdecomp:start func_L40_00431948 */
typedef struct BaseStructureGuber BaseStructureGuber;
typedef struct {
    u8 pad0[0x1C];
    s32 (*f1C)(BaseStructureGuber *, s32);
} BaseStructureGuberVtable;
struct BaseStructureGuber {
    u8 pad0[0x14];
    BaseStructureGuberVtable *vt;
};

extern u8 *mp_match_settings_l40;
__asm__(".extern D_001D5F30_sda, 4");
extern u8 *moby_array;
__asm__(".extern D_L40_0024845C, 4");
extern f32 base_structure_burst_base_spread;
__asm__(".extern D_L40_00247A04, 4");
extern f32 base_structure_burst_spread;
__asm__(".extern D_L40_00247A08, 4");
extern s32 base_structure_burst_sprite_pairs;
__asm__(".extern D_L40_00247A10, 4");
extern f32 base_structure_burst_height;
__asm__(".extern D_L40_00247A14, 4");
extern s32 base_structure_burst_explosion_chance;
__asm__(".extern D_L40_00247A18, 4");
extern s32 base_structure_death_cluster_frames;
__asm__(".extern D_L40_00247A1C, 4");
extern u8 mp_sound_state[];
extern void moby_colour_pulse_update(u8 *m, u8 *a1);
extern void moby_remove(u8 *m);
extern s32 unit_team_slot_word(u8 *m);
extern u8 *moby_make_guber(u8 *m, s32 a1, s32 a2);
extern void func_L39_0061C1E0(u8 *m, s32 a1);
extern BaseStructureGuber *moby_get_guber(u8 *m);
extern void moby_set_state(u8 *m, s32 a1, s32 a2);
extern s32 moby_play_sound_mp(s32 a0, s32 a1, u8 *m);
extern void base_structure_take_hit(u8 *m);
extern s32 moby_state_entered(u8 *m);
extern void base_structure_destroyed_effects(u8 *m);
extern void moby_sounds_stop_mp(u8 *m, s32 a1);
extern s32 rand_below_mp(s32 n);
extern void explosion_cluster_effect(u8 *m, f32 f12, f32 f13, f32 f14, f32 f15, s32 a1, s32 a2, s32 a3);

/* base_structure_update: moby update of a destructible base structure, removed when the game
   setting `mp_staging_match_roster` +0x190 is 0. pVar +0x8C is the index of the Base Light whose team it takes.
   State 0 makes it a guber of that team, sets the team bits in +0xBE and its health from pVar
   +0x34; state 1 plays its hum and takes hits; state 2 is destroyed: the effects once, then a
   number of explosion clusters. */
void base_structure_update(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 0x68);
    s32 team;
    s32 index;
    BaseStructureGuber *guber;
    f32 size_scale;
    u8 *sound_entry;

    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        *(u16 *)(moby + 0x96) += 1;
    }
    if (moby[0x20] != 2) {
        moby_colour_pulse_update(moby, pvar + 0x70);
    }
    switch (moby[0x20]) {
    case 0:
        team = -1;
        if (*(s8 *)(mp_match_settings_l40 + 0x190) == 0) {
            moby_remove(moby);
            break;
        }
        index = *(s32 *)(pvar + 0x8C);
        if (index >= 0) {
            team = unit_team_slot_word(moby_array + index * 0x100);
        }
        *(s32 *)(moby_make_guber(moby, -1, 1) + 0x28) = team;
        *(s32 *)(pvar + 0x88) = team;
        func_L39_0061C1E0(moby, -1);
        guber = moby_get_guber(moby);
        if (guber->vt->f1C(guber, 0) != 0) {
            moby[0xBE] = (moby[0xBE] | 0x10) & ~8;
        } else if (guber->vt->f1C(guber, 1) != 0) {
            moby[0xBE] = (moby[0xBE] | 8) & ~0x10;
        } else {
            moby[0xBE] &= ~0x18;
        }
        *(s32 *)(pvar + 0x90) = 0;
        *(u16 *)(moby + 0x34) |= 0x4000;
        *(s32 *)(pvar + 0x94) = -1;
        *(f32 *)(pvar + 0x30) = *(s16 *)(pvar + 0x34);
        pvar[0x3E] = 3;
        pvar[0x38] = pvar[0x88];
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        index = *(s32 *)(pvar + 0x94);
        if (index == -1 || *(u8 **)((sound_entry = mp_sound_state + (index << 7)) + 0xDC) != moby || sound_entry[0xD0] == 0) {
            *(s32 *)(pvar + 0x94) = moby_play_sound_mp(1, 4, moby);
        }
        base_structure_take_hit(moby);
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            base_structure_destroyed_effects(moby);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
            moby_sounds_stop_mp(moby, 1);
            *(s32 *)(pvar + 0x84) = base_structure_death_cluster_frames;
        }
        if (rand_below_mp(4) != 0) {
            break;
        }
        if (*(s32 *)(pvar + 0x84) > 0) {
            size_scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
            explosion_cluster_effect(moby, base_structure_burst_height * size_scale, base_structure_burst_base_spread * size_scale, base_structure_burst_spread * size_scale, size_scale, base_structure_burst_sprite_pairs, 0x32, base_structure_burst_explosion_chance);
            *(s32 *)(pvar + 0x84) -= 1;
        }
        break;
    }
}
/* localdecomp:end func_L40_00431948 */

/* localdecomp:start func_L40_00431C00 */
extern f32 base_structure_burst_height;
extern u8 mp_sound_state[];
extern s32 moby_play_sound_mp(s32 a0, s32 a1, u8 *m);
extern void explosion_cluster_effect(u8 *m, f32 f12, f32 f13, f32 f14, f32 f15, s32 a1, s32 a2, s32 a3);
#include "vu0.h"

extern vu0_v4 camera_position;
extern u8 ranger_debris_pieces[] __attribute__((section(".sdata")));
extern s32 base_structure_initial_cluster_count;
__asm__(".extern D_L40_00247A20, 4");
__asm__(".extern D_L40_00247A14, 4");
extern void vec_set_length(void *, void *, f32);
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void sound_stop_mp(s32);

/* base_structure_destroyed_effects: the effects of a base structure being destroyed: debris,
   `base_structure_initial_cluster_count` explosion clusters and one big explosion; also stops its hum and plays the
   destroy sound. */
void base_structure_destroyed_effects(u8 *moby) {
    vu0_v4 dir;
    vu0_v4 pos;
    u8 *pvar = *(u8 **)(moby + 0x68);
    f32 scale;
    s32 i;
    s32 hum_slot;
    u8 *sound_entry;

    vec_sub_ab(&dir, &camera_position, moby + 0x10);
    vec_set_length(&dir, &dir, 1.0f);
    func_L01_00451FE0(moby, 0xFF, ranger_debris_pieces, 3.0f, 6.0f, 5.0f, 8.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    scale = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    for (i = 0; i < base_structure_initial_cluster_count; i++) {
        explosion_cluster_effect(moby, base_structure_burst_height + scale * 1.5f, scale * 1.5f, scale, scale, 5, 0x32, 2);
    }
    pos.x = *(f32 *)(moby + 0x0) * 0.0009765625f;
    pos.y = *(f32 *)(moby + 0x4) * 0.0009765625f;
    pos.z = *(f32 *)(moby + 0x8) * 0.0009765625f;
    pos.w = 0.0f;
    explosion_spawn(&pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.5f, 0.0f, 0.0f, 2.0f,
                      1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    hum_slot = *(s32 *)(pvar + 0x94);
    if (hum_slot != -1 && *(u8 **)((sound_entry = mp_sound_state + (hum_slot << 7)) + 0xDC) == moby && sound_entry[0xD0] != 0) {
        sound_stop_mp(hum_slot);
    }
    *(s32 *)(pvar + 0x94) = -1;
    moby_play_sound_mp(0, 0, moby);
}
/* localdecomp:end func_L40_00431C00 */

/* localdecomp:start func_L40_00431EA0 */
typedef struct {
    u8 pad[0x1C];
    u8 (*f1C)(void *, s32);
} VT_00431EA0;
typedef struct {
    u8 pad[0x14];
    VT_00431EA0 *vt;
} O_00431EA0;
extern u8 *damage_queue_get(void *, s32, s32);
extern f32 moby_hit_damage(void *, s32);
extern O_00431EA0 *moby_owner_guber(s32);
extern void moby_hit_flash_start_front(void *, void *);
extern s32 net_local_uid;
__asm__(".extern D_L40_002499F4, 16");

/* base_structure_take_hit: takes the queued hit (mask 0x10000) on a base structure, applies the
   damage and, unless the shooter is on its team (class interface slot 0x1C), plays a hit sound
   and flashes it. Does nothing for the guber whose word +4 equals `net_local_uid`, probably this
   console's own. */
void base_structure_take_hit(u8 *moby) {
    u8 *pvar;
    u8 *guber;
    u8 *hit;
    O_00431EA0 *shooter;
    u8 hostile;

    guber = (u8 *)moby_get_guber(moby);
    pvar = *(u8 **)(moby + 0x68);
    if (guber == 0) {
        return;
    }
    if (*(s32 *)(guber + 4) == net_local_uid) {
        return;
    }
    hit = damage_queue_get(moby, 0x10000, 0);
    moby_hit_damage(moby, (s32)hit);
    if (hit != 0 && *(s32 *)(hit + 0x20) != 0) {
        shooter = moby_owner_guber(*(s32 *)(hit + 0x20));
        hostile = 1;
        if (shooter != 0) {
            hostile = shooter->vt->f1C(shooter, *(s32 *)(pvar + 0x88)) ^ 1;
        }
        if (hostile) {
            moby_play_sound_mp(2, 0, moby);
            moby_hit_flash_start_front(moby, pvar + 0x70);
        }
    }
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L40_00431EA0 */
