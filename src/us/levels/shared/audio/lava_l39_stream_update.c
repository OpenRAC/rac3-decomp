#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* NTSC-U counterpart of func_L39_00522FA8 (src/levels/shared/L39_00522EE8.c): the shot's cooldown
 * is 6 frames where PAL's is 5, a tenth of a second on each disc; NTSC-U's random draw is
 * func_0019D650 where PAL's is func_0019D510. The sound call (func_L39_005F0CE0) is declared with its
 * s32 result, as the other level 39 files have it: its set of $v0 is what keeps the cooldown's 6 in $v1 */
/* localdecomp:start func_L39_00522B00 */
extern void fe_func_0038CF68(void *, void *, f32);
extern f32 func_L39_005B2510(f32, f32);
extern s32 func_0019D650();
extern void func_L39_00523328(char *object, char *entry);
extern void func_L01_00463938(char *a, char *b, s32 c, f32 d, f32 e);
#include "vu0.h"

typedef struct {
    vu0_v4 force;
    u8 pad10[8];
    u8 type;
    u8 active;
    u16 oclass;
    s32 reserved1C;
    s32 mask;
    u8 pad24[0xC];
} Damage_00522FA8;

typedef struct {
    vu0_v4 position;
    vu0_v4 step;
    vu0_v4 normal;
    u8 pad30[4];
    s32 hit;
    s32 handle;
    s32 fresh;
} Shot_00522FA8;

typedef struct {
    u8 pad0[0x28];
    s32 cooldown;
    u8 *hero;
    u8 pad30[4];
    s32 count;
    s32 index;
    u8 pad3C[0x20];
    Shot_00522FA8 *shots;
} State_00522FA8;

typedef struct {
    u8 pad0[0x18];
    u8 *object;
    u8 pad1C[4];
    vu0_v4 position;
    vu0_v4 normal;
} Collision_00522FA8;

typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0xE];
    f32 f30;
    f32 f34;
    u8 pad38[0x48];
} Ent_00522FA8;

extern Collision_00522FA8 D_L39_0025F840[];
extern vu0_v4 D_L39_0025F860[];
extern Ent_00522FA8 D_L39_0049C950[];
extern u8 *D_L39_002638C0[];

extern void func_L39_005FD658(s32);
extern void func_L39_005FD6D8(void);
extern void func_L19_003AFE00(s32, void *, void *);
extern s32 fe_func_003D3CB0(void *, void *, s32, void *, void *);
extern void fe_func_0038CE20(void *, void *, f32);
extern void fe_func_0038D328(void *, void *);
extern void fe_func_0038D028(void *, void *, void *);
extern s32 func_L39_005B2498(s32);
extern s32 func_L39_00646268(void *, s32);
extern void func_L01_00443628(void *, void *, s32, void *, f32);
extern void func_L01_00443840(void *, void *);
extern s32 func_L39_005F0CE0(s32, s32, void *);
extern s32 fe_func_003D4D00(void *, s32, void *, s32, f32);
extern void func_L39_00523ED8(void *, void *, void *, void *);
extern void func_L39_005FC8C0(void *, void *, void *, f32);
extern void func_L01_004C4AB8(s32);
extern void *func_L39_005233B8(char *, void *, u128_t *);

static __inline__ Ent_00522FA8 *ent_00522FA8(u8 *p, s32 id) {
    if (func_L39_00646268(p, id)) {
        return &D_L39_0049C950[D_L39_0049C950[id].b21];
    }
    return &D_L39_0049C950[id];
}

