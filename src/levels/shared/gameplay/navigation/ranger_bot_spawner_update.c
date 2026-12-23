#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_41.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L41_00414A10 */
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
extern void squad_bot_update(void);
extern void ranger_bot_net_think(void);
extern void squad_bot_net_create(void);
extern void func_L39_0061C1E0(RangerBotSpawnMoby *, s32);
extern s32 ball_damage(void *, s32, f32, s32, void *);
extern void timer_tick(s32 *);
extern void unit_ref_refresh(s32 *, s32 *);
extern s32 squad_slots_all_empty(RangerBotSpawnerVars *);
extern s32 unit_matches_team_slot(RangerBotSpawnerMoby *);
extern void ranger_bot_squad_send_create(V_00414A10 *, s32, s32, s32 *, s32, s32, s32);
extern s16 *moby_groups[];
extern s32 moby_group_total;
extern RangerBotSpawnMoby *moby_array;
extern s32 D_L41_0025BAD8 __attribute__((section(".data")));
extern RangerBotHostView mp_network_state;

/* ranger_bot_spawner_update: update of the squad spawner moby (class 0x109D squads): the first frame registers the unit class callbacks (net_class_register, with ranger_bot_net_think) for each of the 5 slots, puts the spawn mobys of its group into the autoaim table and sets the respawn delay (+0x84, default 30 s).
 * On the host it runs the slot timers, and when a squad is dead, the delay (+0x90) is over and no player is within 3 of the spawner it sends a new squad (ranger_bot_squad_send_create); the delay restarts at the seconds x 50 frames.
 * @param moby the spawner */
void ranger_bot_spawner_update(RangerBotSpawnerMoby *moby) {
    RangerBotSpawnerVars *vars;
    s32 i;
    s16 *s;
    RangerBotSpawnMoby *m;
    V_00414A10 tmp;

    moby->x30 = 0xFF;
    vars = moby->x68;
    if (moby->x20 == 0) {
        for (i = 0; i < 5; i++) {
            vars->x70[i] = 0;
            vars->xA4[i] = 0;
            net_class_register(0x109D, squad_bot_update, ranger_bot_net_think, squad_bot_net_create);
        }
        s = moby_groups[vars->xBC];
        while ((vars->xBC & 0xFF) != 0xFF && vars->xBC <= moby_group_total && s != 0
               && (s[-1] >= 0 || s == moby_groups[vars->xBC])) {
            m = &moby_array[*s & 0x7FFF];
            if (m == 0) break;
            func_L39_0061C1E0(m, -1);
            s++;
        }
        if (vars->x84 <= 0) {
            vars->x84 = 30;
        }
        if (ball_damage(&moby->x10, 1, 3.0f, 0, 0)) {
            vars->x98 = D_L41_0025BAD8;
        }
        moby->x20 = 1;
    }
    if (mp_network_state.b168 != 0) {
        for (i = 0; i < 5; i++) {
            unit_ref_refresh(&vars->xA4[i], &vars->x70[i]);
        }
        if (squad_slots_all_empty(vars)) {
            timer_tick(&vars->x90);
        }
        if (vars->x90 > 0) return;
        if (!unit_matches_team_slot(moby)) return;
        if (ball_damage(&moby->x10, 1, 3.0f, vars->x98, 0)) return;
        tmp = moby->x10;
        ranger_bot_squad_send_create(&tmp, vars->xBC, -1, vars->x70, -1, vars->xA0, -1);
    }
    vars->x90 = (s32)((f32)vars->x84 * 50.0f);
}
/* localdecomp:end func_L41_00414A10 */
