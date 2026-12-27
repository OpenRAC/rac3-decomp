#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/enemies/enemy_spawner_spawn_wave.h"
#include "structs/shared_enemies_records.h"
#include "structs/moby.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);


/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern Fn_003B52B0 *enemy_class_vtable_get(s32);

/* localdecomp:start func_L01_003B6B68 */
typedef struct {
    s32 unk_00;
    u8 unk_04[0x24 - 0x4];
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    u8 unk_30[0x68 - 0x30];
    s32 group;
    u8 unk_6C[0xF0 - 0x6C];
    s32 unk_F0[13];
    s32 slot;
} WaveSpawnerVars;
typedef struct {
    u8 unk_00[0x10];
    s32 collision;
    u8 unk_14[0x44 - 0x14];
    u16 unk_44;
} WaveSpawnClass;

typedef void (*Fn_003B6B68)(u8 *, s32);

extern Fn_003B6B68 *enemy_class_vtable_get(s32);
extern u8 *enemy_spawner_pick_point(struct EnemySpawnerRecord *, f32, f32, s32 *);
extern u8 *enemy_spawner_create_moby(u8 *a0, s32 *a1, s32 a2, s32 a3, Fn_003B6B68 *cb);
extern s32 enemy_spawner_add_to_group(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void moby_update_once(void *a, void *b, struct Moby *o);
extern void enemy_spawner_spawn_effect(void *a, char *b, char *c);
extern s32 moby_class_is_500_to_540(s32);
extern void moby_update_bounds(struct Moby *);
extern u8 *moby_array;
extern s32 moby_group_total;
extern u16 *moby_groups[];

/* Returns the moby at an index of the level's moby array. */
static __inline__ u8 *moby_003B6B68(s32 index) {
    return moby_array + (index << 8);
}

/* Spawns up to count mobys of class oclass at free spawn points, grouping them and running a
   first update; first_set_share applies to the first spawn point set and with_effect adds the
   spawn effect. Returns the last group index (255 for none). */
s32 enemy_spawner_spawn_wave(u8 *self, struct EnemySpawnerRecord *pvars, f32 first_set_share, s32 oclass, s32 count, s32 with_effect) {
    WaveSpawnerVars *spawner = (WaveSpawnerVars *)pvars;
    Fn_003B6B68 *iface;
    f32 clearance;
    s32 group;
    s32 i;
    s32 set_index;
    s32 slot;
    u8 *point;
    struct Moby *moby;

    iface = enemy_class_vtable_get(oclass);
    if (iface[1] != 0) {
        clearance = ((f32 (*)(void))iface[1])();
    } else {
        clearance = 0.0f;
    }
    group = 0xFF;
    if (spawner->unk_28 != 0 && spawner->unk_2C != 0) {
        group = spawner->group;
    }
    for (i = 0; i < count; i++) {
        point = enemy_spawner_pick_point(pvars, first_set_share, clearance, &set_index);
        if (point == 0) {
            spawner->unk_24 = 1;
            break;
        }
        if (set_index < 0) {
            slot = spawner->slot;
        } else {
            slot = spawner->unk_F0[set_index];
        }
        moby = (struct Moby *)enemy_spawner_create_moby(self, (s32 *)pvars, (s32)point, oclass, iface);
        if (moby == 0) {
            break;
        }
        if ((spawner->unk_28 != 0 && count >= 2) || slot >= 0) {
            group = enemy_spawner_add_to_group((s32)self, (s32)pvars, (s32)moby, group, slot);
        }
        if (group == 0xFF) {
            moby_update_once(self, pvars, moby);
        }
        if (with_effect != 0) {
            ((void (*)(void *, u8 *, u8 *, s32, s32))enemy_spawner_spawn_effect)(self, pvars, (u8 *)moby, 0, 0);
        }
    }
    if (group != 0xFF) {
        if (moby_class_is_500_to_540(oclass) != 0) {
            u16 *entry;
            for (entry = moby_groups[group]; (group & 0xFF) != 0xFF && group <= moby_group_total && entry != 0 && ((s16)entry[-1] >= 0 || entry == moby_groups[group]); entry++) {
                moby = (struct Moby *)moby_003B6B68(*entry & 0x7FFF);
                if (moby == 0) break;
                moby->mode_flags &= ~0x41;
                moby->mode_flags |= ((WaveSpawnClass *)moby->pclass)->unk_44 & 0x1000;
                moby->collision = ((WaveSpawnClass *)moby->pclass)->collision;
                moby_update_bounds(moby);
            }
        }
        {
            u16 *entry;
            for (entry = moby_groups[group]; (group & 0xFF) != 0xFF && group <= moby_group_total && entry != 0 && ((s16)entry[-1] >= 0 || entry == moby_groups[group]); entry++) {
                moby = (struct Moby *)moby_003B6B68(*entry & 0x7FFF);
                if (moby == 0) break;
                if (moby->state == 0) {
                    moby_update_once(self, pvars, moby);
                }
            }
        }
    }
    spawner->group = group;
    return group;
}
/* localdecomp:end func_L01_003B6B68 */
