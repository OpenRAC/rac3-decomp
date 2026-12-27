#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "structs/shared_weapons_records.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_00536728 */
#include "vu0.h"


extern u8 hero_value_decode_table_us[];
extern f32 coll_hit_point_mp_us[4];
extern u8 mine_held_offset_us;
__asm__(".extern D_L39_0024AE70, 4");
extern u8 mine_throw_local_velocity_us;
__asm__(".extern D_L39_0024AE80, 4");
extern u8 D_L39_0024AE90_00536728;
__asm__(".extern D_L39_0024AE90_00536728, 4");
extern s16 player_mine_lists_mp_us[][64];

extern void mp_player_find_by_moby(struct Moby *, u8 **);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern s32 gadget_event_take_us(void *, s32, s32, void *);
extern u8 *player_shot_find(s32, s32);
extern s32 fast_subtract_rotations_cf(void *);
extern s32 timer_tick_short_us(void *);
extern void hero_fire_anim_start_mp_us(void *, s32);
extern void hero_play_sound_mp(void *, s32, s32);
extern void throw_velocity_solve_mp(void *, void *, void *, s32, f32, f32, f32, f32, s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void hero_ammo_use_mp(void *, s32, s32);
extern void mine_throw_us(void *, void *, void *);
extern void moby_remove_us(void *);
extern void append_unique_moby_index(void *, short *, short);
extern s32 hero_ammo_mp(void *, s32);
extern u8 *mine_spawn_held_us(void *, void *, void *, void *, u32);


static __inline__ u32 decode_00536EB0(u8 *p) {
    MineLauncherUpdateView buf;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*p == 0) {
        return 0;
    }
    n = *p;
    k = ((u32)p - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)p;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* pos = `coll_hit_point_mp_us` + (target - pos) * 0.15f */
static __inline__ void approach_00536EB0(void *pos, void *target) {
    f32 v[4] __attribute__((aligned(16)));

    vec_sub_ba(v, target, pos);
    vec_set_length_us(v, v, 0.15f);
    vec_add_ba(v, coll_hit_point_mp_us, v);
    *(vu0_q *)pos = *(vu0_q *)v;
}

/* Per-tick update of the held weapon of item 6 (class 0x1098): keeps a shot in the player's hand,
   throws it when the player fires, follows the player's state and animation events, and removes
   the held shot when the weapon is put away. The shot is probably a mine. */
void mine_launcher_update_mp_us(struct Moby *o) {
    struct MineLauncherVars *ex;
    struct GetStateRecord *g;
    s32 rc;
    f32 tmp[4] __attribute__((aligned(16)));
    MineLauncherAnimEvent sb __attribute__((aligned(16)));

    if (o == 0) return;
    ex = o->pvar;
    if (o->state == 0) {
        mp_player_find_by_moby(o, (u8 **)&ex->player);
    }
    g = ex->player;
    if (g == 0) return;
    ex->pos = g->unk_730;
    if (o->state == 3) {
        vec_rotate_by_matrix_us(tmp, &D_L39_0024AE90_00536728, o->matrix);
    } else {
        vec_rotate_by_matrix_us(tmp, &mine_held_offset_us, o->matrix);
    }
    vec_add_ba(&ex->pos, &ex->pos, tmp);
    vec4_transform_us(ex, &mine_throw_local_velocity_us, g->unk_20);
    vec_add_ab(ex, ex, &g->unk_A0);
    if (&ex->unk_20->bsphere != 0) {
        if (o->state == 3) {
            ex->unk_20->scale += ex->unk_20->pclass->scale * 0.05f;
        } else {
            ex->unk_20->scale = ex->unk_20->pclass->scale * 0.3f;
        }
        ex->unk_20->ray_coll = 0;
    }
    if (&ex->unk_20->bsphere == 0 || ex->unk_20->state == 0xFE || ex->unk_20->state == 0xFD) {
        ex->unk_20 = 0;
    }
    rc = gadget_event_take_us(g->unk_1A40, 0, 1, &sb);
    if (rc == 8) {
        ex->unk_27 = 0x14;
        ex->unk_28 = sb.unk_2E;
        if (0.0f <= sb.shot_id) {
            struct Moby *m = player_shot_find(sb.player_index, (s32)sb.shot_id);
            if (m != 0) {
                ((struct MineFireMessageFillVars2 *)m->pvar)->unk_5C = -1;
                m->update_dist = 0xFF;
            }
        }
    }
    fast_subtract_rotations_cf(&ex->unk_26);
    if (fast_subtract_rotations_cf(&ex->unk_27) != 0) {
        g->unk_1A0D = 0;
    }
    if ((decode_00536EB0(g->unk_19E4) ^ 1) == 0) {
        (*(void (**)(void *, s32, s32, s32, s32))(g->unk_14 + 0x34))(g, 0x1D, 1, 0, 1);
    }
    if ((decode_00536EB0(g->unk_19E4) ^ 0x1D) == 0 && rc == 8) {
        hero_fire_anim_start_mp_us(g, -1);
        g->unk_1A0D = 1;
    }
    if ((g->unk_1A07 != 0 && g->unk_30C == 5) || ((decode_00536EB0(g->unk_19E4) ^ 0x22) == 0 && g->unk_2F0 == 5)) {
        o->state = 3;
    }
    if (ex->unk_26 == 0) {
        if (((decode_00536EB0(g->unk_19E4) ^ 0x22) != 0 && g->unk_1A07 != 0 && g->unk_30C == 0x11) ||
            ((decode_00536EB0(g->unk_19E4) ^ 0x22) == 0 && g->unk_2F0 == 0x10) ||
            (o->state == 3 && g->unk_24FF == 0 && g->unk_1A07 == 0 && (decode_00536EB0(g->unk_19E4) ^ 0x22) != 0)) {
            ((s32 (*)(void *, s32, s32))hero_play_sound_mp)(g, 0x10, 0);
            o->state = 4;
        }
    }
    if (&ex->unk_20->bsphere != 0 && g->unk_1A0C == 0) {
        throw_velocity_solve_mp(g, ex->unk_20->pvar, ex, 0, 1.5f, 7.0f, 0.100000009f, 0.003277777927f, 0);
    }
    if (g != 0 && g->unk_474 == 3) {
        o->state = 7;
    }
    switch (o->state) {
    case 0:
        ex->unk_20 = 0;
        ex->timer = 7;
        if (o->anim_flags & 2) {
            o->state = 2;
        } else {
            o->state = 1;
        }
    case 1:
        if (o->anim_flags & 2) {
            o->state = 2;
        }
        break;
    case 3:
        if (g->unk_24FF == 0) {
            break;
        }
        g->unk_24FF = 0;
        if (g->unk_18F0.x != 0.0f) {
            ex->pos = g->unk_18F0;
        }
        if (coll_line_us(g->unk_E0, &ex->pos, 2, 0, 0) != 0) {
            approach_00536EB0(&ex->pos, g->unk_E0);
        }
        if (&ex->unk_20->bsphere != 0) {
            ex->unk_20->position = ex->pos;
        }
        o->state = 4;
    case 4:
        if (&ex->unk_20->bsphere != 0) {
            hero_ammo_use_mp(g, 6, 1);
            {
                MineLauncherUpdateMpData *e = ex->unk_20->pvar;
                e->unk_7E = ex->unk_28;
                mine_throw_us(&ex->pos, &ex->unk_20->bsphere, e);
            }
            ex->unk_20->scale = ex->unk_20->pclass->scale;
            ex->unk_20->ray_coll = 1;
            ex->unk_26 = 7;
            append_unique_moby_index(&ex->unk_20->bsphere, player_mine_lists_mp_us[g->unk_2544], 0x3F);
            ex->unk_20 = 0;
            ex->timer = 10;
            o->state = 5;
        }
        break;
    case 5:
        if (ex->unk_27 == 0) {
            g->unk_1A0D = 0;
            o->state = 2;
        }
        break;
    case 6:
        o->state = 7;
        break;
    case 7:
        if (&ex->unk_20->bsphere != 0) {
            moby_remove_us(&ex->unk_20->bsphere);
            ex->unk_20 = 0;
        }
        break;
    }
    timer_tick_short_us(&ex->timer);
    if (&ex->unk_20->bsphere != 0) {
        ex->unk_20->position = ex->pos;
    } else if (ex->timer == 0) {
        if (hero_ammo_mp(g, -1) != 0) {
            f32 v[4] __attribute__((aligned(16)));

            qzero(v);
            ex->unk_20 = mine_spawn_held_us(o, g, &ex->pos, v, 0xFFFFFFFF);
        }
    }
}
/* localdecomp:end func_L39_00536728 */
