#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0035DC18 (src/levels/shared/L01_0035C8D0.c). */
#include "common.h"
#include "vu0.h"
typedef int s128 __attribute__((mode(TI)));
extern u8 hero_us[];
#include "vu0.h"
extern s32 agents_out_count_us;
extern u8 *agent_spawn_us(void *, void *);
extern s32 agents_out_count_us;

/* localdecomp:start func_L01_0035CEC8 */
extern s32 agents_out_count_us;
__asm__(".extern D_L01_001DD728, 4");
void agent_pod_update_us(u8 *m) {
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern f32 func_00389380(f32, f32);
    extern void agent_pod_flight_us(u8 *);
    extern void func_L01_0035D738_0035CEC8(u8 *);
    extern f32 func_0037E250(f32, f32);
    extern void func_00388830(void *, void *, f32);
    extern u8 *agent_spawn_us(void *, void *);
    extern void moby_set_state(void *, s32, s32);
    s128 position;
    u8 *agent;
    u8 *hero;
    if (hero_ground_carry_check()) vec_copy_unless_flag(m+0x10,m+0x10);
    switch (m[0x20]) {
    case 0:
        *(f32 *)(m+0xF0) = func_00389380(*(f32 *)(m+0xF0),0.069813177f);
        *(f32 *)(m+0xF4) = func_00389380(*(f32 *)(m+0xF4),0.189077333f);
        agent_pod_flight_us(m);
        break;
    case 2:
        if (agents_out_count_us >= 8) goto finished;
        hero = hero_us;
        position = *(s128 *)(*(u8 **)(hero+0x25C0)+0xC0);
        func_00388830(&position,&position,func_0037E250(0.25f,0.75f));
        vec_add_ba(&position, m + 0x10, &position);
        agent = agent_spawn_us(m,&position);
        if (agent) *(s32 *)(agent+0xB8) = *(s32 *)(m+0xB8);
        agents_out_count_us++;
        if (agents_out_count_us >= 8) goto finished;
        position = *(s128 *)(*(u8 **)(hero+0x25C0)+0xC0);
        func_00388830(&position,&position,-func_0037E250(0.25f,0.75f));
        vec_add_ba(&position, m + 0x10, &position);
        agent = agent_spawn_us(m,&position);
        if (agent) *(s32 *)(agent+0xB8) = *(s32 *)(m+0xB8);
        agents_out_count_us++;
        if (agents_out_count_us >= 8) goto finished;
        position = *(s128 *)(*(u8 **)(hero+0x25C0)+0xD0);
        func_00388830(&position,&position,func_0037E250(0.25f,0.75f));
        vec_add_ba(&position, m + 0x10, &position);
        agent = agent_spawn_us(m,&position);
        if (agent) *(s32 *)(agent+0xB8) = *(s32 *)(m+0xB8);
        agents_out_count_us++;
        if (agents_out_count_us >= 8) goto finished;
        position = *(s128 *)(*(u8 **)(hero+0x25C0)+0xD0);
        func_00388830(&position,&position,-func_0037E250(0.25f,0.75f));
        vec_add_ba(&position, m + 0x10, &position);
        agent = agent_spawn_us(m,&position);
        if (agent) *(s32 *)(agent+0xB8) = *(s32 *)(m+0xB8);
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
