#include "common.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos_sewers.h"
#include "structs/aquatos_sewers_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/enemies_types.h"

/* localdecomp:start func_U_L28_003915C8 */

typedef struct {
    u8 pad_00[0x78];
    f32 step_up;
    f32 step_down;
    f32 max_slope;
    u8 pad_84[0x20];
    f32 stop_distance;
    s32 flags;
    u8 pad_AC[0x174];
    f32 unk_220;
    f32 unk_224;
    u8 pad_228[0xC];
    s16 target_valid;
    u8 pad_236[0xBA];
    s32 unk_2F0;
    u8 pad_2F4[0x4];
    s32 shape_group;
    u8 pad_2FC[0x4];
    s32 moby_index;
    u8 pad_304[0x4];
    s32 unk_308;
    u8 pad_30C[0x4];
    s32 unk_310;
    u8 pad_314[0x4];
    s32 unk_318;
    u8 pad_31C[0x10];
    s32 timer;
    u8 pad_330[0x8];
    s32 post_index;
    u8 pad_33C[0x4];
    s32 unk_340;
    s32 unk_344;
    s32 counter;
    f32 position_z;
} AmbushEnemyVars;

typedef struct {
    u8 pad_00[0x10];
    s32 collision;
    u8 pad_14[0x30];
    u16 unk_44;
} AmbushEnemyClass;

extern u8 *moby_table_base_aquatos_sewers_us;
extern u8 zero_vector_us[8];
extern struct MapPathTable *map_path_table_aquatos_sewers_us[];
extern s32 level_current_us;
extern s32 ambush_enemy_volley_shot_count_us;
extern f32 ambush_enemy_aim_jitter_per_unit_us;
extern f32 ambush_enemy_shoot_anim_frame_us;
extern f32 ambush_enemy_shot_speed_per_unit_us;
extern f32 ambush_enemy_shot_gravity_us;
extern f32 ambush_enemy_strike_range_us;
extern s32 ambush_enemy_strike_second_start_frame_us;
extern s32 ambush_enemy_strike_second_end_frame_us;
extern s32 ambush_enemy_strike_first_start_frame_us;
extern s32 ambush_enemy_strike_first_end_frame_us;
extern f32 D_U_001DDD00;
__asm__(".extern D_U_001DDCD8, 4");
__asm__(".extern D_U_001DDCDC, 4");
__asm__(".extern D_U_001DDCE0, 4");
__asm__(".extern D_U_001DDCE4, 4");
__asm__(".extern D_U_001DDCE8, 4");
__asm__(".extern D_U_001DDCEC, 4");
__asm__(".extern D_U_001DDCF0, 4");
__asm__(".extern D_U_001DDCF4, 4");
__asm__(".extern D_U_001DDCF8, 4");
__asm__(".extern D_U_001DDCFC, 4");
__asm__(".extern D_U_001DDD00, 4");

extern s32 func_U_003926B8(struct AmbushEnemyRecord *);
extern void func_U_00392C48(struct AmbushEnemyRecord *);
extern s32 func_U_00392D70(struct AmbushEnemyRecord *, s32);
extern s32 func_U_00392E68(struct AmbushEnemyRecord *, s32);
extern void func_U_00392AF8(void *);
extern void func_U_00400B60(void *);
extern void func_U_0040C4F8(void *, s32, s32);
extern s32 func_U_0041C7D8(void *);
extern s32 func_U_0041C800(void *);
extern s32 func_U_0041CB00(void *, s32);
extern s32 func_U_0040AE68(s32, s32);
extern void func_U_0040C1B8(void *, s32, s32, s32);
extern s32 func_U_0041A988(void *, void *);
extern void func_U_00418878(u8 *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32,
                              s32);
