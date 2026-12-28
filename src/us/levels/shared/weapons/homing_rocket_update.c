#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/aquatos_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L12_003D2EB0 */
#include "vu0.h"

extern f32 D_L12_001DEF90_003D2EB0;
__asm__(".extern D_L12_001DEF90_003D2EB0, 4");
extern f32 D_L12_001DEF94_003D2EB0;
__asm__(".extern D_L12_001DEF94_003D2EB0, 4");
extern f32 D_L12_001DEF98_003D2EB0;
__asm__(".extern D_L12_001DEF98_003D2EB0, 4");
extern f32 D_L12_001DEF9C_003D2EB0;
__asm__(".extern D_L12_001DEF9C_003D2EB0, 4");
extern f32 D_L12_001DEFA0_003D2EB0;
__asm__(".extern D_L12_001DEFA0_003D2EB0, 4");
extern f32 homing_rocket_blast_height_us;
__asm__(".extern D_L12_001DEFA4, 4");
extern f32 homing_rocket_blast_height_offset_us;
__asm__(".extern D_L12_001DEFA8, 4");
extern f32 D_L12_001DEFB0_003D2EB0;
__asm__(".extern D_L12_001DEFB0_003D2EB0, 4");
extern f32 D_L12_001DEFC4_003D2EB0;
__asm__(".extern D_L12_001DEFC4_003D2EB0, 4");
extern f32 D_L12_001DEFD0_003D2EB0;
__asm__(".extern D_L12_001DEFD0_003D2EB0, 4");
extern u8 sound_slots_base_us[];
extern struct Hero hero_us;
extern u8 camera_transform_rilgar_us[];
extern u8 *coll_hit_moby_rilgar_us[];
extern u8 *sphere_hit_mobys_rilgar_us[];

extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void homing_rocket_explosion_update_us(u8 *, struct HomingRocketVars *);
extern void homing_rocket_explode_us(u8 *, struct HomingRocketVars *);
extern void homing_rocket_home_us(u8 *, struct HomingRocketVars *);
extern void homing_rocket_trail_us(u8 *, struct HomingRocketVars *, void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 damage_queue_get(void *, s32, s32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(f32, void *, s32, u8 *);
extern s32 timer_tick_us(void *);
extern s32 ball_damage_us(void *, s32, f32, void *, s32);
extern void damage_queue(void *, void *);
extern s32 func_L01_0032FE90_003D2EB0(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);
extern s32 particle_spawn_on_moby(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);

/* Tests the line from one point to another against the world with the moby lists included; a
   class 0x186D moby that is hit and not in state 2 or 5 is put into state 4. Returns the
   collision result. */
static __inline__ s32 hit_003D4B18(u8 *from, vu0_v4 *to, u8 *ignore) {
    s32 hit;
    struct Moby *o2;

    moby_list_coll_on();
    hit = coll_line_us(from, to, 0, ignore, 0);
    if (hit != 0) {
        o2 = coll_hit_moby_rilgar_us[0];
        if (o2 != 0 && o2->oclass == 0x186D) {
            if (o2->state != 2 && o2->state != 5) {
                o2->state = 4;
            }
        }
    }
    moby_list_coll_off();
    return hit;
}

/* Per-frame update of a homing rocket: adjusts its speed toward the value for its state, steers
   it, and explodes it when it hits the world, is damaged or runs out of time, queuing damage on
   everything within the blast radius. */
void homing_rocket_update_us(struct Moby *obj) {
    struct HomingRocketVars *s = obj->pvar;
    vu0_v4 v90;
    vu0_v4 vA0;
    u8 blk[0x30];
    vu0_v4 vE0;
    f32 lim;
    f32 cur;
    f32 nw;
    s32 id;
    s32 id2;
    s32 cnt;
    s32 k;
    s32 hit;
    struct SoundSlot *e;
    struct SoundSlot *e2;
    struct Moby *tgt;

    if (obj->state == 4) {
        id = s->sound;
        if (id != -1) {
            e = sound_slots_base_us + (id << 7);
            if (e->owner == obj && e->state != 0) {
                sound_stop_us(id);
            }
        }
        s->sound = -1;
        homing_rocket_explosion_update_us(obj, s);
        return;
    }
    if (obj->in_view != 0) {
        if (vec_distance_squared(camera_transform_rilgar_us, &obj->position) < 576.0f) {
            moby_ground_probe(obj);
            obj->shadow_range = 0x16;
        }
    }
    if (damage_queue_get(obj, 0x10000, 0) != 0) {
        obj->hit = 0xFF;
        homing_rocket_explode_us(obj, s);
        return;
    }
    id2 = s->sound;
    if (id2 == -1 || (e2 = sound_slots_base_us + (id2 << 7), e2->owner != obj) || e2->state == 0) {
        s->sound = moby_play_sound_us(0, 4, obj);
    }
    if (obj->state == 2) {
        lim = D_L12_001DEFC4_003D2EB0;
    } else if (obj->state == 3) {
        lim = D_L12_001DEFD0_003D2EB0;
    } else {
        lim = D_L12_001DEF90_003D2EB0;
    }
    cur = s->unk_38;
    if (cur < lim) {
        nw = cur + D_L12_001DEF94_003D2EB0;
        s->unk_38 = nw;
        if (lim < nw) {
            s->unk_38 = lim;
        }
    } else if (lim < cur) {
        nw = cur - D_L12_001DEF98_003D2EB0;
        s->unk_38 = nw;
        if (nw < lim) {
            s->unk_38 = lim;
        }
    }
    if (obj->uid & 1) {
        obj->rotation.x = angle_add_us(obj->rotation.x, D_L12_001DEFB0_003D2EB0);
    } else {
        obj->rotation.x = angle_sub_us(obj->rotation.x, D_L12_001DEFB0_003D2EB0);
    }
    homing_rocket_home_us(obj, s);
    vec_add_ba(&v90, &obj->position, s);
    tgt = hero_us.vehicle_moby;
    if (tgt != 0 && tgt->oclass == 0x107E) {
        vec_set_length_us(&vA0, &obj->matrix[0], D_L12_001DEF9C_003D2EB0 * 0.25f);
    } else {
        vec_set_length_us(&vA0, &obj->matrix[0], D_L12_001DEF9C_003D2EB0);
    }
    vec_add_ab(&vA0, &vA0, &v90);
    damage_info_fill(blk, obj->parent, 1, s->damage, s);
    ((struct FireballDamage *)blk)->oclass = obj->oclass;
    blk[0x18] = 3;
    obj->collision = 0;
    hit = hit_003D4B18(&obj->position, &vA0, obj->parent);
    if (hit != 0 ||
        ((u32)(obj->state - 2) >= 2 && coll_sphere_push(D_L12_001DEF9C_003D2EB0, &vA0, 1, obj->parent) != 0) ||
        timer_tick_us(&s->timer_24) != 0) {
        cnt = ball_damage_us(&v90, 0x11, D_L12_001DEFA0_003D2EB0, obj->parent, 0);
        for (k = 0; k < cnt; k++) {
            if (ASIA_ONLY((hero_us.vehicle_moby != 0 && hero_us.vehicle_moby->oclass == 0x107E) ||)
                ((homing_rocket_blast_height_us < fabs_asm(((struct Moby *)sphere_hit_mobys_rilgar_us[k])->position.z - v90.z + homing_rocket_blast_height_offset_us)) == 0)) {
                damage_queue(sphere_hit_mobys_rilgar_us[k], blk);
            }
        }
        tgt = hero_us.vehicle_moby;
        if (tgt != 0 && tgt->oclass == 0x107E) {
            func_L01_0032FE90_003D2EB0(&obj->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.625f, 0.0f, 0.0f, 2.0f,
                              1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_remove_us(obj);
        } else {
            homing_rocket_explode_us(obj, s);
        }
        return;
    }
    obj->collision = obj->pclass->collision;
    if (s->unk_2C == 0) {
        qzero(&vE0);
        vE0.x = -1.2f;
        s->unk_2C = particle_spawn_on_moby(&vE0, obj, 0x7F20407F, -1, 1, -1, 0, obj->draw_dist,
                                               315000.0f, 0.6f, 1.0f, 0, 0);
    }
    homing_rocket_trail_us(obj, s, &v90);
    obj->position = v90;
}
/* localdecomp:end func_L12_003D2EB0 */
