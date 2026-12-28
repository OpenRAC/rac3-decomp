#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"
/*
 * NTSC-U version of `mp_twin_barrel_gun_update` in
 * src/levels/shared/weapons/mp_blast_dome_outer_draw.c: PAL's C with NTSC-U names and 60 Hz values
 * (1.4f -> 1.1666667f; 19, 17, 13, 8, 18 -> 23, 20, 16, 9, 21).
 */
#include "common.h"

typedef int u128_t __attribute__((mode(TI)));


/* declared by functions of L39_0051F740.c, which this file was cut from */
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);

#include "vu0.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"
/* localdecomp:start func_L39_00520C08 */
typedef struct TwinGunPlayer TwinGunPlayer;
extern u8 hero_value_decode_table_us[];
extern u8 mp_twin_gun_rumble_us[];
extern struct MpWeaponTable mp_weapon_table_us[];
extern vu0_v4 coll_hit_point_mp_us;
extern f32 mp_twin_gun_muzzle_offset_0_us,mp_twin_gun_muzzle_offset_1_us;
__asm__(".extern D_L39_0024AAB0, 4");
__asm__(".extern D_L39_0024AAC0, 4");
extern void mp_player_find_by_moby(void *,void *);
extern void moby_anim_blend_flags(void *,s32,s32,s32,s32);
extern void vec_rotate_by_matrix_us(void *,void *,void *);
extern void vec_set_length_us(void *,void *,f32);
extern void vec_scale_us(void *,void *,f32);
extern void copy_memory_aligned_us(void *,void *,s32);
extern s32 pulse_color_step_us(void *,void *,s32,f32);
extern void reticle_marker_add(s32,void *,u32,void *,s32,s32,s32,f32,f32,f32,f32,f32,f32,f32);
extern f32 vec3_dot_us(void *,void *);
extern struct Moby *hero_aim_target_mp(void *,void *,void *,f32,f32,f32,f32,f32,s32);
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 hero_camera_option_active_mp_us(void *);
extern u32 colour_lerp_us(u32,u32,f32);
extern f32 vec_distance_us(void *,void *);
extern u32 moby_guber_uid(void *);
extern s32 gadget_event_take_us(void *,s32,s32,void *);
extern s32 gadget_event_firing_active(void *,s32);
extern void hero_fire_anim_start_mp_us(void *,s32);
extern void moby_anim_blend_us(void *,s32,s32,s32);
extern s32 rumble_start(void *,void *);
extern void *guber_find(u32);
extern void moby_play_sound_mp(s32,s32,void *);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern f32 vec_length_us(void *);
extern s32 hero_weapon_upgraded_mp_us(void *,s32);
extern void vehicle_shot_spawn_us(void *,void *,void *,void *,s32,s32,f32);
extern void muzzle_l39_flash_draw(void *);
extern void draw_callback_add(void (*)(void *),void *);
extern void mp_twin_gun_muzzle_flash_us();
extern void hero_fire_anim_stop_mp(void *);
extern void rumble_stop(s32,void *);
extern s32 rumble_step_active(s32,void *);
#define DECODE_005210A0(out, keyp, buf) DECODE_TO_005210A0(out, keyp, buf, (buf).b)
#define DECODE_TO_005210A0(out, keyp, buf, dst) { \
    u8 *key = (keyp); u8 *dst_; s32 n_, k_, m_, i_; \
    if (*(key) == 0) out = 0; \
    else { \
        n_ = *(key); m_ = n_ + 1; k_ = ((s32)(key) - n_) & 7; \
        dst_ = (dst); \
        for (i_ = 0; i_ < 40; i_ += 5) *dst_++ = hero_value_decode_table_us[m_ + ((k_ + i_) & 7) * 255]; \
        (buf).w[0] ^= (u32)(key); \
        (buf).w[1] ^= (buf).w[0]; \
        out = (buf).w[1]; \
    } }

