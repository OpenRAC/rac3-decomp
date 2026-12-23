#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_00396FF0 (src/levels/03_starship_phoenix/L03_003967C8.c): 0.00251327 -> 0.00174533; 0.125664 -> 0.10472 */
/* localdecomp:start func_L03_00395978 */
typedef struct { u8 b[0x100]; } E_00396FF0;
typedef struct { u8 pad0[0x140]; s32 idx; } S_00396FF0;
typedef struct { u8 pad0[0x10]; f32 pos[4]; u8 pad1[0x11]; u8 on; u8 pad2[0x35]; S_00396FF0 *p; u8 pad3[0x8c]; f32 f; } A_00396FF0;
extern E_00396FF0 *moby_array_us;
extern E_00396FF0 *D_001DFA1C_sda;
__asm__(".extern D_001DFA1C_sda, 4");
extern u8 game_camera_position_us[];
extern void func_003C2F58(void *, s32, void *);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);

/* Per-frame update that turns a moby's part toward its target with angle_approach. When the hero is
 * within 24 units of the moby (or of its linked entry) it calls `moby_ground_probe` and sets byte
 * 0x6F to 0x16. */
void patroller_carry_passenger(void *arg) {
    A_00396FF0 *a = arg;
    S_00396FF0 *p = a->p;
    func_003C2F58(a, 0, moby_array_us[p->idx].b + 0x10);
    angle_approach(moby_array_us[p->idx].b + 0xF8, (u8 *)p + 0x144, 0, a->f, 0.00174532935f, 0.00174532935f, 0.104719765f);
    if (a->on) {
        if (vec_distance_squared(game_camera_position_us, a->pos) < 576.0f) {
            moby_ground_probe(a);
            ((u8 *)a)[0x6F] = 0x16;
        }
    }
    {
        E_00396FF0 *e;
        if (moby_array_us[p->idx].b[0x31]) {
            e = moby_array_us + p->idx;
            if (vec_distance_squared(game_camera_position_us, e->b + 0x10) < 576.0f) {
                moby_ground_probe(D_001DFA1C_sda[p->idx].b);
                moby_array_us[p->idx].b[0x6F] = 0x16;
            }
        }
    }
}
/* localdecomp:end func_L03_00395978 */
