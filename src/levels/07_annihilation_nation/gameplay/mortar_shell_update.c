#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/gameplay/mortar_shell_update.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/render_types.h"

/* localdecomp:start func_L07_003D3938 */
#include "vu0.h"

extern void vec_set_length(void *, void *, f32);
extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern f32 angle_add(f32, f32);
extern s32 timer_tick(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 mortar_shell_pick_landing_003D3938(void *, void *);
extern void moby_remove(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 sound_start(u8 *, s32, s32, s32, s32);
extern void draw_callback2_add(void (*)(void *), void *);
extern void mortar_shell_draw_marker(void *);
extern s32 moby_state_entered(void *);
extern void moby_list_coll_on(void);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern void moby_list_coll_off(void);
extern s32 coll_sphere_push(void *, s32, f32, void *);
extern s32 ball_damage(void *, s32, f32, void *, void *);
extern void moby_set_triggered(void *, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 vec_length(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void megabot_mortar_exhaust(void *, void *);
extern s32 rand_below(s32);
extern s16 D_L07_001DE7C0;
extern s16 D_L07_001DE7C2;
extern u8 world_up_vector[];
extern u8 *annihilation_line_hit_moby[];
extern s32 sphere_hit_mobys_l07[];
extern struct Hero hero;


/* Update for a lobbed mortar shell. It flies up (state 1), hides (2), marks a landing spot on
   the ground (3, 4), falls back onto it and explodes (5 to 7); shells with kind bit 2 (value 4)
   explode at the end of the first flight instead. */
void mortar_shell_update(DropMissileMobyUs *moby) {
    struct MortarShellVars *pvars = moby->vars;
    vu0_v4 next_position;
    MortarShellDamage damage;
    vu0_v4 direction;
    f32 scale;
    f32 gravity;
    s32 hit;
    s32 hit_count;
    s32 i;
    void *owner;
    struct Moby *other;

    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby) && (pvars->kind & 4)) {
            pvars->unk_00 = (pvars->unk_00 >> 2) + rand_below(pvars->unk_00 - (pvars->unk_00 >> 2));
        }
        scale = (f32)pvars->unk_00 / 100.0f;
        *(f32 *)&moby->scale = ((struct MobyClass *)moby->cls)->scale * 1.25f * scale;
        *(s16 *)&((MortarShellUpdatePvars *)pvars)->unk_38 = (f32)D_L07_001DE7C0 * scale;
        ((MortarShellUpdatePvars *)pvars)->unk_3A = (f32)D_L07_001DE7C2 * scale;
        vec_set_length(&direction, &pvars->unk_10, 1.0f);
        dir_turn_towards(&direction, &direction, world_up_vector, 1, 0.0096f);
        vec_set_length(&pvars->unk_10, &direction, vec_length(&pvars->unk_10));
        moby->rot[2] = fast_atan2(pvars->unk_10.x, pvars->unk_10.y);
        moby->rot[1] = -fast_atan2(vec_length_xy(&pvars->unk_10), pvars->unk_10.z);
        vec_add_ba(&next_position, &moby->pos, &pvars->unk_10);
        moby->rot[0] = angle_add(moby->rot[0], 0.11170108f);
        mat3_from_euler_vu0(moby->mtx, moby->rot);
        moby->pos = next_position;
        megabot_mortar_exhaust(moby, pvars);
        if (timer_tick(pvars)) {
            if (pvars->kind & 4) {
                moby_set_state(moby, 6, -1);
                return;
            }
            moby_set_state(moby, 2, -1);
            moby->flags = (moby->flags | 0x41) & ~0x1000;
            moby->collision = 0;
            moby_sounds_stop(moby, 1);
            if (pvars->kind & 2) {
                pvars->unk_00 = 200;
            } else {
                pvars->unk_00 = 8;
            }
        }
        break;
    case 2:
        if (timer_tick(pvars)) {
            moby_set_state(moby, 3, -1);
            if (mortar_shell_pick_landing_003D3938(moby, pvars) == 0) {
                moby_remove(moby);
                return;
            }
            pvars->unk_00 = 50;
            sound_start(*(u8 **)&((struct MobyClass *)moby->cls)->sounds + 0x20, 0, 0, (s32)(pvars->unk_20), 0x400);
        }
        break;
    case 3:
        draw_callback2_add(mortar_shell_draw_marker, moby);
        if (timer_tick(pvars)) {
            moby_set_state(moby, 4, -1);
            pvars->unk_00 = 4;
        }
        break;
    case 4:
        draw_callback2_add(mortar_shell_draw_marker, moby);
        if (timer_tick(pvars)) {
            struct MobyClass *moby_class;
            u8 *velocity = &pvars->unk_10;
            moby_set_state(moby, 5, -1);
            moby->flags &= ~0x41;
            moby_class = (struct MobyClass *)moby->cls;
            moby->flags |= moby_class->mode_flags & 0x1000;
            moby->collision = moby_class->collision;
            qzero(velocity);
            pvars->unk_10.z = -pvars->length;
            moby->rot[2] = fast_atan2(pvars->unk_10.x, pvars->unk_10.y);
            moby->rot[1] = -fast_atan2(vec_length_xy(velocity), pvars->unk_10.z);
            mat3_from_euler_vu0(moby->mtx, moby->rot);
            *(vu0_q *)&moby->pos = *(vu0_q *)pvars->unk_20;
            moby->pos.z += 20.0f;
            pvars->unk_00 = 200;
        }
        break;
    case 5:
        draw_callback2_add(mortar_shell_draw_marker, moby);
        scale = moby->scale / ((struct MobyClass *)moby->cls)->scale + 0.037499998f;
        if (1.25f < scale) {
            scale = 1.25f;
        }
        *(f32 *)&moby->scale = ((struct MobyClass *)moby->cls)->scale * scale;
        scale = scale * 0.8f;
        gravity = 0.004f;
        *(s16 *)&((MortarShellUpdatePvars *)pvars)->unk_38 = (f32)D_L07_001DE7C0 * scale;
        ((MortarShellUpdatePvars *)pvars)->unk_3A = (f32)D_L07_001DE7C2 * scale;
        vec_add_ba(&next_position, &moby->pos, &pvars->unk_10);
        pvars->unk_10.z -= gravity;
        damage.unk_14 = 0x10001;
        qzero(&damage.v);
        damage.unk_20 = 0;
        damage.owner = moby->owner;
        damage.speed = pvars->speed;
        damage.speed2 = pvars->speed;
        damage.oclass = moby->oclass;
        vec_sub_ab(&damage.v, &moby->pos, moby->owner + 0x10);
        damage.v.z = 0.0f;
        vec_set_length(&damage.v, &damage.v, 2.0000002f);
        damage.unk_18 = 3;
        damage.v.w = 5627.925f;
        damage.unk_20 |= 1;
        owner = moby->owner;
        moby_list_coll_on();
        hit = coll_line(&moby->pos, &next_position, 0, (s32)owner, (s32)&damage);
        if (hit) {
            other = annihilation_line_hit_moby[0];
            if (other != 0 && other->oclass == 0x186D && other->state != 2 && other->state != 5) {
                other->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit || coll_sphere_push(&moby->pos, 1, 0.2f, moby->owner) ||
            timer_tick(pvars)) {
            hit_count = ball_damage(&moby->pos, 0, 1.5f, moby->owner, &damage);
            for (i = 0; i < hit_count; i++) {
                s32 *hit_list = sphere_hit_mobys_l07;
                struct Hero *ratchet = &hero;
                if (hit_list[i] == (s32)ratchet->body_moby) {
                    moby_set_triggered(moby->owner, 1);
                }
            }
            moby_play_sound(0, 0, moby);
            explosion_spawn(&moby->pos, 0, 0, 6, 6, 3, 0, 0, 0.75f, 0.0f, 0.0f, 2.0f,
                              0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby->flags = (moby->flags | 0x41) & ~0x1000;
            moby->collision = 0;
            moby_sounds_stop(moby, 1);
            moby_set_state(moby, 7, -1);
            return;
        }
        moby->pos = next_position;
        megabot_mortar_exhaust(moby, pvars);
        break;
    case 6:
        moby_play_sound(0, 0, moby);
        moby->flags = (moby->flags | 0x41) & ~0x1000;
        moby->collision = 0;
        moby_sounds_stop(moby, 1);
        explosion_spawn(&moby->pos, 0, 0, 6, 6, 3, 0, 0, 0.75f, 0.0f, 0.0f, 2.0f,
                          0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_set_state(moby, 7, -1);
        return;
    case 7:
        if (moby_state_entered(moby)) {
            pvars->unk_00 = 50;
        }
        if (timer_tick(pvars)) {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L07_003D3938 */

/* localdecomp:start func_L07_003D41D8 */
extern struct Moby *moby_spawn(s32, s32);
extern void moby_lights_from_hero(struct Moby *);
extern f32 rand_angle(void);
extern void copy_memory_aligned(void *, void *, s32);
extern void moby_update_bounds(void *);
extern u32 mortar_shell_exhaust_params[2];
__asm__(".extern D_L07_001DE7B8, 8");

/* Spawns a mortar shell (class 0x1C81) for owner at pos, launched with velocity dir. kind holds
   its behavior bits and speed is the fall-back speed kept for later. Returns the new moby, or 0
   if none could be spawned. */
struct Moby *mortar_shell_spawn(void *owner, vu0_v4 *pos, f32 *dir, u8 kind, f32 speed) {
    struct Moby *moby = moby_spawn(0x1C81, 0x80);
    struct MortarShellVars *pvars;

    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->parent = owner;
        moby->state = 0;
        pvars = moby->pvar;
        moby_lights_from_hero(moby);
        *(vu0_v4 *)&moby->position = *pos;
        *(vu0_v4 *)&pvars->unk_10 = *(vu0_v4 *)dir;
        pvars->length = vec_length(dir);
        pvars->speed = speed;
        pvars->kind = kind;
        moby_set_state(moby, 1, -1);
        pvars->unk_00 = 0x53;
        moby->mode_flags |= 0x100;
        moby->rotation.x = rand_angle();
        moby->rotation.z = fast_atan2(dir[0], dir[1]);
        moby->rotation.y = -fast_atan2(vec_length_xy(dir), dir[2]);
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        moby->scale = moby->pclass->scale * 1.25f;
        copy_memory_aligned(pvars->unk_30, mortar_shell_exhaust_params, 0x10);
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L07_003D41D8 */

/* localdecomp:start func_L07_003D4330 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad[0xC];
    /* 0x0C */ vu0_v4 *owner;
} MortarShooterVars;
typedef struct {
    /* 0x00 */ u8 pad[0xC];
    /* 0x0C */ u8 flags;
    /* 0x0D */ u8 padD[0x13];
    /* 0x20 */ vu0_v4 pos;
} MortarLandingVars;
extern vu0_v4 annihilation_collision_hit_position;
extern f32 dist2_xy(void *, void *);
extern f32 ground_l04_height_below(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 *target;
} MortarShellUpdateOrigin;

/* Picks the point where a mortar shell will come down and stores it in the shell's pvars: the
   arena center if flag bit 0 is set and the spot is usable, otherwise up to 8 random points near
   the target (or around the center) that are more than 2 units from the shooter. Returns 1 when
   a point was stored, else 0. */
s32 mortar_shell_pick_landing(struct Moby *moby, MortarLandingVars *out) {
    vu0_v4 pos, delta, best, offset;
    vu0_v4 *origin;
    u8 *target;
    s32 i;
    f32 height;
    origin = ((MortarShooterVars *)moby->parent->pvar)->owner;
    if (out->flags & 1) {
        pos = *origin;
        if (dist2_xy((u8 *)moby->parent + 0x10, &pos) > 4.0f) {
            pos.z += 0.5f;
            if (ground_l04_height_below(&pos) >= origin->z + 64.0f) {
                pos.z = raycast_down_height_front(&pos, 0, 0, 0.0f);
                out->pos = pos;
                out->pos.z += 0.1f;
                return 1;
            }
        }
    }
    best.z = -1.0f;
    i = 0; do {
        target = ((MortarShellUpdateOrigin *)origin)->target;
        if (target) {
            f32 distance, angle;
            vec_set_length(&offset, target + 0xC0, -4.0f);
            distance = rand_range(0.0f, 15.0f);
            angle = angle_add(((struct Moby *)target)->rotation.z, rand_range(-DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f)));
            pos.x = fast_cos(angle) * distance;
            pos.y = fast_sin(angle) * distance;
            pos.z = 0.0f;
            vec_add_ba(&pos, &offset, &pos);
            vec_add_ab(&pos, origin, &pos);
        } else {
            f32 angle = rand_angle();
            pos.x = fast_cos(angle) * 5.0f;
            pos.y = fast_sin(angle) * 5.0f;
            pos.z = 0.0f;
            vec_add_ab(&pos, &pos, origin);
        }
        if (dist2_xy((u8 *)moby->parent + 0x10, &pos) < 4.0f) continue;
        if (coll_line(origin, &pos, 2, 0, 0)) {
            vec_sub_ab(&delta, &pos, origin);
            vec_set_length(&pos, &delta, -0.8f);
            vec_add_ab(&pos, &pos, &annihilation_collision_hit_position);
        }
        height = raycast_down_height_front(&pos, 0, 0, 0.0f);
        pos.z = height;
        if (origin->z - height > 2.5f && best.z < height) best = pos;
        out->pos = pos;
        out->pos.z += 0.1f;
        return 1;
    } while (++i < 8);
    if (best.z >= 0.0f) {
        out->pos = best;
        out->pos.z += 0.1f;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L07_003D4330 */
