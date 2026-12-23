#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003749E8 (src/levels/shared/L01_00374630.c). */
#include "common.h"

typedef struct { s32 w[0x2900 / 4]; } HeroWordBlock;
typedef struct OpenRiftMoby OpenRiftMoby;
extern HeroWordBlock hero_us;
extern void func_00388830(void *, void *, f32);
extern f32 vec_distance_squared(f32 *, f32 *);
#include "vu0.h"
#include "structs/weapon.h"

/* localdecomp:start func_L01_00373990 */
typedef struct {
    vu0_v4 velocity;
    vu0_v4 directionA;
    vu0_v4 directionB;
    u8 pad30[4];
    s32 timer;
    s32 f38;
    u8 pad3C[8];
    f32 crossScale;
    u8 pad48[4];
    f32 rotation;
    u8 pad50[4];
    u8 *target;
    u8 pad58[0xC];
    s32 sound;
    f32 scale;
    s32 entry;
    u8 pad70[0x10];
    f32 intensity;
    u8 pad84[8];
    void *effect;
    f32 f90;
    s32 f94;
    u8 pad98[8];
    vu0_v4 base[24];
    vu0_v4 vectors[24];
    f32 phase[24];
} UpdateState;

typedef struct {
    u8 pad0[0x18];
    u8 f18;
    u8 f19;
    u16 f1A;
} HitInfo;

typedef struct {
    u8 pad0[0x18];
    u8 *f18;
    u8 pad1c[4];
    u8 f20[0x40];
} Hit_EAA00;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    s32 fC;
    vu0_v4 f10;
} SoundRow;

extern u8 sound_slots_base_us[];
extern u8 item_weapon_rows_us[];
extern u8 item_xp_us[];
extern vu0_v4 hero_position_us[];
extern vu0_v4 D_L01_001E2A40_00373990[];
extern vu0_v4 camera_transform_us[];
extern vu0_v4 camera_matrix_us[];
extern Hit_EAA00 coll_result_us;
extern SoundRow light_slots_us[];
extern u8 zero_vector_us_l01;
extern u8 *particle_type_textures_us[];
extern u8 *ball_touched_mobys_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern u32 challenge_current_index_us;
__asm__(".extern D_L01_001D7BE0, 4");

extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern f32 func_00388770(void *);
extern void projectile_curve_update(void *, void *, s32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388978(f32);
extern void light_remove(s32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
extern void func_003886E8(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 func_003CF790(void *, s32, f32, void *, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 func_003894E8(void *, f32);
extern void draw_callback_add(void (*)(void *), void *);
extern void rift_flight_draw(void *);
extern void rift_open_draw_us(void *);
extern void rift_close_draw_us(void *);
extern void rift_flight_trail_us(void *, void *, void *);
extern f32 func_0037E250(f32, f32);
extern void func_0037E2F0(void *, f32, f32);
extern void func_00388758(void *, void *, void *);
extern s32 rift_slots_full(void);
extern void rift_slot_evict(void);
extern void rift_slot_add(void *);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_0039FB08(s32);
extern f32 rand_range_signed(f32, f32);
extern s32 func_0037E208(s32, s32);
extern s32 func_0037E1D8(s32);
extern f32 func_0037E2A8(void);
extern void func_00389158(void *, void *, void *, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void gravity_up(void *, void *);
extern u8 *func_0037E0B8(void *);
extern s32 func_003BF5E0(void *);
extern void lightning_bolt_spawn_us(void *, s32, void *, void *, s32);
extern u8 **moby_linked_moby_ref(void *);
extern f32 func_L01_00445208_00373990(void *, void *, void *, f32, f32, f32);
extern void func_00388BD0(void *, void *);
extern void func_003C26C8(void *);
extern f32 func_003887C8(void *, void *);
extern s32 challenge_kill_bolts(void);
extern void crate_deactivate(void *);
extern void rift_slot_remove(void *);
extern void projectile_curve_release(void *);
extern void func_003BD360(void *);

/* A Veldin projectile's update (shared by 34 levels): state 0 flies and collides, 1 sets up the 24
 * vector pairs, 2 spawns particles and hunts a target, 3 and 4 wind down. The particle chains are
 * per-instruction VU0 asm with TImode operands, as in L03_003AF848.c. */
void rift_update_us(u8 *self) {
    UpdateState *state = *(UpdateState **)(self + 0x68);
    u8 *target;
    u8 *entry;
    vu0_v4 f[12];
    f32 scale;
    s32 ia, ib, ic, id2, ie, if_, ig;
    s32 n, k, k1, k2, id, life, rint;
    u8 *p, *m, *q, *cls, *pd;
    f32 zf;

    if (hero_ground_carry_check()) {
        vec_copy_unless_flag((self + 0x10), (self + 0x10));
    }

    switch (self[0x20]) {
    case 0:
        *(vu0_q *)&f[0] = *(vu0_q *)(self + 0x10);
        scale = func_00388770(&state->velocity);
        projectile_curve_update(state->effect, state, 0);
        vec_add_ba((self + 0x10), &state->velocity, (self + 0x10));
        state->rotation = func_00389380(state->rotation, 0.58177644f);
        func_00388830(&state->directionA, &state->directionA,
                      func_00388978(state->rotation) * 0.05f);
        func_00388830(&state->directionB, &state->directionB,
                      func_00388978(state->rotation) * 0.05f);
        vec_add_ba(&state->velocity, &state->directionA, &state->velocity);
        vec_add_ba(&state->velocity, &state->directionB, &state->velocity);
        func_00388830(&state->velocity, &state->velocity, scale);
        func_00388830(&state->velocity, &state->velocity, scale * 0.920000017f);
        if (*(f32 *)(self + 0x10) < 2.0f || 1021.0f < *(f32 *)(self + 0x10) ||
            *(f32 *)(self + 0x14) < 2.0f || 1021.0f < *(f32 *)(self + 0x14) ||
            *(f32 *)(self + 0x18) < 2.0f || 1021.0f < *(f32 *)(self + 0x18)) {
            if (state->sound != -1) {
                light_remove(state->sound);
            }
            state->sound = -1;
            projectile_curve_release(state->effect);
            func_003BD360(self);
            return;
        }
        state->timer++;
        if (func_003CE740(&f[0], (self + 0x10), 0, self, 0)) {
            *(vu0_q *)(self + 0x10) = *(vu0_q *)coll_result_us.f20;
            *(vu0_q *)&f[1] = *(vu0_q *)(coll_result_us.f20 + 0x20);
            func_00388830(&f[1], &f[1], 0.5f);
            vec_add_ba((self + 0x10), (self + 0x10), &f[1]);
            state->timer = 0;
            moby_set_state(self, 1, -1);
            *(vu0_q *)&f[2] = *(vu0_q *)&state->velocity;
            func_003886E8(&f[2], &f[2], 3.0f);
            f[2].w = 5627.9248046875f;
            zf = 0.0f;
            damage_info_fill(&f[3], self, 0x10000, zf, &f[2]);
            ((HitInfo *)&f[3])->f18 = 0;
            ((HitInfo *)&f[3])->f19 = 1;
            ((HitInfo *)&f[3])->f1A = *(u16 *)(self + 0xAA);
            if (coll_result_us.f18 != 0) {
                if (coll_result_us.f18 != (u8 *)state->f38) {
                    func_003CF790(coll_result_us.f20, 0, 1.0f, self, &f[3]);
                }
            } else {
                func_003CF790(coll_result_us.f20, 0, 1.0f, self, &f[3]);
            }
        }
        if (state->sound == -1) {
            state->sound = light_add_floats((self + 0x10), 5.0f, 0.0f, 0.45f, 0.2f, 1.0f);
        } else {
            SoundRow *row = &light_slots_us[state->sound];
            row->f10 = *(vu0_v4 *)(self + 0x10);
            row->f10.w = 5.0f;
            row->f0 = 0.45f;
            row->f4 = 0.2f;
            row->f8 = 1.0f;
            row->fC = 0;
        }
        *(vu0_q *)&f[1] = *(vu0_q *)(self + 0x10);
        f[1].w = 0.5f;
        if (func_003894E8(&f[1], 96.0f) > 0) {
            draw_callback_add(rift_flight_draw, self);
            *(vu0_q *)&f[2] = *(vu0_q *)(self + 0x10);
            rift_flight_trail_us(self, &f[2], &f[0]);
        }
        if (state->timer >= 36) {
            state->timer = 0;
            moby_set_state(self, 1, -1);
        }
        return;
    case 1: {
        for (ia = 0; ia < 24; ia++) {
            state->phase[ia] = func_0037E250(0.0145444116f, 0.0436332338f);
            state->crossScale = state->scale * 0.1f;
            func_0037E2F0(&state->base[ia], 1.0f, 1.0f);
            vec_sub_ab(&f[1], D_L01_001E2A40_00373990, (self + 0x10));
            func_00388830(&f[1], &f[1], 1.0f);
            func_00388758(&state->vectors[ia], &state->base[ia], &f[1]);
            func_00388830(&state->vectors[ia], &state->vectors[ia], state->crossScale);
        }
        if (state->sound != -1) {
            light_remove(state->sound);
        }
        state->sound = -1;
        if (rift_slots_full() && state->target == 0) {
            rift_slot_evict();
        }
        rift_slot_add(self);
        moby_set_state(self, 2, -1);
        return;
    }
    case 2:
        state->timer++;
        if ((state->target == 0 && state->timer >= 601) ||
            (state->target != 0 && 2500.0f < vec_distance_squared((f32 *)(state->target + 0x10), (f32 *)(self + 0x10)))) {
            state->timer = 0;
            moby_set_state(self, 3, -1);
        }
        if ((state->target == 0 && 900.0f < vec_distance_squared((f32 *)(self + 0x10), (f32 *)(hero_position_us))) ||
            (state->target != 0 && 2500.0f < vec_distance_squared((f32 *)(state->target + 0x10), (f32 *)(hero_position_us)))) {
            state->timer = 0;
            moby_set_state(self, 3, -1);
        }
        state->intensity += 0.005f;
        if (state->intensity > 0.75f) {
            state->intensity = 0.75f;
        }
        if (!sound_slot_active_for_moby(self, state->entry)) {
            state->entry = func_0039FE80(0, 4, self);
        }
        *(vu0_q *)&f[1] = *(vu0_q *)(self + 0x10);
        f[1].w = 0.5f;
        if (func_003894E8(&f[1], 96.0f) > 0) {
            f32 s20, s23, s22;
            draw_callback_add(rift_open_draw_us, self);
            for (ib = 0; ib < 4; ib++) {
                s32 rint;
                s32 life;
                u8 *p;
                rint = (s32)rand_range_signed(2.0f, 5.0f);
                func_0037E2F0(&f[2], state->scale, state->scale * 2.200000047683716f);
                {
                    vu0_q x, y, c;
                    __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*(vu0_q *)(self + 0x10)));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&f[10]) : "j"(c));
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_q *)&f[2]));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_q *)(self + 0x10)));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&f[2]) : "j"(x));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_q *)&f[2]));
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_q *)&f[10]));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(c) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&f[3]) : "j"(c));
                }
                func_00388830(&f[3], &f[3],
                              func_0037E250(state->scale + state->scale, state->scale * 2.700000047683716f) *
                                  0.0166666675f);
                life = func_0037E208(20, 25);
                p = particle_spawn_sprite(&f[2], &f[3], life, 0x804040, rint, 0, 0x7F,
                                      state->scale * 0.800000011920929f * 210000.0f,
                                      func_0037E250(state->scale * 0.30000001192092896f, state->scale * 0.5f) * 210000.0f,
                                      0.0f, 6);
                if (p != 0) {
                    p[2] = *particle_type_textures_us[23];
                }
            }
            s20 = state->scale * 0.800000011920929f;
            s23 = state->scale * 0.4000000059604645f;
            s22 = state->scale * 0.6000000238418579f;
            gravity_up((self + 0x10), &f[4]);
            func_00388830(&f[4], &f[4], -5.0f);
            vec_add_ab(&f[5], (self + 0x10), &f[4]);
            if (func_003CE740((self + 0x10), &f[5], 0, self, 0)) {
                *(vu0_q *)&f[2] = *(vu0_q *)(coll_result_us.f20 + 0x20);
                *(vu0_q *)&f[3] = *(vu0_q *)coll_result_us.f20;
                func_00388830(&f[2], &f[2], 0.05f);
                vec_add_ba(&f[3], &f[3], &f[2]);
                func_00388830(&f[2], &f[2], 1.0f);
                vec_sub_ab(&f[6], camera_transform_us, (self + 0x10));
                func_00388758(&f[7], &f[6], &f[2]);
                func_00388830(&f[7], &f[7],
                              func_0037E250(state->scale + state->scale, state->scale * 3.0f));
                for (ic = 0; ic < 5; ic++) {
                s32 rint;
                s32 life;
                u8 *p;
                    rint = (s32)rand_range_signed(2.0f, 5.0f);
                    func_00389158(&f[8], &f[7], &f[2], func_0037E2A8());
                    {
                        vu0_q x, y, c;
                        __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*(vu0_q *)(self + 0x10)));
                        *(vu0_q *)&f[11] = c;
                        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_q *)&f[8]));
                        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_q *)&f[3]));
                        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                        *(vu0_q *)&f[8] = x;
                        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_q *)&f[8]));
                        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_q *)&f[11]));
                        __asm__("vsub.xyz %0, %1, %2" : "=j"(c) : "j"(x), "j"(y));
                        __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&f[9]) : "j"(c));
                    }
                    func_00388830(&f[9], &f[9], state->scale * 4.0f * 0.0166666675f);
                    life = func_0037E208(20, 25);
                    p = particle_spawn_sprite(&f[8], &f[9], life, 0x404040, rint, 0, 0x7F,
                                          s20 * 210000.0f,
                                          func_0037E250(s23, s22) * 210000.0f, 0.0f, 6);
                    if (p != 0) {
                        p[2] = *particle_type_textures_us[23];
                        if (ic == 3) {
                            p[3] = 0x44;
                        }
                    }
                    if (ic == 3) {
                        if (func_0037E1D8(2)) {
                            f32 s;
                            s32 col;
                            u8 *p2;
                            s = func_0037E250(0.05999999865889549f, 0.12999999523162842f);
                            col = func_0037E1D8(3) ? 0x263438 : 0x273538;
                            func_00388830(&f[9], &f[9], 0.108333342f);
                            n = func_0037E208(15, 20);
                            p2 = particle_spawn_sprite(&f[8], &f[9], n, col, -2, 0x7F, 0x7F,
                                                  s * 210000.0f, s * 210000.0f,
                                                  0.00433333358f, 0);
                            if (p2 != 0) {
                                p2[2] = (particle_type_textures_us[0x61])[func_0037E1D8(3) + 0xA];
                                p2[3] = 0x44;
                            }
                        }
                    }
                }
            }
            func_00388830(&f[2], camera_matrix_us, -0.05000000074505806f);
            vec_add_ba(&f[3], camera_matrix_us, (self + 0x10));
            vec_add_ab(&f[3], &f[3], &f[2]);
            func_00388830(&f[6], &camera_matrix_us[2],
                          func_0037E250(state->scale + state->scale, state->scale * 3.0f));
            for (id2 = 0; id2 < 5; id2++) {
                s32 rint;
                s32 life;
                u8 *p;
                rint = (s32)rand_range_signed(2.0f, 5.0f);
                func_00389158(&f[7], &f[6], &f[2], func_0037E2A8());
                vec_add_ab(&f[7], &f[7], &f[3]);
                vec_sub_ab(&f[8], self + 0x10, &f[7]);
                func_00388830(&f[8], &f[8], state->scale * 4.0f * 0.0166666675f);
                life = func_0037E208(20, 25);
                p = particle_spawn_sprite(&f[7], &f[8], life, 0x404040, rint, 0, 0x7F,
                                      s20 * 210000.0f,
                                      func_0037E250(s23, s22) * 210000.0f, 0.0f, 6);
                if (p != 0) {
                    p[2] = *particle_type_textures_us[23];
                    if (id2 == 3) {
                        p[3] = 0x44;
                    }
                }
            }
        }
        if ((weapon_table_l01_us + item_weapon_rows_us[0x5F])->level >= 4) {
            n = func_003CF790((self + 0x10), 1, state->scale + 4.5f, (void *)hero_us.w[0x25C0 / 4], 0);
            if (n > 0) {
                u8 **tbl = ball_touched_mobys_us;
                for (k1 = n; k1 != 0; k1--, tbl++) {
                    u8 *m;
                    u8 *cls;
                    s32 id, cc;
                    u8 *q;
                    m = *tbl;
                    if (m == 0) {
                        continue;
                    }
                    cls = *(u8 **)(m + 0x24);
                    if (cls == 0 || cls[0x46] != 5) {
                        if (!func_003BF5E0(m)) {
                            continue;
                        }
                        m = *tbl;
                    }
                    id = *(s16 *)(m + 0xAA);
                    if (id == 0x1F8) {
                        continue;
                    }
                    if (id == 0x1699) {
                        continue;
                    }
                    cc = 0x165C;
                    if (id == cc) {
                        continue;
                    }
                    cc = 0x1612;
                    if (id == cc) {
                        continue;
                    }
                    cc = 0x16FA;
                    if (id == cc) {
                        continue;
                    }
                    cc = 0x16CB;
                    if (id == cc) {
                        continue;
                    }
                    if (*(u16 *)(m + 0x34) & 2) {
                        continue;
                    }
                    q = func_0037E0B8(m);
                    if (q == 0 || q[0x34] == 0) {
                        continue;
                    }
                    zf = 0.0f;
                    if (!(zf < *(f32 *)q)) {
                        continue;
                    }
                    if (func_0037E1D8(0x12) == 0) {
                        *(vu0_q *)&f[2] = *(vu0_q *)(*tbl + 0x10);
                        lightning_bolt_spawn_us(*tbl, 0x800530, &f[2], self, 0);
                    }
                }
            }
        }
        target = state->target;
        if (target == 0) {
            s32 count;
                        count = func_003CF790((self + 0x10), 1, state->scale + 9.0f, (void *)hero_us.w[0x25C0 / 4], 0);
            for (k2 = 0; k2 < count; k2++) {
                u8 *m;
                u8 *cls;
                s32 id, cc;
                u8 *q;
                m = ball_touched_mobys_us[k2];
                if (m == 0) {
                    continue;
                }
                cls = *(u8 **)(m + 0x24);
                if (cls == 0 || cls[0x46] != 5) {
                    if (!func_003BF5E0(m)) {
                        continue;
                    }
                    m = ball_touched_mobys_us[k2];
                    cc = 0x1F8;
                } else {
                    cc = 0x1F8;
                }
                id = *(s16 *)(m + 0xAA);
                if (id == cc) {
                    continue;
                }
                if (id == 0x1699 || id == 0x165C || id == 0x1612 || id == 0x16FA ||
                    id == 0x16CB) {
                    continue;
                }
                if (*(u16 *)(m + 0x34) & 2) {
                    continue;
                }
                q = func_0037E0B8(m);
                if (*(s16 *)(ball_touched_mobys_us[k2] + 0xAA) == 0x1BF5 && q != 0) {
                    f32 d = *(f32 *)q;
                    if (0.0f < d &&
                        d <= ((weapon_table_l01_us + item_weapon_rows_us[0x5F])->damage * state->scale) * 2.0f) {
                        q[0x2E] = 1;
                        return;
                    }
                }
                if (func_003BF5E0(ball_touched_mobys_us[k2])) {
                    state->target = ball_touched_mobys_us[k2];
                    *(vu0_q *)&f[2] = *(vu0_q *)&state->velocity;
                    func_003886E8(&f[2], &f[2], 3.0f);
                    f[2].w = 5627.9248046875f;
                    damage_info_fill(&f[3], self, 0x10000, 1.0f, &f[2]);
                    ((HitInfo *)&f[3])->f19 = 1;
                    ((HitInfo *)&f[3])->f1A = *(u16 *)(self + 0xAA);
                    ((HitInfo *)&f[3])->f18 = 0;
                    func_003CF790(ball_touched_mobys_us[k2] + 0x10, 0, 1.0f, self, &f[3]);
                    return;
                }
                if (q == 0 || q[0x34] == 0) {
                    continue;
                }
                if (!(0.0f < *(f32 *)q) || q[0x2E] != 0) {
                    continue;
                }
                if (!(*(f32 *)q <= ((weapon_table_l01_us + item_weapon_rows_us[0x5F])->damage * state->scale) * 2.0f)) {
                    continue;
                }
                {
                    u8 **list0 = moby_linked_moby_ref(ball_touched_mobys_us[k2]);
                    if (list0 != 0) {
                        u8 **list = list0;
                        for (ie = 0; ie < 4; ie++, list++) {
                            if (*list != 0) {
                                u8 *r = func_0037E0B8(*list);
                                if (r != 0) {
                                    r[0x2E] = 1;
                                }
                            }
                        }
                    }
                }
                rift_target_take((OpenRiftMoby *)self, (OpenRiftMoby *)ball_touched_mobys_us[k2]);
                if (state->target != ball_touched_mobys_us[k2]) {
                    return;
                }
                *(vu0_q *)&f[2] = *(vu0_q *)&state->velocity;
                func_003886E8(&f[2], &f[2], 3.0f);
                f[2].w = 5627.9248046875f;
                damage_info_fill(&f[3], self, 0x10000, 0.0f, &f[2]);
                ((HitInfo *)&f[3])->f19 = 1;
                ((HitInfo *)&f[3])->f1A = *(u16 *)(self + 0xAA);
                ((HitInfo *)&f[3])->f18 = 0;
                func_003CF790(ball_touched_mobys_us[k2] + 0x10, 0, 1.0f, self, &f[3]);
                return;
            }
            return;
        }
        {
        u8 *qt = func_0037E0B8(target);
        if (qt == 0) {
            state->target = 0;
            return;
        }
        if (qt[0x2E] != 0) {
            state->target = 0;
            return;
        }
        }
        *(u16 *)(state->target + 0x34) |= 2;
        func_L01_00445208_00373990(state->target + 0x10, (self + 0x10), state->pad58,
                          state->f90 * state->scale * 1.5f * 0.000277777785f,
                          state->f90 * state->scale * 1.5f * 0.000277777785f,
                          state->f90 * state->scale * 1.5f * 0.0166666675f);
        {
        u8 **tbl0 = moby_linked_moby_ref(state->target);
        if (tbl0 != 0) {
            u8 **tbl = tbl0;
            for (if_ = 0; if_ < 4; if_++, tbl++) {
                if (*tbl != 0) {
                    func_L01_00445208_00373990(*tbl + 0x10, (self + 0x10), state->pad98,
                                      state->f90 * state->scale * 1.5f * 0.000277777785f,
                                      state->f90 * state->scale * 1.5f * 0.000277777785f,
                                      state->f90 * state->scale * 1.5f * 0.0166666675f);
                    *(f32 *)(*tbl + 0xF8) = func_00389380(*(f32 *)(*tbl + 0xF8), 0.30000001192092896f);
                    *(f32 *)(*tbl + 0xF0) = func_00389380(*(f32 *)(*tbl + 0xF0), 0.10000000149011612f);
                    *(f32 *)(*tbl + 0xF4) = func_00389380(*(f32 *)(*tbl + 0xF4), -0.20000000298023224f);
                    *(f32 *)(*tbl + 0x2C) = *(f32 *)(*tbl + 0x2C) * 0.959999979f;
                    func_00388BD0(*tbl + 0xC0, *tbl + 0xF0);
                }
            }
        }
        }
        if (state->f94 < 30) {
            *(f32 *)(state->target + 0x2C) = *(f32 *)(state->target + 0x2C) * 0.9900000095367432f;
            state->f94++;
        }
        *(f32 *)(state->target + 0xF8) = func_00389380(*(f32 *)(state->target + 0xF8), 0.30000001192092896f);
        *(f32 *)(state->target + 0xF0) = func_00389380(*(f32 *)(state->target + 0xF0), 0.10000000149011612f);
        *(f32 *)(state->target + 0xF4) = func_00389380(*(f32 *)(state->target + 0xF4), -0.20000000298023224f);
        func_00388BD0(state->target + 0xC0, state->target + 0xF0);
        func_003C26C8(state->target);
        if (!(func_003887C8(state->target + 0x10, (self + 0x10)) < 0.10000000149011612f)) {
            return;
        }
        *(u16 *)(state->target + 0x34) &= 0xFFFD;
        q = func_0037E0B8(state->target);
        if (q != 0) {
            if (challenge_current_index_us < 0x29) {
                if (challenge_current_index_us != 9) {
                    n = challenge_kill_bolts();
                    pd = item_xp_us;
                    *(s32 *)(pd + 0x17C) += n;
                }
            } else {
                if (challenge_current_index_us != 9) {
                    u8 *pd2;
                    pd2 = item_xp_us;
                    *(s32 *)(pd2 + 0x17C) += *(u16 *)(state->target + 0xB6);
                }
            }
            func_0039FE80(2, 0, self);
            q[0x2E] = 1;
        }
        if (func_003BF5E0(state->target)) {
            p = state->target;
            qzero(p + 0xF0);
            p[0xA8] = 0xFF;
            *(f32 *)(p + 0x2C) = *(f32 *)(*(u8 **)(p + 0x24) + 0x24);
            *(s32 *)(*(u8 **)(p + 0x68) + 0x12C) = 0;
            crate_deactivate(p);
        }
        state->target = 0;
        for (ig = 0; ig < 3; ig++) {
            u8 *p;
            p = particle_spawn_sprite((self + 0x10), &zero_vector_us_l01, 20, 0x204080, 5, 0, 0x7F,
                                  state->scale * 3.5f * 210000.0f,
                                  state->scale * 0.20000000298023224f * 210000.0f, 0.0f, 6);
            if (p != 0) {
                p[2] = *particle_type_textures_us[0x59];
            }
        }
        return;
    case 3: {
        u8 *tg3 = state->target;
        if (tg3 != 0) {
            if (2500.0f < vec_distance_squared((f32 *)(tg3 + 0x10), (f32 *)((self + 0x10)))) {
                *(u16 *)(state->target + 0x34) &= 0xFFFD;
                {
                u8 *t3 = func_0037E0B8(state->target);
                if (t3 != 0) {
                    t3[0x2E] = 1;
                }
                }
            } else {
                self[0x20] = 2;
                state->timer = 0;
            }
        }
        if (++state->timer < 21) {
            draw_callback_add(rift_close_draw_us, self);
            return;
        }
        }
        break;
    case 4: {
        /* z is set only when a target is held; the sound call below is reached only when none is
         * (that branch resets the timer, so the < 21 test returns), so z is read unset there. Retail
         * schedules the call's second argument as a register that dies, which a literal 0 does not
         * give. Precedent for passing an unset local to a call: rac2's matched func_003116E8
         * (rac2 src/game/0030F7B0.c) passes the unset `member` on its group == 255 path. */
        s32 z;
        if (state->target != 0) {
            self[0x20] = 2;
            state->timer = z = 0;
        }
        if (++state->timer < 21) {
            goto callback;
        }
        func_0039FE80(1, z, self);
        }
        break;
    default:
        return;
    }

    if (state->entry != -1) {
        entry = sound_slots_base_us + state->entry * 0x80;
        if (*(u8 **)(entry + 0xDC) == self && entry[0xD0] != 0) {
            func_0039FB08(state->entry);
        }
    }
    state->entry = -1;
    rift_slot_remove(self);
destroy:
    projectile_curve_release(state->effect);
    func_003BD360(self);
    return;

callback:
    draw_callback_add(rift_close_draw_us, self);
}
/* localdecomp:end func_L01_00373990 */
