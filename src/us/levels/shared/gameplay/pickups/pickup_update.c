#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_00423528 (src/levels/shared/L40_00423528.c) */
typedef struct Eff_00423528 {
    f32 f0;
    u8 pad4[0x1A];
    u16 f1E;
} Eff_00423528;
typedef struct PickupHeldModel {
    f32 p0[3];
    f32 pad0C;
    f32 p10[3];
    u8 pad1C[0x15];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x62];
    s32 f98;
    u8 pad9C[0x5C];
    f32 fF8;
} PickupHeldModel;
typedef struct Aux_00423528 {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} Aux_00423528;
typedef struct Self_00423528 {
    u8 pad0[0x24];
    Aux_00423528 *f24;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[0x62];
    s32 f98;
} Self_00423528;
typedef struct PickupUpdateVars {
    u8 pad0[0x30];
    f32 f30;
    u8 pad34[0x3C];
    s32 f70;
    s32 f74;
    PickupHeldModel *f78;
    u8 pad7C[8];
    s32 f84;
    s32 f88;
} PickupUpdateVars;

/* localdecomp:start func_L40_00422C58 */
#include "vu0.h"

__asm__(".extern D_L40_002417C0, 16");
__asm__(".extern D_L40_0024145C, 16");
__asm__(".extern D_L40_002412A0, 16");
extern s8 *D_L40_002417C0;
extern s32 mp_map_id_us;
extern s32 *D_L40_002412A0;
extern s32 net_time_us[];

