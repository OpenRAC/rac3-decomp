#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_network_records.h"
#include "structs/enemy.h"

#include "vu0.h"
#include "structs/guber.h"
extern struct MpHero *mp_player_objects_us[8] __attribute__((section(".sdata")));
extern void mp_morph_creature_remove_us(void *, s32, s32);
extern s32 rand_int_mp_us(s32, s32);
extern f32 rand_range_mp_us(f32, f32);
#include "vu0.h"
#include "structs/guber.h"
#include "structs/moby.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_0051D918 */
#include "vu0.h"
#include "structs/guber.h"

extern vu0_q coll_hit_position_mp_us;
extern u8 hero_value_decode_table_us[];
extern s32 D_L39_0024D590_b;
extern struct GameCameraMp game_camera_mp_us;
extern f32 coll_sphere_cast(f32, void *, void *, s32, void *);
extern void hero_clear_weapons_mp(void *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern void hero_place_mp_us(void *, void *, void *, s32, s32, s32, s32);
extern void hero_die_mp_us(void *, s32);
extern f32 func_L39_005B25C8_0051D918(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void particle_spawn_growing_mp_us(void *, void *, s32, s32, s32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern u8 *particle_spawn_pulled_puff_mp_us(void *, void *, s32);
extern void mp_morph_list_remove(void *);
extern void moby_remove_us(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x9C];
    /* 0x9C */ s32 mp_player_object_index;
} MpMorphCreatureRecordUnk68;


/* the 5-step byte decode of an obfuscated u32, as in matched `mp_is_valid_target` */
static __inline__ u32 dec5_0051DD30(u8 *p) {
    union { u8 b[8]; u32 w[2]; } buf;
    u32 a;
    u32 b;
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
    a = buf.w[0] ^ (u32)p;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* from rac2-decomp's func_003320F0 */
void mp_morph_creature_remove_us(void *m0, s32 a1, s32 a2) {
    struct MpMorphCreatureRecord *m = m0;
    struct MpHero *p;
    struct DamageRecord *q;
    s32 i;
    s32 j;
    f32 ra, rb, rc, p1, p2;

    p = mp_player_objects_us[((MpMorphCreatureRecordUnk68 *)m->pvar)->mp_player_object_index];
    if (p != 0) {
        p->unk_2458 = 0;
        if (p->is_local) {
            MpMorphCreatureRemoveView b;
            MpMorphCreatureRemoveView a;
            {
                a.q = *(vu0_q *)&m->position;
                b.q = a.q;
                a.f.z += 2.0f;
                if (coll_sphere_cast(p->radius, &a, &b, 0, m) < 1.0f) {
                    *(vu0_q *)&m->position = coll_hit_position_mp_us;
                }
                p->position = m->position;
                p->rotation = m->rotation;
            }
        }
        if (a1) {
            hero_clear_weapons_mp(p);
            q = moby_damage_record_us(p->body_moby);
            if (q) q->life_state = 1;
            if (p->is_local) {
                p->can_look = 1;
                hero_place_mp_us(p, &m->position, &m->rotation, 0, 1, 1, 0);
            }
        } else {
            u8 ok;
            struct PickupRecord *t = p->own_camera;
            if ((ok = t != 0 ? (t->unk_27B != 0 && (dec5_0051DD30(&p->state) ^ 0x31) == 0) : 0)) {
                p->position = m->position;
                p->rotation = m->rotation;
                hero_die_mp_us(p, 0);
                (((s32 (*)(void *, s32, s32, s32, s32)) ((struct GuberVtable *) p->vtable)->set_state))(p, 0x76, 0, 1, 0);
                if (p->is_local == 0) p->can_look = 2;
            }
        }
    }
    {
        MpMorphCreatureRemoveView b;
        MpMorphCreatureRemoveView a;
        {
            for (i = 0; i < 0x21 - D_L39_0024D590_b; i++) {
                ra = rand_range_mp_us(0.0f, 0.37f);
                rb = func_L39_005B25C8_0051D918();
                rc = func_L39_005B25C8_0051D918();
                dir_from_angles_us(&a, ra, rb, rc);
                a.f.z += rand_range_mp_us(0.35f, 0.6f);
                vec_add_ba(&a, &a, &m->position);
                ra = rand_range_mp_us(0.0016666668f, NTSC_FRAME_TIME);
                rb = func_L39_005B25C8_0051D918();
                rc = func_L39_005B25C8_0051D918();
                dir_from_angles_us(&b, ra, rb, rc);
                particle_spawn_growing_mp_us(&a, &b, 0x4F20507F, 0x102F, rand_int_mp_us(0x1E, 0x39), 150000.0f);
            }
            for (j = 0; j < 0x32 - D_L39_0024D590_b; j++) {
                p1 = fast_atan2_us(game_camera_mp_us.x - m->position.x, game_camera_mp_us.y - m->position.y);
                rand_range_signed_mp_us(1.0f, 2.0f);
                b.f.x = m->position.x + rand_range_signed_mp_us(0.0f, 0.15f);
                b.f.y = m->position.y + rand_range_signed_mp_us(0.0f, 0.15f);
                b.f.z = m->position.z + rand_range_signed_mp_us(0.0f, 0.15f);
                p2 = angle_add_us(p1, rand_range_signed_mp_us(0.0f, -DEG_TO_RAD(90.0f)));
                a.f.x = fast_cos_us(p2) * 0.13333334f;
                a.f.y = fast_sin_us(p2) * 0.13333334f;
                a.f.z = 0.15f;
                particle_spawn_pulled_puff_mp_us(&b.q, &a.q, 0x12C);
            }
        }
    }
    mp_morph_list_remove(m);
    moby_remove_us(m);
}
/* localdecomp:end func_L39_0051D918 */