extern void func_U_0040B810(u8 *, s32, s32);
extern void func_U_00312800(void *, s32, s32);
extern void func_U_00401FD8(void *, s32, void *);
extern s32 func_U_0041E558(void *, s32, f32);
extern void func_U_0038E3E0(struct AmbushEnemyRecord *, u8 *);
extern void func_U_003E5590(s32, s32);
extern f32 func_U_003D7CC8(void *, void *);
extern f32 func_U_003D8118(f32, f32);
extern s32 func_U_004151D0(void *, f32);
extern f32 func_U_0040D3E0(void *, s32, s32, f32);
extern void func_U_00420AF0(void *, void *, s32, s32);
extern void func_U_0041F200(void *, void *);
extern s32 func_U_00420788(void *, s32);
extern f32 func_U_003D7C70(void *, void *);
extern void func_U_0040D8E8(struct AmbushEnemyRecord *, void *, s32, s32, s32, s32, f32, f32, f32);
extern s32 func_U_004206B0(void *, f32);
extern f32 func_U_00400E40(void *);
extern void func_U_00412F60(void *, f32);
extern void func_U_003D7D78(void *, void *, f32);
extern f32 func_U_0040E9F8(void *, void *, s32, f32, f32);
extern s32 func_U_00393930(void *, void *, void *, f32, f32);
extern void func_U_0040DA30(struct AmbushEnemyRecord *, s32, f32, s32, f32, f32, s32, s32, s32);


/* Update of a sewer enemy that may wait hidden behind a linked moby: when triggered it breaks
   that moby, comes out along a path, chases its target, lobs projectiles or strikes at close
   range, and goes back home when the target leaves its area. */
