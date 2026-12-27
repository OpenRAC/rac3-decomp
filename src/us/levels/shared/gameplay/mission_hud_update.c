#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `mission_hud_update` in
 * src/levels/shared/gameplay/mission_controller_update.c: 360 ticks (6 s at 60 Hz) instead of 300,
 * data at NTSC-U addresses.
 */
/* localdecomp:start func_L01_00327F58 */
extern s32 hero_state_us[];
extern s32 level_current_us;
extern s32 D_L01_001DFDB4_00327F58[] __attribute__((section(".sdata")));
extern s32 D_L01_001DF9DC;
extern s32 gui_manager_l01_us[];
extern s32 D_L01_001DFBC0_00327F58;
typedef struct {
    /* 0x0000 */ u8 pad[0x951C];
    /* 0x951C */ u16 flag;
} State;
extern State help_slots_us;
extern s32 mission_link_call_48(void);
extern s32 mission_link_call_40(void);
extern s32 *gui_manager_init_us(void);
extern void gui_manager_add_callback(s32 *, void *);
extern s32 help_show(s32, s32);
extern void radar_draw_us(void);

/* While a mission with pvars +0x30 of 0 runs and nothing else blocks the HUD, registers the radar
   drawing callback. On level 4, mission 500, it also shows a help message once, 300 frames after
   the frame stored in the mission. */
void mission_hud_update_us(s32 unused, struct MissionVars *arg) {
    struct MissionHudRecord *v = ((struct Moby *)arg->moby)->pvar;
    s32 *p;
    State *state;
    s32 t;

    if (v->unk_30 != 0) return;
    if (!mission_link_call_48()) return;
    if (!mission_link_call_40()) return;
    if (hero_state_us[0] == 116) return;
    if (hero_state_us[0] == 101) return;
    if (D_L01_001DFDB4_00327F58[1] != 0) return;
    if (D_L01_001DF9DC != 0) return;
    p = gui_manager_l01_us;
    if (p[1] == 0) p = gui_manager_init_us();
    gui_manager_add_callback(p, radar_draw_us);
    if (level_current_us != 4) return;
    if (v->unk_00 != 500) return;
    state = &help_slots_us;
    if (state->flag != 0) return;
    t = v->start_frame;
    if (t == 0) return;
    if (D_L01_001DFBC0_00327F58 - t < 361) return;
    if (!help_show(3181, 87)) return;
    if (state->flag != 0) return;
    state->flag = 1;
}
/* localdecomp:end func_L01_00327F58 */
