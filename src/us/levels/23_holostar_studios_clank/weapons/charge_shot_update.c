#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `charge_shot_update`, rescaled for 60 Hz: rates x5/6 (1/25.33 -> 1/30, 0.015
 * -> 0.0125, 1.0 -> 0.833333, 0.12 -> 0.1, 0.3 -> 0.25, 0.02 -> 1/60), second-order rates x25/36
 * (0.0008 -> 0.000555556, 0.0024 -> 0.00166667), frame counts x6/5 (17 -> 20, 42 -> 50, 43 -> 51,
 * 4 -> 5, 8..17 -> 10..20) and no (n * 5 + 2) / 6 lifetime; the glow fade keeps 40% a frame
 * instead of 28%.
 */
#include "vu0.h"
#include "structs/hero.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L23_00309748 */
/* vec_add_ab/vec_add_ba that also return the sum in its VU0 register, as in the PAL file (see its note). */
static __inline__ vu0_q vec_add_ab_q(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
    return qr;
}
static __inline__ vu0_q vec_add_ba_q(void *d, void *a, struct VecAddBaQVars *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(b->unk_00));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
    return qr;
}
extern s32 charge_shot_hero_moby_slot;
extern s32 charge_shot_other_moby_slot;
extern void moby_remove_us(s32);
typedef struct {
    vu0_v4 vel;
    s32 unk_10;
    s32 unk_14;
    u8 pad18[0x2C - 0x18];
    s16 unk_2C;
    s16 unk_2E;
    u8 pad30[0x40 - 0x30];
    s16 unk_40;
} ChargeShotVars;
extern struct Hero hero_us;
extern s32 charge_shot_sound_slot;
extern f32 charge_shot_damage;
extern u8 D_L23_001D6160;
extern ChargeShotUpdateChargeShotScreenTint charge_shot_screen_tint __attribute__((section(".sdata")));
extern s32 frame_counter_holostar;
extern ChargeShotLight light_slots_holostar[];
extern u8 ball_touched_mobys_holostar[];
extern u8 *particle_type_textures_holostar[];
extern struct { u8 pad[0x140]; f32 x140; f32 x144; } camera_state_holostar_us;
__asm__(".extern D_L23_001DC630, 4");
__asm__(".extern D_L23_001DC62C, 4");
__asm__(".extern D_L23_001DC634, 4");
__asm__(".extern D_L23_001DC638, 4");
__asm__(".extern D_L23_001D6160, 16");
__asm__(".extern D_L23_001D6170, 16");
__asm__(".extern D_L23_001DECC0, 16");
extern f32 rand_range_us(f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void particle_spawn_moby_link_holostar(s32, void *, void *);
extern f32 fe_func_0038D160(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern u8 *particle_spawn_sprite_us(vu0_q *, f32 *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 light_add(void *, s32, f32, f32);
extern void light_remove(s32);
extern void sound_stop_us(s32);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern void blast_damage_apply(void *, void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 explosion_spawn_us(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void particle_spawn_on_joint_holostar(void *, int, int, int, float);
extern void rand_direction_us(void *, f32, f32);
extern void fe_func_0038CE20(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern s32 fe_func_00382468(s32);
extern u8 *particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern void particle_spawn_growing_holostar(void *, s32, s32, s32, s32, f32, f32);


/* Update of the class 0x5F3 shot. In state 0 it charges while its owner keeps requesting it,
   drawing particles inwards and growing its light, and is launched along the hero's yaw once the
   requests stop. */
void charge_shot_update(struct Moby *self) {
    struct ChargeShotVars *v = self->pvar;
    s32 *slot = ((u8 *)self->parent == (u8 *)hero_us.body_moby) ? &charge_shot_hero_moby_slot : &charge_shot_other_moby_slot;
    vu0_v4 v90;
    union {
        f32 lane[4];
        vu0_q bits;
        vu0_q q;
    } vA0 __attribute__((aligned(16)));
    f32 vB0[4] __attribute__((aligned(16)));
    f32 sc, ang;
    s32 i, j, k;

    switch (self->state) {
    case 0:
        if (v->charge_requested != 0) {
            if (hero_us.body_kind != 2 && v->variant != 0) {
                goto off;
            }
            if (v->charge_frames == 0 && slot == &charge_shot_other_moby_slot) {
                charge_shot_screen_tint.on = 1;
                charge_shot_screen_tint.color = 0xFFFF00;
            }
            {
            s32 n = v->charge_frames + 1;
            sc = n * 0.033333335f;
            v->charge_frames = n;
            }
            if (1.0f < sc) {
                sc = 1.0f;
            }
            sc = sc * (sc * (v->variant ? 15.0f : 10.0f));
            for (i = 0; i < (s32)sc; i++) {
                s32 lo, g, r;
                vA0.bits = 0;
                vA0.lane[0] = rand_range_us(-1.0f, 1.0f);
                vA0.lane[1] = rand_range_us(-1.0f, 1.0f);
                vA0.lane[2] = rand_range_us(-1.0f, 1.0f);
                *(vu0_q *)&v90 = vA0.bits;
                if (v->variant) {
                    lo = 0x4F;
                    g = 0xAF;
                    r = 0xFF;
                } else {
                    lo = 0x6F;
                    g = 0x1F;
                    r = 0xF;
                }
                g = fe_func_00382498(lo, g);
                r = fe_func_00382498(lo, r);
                if (r >= 0x100) {
                    r = 0xFF;
                }
                if (g >= 0x100) {
                    g = 0xFF;
                }
                vec_set_length_us(&v90, &v90, rand_range_us(15.0f, 30.0f));
                vA0.q = vec_add_ab_q(&v90, &v90, &self->position);
                { u32 c = 0x7F000000 | (g << 8); particle_spawn_moby_link_holostar((r << 16) | c | lo, &v90, self); }
            }
            v90 = self->position;
            for (j = 3; j >= 0; j--) {
                s32 g;
                struct Particle *e;
                ang = fe_func_0038D160(hero_us.pos.x - camera_state_holostar_us.x140, hero_us.pos.y - camera_state_holostar_us.x144);
                rand_range_signed_us(1.0f, 2.0f);
                vA0.lane[0] = v90.x + rand_range_us(-0.45f, 0.45f);
                vA0.lane[1] = v90.y + rand_range_us(-0.45f, 0.45f);
                vA0.lane[2] = v90.z + rand_range_us(-0.45f, 0.45f);
                ang = angle_add_us(ang, rand_range_signed_us(0.0f, -DEG_TO_RAD(360.0f)));
                vB0[0] = fast_cos_us(ang) * 0.012500001f;
                vB0[1] = fast_sin_us(ang) * 0.012500001f;
                vB0[2] = 0.0f;
                g = fe_func_00382498(10, 30);
                e = particle_spawn_sprite_us(&vA0.bits, vB0, g, 0x804020, fe_func_00382498(-2, -4), 0x7F, 0, 168000.0f, 105000.0f, 0.00055555557f, 0);
                if (e) {
                    ((u8 *)e)[2] = *particle_type_textures_holostar[23];
                }
            }
            if (v->charge_frames < 50) {
                s32 n, r;
                n = charge_shot_screen_tint.color;
                r = (u32)n >> 24;
                if (charge_shot_screen_tint.unk_08 == 0 && r == 0xFF) {
                    r = 0x25;
                }
                if (r++ >= 0x24) {
                    r = 0x25;
                }
                charge_shot_screen_tint.unk_08 = 0x1F00000042L;
                charge_shot_screen_tint.color = (n & 0xFFFF00) | (r << 24);
            } else {
                charge_shot_screen_tint.color = charge_shot_screen_tint.color | 0xFF000000;
            }
            if (v->light != -1) {
                s32 n, r, g;
                f32 f20, f21, f22;
                ChargeShotLight *e;
                light_slots_holostar[v->light].pos.x = self->position.x;
                light_slots_holostar[v->light].pos.y = self->position.y;
                light_slots_holostar[v->light].pos.z = self->position.z;
                n = v->charge_frames;
                if (!(n < 51)) {
                    n = 50;
                }
                if (!(-1 < n)) {
                    n = 0;
                }
                light_slots_holostar[v->light].pos.w = n * 7.0f / 50.0f;
                f21 = v->charge_frames / 30.0f;
                if (1.0f < f21) {
                    f21 = 1.0f;
                }
                {
                vu0_v4 *pp = &light_slots_holostar[v->light].pos;
                r = fe_func_00382498(15, 47) & 0xFF;
                g = fe_func_00382498(47, 63) & 0xFF;
                particle_spawn_growing_holostar(pp, r, g, fe_func_00382498(63, 127) & 0xFF, 20, f21 * 4.0f * 210000.0f, 0.0f);
                }
                light_slots_holostar[v->light].unk_00 = rand_range_us(light_slots_holostar[v->light].unk_00 * 0.8f,
                                                         light_slots_holostar[v->light].pos.w * 2 / 7.0f);
                f22 = light_slots_holostar[v->light].unk_04 * 0.8f;
                f20 = light_slots_holostar[v->light].unk_00;
                light_slots_holostar[v->light].unk_04 = rand_range_us(f20 < f22 ? f20 : f22, f20);
            } else if ((frame_counter_holostar & 3) == 0) {
                v->light = light_add(&self->position, 0, 0.0f, 0.0f);
            }
            goto clear;
        }
    off:
        D_L23_001D6160 = 0;
        charge_shot_screen_tint.on = 0;
        v->charge_frames = 0;
        v->unk_00.x = fast_cos_us(hero_us.rot.z) * 0.8333334f;
        /* SN weights the store through self at the deeper loop level and keeps
           it in the original saved register. RAC2's trigger handler uses the same
           one-pass group to weight missing above fail in
           src/levels/00_aranos_tutorial/L00_003D54A8-f7-g8.c. */
        do {
            v->unk_00.y = fast_sin_us(hero_us.rot.z) * 0.8333334f;
            v->unk_00.z = 0;
            self->state = 1;
            v->flight_frames = 0;
        } while (0);
        goto clear;
    case 1:
    {
        f32 f21, f22, sz;
        s32 n;
        struct Particle *e;
        f21 = v->flight_frames * 0.8333334f * 0.5f + 1.3f;
        v->flight_frames = v->flight_frames + 1;
        f22 = f21 + 3.5f;
        f21 = f21 * 0.5f;
        if (v->light != -1) {
            light_slots_holostar[v->light].pos.w *= 0.4f;
            if (light_slots_holostar[v->light].pos.w < 0.0001f) {
                light_remove(v->light);
                v->light = -1;
            }
        }
        if (v->flight_frames < 51 && hero_us.body_kind == 2) {
            vA0.q = vec_add_ba_q((&self->position), ((vu0_v4 *)&self->position), &((ChargeShotVars *)v)->vel);
            if (((self->position.x < 2.0f) == 0) && ((1021.0f < self->position.x) == 0) && ((self->position.y < 2.0f) == 0) && ((1021.0f < self->position.y) == 0) &&
                ((self->position.z < 2.0f) == 0) && ((1021.0f < self->position.z) == 0)) {
                goto ok;
            }
        }
        if ((u8 *)self->parent == (u8 *)hero_us.body_moby && charge_shot_sound_slot != -1) {
            sound_stop_us(charge_shot_sound_slot);
            charge_shot_sound_slot = -1;
        }
        moby_remove_us(*slot);
        *slot = 0;
        goto end;
    ok:
                if (v->variant) {
                    s32 hit, cr, cg, cb;
                    hit = ball_damage_us(((vu0_v4 *)&self->position), 0x10, hero_us.body_moby, 0, f21);
                    vA0.bits = *(vu0_q *)&self->position;
                    blast_damage_apply(self, &vA0, ball_touched_mobys_holostar, hit, 0, 0x10B0000, 2, 1, -1, charge_shot_damage, 1.0f, 1.0f);
                    if (hit != 0 && (frame_counter_holostar & 1)) {
                        explosion_spawn_us(&self->position, 0, 2, 2, 2, 5, 5, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                                          0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    }
                    n = 50 - v->flight_frames;
                    if (!(n < 6)) {
                        n = 5;
                    }
                    sz = f22 * 0.3f * 210000.0f;
                    cr = fe_func_00382498(63, 127);
                    cg = fe_func_00382498(47, 63);
                    cb = fe_func_00382498(15, 47);
                    particle_spawn_on_joint_holostar(self, 0x4F000000 | (cr << 16) | (cg << 8) | cb, n, -1, sz);
                    rand_direction_us(&v90, f22 * NTSC_FRAME_TIME, f22 * 2 * NTSC_FRAME_TIME);
                    for (k = 0; k < 8; k++) {
                        s32 c;
                        fe_func_0038CE20(&vA0, v, -0.10000001f);
                        vec_jitter_us(&vA0, 0.25f);
                        vA0.lane[2] += 0.10000001f;
                        c = fe_func_00382468(2) ? 0x7FFF7F40 : 0x7FFFDF80;
                        e = particle_spawn_fire_puff_us(((vu0_v4 *)&self->position), &vA0, c, 0xFF0000, fe_func_00382498(10, 20), 0, -1, -1, 0, 315000.0f);
                        if (e) {
                            ((ChargeShotUpdateData *)e)->unk_2C = 0.0016666667f;
                            ((u8 *)e)[2] = *particle_type_textures_holostar[53];
                        }
                    }
                    goto clear;
                }
                {
                s32 hit;
                hit = ball_damage_us(((vu0_v4 *)&self->position), 0x10, (void *)self->parent, 0, f21);
                vA0.bits = *(vu0_q *)&self->position;
                blast_damage_apply(self, &vA0, ball_touched_mobys_holostar, hit, 0, 0x10B0007, 2, 1, -1, charge_shot_damage, 1.0f, 1.0f);
                if (hit != 0 && (frame_counter_holostar & 1)) {
                    explosion_spawn_us(&self->position, 0, 2, 2, 2, 5, 5, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                                      0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                }
                rand_direction_us(&v90, f22 * NTSC_FRAME_TIME, f22 * 2 * NTSC_FRAME_TIME);
                }
                goto clear;
    }
    default:
        goto clear;
    }
clear:
    v->charge_requested = 0;
end:;
}
/* localdecomp:end func_L23_00309748 */
