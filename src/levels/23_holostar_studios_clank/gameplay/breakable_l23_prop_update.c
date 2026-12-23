#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "names/variants/levels/23_holostar_studios_clank/gameplay/breakable_l23_prop_update.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { s32 w0; f32 f4; } BreakableSpawnVars;
typedef struct {
    u8 pad0[0x10]; u128_t pos; u8 b20; u8 pad21[0xB]; f32 f2C; u8 b30; u8 pad31; u16 h32; u16 h34;
    u8 pad36[0x68 - 0x36]; BreakableSpawnVars *vars;
} SpawnedPropMoby;
typedef struct { u8 pad0[0x20]; u8 a20[0x10]; u128_t pos; } PropCuboid;
typedef struct { u8 pad0[0x4C]; u32 w4C; } PropClassData;
typedef struct {
    s32 id;
    f32 x4;
    s32 x8;
    f32 xC;
    u8 pad10[0x10];
    u8 x20[0x10];
} BreakablePropVars;
typedef struct {
    u8 pad0[0x10];
    u128_t pos;
    u8 pad20[0xC];
    f32 scale;
    u8 pad30[4];
    u16 x34;
    u8 pad36[0x32];
    BreakablePropVars *vars;
    u8 pad6C[0x54];
    V4 m[3];
} BreakablePropMoby;
typedef struct {
    u8 pad0[0x38];
    long x38;
    u8 pad40[0x24];
    void (*update)(void);
} PropDebrisMoby;

/* localdecomp:start func_L23_003B94C8 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero;
extern u16 **scenery_groups_holostar;
__asm__(".extern D_L23_001D6764, 16");
extern PropCuboid *scenery_matrices_holostar;
__asm__(".extern D_L23_001E001C, 16");
extern u8 *scenery_instances_holostar_3B9940;
__asm__(".extern D_L23_001E0014_3B9940, 4");
extern u8 *scenery_instances_holostar;
__asm__(".extern D_L23_001E0014, 16");
extern s16 scenery_class_ids_holostar[];
extern s32 frame_counter;
extern s32 breakable_prop_debris_colour;
__asm__(".extern D_L23_001DE530, 4");
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void breakable_prop_draw_glow();
extern void moby_class_bangles(void *, u16 *, s32 *);
extern f32 fast_atan2(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern PropDebrisMoby *func_L01_003F79D8(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void drop_piece_update(void);
extern void moby_set_colour_packed(void *, s32);
extern void moby_remove(void *);

/* Updates a breakable prop tied to the group in its pvars. In state 1 it waits for damage above
   9 or for its class 0x1D51 marker to differ in height, blinking the marker and queuing a
   billboard meanwhile; in state 2 it throws out debris pieces, sets bit 2 of the marker's flags
   and removes itself. */
void breakable_l23_prop_update(BreakablePropMoby *self)
{
    BreakablePropVars *vars = self->vars;
    u8 *damage;
    f32 angle;
    V4 velocity;
    u16 id;
    s32 pieces_left;
    PropDebrisMoby *debris;

    if (*(u8 *)((u8 *)self + 0x20) == 1) {
        u16 *member;
        PropCuboid *cuboid;
        u8 *entry;

        damage = (u8 *)damage_queue_get(self, -1, 0);
        if (damage != 0 && *(f32 *)(damage + 0x2C) > 9.0f) {
            moby_set_state(self, 2, -1);
        }
        member = scenery_groups_holostar[vars->id];
        while (member != 0 && ((s16)member[-1] >= 0 || member == scenery_groups_holostar[vars->id])) {
            cuboid = scenery_matrices_holostar + (*member & 0x7FFF);
            if (cuboid == 0)
                break;
            entry = scenery_instances_holostar_3B9940 + ((*member & 0x7FFF) << 5);
            if (scenery_class_ids_holostar[entry[0x1D]] == 0x1D51) {
                if (fabs_asm(((V4 *)&cuboid->pos)->z - ((V4 *)&self->pos)->z) > 0.01f) {
                    moby_set_state(self, 2, -1);
                }
                if (((frame_counter >> 3) & 3) == 0) {
                    draw_callback2_add(breakable_prop_draw_glow, self);
                    entry[0x1E] |= 2;
                } else {
                    entry[0x1E] &= ~2;
                }
            }
            member++;
        }
    }
    if (*(u8 *)((u8 *)self + 0x20) == 2) {
        u16 *member;
        u8 *entry;

        moby_class_bangles(self, &id, &pieces_left);
        while (pieces_left > 0) {
            pieces_left--;
            angle = fast_atan2(((V4 *)&self->pos)->x - hero.pos.x, ((V4 *)&self->pos)->y - hero.pos.y);
            angle_add(angle, rand_range(-0.5235988f, 0.5235988f));
            velocity.x = fast_cos(angle) * rand_range(0.3f, 0.50000006f);
            velocity.y = fast_sin(angle) * rand_range(0.3f, 0.50000006f);
            velocity.z = 0.0f;
            velocity.w = 1.0f;
            debris = func_L01_003F79D8(self, 2, *(s16 *)((u8 *)self + 0xAA), pieces_left, &self->pos, (u8 *)self + 0xF0, &velocity, 0xFF, 30.0f, 15.0f, 0xB4, 0, 0x80);
            debris->update = drop_piece_update;
            moby_set_colour_packed(debris, breakable_prop_debris_colour);
            debris->x38 = *(long *)((u8 *)hero.body_moby + 0x38);
        }
        member = scenery_groups_holostar[vars->id];
        while (member != 0 && ((s16)member[-1] >= 0 || member == scenery_groups_holostar[vars->id])) {
            entry = scenery_instances_holostar + ((*member & 0x7FFF) << 5);
            if (entry == 0)
                break;
            if (scenery_class_ids_holostar[entry[0x1D]] == 0x1D51) {
                entry[0x1E] |= 4;
                break;
            }
            member++;
        }
        moby_remove(self);
    }
}
/* localdecomp:end func_L23_003B94C8 */

