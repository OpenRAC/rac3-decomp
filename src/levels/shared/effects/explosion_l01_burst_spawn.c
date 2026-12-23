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

typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} RailMemberVars;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    RailMemberVars *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} RailMemberMoby;
typedef struct { u8 b[256]; } C_3B9B00;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} RailMemberVars1D94;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    RailMemberVars1D94 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} RailMemberMoby1D94;
typedef struct { u8 b[256]; } C_3B9D08;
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
    u8 b33;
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
    f32 f28;
    u8 pad1[104];
    f32 f136;
    u8 pad2[28];
    s32 i168;
    u8 pad3[4];
    u8 v176[16];
} RailMemberVars1A78;
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 b33;
    u8 pad1[15];
    u8 b49;
    u8 pad2[2];
    u16 h52;
    u8 pad3[50];
    RailMemberVars1A78 *vars;
    u8 pad4[62];
    s16 oclass;
    u8 pad5[84];
} RailMemberMoby1A78;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} RailMemberVars1C46;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    RailMemberVars1C46 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} RailMemberMoby1C46;
typedef struct { u8 b[256]; } C_3BA2E8;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} RailMemberVars127D;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    RailMemberVars127D *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} RailMemberMoby127D;
typedef struct { u8 b[256]; } C_3BA4F0;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} RailMemberVars1C4D;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    RailMemberVars1C4D *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} RailMemberMoby1C4D;
typedef struct { u8 b[256]; } C_3BA6D0;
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
    u8 pad0[32];
    u8 state;
    u8 group;
    u8 pad22[49 - 34];
    u8 visible;
    u8 pad32[2];
    u16 flags;
    u8 pad36[104 - 54];
    RailMemberVars1290 *vars;
    u8 pad6C[170 - 108];
    s16 oclass;
    u8 padAC[84];
} RailMemberMoby1290;
typedef struct {
    u8 pad[0x1C];
    f32 f1C;
    u8 pad2[0x88 - 0x20];
    f32 f88;
    u8 pad3[0xA8 - 0x8C];
    int xA8;
    u8 pad4[0xB0 - 0xAC];
    u8 xB0[4];
} S_3BAAD8v;
typedef struct {
    u8 pad[0x20];
    u8 b20;
    u8 b21;
    u8 pad2[0x31 - 0x22];
    u8 b31;
    u8 pad3[0x34 - 0x32];
    u16 h34;
    u8 pad4[0x68 - 0x36];
    S_3BAAD8v *v;
    u8 pad5[0xAA - 0x6C];
    s16 hAA;
} S_3BAAD8m;

typedef struct {
    u8 pad[0x24];
    f32 f24;
} RailMobyClass;
typedef struct {
    u8 pad[0xC];
    s32 iC;
    u8 pad2[0xAC - 0x10];
    s16 hAC;
} RailGroupVars;
typedef struct {
    u8 pad[0x20];
    u8 b20;
    u8 b21;
    u8 pad2[0x24 - 0x22];
    RailMobyClass *p24;
    u8 pad3[0x2C - 0x28];
    f32 f2C;
    u8 pad4[0x34 - 0x30];
    u16 h34;
    u8 pad5[0x68 - 0x36];
    RailGroupVars *v;
    u8 pad6[0xAA - 0x6C];
    s16 hAA;
} RailGroupMoby;

typedef struct {
    u8 pad0[0x84];
    s16 h84;
    u8 pad86[0x9C - 0x86];
    s32 i9C;
} RailBlinkVars;
typedef struct {
    u8 pad0[0x68];
    RailBlinkVars *vars;
    u8 pad6C[0x78 - 0x6C];
    s32 i78;
    u8 pad7C[0xAA - 0x7C];
    s16 hAA;
} RailBlinkMoby;

/* localdecomp:start func_L01_003B84E8 */
/* Does nothing. */
void func_L01_003B84E8(void) {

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
    u8 *textures;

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
                particle[2] = (*(u8 **)(textures + 0x184))[3];
            }
            if (rand_below(5) == 0) {
                vec_scale(velocity, velocity, D_L01_001DE7DC_003B84F0);
                *(f32 *)(velocity + 8) = fabs_asm(*(f32 *)(velocity + 8));
                spin = rand_int(-2, 2);
                start_size = D_L01_001DE7E0_003B84F0 * scale * 0.4f * 210000.0f;
                end_size = D_L01_001DE7E0_003B84F0 * scale * 0.04f * 210000.0f;
                particle = particle_spawn_spinning_sprite(position, velocity, life, spin, 0x7F0048FF, 0x48FF, start_size, end_size,
                    rand_range(D_L01_001DE7EC_003B84F0 * 0.6f, D_L01_001DE7EC_003B84F0), 0);
                if (particle != 0) {
                    particle[9] = 0xF2;
                    particle[2] = (*(u8 **)(textures + 0x184))[3];
                }
            }
            sprite_count--;
        } while (sprite_count != 0);
    }
}
/* localdecomp:end func_L01_003B84F0 */

/* localdecomp:start func_L01_003B8878 */
extern void rand_direction(void *, f32, f32);
extern s32 sphere_frustum_classify(f32 *, f32);
extern void explosion_l01_burst_spawn(void *, s32, s32, s32, s32, f32);
extern s32 moby_burst_sprite_life;
__asm__(".extern D_L01_001DE7E4, 4");

/* If the moby's surroundings are in view, spawns two explosion bursts at random points near it.
   lift raises them, spread scatters them around the moby and jitter around each other, all times
   scale. */
