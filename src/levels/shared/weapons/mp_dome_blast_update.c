#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t v0, v1, v2;
    u128_t matrix[3];
} DomeBlastOrientation;

typedef struct __attribute__((packed)) { s32 values[2]; } Pair;

/* localdecomp:start func_L39_0051F740 */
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
extern MpDomeBlastCameraShake mp_game_cameras[];
extern u8 *mp_player_objects[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20, 32");
extern u8 *coll_query_moby_list[];
extern MpDomeBlastWeaponRow mp_weapon_table[];
extern s32 entity_slot_is_held(s32, s32);
extern void moby_remove(char *);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern char *entity_slot_data(s32, s32);
extern void mp_dome_blast_effects(void *, void *);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void player_moby_lists_coll_on(s32);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern void player_moby_lists_coll_off(void);
extern u8 *moby_damage_record(void *);
extern void vec_set_length(void *, void *, f32);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern s32 timer_tick(void *);
extern void draw_callback_add(void *, void *);
extern void mp_dome_blast_draw(char *);

/* Update of the second kind of multiplayer explosion (class 0x1091): as `mp_blast_update`, but
   with half the damage radius and no line-of-sight test, and it draws its shock dome. */
void mp_dome_blast_update(char *moby)
{
    vu0_v4 center;
    vu0_v4 tmp;
    MpDomeBlastDamage damage;
    u8 local[16];
    MpDomeBlastVars *pvars = *(MpDomeBlastVars **)(moby + 0x68);
    f32 fade;
    f32 radius;
    f32 time_left;
    s32 count;
    s32 player_id;
    s32 i;
    char *position;
    u8 *player;
    MpDomeBlastWeaponRow *weapon;

    if (*(u8 *)(moby + 0x20) != 0 &&
        entity_slot_is_held(*(s16 *)(moby + 0xAA), pvars->i28) == 0) {
        moby_remove(moby);
        return;
    }
    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        *(u8 *)(moby + 0x20) = 1;
        pvars->f10 = 0.0f;
        pvars->i14 = 0x11;
        pvars->f18 = 0.80000007f;
        pvars->i1C = 0x7F;
        pvars->i24 = 0x6F;
        pvars->i28 = AcquireEntitySlot(moby, 0, local);
        entity_slot_data(*(s16 *)(moby + 0xAA), pvars->i28);
        center = *(vu0_v4 *)(moby + 0x10);
        center.z += 1.0f;
        mp_dome_blast_effects(moby, moby + 0x10);
        if (pvars->p30 != 0) {
            tmp = center;
            tmp.w = 2.0f;
            if (sphere_in_view_mp(&tmp, 0, 100.0f) != -1) {
                (mp_game_cameras + (pvars->p30)[0x24C9])->f20 = 0.45f;
                (mp_game_cameras + (pvars->p30)[0x24C9])->w28 = 0x21;
                (mp_game_cameras + (pvars->p30)[0x24C9])->w2C = 0;
            }
        }
    case 1:
        pvars->i24 -= 5;
        if (pvars->i24 < 0)
            pvars->i24 = 0;
        position = moby + 0x10;
        time_left = (f32)pvars->i14 / 17.0f;
        pvars->f10 += pvars->f18;
        radius = (1.0f - time_left) * 6.0f + 0.001f;
        player_id = *(s32 *)(pvars->p30 + 0x2544);
        player = mp_player_objects[player_id];
        player_id = player != 0 ? *(s32 *)(player + 0x2548) : -1;
        player_moby_lists_coll_on(player_id);
        count = ball_damage(position, 0, moby, 0, radius);
        player_moby_lists_coll_off();
        for (i = 0; i < count; i++) {
            MpDomeBlastWeaponRow *tab = mp_weapon_table;
            MpDomeBlastWeaponRow *def = &mp_weapon_table[5];

            if (moby_damage_record(coll_query_moby_list[i]) == 0 && (*(u16 *)(coll_query_moby_list[i] + 0x34) & 0x4000) == 0)
                continue;
            if (pvars->p30 == 0 || coll_query_moby_list[i] == *(u8 **)(pvars->p30 + 0x2524)) {
                if (*(s16 *)(coll_query_moby_list[i] + 0xAA) != 0x1068)
                    continue;
            }
            if (*(s16 *)(coll_query_moby_list[i] + 0xAA) == 0xA5A)
                continue;
            vec_sub_ba(&tmp, coll_query_moby_list[i] + 0x10, moby + 0x10);
            vec_set_length(&tmp, &tmp, 1.0f);
            vec_set_length(&damage, &damage, 1.0f);
            if (hero_weapon_upgraded_mp(pvars->p30, 5) != 0)
                weapon = &mp_weapon_table[def->x21];
            else
                weapon = &tab[5];
            damage_info_fill(&damage, moby, 0x1030001, weapon->f34, &tmp);
            damage.v = tmp;
            damage.w20 = 1;
            damage.v.w = 5627.925f;
            damage.b18 = 5;
            damage.b19 = 3;
            damage.h1A = *(u16 *)(coll_query_moby_list[i] + 0xAA);
            damage.w28 = pvars->i2C;
            damage_queue(coll_query_moby_list[i], &damage);
        }
        if (timer_tick(&pvars->i14) != 0) {
            *(u8 *)(moby + 0x20) = 2;
            pvars->i14 = 0x21;
        }
        break;
    case 2:
        pvars->f10 += pvars->f18;
        fade = (f32)pvars->i14 / 40.0f;
        if (timer_tick(&pvars->i14) != 0) {
            if (pvars->i1C != 0) {
                pvars->i1C -= 1;
            } else {
                pvars->i1C = 0;
                *(u8 *)(moby + 0x20) = 6;
            }
        } else {
            pvars->i1C = (s32)(fade * 127.0f);
        }
        break;
    case 6:
        pvars->f10 += pvars->f18;
        moby_remove(moby);
        return;
    }
    draw_callback_add(mp_dome_blast_draw, moby);
}
/* localdecomp:end func_L39_0051F740 */
