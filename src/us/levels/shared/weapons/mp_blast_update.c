#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0051E370 (src/levels/shared/L39_0051E370.c) */
/* localdecomp:start func_L39_0051DF48 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0051E370;

typedef struct {
    u8 pad0[0x2524];
    void *f2524;
    u8 pad2528[0x1C];
    s32 f2544;
} MpBlastOwnerHero;

typedef struct {
    u8 pad0[0x10];
    f32 f10;
    s32 f14;
    f32 f18;
    s32 f1C;
    u8 pad20[4];
    s32 f24;
    s32 f28;
    s32 f2C;
    MpBlastOwnerHero *f30;
    u8 pad34[0xC];
    V_0051E370 f40;
} MpBlastVars;

typedef struct {
    u8 pad0[0x10];
    V_0051E370 pos;
    u8 b20;
    u8 pad21[0x13];
    u16 f34;
    u8 pad36[0x32];
    MpBlastVars *vars;
    u8 pad6C[0x3E];
    s16 oclass;
} MpBlastMoby;

typedef struct {
    V_0051E370 v;
    u8 pad10[8];
    u8 b18;
    u8 b19;
    u16 s1A;
    u8 pad1C[4];
    s32 f20;
    u8 pad24[4];
    s32 f28;
    u8 pad2C[4];
} MpBlastDamage;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    u8 pad30[0x430];
} MpBlastCameraShake;

typedef struct {
    u8 pad0[0x21];
    s8 b33;
    u8 pad22[0x12];
    f32 f34;
    u8 pad38[0x48];
} MpBlastWeaponRow;

typedef struct {
    u8 pad0[0x2548];
    s32 f2548;
} MpBlastPlayerObject;

extern s32 entity_slot_is_held(s32, s32);
extern void func_003BD360(void *);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern char *entity_slot_data(s32, s32);
extern void mp_blast_effects(void *, void *);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void func_00388830(void *, void *, f32);
extern void player_moby_lists_coll_on(s32);
extern s32 func_003CF790(s32, s32, f32, s32, s32);
extern void player_moby_lists_coll_off(void);
extern u8 *func_0037E0B8(void *);
extern s32 moby_damageable(char *);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern s32 func_00388398(void *);
extern void draw_callback_add(void *, void *);
extern void mp_blast_draw(void);

extern MpBlastCameraShake mp_game_cameras_us[];
extern MpBlastPlayerObject *mp_player_objects_us[8] __attribute__((section(".sdata")));
extern MpBlastWeaponRow mp_weapon_table_us[];
extern MpBlastMoby *coll_query_moby_list_us[];
extern f32 D_L39_0024A9A4;
__asm__(".extern D_L39_0024A9A4, 4");
extern f32 mp_twin_gun_muzzle_offset_0;
__asm__(".extern D_L39_0024A9A0, 4");

void mp_blast_update(MpBlastMoby *m) {
    MpBlastVars *v = m->vars;
    V_0051E370 pos;
    V_0051E370 sphere;
    V_0051E370 dir;
    V_0051E370 from;
    V_0051E370 to;
    MpBlastDamage hit;
    u8 tmp[0x10];
    f32 f;
    f32 t;

    if (m->b20 != 0 && entity_slot_is_held(m->oclass, v->f28) == 0) {
        func_003BD360(m);
        return;
    }

    switch (m->b20) {
    case 0:
        m->b20 = 1;
        v->f14 = 0x14;
        v->f10 = 0.0f;
        v->f18 = 0.6666667f;
        v->f1C = 0x7F;
        v->f24 = 0x6F;
        v->f28 = AcquireEntitySlot(m, 0, tmp);
        entity_slot_data(m->oclass, v->f28);
        pos = m->pos;
        pos.z += 1.0f;
        mp_blast_effects(m, &m->pos);
        if (v->f30 != 0) {
            sphere = pos;
            sphere.w = 2.0f;
            if (sphere_in_view_mp(&sphere, 0, 100.0f) != -1) {
                (mp_game_cameras_us + v->f30->pad0[0x24C9])->f20 = 0.45f;
                (mp_game_cameras_us + v->f30->pad0[0x24C9])->f28 = 0x28;
                (mp_game_cameras_us + v->f30->pad0[0x24C9])->f2C = 0;
            }
        }
    case 1: {
        s32 n;
        s32 i;
        MpBlastPlayerObject *pl;
        s32 arg;
        MpBlastWeaponRow *e;
        MpBlastWeaponRow *tab;
        MpBlastWeaponRow *q;

        v->f24 -= 5;
        if (v->f24 < 0) {
            v->f24 = 0;
        }
        v->f10 += v->f18;
        func_00388830(&sphere, &v->f40, (1.0f - (f32)v->f14 / 20.0f) * 10.0f);
        vec_add_ab(&sphere, &sphere, &m->pos);
        t = (1.0f - (f32)v->f14 / 20.0f) * 12.0f + 0.001f;
        arg = v->f30->f2544;
        if (mp_player_objects_us[arg] != 0) {
            arg = mp_player_objects_us[arg]->f2548;
        } else {
            arg = -1;
        }
        player_moby_lists_coll_on(arg);
        n = func_003CF790((s32)&sphere, 0, t, (s32)m, 0);
        player_moby_lists_coll_off();
        {
            for (i = 0; i < n; i++) {
                MpBlastMoby *o;
                tab = mp_weapon_table_us;
                q = &tab[5];
                if (func_0037E0B8(coll_query_moby_list_us[i]) == 0 && !((coll_query_moby_list_us[i])->f34 & 0x4000)) {
                    goto next;
                }
                if (((v->f30 == 0 || coll_query_moby_list_us[i] == v->f30->f2524) && (coll_query_moby_list_us[i])->oclass != 0x1068) || (coll_query_moby_list_us[i])->oclass == 0xA5A) {
                    goto next;
                }
                func_00388830(&dir, &v->f40, -1.0f);
                vec_add_ba(&from, &dir, &m->pos);
                vec_add_ab(&to, &dir, &coll_query_moby_list_us[i]->pos);
                if (coll_query_moby_list_us[i]->oclass == 0x1C57 || coll_query_moby_list_us[i]->oclass == 0x1A63) {
                    vec_add_ab(&to, &to, &dir);
                }
                if (moby_damageable((char *)coll_query_moby_list_us[i]) == 0 && func_003CE740(&from, &to, 2, coll_query_moby_list_us[i], 0) != 0) {
                    goto next;
                }
                o = coll_query_moby_list_us[i];
                if (o->oclass != 0x1E41 && fabs_asm(m->pos.z - o->pos.z) > 4.0f) {
                    goto next;
                }
                vec_sub_ab(&dir, &o->pos, &m->pos);
                func_00388830(&dir, &dir, 1.0f);
                func_00388830(&hit, &hit, 1.0f);
                if (hero_weapon_upgraded_mp((u8 *)v->f30, 5) != 0) {
                    e = &mp_weapon_table_us[q->b33];
                } else {
                    e = &tab[5];
                }
                damage_info_fill(&hit, m, 0x1030001, e->f34, &dir);
                hit.v = dir;
                hit.f20 = 1;
                hit.v.w = 5627.9248f;
                hit.b18 = 5;
                hit.b19 = 3;
                hit.s1A = (coll_query_moby_list_us[i])->oclass;
                hit.f28 = v->f2C;
                damage_queue(coll_query_moby_list_us[i], &hit);
            next:;
            }
        }
        if (func_00388398(&v->f14) != 0) {
            m->b20 = 2;
            v->f14 = 0x28;
        }
        break;
    }
    case 2:
        v->f10 += v->f18;
        f = (f32)v->f14 / 40.0f;
        if (func_00388398(&v->f14) != 0) {
            if (v->f1C != 0) {
                v->f1C--;
            } else {
                v->f1C = 0;
                m->b20 = 6;
            }
        } else {
            v->f1C = f * 127.0f;
        }
        break;
    case 6:
        v->f10 += v->f18;
        func_003BD360(m);
        return;
    }

    D_L39_0024A9A4 -= 0.04f;
    if (mp_twin_gun_muzzle_offset_0 < -8.0f) {
        mp_twin_gun_muzzle_offset_0 += 8.0f;
    }
    if (D_L39_0024A9A4 < -8.0f) {
        D_L39_0024A9A4 += 8.0f;
    }
    draw_callback_add(mp_blast_draw, m);
}
/* localdecomp:end func_L39_0051DF48 */