/* localdecomp:start func_L23_003B98A8 */
/* Returns 1 if group `index` has a member whose class is 0x1D51, otherwise 0. */
s32 group_has_class_1d51(s32 index) {
    u16 *member = scenery_groups_holostar[index];
    u8 *entry;

    while (member != 0 && ((s16)member[-1] >= 0 || member == scenery_groups_holostar[index])) {
        entry = scenery_instances_holostar + ((*member & 0x7FFF) << 5);
        if (entry == 0)
            break;
        if (scenery_class_ids_holostar[entry[0x1D]] == 0x1D51)
            return 1;
        member++;
    }
    return 0;
}
/* localdecomp:end func_L23_003B98A8 */

/* localdecomp:start func_L23_003B9940 */
extern u8 *moby_spawn(s32, s32);
extern u32 moby_get_colour_packed(s32);
extern void moby_set_colour_packed(void *, s32);
extern f32 vec_length(void *);
extern s32 hero_moby[];
extern u16 **scenery_groups_holostar;
__asm__(".extern D_L23_001D6764, 16");
extern PropCuboid *scenery_matrices_holostar;
__asm__(".extern D_L23_001E001C, 16");
extern u8 *scenery_instances_holostar_3B9940;
__asm__(".extern D_L23_001E0014_3B9940, 4");
extern s16 scenery_class_ids_holostar[];
extern PropClassData *scenery_class_data_holostar[];

/* Spawns a moby of class 0x1C23 for group `group`, placed and scaled from the cuboid of the
   group's class 0x1D51 member, and writes color 0x80404080 into that class's data. */
void breakable_prop_spawn(s32 group)
{
    SpawnedPropMoby *moby;
    BreakableSpawnVars *vars;
    u16 *member;
    PropCuboid *cuboid;
    u8 *entry;

    moby = (SpawnedPropMoby *)moby_spawn(0x1C23, 0x80);
    if (moby == 0) {
        return;
    }
    vars = moby->vars;
    vars->w0 = group;
    moby->b20 = 1;
    moby->b30 = 0xFF;
    moby->h32 = 0xFF;
    moby_set_colour_packed(moby, moby_get_colour_packed(hero_moby[0]));
    moby->h34 |= 0x41;
    member = scenery_groups_holostar[vars->w0];
    while (member != 0 && ((s16)member[-1] >= 0 || member == scenery_groups_holostar[vars->w0])) {
        cuboid = scenery_matrices_holostar + (*member & 0x7FFF);
        if (cuboid == 0) {
            break;
        }
        entry = scenery_instances_holostar_3B9940 + ((*member & 0x7FFF) << 5);
        member++;
        if (scenery_class_ids_holostar[entry[0x1D]] == 0x1D51) {
            moby->pos = cuboid->pos;
            vars->f4 = vec_length(cuboid->a20);
            moby->f2C *= vars->f4;
            scenery_class_data_holostar[entry[0x1D]]->w4C = 0x80404080;
            return;
        }
    }
}
/* localdecomp:end func_L23_003B9940 */

/* localdecomp:start func_L23_003B9AC0 */
#include "vu0.h"
extern void vec_scale(void *, void *, f32);
extern void fx_billboard(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);
__asm__(".extern D_L23_001DE540, 8");
__asm__(".extern D_L23_001DE550, 4");
__asm__(".extern D_L23_001DE554, 4");
__asm__(".extern D_L23_001DE558, 4");
__asm__(".extern D_L23_001DEC40_3B9AC0, 4");
extern f32 breakable_prop_glow_offset[2];
extern s32 breakable_prop_glow_texture;
extern u32 breakable_prop_glow_colour;
extern f32 breakable_prop_glow_size;
extern s32 frame_counter_3B9AC0;

/* Draws a billboard at the moby's position plus a fixed offset scaled by the second pvar word,
   with a size that pulses on an 8-frame cycle. */
void breakable_prop_draw_glow(void *moby) {
    V4 pos;
    f32 *vars;
    f32 pulse;

    vars = *(f32 **)((u8 *)moby + 0x68);
    if (vars != 0) {
        pulse = 1.0f - (f32)(frame_counter_3B9AC0 % 8 - 4) * 0.25f;
        vec_scale(&pos, breakable_prop_glow_offset, vars[1]);
        vec_add_ba(&pos, &pos, (u8 *)moby + 0x10);
        fx_billboard(&pos, breakable_prop_glow_texture, breakable_prop_glow_colour, 1, breakable_prop_glow_size * pulse, 0.3f, 0.0f);
    }
}
/* localdecomp:end func_L23_003B9AC0 */

