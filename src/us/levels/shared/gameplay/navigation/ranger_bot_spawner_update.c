#include "names/us/levels/level_41.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L41_00414A10 (src/levels/shared/L41_00414A10.c). */
#include "common.h"

/* localdecomp:start func_L41_00414160 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00414A10;

typedef struct {
    u8 pad0[0x70];
    s32 x70[5];
    u8 pad84_[0x84 - 0x84];
    s32 x84;
    u8 pad88[0x90 - 0x88];
    s32 x90;
    u8 pad94[0x98 - 0x94];
    s32 x98;
    u8 pad9C[0xA0 - 0x9C];
    s32 xA0;
    s32 xA4[5];
    u8 padB8[0xBC - 0xB8];
    s32 xBC;
} RangerBotSpawnerVars;

typedef struct {
    u8 pad0[0x10];
    V_00414A10 x10;
    u8 x20;
    u8 pad21[0x30 - 0x21];
    u8 x30;
    u8 pad31[0x68 - 0x31];
    RangerBotSpawnerVars *x68;
} RangerBotSpawnerMoby;

typedef struct {
    u8 pad[0x100];
} RangerBotSpawnMoby;

typedef struct {
    u8 pad[0x168];
    u8 b168;
} RangerBotHostView;

extern void net_class_register(s32, void *, void *, void *);
extern void squad_bot_update_us(void);
extern void ranger_bot_net_think(void);
extern void squad_bot_net_create(void);
extern void func_L39_00619A68(RangerBotSpawnMoby *, s32);
extern s32 func_003CF790(void *, s32, f32, s32, void *);
extern void func_00388398(s32 *);
extern void unit_ref_refresh(s32 *, s32 *);
extern s32 squad_slots_all_empty(RangerBotSpawnerVars *);
extern s32 unit_matches_team_slot(RangerBotSpawnerMoby *);
extern void ranger_bot_squad_send_create(V_00414A10 *, s32, s32, s32 *, s32, s32, s32);
extern s16 *moby_groups_l41_us[];
extern s32 moby_group_total_l41_us;
extern RangerBotSpawnMoby *moby_array_base_l41_us;
extern s32 D_L41_0025BC58 __attribute__((section(".data")));
extern RangerBotHostView mp_network_state_us;

void ranger_bot_spawner_update(RangerBotSpawnerMoby *a) {
    RangerBotSpawnerVars *p;
    s32 i;
    s16 *s;
    RangerBotSpawnMoby *m;
    V_00414A10 tmp;

    a->x30 = 0xFF;
    p = a->x68;
    if (a->x20 == 0) {
        for (i = 0; i < 5; i++) {
            p->x70[i] = 0;
            p->xA4[i] = 0;
            net_class_register(0x109D, squad_bot_update_us, ranger_bot_net_think, squad_bot_net_create);
        }
        s = moby_groups_l41_us[p->xBC];
        while ((p->xBC & 0xFF) != 0xFF && p->xBC <= moby_group_total_l41_us && s != 0
               && (s[-1] >= 0 || s == moby_groups_l41_us[p->xBC])) {
            m = &moby_array_base_l41_us[*s & 0x7FFF];
            if (m == 0) break;
            func_L39_00619A68(m, -1);
            s++;
        }
        if (p->x84 <= 0) {
            p->x84 = 30;
        }
        if (func_003CF790(&a->x10, 1, 3.0f, 0, 0)) {
            p->x98 = D_L41_0025BC58;
        }
        a->x20 = 1;
    }
    if (mp_network_state_us.b168 != 0) {
        for (i = 0; i < 5; i++) {
            unit_ref_refresh(&p->xA4[i], &p->x70[i]);
        }
        if (squad_slots_all_empty(p)) {
            func_00388398(&p->x90);
        }
        if (p->x90 > 0) return;
        if (!unit_matches_team_slot(a)) return;
        if (func_003CF790(&a->x10, 1, 3.0f, p->x98, 0)) return;
        tmp = a->x10;
        ranger_bot_squad_send_create(&tmp, p->xBC, -1, p->x70, -1, p->xA0, -1);
    }
    p->x90 = (s32)((f32)p->x84 * 60.0f);
}
/* localdecomp:end func_L41_00414160 */
