#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/variants/levels/shared/effects/explosion_l01_burst_spawn.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/globals_camera.h"
#include "structs/effects_types.h"

typedef struct {
    u8 pad0[0x1C];
    f32 unk_1C;
    u8 pad20[0x88 - 0x20];
    f32 unk_88;
    u8 pad8C[0xA8 - 0x8C];
    int unk_A8;
    u8 padAC[0xB0 - 0xAC];
    u8 offsets[1];
} RailMemberVars;
typedef struct {
    u8 pad0[28];
    f32 f28;
    u8 pad1[104];
    f32 f136;
    u8 pad2[28];
    s32 i168;
    u8 pad3[4];
    u8 v176[16];
} RailMemberVars1C87;
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 moby_group_index;
    u8 pad1[15];
    u8 b49;
    u8 pad2[2];
    u16 h52;
    u8 pad3[50];
    RailMemberVars1C87 *vars;
    u8 pad4[62];
    s16 oclass;
    u8 pad5[84];
} RailMemberMoby1C87;
typedef struct {
    u8 pad0[28];
    f32 phase;
    u8 pad20[136 - 32];
    f32 size;
    u8 pad8C[168 - 140];
    s32 range;
    u8 padAC[4];
    u8 trail0[32];
    u8 trail1[32];
} RailMemberVars1290;
typedef struct {
    u8 pad[0x1C];
    f32 unk_1C;
    u8 pad2[0x88 - 0x20];
    f32 unk_88;
    u8 pad3[0xA8 - 0x8C];
    int unk_A8;
    u8 pad4[0xB0 - 0xAC];
    u8 unk_B0[4];
} S_3BAAD8v;
typedef struct {
    u8 pad[0x20];
    u8 unk_20;
    u8 moby_group_index;
    u8 pad2[0x31 - 0x22];
    u8 unk_31;
    u8 pad3[0x34 - 0x32];
    u16 unk_34;
    u8 pad4[0x68 - 0x36];
    S_3BAAD8v *v;
    u8 pad5[0xAA - 0x6C];
    s16 unk_AA;
} S_3BAAD8m;

typedef struct {
    u8 pad[0x24];
    f32 unk_24;
} RailMobyClass;
typedef struct {
    u8 pad[0xC];
    s32 unk_0C;
    u8 pad2[0xAC - 0x10];
    s16 unk_AC;
} RailGroupVars;
typedef struct {
    u8 pad[0x20];
    u8 state;
    u8 moby_group_index;
    u8 pad2[0x24 - 0x22];
    RailMobyClass *pclass;
    u8 pad3[0x2C - 0x28];
    f32 scale;
    u8 pad4[0x34 - 0x30];
    u16 mode_flags;
    u8 pad5[0x68 - 0x36];
    RailGroupVars *v;
    u8 pad6[0xAA - 0x6C];
    s16 oclass;
} RailGroupMoby;

typedef struct {
    u8 pad0[0x84];
    s16 unk_84;
    u8 pad86[0x9C - 0x86];
    s32 unk_9C;
} RailBlinkVars;

/* localdecomp:start func_L01_003B84E8 */
/* Does nothing. */
void moby_empty_update_12(void) {

}
/* localdecomp:end func_L01_003B84E8 */

