#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_U_L07_003E0D90 */
extern vu0_v4 hero_position_us;
extern f32 camera_yaw_l07[];
extern void func_U_00442528(struct Moby *, s32, s32);
/* Update for a hovering drone. It idles facing the hero (state 2), trails the hero at a set
   distance and height while the hero is inside its cuboid (3), and falls when shot (4). */
void hover_drone_update_us(struct Moby *m) {
    void func_U_003E0FC0(struct Moby *);
    extern void func_U_003E10D8(struct Moby *);
    extern void func_U_003E1158(struct Moby *, void *);
    extern void func_U_003E1408(struct Moby *);
    s32 func_U_00440CD0(void *, s32, s32);
    f32 func_U_0040D820(f32, f32);
    f32 func_U_0040D7D8(f32, f32);
    f32 func_U_0040CCD8(f32);
    f32 func_U_0040CCF0(f32);
    void func_U_003E1260(struct Moby *, void *, f32);
    void func_U_003E1430(struct Moby *);
    void func_U_0044BF10(struct Moby *, void *, s32, f32, f32);
    extern void func_U_003E1598(struct Moby *, s32);
    struct HoverDroneVars *p;
    vu0_v4 a, b;
    f32 angle;
    if (m->state == 0) func_U_003E0FC0(m);
    func_U_003E10D8(m);
    if (m->in_view || (u32)(m->state-3) < 2) {
        p = m->pvar;
        switch (m->state) {
        case 1: break;
        case 2:
            func_U_003E1158(m,&m->position);
            func_U_003E1408(m);
            if (func_U_00440CD0(&hero_position_us,p->cuboid_index,0)) func_U_00442528(m,3,-1);
            break;
        case 3:
            angle = func_U_0040D820(camera_yaw_l07[0],p->unk_260*DEG_TO_RAD(1.0f));
            { f32 delta = angle * p->unk_26C;
            angle = func_U_0040D7D8(p->unk_260*DEG_TO_RAD(1.0f),delta); }
            *(vu0_q *)&b = 0;
            b.x = p->unk_264 * func_U_0040CCD8(angle);
            b.y = p->unk_264 * func_U_0040CCF0(angle);
            b.z = p->unk_268;
            a = b;
            { vu0_q x, y, r;
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(hero_position_us));
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(a));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(y), "j"(x));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&p->velocity2) : "j"(r)); }
            func_U_003E1158(m,&p->velocity2);
            func_U_003E1260(m,&p->walker.velocity.x,p->walker.turn_speed);
            if (!func_U_00440CD0(&hero_position_us,p->cuboid_index,0)) func_U_00442528(m,2,-1);
            break;
        case 4:
            func_U_003E1430(m);
            break;
        }
        func_U_0044BF10(m,&p->layer_120,0,0.03f,0.3f);
        func_U_0044BF10(m,&p->layer_1A0,1,0.03f,0.3f);
        func_U_003E1598(m,2);
        func_U_003E1598(m,3);
    }
}
/* localdecomp:end func_U_L07_003E0D90 */
