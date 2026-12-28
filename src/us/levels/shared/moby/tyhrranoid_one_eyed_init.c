#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/moby_types.h"


typedef struct S_351E18m {
    u8 pad0[0x10];
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    u8 pad1c[4];
    u8 unk_20;
    u8 pad21[3];
    MobyFadeEffectUpdateView *unk_24;
    u8 pad28[8];
    u8 unk_30;
    u8 unk_31;
    u8 pad32[2];
    u8 unk_34;
    u8 pad35[0x33];
    struct S_351E18v *unk_68;
    u8 pad6c[3];
    u8 unk_6F;
    u8 pad70[0x25];
    u8 unk_95;
    u8 pad96[2];
    s32 unk_98;
    u8 pad9c[0x16];
    s16 unk_B2;
} S_351E18m;

/* localdecomp:start func_L01_00352328 */
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern void path_node_collect(struct Moby *, u8 *, s32, u8 *);
extern f32 rand_range_signed_us(f32, f32);
extern void walker_set_params(struct Moby *, f32, f32, f32, f32);
extern Class19E1Interface *class_vtable_get_kind0(s32, s32);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern s32 level_current_us;
extern struct Moby *moby_array_base_veldin_us;
extern u8 *moby_array_end_veldin_us;


/* First-frame setup of the One-Eyed Tyhrranoid: random scale and health, up to eight nearby-class
   mobys (classes 0x1BAF, 0x1BBE, 0x1E8D) hidden and remembered, movement and attack settings, and
   the starting state. Always returns 0. */
