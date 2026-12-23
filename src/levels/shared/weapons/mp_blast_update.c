#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0051E370 */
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
extern void moby_remove(void *);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern char *entity_slot_data(s32, s32);
extern void mp_blast_effects(void *, void *);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void vec_set_length(void *, void *, f32);
extern void player_moby_lists_coll_on(s32);
extern s32 ball_damage(s32, s32, f32, s32, s32);
extern void player_moby_lists_coll_off(void);
extern u8 *moby_damage_record(void *);
extern s32 moby_damageable(char *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern s32 timer_tick(void *);
extern void draw_callback_add(void *, void *);
extern void mp_blast_draw(void);

extern MpBlastCameraShake mp_game_cameras[];
extern MpBlastPlayerObject *mp_player_objects[8] __attribute__((section(".sdata")));
extern MpBlastWeaponRow mp_weapon_table[];
extern MpBlastMoby *coll_query_moby_list[];
extern f32 D_L39_0024A894;
__asm__(".extern D_L39_0024A894, 4");
extern f32 D_L39_0024A890;
__asm__(".extern D_L39_0024A890, 4");

/* Update of a multiplayer explosion (class 0x108F, probably). On the first tick it spawns the
   debris effects and shakes the owner's camera if in view; for the next 17 ticks it damages
   every moby inside a growing ball that the blast can reach; then it fades and removes itself. */
void mp_blast_update(MpBlastMoby *moby) {
    MpBlastVars *pvars = moby->vars;
    V_0051E370 pos;
    V_0051E370 center;
    V_0051E370 push;
    V_0051E370 ray_start;
    V_0051E370 ray_end;
    MpBlastDamage damage;
    u8 tmp[0x10];
    f32 fade;
    f32 radius;

    if (moby->b20 != 0 && entity_slot_is_held(moby->oclass, pvars->f28) == 0) {
        moby_remove(moby);
        return;
    }

    switch (moby->b20) {
    case 0:
        moby->b20 = 1;
        pvars->f14 = 0x11;
        pvars->f10 = 0.0f;
        pvars->f18 = 0.80000007f;
        pvars->f1C = 0x7F;
        pvars->f24 = 0x6F;
        pvars->f28 = AcquireEntitySlot(moby, 0, tmp);
        entity_slot_data(moby->oclass, pvars->f28);
        pos = moby->pos;
        pos.z += 1.0f;
        mp_blast_effects(moby, &moby->pos);
        if (pvars->f30 != 0) {
            center = pos;
            center.w = 2.0f;
            if (sphere_in_view_mp(&center, 0, 100.0f) != -1) {
                (mp_game_cameras + pvars->f30->pad0[0x24C9])->f20 = 0.45f;
                (mp_game_cameras + pvars->f30->pad0[0x24C9])->f28 = 0x21;
                (mp_game_cameras + pvars->f30->pad0[0x24C9])->f2C = 0;
            }
        }
    case 1: {
        s32 count;
        s32 i;
        MpBlastPlayerObject *player;
        s32 player_id;
        MpBlastWeaponRow *weapon;
        MpBlastWeaponRow *tab;
        MpBlastWeaponRow *q;

        pvars->f24 -= 5;
        if (pvars->f24 < 0) {
            pvars->f24 = 0;
        }
        pvars->f10 += pvars->f18;
        vec_set_length(&center, &pvars->f40, (1.0f - (f32)pvars->f14 / 17.0f) * 10.0f);
        vec_add_ab(&center, &center, &moby->pos);
        radius = (1.0f - (f32)pvars->f14 / 17.0f) * 12.0f + 0.001f;
        player_id = pvars->f30->f2544;
        if (mp_player_objects[player_id] != 0) {
            player_id = mp_player_objects[player_id]->f2548;
        } else {
            player_id = -1;
        }
        player_moby_lists_coll_on(player_id);
        count = ball_damage((s32)&center, 0, radius, (s32)moby, 0);
        player_moby_lists_coll_off();
        {
            for (i = 0; i < count; i++) {
                MpBlastMoby *target;
                tab = mp_weapon_table;
                q = &tab[5];
                if (moby_damage_record(coll_query_moby_list[i]) == 0 && !((coll_query_moby_list[i])->f34 & 0x4000)) {
                    goto next;
                }
                if (((pvars->f30 == 0 || coll_query_moby_list[i] == pvars->f30->f2524) && (coll_query_moby_list[i])->oclass != 0x1068) || (coll_query_moby_list[i])->oclass == 0xA5A) {
                    goto next;
                }
                vec_set_length(&push, &pvars->f40, -1.0f);
                vec_add_ba(&ray_start, &push, &moby->pos);
                vec_add_ab(&ray_end, &push, &coll_query_moby_list[i]->pos);
                if (coll_query_moby_list[i]->oclass == 0x1C57 || coll_query_moby_list[i]->oclass == 0x1A63) {
                    vec_add_ab(&ray_end, &ray_end, &push);
                }
                if (moby_damageable((char *)coll_query_moby_list[i]) == 0 && coll_line(&ray_start, &ray_end, 2, coll_query_moby_list[i], 0) != 0) {
                    goto next;
                }
                target = coll_query_moby_list[i];
                if (target->oclass != 0x1E41 && fabs_asm(moby->pos.z - target->pos.z) > 4.0f) {
                    goto next;
                }
                vec_sub_ab(&push, &target->pos, &moby->pos);
                vec_set_length(&push, &push, 1.0f);
                vec_set_length(&damage, &damage, 1.0f);
                if (hero_weapon_upgraded_mp((u8 *)pvars->f30, 5) != 0) {
                    weapon = &mp_weapon_table[q->b33];
                } else {
                    weapon = &tab[5];
                }
                damage_info_fill(&damage, moby, 0x1030001, weapon->f34, &push);
                damage.v = push;
                damage.f20 = 1;
                damage.v.w = 5627.9248f;
                damage.b18 = 5;
                damage.b19 = 3;
                damage.s1A = (coll_query_moby_list[i])->oclass;
                damage.f28 = pvars->f2C;
                damage_queue(coll_query_moby_list[i], &damage);
            next:;
            }
        }
        if (timer_tick(&pvars->f14) != 0) {
            moby->b20 = 2;
            pvars->f14 = 0x21;
        }
        break;
    }
    case 2:
        pvars->f10 += pvars->f18;
        fade = (f32)pvars->f14 / 40.0f;
        if (timer_tick(&pvars->f14) != 0) {
            if (pvars->f1C != 0) {
                pvars->f1C--;
            } else {
                pvars->f1C = 0;
                moby->b20 = 6;
            }
        } else {
            pvars->f1C = fade * 127.0f;
        }
        break;
    case 6:
        pvars->f10 += pvars->f18;
        moby_remove(moby);
        return;
    }

    D_L39_0024A894 -= 0.04f;
    if (D_L39_0024A890 < -8.0f) {
        D_L39_0024A890 += 8.0f;
    }
    if (D_L39_0024A894 < -8.0f) {
        D_L39_0024A894 += 8.0f;
    }
    draw_callback_add(mp_blast_draw, moby);
}
/* localdecomp:end func_L39_0051E370 */
