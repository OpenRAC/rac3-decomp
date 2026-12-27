#include "common.h"
#include "names/us/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_U_L07_003CB450 */


extern void func_U_003CCF28(void *);
extern void func_U_003CB8D0(void *, s32);
extern s32 func_U_00450290(void *, void *, s32, s32, s32);
extern s32 func_U_0032CC58(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_U_0044F2C8(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_U_00441840(void *, s32, s32);
extern void func_U_003CB3E0(void *);
extern void func_U_004A60E0(s32, s32, void *);
extern void func_U_004442A8(void *, void *, s32, void *, void *, f32);
extern s32 func_U_0044FBD8(void *, void *, s32);
extern void func_U_00453E80(void *, s32);
extern void func_U_00453F48(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_U_004039F8(void *, void *);
extern void func_U_003CC990();
extern void func_U_0044F0E8(void *, s32, void *, f32);
extern f32 func_U_0040C928(void *, void *);
extern void func_U_00444AF8(void *);
extern u8 zero_vector_l07_us[] __attribute__((section(".sdata")));
extern u8 annihilation_camera_us[];

/* Per-frame upkeep of the bladed robot: takes hits, explodes when health runs out, updates
   targeting, scrolls the blades and queues their drawing. */
void blade_bot_common_update_us(struct Moby *obj) {
    struct BladeBotVars *p;
    f32 pos[4] __attribute__((aligned(16)));
    f32 t;

    p = obj->pvar;
    if (obj->state == 1) {
        return;
    }
    if (obj->state >= 0xC) {
        if (p->target_info.valid != 1) {
            func_U_003CCF28(obj);
            func_U_003CB8D0(obj, 5);
        }
    }
    if (func_U_00450290(obj, &p->reaction, 0, 0, 0) != 0) {
        p->unk_407 = 0;
        func_U_003CCF28(obj);
    }
    if (p->damage.health <= 0.0f) {
        *(vu0_q *)pos = *(vu0_q *)&obj->position;
        pos[2] = pos[2] + p->damage.aim_height;
        func_U_0032CC58(pos, 0, 0xA, 5, 4, 0xA, 0xF, 0, 0.5f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_U_0044F2C8(obj, 0x3FFF, zero_vector_l07_us, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        func_U_00441840(obj, 0, 3);
        func_U_003CB3E0(obj);
        func_U_004A60E0(9, 0, obj);
        return;
    }
    if (p->walker.ground_material == 1 || p->walker.ground_material == 0xB) {
        qzero(pos);
        func_U_004442A8(obj, obj, 0x10000, pos, pos, (f32)p->damage.max_health);
    } else if (p->damage.swallowed != 0 || p->damage.sucked_in != 0 || p->damage.life_state == 2) {
        func_U_00441840(obj, 0, 3);
        func_U_003CB3E0(obj);
        return;
    }
    func_U_0044FBD8(obj, &p->damage, 0);
    if (p->damage.infected != 0) {
        func_U_00453E80(obj, 5);
        if (obj->state == 5) {
            func_U_00453F48(obj, p->zone_2B0, 0, 0, 0, 0, 3, 0, 0, 0, p->scale_2B4, 10.0f, 1.0f);
        } else {
            func_U_00453F48(obj, p->zone_2B8, 0, 0, 0, 0, 3, 0, 0, 0, p->scale_2BC, 10.0f, 1.0f);
        }
    } else {
        func_U_00453E80(obj, 3);
        if (obj->state == 5) {
            func_U_00453F48(obj, p->zone_2B0, 0, 0, 0, 0, 1, 0, 0, 0, p->scale_2B4, 10.0f, 1.0f);
        } else {
            func_U_00453F48(obj, p->zone_2B8, 0, 0, 0, 0, 1, 0, 0, 0, p->scale_2BC, 10.0f, 1.0f);
        }
    }
    t = p->scroll - -0.1f;
    p->scroll = t;
    if (t < 0.0f) {
        p->scroll = t + 1.0f;
    }
    func_U_004039F8(func_U_003CC990, obj);
    func_U_0044F0E8(obj, 0xA, p->unk_240, 2.5f);
    if (obj->in_view != 0) {
        if (func_U_0040C928(annihilation_camera_us, &obj->position) < 576.0f) {
            func_U_00444AF8(obj);
            obj->shadow_range = 0x16;
        }
    }
}
/* localdecomp:end func_U_L07_003CB450 */
