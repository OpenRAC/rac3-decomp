#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/shared_moby_records.h"
#include "structs/enemy.h"

#include "vu0.h"
#include "structs/guber.h"
extern f32 coll_sphere_cast(void *, void *, f32, s32, void *);
#include "vu0.h"
#include "structs/guber.h"
extern struct MpHero *mp_player_objects_us[1];
extern void morphed_player_end_mp_us(void *, s32, s32);
extern s32 rand_int_mp_us(s32, s32);
extern f32 rand_range_mp_us(f32, f32);
#include "vu0.h"
#include "structs/guber.h"
#include "structs/moby.h"
#include "structs/moby_types.h"

/* localdecomp:start func_L39_00555C28 */
#include "vu0.h"
#include "structs/guber.h"

extern vu0_q coll_hit_position_mp_us;
extern u8 hero_value_decode_table_us[];
extern f32 game_camera_mp_us[];
extern void hero_clear_weapons_mp(void *);
extern s32 moby_damage_record_us(u8 *);
extern void hero_place_mp_us(void *, void *, void *, s32, s32, s32, s32);
extern void hero_die_mp_us(void *, s32);
extern f32 func_L39_005B25C8_00555C28(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void particle_spawn_growing_mp_us(void *, void *, s32, s32, s32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void particle_spawn_fluttering_scrap_us(void *, void *, s32);
extern void flutter_pieces_spawn_from_moby_us(void *, s32, s32, s32, s32, f32, f32);
extern void moby_1ac_piece_spawn_us(void *, void *, void *);
extern void morphed_player_list_remove(void *);
extern void moby_remove_us(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x9C];
    /* 0x9C */ s32 mp_player_object_index;
} MorphedPlayerEndRecordUnk68;


/* Ends a player's animal form: hands the position back to the hero, restores or ends the hero's
   state according to place_hero, bursts the animal into particles and debris, takes it off the
   list and removes it. The third argument is unused. */
void morphed_player_end_mp_us(void *moby, s32 a1, s32 a2) {
    struct MorphedPlayerEndRecord *a0 = moby;
    vu0_v4 b;
    vu0_v4 a;
    struct MpHero *p;
    s32 i;
    s32 j2;

    p = mp_player_objects_us[((MorphedPlayerEndRecordUnk68 *)a0->pvar)->mp_player_object_index];
    if (p != 0) {
        p->unk_2458 = 0;
        if (p->is_local != 0) {
            b = a0->position;
            a = b;
            a.z += 2.0f;
            b.z -= 0.5f;
            if (coll_sphere_cast(&a, &b, p->radius, 0x80, a0) < 1.0f) {
                *(vu0_q *)&a0->position = coll_hit_position_mp_us;
            }
            p->position = a0->position;
            p->rotation = a0->rotation;
        }
        if (a1 != 0) {
            struct DamageRecord *q;
            hero_clear_weapons_mp(p);
            q = moby_damage_record_us((u8 *)p->body_moby);
            if (q != 0) {
                q->life_state = 1;
            }
            if (p->is_local != 0) {
                p->can_look = 1;
                hero_place_mp_us(p, &a0->position, &a0->rotation, 0, 1, 1, 0);
            }
        } else {
            s16 flag;
            if (p->own_camera != 0 && ((u8 *)p->own_camera)[0x27B] != 0) {
                u8 *q;
                long t;
                s32 x;
                flag = 0;
                q = &p->state;
                t = *q;
                x = 0;
                if (t != 0) {
                    u8 *d;
                    s32 m;
                    s32 k;
                    s32 n = *q;
                    s32 j;
                    m = n + 1;
                    k = ((s32)q - n) & 7;
                    d = (u8 *)&b;
                    for (j = 0; j < 40; j += 5) {
                        *d++ = hero_value_decode_table_us[m + ((k + j) & 7) * 255];
                    }
                    ((u32 *)&b)[0] ^= (u32)q;
                    ((u32 *)&b)[1] ^= ((u32 *)&b)[0];
                    x = ((u32 *)&b)[1];
                }
                if ((x ^ 0x31) == 0) {
                    flag++;
                }
            } else {
                flag = 0;
            }
            if ((u8)flag) {
                hero_die_mp_us(p, 0);
                (((s32 (*)(void *, s32, s32, s32, s32)) ((struct GuberVtable *) p->vtable)->set_state))(p, 0x76, 0, 1, 0);
                if (p->is_local == 0) {
                    p->can_look = 2;
                }
            }
        }
    }

    for (j2 = 0; j2 < 15; j2++) {
        f32 x, y, z;
        x = rand_range_mp_us(0.0f, 0.37f);
        y = func_L39_005B25C8_00555C28();
        z = func_L39_005B25C8_00555C28();
        dir_from_angles_us(&a, x, y, z);
        a.z += rand_range_mp_us(0.35f, 0.6f);
        vec_add_ba(&a, &a, &a0->position);
        x = rand_range_mp_us(0.0025000001f, 0.020000001f);
        y = func_L39_005B25C8_00555C28();
        z = func_L39_005B25C8_00555C28();
        dir_from_angles_us(&b, x, y, z);
        particle_spawn_growing_mp_us(&a, &b, 0x4F7F7F7F, 0x202020, rand_int_mp_us(0x1E, 0x39), 150000.0f);
    }

    for (i = 0; i < 20; i++) {
        f32 r, ang, t, h;
        ang = fast_atan2_us(game_camera_mp_us[0x50] - a0->position.x, game_camera_mp_us[0x51] - a0->position.y);
        rand_range_signed_mp_us(1.0f, 2.0f);
        b.x = a0->position.x + rand_range_signed_mp_us(0.0f, 0.15f);
        b.y = a0->position.y + rand_range_signed_mp_us(0.0f, 0.15f);
        b.z = a0->position.z + rand_range_signed_mp_us(0.0f, 0.15f);
        r = rand_range_mp_us(3.0f, 7.0f);
        t = rand_range_signed_mp_us(0.0f, DEG_TO_RAD(150.0f));
#ifdef VERSION_KR
        h = angle_add_us(ang, t);
        {
            f32 part = fast_cos_us(h) * NTSC_FRAME_TIME;
            a.x = part * r;
            part = fast_sin_us(h) * NTSC_FRAME_TIME;
            part = part * r;
            a.y = part;
        }
#else
        r *= NTSC_FRAME_TIME;
        h = angle_add_us(ang, t);
        a.x = fast_cos_us(h) * r;
        a.y = fast_sin_us(h) * r;
#endif
        a.z = 0.0f;
        a.z = rand_range_mp_us(5.0f, 10.0f) * NTSC_FRAME_TIME;
        particle_spawn_fluttering_scrap_us(&b, &a, 0xAA);
    }

    flutter_pieces_spawn_from_moby_us(a0, 0x4E, 0x4F, 0xA, 1, 1.5f, 1.2f);

    for (i = 0; i < 10; i++) {
        f32 x, y, z, w, v;
        x = rand_range_mp_us(0.0f, 0.35f);
        y = func_L39_005B25C8_00555C28();
        z = func_L39_005B25C8_00555C28();
        dir_from_angles_us(&a, x, y, z);
        a.z += 0.25f;
        vec_add_ba(&a, &a, &a0->position);
        w = rand_range_mp_us(0.050000004f, 0.10000001f);
        v = func_L39_005B25C8_00555C28();
        dir_from_angles_us(&b, w, v, DEG_TO_RAD(70.0f));
        b.z = rand_range_mp_us(3.0f, 5.0f) * NTSC_FRAME_TIME;
        moby_1ac_piece_spawn_us(a0, &a, &b);
    }

    morphed_player_list_remove(a0);
    moby_remove_us(a0);
}
/* localdecomp:end func_L39_00555C28 */
