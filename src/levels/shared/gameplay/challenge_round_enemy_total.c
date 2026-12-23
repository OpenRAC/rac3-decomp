#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/gameplay/challenge_round_enemy_total.h"

typedef struct {
    u8 pad[0x34];
    u16 h34;
    u8 pad36[0x32];
    s32 *w68;
} MissionResultMoby;
typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x1C - 0x14];
    s32 w1C;
    u8 pad20[0x30 - 0x20];
    s32 w30;
} EnemySpawnerCounts;
typedef struct {
    u8 pad0[0x68];
    EnemySpawnerCounts *p68;
} EnemySpawnerMoby;
typedef int u128_3B5048 __attribute__((mode(TI)));
typedef struct { u8 p0[0x10]; s32 w10; u8 p14[0x30]; u16 h44; } PoolMobyClass;
typedef struct { u8 p0[0x81]; u8 b81; u16 h82; } PoolMobySourceVars;
typedef struct {
    u8 p0[0x10]; u128_3B5048 pos; u8 b20; u8 b21; u8 p22[2]; PoolMobyClass *w24; u8 p28[8];
    u8 b30; u8 b31; u16 h32; u16 h34; u8 p36[0x32]; PoolMobySourceVars *w68; u8 p6C[0x13]; u8 b7F; u8 p80[0x15]; u8 b95;
    u8 p96[2]; s32 w98; u8 p9C[0x24]; u8 vC0[0x30]; u128_3B5048 vF0;
} PoolMoby;
typedef struct { f32 f0; s16 h4; } PoolMobyHealth;
typedef struct { s16 h0; s16 h2; u8 b4; u8 b5; u8 b6; u8 p7[0x13]; u8 b1A; u8 p1B[0x1D]; s16 h38; } PoolMobyTint;
typedef struct { u8 p0[8]; void *w8; } E_3B5048;
typedef struct UpdatableMoby {
    u8 pad[0x24];
    s32 w24;
    u8 pad28[0x3C];
    void (*fn64)(struct UpdatableMoby *);
} UpdatableMoby;
typedef void (*Fn_003B52B0)(u8 *, s32);

extern void moby_set_state(s32, s32, s32);
extern u8 *moby_array;
extern void challenge_round_release_carriers(u8 *a0);
extern u8 *challenge_next_round(u8 *a0);
extern u8 *level_cuboids_l01[];
extern void hero_teleport(u8 *, u8 *, s32, s32);
extern void camera_fixed_reset(s32);
extern s32 challenge_round_enemy_total(u8 *);

/* declared by functions of L01_003B2F80.c, which this file was cut from */
extern s32 enemy_spawner_counts_for_loss(u8 *);

/* localdecomp:start func_L01_003B3548 */
extern u8 *moby_array_003B3548;
__asm__(".extern D_L01_001E001C_003B3548, 16");
extern s32 moby_group_total;
extern s16 *moby_groups[];
extern u8 moby_class_slots_l01[];
extern s16 moby_class_slot_ids[];
extern u8 *moby_class_table[];
extern s32 enemy_spawner_counts_for_loss(u8 *a0);
extern s32 enemy_spawner_total_enemies(EnemySpawnerMoby *a0);

/* Totals `enemy_spawner_total_enemies` over the round's group members that are not failure members and whose
   spawned class is of kind 5 or 0x194C. */
s32 challenge_round_enemy_total(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 total = 0;
    s16 *member;
    if (*(s32 *)(vars + 0xC) != -1) {
        for (member = moby_groups[*(s32 *)(vars + 0xC)];
             (*(s32 *)(vars + 0xC) & 0xFF) != 0xFF && *(s32 *)(vars + 0xC) <= moby_group_total && member != 0 && (member[-1] >= 0 || member == moby_groups[*(s32 *)(vars + 0xC)]);
             member++) {
            u8 *member_moby = moby_array_003B3548 + ((*(u16 *)member & 0x7FFF) << 8);
            s32 spawn_class;
            u8 class_slot;
            if (member_moby == 0) break;
            spawn_class = **(s32 **)(member_moby + 0x68);
            class_slot = moby_class_slots_l01[spawn_class];
            if (moby_class_slot_ids[class_slot] != spawn_class ? spawn_class != 0x194C : moby_class_table[class_slot][0x46] != 5) continue;
            if (enemy_spawner_counts_for_loss(member_moby) == 0) total += enemy_spawner_total_enemies((EnemySpawnerMoby *)member_moby);
        }
    }
    return total;
}
/* localdecomp:end func_L01_003B3548 */