void ambush_enemy_update_us(struct AmbushEnemyRecord *self) {
    struct Moby *moby = (struct Moby *)self;
    struct AmbushEnemyVars *st = moby->pvar;
    AmbushEnemyVars *state = (AmbushEnemyVars *)st;
    s32 found;
    s32 idx, idx2, idx3, i2;
    s32 r;
    s32 r4;
    s32 i;
    struct MapPathTable *path;
    f32 d0, g;

    if (func_U_003926B8(self) != 0) {
        func_U_00400B60(self);
        return;
    }

    switch (self->state2) {
    case 3:
        found = 0;
        if (func_U_00392D70(self, 0) != 0) {
            found = 1;
            state->post_index = 0;
        } else if (func_U_00392D70(self, 1) != 0) {
            found = 1;
            state->post_index = 1;
        }
        if (state->unk_340 != 0 && func_U_0041CB00(&st->target_info.position, state->shape_group) != 0) {
            func_U_0040C4F8(self, 1, 0);
        }
        if (state->unk_344 != 0 && func_U_0041CB00(&st->target_info.position, state->unk_310) != 0) {
            func_U_0040C4F8(self, 1, 0);
        }
        if (found) {
            u8 *o;
            ((AmbushEnemyUpdatePvars *)((u8 *)st + (state->post_index << 2)))->unk_340 = 1;
            o = self->pclass;
            moby->mode_flags &= ~0x41;
            moby->mode_flags |= ((AmbushEnemyClass *)o)->unk_44 & 0x1000;
            moby->collision = ((AmbushEnemyClass *)o)->collision;
            func_U_0040C4F8(self, 4, 1);
            idx3 = state->post_index ? state->unk_318 : state->moby_index;
            if (idx3 != -1) {
                func_U_0040C4F8(self, 2, 1);
            }
        }
        break;
    case 4:
        found = 0;
        if (func_U_00392D70(self, 0) != 0) {
            found = 1;
            state->post_index = 0;
        } else if (func_U_00392D70(self, 1) != 0) {
            found = 1;
            state->post_index = 1;
        }
        if (found) {
            u8 *o = self->pclass;
            moby->mode_flags &= ~0x41;
            moby->mode_flags |= ((AmbushEnemyClass *)o)->unk_44 & 0x1000;
            moby->collision = ((AmbushEnemyClass *)o)->collision;
            ((AmbushEnemyUpdatePvars *)((u8 *)st + (state->post_index << 2)))->unk_340 = 1;
            func_U_0040C4F8(self, 10, 1);
            if (moby->cur_seq != 8) {
                func_U_0040C1B8(self, 8, 0, 10);
            }
        }
        break;
    case 0:
        if (state->target_valid == 1) {
            if (func_U_00392E68(self, 0) != 0) {
                state->post_index = 0;
                if (state->unk_340 == 0) {
                    goto no;
                }
                func_U_0040C4F8(self, 4, 1);
            } else if (func_U_00392E68(self, 1) != 0) {
                state->post_index = 1;
                if (state->unk_344 != 0) {
                    func_U_0040C4F8(self, 4, 1);
                } else {
                no:
                    func_U_0040C4F8(self, 12, 3);
                }
            }
        }
        break;
    case 1:
        if (state->target_valid != 1 && func_U_0041C800(self) == 0 && self->state != 10) {
            func_U_0040C4F8(self, 6, 0);
            state->timer = func_U_0040AE68(0x244, 0x258);
        }
        break;
    case 2:
        r = func_U_0041A988(self, &st->reaction);
        if (func_U_0041C7D8(self) != 0 && self->prev_state == 2) {
            idx2 = state->post_index ? state->unk_318 : state->moby_index;
            if (idx2 != -1) {
                u8 *m = moby_table_base_aquatos_sewers_us + (idx2 << 8);
                func_U_00418878(m, 0x4FFF, zero_vector_us, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f,
                    0, 3);
                func_U_00418878(m, 0x4FFF, zero_vector_us, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f,
                    0, 3);
                func_U_0040B810(m, 0, 3);
                func_U_00400B60(m);
                if (state->post_index == 0) {
                    state->moby_index = -1;
                } else {
                    state->unk_318 = -1;
                }
            }
        }
        if (r & 1) {
            vu0_v4 q;
            vu0_v4 p;
            vu0_v4 *pq;
            func_U_00392AF8(self);
            func_U_00312800(self, 7, 0);
            for (i = 4; i < 8; i++) {
                func_U_00401FD8(self, i, &p);
                pq = &q;
                q = p;
                q.w = 5.0f;
                if (func_U_0041E558(pq, 0, 255.0f) >= 0) {
                    func_U_0038E3E0(self, &p);
                }
            }
            if (state->moby_index != -1) {
                u8 *m = moby_table_base_aquatos_sewers_us + (state->moby_index << 8);
                func_U_00418878(m, 0x4FFF, zero_vector_us, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f,
                    0, 3);
                func_U_00418878(m, 0x4FFF, zero_vector_us, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f,
                    0, 3);
                func_U_0040B810(m, 0, 3);
                func_U_00400B60(m);
            }
            if (state->unk_318 != -1) {
                u8 *m = moby_table_base_aquatos_sewers_us + (state->unk_318 << 8);
                func_U_00418878(m, 0x4FFF, zero_vector_us, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f,
                    0, 3);
                func_U_00418878(m, 0x4FFF, zero_vector_us, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f,
                    0, 3);
                func_U_0040B810(m, 0, 3);
                func_U_00400B60(m);
            }
            return;
        }
        if (r & 2) {
            if (state->target_valid == 1) {
                func_U_0040C4F8(self, 4, 1);
            } else {
                func_U_0040C4F8(self, 1, 0);
                state->timer = func_U_0040AE68(0x244, 0x258);
            }
        }
        break;
    }

    switch (self->state) {
    case 1:
        if (func_U_0041C7D8(self) != 0 && moby->cur_seq != 1) {
            func_U_0040C1B8(self, 1, 0, 10);
        }
        break;
    case 2:
        i2 = state->post_index ? state->unk_308 : state->unk_2F0;
        path = map_path_table_aquatos_sewers_us[i2];
        if (func_U_0041C7D8(self) != 0) {
            if (level_current_us == 8) {
                func_U_003E5590(0xB76, 0x4650);
            }
            if (moby->cur_seq != 0) {
                func_U_0040C1B8(self, 0, 0, 10);
            }
            d0 = func_U_003D7CC8(&path->pts[0], &st->position);
            if (func_U_003D7CC8(&path->pts[path->count - 1], &st->position) < d0) {
                moby->position.x = path->pts[path->count - 1].x;
                moby->position.y = path->pts[path->count - 1].y;
            } else {
                moby->position.x = path->pts[0].x;
                moby->position.y = path->pts[0].y;
            }
            moby->rotation.z = func_U_003D8118(state->unk_220 - moby->position.x, state->unk_224 - moby->position.y);
        }
        if (func_U_004151D0(self, 20.0f) != 0 && moby->prev_seq == 0) {
            u8 *m = moby_table_base_aquatos_sewers_us + ((state->post_index ? state->unk_318 : state->moby_index) << 8);
            func_U_00418878(m, 0x4FFF, zero_vector_us, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f,
                0, 3);
            func_U_00418878(m, 0x4FFF, zero_vector_us, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f,
                0, 3);
            func_U_0040B810(m, 0, 3);
            func_U_00400B60(m);
            if (state->post_index == 0) {
                state->moby_index = -1;
            } else {
                state->unk_318 = -1;
            }
        }
        if (moby->anim_flags & 2) {
            func_U_0040C4F8(self, 4, -1);
        }
        break;
    case 10: {
        f32 h;
        h = func_U_0040D3E0(self->unk_10, 0x10, 0, 0.5f);
        if (h < 959.0f && state->position_z >= 959.0f) {
            h = 959.0f;
        }
        if (h < 959.0f && state->position_z >= 959.0f) {
            h = 959.0f;
        }
        moby->position.z -= 0.583333373f;
        if (moby->position.z < h) {
            moby->position.z = h;
        }
        if (moby->anim_flags & 2) {
            func_U_0040C4F8(self, 4, -1);
            if (moby->cur_seq != 2) {
                func_U_0040C1B8(self, 2, 0, 8);
            }
        }
        break;
    }
    case 4:
        idx = state->post_index ? state->unk_308 : state->unk_2F0;
        if (func_U_0041C7D8(self) != 0) {
            state->flags &= ~4;
            state->flags &= ~0x10;
            state->step_up = 0.7f;
            state->step_down = 0.7f;
            moby->mode_flags &= ~0x100;
            state->max_slope = DEG_TO_RAD(720.0f);
            state->flags |= 3;
            if (idx != -1) {
                path = map_path_table_aquatos_sewers_us[idx];
                d0 = func_U_003D7CC8(&path->pts[0], &st->position);
                if (func_U_003D7CC8(&path->pts[path->count - 1], &st->position) < d0) {
                    func_U_00420AF0(self, path, 0, 0);
                } else {
                    func_U_00420AF0(self, path, path->count - 1, path->count - 1);
                }
            }
            if (moby->cur_seq != 2) {
                func_U_0040C1B8(self, 2, 0, 10);
            }
        }
        if (idx == -1) {
            func_U_0041F200(self, &st->target_info.position);
            if (func_U_003D7C70(self->unk_10, &st->target_info.position) < ambush_enemy_strike_range_us) {
                func_U_0040C4F8(self, 9, -1);
            }
        } else {
            r4 = func_U_00420788(self, idx);
            if (func_U_003D7C70(self->unk_10, &st->target_info.position) < ambush_enemy_strike_range_us) {
                func_U_0040C4F8(self, 9, -1);
            } else if (r4 != 0 || self->state_time > 60) {
                func_U_0040C4F8(self, 7, -1);
            }
            if (func_U_003D7C70(self->unk_10, &st->target_info.position) < 6.0f) {
                func_U_0040C4F8(self, 7, -1);
                if (moby->cur_seq != 4) {
                    func_U_0040C1B8(self, 4, 0, 10);
                }
            }
        }
        if (func_U_0041CB00(&st->target_info.position, state->post_index ? state->unk_310 : state->shape_group) == 0) {
            func_U_0040C4F8(self, 6, -1);
        }
        func_U_0040D8E8(self, self->unk_10, 0x10000, 0, 1, 0, D_U_001DDD00, 5.0f, 1.0f);
        break;
    case 6:
        if (func_U_0041C7D8(self) != 0 && moby->cur_seq != 3) {
            func_U_0040C1B8(self, 3, 0, 10);
        }
        func_U_0041F200(self, &st->position);
        if (func_U_003D7C70(self->unk_10, &st->position) < state->stop_distance) {
            func_U_0040C4F8(self, 1, 0);
        }
        break;
    case 7:
        func_U_004206B0(self, func_U_003D8118(state->unk_220 - moby->position.x, state->unk_224 - moby->position.y));
        if (func_U_0041C7D8(self) != 0 && moby->cur_seq != 4) {
            func_U_0040C1B8(self, 4, 0, 10);
        }
        if (moby->anim_flags & 2) {
            func_U_0040C4F8(self, 8, -1);
            if (moby->cur_seq != 5) {
                func_U_0040C1B8(self, 5, 0, 3);
            }
        }
        break;
    case 8:
        func_U_004206B0(self, func_U_003D8118(state->unk_220 - moby->position.x, state->unk_224 - moby->position.y));
        if (func_U_0041C7D8(self) != 0) {
            state->counter = 0;
        }
        if (moby->anim_flags & 2) {
            func_U_0040C4F8(self, 4, -1);
        }
        if (func_U_00400E40(self) > ambush_enemy_shoot_anim_frame_us && state->counter < ambush_enemy_volley_shot_count_us) {
            vu0_v4 tgt;
            vu0_v4 muz;
            vu0_v4 dir;
            f32 d, sp;
            vu0_v4 *pv;
            d = func_U_003D7C70(self->unk_10, &st->target_info.position);
            tgt = *(vu0_v4 *)&st->target_info.position;
            pv = &tgt;
            if (state->counter != 0) {
                func_U_00412F60(pv, ambush_enemy_aim_jitter_per_unit_us * d);
            }
            sp = ambush_enemy_shot_speed_per_unit_us * d;
            func_U_00401FD8(self, 2, &muz);
            vec_sub_ab(&dir, &tgt, &muz);
            sp = sp * NTSC_FRAME_TIME;
            func_U_003D7D78(&dir, &dir, sp);
            dir.z = func_U_0040E9F8(&muz, pv, 0, sp, -(ambush_enemy_shot_gravity_us * 0.000277777785f));
            func_U_00393930(&muz, &dir, self, 5.0f, ambush_enemy_shot_gravity_us);
            state->counter++;
        }
        break;
    case 9:
        if (func_U_0041C7D8(self) != 0 && moby->cur_seq != 6) {
            func_U_0040C1B8(self, 6, 0, 10);
        }
        func_U_004206B0(self, func_U_003D8118(state->unk_220 - moby->position.x, state->unk_224 - moby->position.y));
        g = func_U_00400E40(self);
        if (g < (f32)ambush_enemy_strike_first_end_frame_us && (f32)ambush_enemy_strike_first_start_frame_us < g) {
            func_U_0040DA30(self, 0, 1.0f, 1, 5.0f, 1.5f, 0, 1, 0);
        }
        if (g < (f32)ambush_enemy_strike_second_end_frame_us && (f32)ambush_enemy_strike_second_start_frame_us < g) {
            func_U_0040DA30(self, 1, 1.0f, 1, 5.0f, 1.5f, 0, 1, 0);
        }
        if (moby->anim_flags & 2) {
            func_U_0040C4F8(self, 4, -1);
        }
        break;
    }
    func_U_00392C48(self);
}
/* localdecomp:end func_U_L28_003915C8 */
