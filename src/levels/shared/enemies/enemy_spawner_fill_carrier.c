#include "common.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/enemies/enemy_spawner_fill_carrier.h"
#include "structs/moby.h"
#include "vu0.h"

typedef void (*Fn_003B52B0)(u8 *, s32);


/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern Fn_003B52B0 *enemy_class_vtable_get(s32);

/* localdecomp:start func_L01_003B6EB8 */
typedef struct {
    s32 class_id;
    u8 unk_04[0x78 - 0x4];
    s32 unk_78;
    s32 unk_7C;
    u8 unk_80[0x90 - 0x80];
    s32 unk_90[4];
    s32 unk_A0[4];
    u8 unk_B0[0xD0 - 0xB0];
    s32 unk_D0[4];
    u8 unk_E0[0xF0 - 0xE0];
    s32 unk_F0[4];
} CarrierSpawnerVars;

extern struct Moby *enemy_spawner_create_moby(u8 *a0, s32 *a1, s32 a2, s32 a3, Fn_003B52B0 *cb);
extern s32 enemy_spawner_add_to_group(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void moby_update_once(void *a, void *b, struct Moby *o);
extern u8 *moby_array;
__asm__(".extern D_L01_001E001C_003B6EB8, 16");
extern s32 moby_group_total;
__asm__(".extern D_L01_001E0058_003B6EB8, 16");
extern u16 *moby_groups[];

/* Returns the moby at an index of the level's moby array. */
static __inline__ u8 *moby_003B6EB8(s32 index) {
    return moby_array + (index << 8);
}

/*
 * Spawns up to budget enemies from the four second-set groups, starting with a different group
 * each time, puts each batch in a moby group and records it. Used for carrier deliveries.
 */
void enemy_spawner_fill_carrier(u8 *self, u8 *pvars, s32 budget) {
    CarrierSpawnerVars *spawner = (CarrierSpawnerVars *)pvars;
    Fn_003B52B0 *iface;
    s32 i;
    s32 j;
    s32 quota;
    s32 slot;
    s32 point;
    s32 group;
    struct Moby *moby;
    u16 *entry;

    iface = enemy_class_vtable_get(spawner->class_id);
    for (i = 0; i < 4; i++) {
        spawner->unk_A0[i] = -1;
    }
    for (j = 0; j < 4; j++) {
        i = (j + spawner->unk_7C) % 4;
        if (spawner->unk_D0[i] == -1) continue;
        quota = spawner->unk_90[i];
        if (quota == 0) continue;
        slot = spawner->unk_F0[i];
        group = 0xFF;
        spawner->unk_78 = 1;
        point = 0;
        while (quota != 0 && budget > 0) {
            u16 *p = &moby_groups[spawner->unk_D0[i]][point];
            moby = enemy_spawner_create_moby(self, (s32 *)spawner, (s32)moby_003B6EB8(*p & 0x7FFF), spawner->class_id, iface);
            point++;
            if (moby == 0) break;
            group = enemy_spawner_add_to_group((s32)self, (s32)spawner, (s32)moby, group, slot);
            quota--;
            budget--;
        }
        spawner->unk_78 = 0;
        for (entry = moby_groups[group]; (group & 0xFF) != 0xFF && group <= moby_group_total && entry != 0 && ((s16)entry[-1] >= 0 || entry == moby_groups[group]); entry++) {
            moby = moby_003B6EB8(*entry & 0x7FFF);
            if (moby == 0) break;
            if (moby->state == 0) {
                moby_update_once(self, spawner, moby);
            }
        }
        spawner->unk_A0[i] = group;
    }
    spawner->unk_7C = i + 1;
}
/* localdecomp:end func_L01_003B6EB8 */
