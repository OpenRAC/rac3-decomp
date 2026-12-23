#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0051F740 (src/levels/shared/L39_0051F740.c) */
/* localdecomp:start func_L39_0051F2D8 */
#include "vu0.h"
typedef struct {
    u8 pad[0x10];
    f32 f10;
    s32 i14;
    f32 f18;
    s32 i1C;
    s32 i20;
    s32 i24;
    s32 i28;
    s32 i2C;
    u8 *p30;
} MpDomeBlastVars;
typedef struct {
    vu0_v4 v;
    s32 x10, x14;
    u8 b18;
    u8 b19;
    u16 h1A;
    s32 x1C;
    s32 w20;
    s32 x24;
    s32 w28;
    s32 x2C;
} MpDomeBlastDamage;
typedef struct {
    u8 pad[0x20];
    f32 f20;
    s32 x24;
    s32 w28;
    s32 w2C;
    u8 pad2[0x460 - 0x30];
} MpDomeBlastCameraShake;
typedef struct {
    u8 pad[0x21];
    s8 x21;
    u8 pad22[0x34 - 0x22];
    f32 f34;
    u8 pad2[0x80 - 0x38];
} MpDomeBlastWeaponRow;
extern MpDomeBlastCameraShake mp_game_cameras_us[];
extern u8 *mp_player_objects_us[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CF20, 32");
extern u8 *coll_query_moby_list_us[];
extern MpDomeBlastWeaponRow mp_weapon_table_us[];
extern s32 entity_slot_is_held(s32, s32);
extern void func_003BD360(char *);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern char *entity_slot_data(s32, s32);
extern void mp_dome_blast_effects(void *, void *);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void player_moby_lists_coll_on(s32);
extern s32 func_003CF790(void *, s32, void *, s32, f32);
extern void player_moby_lists_coll_off(void);
extern u8 *func_0037E0B8(void *);
extern void func_00388830(void *, void *, f32);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern s32 func_00388398(void *);
extern void draw_callback_add(void *, void *);
extern void mp_dome_blast_draw(char *);

void mp_dome_blast_update(char *obj)
{
    vu0_v4 pos;
    vu0_v4 t;
    MpDomeBlastDamage dmg;
    u8 local[16];
    MpDomeBlastVars *data = *(MpDomeBlastVars **)(obj + 0x68);
    f32 f;
    f32 k;
    f32 g;
    s32 n;
    s32 id;
    s32 i;
    char *at;
    u8 *p;
    MpDomeBlastWeaponRow *e;

    if (*(u8 *)(obj + 0x20) != 0 &&
        entity_slot_is_held(*(s16 *)(obj + 0xAA), data->i28) == 0) {
        func_003BD360(obj);
        return;
    }
    switch (*(u8 *)(obj + 0x20)) {
    case 0:
        *(u8 *)(obj + 0x20) = 1;
        data->f10 = 0.0f;
        data->i14 = 0x14;
        data->f18 = 0.6666667f;
        data->i1C = 0x7F;
        data->i24 = 0x6F;
        data->i28 = AcquireEntitySlot(obj, 0, local);
        entity_slot_data(*(s16 *)(obj + 0xAA), data->i28);
        pos = *(vu0_v4 *)(obj + 0x10);
        pos.z += 1.0f;
        mp_dome_blast_effects(obj, obj + 0x10);
        if (data->p30 != 0) {
            t = pos;
            t.w = 2.0f;
            if (sphere_in_view_mp(&t, 0, 100.0f) != -1) {
                (mp_game_cameras_us + (data->p30)[0x24C9])->f20 = 0.45f;
                (mp_game_cameras_us + (data->p30)[0x24C9])->w28 = 0x28;
                (mp_game_cameras_us + (data->p30)[0x24C9])->w2C = 0;
            }
        }
    case 1:
        data->i24 -= 5;
        if (data->i24 < 0)
            data->i24 = 0;
        at = obj + 0x10;
        g = (f32)data->i14 / 20.0f;
        data->f10 += data->f18;
        k = (1.0f - g) * 6.0f + 0.001f;
        id = *(s32 *)(data->p30 + 0x2544);
        p = mp_player_objects_us[id];
        id = p != 0 ? *(s32 *)(p + 0x2548) : -1;
        player_moby_lists_coll_on(id);
        n = func_003CF790(at, 0, obj, 0, k);
        player_moby_lists_coll_off();
        for (i = 0; i < n; i++) {
            MpDomeBlastWeaponRow *tab = mp_weapon_table_us;
            MpDomeBlastWeaponRow *def = &mp_weapon_table_us[5];

            if (func_0037E0B8(coll_query_moby_list_us[i]) == 0 && (*(u16 *)(coll_query_moby_list_us[i] + 0x34) & 0x4000) == 0)
                continue;
            if (data->p30 == 0 || coll_query_moby_list_us[i] == *(u8 **)(data->p30 + 0x2524)) {
                if (*(s16 *)(coll_query_moby_list_us[i] + 0xAA) != 0x1068)
                    continue;
            }
            if (*(s16 *)(coll_query_moby_list_us[i] + 0xAA) == 0xA5A)
                continue;
            vec_sub_ba(&t, coll_query_moby_list_us[i] + 0x10, obj + 0x10);
            func_00388830(&t, &t, 1.0f);
            func_00388830(&dmg, &dmg, 1.0f);
            if (hero_weapon_upgraded_mp(data->p30, 5) != 0)
                e = &mp_weapon_table_us[def->x21];
            else
                e = &tab[5];
            damage_info_fill(&dmg, obj, 0x1030001, e->f34, &t);
            dmg.v = t;
            dmg.w20 = 1;
            dmg.v.w = 5627.925f;
            dmg.b18 = 5;
            dmg.b19 = 3;
            dmg.h1A = *(u16 *)(coll_query_moby_list_us[i] + 0xAA);
            dmg.w28 = data->i2C;
            damage_queue(coll_query_moby_list_us[i], &dmg);
        }
        if (func_00388398(&data->i14) != 0) {
            *(u8 *)(obj + 0x20) = 2;
            data->i14 = 0x28;
        }
        break;
    case 2:
        data->f10 += data->f18;
        f = (f32)data->i14 / 40.0f;
        if (func_00388398(&data->i14) != 0) {
            if (data->i1C != 0) {
                data->i1C -= 1;
            } else {
                data->i1C = 0;
                *(u8 *)(obj + 0x20) = 6;
            }
        } else {
            data->i1C = (s32)(f * 127.0f);
        }
        break;
    case 6:
        data->f10 += data->f18;
        func_003BD360(obj);
        return;
    }
    draw_callback_add(mp_dome_blast_draw, obj);
}
/* localdecomp:end func_L39_0051F2D8 */
