#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_render.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/weapon.h"

extern f32 vec_length_us(void *);
extern struct Hero hero_us;

/* localdecomp:start func_L01_0035C9F0 */


extern struct Pad *hero_pad_us;
extern u8 agents_weapon_row_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern f32 D_L01_002F4DBC[];
extern s32 agents_out_count_us;

extern void moby_point_position_us(void *, s32, void *);
extern void lob_velocity(void *out, void *in, s32 a, s32 b, f32 c, f32 d, f32 e, f32 f);
extern s32 throw_landing_find_us(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern s32 timer_tick_us(void *);
extern s32 ammo_get(s32 item);
extern void hero_fire_anim_us(s32);
extern void moby_play_sound_us(s32, s32, void *);
extern s32 ammo_use(s32, s32);
extern s32 agent_slot_free(void);
extern u8 *agent_spawn_us(void *, void *);
extern u8 hero_position_us[];
extern void vec_set_length_us(void *, void *, f32);
extern u8 *agent_pod_spawn_us(vu0_q *pos, vu0_q *velocity);
extern void hero_fire_stop(void);
extern void agents_marker_draw(u8 *glove);
extern void func_L01_004026A0_0035C9F0(void *, void *);

/* The Agents of Doom glove's update. */
void agents_glove_update_us(struct Moby *glove)
{
    struct AgentsGloveVars *vars = glove->pvar;
    f32 v[8];
    f32 *pos;
    f32 speed;
    s32 ready;
    s32 level;
    s32 i;
    struct Moby *pod;

    moby_point_position_us(glove, 0, &v[0]);
    pos = &v[4];
    speed = 4.5f;
    if (hero_us.look_cam_mode == 2) {
        speed = 11.0f;
    }
    lob_velocity(pos, &v[0], 0, 0, 1.5f, speed, 0.25f, 0.0030555557f);
    ready = 1;
    vars->unk_24 = throw_landing_find_us(0.0030555557f, &v[0], pos, vars, vars->unk_10, glove, 0, (s32)(vars->unk_2C));
    if (hero_us.state == 0x1D) {
        if (timer_tick_us(&hero_us.aim_fire_delay) == 0) {
            ready = 0;
        }
    } else {
        hero_us.aim_fire_delay = 0x28;
    }
    level = (weapon_table_l01_us + agents_weapon_row_us[0])->level;
    if (glove->in_view != 0) {
        D_L01_002F4DBC[0] = 0.1f;
    }
    timer_tick_us(&vars->delay);
    switch (glove->state) {
    case 0:
        glove->state = 1;
        vars->armed = 1;
        vars->unk_24 = 0;
    case 1:
        if (((hero_pad_us->pressed & hero_us.item_slots[0].fire_button) ||
             ((hero_pad_us->pressed & 8) && hero_us.state == 0x1D)) &&
            hero_us.no_firing == 0 && ready && vars->armed != 0 && agents_out_count_us < 8 && vars->delay == 0) {
            if (ammo_get(-1)) {
                hero_fire_anim_us(-1);
                glove->state = 2;
                vars->timer = 0x14;
                vars->delay = 0x2D;
            } else {
                moby_play_sound_us(0, 0, glove);
            }
        } else if (!ammo_get(-1) || agents_out_count_us >= 8) {
            if (hero_pad_us->pressed & hero_us.item_slots[0].fire_button) {
                moby_play_sound_us(0, 0, glove);
            }
        }
        break;
    case 2:
        if (timer_tick_us(&vars->timer)) {
            ammo_use(-1, 1);
            if (level >= 3 && agent_slot_free()) {
                for (i = 3; i >= 0; i--) {
                    if (agent_slot_free()) {
                        agent_spawn_us(glove, hero_position_us);
                        agents_out_count_us++;
                    }
                }
                hero_fire_stop();
                glove->state = 3;
                vars->timer = 10;
            } else {
                if (vec_length_us(pos) > 0.33333334f) {
                    vec_set_length_us(pos, pos, 0.33333334f);
                }
                pod = agent_pod_spawn_us((vu0_q *)&v[0], (vu0_q *)pos);
                pod->parent = glove;
                hero_fire_stop();
                glove->state = 3;
                vars->timer = 10;
            }
        }
        break;
    case 3:
        if (timer_tick_us(&vars->timer)) {
            glove->state = 1;
        }
        break;
    }
    func_L01_004026A0_0035C9F0(agents_marker_draw, glove);
}
/* localdecomp:end func_L01_0035C9F0 */