extern s32 moby_state_entered(u8 *);
extern s32 moby_enabled_in_game_mode(u8 *);
extern s32 match_enabled_player_count(void);
extern s32 moby_class_in_group_1aba(u8 *);
extern s32 mp_source_enabled(s32);
extern s32 mp_stat_slot_to_source(s32);
extern void func_003BD360(u8 *);
extern s32 moby_make_guber(u8 *, s32, s32);
extern s32 pickup_item_slot_info(u8 *);
extern s32 item_index_to_pickup_class(s32);
extern void moby_set_class_mp(u8 *, s32);
extern void pickup_drop_to_ground(u8 *);
extern void func_L39_00619A68(u8 *, s32);
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_is_class_1af2(u8 *);
extern void moby_spawn_attached_child(u8 *);
extern void moby_sounds_stop_mp(void *, s32);
extern s32 guber_type7_owned_here(u8 *);
extern u8 *damage_queue_get(u8 *, s32, s32);
extern void pickup_collect_effects(u8 *, s32, void *);
extern u8 *moby_owner_player(s32);
extern s32 func_L40_00421F78_00422C58(u8 *);
extern void moby_send_use_event(u8 *, u8 *);
extern s32 moby_has_attachment(u8 *);
extern s32 moby_is_class_1b0b(u8 *);
extern s32 moby_is_class_1f1e(u8 *);
extern f32 func_00389380(f32, f32);
extern void func_003BF2F8(void *, void *, f32);
extern void func_00389118(void *, void *, void *);
extern void func_00388830(void *, void *, f32);
extern void structure_draw_sparkles(u8 *);
extern u8 *hero_local_get(s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 player_can_collect_pickup(u8 *, u8 *);
extern u8 *guber_find_player(s32);
extern s32 pickup_give_to_player(u8 *, u8 *);
extern void moby_remove_attached(u8 *);


static __inline__ void setf_00423528(Eff_00423528 *e) {
    e->f1E |= 1;
}


void pickup_update(u8 *self) {
    PickupUpdateVars *o;
    u8 *p;
    u8 *q;
    s32 i;
    s32 a;
    s32 b;
    s32 c;
    s32 flag;

    o = *(PickupUpdateVars **)(self + 0x68);
    if ((*(u16 *)(self + 0x34) & 0x80) && mp_map_id_us == 4) {
        return;
    }
    setf_00423528((Eff_00423528 *)&o->f30);
    switch (self[0x20]) {
    case 0:
        if (moby_state_entered(self) != 0) {
            if (moby_enabled_in_game_mode(self) != 0) {
                a = match_enabled_player_count();
                c = moby_class_in_group_1aba(self);
                if (c == 0 || (a != 0 && (a != 1 || mp_source_enabled(1) == 0))) {
                    goto L1C;
                }
            }
            func_003BD360(self);
            return;
        L1C:
            moby_make_guber(self, -1, 1);
            o->f70 = o->f70 * 1000;
            if (c != 0) {
                s32 s20 = 0x1F1E;
                s32 s21;
                s21 = pickup_item_slot_info(self);
                if (match_enabled_player_count() == 1) {
                    for (i = 0; i < 8; i++) {
                        a = mp_stat_slot_to_source(i);
                        if (mp_source_enabled(a) != 0) {
                            s20 = item_index_to_pickup_class(a);
                            break;
                        }
                    }
                }
                if (((D_L40_002417C0[0x199] >> s21) & 1) == 0) {
                    moby_set_class_mp(self, s20);
                }
            }
            pickup_drop_to_ground(self);
            func_L39_00619A68(self, -1);
            self[0xBE] &= 0xE7;
            o->f30 = 0;
            *(u16 *)(self + 0x34) &= 0xEFFF;
        }
        if (o->f84 != 0) {
            moby_set_state(self, 1, -1);
            o->f30 = 1.0f;
            *(u16 *)(self + 0x34) |= 0x1000;
            if (moby_is_class_1af2(self) != 0) {
                moby_spawn_attached_child(self);
            }
        } else {
            *(u16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
            *(s32 *)(self + 0x98) = 0;
            moby_sounds_stop_mp(self, 1);
            moby_set_state(self, 6, -1);
        }
        break;
    case 1:
        if (guber_type7_owned_here(self) == 0) {
            p = damage_queue_get(self, 0x0B030001, 0);
            if (p != 0) {
                if (*(u32 *)(p + 0x24) == 0x2000000) {
                    p = 0;
                }
            }
            self[0xA8] = 0xFF;
            flag = 0;
            q = 0;
            if (p != 0 && *(f32 *)(p + 0x2C) > 0.0f) {
                pickup_collect_effects(self, 0, p);
                moby_set_state(self, 2, -1);
                if (*(s32 *)(p + 0x20) != 0) {
                    q = moby_owner_player(*(s32 *)(p + 0x20));
                    if (q != 0) {
                        flag = q[0x1A14] != 0;
                    }
                }
            }
            if (flag != 0 && func_L40_00421F78_00422C58(self) == 0) {
                moby_send_use_event(self, q);
            }
        }
        break;
    case 2:
        if (moby_state_entered(self) != 0) {
            *(s32 *)(self + 0x98) = 0;
            *(u16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
        }
        *(u16 *)(self + 0x96) += 1;
        if (*(u16 *)(self + 0x96) >= 0x5B) {
            moby_set_state(self, 1, -1);
            *(u16 *)(self + 0x34) &= 0xFFBE;
            ((Self_00423528 *)self)->f34 |= ((Self_00423528 *)self)->f24->f44 & 0x1000;
            ((Self_00423528 *)self)->f98 = ((Self_00423528 *)self)->f24->f10;
        }
        break;
    case 3:
        *(s32 *)(self + 0x98) = 0;
        *(u16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(self, 1);
        moby_set_state(self, 4, -1);
        self[0xA8] = 0xFF;
        break;
    case 4:
        if (moby_has_attachment(self) != 0 || moby_is_class_1b0b(self) != 0 || moby_is_class_1f1e(self) != 0) {
            if (o->f78 != 0) {
                vu0_v4 w;
                vu0_v4 tmp;
                vu0_v4 v;
                tmp = *(vu0_v4 *)(self + 0xE0);
                o->f78->fF8 = func_00389380(o->f78->fF8, 0.07853981853f);
                func_003BF2F8(&w, &tmp, 0.07853981853f);
                v.x = o->f78->p10[0] - o->f78->p0[0] * 0.0009765625f;
                v.y = o->f78->p10[1] - o->f78->p0[1] * 0.0009765625f;
                v.z = o->f78->p10[2] - o->f78->p0[2] * 0.0009765625f;
                func_00389118(&v, &v, &w);
                vec_add_ab(o->f78->p10, self + 0x10, &v);
                func_00388830(&tmp, &tmp, 0.75f);
                vec_add_ba(o->f78->p10, o->f78->p10, &tmp);
            }
        }
        if (o->f78 == 0 || o->f78->f31 != 0) {
            structure_draw_sparkles(self);
        }
        for (a = 0; a < *D_L40_002412A0; a++) {
            u8 *r = hero_local_get(a);
            if (r != 0 && vec_distance_squared(r + 0xA0, self + 0x10) < 4.0f && player_can_collect_pickup(r, self) != 0) {
                if (o->f78 != 0) {
                    o->f78->f34 |= 0x41;
                    o->f78->f34 &= 0xEFFF;
                    o->f78->f98 = 0;
                    moby_sounds_stop_mp(o->f78, 1);
                }
                o->f88 = *(s32 *)r;
                moby_set_state(self, 5, -1);
                return;
            }
        }
        break;
    case 5:
        *(u16 *)(self + 0x96) += 1;
        if (*(u16 *)(self + 0x96) >= 0x5B) {
            u8 *r = guber_find_player(o->f88);
            if (r != 0 && r[0x1A14] != 0 && pickup_give_to_player(self, r) != 0) {
                *(s32 *)(self + 0x98) = 0;
                *(u16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
                moby_sounds_stop_mp(self, 1);
                moby_remove_attached(self);
                o->f74 = net_time_us[0];
                moby_set_state(self, 6, -1);
            } else {
                moby_set_state(self, 4, -1);
            }
        }
        break;
    case 6:
    default:
        break;
    }
}
/* localdecomp:end func_L40_00422C58 */