s32 tyhrranoid_one_eyed_init_us(S_351E18m *m) {
    struct Moby *obj = (struct Moby *)m;
    struct TyhrranoidOneEyedVars *p = obj->pvar;
    TyhrranoidMoveSettings *state = (TyhrranoidMoveSettings *)p;
    struct Moby *e;
    s32 i;
    s32 k;
    f32 a, b, r;
    Class19E1Interface *t;
    u8 **w;
    u8 *c1;
    u8 *c2;
    if (rand_below_us(2)) {
        obj->mode_flags |= 0x8000;
    }
    obj->update_dist = 0x40;
    i = 0;
    c1 = &p->unk_3F0[0x20];
    c2 = &p->path_slot;
    r = rand_range_us(1.25f, 1.5f);
    w = (u8 **)p->unk_3F0;
    p->unk_5D4 = r;
    obj->scale = obj->pclass->scale * r;
    p->unk_5DC = 30;
    p->unk_5DE = 0;
    for (k = 7; k >= 0; k--) {
        w[k] = 0;
    }
    for (e = moby_array_base_veldin_us; (u8 *)e < moby_array_end_veldin_us; e++) {
        if (e->oclass == 0x1BAF || e->oclass == 0x1BBE || e->oclass == 0x1E8D) {
            w[i] = (u8 *)e;
            e->collision = 0;
            e->mode_flags = (e->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(e, 1);
            i++;
            if (i >= 8) {
                break;
            }
        }
    }
    if (p->map_path_index != 0 && level_current_us == 1) {
        p->unk_478 = level_current_us;
    } else {
        p->unk_478 = 0;
    }
    p->path_slot = 0;
    path_node_collect(obj, c1, 12, c2);
    p->position = obj->position;
    p->position2 = obj->position;
    p->unk_308 = rand_range_signed_us(0.0f, 15.0f) * DEG_TO_RAD(1.0f);
    p->state = 0x10;
    p->behavior = 4;
    p->probe_range = 0.5f;
    p->probe_offset = 0.5f;
    p->repel = 0.15f;
    p->no_flinch = 1;
    if (rand_below_us(2)) {
        p->death_sequence = 7;
        p->death_end_frame = 0x11;
        p->death_stop_frame = 0xB;
    } else {
        p->death_sequence = 8;
        p->death_end_frame = 0x13;
        p->death_stop_frame = 0xA;
    }
    state->unk_17C = 0.25f;
    state->unk_180 = NTSC_FRAME_TIME;
    state->unk_184 = 0.0069444445f;
    state->unk_188 = 0.00972222257f;
    state->unk_18C = 0.000555555569f;
    state->unk_1DA = 4;
    state->unk_1DB = 0xFF;
    state->unk_1D8 = 0;
    state->unk_1D9 = 0;
    state->unk_1A9 = 1;
    state->unk_1A0 = m->unk_18 - 10.0f;
    if (level_current_us == 12) {
        state->unk_1AA = 0x280B;
    }
    b = 0.5f;
    a = 1.0f;
    p->step_up = b;
    p->step_down = a;
    p->walker_radius = 0.4f;
    p->clearance = 0.25f;
    p->max_slope = DEG_TO_RAD(80.0f);
    p->turn_limit = DEG_TO_RAD(20.0f);
    p->gravity = 0.00138888892f;
    walker_set_params(obj, 0.00333333341f, 0.0666666701f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    p->damage.look_distance = 0x14;
    p->damage.look_height = 0xE;
    if (p->damage.max_health == 0) {
        p->damage.health = a;
        p->damage.max_health = 1;
    }
    p->damage.aim_height = b;
    p->damage.team = 0;
    p->damage.hit_sound = 1;
    p->damage.life_state = 1;
    p->damage.swallowed = 0;
    p->damage.infected = 0;
    p->timer_2E0 = 0;
    p->timer_2E4 = 0;
    p->react_delay = 0;
    p->unk_2E8 = 0;
    p->unk_330 = 0;
    if (p->unk_47C != 0) {
        p->damage.suckable = 0;
        p->damage.riftable = 0;
    }
    if (p->unk_2DC < p->unk_2D4) {
        p->unk_2DC = p->unk_2D4 + p->unk_2D4;
    }
    if (p->map_path_index != 0) {
        obj->lod_dist = 0;
    }
    if (level_current_us == 1) {
        s32 h = (s16)obj->uid;
        if (h == 10) {
            obj->lod_dist = 0;
        } else if (h == 12 || h == 14 || h == 16 || h == 0x255 || h == 0x256) {
            obj->lod_dist = 0;
        }
    }
    if (p->map_path_index > 0) {
        t = class_vtable_get_kind0(0x19E1, 0x6C);
        p->map_path_index = -1;
        if (obj->cur_seq != 0) {
            moby_anim_blend_us(obj, 0, 0, 0);
        }
        p->unk_24E = 0x11;
        p->unk_24F = 5;
        t->unk_00(obj);
    } else if (p->unk_346 != 0 || p->unk_47C != 0) {
        if (obj->cur_seq != 0) {
            moby_anim_blend_us(obj, 0, 0, 0);
        }
        moby_set_state(obj, 0x12, 7);
        obj->mode_flags = (obj->mode_flags | 0x41) & 0xEFFF;
        obj->collision = 0;
        moby_sounds_stop(obj, 1);
        p->react_delay = 0xF;
    } else if (p->unk_344 != 0) {
        moby_set_state(obj, 0x12, 7);
        obj->mode_flags = (obj->mode_flags | 0x41) & 0xEFFF;
        obj->collision = 0;
        moby_sounds_stop(obj, 1);
    } else if (p->moby_index != -1) {
        moby_set_state(obj, 1, 0);
        if (obj->cur_seq != 0) {
            moby_anim_blend_us(obj, 0, rand_int_us(0, 10), 0);
        }
    } else {
        moby_set_state(obj, 4, 1);
        if (obj->cur_seq != 3) {
            moby_anim_blend_us(obj, 3, rand_int_us(0, 10), 0);
        }
        if (p->unk_340 != 0) {
            s32 x = rand_int_us(0, 7);
            if (obj->cur_seq != 2) {
                moby_anim_blend_us(obj, 2, x << 1, 0);
            }
            moby_set_state(obj, 2, -1);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00352328 */