void func_L39_00522B00(u8 *self, s32 kind) {
    vu0_v4 start, end, scaled, normal, angles;
    vu0_v4 matrix[4];
    vu0_v4 direction;
    Damage_00522FA8 damage;
    s32 n;
    State_00522FA8 *p = *(State_00522FA8 **)(self + 0x68);
    u8 *hero = p->hero;
    s32 index = p->index;

    func_L39_005FD658(*(s32 *)(hero + 0x2548));
    for (n = 0; n < p->count; n++) {
        Shot_00522FA8 *shot = &p->shots[index];
        s32 previous;
        s32 chance1, chance2;

        if (shot->handle >= 0) {
            func_L19_003AFE00(shot->handle, &shot->step, shot);
        }
        vec_add_ab(&end, &shot->position, &shot->step);
        if (!shot->hit) {
            if (shot->fresh) {
                fe_func_0038CE20(&scaled, &shot->step, -0.5f);
                vec_add_ab(&start, &shot->position, &scaled);
                shot->fresh = 0;
            } else {
                start = shot->position;
            }
            if (fe_func_003D3CB0(&start, &end, 0x10, self, 0)) {
                s32 chance;
                u8 *hit;

                shot->position = D_L39_0025F860[0];
                qzero(&shot->step);
                fe_func_0038CF68(&scaled, &D_L39_0025F860[2], 0.1f);
                vec_add_ba(&shot->position, &shot->position, &scaled);
                shot->hit = 1;
                func_L01_004C4AB8(shot->handle);
                shot->handle = -1;
                shot->normal = scaled;
                fe_func_0038CF68(&normal, &scaled, 0.01f);
                angles.x = func_L39_005B2510(-0.7853981852531433f, 0.7853981852531433f);
                angles.y = func_L39_005B2510(-0.7853981852531433f, 0.7853981852531433f);
                angles.z = func_L39_005B2510(-0.7853981852531433f, 0.7853981852531433f);
                fe_func_0038D328(matrix, &angles);
                matrix[3].x = 0.0f;
                matrix[3].y = 0.0f;
                matrix[3].z = 0.0f;
                fe_func_0038D028(&normal, &normal, matrix);
                chance = 1;
                switch (kind) {
                case 1:
                    chance = 8;
                    break;
                case 2:
                    chance = 0x10;
                    break;
                case 3:
                    chance = 0x20;
                    break;
                case 4:
                    chance = 0x100;
                    break;
                }
                if (!func_L39_005B2498(chance)) {
                    func_L01_00463938((char *)shot, (char *)&normal, 0, -1.0f, 0.0f);
                }
                qzero(&angles);
                hit = D_L39_0025F840->object;
                if (hit && hit != *(u8 **)(hero + 0x2524) &&
                    ((*(u16 *)(hit + 0x34) & 0x1000) ||
                     *(u8 *)(*(u8 **)(hit + 0x24) + 0x46) == 5 ||
                     *(s16 *)(hit + 0xAA) == 0x1099)) {
                    Ent_00522FA8 *weapon;
                    s32 count;
                    s32 i;

                    vec_sub_ba(&direction, D_L39_0025F840->object + 0x10, self + 0x10);
                    fe_func_0038CF68(&direction, &direction, 1.0f);
                    fe_func_0038CF68(&damage, &damage, 1.0f);
                    weapon = ent_00522FA8(hero, 7);
                    func_L01_00443628(&damage, self, 0x1110001, &direction, weapon->f30);
                    damage.force = direction;
                    damage.mask = 1;
                    damage.force.w = 5627.9248046875f;
                    damage.type = 9;
                    damage.active = 1;
                    damage.oclass = *(u16 *)(D_L39_0025F840->object + 0xAA);
                    func_L01_00443840(D_L39_0025F840->object, &damage);
                    if (p->cooldown <= 0) {
                        func_L39_005F0CE0(1, 0, self);
                        p->cooldown = 6;
                    }
                    count = fe_func_003D4D00(D_L39_0025F840->object + 0x10, 0x10, self, 0, 1.5f);
                    previous = index - 1;
                    for (i = 0; i < count; i++) {
                        if (D_L39_002638C0[i] == *(u8 **)(hero + 0x2524)) {
                            continue;
                        }
                        vec_sub_ab(&direction, D_L39_002638C0[i] + 0x10, self + 0x10);
                        fe_func_0038CF68(&direction, &direction, 1.0f);
                        fe_func_0038CF68(&damage, &damage, 1.0f);
                        weapon = ent_00522FA8(hero, 7);
                        func_L01_00443628(&damage, self, 0x1110001, &direction, weapon->f34);
                        damage.force = direction;
                        damage.mask = 1;
                        damage.force.w = 5627.9248046875f;
                        damage.type = 9;
                        damage.active = 1;
                        damage.oclass = *(u16 *)(D_L39_002638C0[i] + 0xAA);
                        func_L01_00443840(D_L39_002638C0[i], &damage);
                        if (p->cooldown <= 0) {
                            func_L39_005F0CE0(1, 0, self);
                            p->cooldown = 6;
                        }
                    }
                } else {
                    previous = index - 1;
                    if (func_0019D650() % 11 == 0) {
                        func_L39_00523ED8(self, D_L39_0025F860, &scaled, &angles);
                    }
                }
            } else {
                previous = index - 1;
                func_L39_005FC8C0(hero, shot, &shot->step, 0.006000000052154064f);
            }
        } else {
        previous = index - 1;
        }
        vec_add_ab(&shot->position, &shot->position, &shot->step);
        chance1 = 7;
        chance2 = 0x16;
        switch (kind) {
        case 1:
            chance1 = 0xA;
            chance2 = 0x1B;
            break;
        case 2:
            chance1 = 0xF;
            chance2 = 0x20;
            break;
        case 3:
            chance1 = 0x19;
            chance2 = 0x28;
            break;
        case 4:
            chance1 = 0x80;
            chance2 = 0x80;
            break;
        }
        index = previous;
        if (index < 0) {
            index = 0x22;
        }
        if (func_0019D650() % chance1 == 0) {
            fe_func_0038CF68(&scaled, &shot->step, 0.05f);
            func_L39_005233B8((char *)self, shot, (u128_t *)&shot->step);
        }
        if (func_0019D650() % chance2 == 0) {
            fe_func_0038CF68(&scaled, &shot->step, 0.05f);
            func_L01_00463938((char *)shot, (char *)&scaled, 0, -1.0f, 0.0f);
        }
    }
    func_L39_005FD6D8();
}
/* localdecomp:end func_L39_00522B00 */