/* localdecomp:start func_L01_003B84F0 */
#include "vu0.h"
extern f32 D_L01_001DE7CC_003B84F0;
__asm__(".extern D_L01_001DE7CC_003B84F0, 4");
extern s32 D_L01_001DE7D4_003B84F0;
__asm__(".extern D_L01_001DE7D4_003B84F0, 4");
extern f32 D_L01_001DE7D8_003B84F0;
__asm__(".extern D_L01_001DE7D8_003B84F0, 4");
extern f32 D_L01_001DE7DC_003B84F0;
__asm__(".extern D_L01_001DE7DC_003B84F0, 4");
extern f32 D_L01_001DE7E0_003B84F0;
__asm__(".extern D_L01_001DE7E0_003B84F0, 4");
extern f32 D_L01_001DE7E8_003B84F0;
__asm__(".extern D_L01_001DE7E8_003B84F0, 4");
extern f32 D_L01_001DE7EC_003B84F0;
__asm__(".extern D_L01_001DE7EC_003B84F0, 4");
extern u8 particle_type_textures[];
__asm__(".extern D_L01_00221098_003B84F0, 16");
extern void rand_direction(void *, f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void fire_burst_spawn(void *, void *, f32, s32, f32, s32, f32, s32, s32, s32, s32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 explosion_spawn_003B84F0(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);


/* Spawns an explosion burst at a position: a large flash, a full explosion one time in
   explosion_odds, and sprite_count spinning sprites with smaller orange ones mixed in. scale
   scales the sizes. */
void explosion_l01_burst_spawn(void *position, s32 sprite_count, s32 a, s32 explosion_odds, s32 base_life, f32 scale) {
    u8 velocity[0x10];
    u8 *particle;
    s32 spin;
    f32 start_size, end_size, size;
    s32 life;
    ExplosionL01BurstSpawnTextures *textures;

    rand_direction(velocity, D_L01_001DE7CC_003B84F0 * 0.5f * 0.020000001f, D_L01_001DE7CC_003B84F0 * 0.020000001f);
    fire_burst_spawn(position, velocity, -1e+05f, D_L01_001DE7D4_003B84F0, scale * 3.5f, 7, -5.0f, 5, sprite_count, a, 0);
    if (explosion_odds > 0) {
        if (rand_below(explosion_odds) == 0) {
            explosion_spawn_003B84F0(position, scale, 0, 2, 2, 2, 1, 2, 1, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    }
    if (sprite_count > 0) {
        textures = particle_type_textures;
        do {
            rand_direction(velocity, D_L01_001DE7D8_003B84F0 * 0.5f * 0.020000001f, D_L01_001DE7D8_003B84F0 * 0.020000001f);
            life = (base_life * 5 + 2) / 6;
            spin = rand_int(-2, 2);
            size = D_L01_001DE7E0_003B84F0 * scale * 210000.0f;
            particle = particle_spawn_spinning_sprite(position, velocity, life, spin, 0x7F407FFF, 0x407FFF, size, size,
                rand_range(D_L01_001DE7E8_003B84F0 * 0.6f, D_L01_001DE7E8_003B84F0), 0);
            if (particle != 0) {
                particle[9] = 0xF2;
                particle[2] = (textures->unk_184)[3];
            }
            if (rand_below(5) == 0) {
                vec_scale(velocity, velocity, D_L01_001DE7DC_003B84F0);
                ((struct Moby *)velocity)->bsphere.z = fabs_asm(((struct Moby *)velocity)->bsphere.z);
                spin = rand_int(-2, 2);
                start_size = D_L01_001DE7E0_003B84F0 * scale * 0.4f * 210000.0f;
                end_size = D_L01_001DE7E0_003B84F0 * scale * 0.04f * 210000.0f;
                particle = particle_spawn_spinning_sprite(position, velocity, life, spin, 0x7F0048FF, 0x48FF, start_size, end_size,
                    rand_range(D_L01_001DE7EC_003B84F0 * 0.6f, D_L01_001DE7EC_003B84F0), 0);
                if (particle != 0) {
                    particle[9] = 0xF2;
                    particle[2] = (textures->unk_184)[3];
                }
            }
            sprite_count--;
        } while (sprite_count != 0);
    }
}
/* localdecomp:end func_L01_003B84F0 */

/* localdecomp:start func_L01_003B8878 */
extern s32 sphere_frustum_classify(f32 *, f32);
extern void explosion_l01_burst_spawn(void *, s32, s32, s32, s32, f32);
extern s32 moby_burst_sprite_life;
__asm__(".extern D_L01_001DE7E4, 4");

/* If the moby's surroundings are in view, spawns two explosion bursts at random points near it.
   lift raises them, spread scatters them around the moby and jitter around each other, all times
   scale. */
void moby_explosion_bursts(void *moby_ptr, f32 lift, f32 spread, f32 jitter, f32 scale, s32 sprite_count, s32 a, s32 explosion_odds) {
    struct Moby *moby = moby_ptr;
    vu0_v4 sphere, center, point;
    f32 lift_scaled, spread_scaled, jitter_scaled;
    s32 i;

    a = (a == 0x1FF) ? 0xFF : a;
    lift_scaled = lift * scale;
    spread_scaled = spread * scale;
    jitter_scaled = jitter * scale;
    sphere = moby->position;
    sphere.w = scale + scale;
    if (sphere_frustum_classify((f32 *)&sphere, a > 128 ? (f32)a : 128.0f) >= 0) {
        rand_direction(&center, spread_scaled * 0.8f, spread_scaled * 1.2f);
        center.z += lift_scaled;
        vec_add_ab(&center, &center, &moby->position);
        for (i = 1; i >= 0; i--) {
            rand_direction(&point, jitter_scaled * 0.15f, jitter_scaled);
            vec_add_ab(&point, &center, &point);
            explosion_l01_burst_spawn(&point, sprite_count, a, explosion_odds, moby_burst_sprite_life, scale * 0.04f);
        }
    }
}
/* localdecomp:end func_L01_003B8878 */

/* localdecomp:start func_L01_003B89F8 */
extern s16 *moby_groups[];
extern int moby_group_total;
extern int moby_array;

/* Shows (show non-zero) or hides every member of the rail group controller's moby group. */
void rail_group_set_visible(void *self, s32 show) {
    struct Moby *group = self;
    s16 *entry;
    struct Moby *member;

    for (entry = moby_groups[group->group];
         group->group != 255 && group->group <= moby_group_total && entry != 0 &&
         (entry[-1] >= 0 || entry == moby_groups[group->group]); entry++) {
        member = (struct Moby *)(moby_array + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        if (show == 0) {
            if ((*(u8 *)&member->mode_flags ^ 1) & 1) {
                member->in_view = 0;
                member->mode_flags |= 1;
            }
        } else if (member->mode_flags & 1) {
            member->mode_flags &= 0xFFFE;
            member->in_view = 1;
        }
    }
}
/* localdecomp:end func_L01_003B89F8 */

/* localdecomp:start func_L01_003B8AD8 */
extern s32 level_current;
extern s32 cutscene_playing_id[];
extern s32 game_mode_in_cutscene(void);
extern void rail_group_set_visible(void *a0, s32 a1);

/* In the given level, hides the rail group while the given cutscene plays and shows it again
   when no cutscene is running. */
void rail_group_hide_in_cutscene(void *self, s32 level, s32 cutscene) {
    if (level_current == level) {
        if (game_mode_in_cutscene() != 0) {
            if (cutscene_playing_id[0] == cutscene) {
                rail_group_set_visible(self, 0);
            }
        } else {
            rail_group_set_visible(self, 1);
        }
    }
}
/* localdecomp:end func_L01_003B8AD8 */

/* localdecomp:start func_L01_003B8B50 */
extern f32 hero_position_z[];
extern s32 level_chunk_current[];
extern u8 camera_position[];
extern s32 moby_set_class(void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_update_bounds(void *);
extern void rail_group_init(struct Moby *, s32);
extern s32 point_in_shape_group(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void rail_group_move_members(struct Moby *);
extern void rail_group_draw_exhaust(void *);
extern void draw_callback2_add(void (*)(void *), void *);

/*
 * Update of a rail group controller: sets up its members, then each frame moves them and queues
 * their exhaust drawing. A shape group can switch the whole group off (state 2) and back on.
 */
void rail_group_update(RailGroupMoby *self) {
    RailGroupVars *vars = self->v;

    if (self->mode_flags & 2) {
        return;
    }
    if (self->oclass != 0x1D3E && *(u8 *)0x1D5476 != 0) {
        moby_set_class(self, 0x1D3E);
        self->scale = self->pclass->unk_24 * 1.5f;
        moby_anim_blend(self, 5, 0, 0);
        moby_update_bounds(self);
    }
    if (level_current == 9) {
        if (level_chunk_current[0] != 2) {
            return;
        }
    } else if (level_chunk_current[0] != 0) {
        return;
    }
    rail_group_hide_in_cutscene(self, 9, 1);
    rail_group_hide_in_cutscene(self, 0x16, 0);
    switch (self->state) {
    case 0:
        rail_group_init(self, self->moby_group_index);
        vars->unk_AC = 0;
        break;
    case 1:
        if (vars->unk_0C != -1 && point_in_shape_group(camera_position, vars->unk_0C) != 0) {
            s16 *entry;
            struct Moby *member;

            entry = moby_groups[self->moby_group_index];
            while (self->moby_group_index != 0xFF && self->moby_group_index <= moby_group_total && entry != 0 &&
                   ((entry != 0 && entry[-1] >= 0) || entry == moby_groups[self->moby_group_index])) {
                member = (struct Moby *)(moby_array + ((*entry & 0x7FFF) << 8));
                if (member == 0)
                    break;
                member->in_view = 0;
                member->mode_flags |= 1;
                entry++;
            }
            moby_set_state(self, 2, -1);
        }
        rail_group_move_members(self);
        if (level_current != 13 || !(89.0f < hero_position_z[0]))
            draw_callback2_add(rail_group_draw_exhaust, self);
        break;
    case 2:
        if (point_in_shape_group(camera_position, vars->unk_0C) == 0) {
            s16 *entry;
            struct Moby *member;

            entry = moby_groups[self->moby_group_index];
            while (self->moby_group_index != 0xFF && self->moby_group_index <= moby_group_total && entry != 0 &&
                   ((entry != 0 && entry[-1] >= 0) || entry == moby_groups[self->moby_group_index])) {
                member = (struct Moby *)(moby_array + ((*entry & 0x7FFF) << 8));
                if (member == 0)
                    break;
                member->in_view = 1;
                member->mode_flags &= 0xFFFE;
                entry++;
            }
            moby_set_state(self, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L01_003B8B50 */

/* localdecomp:start func_L01_003B8E60 */
extern u8 *map_path_table[];
extern u8 cheat_big_clank[8];
__asm__(".extern D_001D5470_003B8E60, 16");
__asm__(".extern D_L01_001DE780, 4");
extern s32 D_L01_001DE780;
extern s32 D_L01_001DE780_003B8E60[2];
__asm__(".extern D_L01_001DE780_003B8E60, 16");
__asm__(".extern D_L01_001DE788, 4");
extern f32 rail_member_bob_rate_range;
extern f32 rail_member_bob_rate_range_003B8E60[2];
__asm__(".extern D_L01_001DE788_003B8E60, 16");
extern vu0_q rail_exhaust_offsets_9b0[];
extern vu0_q rail_exhaust_offsets_1c87[];
extern vu0_q rail_exhaust_offsets_1a78[];
extern vu0_q rail_exhaust_offsets_1d94[];
extern vu0_q rail_exhaust_offsets_1c4d[];
extern vu0_q rail_exhaust_offsets_1340[];
extern f32 vec_distance(void *, void *);
extern f32 rand_angle(void);
extern f32 rand_range_signed(f32, f32);

/* Sets up the members of the given rail group on the controller's spline: shuffles their order,
   spaces them along it, randomizes bobbing and roll, and fills in each class's exhaust and glow
   offsets scaled to the member's size. */
void rail_group_init(struct Moby *self, s32 group) {
    s16 *entry;
    struct RailGroupRecord *spline;
    struct Moby *member;
    struct RailGroupVars *vars;
    u8 *r;
    f32 segment_length;
    f32 inv_length;
    f32 point_count;
    f32 fc;
    f32 bob_amplitude;
    f32 bob_speed_base;
    f32 q;
    f32 k55;
    f32 km55;
    f32 km16;
    f32 km015;
    f32 k10;
    f32 k20;
    f32 km50;
    s32 slot;
    s32 member_count;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s16 tmp;
    RailOffset offsets[10];
    RailOffset *scaled;

    entry = moby_groups[group];
    if (entry == 0) {
        return;
    }
    self->update_dist = 0xff;
    vars = self->pvar;
    spline = map_path_table[vars->map_path_index];
    segment_length = vec_distance(&spline->unk_10, &spline->unk_20);
    point_count = spline->point_count;
    inv_length = 1.0f / segment_length;
    segment_length = vec_distance(&spline->unk_10, (u8 *)spline + spline->point_count * 16);
    vars->loop = segment_length < 5.0f;
    vars->speed = vars->unk_08 * 0.020000001f * inv_length;
    vars->spline = spline;
    entry = moby_groups[group];
    i = 0;
    member_count = 1;
    while (!(entry[i] & 0x8000)) {
        if (i > 0) {
            j = rand_below(i);
            tmp = entry[j];
            entry[j] = entry[i];
            entry[i] = tmp;
        }
        i++;
        member_count++;
    }
    bob_amplitude = (f32)spline->point_count * 0.400000006f / (f32)member_count;
    bob_speed_base = vars->speed * 0.25f / bob_amplitude;
    entry = moby_groups[group];
    slot = member_count - 1;
    k20 = 2.0f;
    k10 = 1.0f;
    km16 = -1.60000002f;
    km015 = -0.150000006f;
    km50 = -5.0f;
    k55 = 5.5f;
    km55 = -5.5f;
    do {
        member = (struct Moby *)(moby_array + ((*(u16 *)entry & 0x7fff) << 8));
        vars = member->pvar;
        if (member != self) {
            member->mode_flags |= 2;
        }
        if (member->oclass != 0x1d3e && cheat_big_clank[6] != 0) {
            moby_set_class(member, 0x1d3e);
            member->scale = member->pclass->scale * 1.5f;
            moby_anim_blend(member, 5, 0, 0);
            moby_update_bounds(member);
        }
        vars->unk_10 = (f32)slot / (f32)member_count * point_count;
        vars->bob_amplitude = bob_amplitude;
        vars->unk_94 = bob_speed_base * rand_range(0.75f, 1.25f);
        vars->unk_90 = rand_angle();
        qzero(&vars->unk_20);
        vars->unk_82 = 1;
        *(f32 *)&vars->unk_20.z = vars->unk_04 * rand_range_signed(0.5f, 1.0f);
        vars->unk_86 = (rand_int(D_L01_001DE780, D_L01_001DE780_003B8E60[1]) * 5 + 2) / 6;
        vars->unk_78 = rand_angle();
        vars->unk_7C = rand_range_signed(rail_member_bob_rate_range, rail_member_bob_rate_range_003B8E60[1]) * 0.0174532924f * 0.020000001f;
        vars->scale = member->scale / member->pclass->scale;
        vars->unk_18 = -1;
        vars->unk_1C = 0;
        vars->unk_98 = 0;
        if (member->oclass == 0x9b0) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[2].q = 0;
            offsets[0].f[1] = 0.75f;
            offsets[1].f[0] = offsets[0].f[0] = -2.0999999f;
            offsets[1].f[1] = -0.75f;
            offsets[1].f[2] = offsets[0].f[2] = 0.860000014f;
            offsets[2].f[0] = -3.0f;
            offsets[2].f[2] = -0.670000017f;
            vec_scale(&offsets[0], &offsets[0], vars->scale);
            *(vu0_q *)&vars->unk_30 = offsets[0].q;
            vec_scale(&offsets[1], &offsets[1], vars->scale);
            *(vu0_q *)&vars->unk_40 = offsets[1].q;
            vec_scale(&offsets[2], &offsets[2], vars->scale);
            {
                vu0_q T0 = rail_exhaust_offsets_9b0[0];
                vu0_q T1 = rail_exhaust_offsets_9b0[1];
                vu0_q TV = offsets[2].q;
                vu0_q T2 = rail_exhaust_offsets_9b0[2];
                *(vu0_q *)&vars->unk_50 = TV;
                offsets[3].q = T0;
                offsets[4].q = T1;
                offsets[5].q = T2;
            }
            for (k = 0; k < 3; k++) {
                vec_scale((u8 *)&vars->unk_B0 + k * 16, &offsets[3 + k], vars->scale);
            }
        }
        if (member->oclass == 0x1c87) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[0].f[0] = -3.70000005f;
            offsets[0].f[1] = -1.70000005f;
            offsets[0].f[2] = 4.0f;
            offsets[1].f[0] = -3.70000005f;
            offsets[1].f[1] = 1.70000005f;
            offsets[1].f[2] = 4.0f;
            vec_scale(&offsets[0], &offsets[0], vars->scale);
            *(vu0_q *)&vars->unk_30 = offsets[0].q;
            vec_scale(&offsets[1], &offsets[1], vars->scale);
            {
                vu0_q T0 = rail_exhaust_offsets_1c87[0];
                vu0_q T1 = rail_exhaust_offsets_1c87[1];
                *(vu0_q *)&vars->unk_40 = offsets[1].q;
                offsets[2].q = T0;
                offsets[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                vec_scale((u8 *)&vars->unk_B0 + k * 16, &offsets[2 + k], vars->scale);
            }
        }
        if (member->oclass == 0x1a78) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[0].f[0] = -3.75f;
            offsets[0].f[1] = 2.5999999f;
            offsets[0].f[2] = k20;
            offsets[0].f[3] = k10;
            offsets[1].f[0] = -3.75f;
            offsets[1].f[1] = -2.5999999f;
            offsets[1].f[2] = k20;
            offsets[1].f[3] = k10;
            vec_scale(&offsets[0], &offsets[0], vars->scale);
            *(vu0_q *)&vars->unk_30 = offsets[0].q;
            vec_scale(&offsets[1], &offsets[1], vars->scale);
            {
                vu0_q T0 = rail_exhaust_offsets_1a78[0];
                vu0_q T1 = rail_exhaust_offsets_1a78[1];
                *(vu0_q *)&vars->unk_40 = offsets[1].q;
                offsets[2].q = T0;
                offsets[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                vec_scale((u8 *)&vars->unk_B0 + k * 16, &offsets[2 + k], vars->scale);
            }
        }
        if (member->oclass == 0x1c46) {
            offsets[0].q = 0;
            offsets[0].f[0] = km16;
            offsets[0].f[2] = km015;
            offsets[0].f[3] = k10;
            vec_scale(&offsets[0], &offsets[0], vars->scale);
            *(vu0_q *)&vars->unk_30 = offsets[0].q;
            offsets[1].q = 0;
            offsets[1].f[0] = km16;
            offsets[1].f[2] = km015;
            offsets[1].f[3] = k10;
            vec_scale(&vars->unk_B0, &offsets[1], vars->scale);
        }
        if (member->oclass == 0xb13) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[0].f[0] = -3.67799997f;
            offsets[0].f[1] = 0.808000028f;
            offsets[0].f[2] = 0.100000001f;
            offsets[0].f[3] = k10;
            offsets[1].f[0] = -3.67799997f;
            offsets[1].f[1] = -0.808000028f;
            offsets[1].f[2] = 0.100000001f;
            offsets[1].f[3] = k10;
            vec_scale(&offsets[0], &offsets[0], vars->scale);
            *(vu0_q *)&vars->unk_30 = offsets[0].q;
            vec_scale(&offsets[1], &offsets[1], vars->scale);
            *(vu0_q *)&vars->unk_40 = offsets[1].q;
        }
        if (member->oclass == 0x1d94) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[2].q = 0;
            offsets[3].q = 0;
            offsets[0].f[0] = km50;
            offsets[0].f[1] = k55;
            offsets[0].f[2] = 4.5f;
            offsets[0].f[3] = k10;
            offsets[1].f[0] = km50;
            offsets[1].f[1] = km55;
            offsets[1].f[2] = 4.5f;
            offsets[1].f[3] = k10;
            offsets[2].f[0] = km50;
            offsets[2].f[1] = k55;
            offsets[2].f[2] = k20;
            offsets[2].f[3] = k10;
            offsets[3].f[0] = km50;
            offsets[3].f[1] = km55;
            offsets[3].f[2] = k20;
            offsets[3].f[3] = k10;
            vec_scale(&offsets[0], &offsets[0], vars->scale);
            *(vu0_q *)&vars->unk_30 = offsets[0].q;
            vec_scale(&offsets[1], &offsets[1], vars->scale);
            *(vu0_q *)&vars->unk_40 = offsets[1].q;
            vec_scale(&offsets[2], &offsets[2], vars->scale);
            *(vu0_q *)&vars->unk_50 = offsets[2].q;
            vec_scale(&offsets[3], &offsets[3], vars->scale);
            {
                vu0_q T0 = rail_exhaust_offsets_1d94[0];
                vu0_q T1 = rail_exhaust_offsets_1d94[1];
                vu0_q T2 = rail_exhaust_offsets_1d94[2];
                vu0_q TV = offsets[3].q;
                vu0_q T3 = rail_exhaust_offsets_1d94[3];
                *(vu0_q *)&vars->unk_60 = TV;
                offsets[6].q = T0;
                offsets[7].q = T1;
                offsets[8].q = T2;
                offsets[9].q = T3;
            }
            for (k = 0; k < 4; k++) {
                vec_scale((u8 *)&vars->unk_B0 + k * 16, &offsets[6 + k], vars->scale);
            }
        }
        if (member->oclass == 0x127d) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[0].f[0] = -0.165000007f;
            offsets[0].f[1] = 0.699999988f;
            offsets[0].f[2] = -0.160999998f;
            offsets[0].f[3] = k10;
            offsets[1].f[0] = -0.165000007f;
            offsets[1].f[1] = -0.699999988f;
            offsets[1].f[2] = -0.160999998f;
            offsets[1].f[3] = k10;
            vec_scale(&offsets[0], &offsets[0], vars->scale);
            *(vu0_q *)&vars->unk_30 = offsets[0].q;
            vec_scale(&offsets[1], &offsets[1], vars->scale);
            *(vu0_q *)&vars->unk_40 = offsets[1].q;
            {
                RailOffset *walker;
                u8 *dst;
                vu0_q *s;
                scaled = &offsets[2];
                walker = scaled;
                dst = &vars->unk_B0;
                s = (vu0_q *)&vars->unk_30;
                for (l = 0; l < 2; l++) {
                    offsets[2 + l].q = *s;
                    vec_scale(dst, walker, vars->scale);
                    dst += 16;
                    walker++;
                    s++;
                }
            }
        }
        if (member->oclass == 0x1c4d) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[0].f[0] = -1.89999998f;
            offsets[0].f[1] = 0.839999974f;
            offsets[0].f[2] = -0.200000003f;
            offsets[0].f[3] = k10;
            offsets[1].f[0] = -1.89999998f;
            offsets[1].f[1] = -0.839999974f;
            offsets[1].f[2] = -0.200000003f;
            offsets[1].f[3] = k10;
            vec_scale(&offsets[0], &offsets[0], vars->scale);
            *(vu0_q *)&vars->unk_30 = offsets[0].q;
            vec_scale(&offsets[1], &offsets[1], vars->scale);
            {
                vu0_q T0 = rail_exhaust_offsets_1c4d[0];
                vu0_q T1 = rail_exhaust_offsets_1c4d[1];
                *(vu0_q *)&vars->unk_40 = offsets[1].q;
                offsets[2].q = T0;
                offsets[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                vec_scale((u8 *)&vars->unk_B0 + k * 16, &offsets[2 + k], vars->scale);
            }
        }
        if (member->oclass == 0x1290) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[2].q = 0;
            offsets[0].f[0] = -0.823000014f;
            offsets[0].f[1] = 0.698000014f;
            offsets[0].f[2] = -0.218999997f;
            offsets[0].f[3] = k10;
            offsets[1].f[0] = -0.823000014f;
            offsets[1].f[1] = -0.698000014f;
            offsets[1].f[2] = -0.218999997f;
            offsets[1].f[3] = k10;
            offsets[2].f[0] = -1.37600005f;
            offsets[2].f[2] = 0.208000004f;
            offsets[2].f[3] = k10;
            vec_scale(&offsets[0], &offsets[0], vars->scale);
            *(vu0_q *)&vars->unk_30 = offsets[0].q;
            vec_scale(&offsets[1], &offsets[1], vars->scale);
            *(vu0_q *)&vars->unk_40 = offsets[1].q;
            vec_scale(&offsets[2], &offsets[2], vars->scale);
            *(vu0_q *)&vars->unk_50 = offsets[2].q;
            {
                RailOffset *walker;
                u8 *dst;
                vu0_q *s;
                scaled = &offsets[3];
                walker = scaled;
                dst = &vars->unk_B0;
                s = (vu0_q *)&vars->unk_30;
                for (l = 0; l < 3; l++) {
                    offsets[3 + l].q = *s;
                    vec_scale(dst, walker, vars->scale);
                    dst += 16;
                    walker++;
                    s++;
                }
            }
        }
        if (member->oclass == 0x1340) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[0].f[0] = -0.215000004f;
            offsets[0].f[1] = 2.13199997f;
            offsets[0].f[2] = -0.319000006f;
            offsets[0].f[3] = k10;
            offsets[1].f[0] = -0.215000004f;
            offsets[1].f[1] = -2.13199997f;
            offsets[1].f[2] = -0.319000006f;
            offsets[1].f[3] = k10;
            vec_scale(&offsets[0], &offsets[0], vars->scale);
            *(vu0_q *)&vars->unk_30 = offsets[0].q;
            vec_scale(&offsets[1], &offsets[1], vars->scale);
            {
                vu0_q T0 = rail_exhaust_offsets_1340[0];
                vu0_q T1 = rail_exhaust_offsets_1340[1];
                *(vu0_q *)&vars->unk_40 = offsets[1].q;
                offsets[2].q = T0;
                offsets[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                vec_scale((u8 *)&vars->unk_B0 + k * 16, &offsets[2 + k], vars->scale);
            }
        }
        member->state = 1;
        if (level_current != 0x10 && level_current != 1 && level_current != 5 && level_current != 0xe) {
            member->draw_dist = 0xbe;
        }
        slot--;
    } while (*entry++ >= 0);
}
/* localdecomp:end func_L01_003B8E60 */

/* localdecomp:start func_L01_003B9BB8 */
extern s16 *moby_groups_003B9BB8[];
extern int moby_group_total_003B9BB8;
extern int moby_array_003B9BB8;
extern f32 rail_member_bank_rate;
__asm__(".extern D_L01_001DE8E0, 4");
extern u8 D_001D5476;
__asm__(".extern D_001D5476, 16");
extern struct CameraTransform camera_transform;
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void spline_sample(void *, s32, void *, void *, s32, f32);
extern void *damage_queue_get(void *, s32, s32);
extern void skill_point_award(s32);
extern void moby_point_local(void *, void *, f32, f32, f32);
extern void blast_pieces_spawn(void *, void *, void *, f32, f32, f32, s32, s32, s32, f32, f32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void moby_break_apart(void *, s32, void *, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32);
extern void moby_point_position(void *, s32, void *);
extern s32 sphere_in_view(void *, s32, f32);
extern s32 timer_tick_short(void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_explosion_bursts(void *, f32, f32, f32, f32, s32, s32, s32);
extern void approach_float(void *, f32, f32);
extern void rail_group_member_glows(struct Moby *);
extern void rail_group_member_blink(struct Moby *);


/* Moves every member of a rail group along the spline with bobbing, rolling and banking,
   explodes members that take damage, and spawns their engine glows. One class in level 16 burns
   for a while before blowing up. */
void rail_group_move_members(struct Moby *self)
{
    struct Moby *moby = self;
    struct RailGroupVars *vars = moby->pvar;
    f32 bank_step = rail_member_bank_rate * 0.017453292f * 0.020000001f;
    s32 *spline = vars->spline;
    f32 point_count = (f32)*spline;
    f32 speed = vars->speed;
    s16 loop = vars->loop;
    struct Moby *member;
    struct RailGroupVars *member_vars;
    s16 *entry;
    f32 at;
    f32 old_yaw;
    f32 scale;
    f32 *qp;
    u8 *rows;
    f32 q[4] __attribute__((aligned(16)));
    f32 r[4] __attribute__((aligned(16)));
    f32 t[4] __attribute__((aligned(16)));
    s32 i;

    member = 0;
    member_vars = 0;
    for (entry = moby_groups_003B9BB8[moby->group];
         moby->group != 0xFF && moby->group <= moby_group_total_003B9BB8 && entry != 0 &&
         (entry[-1] >= 0 || entry == moby_groups_003B9BB8[moby->group]);
         entry++) {
        member = (struct Moby *)(moby_array_003B9BB8 + ((*(u16 *)entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        member_vars = member->pvar;
        old_yaw = member->rotation.z;
        if (member->oclass != 0x1D3E && D_001D5476 != 0) {
            moby_set_class(member, 0x1D3E);
            member->scale = member->pclass->scale * 1.5f;
            moby_anim_blend(member, 5, 0, 0);
            moby_update_bounds(member);
        }
        at = member_vars->unk_10 + member_vars->bob_amplitude * fast_sin(member_vars->unk_90);
        if (point_count <= at) {
            at -= point_count;
        } else if (at < 0.0f) {
            at += point_count;
        }
        spline_sample(spline, loop, &member->position, &member->rotation, 0, at);
        member_vars->unk_78 = angle_add(member_vars->unk_78, member_vars->unk_7C);
        member->position.z = member->position.z + fast_sin(member_vars->unk_78);
        member_vars->unk_10 = member_vars->unk_10 + speed;
        if (point_count <= member_vars->unk_10) {
            member_vars->unk_10 = member_vars->unk_10 - point_count;
        }
        member_vars->unk_90 = angle_add(member_vars->unk_90, member_vars->unk_94);
        if (damage_queue_get(member, 0x8010000, 0) != 0) {
            if (member->in_view != 0) {
                if (level_current == 0x10 && member->oclass == 0x1C4E) {
                    skill_point_award(0x12);
                    member_vars->unk_AE = 5;
                    if (member_vars->timer == 0) {
                        member_vars->timer = 0xFA;
                    }
                } else {
                    member->in_view = 0;
                    member->mode_flags = member->mode_flags | 1;
                    member->collision = 0;
                    *(vu0_q *)(q) = 0;
                    q[2] = 0.060000002f;
                    moby_point_local(member, r, 0.0f, 0.0f, 0.0f);
                    blast_pieces_spawn(member, q, r, 0.0f, 0.0f, 5.0f, 0x23, 8, 0x10, 2.5f, 0.0f, -1, 1, 3.0f, 15.0f, 10, -1, 0, 0x1010001);
                    if (member->oclass == 0x1C46 || member->oclass == 0x1C87) {
                        moby_play_sound(0, 0, member);
                    }
                    if (member->oclass == 0xB13) {
                        moby_play_sound(1, 0, member);
                    }
                    vec_set_length(t, member->matrix, member_vars->unk_08 * 0.020000001f * 0.6f);
                    moby_break_apart(member, 0xFF, t, 1, 0x23, 1.3f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
                }
            }
        }
        member->hit = 0xFF;
        if (member_vars->timer != 0 && member->oclass == 0x1C4E) {
            for (i = 0; i < member_vars->unk_AE; i++) {
                moby_point_position(member, i, q);
                qp = q;
                *(vu0_q *)r = *(vu0_q *)qp;
                r[3] = 5.0f;
                if (sphere_in_view(r, 0, 255.0f) >= 0) {
                    explosion_l01_burst_spawn(qp, 2, 0xFF, 0x5A, 0x32, 0.75f);
                }
            }
            if (timer_tick_short(&member_vars->timer) != 0) {
                member->in_view = 0;
                member->mode_flags = member->mode_flags | 1;
                member->collision = 0;
                scale = member->scale / member->pclass->scale;
                explosion_spawn(&member->position, 0, 0x19, 0, 0x14, 3, 0xA, 2, scale * 0.15f, 0.0f, 0.0f, 2.0f,
                                  0, 1, 1, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                camera_transform.timer_2C = 0;
                camera_transform.timer = 0x25;
                camera_transform.shake = 1.0f;
                rows = member->matrix;
                for (i = 14; i >= 0; i--) {
                    moby_explosion_bursts(member, 0.0f, 0.35f, 0.05f, scale, 3, 0xFF, 0);
                }
                vec_set_length(t, rows, member_vars->unk_08 * 0.020000001f * 0.6f);
                moby_break_apart(member, 0x3FF, t, 1, 0x23, 1.3f, 6.0f, 12.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
            }
        }
        if (member->in_view != 0 && (((u8)member->mode_flags ^ 1) & 1) != 0) {
            at = -angle_sub(member->rotation.z, old_yaw) * 50.0f;
            if (0.7853982f < at) {
                at = 0.7853982f;
            }
            if (at < -0.7853982f) {
                at = -0.7853982f;
            }
            approach_float(&member->rotation, at, bank_step);
            if (member_vars->unk_82 != 0) {
                rail_group_member_glows(member);
            }
            rail_group_member_blink(member);
        }
        moby_update_bounds(member);
    }
}
/* localdecomp:end func_L01_003B9BB8 */

/* localdecomp:start func_L01_003BA358 */
extern u8 camera_position_003BA358[];
extern s32 level_current_003BA358;
__asm__(".extern D_001D545C_003BA358, 16");
extern s32 colour_lerp(s32, s32, f32);
extern u8 *particle_spawn_on_moby(void *, void *, s32, s32, s32, f32, f32, s32, s32, s32, f32, s32, s32);

/* Spawns a rail group member's engine glow sprites at its class's offsets while the camera is
   within the member's glow distances. Class 0xD2C also blinks a tint. */
void rail_group_member_glows(struct Moby *moby)
{
    struct Moby *self = moby;
    struct RailGroupMemberGlowsVars *vars = self->pvar;

    if (self->oclass == 0xD2C) {
        if (timer_tick_short(&vars->timer) != 0) {
            vars->timer = 0x1D;
            vars->unk_9C = vars->unk_9C == 0;
        }
        self->glow_color = colour_lerp(self->glow_color, 0x50000046, 0.18f);
    }
    if (level_current_003BA358 == 13 && 89.0f < hero_position_z[0]) {
        return;
    }
    switch (self->oclass) {
    case 0x9B0:
        {
        f32 camera_distance = vec_distance(camera_position_003BA358, &self->position);
        if (camera_distance < (f32)vars->camera_pull_A0) {
            particle_spawn_on_moby(&vars->offset_30, self, 0x40804040, -1, 0, vars->unk_88 * 756000.0f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_40, self, 0x40804040, -1, 0, vars->unk_88 * 756000.0f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_50, self, 0x40804040, -1, 0, vars->unk_88 * 756000.0f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
        }
        if (camera_distance < (f32)vars->camera_pull_A4) {
            particle_spawn_on_moby(&vars->offset_30, self, 0x20804040, -1, 1, vars->unk_88 * 777000.0f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_40, self, 0x20804040, -1, 1, vars->unk_88 * 777000.0f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_50, self, 0x20804040, -1, 1, vars->unk_88 * 777000.0f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
        }
        }
        break;
    case 0x1C87:
        {
        f32 camera_distance = vec_distance(camera_position_003BA358, &self->position);
        if (camera_distance < (f32)vars->camera_pull_A0) {
            particle_spawn_on_moby(&vars->offset_30, self, 0x405696FF, -1, 0, vars->unk_88 * 756000.0f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_40, self, 0x405696FF, -1, 0, vars->unk_88 * 756000.0f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
        }
        if (camera_distance < (f32)vars->camera_pull_A4) {
            particle_spawn_on_moby(&vars->offset_30, self, 0x205696FF, -1, 1, vars->unk_88 * 777000.0f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_40, self, 0x205696FF, -1, 1, vars->unk_88 * 777000.0f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
        }
        }
        break;
    case 0x1A78:
        {
        f32 camera_distance = vec_distance(camera_position_003BA358, &self->position);
        if (camera_distance < (f32)vars->camera_pull_A0) {
            particle_spawn_on_moby(&vars->offset_30, self, 0x4096FF56, -1, 0, vars->unk_88 * 756000.0f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_40, self, 0x4096FF56, -1, 0, vars->unk_88 * 756000.0f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
        }
        if (camera_distance < (f32)vars->camera_pull_A4) {
            particle_spawn_on_moby(&vars->offset_30, self, 0x2096FF56, -1, 1, vars->unk_88 * 777000.0f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_40, self, 0x2096FF56, -1, 1, vars->unk_88 * 777000.0f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
        }
        }
        break;
    case 0x1C46:
        {
        f32 camera_distance = vec_distance(camera_position_003BA358, &self->position);
        if (camera_distance < (f32)vars->camera_pull_A0) {
            particle_spawn_on_moby(&vars->offset_30, self, 0x40804040, -1, 0, vars->unk_88 * 756000.0f * 0.45f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_40, self, 0x40804040, -1, 0, vars->unk_88 * 756000.0f * 0.45f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
        }
        if (camera_distance < (f32)vars->camera_pull_A4) {
            particle_spawn_on_moby(&vars->offset_30, self, 0x20804040, -1, 1, vars->unk_88 * 777000.0f * 0.25f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_40, self, 0x20804040, -1, 1, vars->unk_88 * 777000.0f * 0.25f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
        }
        }
        break;
    case 0xB13:
        {
        f32 camera_distance = vec_distance(camera_position_003BA358, &self->position);
        if (camera_distance < (f32)vars->camera_pull_A0) {
            particle_spawn_on_moby(&vars->offset_30, self, 0x40804040, -1, 0, vars->unk_88 * 756000.0f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_40, self, 0x40804040, -1, 0, vars->unk_88 * 756000.0f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
        }
        if (camera_distance < (f32)vars->camera_pull_A4) {
            particle_spawn_on_moby(&vars->offset_30, self, 0x20804040, -1, 1, vars->unk_88 * 777000.0f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_40, self, 0x20804040, -1, 1, vars->unk_88 * 777000.0f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
        }
        }
        break;
    case 0x1D94:
        {
        f32 camera_distance = vec_distance(camera_position_003BA358, &self->position);
        if (camera_distance < (f32)vars->camera_pull_A0) {
            particle_spawn_on_moby(&vars->offset_30, self, 0x40202080, -1, 0, vars->unk_88 * 1133999.875f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_40, self, 0x40202080, -1, 0, vars->unk_88 * 1133999.875f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_50, self, 0x40202080, -1, 0, vars->unk_88 * 1133999.875f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_60, self, 0x40202080, -1, 0, vars->unk_88 * 1133999.875f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
        }
        if (camera_distance < (f32)vars->camera_pull_A4) {
            particle_spawn_on_moby(&vars->offset_30, self, 0x205696FF, -1, 1, vars->unk_88 * 1165500.0f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_40, self, 0x205696FF, -1, 1, vars->unk_88 * 1165500.0f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_50, self, 0x205696FF, -1, 1, vars->unk_88 * 1165500.0f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_60, self, 0x205696FF, -1, 1, vars->unk_88 * 1165500.0f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
        }
        }
        break;
    case 0x127D:
        {
        f32 camera_distance = vec_distance(camera_position_003BA358, &self->position);
        if (camera_distance < (f32)vars->camera_pull_A0) {
            particle_spawn_on_moby(&vars->offset_30, self, 0x40202080, -1, 0, vars->unk_88 * 210000.0f * 1.4f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_40, self, 0x40202080, -1, 0, vars->unk_88 * 210000.0f * 1.4f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
        }
        if (camera_distance < (f32)vars->camera_pull_A4) {
            particle_spawn_on_moby(&vars->offset_30, self, 0x205696FF, -1, 1, vars->unk_88 * 210000.0f * 1.1f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_40, self, 0x205696FF, -1, 1, vars->unk_88 * 210000.0f * 1.1f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
        }
        }
        break;
    case 0x1290:
        {
        f32 camera_distance = vec_distance(camera_position_003BA358, &self->position);
        if (camera_distance < (f32)vars->camera_pull_A0) {
            particle_spawn_on_moby(&vars->offset_30, self, 0x40804020, -1, 0, vars->unk_88 * 210000.0f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_40, self, 0x40804020, -1, 0, vars->unk_88 * 210000.0f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_50, self, 0x40804020, -1, 0, vars->unk_88 * 210000.0f, 0.5f, 2, 0, vars->camera_pull_A0, 1.0f, 0, 0);
        }
        if (camera_distance < (f32)vars->camera_pull_A4) {
            particle_spawn_on_moby(&vars->offset_30, self, 0x20905010, -1, 1, vars->unk_88 * 210000.0f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_40, self, 0x20905010, -1, 1, vars->unk_88 * 210000.0f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
            particle_spawn_on_moby(&vars->offset_50, self, 0x20905010, -1, 1, vars->unk_88 * 210000.0f, 0.6f, 2, 0, vars->camera_pull_A4, 1.0f, 0, 0);
        }
        }
        break;
    }
}
/* localdecomp:end func_L01_003BA358 */

/* localdecomp:start func_L01_003BB258 */
extern s32 timer_tick_short(void *p);
extern s32 colour_lerp(s32 a, s32 b, f32 f);

/* For class 0x9B0 rail group members, toggles every 42 frames between a light and a dark tint
   and blends toward it. */
void rail_group_member_blink(struct Moby *moby) {
    RailBlinkVars *vars = moby->pvar;

    if (moby->oclass != 0x9B0) {
        return;
    }
    if (timer_tick_short(&vars->unk_84) != 0) {
        vars->unk_84 = 0x2A;
        vars->unk_9C = (vars->unk_9C == 0);
    }
    moby->glow_color = colour_lerp(moby->glow_color, vars->unk_9C != 0 ? 0x50787878 : 0x50141414, 0.18f);
}
/* localdecomp:end func_L01_003BB258 */

/* localdecomp:start func_L01_003BB2E0 */
extern void rail_group_draw_exhaust_1340(S_3BAAD8m *o);
extern void rail_group_draw_exhaust_1290(struct Moby *self);
extern void rail_group_draw_exhaust_1c4d(struct Moby *a0);
extern void rail_group_draw_exhaust_127d(struct Moby *a0);
extern void rail_group_draw_exhaust_1c46(struct Moby *a0);
extern void rail_group_draw_exhaust_9b0(struct Moby *a0);
extern void rail_group_draw_exhaust_1d94(struct Moby *a0);
extern void rail_group_draw_exhaust_1c87(RailMemberMoby1C87 *o);
extern void rail_group_draw_exhaust_1a78(RailMemberMoby1C87 *o);

/* Draw callback of a rail group: runs the exhaust drawing pass of every member class. */
void rail_group_draw_exhaust(void *self)
{
    ((void (*)(void *a))rail_group_draw_exhaust_9b0)(self);
    ((void (*)(void *a))rail_group_draw_exhaust_1c87)(self);
    ((void (*)(void *a))rail_group_draw_exhaust_1a78)(self);
    ((void (*)(void *a))rail_group_draw_exhaust_1c46)(self);
    ((void (*)(void *a))rail_group_draw_exhaust_127d)(self);
    ((void (*)(void *a))rail_group_draw_exhaust_1c4d)(self);
    ((void (*)(void *a))rail_group_draw_exhaust_1290)(self);
    ((void (*)(void *a))rail_group_draw_exhaust_1340)(self);
    ((void (*)(void *a))rail_group_draw_exhaust_1d94)(self);
}
/* localdecomp:end func_L01_003BB2E0 */

/* localdecomp:start func_L01_003BB348 */


extern void vec4_scale(f32 *, struct Moby *, f32);
extern int game_mode_is_normal(void);
extern int sphere_frustum_classify(f32 *, f32);
extern void fx_moby_quad(struct Moby *, void *, int, int, int, int, f32, f32, f32);

/* Draws the scrolling exhaust quads of the visible class 0x9B0 members of a rail group. */
void rail_group_draw_exhaust_9b0(struct Moby *self) {
    s16 *entry;
    struct Moby *member;
    RailMemberVars *vars;
    f32 sphere[4];
    int animate;

    if (self->group == 255) {
        return;
    }
    animate = game_mode_is_normal();
    for (entry = moby_groups[self->group];
         self->group != 255 && self->group <= moby_group_total && entry != 0 &&
         (entry[-1] >= 0 || entry == moby_groups[self->group]); entry++) {
        member = (struct Moby *)(moby_array + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        vars = *(RailMemberVars **)&member->pvar;
        if (member->in_view == 0) {
            continue;
        }
        vec4_scale(sphere, member, 0.0009765625f);
        sphere[3] *= 1.1f;
        if (sphere_frustum_classify(sphere, (f32)vars->unk_A8) == -1) {
            continue;
        }
        if (member->mode_flags & 1) {
            continue;
        }
        if (member->oclass != 2480) {
            continue;
        }
        if (member->state != 1) {
            continue;
        }
        if (animate) {
            vars->unk_1C -= 0.1f;
            if (vars->unk_1C <= -8.0f) {
                vars->unk_1C += 8.0f;
            }
        }
        fx_moby_quad(member, vars->offsets, 3, 0x60804040, 0x204090, 23, vars->unk_88 * 0.8f, vars->unk_88 * 5.0f, vars->unk_1C);
    }
}
/* localdecomp:end func_L01_003BB348 */

/* localdecomp:start func_L01_003BB550 */


/* Draws the scrolling exhaust quads of the visible class 0x1D94 members of a rail group. */
void rail_group_draw_exhaust_1d94(struct Moby *self) {
    s16 *entry;
    struct Moby *member;
    RailMemberVars *vars;
    f32 sphere[4];
    int animate;

    if (self->group == 255) {
        return;
    }
    animate = game_mode_is_normal();
    for (entry = moby_groups[self->group];
         self->group != 255 && self->group <= moby_group_total && entry != 0 &&
         (entry[-1] >= 0 || entry == moby_groups[self->group]); entry++) {
        member = (struct Moby *)(moby_array + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        vars = *(RailMemberVars **)&member->pvar;
        if (member->in_view == 0) {
            continue;
        }
        ((void (*)(f32 *, struct Moby *, f32))vec4_scale)(sphere, member, 0.0009765625f);
        sphere[3] *= 1.1f;
        if (sphere_frustum_classify(sphere, (f32)vars->unk_A8) == -1) {
            continue;
        }
        if (member->mode_flags & 1) {
            continue;
        }
        if (member->oclass != 7572) {
            continue;
        }
        if (member->state != 1) {
            continue;
        }
        if (animate) {
            vars->unk_1C -= 0.1f;
            if (vars->unk_1C <= -8.0f) {
                vars->unk_1C += 8.0f;
            }
        }
        ((void (*)(struct Moby *, void *, int, int, int, int, f32, f32, f32))fx_moby_quad)(member, vars->offsets, 4, 0x605696FF, 192, 23, vars->unk_88 * 2.4f, vars->unk_88 * 10.0f, vars->unk_1C);
    }
}
/* localdecomp:end func_L01_003BB550 */

/* localdecomp:start func_L01_003BB750 */


extern s32 moby_group_total;
extern s32 game_mode_is_normal(void);

/* Draws the scrolling exhaust quads of the visible class 0x1C87 members of a rail group. */
void rail_group_draw_exhaust_1c87(RailMemberMoby1C87 *self) {
    f32 sphere[4];
    s32 animate;
    s16 *entry;
    RailMemberMoby1C87 *member;
    RailMemberVars1C87 *vars;

    if (self->moby_group_index == 255) {
        return;
    }
    animate = game_mode_is_normal();
    entry = moby_groups[self->moby_group_index];
    while (self->moby_group_index != 255 && self->moby_group_index <= moby_group_total && entry != 0 && (entry[-1] >= 0 || entry == moby_groups[self->moby_group_index])) {
        member = &(*(RailMemberMoby1C87 * *)&moby_array)[*entry & 0x7FFF];
        if (member == 0) {
            return;
        }
        vars = member->vars;
        if (member->b49 != 0) {
            ((void (*)(f32 *, RailMemberMoby1C87 *, f32))((void (*)(f32 *, struct Moby *, f32))vec4_scale))(sphere, member, 0.0009765625f);
            sphere[3] *= 1.1f;
            if (sphere_frustum_classify(sphere, (f32)vars->i168) != -1 && !(member->h52 & 1) && member->oclass == 7303 && member->state == 1) {
                if (animate != 0) {
                    vars->f28 -= 0.1f;
                    if (vars->f28 <= -8.0f) {
                        vars->f28 += 8.0f;
                    }
                }
                ((void (*)(RailMemberMoby1C87 *, void *, s32, s32, s32, s32, f32, f32, f32))((void (*)(struct Moby *, void *, int, int, int, int, f32, f32, f32))fx_moby_quad))(member, vars->v176, 2, 0x605696FF, 192, 23, vars->f136, vars->f136 * 7.0f, vars->f28);
            }
        }
        entry++;
    }
}
/* localdecomp:end func_L01_003BB750 */

/* localdecomp:start func_L01_003BB940 */


/* Draws the scrolling exhaust quads of the visible class 0x1A78 members of a rail group. */
void rail_group_draw_exhaust_1a78(RailMemberMoby1C87 *self) {
    f32 sphere[4];
    s32 animate;
    s16 *entry;
    RailMemberMoby1C87 *member;
    RailMemberVars1C87 *vars;

    if (self->moby_group_index == 255) {
        return;
    }
    animate = game_mode_is_normal();
    entry = moby_groups[self->moby_group_index];
    while (self->moby_group_index != 255 && self->moby_group_index <= moby_group_total && entry != 0 && (entry[-1] >= 0 || entry == moby_groups[self->moby_group_index])) {
        member = &((*(RailMemberMoby1C87 * *)&moby_array))[*entry & 0x7FFF];
        if (member == 0) {
            return;
        }
        vars = member->vars;
        if (member->b49 != 0) {
            ((void (*)(f32 *, RailMemberMoby1C87 *, f32))((void (*)(f32 *, RailMemberMoby1C87 *, f32))((void (*)(f32 *, struct Moby *, f32))vec4_scale)))(sphere, member, 0.0009765625f);
            sphere[3] *= 1.1f;
            if (sphere_frustum_classify(sphere, (f32)vars->i168) != -1 && !(member->h52 & 1) && member->oclass == 6776 && member->state == 1) {
                if (animate != 0) {
                    vars->f28 -= 0.1f;
                    if (vars->f28 <= -8.0f) {
                        vars->f28 += 8.0f;
                    }
                }
                ((void (*)(RailMemberMoby1C87 *, void *, s32, s32, s32, s32, f32, f32, f32))((void (*)(RailMemberMoby1C87 *, void *, s32, s32, s32, s32, f32, f32, f32))((void (*)(struct Moby *, void *, int, int, int, int, f32, f32, f32))fx_moby_quad)))(member, vars->v176, 2, 0x6096FF56, 0xC000, 23, vars->f136, vars->f136 * 7.0f, vars->f28);
            }
        }
        entry++;
    }
}
/* localdecomp:end func_L01_003BB940 */

/* localdecomp:start func_L01_003BBB30 */


/* Draws the scrolling exhaust quads of the visible class 0x1C46 members of a rail group. */
void rail_group_draw_exhaust_1c46(struct Moby *self) {
    s16 *entry;
    struct Moby *member;
    RailMemberVars *vars;
    f32 sphere[4];
    int animate;

    if (self->group == 255) {
        return;
    }
    animate = game_mode_is_normal();
    for (entry = moby_groups[self->group];
         self->group != 255 && self->group <= moby_group_total && entry != 0 &&
         (entry[-1] >= 0 || entry == moby_groups[self->group]); entry++) {
        member = (struct Moby *)((((moby_array))) + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        vars = *(RailMemberVars **)&member->pvar;
        if (member->in_view == 0) {
            continue;
        }
        ((void (*)(f32 *, struct Moby *, f32))((void (*)(f32 *, RailMemberMoby1C87 *, f32))((void (*)(f32 *, RailMemberMoby1C87 *, f32))((void (*)(f32 *, struct Moby *, f32))vec4_scale))))(sphere, member, 0.0009765625f);
        sphere[3] *= 1.1f;
        if (sphere_frustum_classify(sphere, (f32)vars->unk_A8) == -1) {
            continue;
        }
        if (member->mode_flags & 1) {
            continue;
        }
        if (member->oclass != 7238) {
            continue;
        }
        if (member->state != 1) {
            continue;
        }
        if (animate) {
            vars->unk_1C -= 0.1f;
            if (vars->unk_1C <= -8.0f) {
                vars->unk_1C += 8.0f;
            }
        }
        ((void (*)(struct Moby *, void *, int, int, int, int, f32, f32, f32))fx_moby_quad)(member, vars->offsets, 2, 0x60804040, 0x204090, 23, vars->unk_88 * 0.3f, vars->unk_88 * 7.0f * 0.3f, vars->unk_1C);
    }
}
/* localdecomp:end func_L01_003BBB30 */

/* localdecomp:start func_L01_003BBD38 */


/* Draws the scrolling exhaust quads of the visible class 0x127D members of a rail group. */
void rail_group_draw_exhaust_127d(struct Moby *self) {
    s16 *entry;
    struct Moby *member;
    RailMemberVars *vars;
    f32 sphere[4];

    if (self->group == 255) {
        return;
    }
    for (entry = moby_groups[self->group];
         self->group != 255 && self->group <= moby_group_total && entry != 0 &&
         (entry[-1] >= 0 || entry == moby_groups[self->group]); entry++) {
        member = (struct Moby *)(moby_array + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        vars = *(RailMemberVars **)&member->pvar;
        if (member->in_view == 0) {
            continue;
        }
        ((void (*)(f32 *, struct Moby *, f32))vec4_scale)(sphere, member, 0.0009765625f);
        sphere[3] *= 1.1f;
        if (sphere_frustum_classify(sphere, (f32)vars->unk_A8) == -1) {
            continue;
        }
        if (member->mode_flags & 1) {
            continue;
        }
        if (member->oclass != 4733) {
            continue;
        }
        if (member->state != 1) {
            continue;
        }
        vars->unk_1C -= 0.1f;
        if (vars->unk_1C <= -8.0f) {
            vars->unk_1C += 8.0f;
        }
        ((void (*)(struct Moby *, void *, int, int, int, int, f32, f32, f32))fx_moby_quad)(member, vars->offsets, 2, 0x605696FF, 192, 23, vars->unk_88 * 0.4f, vars->unk_88 * 4.0f, vars->unk_1C);
    }
}
/* localdecomp:end func_L01_003BBD38 */

/* localdecomp:start func_L01_003BBF18 */


/* Draws the scrolling exhaust quads of the visible class 0x1C4D members of a rail group. */
void rail_group_draw_exhaust_1c4d(struct Moby *self) {
    s16 *entry;
    struct Moby *member;
    RailMemberVars *vars;
    f32 sphere[4];

    if (self->group == 255) {
        return;
    }
    for (entry = moby_groups[self->group];
         self->group != 255 && self->group <= moby_group_total && entry != 0 &&
         (entry[-1] >= 0 || entry == moby_groups[self->group]); entry++) {
        member = (struct Moby *)(moby_array + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        vars = *(RailMemberVars **)&member->pvar;
        if (member->in_view == 0) {
            continue;
        }
        ((void (*)(f32 *, struct Moby *, f32))vec4_scale)(sphere, member, 0.0009765625f);
        sphere[3] *= 1.1f;
        if (sphere_frustum_classify(sphere, (f32)vars->unk_A8) == -1) {
            continue;
        }
        if (member->mode_flags & 1) {
            continue;
        }
        if (member->oclass != 7245) {
            continue;
        }
        if (member->state != 1) {
            continue;
        }
        vars->unk_1C -= 0.1f;
        if (vars->unk_1C <= -8.0f) {
            vars->unk_1C += 8.0f;
        }
        ((void (*)(struct Moby *, void *, int, int, int, int, f32, f32, f32))fx_moby_quad)(member, vars->offsets, 2, 0x605696FF, 192, 23, vars->unk_88 * 0.4f, vars->unk_88 * 3.0f, vars->unk_1C);
    }
}
/* localdecomp:end func_L01_003BBF18 */

/* localdecomp:start func_L01_003BC0F8 */


extern s32 moby_group_total __attribute__((section(".sdata")));


/* Draws the scrolling exhaust quads of the visible class 0x1290 members of a rail group, two
   layers each. */
void rail_group_draw_exhaust_1290(struct Moby *self) {
    f32 sphere[4];
    u16 *entry;
    struct Moby *member;
    RailMemberVars1290 *vars;
    f32 width;
    f32 length;

    if (self->group != 255) {
        entry = ((u16 * *)&moby_groups)[self->group];
        while (self->group != 255 && self->group <= moby_group_total && entry != 0 &&
               (((s16 *)entry)[-1] >= 0 || entry == ((u16 * *)&moby_groups)[self->group])) {
            member = &(*(struct Moby * *)&moby_array)[*entry & 0x7FFF];
            if (member == 0) break;
            vars = member->pvar;
            if (member->in_view != 0) {
                ((void (*)(f32 *, struct Moby *, f32))vec4_scale)(sphere, member, 0.0009765625f);
                sphere[3] *= 1.1f;
                if (sphere_frustum_classify(sphere, (f32)vars->range) != -1 && !(member->mode_flags & 1) &&
                    member->oclass == 4752 && member->state == 1) {
                    vars->phase -= 0.1f;
                    if (vars->phase <= -8.0f) {
                        vars->phase += 8.0f;
                    }
                    width = vars->size * 0.4f;
                    length = vars->size * 3.0f;
                    ((void (*)(struct Moby *, void *, s32, u32, u32, s32, f32, f32, f32))fx_moby_quad)(member, vars->trail0, 2, 0x60804020, 0xC00000, 23, width, length, vars->phase);
                    ((void (*)(struct Moby *, void *, s32, u32, u32, s32, f32, f32, f32))fx_moby_quad)(member, vars->trail1, 1, 0x60804020, 0xC00000, 23, width * 1.5f, length * 1.5f, vars->phase);
                }
            }
            entry++;
        }
    }
}
/* localdecomp:end func_L01_003BC0F8 */

/* localdecomp:start func_L01_003BC320 */


/* Draws the scrolling exhaust quads of the visible class 0x1340 members of a rail group. */
void rail_group_draw_exhaust_1340(S_3BAAD8m *self) {
    u16 *entry;
    int animate;
    S_3BAAD8m *member;
    S_3BAAD8v *vars;
    f32 sphere[4];

    if (self->moby_group_index == 255) {
        return;
    }
    animate = game_mode_is_normal();
    entry = ((u16 * *)&moby_groups)[self->moby_group_index];
    while (self->moby_group_index != 255 && self->moby_group_index <= moby_group_total && entry != 0
           && (((s16 *)entry)[-1] >= 0 || entry == ((u16 * *)&moby_groups)[self->moby_group_index])) {
        member = (S_3BAAD8m *)((moby_array) + (*entry & 0x7FFF) * 256);
        if (member == 0) {
            return;
        }
        vars = member->v;
        if (member->unk_31 != 0) {
            ((void (*)(f32 *, S_3BAAD8m *, f32))vec4_scale)(sphere, member, 0.0009765625f);
            sphere[3] *= 1.1f;
            if (sphere_frustum_classify(sphere, vars->unk_A8) != -1 && !(member->unk_34 & 1) && member->unk_AA == 4928 && member->unk_20 == 1) {
                if (animate != 0) {
                    vars->unk_1C -= 0.1f;
                    if (vars->unk_1C <= -8.0f) {
                        vars->unk_1C += 8.0f;
                    }
                }
                ((void (*)(S_3BAAD8m *, void *, int, int, int, int, f32, f32, f32))fx_moby_quad)(member, vars->unk_B0, 2, 0x605696FF, 192, 23, vars->unk_88, vars->unk_88 * 7.0f, vars->unk_1C);
            }
        }
        entry++;
    }
}
/* localdecomp:end func_L01_003BC320 */