/* localdecomp:start func_L23_003B9B88 */
#include "vu0.h"
#include "structs/hero.h"
typedef struct { u8 pad0[0x28]; u8 *x28; } Fx_003B9B88;
typedef struct { u8 pad0[0x20]; f32 x20; u8 pad24[4]; s32 x28; s32 x2C; } Snd_003B9B88;
typedef struct {
    u8 pad0[0x10];
    u128_t pos;
    u8 state;
    u8 pad21[3];
    u8 *x24;
    u8 pad28[4];
    f32 scale;
    u8 pad30[4];
    u16 x34;
    u8 pad36[0x32];
    BreakablePropVars *vars;
    u8 pad6C[0x2A];
    u16 x96;
    s32 x98;
    u8 pad9C[0xC];
    u8 xA8;
    u8 padA9[0x17];
    V4 m[3];
} FallingPropMoby;
/* vu0_s_003B9B88: a 128-bit struct with TImode, so its "m" operand is a TImode MEM (per-offset stack dependences) */
typedef struct { vu0_q q; } vu0_s_003B9B88;
/* vec_add_copy_003B9B88(): d = a + b, then cd = *cs through the register b was loaded into */
static __inline__ void vec_add_copy_003B9B88(void *d, void *a, void *b, void *cd, void *cs) {
    vu0_q x, y;
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(y) : "j"(x));
    __asm__("lqc2 %0, %1" : "+j"(x) : "m"(*(vu0_v4 *)cs));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)cd) : "j"(x));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(y));
}
/* vec_sub_bq_003B9B88(): d = a - b, b loaded first through a TImode operand */
static __inline__ void vec_sub_bq_003B9B88(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_s_003B9B88 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
}
extern struct Hero hero;
extern s32 frame_counter;
extern s32 falling_scenery_next_hit_frame;
__asm__(".extern D_L23_001DE134, 16");
extern u8 D_L23_001FDA3C[];
__asm__(".extern D_L23_001FDA3C, 16");
extern Fx_003B9B88 *D_L23_001FB440[];
extern Snd_003B9B88 camera_transform_holostar;
extern u16 **scenery_groups_holostar;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *scenery_instances_holostar;
__asm__(".extern D_L23_001E0014, 16");
extern void falling_prop_init(BreakablePropMoby *);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 sound_start(u8 *, s32, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_attachments_place(void *, void *);
extern f32 rand_range(f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 rand_range_signed(f32, f32);
extern s32 func_0013D3E0(void);
extern s32 colour_lerp(s32, s32, f32);
extern s32 rand_below(s32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void sound_stop(s32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_droplet(void *, void *, s32, s32, float, float, s32, float);

/* Updates a prop that falls into a surface at height vars->x4. It initializes (state 0), breaks
   loose away from the hero when hit hard enough (state 1), falls under gravity trailing smoke
   (state 2), then splashes and throws particles until, after 34 frames, it hides itself and
   flags its group members (state 3). */
void falling_prop_update(FallingPropMoby *self)
{
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 accel;
    vu0_v4 drop_velocity;
    vu0_v4 sum;
    vu0_v4 *pos_ptr;
    vu0_v4 *drop_pos;
    BreakablePropVars *vars = self->vars;
    u8 *damage;
    s32 i;
    s32 j;
    f32 half_length;
    f32 splash_half_length;

    if (vars->id < 0) {
        return;
    }
    switch (self->state) {
    case 0:
        falling_prop_init((BreakablePropMoby *)self);
        break;
    case 1:
        damage = (u8 *)damage_queue_get(self, -1, 0);
        if (damage != 0) {
            if (frame_counter >= falling_scenery_next_hit_frame && *(f32 *)(damage + 0x2C) > 3.0f) {
                sound_start(D_L23_001FB440[D_L23_001FDA3C[0]]->x28 + 0x20, 0x10, (s32)self, 0, 0x400);
                falling_scenery_next_hit_frame = frame_counter + 0x19;
                self->x34 &= ~0x10;
                vec_sub_ba(vars->pad10, &self->pos, &hero.pos);
                vec_set_length(vars->pad10, vars->pad10, 0.120000005f);
                ((V4 *)vars->pad10)->z = -0.080000006f;
                moby_set_state(self, 2, -1);
            }
            self->xA8 = 0xFF;
        }
        break;
    case 2:
        if (moby_state_entered(self) != 0) {
            vars->x8 = sound_start(D_L23_001FB440[D_L23_001FDA3C[0]]->x28, 0x14, (s32)self, 0, 0x400);
            camera_transform_holostar.x2C = 0;
            camera_transform_holostar.x20 = 0.1f;
            camera_transform_holostar.x28 = 0xFA;
        }
        moby_play_sound(0, 0, self);
        ((V4 *)vars->pad10)->z += -0.004f;
        vec_add_ab(&self->pos, &self->pos, vars->pad10);
        moby_attachments_place(self, vars->x20);
        half_length = self->scale * 3.5f / *(f32 *)(self->x24 + 0x24);
        for (i = 0; i < 8; i++) {
            pos_ptr = &pos;
            qzero(&pos);
            pos.x = rand_range(-half_length, half_length);
            pos.y = -pos.x;
            vec_rotate_by_matrix(pos_ptr, pos_ptr, self->m);
            vec_add_ab(&pos, &pos, &self->pos);
            qzero(&vel);
            vel.x = rand_range_signed(0.0f, 0.020000001f);
            vel.y = rand_range_signed(0.0f, 0.020000001f);
            vel.z = rand_range(0.0f, 0.020000001f);
            vel.w = 1.5f;
            qzero(&accel);
            accel.w = rand_range(1.5f, 3.0f);
            particle_spawn_three_phase(pos_ptr, &vel, &accel, colour_lerp(0x80202020, 0x80707070, (f32)(func_0013D3E0() * func_0013D3E0())), 0x40606060, 1, ((rand_below(0x14) + 0x1E) * 5 + 2) / 6, ((rand_below(0xA) + 0x1E) * 5 + 2) / 6, -1);
        }
        if (((V4 *)&self->pos)->z <= vars->x4) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(self) != 0) {
            camera_transform_holostar.x28 = 0x32;
            camera_transform_holostar.x20 = 0.5f;
            ((V4 *)&self->pos)->z = vars->x4;
            if (vars->x8 >= 0) {
                sound_stop(vars->x8);
                vars->x8 = -1;
            }
        }
        splash_half_length = self->scale * 3.5f / *(f32 *)(self->x24 + 0x24);
        drop_pos = &pos;
        for (j = 0; j < 8; j++) {
            qzero(&pos);
            pos.x = rand_range(-splash_half_length, splash_half_length);
            pos.y = -pos.x;
            pos.x += rand_range_signed(0.0f, 2.0f);
            pos.y += rand_range_signed(0.0f, 2.0f);
            vec_rotate_by_matrix(&pos, &pos, self->m);
            vec_add_copy_003B9B88(&pos, &pos, &self->pos, &sum, &self->pos);
            pos.z = vars->x4;
            vec_sub_bq_003B9B88(&vel, &pos, &sum);
            vel.x = rand_range_signed(0.0f, 10.0f);
            vel.y = rand_range_signed(0.0f, 10.0f);
            vel.z = rand_range(1.0f, splash_half_length * 4.0f);
            vec_set_length(&vel, &vel, rand_range(0.020000001f, 0.080000006f) * 2.0f);
            qzero(&accel);
            vel.w = 0.5f;
            accel.w = rand_range(1.5f, 3.0f);
            particle_spawn_three_phase(&pos, &vel, &accel, colour_lerp(0x80202020, 0x80707070, (f32)(func_0013D3E0() * func_0013D3E0())), 0x40606060, 0x11, ((rand_below(0xA) + 0x14) * 5 + 2) / 6, ((rand_below(0xA) + 0x1E) * 5 + 2) / 6, -1);
            if (self->x96 < 4) {
                f32 z;

                drop_velocity.x = rand_range_signed(0.020000001f, 0.080000006f) * 2.0f;
                drop_velocity.y = rand_range_signed(0.020000001f, 0.080000006f) * 2.0f;
                drop_velocity.z = rand_range(0.020000001f, 0.080000006f) * 2.0f;
                drop_velocity.w = rand_range(1.5f, 3.0f) * 0.125f;
                z = vars->x4 - 1.0f;
                particle_spawn_droplet(drop_pos, &drop_velocity, 0, 0x80606060, drop_velocity.w, z, rand_int(1, 2), 0.004f);
            }
        }
        if (self->x96 >= 0x22) {
            u16 *member;
            u8 *entry;

            self->x98 = 0;
            self->x34 |= 0x43;
            member = scenery_groups_holostar[vars->id];
            while (member != 0 && ((s16)member[-1] >= 0 || member == scenery_groups_holostar[vars->id])) {
                entry = scenery_instances_holostar + ((*member & 0x7FFF) << 5);
                if (entry == 0)
                    break;
                entry[0x1E] |= 4;
                member++;
            }
        }
        break;
    }
    self->x96++;
}
/* localdecomp:end func_L23_003B9B88 */

/* localdecomp:start func_L23_003BA3E8 */
extern s32 falling_scenery_next_hit_frame;
__asm__(".extern D_L23_001DE134, 16");
extern void vec_set_length(void *, void *, f32);
extern void moby_build_attachment_transforms(void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Initializes the falling prop from the cuboid of its group's class 0x1CCE member: copies its
   position and rotation, scales the moby by the cuboid's larger side, sets the surface height to
   400.11 and enters state 1. */
void falling_prop_init(BreakablePropMoby *self)
{
    BreakablePropVars *vars = self->vars;
    PropCuboid *cuboid = 0;
    PropCuboid *candidate_cuboid;
    u16 *member;
    f32 size;

    member = scenery_groups_holostar[vars->id];
    while (member != 0 && ((s16)member[-1] >= 0 || member == scenery_groups_holostar[vars->id])) {
        candidate_cuboid = scenery_matrices_holostar + (*member & 0x7FFF);
        if (candidate_cuboid == 0)
            break;
        if (scenery_class_ids_holostar[(scenery_instances_holostar_3B9940 + ((*member & 0x7FFF) << 5))[0x1D]] == 0x1CCE) {
            cuboid = candidate_cuboid;
            break;
        }
        member++;
    }
    if (vec_length(cuboid) > vec_length(cuboid->pad0 + 0x10))
        size = vec_length(cuboid);
    else
        size = vec_length(cuboid->pad0 + 0x10);
    vars->xC = size;
    self->scale *= size;
    self->pos = cuboid->pos;
    vec_set_length(&self->m[0], cuboid->pad0, 1.0f);
    vec_set_length(&self->m[1], cuboid->pad0 + 0x10, 1.0f);
    vec_set_length(&self->m[2], cuboid->a20, 1.0f);
    vars->x8 = -1;
    vars->x4 = 400.11f;
    self->x34 |= 0x110;
    falling_scenery_next_hit_frame = 0;
    moby_build_attachment_transforms(self, vars->x20, 8, -1, vars->id, -1, 7, 0);
    self->x34 |= 0x41;
    moby_set_state(self, 1, -1);
}
/* localdecomp:end func_L23_003BA3E8 */

/* localdecomp:start func_L23_003BA5D8 */
extern u16 **scenery_groups_holostar;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *scenery_instances_holostar;
__asm__(".extern D_L23_001E0014, 16");
extern s16 scenery_class_ids_holostar[];

/* Returns 1 if group `index` has a member whose class is 0x1CCE, otherwise 0. */
s32 group_has_class_1cce(s32 index) {
    u16 *member = scenery_groups_holostar[index];
    u8 *entry;

    while (member != 0 && ((s16)member[-1] >= 0 || member == scenery_groups_holostar[index])) {
        entry = scenery_instances_holostar + ((*member & 0x7FFF) << 5);
        if (entry == 0)
            break;
        if (scenery_class_ids_holostar[entry[0x1D]] == 0x1CCE)
            return 1;
        member++;
    }
    return 0;
}
/* localdecomp:end func_L23_003BA5D8 */

/* localdecomp:start func_L23_003BA670 */
#include "vu0.h"
typedef struct { vu0_q q; } vu0_s_003BA670;
/* Sets d to a + b (xyz) and copies the vector at `cs` to `cd`. */
static __inline__ void vec_add_copy_003BA670(void *d, void *a, void *b, void *cd, void *cs) {
    vu0_q x, y;
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(y) : "j"(x));
    __asm__("lqc2 %0, %1" : "+j"(x) : "m"(*(vu0_v4 *)cs));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)cd) : "j"(x));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(y));
}
/* Sets d to a - b (xyz), loading b first. */
static __inline__ void vec_sub_bq_003BA670(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_s_003BA670 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
}
extern s32 frame_counter_003BA670;
__asm__(".extern D_L23_001DEC40_003BA670, 4");
extern s32 frame_counter;
extern s32 falling_scenery_next_hit_frame;
__asm__(".extern D_L23_001DE134, 16");
extern u8 D_L23_001FDA3C[];
__asm__(".extern D_L23_001FDA3C, 16");
extern u8 hero_003BA670[];
extern u16 **scenery_groups_holostar;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *scenery_instances_holostar;
__asm__(".extern D_L23_001E0014, 16");
extern void falling_prop_b_init(); /* defined later in this file with its own Moby_3BA3E8 type: declared without a prototype */
extern s32 damage_queue_get(void *, s32, s32);
extern s32 sound_start(u8 *, s32, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_attachments_place(void *, void *);
extern f32 rand_range(f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 rand_range_signed(f32, f32);
extern s32 func_0013D3E0(void);
extern s32 colour_lerp(s32, s32, f32);
extern s32 rand_below(s32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void sound_stop(s32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_droplet(void *, void *, s32, s32, float, float, s32, float);

/* Variant of the falling prop update for the class 0x1CCF group: it breaks loose when hit, falls
   with smoke, splashes at the surface height and then hides itself and flags its group members.
   Its particles spread along one axis only. */
void falling_prop_b_update(u8 *self)
{
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 accel;
    vu0_v4 drop_velocity;
    vu0_v4 sum;
    vu0_v4 *pos_ptr;
    vu0_v4 *drop_pos;
    u8 *vars = *(u8 **)(self + 0x68);
    u8 *damage;
    s32 i;
    s32 j;
    f32 half_length;
    f32 splash_half_length;

    if (*(s32 *)vars < 0) {
        return;
    }
    switch (self[0x20]) {
    case 0:
        falling_prop_b_init(self);
        break;
    case 1:
        damage = (u8 *)damage_queue_get(self, -1, 0);
        if (damage != 0) {
            if (frame_counter_003BA670 >= falling_scenery_next_hit_frame && *(f32 *)(damage + 0x2C) > 3.0f) {
                sound_start(D_L23_001FB440[D_L23_001FDA3C[0]]->x28 + 0x20, 0x10, (s32)self, 0, 0x400);
                {
                    u16 flags = *(u16 *)(self + 0x34);
                    falling_scenery_next_hit_frame = frame_counter + 0x19;
                    *(u16 *)(self + 0x34) = flags & ~0x10;
                }
                vec_sub_ba(vars + 0x10, self + 0x10, hero_003BA670 + 0x80);
                vec_set_length(vars + 0x10, vars + 0x10, 0.120000005f);
                *(f32 *)(vars + 0x18) = -0.080000006f;
                moby_set_state(self, 2, -1);
            }
            self[0xA8] = 0xFF;
        }
        break;
    case 2:
        if (moby_state_entered(self) != 0) {
            *(s32 *)(vars + 8) = sound_start(D_L23_001FB440[D_L23_001FDA3C[0]]->x28, 0x14, (s32)self, 0, 0x400);
            camera_transform_holostar.x2C = 0;
            camera_transform_holostar.x20 = 0.1f;
            camera_transform_holostar.x28 = 0xFA;
        }
        moby_play_sound(0, 0, self);
        *(f32 *)(vars + 0x18) += -0.004f;
        vec_add_ab(self + 0x10, self + 0x10, vars + 0x10);
        moby_attachments_place(self, vars + 0x20);
        half_length = *(f32 *)(self + 0x2C) * 3.5f / *(f32 *)(*(u8 **)(self + 0x24) + 0x24);
        for (i = 0; i < 8; i++) {
            pos_ptr = &pos;
            qzero(&pos);
            pos.y += rand_range(-half_length, half_length);
            vec_rotate_by_matrix(pos_ptr, pos_ptr, self + 0xC0);
            vec_add_ab(&pos, &pos, self + 0x10);
            qzero(&vel);
            vel.x = rand_range_signed(0.0f, 0.020000001f);
            vel.y = rand_range_signed(0.0f, 0.020000001f);
            vel.z = rand_range(0.0f, 0.020000001f);
            vel.w = 1.5f;
            qzero(&accel);
            accel.w = rand_range(1.5f, 3.0f);
            particle_spawn_three_phase(pos_ptr, &vel, &accel, colour_lerp(0x80202020, 0x80707070, (f32)(func_0013D3E0() * func_0013D3E0())), 0x40606060, 1, ((rand_below(0x14) + 0x1E) * 5 + 2) / 6, ((rand_below(0xA) + 0x1E) * 5 + 2) / 6, -1);
        }
        if (*(f32 *)(self + 0x18) <= *(f32 *)(vars + 4)) {
            moby_set_state(self, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(self) != 0) {
            camera_transform_holostar.x28 = 0x32;
            camera_transform_holostar.x20 = 0.5f;
            *(f32 *)(self + 0x18) = *(f32 *)(vars + 4);
            if (*(s32 *)(vars + 8) >= 0) {
                sound_stop(*(s32 *)(vars + 8));
                *(s32 *)(vars + 8) = -1;
            }
        }
        splash_half_length = *(f32 *)(self + 0x2C) * 3.5f / *(f32 *)(*(u8 **)(self + 0x24) + 0x24);
        drop_pos = &pos;
        for (j = 0; j < 8; j++) {
            qzero(&pos);
            pos.y = rand_range(-splash_half_length, splash_half_length);
            pos.x += rand_range_signed(0.0f, 2.0f);
            pos.y += rand_range_signed(0.0f, 2.0f);
            vec_rotate_by_matrix(&pos, &pos, self + 0xC0);
            vec_add_copy_003BA670(&pos, &pos, self + 0x10, &sum, self + 0x10);
            pos.z = *(f32 *)(vars + 4);
            vec_sub_bq_003BA670(&vel, &pos, &sum);
            vel.x = rand_range_signed(0.0f, 10.0f);
            vel.y = rand_range_signed(0.0f, 10.0f);
            vel.z = rand_range(1.0f, splash_half_length * 4.0f);
            vec_set_length(&vel, &vel, rand_range(0.020000001f, 0.080000006f) * 2.0f);
            qzero(&accel);
            vel.w = 0.5f;
            accel.w = rand_range(1.5f, 3.0f);
            particle_spawn_three_phase(&pos, &vel, &accel, colour_lerp(0x80202020, 0x80707070, (f32)(func_0013D3E0() * func_0013D3E0())), 0x40606060, 0x11, ((rand_below(0xA) + 0x14) * 5 + 2) / 6, ((rand_below(0xA) + 0x1E) * 5 + 2) / 6, -1);
            if (*(u16 *)(self + 0x96) < 4) {
                f32 z;

                drop_velocity.x = rand_range_signed(0.020000001f, 0.080000006f) * 2.0f;
                drop_velocity.y = rand_range_signed(0.020000001f, 0.080000006f) * 2.0f;
                drop_velocity.z = rand_range(0.020000001f, 0.080000006f) * 2.0f;
                drop_velocity.w = rand_range(1.5f, 3.0f) * 0.125f;
                z = *(f32 *)(vars + 4) - 1.0f;
                particle_spawn_droplet(drop_pos, &drop_velocity, 0, 0x80606060, drop_velocity.w, z, rand_int(1, 2), 0.004f);
            }
        }
        if (*(u16 *)(self + 0x96) >= 0x22) {
            u16 *member;
            u8 *entry;
            u16 **groups = scenery_groups_holostar;

            *(s32 *)(self + 0x98) = 0;
            *(u16 *)(self + 0x34) |= 0x43;
            member = groups[*(s32 *)vars];
            while (member != 0 && ((s16)member[-1] >= 0 || member == scenery_groups_holostar[*(s32 *)vars])) {
                entry = scenery_instances_holostar + ((*member & 0x7FFF) << 5);
                if (entry == 0)
                    break;
                entry[0x1E] |= 4;
                member++;
            }
        }
        break;
    }
    (*(u16 *)(self + 0x96))++;
}
/* localdecomp:end func_L23_003BA670 */

/* localdecomp:start func_L23_003BAEC8 */
/* Initializes the second kind of falling prop from the cuboid of its group's class 0x1CCF
   member: position, rotation, size, surface height 400.11, then state 1. */
void falling_prop_b_init(BreakablePropMoby *self)
{
    BreakablePropVars *vars = self->vars;
    PropCuboid *cuboid = 0;
    PropCuboid *candidate_cuboid;
    u16 *member;
    f32 size;

    member = scenery_groups_holostar[vars->id];
    while (member != 0 && ((s16)member[-1] >= 0 || member == scenery_groups_holostar[vars->id])) {
        candidate_cuboid = scenery_matrices_holostar + (*member & 0x7FFF);
        if (candidate_cuboid == 0)
            break;
        if (scenery_class_ids_holostar[(scenery_instances_holostar_3B9940 + ((*member & 0x7FFF) << 5))[0x1D]] == 0x1CCF) {
            cuboid = candidate_cuboid;
            break;
        }
        member++;
    }
    if (vec_length(cuboid) > vec_length(cuboid->pad0 + 0x10))
        size = vec_length(cuboid);
    else
        size = vec_length(cuboid->pad0 + 0x10);
    vars->xC = size;
    self->scale *= size;
    self->pos = cuboid->pos;
    vec_set_length(&self->m[0], cuboid->pad0, 1.0f);
    vec_set_length(&self->m[1], cuboid->pad0 + 0x10, 1.0f);
    vec_set_length(&self->m[2], cuboid->a20, 1.0f);
    vars->x8 = -1;
    vars->x4 = 400.11f;
    self->x34 |= 0x110;
    falling_scenery_next_hit_frame = 0;
    moby_build_attachment_transforms(self, vars->x20, 8, -1, vars->id, -1, 7, 0);
    self->x34 |= 0x41;
    moby_set_state(self, 1, -1);
}
/* localdecomp:end func_L23_003BAEC8 */

/* localdecomp:start func_L23_003BB0B8 */
extern u16 **scenery_groups_holostar;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *scenery_instances_holostar;
__asm__(".extern D_L23_001E0014, 16");
extern s16 scenery_class_ids_holostar[];

/* Returns 1 if group `index` has a member whose class is 0x1CCF, otherwise 0. */
s32 group_has_class_1ccf(s32 index)
{
    u16 *member = scenery_groups_holostar[index];
    u8 *entry;

    while (member != 0 && ((s16)member[-1] >= 0 || member == scenery_groups_holostar[index])) {
        entry = scenery_instances_holostar + ((*member & 0x7FFF) << 5);
        if (entry == 0)
            break;
        if (scenery_class_ids_holostar[entry[0x1D]] == 0x1CCF)
            return 1;
        member++;
    }
    return 0;
}
/* localdecomp:end func_L23_003BB0B8 */

/* localdecomp:start func_L23_003BB150 */
/* MATCH (file flags as is: L23_003B94C8.c) */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero;
extern u16 **scenery_groups_holostar;
__asm__(".extern D_L23_001D6764, 16");
extern PropCuboid *scenery_matrices_holostar;
__asm__(".extern D_L23_001E001C, 16");
extern u8 *scenery_instances_holostar_3B9940;
__asm__(".extern D_L23_001E0014_3B9940, 4");
extern u8 *scenery_instances_holostar;
__asm__(".extern D_L23_001E0014, 16");
extern s16 scenery_class_ids_holostar[];
extern V4 breakable_prop_b_spray_offsets[2] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE560, 4");
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void breakable_prop_b_draw_glows(u8 *m);
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                          f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                          s32 h, s32 k);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void moby_remove(void *);

/* Updates another breakable prop, keyed on its group's class 0x1CF8 member. In state 1 it waits
   for damage above 9 or for the member's height to differ, queuing its glow draw; in state 2 it
   bursts into debris and two particle sprays, sets bit 2 of the member's flags and removes
   itself. */
void breakable_prop_b_update(BreakablePropMoby *self)
{
    BreakablePropVars *vars = self->vars;
    u8 *damage;
    u16 *member;
    u16 *flag_member;
    PropCuboid *cuboid;
    u8 *entry;
    f32 angle;
    V4 velocity;
    V4 zero;
    V4 spray_pos;
    s32 i;

    if (*(u8 *)((u8 *)self + 0x20) == 1) {
        damage = (u8 *)damage_queue_get(self, -1, 0);
        if (damage != 0 && *(f32 *)(damage + 0x2C) > 9.0f) {
            moby_set_state(self, 2, -1);
        }
        member = scenery_groups_holostar[vars->id];
        while (member != 0 && ((s16)member[-1] >= 0 || member == scenery_groups_holostar[vars->id])) {
            cuboid = scenery_matrices_holostar + (*member & 0x7FFF);
            if (cuboid == 0)
                break;
            if (scenery_class_ids_holostar[(scenery_instances_holostar_3B9940 + ((*member & 0x7FFF) << 5))[0x1D]] == 0x1CF8 &&
                fabs_asm(((V4 *)&cuboid->pos)->z - ((V4 *)&self->pos)->z) > 0.01f) {
                moby_set_state(self, 2, -1);
            }
            member++;
        }
        draw_callback2_add(breakable_prop_b_draw_glows, self);
    }
    if (*(u8 *)((u8 *)self + 0x20) == 2) {
        angle = fast_atan2(((V4 *)&self->pos)->x - hero.pos.x, ((V4 *)&self->pos)->y - hero.pos.y);
        velocity.x = fast_cos(angle) * 0.3f;
        velocity.y = fast_sin(angle) * 0.3f;
        velocity.z = 0.0f;
        velocity.w = 1.0f;
        func_L01_00451FE0(self, 0xFF, &velocity, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        flag_member = scenery_groups_holostar[vars->id];
        while (flag_member != 0 && ((s16)flag_member[-1] >= 0 || flag_member == scenery_groups_holostar[vars->id])) {
            entry = scenery_instances_holostar + ((*flag_member & 0x7FFF) << 5);
            if (entry == 0)
                break;
            if (scenery_class_ids_holostar[entry[0x1D]] == 0x1CF8) {
                entry[0x1E] |= 4;
                break;
            }
            flag_member++;
        }
        for (i = 0; i < 2; i++) {
            qzero(&zero);
            vec_rotate_by_matrix(&spray_pos, &breakable_prop_b_spray_offsets[i], self->m);
            vec_scale(&spray_pos, &spray_pos, vars->x4);
            moby_particle_spray(self, &spray_pos, 5.0f, &zero, 0x28, 0, 0, 0.40000004f, 2.0f, 10.0f, 1.0f);
        }
        moby_play_sound(0, 0, self);
        moby_remove(self);
    }
}
/* localdecomp:end func_L23_003BB150 */

/* localdecomp:start func_L23_003BB510 */
extern u16 **scenery_groups_holostar;
extern u8 *scenery_instances_holostar;
extern s16 scenery_class_ids_holostar[];

/* Returns 1 if group `index` has a member whose class is 0x1CF8, otherwise 0. */
s32 group_has_class_1cf8(s32 index) {
    u16 *member;
    u8 *entry;

    member = scenery_groups_holostar[index];
    while (member != 0 && ((s16)member[-1] >= 0 || member == scenery_groups_holostar[index])) {
        entry = scenery_instances_holostar + ((*member & 0x7FFF) << 5);
        if (entry == 0) {
            break;
        }
        if (scenery_class_ids_holostar[entry[0x1D]] == 0x1CF8) {
            return 1;
        }
        member++;
    }
    return 0;
}
/* localdecomp:end func_L23_003BB510 */

/* localdecomp:start func_L23_003BB5A8 */
extern void matrix_to_angles(void *, void *);

/* Spawns a moby of class 0x1C2A for group `group`, taking position, rotation and scale from the
   cuboid of the group's class 0x1CF8 member. */
void breakable_prop_b_spawn(s32 group)
{
    SpawnedPropMoby *moby;
    BreakableSpawnVars *vars;
    u16 *member;
    PropCuboid *cuboid;
    u8 *entry;

    moby = (SpawnedPropMoby *)moby_spawn(0x1C2A, 0x80);
    if (moby == 0) {
        return;
    }
    vars = moby->vars;
    vars->w0 = group;
    moby->b20 = 1;
    moby->b30 = 0xFF;
    moby->h32 = 0xFF;
    moby_set_colour_packed(moby, moby_get_colour_packed(hero_moby[0]));
    moby->h34 |= 0x41;
    member = scenery_groups_holostar[vars->w0];
    while (member != 0 && ((s16)member[-1] >= 0 || member == scenery_groups_holostar[vars->w0])) {
        cuboid = scenery_matrices_holostar + (*member & 0x7FFF);
        if (cuboid == 0) {
            break;
        }
        entry = scenery_instances_holostar_3B9940 + ((*member & 0x7FFF) << 5);
        if (scenery_class_ids_holostar[entry[0x1D]] == 0x1CF8) {
            moby->pos = cuboid->pos;
            vars->f4 = vec_length(cuboid->a20);
            moby->f2C *= vars->f4;
            matrix_to_angles(cuboid, (u8 *)moby + 0xF0);
            return;
        }
        member++;
    }
}
/* localdecomp:end func_L23_003BB5A8 */

/* localdecomp:start func_L23_003BB700 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x10];
    u128_t pos;
    u8 x20;
    u8 pad21[0xB];
    f32 x2C;
    u8 x30;
    u8 pad31[0x37];
    u8 *vars;
    u8 pad6C[0x2A];
    u16 x96;
    u8 pad98[0x12];
    s16 xAA;
} GlowShotMoby;
extern vu0_v4 breakable_prop_b_glow_offsets[];
extern s32 breakable_prop_b_glow_texture;
extern s32 breakable_prop_b_glow_colour;
extern f32 breakable_prop_b_glow_size;
__asm__(".extern D_L23_001DE580, 4");
__asm__(".extern D_L23_001DE584, 4");
__asm__(".extern D_L23_001DE588, 4");
extern void vec_scale(void *, void *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void fx_billboard(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);

/* Draws five billboards at fixed local offsets on the moby, scaled by the second pvar word. */
void breakable_prop_b_draw_glows(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 pos;
    s32 i;
    if (vars == 0) {
        return;
    }
    for (i = 0; i < 5; i++) {
        vec_scale(&pos, &breakable_prop_b_glow_offsets[i], *(f32 *)(vars + 4));
        vec_rotate_by_matrix(&pos, &pos, moby + 0xC0);
        vec_add_ab(&pos, &pos, moby + 0x10);
        fx_billboard(&pos, breakable_prop_b_glow_texture, breakable_prop_b_glow_colour, 1, breakable_prop_b_glow_size, 0.3f, 0.0f);
    }
}
/* localdecomp:end func_L23_003BB700 */

/* localdecomp:start func_L23_003BB7C8 */
extern u8 *moby_spawn(s32, s32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern s32 frame_counter;

/* Spawns a glowing shot (class 0x1C43) at `pos` with velocity `velocity`, owned by `owner` and
   lasting 300 frames. `damage_flags` and `damage` fill its damage record. Returns the moby, or 0
   if none could be spawned. */
GlowShotMoby *glow_l23_shot_spawn(s32 owner, u128_t *pos, u128_t *velocity, f32 scale, s32 damage_flags, f32 damage) {
    GlowShotMoby *moby;
    u8 *vars;

    moby = (GlowShotMoby *)moby_spawn(0x1C43, 0x80);
    if (moby != 0) {
        moby->x20 = 0;
        moby->x30 = 0xFF;
        moby->x2C = scale;
        vars = moby->vars;
        moby->pos = *pos;
        *(u128_t *)(vars + 0x40) = *velocity;
        *(s32 *)(vars + 0x0) = owner;
        *(s32 *)(vars + 0x4) = frame_counter + 300;
        damage_info_fill_unpushed(vars + 0x10, moby, damage_flags, damage);
        *(u16 *)(vars + 0x2A) = moby->xAA;
        *(u8 *)(vars + 0x28) = 3;
        *(u8 *)(vars + 0x29) = 3;
    }
    return moby;
}
/* localdecomp:end func_L23_003BB7C8 */

/* localdecomp:start func_L23_003BB8A8 */
typedef struct { u8 pad0[0x18]; GlowShotMoby *p18; } GlowShotCollHit;
extern GlowShotCollHit coll_hit_result;
__asm__(".extern D_L23_001E8780, 16");
__asm__(".extern D_L23_001DE590, 4");
__asm__(".extern D_L23_001DE594, 4");
extern s32 glow_shot_burst_puff_count;
extern s32 glow_shot_trail_particle_count;
extern void rand_direction(void *, f32, f32);
extern s32 rand_int(s32, s32);
extern void *particle_spawn_glare(void *, void *, s32, f32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 rand_range(f32, f32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 coll_line(void *, void *, s32, s32, void *);
extern s32 ball_damage(void *, s32, f32, s32, void *);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);
extern void draw_callback2_add(void *, void *);
void glow_l23_shot_draw(GlowShotMoby *m);

/* Updates a glowing shot: emits particles in its first frames, moves by its velocity, and
   explodes and is removed if it hits something (unless the hit moby has class 0x1B6A). It is
   also removed when its time runs out; otherwise it queues its draw callback. */
void glow_l23_shot_update(GlowShotMoby *moby)
{
    u8 *vars = moby->vars;
    V4 start;
    V4 end;
    V4 particle_velocity;
    V4 accel;
    s32 i;
    s32 j;
    s32 r1;
    s32 r2;
    s32 r3;
    f32 f;
    GlowShotMoby *hit_moby;

    *(u128_t *)&start = moby->pos;
    vec_add_ab(&end, &start, vars + 0x40);
    if (moby->x96 < 5) {
        for (i = 0; i < glow_shot_trail_particle_count; i++) {
            rand_direction(&particle_velocity, moby->x2C * 0.10000001f, moby->x2C * 0.40000004f);
            vec_add_ab(&particle_velocity, &particle_velocity, vars + 0x40);
            vec_scale(&particle_velocity, &particle_velocity, 0.8f);
            particle_spawn_glare(&moby->pos, &particle_velocity, (rand_int(0x19, 0x28) * 5 + 2) / 6, 0.00584f);
        }
    }
    if (moby->x96 < 2) {
        for (j = 0; j < glow_shot_burst_puff_count; j++) {
            particle_velocity.x = fast_cos(rand_angle()) * rand_range(0.0f, 0.40000004f);
            particle_velocity.y = fast_sin(rand_angle()) * rand_range(0.0f, 0.40000004f);
            particle_velocity.z = 0.0f;
            vec_add_ab(&particle_velocity, &particle_velocity, vars + 0x40);
            vec_scale(&particle_velocity, &particle_velocity, 0.3f);
            qzero(&accel);
            accel.z = 0.20000002f;
            particle_velocity.w = moby->x2C;
            accel.w = moby->x2C + moby->x2C;
            r1 = rand_int(4, 8);
            r2 = rand_int(8, 0x11);
            r3 = rand_int(7, 10);
            particle_spawn_three_phase(&start, &particle_velocity, &accel, 0x60000030, 0x60101010, r1, r2, r3, -1);
        }
    }
    if (coll_line(&start, &end, 0, *(s32 *)vars, vars + 0x10) != 0 || ball_damage(&end, 0, 0.2f, *(s32 *)vars, vars + 0x10) != 0) {
        hit_moby = coll_hit_result.p18;
        if (hit_moby == 0 || hit_moby->xAA != 0x1B6A) {
            explosion_spawn((u8 *)&end, 1, 2, 0, 2, 0x14, 0, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              1, 1, 1, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove(moby);
            return;
        }
    } else {
        moby->pos = *(u128_t *)&end;
    }
    moby->x96++;
    if (*(s32 *)(vars + 4) < frame_counter) {
        moby_remove(moby);
    } else {
        draw_callback2_add(glow_l23_shot_draw, moby);
    }
}
/* localdecomp:end func_L23_003BB8A8 */

/* localdecomp:start func_L23_003BBCB0 */
extern void vec_set_length(void *, void *, f32);
extern void fx_beam(u128_t *a, u128_t *b, s32 c, s32 d, u32 c0, u32 c1, u32 c2, u32 c3,
                              f32 e, f32 f, f32 g);
__asm__(".extern D_L23_001DE598, 4");
__asm__(".extern D_L23_001DE59C, 4");
extern f32 glow_shot_beam_scale;
extern u32 glow_shot_beam_colour;

/* Draws the glowing shot: four spinning billboards at its position and a beam along its
   velocity. */
void glow_l23_shot_draw(GlowShotMoby *moby)
{
    u128_t head;
    u128_t tail;
    u8 *vars;
    f32 spin;

    spin = (f32)(frame_counter % 50) / 50.0f * 6.2831855f - 1.5707964f;
    vars = moby->vars;
    fx_billboard(&moby->pos, 0x67, 0x40003080, 1, moby->x2C, 0.0f, spin);
    fx_billboard(&moby->pos, 0x67, 0x40005080, 1, moby->x2C * 1.2f, 0.0f, -spin);
    fx_billboard(&moby->pos, 0x68, 0x80002080, 1, moby->x2C * 0.4f, 0.0f, spin);
    fx_billboard(&moby->pos, 7, 0x40008080, 1, moby->x2C * 0.4f, 0.0f, spin);
    vec_set_length(&head, vars + 0x40, moby->x2C);
    vec_add_ba(&head, &moby->pos, &head);
    vec_set_length(&tail, vars + 0x40, moby->x2C * -4.0f * glow_shot_beam_scale);
    vec_add_ba(&tail, &moby->pos, &tail);
    fx_beam(&tail, &head, 0x69, 1, glow_shot_beam_colour, glow_shot_beam_colour, glow_shot_beam_colour, glow_shot_beam_colour,
                      moby->x2C * glow_shot_beam_scale, 1.0f, 0.0f);
}
/* localdecomp:end func_L23_003BBCB0 */
