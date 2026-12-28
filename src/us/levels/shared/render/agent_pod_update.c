#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
extern struct Hero hero_us;
#include "vu0.h"
extern s32 agents_out_count_us;
extern u8 *agent_spawn_us(void *, void *);

/* localdecomp:start func_L01_0035CEC8 */

typedef struct {
    /* 0x00 */ u8 pad_00[0xB8];
    /* 0xB8 */ s32 parent;
} AgentPodUpdateAgent;

__asm__(".extern D_L01_001DD728, 4");
/* Updates an Agents of Doom pod: tumbles and flies it (state 0), lets out up to four agents
   beside it, along the hero's forward and side axes, while fewer than eight are out (state 2),
   then removes it (state 1). */
void agent_pod_update_us(struct Moby *m) {
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern f32 angle_add_us(f32, f32);
    extern void agent_pod_flight_us(struct Moby *);
    extern void func_L01_0035D738_0035CEC8(struct Moby *);
    extern f32 rand_range_us(f32, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern u8 *agent_spawn_us(void *, void *);
    extern void moby_set_state(void *, s32, s32);
    vu0_q position;
    AgentPodUpdateAgent *agent;
    struct Hero *hero;
    if (hero_ground_carry_check()) vec_copy_unless_flag(&m->position,&m->position);
    switch (m->state) {
    case 0:
        m->rotation.x = angle_add_us(m->rotation.x,DEG_TO_RAD(240.0f) * NTSC_FRAME_TIME);
        m->rotation.y = angle_add_us(m->rotation.y,DEG_TO_RAD(650.0f) * NTSC_FRAME_TIME);
        agent_pod_flight_us(m);
        break;
    case 2:
        if (agents_out_count_us >= 8) goto finished;
        hero = &hero_us;
        position = *(vu0_q *)&hero->body_moby->matrix[0];
        vec_set_length_us(&position,&position,rand_range_us(0.25f,0.75f));
        vec_add_ba(&position, &m->position, &position);
        agent = agent_spawn_us(m,&position);
        if (agent) agent->parent = (s32)m->parent;
        agents_out_count_us++;
        if (agents_out_count_us >= 8) goto finished;
        position = *(vu0_q *)&hero->body_moby->matrix[0];
        vec_set_length_us(&position,&position,-rand_range_us(0.25f,0.75f));
        vec_add_ba(&position, &m->position, &position);
        agent = agent_spawn_us(m,&position);
        if (agent) agent->parent = (s32)m->parent;
        agents_out_count_us++;
        if (agents_out_count_us >= 8) goto finished;
        position = *(vu0_q *)&hero->body_moby->matrix[1];
        vec_set_length_us(&position,&position,rand_range_us(0.25f,0.75f));
        vec_add_ba(&position, &m->position, &position);
        agent = agent_spawn_us(m,&position);
        if (agent) agent->parent = (s32)m->parent;
        agents_out_count_us++;
        if (agents_out_count_us >= 8) goto finished;
        position = *(vu0_q *)&hero->body_moby->matrix[1];
        vec_set_length_us(&position,&position,-rand_range_us(0.25f,0.75f));
        vec_add_ba(&position, &m->position, &position);
        agent = agent_spawn_us(m,&position);
        if (agent) agent->parent = (s32)m->parent;
        agents_out_count_us++;
finished:
        moby_set_state(m,1,-1);
        break;
    case 1:
        func_L01_0035D738_0035CEC8(m);
        break;
    }
}
/* localdecomp:end func_L01_0035CEC8 */
