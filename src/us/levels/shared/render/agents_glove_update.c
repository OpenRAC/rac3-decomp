#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of `agent_pod_open` (src/levels/shared/L01_0035C8D0.c) */
typedef int s128 __attribute__((mode(TI)));
extern f32 func_00388770(void *);
extern u8 hero_us[];
extern f32 func_00388770(void *);

/* localdecomp:start func_L01_0035C9F0 */
typedef struct {
    u8 a;
    u8 b;
    u8 pad[0xEE];
} AgentsGloveWeaponRow;

typedef struct {
    u8 pad0[0x20];
    s32 timer;   /* 0x20 */
    s32 w24;     /* 0x24 */
    s32 armed;   /* 0x28 */
    u8 pad2C[4];
    s32 delay;   /* 0x30 */
} Vars_0035D738;

typedef struct {
    u8 pad0[0x1210];
    s32 f1210;
    u8 pad1[0x16B0 - 0x1214];
    s32 f16B0;
    u8 pad2[0x25C4 - 0x16B4];
    s32 f25C4;
    u8 pad3[0x25ED - 0x25C8];
    u8 b25ED;
    u8 pad4[0x28BC - 0x25EE];
    s32 f28BC;
} AgentsGloveHeroView;

extern u8 *hero_pad_us;
extern u8 agents_weapon_row_us[];
extern AgentsGloveWeaponRow weapon_table_l01_us[];
extern f32 D_L01_002F4DBC[];
extern s32 agents_out_count_us;

extern void func_003BDA38(void *, s32, void *);
extern void lob_velocity(void *out, void *in, s32 a, s32 b, f32 c, f32 d, f32 e, f32 f);
extern s32 throw_landing_find_us(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern s32 func_00388398(void *);
extern s32 ammo_get(s32 item);
extern void hero_fire_anim_us(s32);
extern void func_0039FE80(s32, s32, void *);
extern s32 ammo_use(s32, s32);
extern s32 agent_slot_free(void);
extern u8 *agent_spawn_us(void *, void *);
extern u8 hero_position_us[];
extern void func_00388830(void *, void *, f32);
extern u8 *agent_pod_spawn_us(s128 *pos, s128 *velocity);
extern void hero_fire_stop(void);
extern void agents_marker_draw(u8 *glove);
extern void func_L01_004026A0_0035C9F0(void *, void *);

/* agents_glove_update: the Agents of Doom glove's update */
void agents_glove_update_us(u8 *glove)
{
    Vars_0035D738 *vars = *(Vars_0035D738 **)(glove + 0x68);
    f32 v[8];
    f32 *pos;
    f32 speed;
    s32 ready;
    s32 level;
    s32 i;
    u8 *pod;

    func_003BDA38(glove, 0, &v[0]);
    pos = &v[4];
    speed = 4.5f;
    if ((*(AgentsGloveHeroView *)&hero_us).f16B0 == 2) {
        speed = 11.0f;
    }
    lob_velocity(pos, &v[0], 0, 0, 1.5f, speed, 0.25f, 0.0030555557f);
    ready = 1;
    vars->w24 = throw_landing_find_us(0.0030555557f, &v[0], pos, vars, (u8 *)vars + 0x10, glove, 0, (s32)((u8 *)vars + 0x2C));
    if ((*(AgentsGloveHeroView *)&hero_us).f25C4 == 0x1D) {
        if (func_00388398(&(*(AgentsGloveHeroView *)&hero_us).f28BC) == 0) {
            ready = 0;
        }
    } else {
        (*(AgentsGloveHeroView *)&hero_us).f28BC = 0x28;
    }
    level = (weapon_table_l01_us + agents_weapon_row_us[0])->b;
    if (glove[0x31] != 0) {
        D_L01_002F4DBC[0] = 0.1f;
    }
    func_00388398(&vars->delay);
    switch (glove[0x20]) {
    case 0:
        glove[0x20] = 1;
        vars->armed = 1;
        vars->w24 = 0;
    case 1:
        if (((*(s32 *)(hero_pad_us + 0x1A4) & (*(AgentsGloveHeroView *)&hero_us).f1210) ||
             ((*(s32 *)(hero_pad_us + 0x1A4) & 8) && (*(AgentsGloveHeroView *)&hero_us).f25C4 == 0x1D)) &&
            (*(AgentsGloveHeroView *)&hero_us).b25ED == 0 && ready && vars->armed != 0 && agents_out_count_us < 8 && vars->delay == 0) {
            if (ammo_get(-1)) {
                hero_fire_anim_us(-1);
                glove[0x20] = 2;
                vars->timer = 0x14;
                vars->delay = 0x2D;
            } else {
                func_0039FE80(0, 0, glove);
            }
        } else if (!ammo_get(-1) || agents_out_count_us >= 8) {
            if (*(s32 *)(hero_pad_us + 0x1A4) & (*(AgentsGloveHeroView *)&hero_us).f1210) {
                func_0039FE80(0, 0, glove);
            }
        }
        break;
    case 2:
        if (func_00388398(&vars->timer)) {
            ammo_use(-1, 1);
            if (level >= 3 && agent_slot_free()) {
                for (i = 3; i >= 0; i--) {
                    if (agent_slot_free()) {
                        agent_spawn_us(glove, hero_position_us);
                        agents_out_count_us++;
                    }
                }
                hero_fire_stop();
                glove[0x20] = 3;
                vars->timer = 10;
            } else {
                if (func_00388770(pos) > 0.33333334f) {
                    func_00388830(pos, pos, 0.33333334f);
                }
                pod = agent_pod_spawn_us((s128 *)&v[0], (s128 *)pos);
                *(u8 **)(pod + 0xB8) = glove;
                hero_fire_stop();
                glove[0x20] = 3;
                vars->timer = 10;
            }
        }
        break;
    case 3:
        if (func_00388398(&vars->timer)) {
            glove[0x20] = 1;
        }
        break;
    }
    func_L01_004026A0_0035C9F0(agents_marker_draw, glove);
}
/* localdecomp:end func_L01_0035C9F0 */
