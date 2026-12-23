#include "common.h"

/* localdecomp:start func_L03_003B5C78 */
#include "vu0.h"

typedef struct {
    vu0_v4 end;
    vu0_v4 start;
    f32 speed;
    s32 kind;
    f32 progress;
    void *ring;
    s32 joint;
} State_003B5C78;

typedef struct {
    u8 pad0[0xAA];
    s16 xAA;
} Target_003B5C78;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x47];
    State_003B5C78 *p68;
    u8 pad6C[0x2C];
    s32 x98;
    u8 pad9C[0xC];
    u8 xA8;
    u8 padA9[0xF];
    Target_003B5C78 *xB8;
    u8 padBC[0x4];
    vu0_v4 xC0;
    u8 padD0[0x20];
    f32 xF0;
    f32 xF4;
    f32 xF8;
} Moby_003B5C78;

extern s32 func_L01_004561B8(void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038D308(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern s32 func_L03_003AD510(void *);
extern void func_003C2880(void *);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_00404808(void *, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L03_003ADB38(void *);
extern void func_L03_003B6180(void *);
extern void func_L03_003B6740(void *, s32, s32, s32);

/* Update of a ring projectile (class 0x1C04): moves it from the inner joint toward its lane
   joint, failing the round if a hazard arrives, and bursting on arrival. In state 2 (collected)
   it counts a hit and is removed. */
void func_L03_003B5C78(Moby_003B5C78 *moby) {
    State_003B5C78 *vars = moby->p68;
    vu0_v4 path;
    vu0_v4 burst_pos;

    switch (moby->state) {
    case 0:
        {
            s32 j;
            vu0_v4 *v;
            if (func_L01_004561B8(moby)) {
                j = vars->joint;
                v = &vars->start;
            } else {
                j = vars->joint;
                v = &vars->start;
            }
            func_003C2F58(vars->ring, j, v);
        }
        func_003C2F58(vars->ring, vars->joint + 0x20, &vars->end);
        vars->progress += vars->speed;
        vec_sub_ba(&path, &vars->end, &vars->start);
        func_0038CF68(&path, &path, vars->progress);
        vec_add_ba(&moby->pos, &vars->start, &path);
        moby->xF0 = func_0038DAB8(moby->xF0, 0.034906585f);
        moby->xF4 = func_0038DAB8(moby->xF4, 0.034906585f);
        moby->xF8 = func_0038DAB8(moby->xF8, 0.034906585f);
        func_0038D308(&moby->xC0, &moby->xF0);
        if (func_0038CF38(&moby->pos, vars) <= vars->speed * 0.88f) {
            if (vars->kind == 0 && moby->xB8 != 0 && moby->xB8->xAA == 0x1AE0) {
                func_L03_003AD510(moby->xB8);
                vars->kind += 3;
                return;
            }
            burst_pos = moby->pos;
            func_L03_003B6740(&burst_pos, 100, 0x88202020, 0x88208020);
            func_003C2880(moby);
        } else if (func_L01_00447490(moby, 0x10000, 0) != 0) {
            func_003C2880(moby);
        } else {
            moby->xA8 = 0xFF;
            func_L01_00404808(func_L03_003B6180, moby);
        }
        break;
    case 1:
        moby->x98 = 0;
        moby->xF0 = func_0038DAB8(moby->xF0, 0.034906585f);
        moby->xF4 = func_0038DAB8(moby->xF4, 0.034906585f);
        moby->xF8 = func_0038DAB8(moby->xF8, 0.034906585f);
        func_L01_00404808(func_L03_003B6180, moby);
        break;
    case 4:
        func_L01_004450F0(moby, 0, -1);
        break;
    case 2:
        if (moby->xB8 != 0 && moby->xB8->xAA == 0x1AE0) {
            func_L03_003ADB38(moby->xB8);
        }
        func_003C2880(moby);
        break;
    case 3:
        break;
    }
}
/* localdecomp:end func_L03_003B5C78 */

/* localdecomp:start func_L03_003B5EF8 */
#include "vu0.h"

typedef struct { u8 pad[0x18]; u8 *hit; } Collision_003B5EF8;
typedef struct {
    vu0_v4 end;
    vu0_v4 start;
    f32 speed;
    s32 kind;
    s32 x28;
    void *x2C;
    s32 joint;
    s32 x34;
    f32 x38;
    f32 x3C;
} State_003B5EF8;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x4];
    u8 *x24;
    u8 pad28[0x4];
    f32 scale;
    u8 b30;
    u8 b31;
    u16 h32;
    u16 h34;
    u8 pad36[0x32];
    State_003B5EF8 *state;
    u8 pad6C[0x2C];
    s32 x98;
    u8 pad9C[0x1C];
    void *owner;
} Obj_003B5EF8;
extern Collision_003B5EF8 D_L03_001E9200[];
extern f32 D_L03_001DEA08;
__asm__(".extern D_L03_001DEA08, 4");
extern f32 D_L03_001DEA0C;
__asm__(".extern D_L03_001DEA0C, 4");
extern s32 D_L03_001E1DC8;
extern f32 D_L03_001DE9FC;
__asm__(".extern D_L03_001DE9FC, 4");
extern f32 D_L03_001DEA00;
__asm__(".extern D_L03_001DEA00, 4");
extern s32 D_L03_001DE9F8;
__asm__(".extern D_L03_001DE9F8, 4");
extern void func_L03_003B6370(void);
extern void func_003C2F58(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446748(void *, void *, s32, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern u8 *func_003C24B0(s32, s32);
extern void func_L03_0034B218(u8 *, s32, s32, f32, s32, void *);

/* Spawns a ring projectile (class 0x1C04) of the given kind on a lane, unless a blocker or
   hazard is still in the way near the start, and creates the shared particle emitter on first
   use. Kinds 0, 3 and 6 have no model. */
u8 *func_L03_003B5EF8(u8 *source_moby, s32 joint, s32 kind, f32 speed) {
    vu0_v4 start, end, path, probe_end;
    u8 collision[0x30];
    u8 *owner_vars = *(u8 **)(source_moby + 0x68);
    Obj_003B5EF8 *projectile;
    State_003B5EF8 *vars;

    func_003C2F58(*(void **)owner_vars, joint, &start);
    func_003C2F58(*(void **)owner_vars, joint + 0x20, &end);
    vec_sub_ba(&path, &end, &start);
    func_0038CF68(&path, &path, D_L03_001DEA08);
    vec_add_ab(&probe_end, &start, &path);
    func_L01_00446748(collision, source_moby, 0, 0.0f);
    *(u16 *)(collision + 0x1A) = *(u16 *)(source_moby + 0xAA);
    if (func_003D3CB0(&start, &probe_end, 0, source_moby, collision)) {
        if (D_L03_001E9200->hit && *(s16 *)(D_L03_001E9200->hit + 0xAA) == 0x1C06)
            return 0;
        if (kind == 0 || kind == 3 || kind == 6) {
            u8 *hit = D_L03_001E9200->hit;
            if (hit && *(s16 *)(hit + 0xAA) == 0x1C04) {
                s32 hit_kind = *(s32 *)(*(u8 **)(hit + 0x68) + 0x24);
                if (hit_kind == 0 || hit_kind == 3 || hit_kind == 6) return 0;
            }
        }
    }
    projectile = (Obj_003B5EF8 *)func_003C24B0(0x1C04, 0x80);
    if (projectile) {
        projectile->b30 = 0xFF;
        projectile->b31 = 1;
        projectile->h32 = 0x40;
        projectile->scale *= D_L03_001DEA0C;
        projectile->owner = source_moby;
        vars = projectile->state;
        if (kind == 0 || kind == 3 || kind == 6) {
            projectile->b31 = 0;
            projectile->h34 |= 1;
        } else {
            projectile->b31 = 1;
            projectile->h34 &= 0xFFFE;
        }
        projectile->x98 = *(s32 *)(projectile->x24 + 0x10);
        vars->kind = kind;
        vars->speed = speed * 0.020000001f;
        vars->joint = joint;
        vars->x38 = D_L03_001DEA00;
        vars->x3C = D_L03_001DE9FC;
        vars->x28 = 0;
        vars->x34 = 0;
        vars->start = start;
        vars->end = end;
        vars->x2C = *(void **)owner_vars;
        projectile->pos = vars->start;
    }
    if (D_L03_001DE9F8 == 0) {
        D_L03_001DE9F8 = 1;
        func_L03_0034B218((u8 *)&D_L03_001E1DC8, 0x19, 0x11, 2.1f, 2, func_L03_003B6370);
    }
    return (u8 *)projectile;
}
/* localdecomp:end func_L03_003B5EF8 */