void moby_explosion_bursts(void *moby_ptr, f32 lift, f32 spread, f32 jitter, f32 scale, s32 sprite_count, s32 a, s32 explosion_odds) {
    u8 *moby = moby_ptr;
    vu0_v4 sphere, center, point;
    f32 lift_scaled, spread_scaled, jitter_scaled;
    s32 i;

    a = (a == 0x1FF) ? 0xFF : a;
    lift_scaled = lift * scale;
    spread_scaled = spread * scale;
    jitter_scaled = jitter * scale;
    *(vu0_q *)&sphere = *(vu0_q *)(moby + 0x10);
    sphere.w = scale + scale;
    if (sphere_frustum_classify((f32 *)&sphere, a > 128 ? (f32)a : 128.0f) >= 0) {
        rand_direction(&center, spread_scaled * 0.8f, spread_scaled * 1.2f);
        center.z += lift_scaled;
        vec_add_ab(&center, &center, moby + 0x10);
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
    RailMemberMoby *group = (RailMemberMoby *)self;
    s16 *entry;
    RailMemberMoby *member;

    for (entry = moby_groups[group->b21];
         group->b21 != 255 && group->b21 <= moby_group_total && entry != 0 &&
         (entry[-1] >= 0 || entry == moby_groups[group->b21]); entry++) {
        member = (RailMemberMoby *)(moby_array + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        if (show == 0) {
            if ((*(u8 *)&member->h34 ^ 1) & 1) {
                member->b31 = 0;
                member->h34 |= 1;
            }
        } else if (member->h34 & 1) {
            member->h34 &= 0xFFFE;
            member->b31 = 1;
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
extern s16 *moby_groups[];
extern int moby_array;
extern int moby_group_total;
extern s32 moby_set_class(void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_update_bounds(void *);
extern void rail_group_init(void *, s32);
extern s32 point_in_shape_group(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void rail_group_move_members(void *);
extern void rail_group_draw_exhaust(void *);
extern void draw_callback2_add(void (*)(void *), void *);

/* Update of a rail group controller: sets up its members, then each frame moves them and queues
   their exhaust drawing. A shape group at +0xC can switch the whole group off (state 2) and back
   on. */
void rail_group_update(RailGroupMoby *self) {
    RailGroupVars *vars = self->v;

    if (self->h34 & 2) {
        return;
    }
    if (self->hAA != 0x1D3E && *(u8 *)0x1D5476 != 0) {
        moby_set_class(self, 0x1D3E);
        self->f2C = self->p24->f24 * 1.5f;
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
    switch (self->b20) {
    case 0:
        rail_group_init(self, self->b21);
        vars->hAC = 0;
        break;
    case 1:
        if (vars->iC != -1 && point_in_shape_group(camera_position, vars->iC) != 0) {
            s16 *entry;
            u8 *member;

            entry = moby_groups[self->b21];
            while (self->b21 != 0xFF && self->b21 <= moby_group_total && entry != 0 &&
                   ((entry != 0 && entry[-1] >= 0) || entry == moby_groups[self->b21])) {
                member = (u8 *)(moby_array + ((*entry & 0x7FFF) << 8));
                if (member == 0)
                    break;
                member[0x31] = 0;
                *(u16 *)(member + 0x34) |= 1;
                entry++;
            }
            moby_set_state(self, 2, -1);
        }
        rail_group_move_members(self);
        if (level_current != 13 || !(89.0f < hero_position_z[0]))
            draw_callback2_add(rail_group_draw_exhaust, self);
        break;
    case 2:
        if (point_in_shape_group(camera_position, vars->iC) == 0) {
            s16 *entry;
            u8 *member;

            entry = moby_groups[self->b21];
            while (self->b21 != 0xFF && self->b21 <= moby_group_total && entry != 0 &&
                   ((entry != 0 && entry[-1] >= 0) || entry == moby_groups[self->b21])) {
                member = (u8 *)(moby_array + ((*entry & 0x7FFF) << 8));
                if (member == 0)
                    break;
                member[0x31] = 1;
                *(u16 *)(member + 0x34) &= 0xFFFE;
                entry++;
            }
            moby_set_state(self, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L01_003B8B50 */

/* localdecomp:start func_L01_003B8E60 */
/* rac2's twin is InitRailGroupMembers (OpenRAC/rac2-decomp, L02_0038BD00-g8.c): the copy loops walk
   scaled/walker, the destination and the source with pointers as there (its qcopy is a plain copy here). */
typedef int u128_3B8E60 __attribute__((mode(TI)));
typedef union {
    u128_3B8E60 q;
    f32 f[4];
} RailOffset;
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
extern u128_3B8E60 rail_exhaust_offsets_9b0[];
extern u128_3B8E60 rail_exhaust_offsets_1c87[];
extern u128_3B8E60 rail_exhaust_offsets_1a78[];
extern u128_3B8E60 rail_exhaust_offsets_1d94[];
extern u128_3B8E60 rail_exhaust_offsets_1c4d[];
extern u128_3B8E60 rail_exhaust_offsets_1340[];
extern f32 vec_distance(void *, void *);
extern f32 rand_angle(void);
extern f32 rand_range_signed(f32, f32);

/* Sets up the members of the given rail group on the controller's spline: shuffles their order,
   spaces them along it, randomizes bobbing and roll, and fills in each class's exhaust and glow
   offsets scaled to the member's size. */
void rail_group_init(void *self, s32 group) {
    s16 *entry;
    u8 *spline;
    u8 *member;
    u8 *vars;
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
    *(u8 *)((u8 *)self + 0x30) = 0xff;
    vars = *(u8 **)((u8 *)self + 0x68);
    spline = map_path_table[*(s32 *)vars];
    segment_length = vec_distance(spline + 0x10, spline + 0x20);
    point_count = *(s32 *)spline;
    inv_length = 1.0f / segment_length;
    segment_length = vec_distance(spline + 0x10, spline + *(s32 *)spline * 16);
    *(s16 *)(vars + 0x80) = segment_length < 5.0f;
    *(f32 *)(vars + 0x14) = *(f32 *)(vars + 8) * 0.020000001f * inv_length;
    *(u8 **)(vars + 0x70) = spline;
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
    bob_amplitude = (f32)*(s32 *)spline * 0.400000006f / (f32)member_count;
    bob_speed_base = *(f32 *)(vars + 0x14) * 0.25f / bob_amplitude;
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
        member = (u8 *)(moby_array + ((*(u16 *)entry & 0x7fff) << 8));
        vars = *(u8 **)(member + 0x68);
        if (member != self) {
            *(u16 *)(member + 0x34) |= 2;
        }
        if (*(s16 *)(member + 0xaa) != 0x1d3e && cheat_big_clank[6] != 0) {
            moby_set_class(member, 0x1d3e);
            *(f32 *)(member + 0x2c) = *(f32 *)(*(u8 **)(member + 0x24) + 0x24) * 1.5f;
            moby_anim_blend(member, 5, 0, 0);
            moby_update_bounds(member);
        }
        *(f32 *)(vars + 0x10) = (f32)slot / (f32)member_count * point_count;
        *(f32 *)(vars + 0x8c) = bob_amplitude;
        *(f32 *)(vars + 0x94) = bob_speed_base * rand_range(0.75f, 1.25f);
        *(f32 *)(vars + 0x90) = rand_angle();
        qzero(vars + 0x20);
        *(s16 *)(vars + 0x82) = 1;
        *(f32 *)(vars + 0x28) = *(f32 *)(vars + 4) * rand_range_signed(0.5f, 1.0f);
        *(s16 *)(vars + 0x86) = (rand_int(D_L01_001DE780, D_L01_001DE780_003B8E60[1]) * 5 + 2) / 6;
        *(f32 *)(vars + 0x78) = rand_angle();
        *(f32 *)(vars + 0x7c) = rand_range_signed(rail_member_bob_rate_range, rail_member_bob_rate_range_003B8E60[1]) * 0.0174532924f * 0.020000001f;
        *(f32 *)(vars + 0x88) = *(f32 *)(member + 0x2c) / *(f32 *)(*(u8 **)(member + 0x24) + 0x24);
        *(s32 *)(vars + 0x18) = -1;
        *(s32 *)(vars + 0x1c) = 0;
        *(s32 *)(vars + 0x98) = 0;
        if (*(s16 *)(member + 0xaa) == 0x9b0) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[2].q = 0;
            offsets[0].f[1] = 0.75f;
            offsets[1].f[0] = offsets[0].f[0] = -2.0999999f;
            offsets[1].f[1] = -0.75f;
            offsets[1].f[2] = offsets[0].f[2] = 0.860000014f;
            offsets[2].f[0] = -3.0f;
            offsets[2].f[2] = -0.670000017f;
            vec_scale(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            vec_scale(&offsets[1], &offsets[1], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x40) = offsets[1].q;
            vec_scale(&offsets[2], &offsets[2], *(f32 *)(vars + 0x88));
            {
                u128_3B8E60 T0 = rail_exhaust_offsets_9b0[0];
                u128_3B8E60 T1 = rail_exhaust_offsets_9b0[1];
                u128_3B8E60 TV = offsets[2].q;
                u128_3B8E60 T2 = rail_exhaust_offsets_9b0[2];
                *(u128_3B8E60 *)(vars + 0x50) = TV;
                offsets[3].q = T0;
                offsets[4].q = T1;
                offsets[5].q = T2;
            }
            for (k = 0; k < 3; k++) {
                vec_scale(vars + 0xb0 + k * 16, &offsets[3 + k], *(f32 *)(vars + 0x88));
            }
        }
        if (*(s16 *)(member + 0xaa) == 0x1c87) {
            offsets[0].q = 0;
            offsets[1].q = 0;
            offsets[0].f[0] = -3.70000005f;
            offsets[0].f[1] = -1.70000005f;
            offsets[0].f[2] = 4.0f;
            offsets[1].f[0] = -3.70000005f;
            offsets[1].f[1] = 1.70000005f;
            offsets[1].f[2] = 4.0f;
            vec_scale(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            vec_scale(&offsets[1], &offsets[1], *(f32 *)(vars + 0x88));
            {
                u128_3B8E60 T0 = rail_exhaust_offsets_1c87[0];
                u128_3B8E60 T1 = rail_exhaust_offsets_1c87[1];
                *(u128_3B8E60 *)(vars + 0x40) = offsets[1].q;
                offsets[2].q = T0;
                offsets[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                vec_scale(vars + 0xb0 + k * 16, &offsets[2 + k], *(f32 *)(vars + 0x88));
            }
        }
        if (*(s16 *)(member + 0xaa) == 0x1a78) {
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
            vec_scale(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            vec_scale(&offsets[1], &offsets[1], *(f32 *)(vars + 0x88));
            {
                u128_3B8E60 T0 = rail_exhaust_offsets_1a78[0];
                u128_3B8E60 T1 = rail_exhaust_offsets_1a78[1];
                *(u128_3B8E60 *)(vars + 0x40) = offsets[1].q;
                offsets[2].q = T0;
                offsets[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                vec_scale(vars + 0xb0 + k * 16, &offsets[2 + k], *(f32 *)(vars + 0x88));
            }
        }
        if (*(s16 *)(member + 0xaa) == 0x1c46) {
            offsets[0].q = 0;
            offsets[0].f[0] = km16;
            offsets[0].f[2] = km015;
            offsets[0].f[3] = k10;
            vec_scale(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            offsets[1].q = 0;
            offsets[1].f[0] = km16;
            offsets[1].f[2] = km015;
            offsets[1].f[3] = k10;
            vec_scale(vars + 0xb0, &offsets[1], *(f32 *)(vars + 0x88));
        }
        if (*(s16 *)(member + 0xaa) == 0xb13) {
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
            vec_scale(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            vec_scale(&offsets[1], &offsets[1], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x40) = offsets[1].q;
        }
        if (*(s16 *)(member + 0xaa) == 0x1d94) {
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
            vec_scale(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            vec_scale(&offsets[1], &offsets[1], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x40) = offsets[1].q;
            vec_scale(&offsets[2], &offsets[2], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x50) = offsets[2].q;
            vec_scale(&offsets[3], &offsets[3], *(f32 *)(vars + 0x88));
            {
                u128_3B8E60 T0 = rail_exhaust_offsets_1d94[0];
                u128_3B8E60 T1 = rail_exhaust_offsets_1d94[1];
                u128_3B8E60 T2 = rail_exhaust_offsets_1d94[2];
                u128_3B8E60 TV = offsets[3].q;
                u128_3B8E60 T3 = rail_exhaust_offsets_1d94[3];
                *(u128_3B8E60 *)(vars + 0x60) = TV;
                offsets[6].q = T0;
                offsets[7].q = T1;
                offsets[8].q = T2;
                offsets[9].q = T3;
            }
            for (k = 0; k < 4; k++) {
                vec_scale(vars + 0xb0 + k * 16, &offsets[6 + k], *(f32 *)(vars + 0x88));
            }
        }
        if (*(s16 *)(member + 0xaa) == 0x127d) {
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
            vec_scale(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            vec_scale(&offsets[1], &offsets[1], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x40) = offsets[1].q;
            {
                RailOffset *walker;
                u8 *dst;
                u128_3B8E60 *s;
                scaled = &offsets[2];
                walker = scaled;
                dst = vars + 0xb0;
                s = (u128_3B8E60 *)(vars + 0x30);
                for (l = 0; l < 2; l++) {
                    offsets[2 + l].q = *s;
                    vec_scale(dst, walker, *(f32 *)(vars + 0x88));
                    dst += 16;
                    walker++;
                    s++;
                }
            }
        }
        if (*(s16 *)(member + 0xaa) == 0x1c4d) {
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
            vec_scale(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            vec_scale(&offsets[1], &offsets[1], *(f32 *)(vars + 0x88));
            {
                u128_3B8E60 T0 = rail_exhaust_offsets_1c4d[0];
                u128_3B8E60 T1 = rail_exhaust_offsets_1c4d[1];
                *(u128_3B8E60 *)(vars + 0x40) = offsets[1].q;
                offsets[2].q = T0;
                offsets[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                vec_scale(vars + 0xb0 + k * 16, &offsets[2 + k], *(f32 *)(vars + 0x88));
            }
        }
        if (*(s16 *)(member + 0xaa) == 0x1290) {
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
            vec_scale(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            vec_scale(&offsets[1], &offsets[1], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x40) = offsets[1].q;
            vec_scale(&offsets[2], &offsets[2], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x50) = offsets[2].q;
            {
                RailOffset *walker;
                u8 *dst;
                u128_3B8E60 *s;
                scaled = &offsets[3];
                walker = scaled;
                dst = vars + 0xb0;
                s = (u128_3B8E60 *)(vars + 0x30);
                for (l = 0; l < 3; l++) {
                    offsets[3 + l].q = *s;
                    vec_scale(dst, walker, *(f32 *)(vars + 0x88));
                    dst += 16;
                    walker++;
                    s++;
                }
            }
        }
        if (*(s16 *)(member + 0xaa) == 0x1340) {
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
            vec_scale(&offsets[0], &offsets[0], *(f32 *)(vars + 0x88));
            *(u128_3B8E60 *)(vars + 0x30) = offsets[0].q;
            vec_scale(&offsets[1], &offsets[1], *(f32 *)(vars + 0x88));
            {
                u128_3B8E60 T0 = rail_exhaust_offsets_1340[0];
                u128_3B8E60 T1 = rail_exhaust_offsets_1340[1];
                *(u128_3B8E60 *)(vars + 0x40) = offsets[1].q;
                offsets[2].q = T0;
                offsets[3].q = T1;
            }
            for (k = 0; k < 2; k++) {
                vec_scale(vars + 0xb0 + k * 16, &offsets[2 + k], *(f32 *)(vars + 0x88));
            }
        }
        *(u8 *)(member + 0x20) = 1;
        if (level_current != 0x10 && level_current != 1 && level_current != 5 && level_current != 0xe) {
            *(s16 *)(member + 0x32) = 0xbe;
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
extern s32 level_current;
extern u8 D_001D5476;
__asm__(".extern D_001D5476, 16");
typedef struct { u8 p0[0x20]; f32 f20; u8 p24[4]; s32 f28; s32 f2C; } S_2A40_3B9BB8;
extern S_2A40_3B9BB8 camera_transform;
extern s32 moby_set_class(void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_update_bounds(void *);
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
extern void explosion_l01_burst_spawn(void *, s32, s32, s32, s32, f32);
extern s32 timer_tick_short(void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_explosion_bursts(void *, f32, f32, f32, f32, s32, s32, s32);
extern void approach_float(void *, f32, f32);
extern void rail_group_member_glows(void *);
extern void rail_group_member_blink(RailBlinkMoby *);

typedef int Q_003B9BB8 __attribute__((mode(TI)));

/* Moves every member of a rail group along the spline with bobbing, rolling and banking,
   explodes members that take damage, and spawns their engine glows. One class in level 16 burns
   for a while before blowing up. */
void rail_group_move_members(void *self)
{
    u8 *moby = (u8 *)self;
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 bank_step = rail_member_bank_rate * 0.017453292f * 0.020000001f;
    s32 *spline = *(s32 **)(vars + 0x70);
    f32 point_count = (f32)*spline;
    f32 speed = *(f32 *)(vars + 0x14);
    s16 loop = *(s16 *)(vars + 0x80);
    u8 *member;
    u8 *member_vars;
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
    for (entry = moby_groups_003B9BB8[moby[0x21]];
         moby[0x21] != 0xFF && moby[0x21] <= moby_group_total_003B9BB8 && entry != 0 &&
         (entry[-1] >= 0 || entry == moby_groups_003B9BB8[moby[0x21]]);
         entry++) {
        member = (u8 *)(moby_array_003B9BB8 + ((*(u16 *)entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        member_vars = *(u8 **)(member + 0x68);
        old_yaw = *(f32 *)(member + 0xF8);
        if (*(s16 *)(member + 0xAA) != 0x1D3E && D_001D5476 != 0) {
            moby_set_class(member, 0x1D3E);
            ((RailGroupMoby *)member)->f2C = ((RailGroupMoby *)member)->p24->f24 * 1.5f;
            moby_anim_blend(member, 5, 0, 0);
            moby_update_bounds(member);
        }
        at = *(f32 *)(member_vars + 0x10) + *(f32 *)(member_vars + 0x8C) * fast_sin(*(f32 *)(member_vars + 0x90));
        if (point_count <= at) {
            at -= point_count;
        } else if (at < 0.0f) {
            at += point_count;
        }
        spline_sample(spline, loop, member + 0x10, member + 0xF0, 0, at);
        *(f32 *)(member_vars + 0x78) = angle_add(*(f32 *)(member_vars + 0x78), *(f32 *)(member_vars + 0x7C));
        *(f32 *)(member + 0x18) = *(f32 *)(member + 0x18) + fast_sin(*(f32 *)(member_vars + 0x78));
        *(f32 *)(member_vars + 0x10) = *(f32 *)(member_vars + 0x10) + speed;
        if (point_count <= *(f32 *)(member_vars + 0x10)) {
            *(f32 *)(member_vars + 0x10) = *(f32 *)(member_vars + 0x10) - point_count;
        }
        *(f32 *)(member_vars + 0x90) = angle_add(*(f32 *)(member_vars + 0x90), *(f32 *)(member_vars + 0x94));
        if (damage_queue_get(member, 0x8010000, 0) != 0) {
            if (member[0x31] != 0) {
                if (level_current == 0x10 && *(s16 *)(member + 0xAA) == 0x1C4E) {
                    skill_point_award(0x12);
                    *(s16 *)(member_vars + 0xAE) = 5;
                    if (*(s16 *)(member_vars + 0xAC) == 0) {
                        *(s16 *)(member_vars + 0xAC) = 0xFA;
                    }
                } else {
                    member[0x31] = 0;
                    *(u16 *)(member + 0x34) = *(u16 *)(member + 0x34) | 1;
                    *(s32 *)(member + 0x98) = 0;
                    *(Q_003B9BB8 *)(q) = 0;
                    q[2] = 0.060000002f;
                    moby_point_local(member, r, 0.0f, 0.0f, 0.0f);
                    blast_pieces_spawn(member, q, r, 0.0f, 0.0f, 5.0f, 0x23, 8, 0x10, 2.5f, 0.0f, -1, 1, 3.0f, 15.0f, 10, -1, 0, 0x1010001);
                    if (*(s16 *)(member + 0xAA) == 0x1C46 || *(s16 *)(member + 0xAA) == 0x1C87) {
                        moby_play_sound(0, 0, member);
                    }
                    if (*(s16 *)(member + 0xAA) == 0xB13) {
                        moby_play_sound(1, 0, member);
                    }
                    vec_set_length(t, member + 0xC0, *(f32 *)(member_vars + 8) * 0.020000001f * 0.6f);
                    moby_break_apart(member, 0xFF, t, 1, 0x23, 1.3f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
                }
            }
        }
        member[0xA8] = 0xFF;
        if (*(s16 *)(member_vars + 0xAC) != 0 && *(s16 *)(member + 0xAA) == 0x1C4E) {
            for (i = 0; i < *(s16 *)(member_vars + 0xAE); i++) {
                moby_point_position(member, i, q);
                qp = q;
                *(Q_003B9BB8 *)r = *(Q_003B9BB8 *)qp;
                r[3] = 5.0f;
                if (sphere_in_view(r, 0, 255.0f) >= 0) {
                    explosion_l01_burst_spawn(qp, 2, 0xFF, 0x5A, 0x32, 0.75f);
                }
            }
            if (timer_tick_short(member_vars + 0xAC) != 0) {
                member[0x31] = 0;
                *(u16 *)(member + 0x34) = *(u16 *)(member + 0x34) | 1;
                *(s32 *)(member + 0x98) = 0;
                scale = *(f32 *)(member + 0x2C) / *(f32 *)(*(u8 **)(member + 0x24) + 0x24);
                explosion_spawn(member + 0x10, 0, 0x19, 0, 0x14, 3, 0xA, 2, scale * 0.15f, 0.0f, 0.0f, 2.0f,
                                  0, 1, 1, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                camera_transform.f2C = 0;
                camera_transform.f28 = 0x25;
                camera_transform.f20 = 1.0f;
                rows = member + 0xC0;
                for (i = 14; i >= 0; i--) {
                    moby_explosion_bursts(member, 0.0f, 0.35f, 0.05f, scale, 3, 0xFF, 0);
                }
                vec_set_length(t, rows, *(f32 *)(member_vars + 8) * 0.020000001f * 0.6f);
                moby_break_apart(member, 0x3FF, t, 1, 0x23, 1.3f, 6.0f, 12.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
            }
        }
        if (member[0x31] != 0 && ((*(u8 *)(member + 0x34) ^ 1) & 1) != 0) {
            at = -angle_sub(*(f32 *)(member + 0xF8), old_yaw) * 50.0f;
            if (0.7853982f < at) {
                at = 0.7853982f;
            }
            if (at < -0.7853982f) {
                at = -0.7853982f;
            }
            approach_float(member + 0xF0, at, bank_step);
            if (*(s16 *)(member_vars + 0x82) != 0) {
                rail_group_member_glows(member);
            }
            rail_group_member_blink((RailBlinkMoby *)member);
        }
        moby_update_bounds(member);
    }
}
/* localdecomp:end func_L01_003B9BB8 */

/* localdecomp:start func_L01_003BA358 */
extern u8 camera_position_003BA358[];
extern s32 level_current_003BA358;
__asm__(".extern D_001D545C_003BA358, 16");
extern f32 vec_distance(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern s32 timer_tick_short(void *);
extern u8 *particle_spawn_on_moby(void *, void *, s32, s32, s32, f32, f32, s32, s32, s32, f32, s32, s32);

/* Spawns a rail group member's engine glow sprites at its class's offsets while the camera is
   within the member's glow distances. Class 0xD2C also blinks a tint. */
void rail_group_member_glows(void *moby)
{
    u8 *self = (u8 *)moby;
    u8 *vars = *(u8 **)(self + 0x68);

    if (*(s16 *)(self + 0xAA) == 0xD2C) {
        if (timer_tick_short(vars + 0x84) != 0) {
            *(s16 *)(vars + 0x84) = 0x1D;
            *(s32 *)(vars + 0x9C) = *(s32 *)(vars + 0x9C) == 0;
        }
        *(s32 *)(self + 0x78) = colour_lerp(*(s32 *)(self + 0x78), 0x50000046, 0.18f);
    }
    if (level_current_003BA358 == 13 && 89.0f < hero_position_z[0]) {
        return;
    }
    switch (*(s16 *)(self + 0xAA)) {
    case 0x9B0:
        {
        f32 camera_distance = vec_distance(camera_position_003BA358, self + 0x10);
        if (camera_distance < (f32)*(s32 *)(vars + 0xA0)) {
            particle_spawn_on_moby(vars + 0x30, self, 0x40804040, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x40, self, 0x40804040, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x50, self, 0x40804040, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
        }
        if (camera_distance < (f32)*(s32 *)(vars + 0xA4)) {
            particle_spawn_on_moby(vars + 0x30, self, 0x20804040, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x40, self, 0x20804040, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x50, self, 0x20804040, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1C87:
        {
        f32 camera_distance = vec_distance(camera_position_003BA358, self + 0x10);
        if (camera_distance < (f32)*(s32 *)(vars + 0xA0)) {
            particle_spawn_on_moby(vars + 0x30, self, 0x405696FF, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x40, self, 0x405696FF, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
        }
        if (camera_distance < (f32)*(s32 *)(vars + 0xA4)) {
            particle_spawn_on_moby(vars + 0x30, self, 0x205696FF, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x40, self, 0x205696FF, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1A78:
        {
        f32 camera_distance = vec_distance(camera_position_003BA358, self + 0x10);
        if (camera_distance < (f32)*(s32 *)(vars + 0xA0)) {
            particle_spawn_on_moby(vars + 0x30, self, 0x4096FF56, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x40, self, 0x4096FF56, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
        }
        if (camera_distance < (f32)*(s32 *)(vars + 0xA4)) {
            particle_spawn_on_moby(vars + 0x30, self, 0x2096FF56, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x40, self, 0x2096FF56, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1C46:
        {
        f32 camera_distance = vec_distance(camera_position_003BA358, self + 0x10);
        if (camera_distance < (f32)*(s32 *)(vars + 0xA0)) {
            particle_spawn_on_moby(vars + 0x30, self, 0x40804040, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f * 0.45f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x40, self, 0x40804040, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f * 0.45f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
        }
        if (camera_distance < (f32)*(s32 *)(vars + 0xA4)) {
            particle_spawn_on_moby(vars + 0x30, self, 0x20804040, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f * 0.25f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x40, self, 0x20804040, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f * 0.25f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0xB13:
        {
        f32 camera_distance = vec_distance(camera_position_003BA358, self + 0x10);
        if (camera_distance < (f32)*(s32 *)(vars + 0xA0)) {
            particle_spawn_on_moby(vars + 0x30, self, 0x40804040, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x40, self, 0x40804040, -1, 0, *(f32 *)(vars + 0x88) * 756000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
        }
        if (camera_distance < (f32)*(s32 *)(vars + 0xA4)) {
            particle_spawn_on_moby(vars + 0x30, self, 0x20804040, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x40, self, 0x20804040, -1, 1, *(f32 *)(vars + 0x88) * 777000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1D94:
        {
        f32 camera_distance = vec_distance(camera_position_003BA358, self + 0x10);
        if (camera_distance < (f32)*(s32 *)(vars + 0xA0)) {
            particle_spawn_on_moby(vars + 0x30, self, 0x40202080, -1, 0, *(f32 *)(vars + 0x88) * 1133999.875f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x40, self, 0x40202080, -1, 0, *(f32 *)(vars + 0x88) * 1133999.875f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x50, self, 0x40202080, -1, 0, *(f32 *)(vars + 0x88) * 1133999.875f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x60, self, 0x40202080, -1, 0, *(f32 *)(vars + 0x88) * 1133999.875f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
        }
        if (camera_distance < (f32)*(s32 *)(vars + 0xA4)) {
            particle_spawn_on_moby(vars + 0x30, self, 0x205696FF, -1, 1, *(f32 *)(vars + 0x88) * 1165500.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x40, self, 0x205696FF, -1, 1, *(f32 *)(vars + 0x88) * 1165500.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x50, self, 0x205696FF, -1, 1, *(f32 *)(vars + 0x88) * 1165500.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x60, self, 0x205696FF, -1, 1, *(f32 *)(vars + 0x88) * 1165500.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x127D:
        {
        f32 camera_distance = vec_distance(camera_position_003BA358, self + 0x10);
        if (camera_distance < (f32)*(s32 *)(vars + 0xA0)) {
            particle_spawn_on_moby(vars + 0x30, self, 0x40202080, -1, 0, *(f32 *)(vars + 0x88) * 210000.0f * 1.4f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x40, self, 0x40202080, -1, 0, *(f32 *)(vars + 0x88) * 210000.0f * 1.4f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
        }
        if (camera_distance < (f32)*(s32 *)(vars + 0xA4)) {
            particle_spawn_on_moby(vars + 0x30, self, 0x205696FF, -1, 1, *(f32 *)(vars + 0x88) * 210000.0f * 1.1f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x40, self, 0x205696FF, -1, 1, *(f32 *)(vars + 0x88) * 210000.0f * 1.1f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
        }
        }
        break;
    case 0x1290:
        {
        f32 camera_distance = vec_distance(camera_position_003BA358, self + 0x10);
        if (camera_distance < (f32)*(s32 *)(vars + 0xA0)) {
            particle_spawn_on_moby(vars + 0x30, self, 0x40804020, -1, 0, *(f32 *)(vars + 0x88) * 210000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x40, self, 0x40804020, -1, 0, *(f32 *)(vars + 0x88) * 210000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x50, self, 0x40804020, -1, 0, *(f32 *)(vars + 0x88) * 210000.0f, 0.5f, 2, 0, *(s32 *)(vars + 0xA0), 1.0f, 0, 0);
        }
        if (camera_distance < (f32)*(s32 *)(vars + 0xA4)) {
            particle_spawn_on_moby(vars + 0x30, self, 0x20905010, -1, 1, *(f32 *)(vars + 0x88) * 210000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x40, self, 0x20905010, -1, 1, *(f32 *)(vars + 0x88) * 210000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
            particle_spawn_on_moby(vars + 0x50, self, 0x20905010, -1, 1, *(f32 *)(vars + 0x88) * 210000.0f, 0.6f, 2, 0, *(s32 *)(vars + 0xA4), 1.0f, 0, 0);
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
void rail_group_member_blink(RailBlinkMoby *moby) {
    RailBlinkVars *vars = moby->vars;

    if (moby->hAA != 0x9B0) {
        return;
    }
    if (timer_tick_short(&vars->h84) != 0) {
        vars->h84 = 0x2A;
        vars->i9C = (vars->i9C == 0);
    }
    moby->i78 = colour_lerp(moby->i78, vars->i9C != 0 ? 0x50787878 : 0x50141414, 0.18f);
}
/* localdecomp:end func_L01_003BB258 */

/* localdecomp:start func_L01_003BB2E0 */
extern void rail_group_draw_exhaust_1340(S_3BAAD8m *o);
extern void rail_group_draw_exhaust_1290(RailMemberMoby1290 *self);
extern void rail_group_draw_exhaust_1c4d(RailMemberMoby1C4D *a0);
extern void rail_group_draw_exhaust_127d(RailMemberMoby127D *a0);
extern void rail_group_draw_exhaust_1c46(RailMemberMoby1C46 *a0);
extern void rail_group_draw_exhaust_9b0(RailMemberMoby *a0);
extern void rail_group_draw_exhaust_1d94(RailMemberMoby1D94 *a0);
extern void rail_group_draw_exhaust_1c87(RailMemberMoby1C87 *o);
extern void rail_group_draw_exhaust_1a78(RailMemberMoby1A78 *o);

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



extern s16 *moby_groups[];
extern int moby_group_total;
extern int moby_array;
extern void vec4_scale(f32 *, RailMemberMoby *, f32);
extern int game_mode_is_normal(void);
extern int sphere_frustum_classify(f32 *, f32);
extern void fx_moby_quad(RailMemberMoby *, void *, int, int, int, int, f32, f32, f32);

/* Draws the scrolling exhaust quads of the visible class 0x9B0 members of a rail group. */
void rail_group_draw_exhaust_9b0(RailMemberMoby *self) {
    s16 *entry;
    RailMemberMoby *member;
    RailMemberVars *vars;
    f32 sphere[4];
    int animate;

    if (self->b21 == 255) {
        return;
    }
    animate = game_mode_is_normal();
    for (entry = moby_groups[self->b21];
         self->b21 != 255 && self->b21 <= moby_group_total && entry != 0 &&
         (entry[-1] >= 0 || entry == moby_groups[self->b21]); entry++) {
        member = (RailMemberMoby *)(moby_array + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        vars = member->vars;
        if (member->b31 == 0) {
            continue;
        }
        vec4_scale(sphere, member, 0.0009765625f);
        sphere[3] *= 1.1f;
        if (sphere_frustum_classify(sphere, (f32)vars->iA8) == -1) {
            continue;
        }
        if (member->h34 & 1) {
            continue;
        }
        if (member->hAA != 2480) {
            continue;
        }
        if (member->b20 != 1) {
            continue;
        }
        if (animate) {
            vars->f1C -= 0.1f;
            if (vars->f1C <= -8.0f) {
                vars->f1C += 8.0f;
            }
        }
        fx_moby_quad(member, vars->bB0, 3, 0x60804040, 0x204090, 23, vars->f88 * 0.8f, vars->f88 * 5.0f, vars->f1C);
    }
}
/* localdecomp:end func_L01_003BB348 */

/* localdecomp:start func_L01_003BB550 */
extern void vec4_scale(f32 *, RailMemberMoby *, f32);
extern void fx_moby_quad(RailMemberMoby *, void *, int, int, int, int, f32, f32, f32);



extern s16 *moby_groups[];
extern int moby_group_total;
extern int moby_array;
extern int game_mode_is_normal(void);
extern int sphere_frustum_classify(f32 *, f32);

/* Draws the scrolling exhaust quads of the visible class 0x1D94 members of a rail group. */
void rail_group_draw_exhaust_1d94(RailMemberMoby1D94 *self) {
    s16 *entry;
    RailMemberMoby1D94 *member;
    RailMemberVars1D94 *vars;
    f32 sphere[4];
    int animate;

    if (self->b21 == 255) {
        return;
    }
    animate = game_mode_is_normal();
    for (entry = moby_groups[self->b21];
         self->b21 != 255 && self->b21 <= moby_group_total && entry != 0 &&
         (entry[-1] >= 0 || entry == moby_groups[self->b21]); entry++) {
        member = (RailMemberMoby1D94 *)(moby_array + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        vars = member->vars;
        if (member->b31 == 0) {
            continue;
        }
        ((void (*)(f32 *, RailMemberMoby1D94 *, f32))vec4_scale)(sphere, member, 0.0009765625f);
        sphere[3] *= 1.1f;
        if (sphere_frustum_classify(sphere, (f32)vars->iA8) == -1) {
            continue;
        }
        if (member->h34 & 1) {
            continue;
        }
        if (member->hAA != 7572) {
            continue;
        }
        if (member->b20 != 1) {
            continue;
        }
        if (animate) {
            vars->f1C -= 0.1f;
            if (vars->f1C <= -8.0f) {
                vars->f1C += 8.0f;
            }
        }
        ((void (*)(RailMemberMoby1D94 *, void *, int, int, int, int, f32, f32, f32))fx_moby_quad)(member, vars->bB0, 4, 0x605696FF, 192, 23, vars->f88 * 2.4f, vars->f88 * 10.0f, vars->f1C);
    }
}
/* localdecomp:end func_L01_003BB550 */

/* localdecomp:start func_L01_003BB750 */
extern void fx_moby_quad(RailMemberMoby *, void *, int, int, int, int, f32, f32, f32);
extern void vec4_scale(f32 *, RailMemberMoby *, f32);
extern int moby_array;


extern s16 *moby_groups[];
extern s32 moby_group_total;
extern s32 game_mode_is_normal(void);
extern s32 sphere_frustum_classify(f32 *, f32);

/* Draws the scrolling exhaust quads of the visible class 0x1C87 members of a rail group. */
void rail_group_draw_exhaust_1c87(RailMemberMoby1C87 *self) {
    f32 sphere[4];
    s32 animate;
    s16 *entry;
    RailMemberMoby1C87 *member;
    RailMemberVars1C87 *vars;

    if (self->b33 == 255) {
        return;
    }
    animate = game_mode_is_normal();
    entry = moby_groups[self->b33];
    while (self->b33 != 255 && self->b33 <= moby_group_total && entry != 0 && (entry[-1] >= 0 || entry == moby_groups[self->b33])) {
        member = &(*(RailMemberMoby1C87 * *)&moby_array)[*entry & 0x7FFF];
        if (member == 0) {
            return;
        }
        vars = member->vars;
        if (member->b49 != 0) {
            ((void (*)(f32 *, RailMemberMoby1C87 *, f32))((void (*)(f32 *, RailMemberMoby1D94 *, f32))vec4_scale))(sphere, member, 0.0009765625f);
            sphere[3] *= 1.1f;
            if (sphere_frustum_classify(sphere, (f32)vars->i168) != -1 && !(member->h52 & 1) && member->oclass == 7303 && member->state == 1) {
                if (animate != 0) {
                    vars->f28 -= 0.1f;
                    if (vars->f28 <= -8.0f) {
                        vars->f28 += 8.0f;
                    }
                }
                ((void (*)(RailMemberMoby1C87 *, void *, s32, s32, s32, s32, f32, f32, f32))((void (*)(RailMemberMoby1D94 *, void *, int, int, int, int, f32, f32, f32))fx_moby_quad))(member, vars->v176, 2, 0x605696FF, 192, 23, vars->f136, vars->f136 * 7.0f, vars->f28);
            }
        }
        entry++;
    }
}
/* localdecomp:end func_L01_003BB750 */

/* localdecomp:start func_L01_003BB940 */
extern void fx_moby_quad(RailMemberMoby *, void *, int, int, int, int, f32, f32, f32);
extern void vec4_scale(f32 *, RailMemberMoby *, f32);
extern int moby_array;


extern s16 *moby_groups[];
extern s32 moby_group_total;
extern s32 game_mode_is_normal(void);
extern s32 sphere_frustum_classify(f32 *, f32);

/* Draws the scrolling exhaust quads of the visible class 0x1A78 members of a rail group. */
void rail_group_draw_exhaust_1a78(RailMemberMoby1A78 *self) {
    f32 sphere[4];
    s32 animate;
    s16 *entry;
    RailMemberMoby1A78 *member;
    RailMemberVars1A78 *vars;

    if (self->b33 == 255) {
        return;
    }
    animate = game_mode_is_normal();
    entry = moby_groups[self->b33];
    while (self->b33 != 255 && self->b33 <= moby_group_total && entry != 0 && (entry[-1] >= 0 || entry == moby_groups[self->b33])) {
        member = &(*(RailMemberMoby1A78 * *)&(*(RailMemberMoby1C87 * *)&moby_array))[*entry & 0x7FFF];
        if (member == 0) {
            return;
        }
        vars = member->vars;
        if (member->b49 != 0) {
            ((void (*)(f32 *, RailMemberMoby1A78 *, f32))((void (*)(f32 *, RailMemberMoby1C87 *, f32))((void (*)(f32 *, RailMemberMoby1D94 *, f32))vec4_scale)))(sphere, member, 0.0009765625f);
            sphere[3] *= 1.1f;
            if (sphere_frustum_classify(sphere, (f32)vars->i168) != -1 && !(member->h52 & 1) && member->oclass == 6776 && member->state == 1) {
                if (animate != 0) {
                    vars->f28 -= 0.1f;
                    if (vars->f28 <= -8.0f) {
                        vars->f28 += 8.0f;
                    }
                }
                ((void (*)(RailMemberMoby1A78 *, void *, s32, s32, s32, s32, f32, f32, f32))((void (*)(RailMemberMoby1C87 *, void *, s32, s32, s32, s32, f32, f32, f32))((void (*)(RailMemberMoby1D94 *, void *, int, int, int, int, f32, f32, f32))fx_moby_quad)))(member, vars->v176, 2, 0x6096FF56, 0xC000, 23, vars->f136, vars->f136 * 7.0f, vars->f28);
            }
        }
        entry++;
    }
}
/* localdecomp:end func_L01_003BB940 */

/* localdecomp:start func_L01_003BBB30 */
extern void fx_moby_quad(RailMemberMoby *, void *, int, int, int, int, f32, f32, f32);
extern void vec4_scale(f32 *, RailMemberMoby *, f32);
extern int moby_array;



extern s16 *moby_groups[];
extern int moby_group_total;
extern int game_mode_is_normal(void);
extern int sphere_frustum_classify(f32 *, f32);

/* Draws the scrolling exhaust quads of the visible class 0x1C46 members of a rail group. */
void rail_group_draw_exhaust_1c46(RailMemberMoby1C46 *self) {
    s16 *entry;
    RailMemberMoby1C46 *member;
    RailMemberVars1C46 *vars;
    f32 sphere[4];
    int animate;

    if (self->b21 == 255) {
        return;
    }
    animate = game_mode_is_normal();
    for (entry = moby_groups[self->b21];
         self->b21 != 255 && self->b21 <= moby_group_total && entry != 0 &&
         (entry[-1] >= 0 || entry == moby_groups[self->b21]); entry++) {
        member = (RailMemberMoby1C46 *)((*(int *)&(*(RailMemberMoby1A78 * *)&(*(RailMemberMoby1C87 * *)&moby_array))) + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        vars = member->vars;
        if (member->b31 == 0) {
            continue;
        }
        ((void (*)(f32 *, RailMemberMoby1C46 *, f32))((void (*)(f32 *, RailMemberMoby1A78 *, f32))((void (*)(f32 *, RailMemberMoby1C87 *, f32))((void (*)(f32 *, RailMemberMoby1D94 *, f32))vec4_scale))))(sphere, member, 0.0009765625f);
        sphere[3] *= 1.1f;
        if (sphere_frustum_classify(sphere, (f32)vars->iA8) == -1) {
            continue;
        }
        if (member->h34 & 1) {
            continue;
        }
        if (member->hAA != 7238) {
            continue;
        }
        if (member->b20 != 1) {
            continue;
        }
        if (animate) {
            vars->f1C -= 0.1f;
            if (vars->f1C <= -8.0f) {
                vars->f1C += 8.0f;
            }
        }
        ((void (*)(RailMemberMoby1C46 *, void *, int, int, int, int, f32, f32, f32))fx_moby_quad)(member, vars->bB0, 2, 0x60804040, 0x204090, 23, vars->f88 * 0.3f, vars->f88 * 7.0f * 0.3f, vars->f1C);
    }
}
/* localdecomp:end func_L01_003BBB30 */

/* localdecomp:start func_L01_003BBD38 */
extern void fx_moby_quad(RailMemberMoby *, void *, int, int, int, int, f32, f32, f32);
extern void vec4_scale(f32 *, RailMemberMoby *, f32);



extern s16 *moby_groups[];
extern int moby_group_total;
extern int moby_array;
extern int sphere_frustum_classify(f32 *, f32);

/* Draws the scrolling exhaust quads of the visible class 0x127D members of a rail group. */
void rail_group_draw_exhaust_127d(RailMemberMoby127D *self) {
    s16 *entry;
    RailMemberMoby127D *member;
    RailMemberVars127D *vars;
    f32 sphere[4];

    if (self->b21 == 255) {
        return;
    }
    for (entry = moby_groups[self->b21];
         self->b21 != 255 && self->b21 <= moby_group_total && entry != 0 &&
         (entry[-1] >= 0 || entry == moby_groups[self->b21]); entry++) {
        member = (RailMemberMoby127D *)(moby_array + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        vars = member->vars;
        if (member->b31 == 0) {
            continue;
        }
        ((void (*)(f32 *, RailMemberMoby127D *, f32))vec4_scale)(sphere, member, 0.0009765625f);
        sphere[3] *= 1.1f;
        if (sphere_frustum_classify(sphere, (f32)vars->iA8) == -1) {
            continue;
        }
        if (member->h34 & 1) {
            continue;
        }
        if (member->hAA != 4733) {
            continue;
        }
        if (member->b20 != 1) {
            continue;
        }
        vars->f1C -= 0.1f;
        if (vars->f1C <= -8.0f) {
            vars->f1C += 8.0f;
        }
        ((void (*)(RailMemberMoby127D *, void *, int, int, int, int, f32, f32, f32))fx_moby_quad)(member, vars->bB0, 2, 0x605696FF, 192, 23, vars->f88 * 0.4f, vars->f88 * 4.0f, vars->f1C);
    }
}
/* localdecomp:end func_L01_003BBD38 */

/* localdecomp:start func_L01_003BBF18 */
extern void fx_moby_quad(RailMemberMoby *, void *, int, int, int, int, f32, f32, f32);
extern void vec4_scale(f32 *, RailMemberMoby *, f32);



extern s16 *moby_groups[];
extern int moby_group_total;
extern int moby_array;
extern int sphere_frustum_classify(f32 *, f32);

/* Draws the scrolling exhaust quads of the visible class 0x1C4D members of a rail group. */
void rail_group_draw_exhaust_1c4d(RailMemberMoby1C4D *self) {
    s16 *entry;
    RailMemberMoby1C4D *member;
    RailMemberVars1C4D *vars;
    f32 sphere[4];

    if (self->b21 == 255) {
        return;
    }
    for (entry = moby_groups[self->b21];
         self->b21 != 255 && self->b21 <= moby_group_total && entry != 0 &&
         (entry[-1] >= 0 || entry == moby_groups[self->b21]); entry++) {
        member = (RailMemberMoby1C4D *)(moby_array + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        vars = member->vars;
        if (member->b31 == 0) {
            continue;
        }
        ((void (*)(f32 *, RailMemberMoby1C4D *, f32))vec4_scale)(sphere, member, 0.0009765625f);
        sphere[3] *= 1.1f;
        if (sphere_frustum_classify(sphere, (f32)vars->iA8) == -1) {
            continue;
        }
        if (member->h34 & 1) {
            continue;
        }
        if (member->hAA != 7245) {
            continue;
        }
        if (member->b20 != 1) {
            continue;
        }
        vars->f1C -= 0.1f;
        if (vars->f1C <= -8.0f) {
            vars->f1C += 8.0f;
        }
        ((void (*)(RailMemberMoby1C4D *, void *, int, int, int, int, f32, f32, f32))fx_moby_quad)(member, vars->bB0, 2, 0x605696FF, 192, 23, vars->f88 * 0.4f, vars->f88 * 3.0f, vars->f1C);
    }
}
/* localdecomp:end func_L01_003BBF18 */

/* localdecomp:start func_L01_003BC0F8 */
extern void fx_moby_quad(RailMemberMoby *, void *, int, int, int, int, f32, f32, f32);
extern void vec4_scale(f32 *, RailMemberMoby *, f32);
extern int moby_array;
extern s16 *moby_groups[];


extern s32 moby_group_total __attribute__((section(".sdata")));

extern s32 sphere_frustum_classify(f32 *, f32);

/* Draws the scrolling exhaust quads of the visible class 0x1290 members of a rail group, two
   layers each. */
void rail_group_draw_exhaust_1290(RailMemberMoby1290 *self) {
    f32 sphere[4];
    u16 *entry;
    RailMemberMoby1290 *member;
    RailMemberVars1290 *vars;
    f32 width;
    f32 length;

    if (self->group != 255) {
        entry = ((u16 * *)&moby_groups)[self->group];
        while (self->group != 255 && self->group <= moby_group_total && entry != 0 &&
               (((s16 *)entry)[-1] >= 0 || entry == ((u16 * *)&moby_groups)[self->group])) {
            member = &(*(RailMemberMoby1290 * *)&moby_array)[*entry & 0x7FFF];
            if (member == 0) break;
            vars = member->vars;
            if (member->visible != 0) {
                ((void (*)(f32 *, RailMemberMoby1290 *, f32))vec4_scale)(sphere, member, 0.0009765625f);
                sphere[3] *= 1.1f;
                if (sphere_frustum_classify(sphere, (f32)vars->range) != -1 && !(member->flags & 1) &&
                    member->oclass == 4752 && member->state == 1) {
                    vars->phase -= 0.1f;
                    if (vars->phase <= -8.0f) {
                        vars->phase += 8.0f;
                    }
                    width = vars->size * 0.4f;
                    length = vars->size * 3.0f;
                    ((void (*)(RailMemberMoby1290 *, void *, s32, u32, u32, s32, f32, f32, f32))fx_moby_quad)(member, vars->trail0, 2, 0x60804020, 0xC00000, 23, width, length, vars->phase);
                    ((void (*)(RailMemberMoby1290 *, void *, s32, u32, u32, s32, f32, f32, f32))fx_moby_quad)(member, vars->trail1, 1, 0x60804020, 0xC00000, 23, width * 1.5f, length * 1.5f, vars->phase);
                }
            }
            entry++;
        }
    }
}
/* localdecomp:end func_L01_003BC0F8 */

/* localdecomp:start func_L01_003BC320 */
extern int moby_array;
extern s16 *moby_groups[];
extern void fx_moby_quad(RailMemberMoby *, void *, int, int, int, int, f32, f32, f32);
extern void vec4_scale(f32 *, RailMemberMoby *, f32);

extern int game_mode_is_normal(void);
extern int sphere_frustum_classify(f32 *, f32);
extern int moby_group_total;

/* Draws the scrolling exhaust quads of the visible class 0x1340 members of a rail group. */
void rail_group_draw_exhaust_1340(S_3BAAD8m *self) {
    u16 *entry;
    int animate;
    S_3BAAD8m *member;
    S_3BAAD8v *vars;
    f32 sphere[4];

    if (self->b21 == 255) {
        return;
    }
    animate = game_mode_is_normal();
    entry = ((u16 * *)&moby_groups)[self->b21];
    while (self->b21 != 255 && self->b21 <= moby_group_total && entry != 0
           && (((s16 *)entry)[-1] >= 0 || entry == ((u16 * *)&moby_groups)[self->b21])) {
        member = (S_3BAAD8m *)((*(u8 * *)&moby_array) + (*entry & 0x7FFF) * 256);
        if (member == 0) {
            return;
        }
        vars = member->v;
        if (member->b31 != 0) {
            ((void (*)(f32 *, S_3BAAD8m *, f32))vec4_scale)(sphere, member, 0.0009765625f);
            sphere[3] *= 1.1f;
            if (sphere_frustum_classify(sphere, vars->xA8) != -1 && !(member->h34 & 1) && member->hAA == 4928 && member->b20 == 1) {
                if (animate != 0) {
                    vars->f1C -= 0.1f;
                    if (vars->f1C <= -8.0f) {
                        vars->f1C += 8.0f;
                    }
                }
                ((void (*)(S_3BAAD8m *, void *, int, int, int, int, f32, f32, f32))fx_moby_quad)(member, vars->xB0, 2, 0x605696FF, 192, 23, vars->f88, vars->f88 * 7.0f, vars->f1C);
            }
        }
        entry++;
    }
}
/* localdecomp:end func_L01_003BC320 */
