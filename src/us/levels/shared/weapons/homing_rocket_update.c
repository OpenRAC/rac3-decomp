#include "common.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L12_003D4B18 (src/levels/shared/L12_003D4B18.c) */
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
typedef struct {
    u8 pad_0000[0x19E0];
    u8 *target;
} HeroVehicleView;
extern HeroVehicleView hero_us;
extern u8 camera_transform_rilgar_us[];
extern u8 *coll_hit_moby_rilgar_us[];
extern u8 *sphere_hit_mobys_rilgar_us[];

extern void func_0039FB08(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void homing_rocket_explosion_update(u8 *, u8 *);
extern void homing_rocket_explode(u8 *, u8 *);
extern void homing_rocket_home(u8 *, u8 *);
extern void homing_rocket_trail(u8 *, u8 *, void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 damage_queue_get(void *, s32, s32);
extern f32 func_00389380(f32, f32);
extern f32 func_003893C8(f32, f32);
extern void func_00388830(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(f32, void *, s32, u8 *);
extern s32 func_00388398(void *);
extern s32 func_003CF790(void *, s32, f32, void *, s32);
extern void damage_queue(void *, void *);
extern s32 func_L01_0032FE90_003D2EB0(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003BD360(void *);
extern s32 particle_spawn_on_moby(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);

static __inline__ s32 hit_003D4B18(u8 *from, vu0_v4 *to, u8 *ignore) {
    s32 hit;
    u8 *o2;

    moby_list_coll_on();
    hit = func_003CE740(from, to, 0, ignore, 0);
    if (hit != 0) {
        o2 = coll_hit_moby_rilgar_us[0];
        if (o2 != 0 && *(s16 *)(o2 + 0xAA) == 0x186D) {
            if (o2[0x20] != 2 && o2[0x20] != 5) {
                o2[0x20] = 4;
            }
        }
    }
    moby_list_coll_off();
    return hit;
}

void homing_rocket_update(u8 *obj) {
    u8 *s = *(u8 **)(obj + 0x68);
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
    u8 *e;
    u8 *e2;
    u8 *tgt;

    if (obj[0x20] == 4) {
        id = *(s32 *)(s + 0x3C);
        if (id != -1) {
            e = sound_slots_base_us + (id << 7);
            if (*(u8 **)(e + 0xDC) == obj && e[0xD0] != 0) {
                func_0039FB08(id);
            }
        }
        *(s32 *)(s + 0x3C) = -1;
        homing_rocket_explosion_update(obj, s);
        return;
    }
    if (obj[0x31] != 0) {
        if (vec_distance_squared(camera_transform_rilgar_us, obj + 0x10) < 576.0f) {
            moby_ground_probe(obj);
            obj[0x6F] = 0x16;
        }
    }
    if (damage_queue_get(obj, 0x10000, 0) != 0) {
        obj[0xA8] = 0xFF;
        homing_rocket_explode(obj, s);
        return;
    }
    id2 = *(s32 *)(s + 0x3C);
    if (id2 == -1 || (e2 = sound_slots_base_us + (id2 << 7), *(u8 **)(e2 + 0xDC) != obj) || e2[0xD0] == 0) {
        *(s32 *)(s + 0x3C) = func_0039FE80(0, 4, obj);
    }
    if (obj[0x20] == 2) {
        lim = D_L12_001DEFC4_003D2EB0;
    } else if (obj[0x20] == 3) {
        lim = D_L12_001DEFD0_003D2EB0;
    } else {
        lim = D_L12_001DEF90_003D2EB0;
    }
    cur = *(f32 *)(s + 0x38);
    if (cur < lim) {
        nw = cur + D_L12_001DEF94_003D2EB0;
        *(f32 *)(s + 0x38) = nw;
        if (lim < nw) {
            *(f32 *)(s + 0x38) = lim;
        }
    } else if (lim < cur) {
        nw = cur - D_L12_001DEF98_003D2EB0;
        *(f32 *)(s + 0x38) = nw;
        if (nw < lim) {
            *(f32 *)(s + 0x38) = lim;
        }
    }
    if (*(u16 *)(obj + 0xB2) & 1) {
        *(f32 *)(obj + 0xF0) = func_00389380(*(f32 *)(obj + 0xF0), D_L12_001DEFB0_003D2EB0);
    } else {
        *(f32 *)(obj + 0xF0) = func_003893C8(*(f32 *)(obj + 0xF0), D_L12_001DEFB0_003D2EB0);
    }
    homing_rocket_home(obj, s);
    vec_add_ba(&v90, obj + 0x10, s);
    tgt = hero_us.target;
    if (tgt != 0 && *(s16 *)(tgt + 0xAA) == 0x107E) {
        func_00388830(&vA0, obj + 0xC0, D_L12_001DEF9C_003D2EB0 * 0.25f);
    } else {
        func_00388830(&vA0, obj + 0xC0, D_L12_001DEF9C_003D2EB0);
    }
    vec_add_ab(&vA0, &vA0, &v90);
    damage_info_fill(blk, *(u8 **)(obj + 0xB8), 1, *(f32 *)(s + 0x20), s);
    *(u16 *)(blk + 0x1A) = *(u16 *)(obj + 0xAA);
    blk[0x18] = 3;
    *(s32 *)(obj + 0x98) = 0;
    hit = hit_003D4B18(obj + 0x10, &vA0, *(u8 **)(obj + 0xB8));
    if (hit != 0 ||
        ((u32)(obj[0x20] - 2) >= 2 && coll_sphere_push(D_L12_001DEF9C_003D2EB0, &vA0, 1, *(u8 **)(obj + 0xB8)) != 0) ||
        func_00388398(s + 0x24) != 0) {
        cnt = func_003CF790(&v90, 0x11, D_L12_001DEFA0_003D2EB0, *(u8 **)(obj + 0xB8), 0);
        for (k = 0; k < cnt; k++) {
            if (!(homing_rocket_blast_height_us < fabs_asm(*(f32 *)(sphere_hit_mobys_rilgar_us[k] + 0x18) - v90.z + homing_rocket_blast_height_offset_us))) {
                damage_queue(sphere_hit_mobys_rilgar_us[k], blk);
            }
        }
        tgt = hero_us.target;
        if (tgt != 0 && *(s16 *)(tgt + 0xAA) == 0x107E) {
            func_L01_0032FE90_003D2EB0(obj + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.625f, 0.0f, 0.0f, 2.0f,
                              1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_003BD360(obj);
        } else {
            homing_rocket_explode(obj, s);
        }
        return;
    }
    *(s32 *)(obj + 0x98) = *(s32 *)(*(u8 **)(obj + 0x24) + 0x10);
    if (*(s32 *)(s + 0x2C) == 0) {
        qzero(&vE0);
        vE0.x = -1.2f;
        *(s32 *)(s + 0x2C) = particle_spawn_on_moby(&vE0, obj, 0x7F20407F, -1, 1, -1, 0, *(s16 *)(obj + 0x32),
                                               315000.0f, 0.6f, 1.0f, 0, 0);
    }
    homing_rocket_trail(obj, s, &v90);
    *(vu0_q *)(obj + 0x10) = *(vu0_q *)&v90;
}
/* localdecomp:end func_L12_003D2EB0 */