/* Returns the table entry for weapon id, or the entry it links to when the player has that weapon
   upgraded. */
static __inline__ struct MpWeaponTable *cfg_005210A0(void *g, s32 id) {
    return hero_weapon_upgraded_mp_us(g, id) ? &mp_weapon_table_us[mp_weapon_table_us[id].mp_weapon_index2] : &mp_weapon_table_us[id];
}

/* Adds a reticle marker for the player, if he is local. */
static __inline__ void sprite_005210A0(TwinGunPlayer *g, void *self, u32 col, void *pos, s32 id, f32 scale) {
    if (g->unk_1A14) reticle_marker_add(g->unk_24C9, self, col, pos, id, -1, 4, scale, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
}

/*
 * Update of a twin-barreled multiplayer gun held by a player: aims from the stick or the lock-on
 * target, draws the reticle, and on the fire input shoots from alternate barrels with rumble,
 * sound and muzzle flash.
 */
void mp_twin_barrel_gun_update_us(struct Moby *o) {
    TwinGunScratchBuf a;
    vu0_v4 b;
    TwinGunScratchBuf c;
    TwinGunShotEvent hit;
    vu0_v4 previous, aim;
    struct Moby *target;
    struct Moby *other;
    struct DamageRecord *target_data;
    struct MpHero *handle;
    s32 colour;
    s32 charged;
    s32 eight;
    vu0_v4 *direction;
    vu0_v4 *direction2;
    u8 *cb;
    vu0_v4 *second;
    Vec4f *right;
    TwinGunVars *p = o->pvar;
    TwinGunPlayer *player;
    u32 decoded;
    f32 ratio;
    f32 f;
    f32 d;
    if (o->state == 0) {
        o->update_dist = 0xFF;
        p->sound = -1;
        p->unk_52 = 0;
        o->state = 1;
        mp_player_find_by_moby(o, &p->player);
        p->unk_66 = 1;
    }
    player = p->player;
    DECODE_005210A0(decoded, &player->key, a);
    second = &p->origin[1];
    right = &o->matrix[1];
    if ((decoded ^ 1) == 0) player->vtable->set(player, 0x1D, 1, 0, 1);
    if (o->prev_seq == o->cur_seq && (o->anim_flags & 2)) moby_anim_blend_flags(o, 1, 0, 2, 0);
    target = 0;
    vec_rotate_by_matrix_us(&a.v, &mp_twin_gun_muzzle_offset_0_us, o->matrix);
    vec_add_ab(&a.v, &a.v, &o->position);
    p->origin[0] = a.v;
    vec_rotate_by_matrix_us(&b, &mp_twin_gun_muzzle_offset_1_us, o->matrix);
    eight = 8; /* FAKEMATCH: stand-in operand for the constant 8 in the status tests (permuter) */
    vec_add_ab(&b, &b, &o->position);
    p->origin[1] = b;
    direction = &p->direction;
    vec_set_length_us(direction, right, -1.0f);
    if (player->unk_1310) {
        copy_memory_aligned_us(&c.v, p->unk_64 ? second : &p->origin[0], 0x10);
        vec_sub_ab(&p->direction, &player->unk_12B0, &c.v);
        if (player->unk_1250 > 0.8f) {
            sprite_005210A0(player, o, pulse_color_step_us(&player->unk_1338, &player->unk_133C, 1, 150.0f), 0, 0x56, 0.7f);
            target = player->target;
        } else {
            sprite_005210A0(player, o, pulse_color_step_us(&player->unk_1338, &player->unk_133C, 0, 150.0f), 0, 0x56, 0.7f);
            if (vec3_dot_us(direction, right) > 0.0f) vec_set_length_us(direction, player->camera + 0x200, 20.0f);
            else vec_set_length_us(direction, direction, 20.0f);
        }
    } else {
        direction2 = direction; /* FAKEMATCH: second name for direction, read before the store (permuter) */
        p->direction = player->direction;
        vec_set_length_us(direction2, direction, 20.0f);
        target = hero_aim_target_mp(player, p, direction, DEG_TO_RAD(3.0f), DEG_TO_RAD(3.0f), 35.0f, DEG_TO_RAD(45.0f), DEG_TO_RAD(35.0f), 1);
    }
    if (player->unk_1A08) {
        vec_set_length_us(direction, right, -20.0f);
        target = 0;
    }
    if (target) {
        p->target_pos = *(vu0_v4 *)&target->position;
        target_data = moby_damage_record_us(target);
        cb = c.b; /* FAKEMATCH: decode destination taken before the target_data test (permuter) */
        if (target_data) {
            vec_scale_us(&c.v, &target->matrix[2], target_data->aim_height);
            vec_add_ab(&p->target_pos, &p->target_pos, &c.v);
        }
        DECODE_TO_005210A0(decoded, &player->key, c, cb);
        if ((decoded ^ 0x1D) != 0) {
            ratio = (player->unk_1250 - 0.8f) / 0.19999999f;
            if (ratio > 1.0f) ratio = 1.0f;
            else if (ratio < 0.0f) ratio = 0.0f;
            charged = hero_camera_option_active_mp_us(player);
            {
            register s32 col __asm__("$16");
            register void *tpos __asm__("$22");
            register void *arg __asm__("$5");
            if (charged) col = colour_lerp_us(0xFF0FFFFF, 0xFF0F0FFF, ratio);
            else col = 0xFF0F0FFF;
            arg = &p->target_pos;
            tpos = arg;
            /* FAKEMATCH: tpos (not arg) as the argument: arg is already $5, so passing it emits a dead $5 = $5 copy;
             * that one extra insn grows gcse's expression hash table (371 -> 373 buckets) and rotates the spill slots */
            f = vec_distance_us(player->camera, tpos) / 150.0f;
            sprite_005210A0(player, o, col, tpos, 0x26, fabs_asm(0.9f - f * 0.65f));
            }
            if (charged) {
                if (target_data) {
                d = vec_distance_us(p, &p->target_pos);
                vec_scale_us(&c.v, &player->unk_1240, (d / 1.1666667f) * 0.8f);
                vec_add_ab(&p->target_pos, &p->target_pos, &c.v);
            }
                copy_memory_aligned_us(&c.v, p->unk_64 ? second : &p->origin[0], 0x10);
                vec_sub_ba(&p->direction, &p->target_pos, &c.v);
                vec_set_length_us(&p->direction, &p->direction, 20.0f);
                p->target_id = moby_guber_uid(target);
                p->target = target;
            } else {
                if (target_data) {
                d = vec_distance_us(p, &p->target_pos);
                vec_scale_us(&c.v, &player->unk_1240, (d / 1.1666667f) * 0.8f);
                vec_add_ab(&p->target_pos, &p->target_pos, &c.v);
            }
                copy_memory_aligned_us(&c.v, p->unk_64 ? second : &p->origin[0], 0x10);
                vec_sub_ba(&p->direction, &p->target_pos, &c.v);
                vec_set_length_us(&p->direction, &p->direction, 20.0f);
                p->target_id = moby_guber_uid(target);
                p->target = target;
            }
        } else {
            copy_memory_aligned_us(&c.v, p->unk_64 ? second : &p->origin[0], 0x10);
            vec_sub_ba(&p->direction, &p->target_pos, &c.v);
            vec_set_length_us(&p->direction, &p->direction, 20.0f);
            p->target_id = moby_guber_uid(target);
            p->target = target;
        }
    } else {
        p->target = 0;
        p->target_id = 0xFFFFFFFF;
    }
    /* FAKEMATCH: colour (dead here) reused for the status result, a stand-in for a separate local (permuter) */
    colour = gadget_event_take_us(player->unk_1A40, 0, 1, &hit);
    if (((u8)gadget_event_firing_active(player->unk_1A40, 0) && player->unk_470 >= 23) || colour == eight || colour == 4) {
        /* FAKEMATCH: 20 (PAL 17) pinned to $a0 (statement-expression pin), as in retail */
        p->unk_50 = ({ register s32 k __asm__("$4") = 20; k; });
        /* FAKEMATCH: h52 loaded into a $v1 pin (block scope; costs no extra insn) */
        { register s16 t __asm__("$3") = p->unk_52; p->unk_52 = t + 1; }
        /* FAKEMATCH: barrier keeps sh 0x52 before sw 0x6c, so the 0x6c store goes into the bne delay slot */
        __asm__ volatile("");
        p->counter = 0;
        if (colour == eight) {
            hero_fire_anim_start_mp_us(player, -1);
            o->anim_speed = 3.0f;
            if (o->cur_seq != 2) moby_anim_blend_us(o, 2, 0, 0);
            o->anim_speed = 3.0f;
            p->unk_66 = 1;
            p->sound = rumble_start(mp_twin_gun_rumble_us, player->sound);
            other = 0;
            if (hit.target_id != 0xFFFFFFFF) {
                handle = guber_find(hit.target_id);
                if (handle) other = (*(TwinGunObjectVTable **)&handle->vtable)->object(handle);
            }
            copy_memory_aligned_us(&previous, p->unk_64 ? second : &p->origin[0], 0x10);
            p->unk_64 = !p->unk_64;
            if (other) {
                aim.x = hit.point[0]; aim.y = hit.point[1]; aim.z = hit.point[2]; aim.w = 0.0f;
                vec_add_ab(&aim, &aim, &other->position);
                vec_sub_ab(&c.v, &aim, &previous);
                vec_set_length_us(&c.v, &c.v, 1.1666667f);
            } else {
                c.v.x = hit.normal[0]; c.v.y = hit.normal[1]; c.v.z = hit.normal[2]; c.v.w = 0.0f;
                vec_scale_us(&aim, right, -1.0f);
                vec_set_length_us(&c.v, &c.v, 1.0f);
                if (vec3_dot_us(&c.v, &aim) < 0.866f) c.v = aim;
                vec_scale_us(&c.v, &c.v, 1.1666667f);
            }
            moby_play_sound_mp(3, 0, o);
            if (coll_line_us(&o->position, &previous, 0, (void *)({ register TwinGunPlayer *pl __asm__("$3") = p->player; pl->unk_424; }), 0)) {
                vec_sub_ba(&aim, &coll_hit_point_mp_us, &o->position);
                f = vec_length_us(&aim);
                vec_set_length_us(&aim, &aim, f - 0.05f);
                vec_add_ab(&previous, &aim, &o->position);
                vec_set_length_us(&c.v, right, -1.1666667f);
            }
            vehicle_shot_spawn_us(o, player, &previous, &c.v, 0x10001, 1, cfg_005210A0(player, 1)->damage);
            draw_callback_add(muzzle_l39_flash_draw, o);
            mp_twin_gun_muzzle_flash_us(o);
        } else if (colour == 4 && p->unk_66 == 1) {
            moby_play_sound_mp(4, 0, o);
            p->unk_66 = 0;
        }
    } else {
        p->counter++;
        if (player->unk_30C >= 16 && p->counter >= 9) hero_fire_anim_stop_mp(player);
        if (p->counter >= 21) p->unk_66 = 1;
        if (p->unk_50 <= 0) p->unk_52 = 0;
    }
    if (colour != eight || !player->unk_1A07) {
        if (p->sound >= 0) {
            rumble_stop(p->sound, player->sound);
            p->sound = -1;
        }
    }
    if (p->sound > 0 && !rumble_step_active(p->sound - 1, player->sound)) p->sound = -1;
}
/* localdecomp:end func_L39_00520C08 */
