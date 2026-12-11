#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t v0, v1, v2;
    u128_t matrix[3];
} Local_51FC18;

typedef struct __attribute__((packed)) { s32 values[2]; } Pair;

/* declared by functions of L39_0051F740.c, which this file was cut from */
extern void func_0038CF68(void *, void *, f32);

/* declared by functions of L39_00521FE0.c, which this file was cut from */
extern f32 func_L39_005B4410(f32, f32);

/* localdecomp:start func_L39_00522EE8 */
extern s32 func_0019D510();
extern void func_L39_005237D0(char *object, char *entry);
extern void func_L01_00466F50(char *a, char *b, s32 c, f32 d, f32 e);

void func_L39_00522EE8(char *object)
{
    char *state = *(char **)(object + 0x68);
    int first = *(int *)(state + 0x38);
    int last = *(int *)(state + 0x34);
    int end;
    int index;
    int random;

    end = first + 2;
    index = end - last;
    if (index <= -1)
        index += 0x23;

    random = func_0019D510();
    if (random % 7 == 0)
        func_L39_005237D0(object, *(char **)(state + 0x5C) + (index << 6));

    random = func_0019D510();
    if (random % 0x16 == 0) {
        char *entry = *(char **)(state + 0x5C) + (index << 6);
        func_L01_00466F50(entry, entry + 0x10, 0, -1.0f, 0.0f);
    }
}
/* localdecomp:end func_L39_00522EE8 */

/* localdecomp:start func_L39_00522FA8 */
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

extern Collision_00522FA8 D_L39_0025F740[];
extern vu0_v4 D_L39_0025F760[];
extern Ent_00522FA8 D_L39_0049C890[];
extern u8 *D_L39_002637C0[];

extern void func_L39_005FFDF8(s32);
extern void func_L39_005FFE78(void);
extern void func_L19_003B1A70(s32, void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D328(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern s32 func_L39_005B4398(s32);
extern s32 func_L39_00648AE0(void *, s32);
extern void func_L01_00446760(void *, void *, s32, void *, f32);
extern void func_L01_00446978(void *, void *);
extern void func_L39_005F33E0(s32, s32, void *);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern void func_L39_00524380(void *, void *, void *, void *);
extern void func_L39_005FF060(void *, void *, void *, f32);
extern void func_L01_004C8668(s32);
extern void *func_L39_00523860(char *, void *, u128_t *);

static __inline__ Ent_00522FA8 *ent_00522FA8(u8 *p, s32 id) {
    if (func_L39_00648AE0(p, id)) {
        return &D_L39_0049C890[D_L39_0049C890[id].b21];
    }
    return &D_L39_0049C890[id];
}

void func_L39_00522FA8(u8 *self, s32 kind) {
    vu0_v4 start, end, scaled, normal, angles;
    vu0_v4 matrix[4];
    vu0_v4 direction;
    Damage_00522FA8 damage;
    s32 n;
    State_00522FA8 *p = *(State_00522FA8 **)(self + 0x68);
    u8 *hero = p->hero;
    s32 index = p->index;

    func_L39_005FFDF8(*(s32 *)(hero + 0x2548));
    for (n = 0; n < p->count; n++) {
        Shot_00522FA8 *shot = &p->shots[index];
        s32 previous;
        s32 chance1, chance2;

        if (shot->handle >= 0) {
            func_L19_003B1A70(shot->handle, &shot->step, shot);
        }
        vec_add_ab(&end, &shot->position, &shot->step);
        if (!shot->hit) {
            if (shot->fresh) {
                func_0038CE20(&scaled, &shot->step, -0.5f);
                vec_add_ab(&start, &shot->position, &scaled);
                shot->fresh = 0;
            } else {
                start = shot->position;
            }
            if (func_003D3CB0(&start, &end, 0x10, self, 0)) {
                s32 chance;
                u8 *hit;

                shot->position = D_L39_0025F760[0];
                qzero(&shot->step);
                func_0038CF68(&scaled, &D_L39_0025F760[2], 0.1f);
                vec_add_ba(&shot->position, &shot->position, &scaled);
                shot->hit = 1;
                func_L01_004C8668(shot->handle);
                shot->handle = -1;
                shot->normal = scaled;
                func_0038CF68(&normal, &scaled, 0.01f);
                angles.x = func_L39_005B4410(-0.7853981852531433f, 0.7853981852531433f);
                angles.y = func_L39_005B4410(-0.7853981852531433f, 0.7853981852531433f);
                angles.z = func_L39_005B4410(-0.7853981852531433f, 0.7853981852531433f);
                func_0038D328(matrix, &angles);
                matrix[3].x = 0.0f;
                matrix[3].y = 0.0f;
                matrix[3].z = 0.0f;
                func_0038D028(&normal, &normal, matrix);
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
                if (!func_L39_005B4398(chance)) {
                    func_L01_00466F50((char *)shot, (char *)&normal, 0, -1.0f, 0.0f);
                }
                qzero(&angles);
                hit = D_L39_0025F740->object;
                if (hit && hit != *(u8 **)(hero + 0x2524) &&
                    ((*(u16 *)(hit + 0x34) & 0x1000) ||
                     *(u8 *)(*(u8 **)(hit + 0x24) + 0x46) == 5 ||
                     *(s16 *)(hit + 0xAA) == 0x1099)) {
                    Ent_00522FA8 *weapon;
                    s32 count;
                    s32 i;

                    vec_sub_ba(&direction, D_L39_0025F740->object + 0x10, self + 0x10);
                    func_0038CF68(&direction, &direction, 1.0f);
                    func_0038CF68(&damage, &damage, 1.0f);
                    weapon = ent_00522FA8(hero, 7);
                    func_L01_00446760(&damage, self, 0x1110001, &direction, weapon->f30);
                    damage.force = direction;
                    damage.mask = 1;
                    damage.force.w = 5627.9248046875f;
                    damage.type = 9;
                    damage.active = 1;
                    damage.oclass = *(u16 *)(D_L39_0025F740->object + 0xAA);
                    func_L01_00446978(D_L39_0025F740->object, &damage);
                    if (p->cooldown <= 0) {
                        func_L39_005F33E0(1, 0, self);
                        p->cooldown = 5;
                    }
                    count = func_003D4D00(D_L39_0025F740->object + 0x10, 0x10, self, 0, 1.5f);
                    previous = index - 1;
                    for (i = 0; i < count; i++) {
                        if (D_L39_002637C0[i] == *(u8 **)(hero + 0x2524)) {
                            continue;
                        }
                        vec_sub_ab(&direction, D_L39_002637C0[i] + 0x10, self + 0x10);
                        func_0038CF68(&direction, &direction, 1.0f);
                        func_0038CF68(&damage, &damage, 1.0f);
                        weapon = ent_00522FA8(hero, 7);
                        func_L01_00446760(&damage, self, 0x1110001, &direction, weapon->f34);
                        damage.force = direction;
                        damage.mask = 1;
                        damage.force.w = 5627.9248046875f;
                        damage.type = 9;
                        damage.active = 1;
                        damage.oclass = *(u16 *)(D_L39_002637C0[i] + 0xAA);
                        func_L01_00446978(D_L39_002637C0[i], &damage);
                        if (p->cooldown <= 0) {
                            func_L39_005F33E0(1, 0, self);
                            p->cooldown = 5;
                        }
                    }
                } else {
                    previous = index - 1;
                    if (func_0019D510() % 11 == 0) {
                        func_L39_00524380(self, D_L39_0025F760, &scaled, &angles);
                    }
                }
            } else {
                previous = index - 1;
                func_L39_005FF060(hero, shot, &shot->step, 0.006000000052154064f);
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
        if (func_0019D510() % chance1 == 0) {
            func_0038CF68(&scaled, &shot->step, 0.05f);
            func_L39_00523860((char *)self, shot, (u128_t *)&shot->step);
        }
        if (func_0019D510() % chance2 == 0) {
            func_0038CF68(&scaled, &shot->step, 0.05f);
            func_L01_00466F50((char *)shot, (char *)&scaled, 0, -1.0f, 0.0f);
        }
    }
    func_L39_005FFE78();
}
/* localdecomp:end func_L39_00522FA8 */

/* localdecomp:start func_L39_005236F0 */
extern void func_L01_004C8668(s32);
extern s32 func_L39_005FF538(void *, void *, f32, f32, f32);
void func_L39_005236F0(void *obj, u128_t *p1, u128_t *p2, s32 arg) {
    u8 *st = *(u8 **)((u8 *)obj + 0x68);
    u8 *e = *(u8 **)(st + 0x5C) + (*(s32 *)(st + 0x24) << 6);
    *(u128_t *)e = *p1;
    *(u128_t *)(e + 0x10) = *p2;
    if (*(s32 *)(e + 0x38) >= 0) {
        func_L01_004C8668(*(s32 *)(e + 0x38));
    }
    *(s32 *)(e + 0x38) = func_L39_005FF538(obj, e, 1.0f, 1.0f, 1.0f);
    *(s32 *)(e + 0x30) = arg;
    *(s32 *)(e + 0x3C) = 1;
    *(s32 *)(e + 0x34) = 0;
    *(s32 *)(st + 0x38) = *(s32 *)(st + 0x24);
    *(s32 *)(st + 0x24) = *(s32 *)(st + 0x24) + 1;
    if (*(s32 *)(st + 0x24) >= 0x23) {
        *(s32 *)(st + 0x30) = 1;
        *(s32 *)(st + 0x24) = 0;
    } else if (*(s32 *)(st + 0x30) != 1) {
        *(s32 *)(st + 0x34) = *(s32 *)(st + 0x34) + 1;
    }
}
/* localdecomp:end func_L39_005236F0 */

/* localdecomp:start func_L39_005237D0 */
#include "vu0.h"

/* from this file's func_L39_00523860 */
extern Pair D_L39_0024A9E0[];
extern s32 D_L39_0024A9E8;
__asm__(".extern D_L39_0024A9E8, 4");
extern void *func_L39_005D3B70(void *, void *, s32, f32);

void func_L39_005237D0(char *object, char *entry)
{
    struct { u128_t local; Pair choices; } temp;
    char *state = *(char **)(object + 0x68);
    f32 size;
    s32 *selected;

    qzero(&temp.local);
    temp.choices = D_L39_0024A9E0[0];
    size = *(f32 *)(state + 0x40) * 0.25f;
    selected = temp.choices.values;
    selected += D_L39_0024A9E8 % 2;
    func_L39_005D3B70(entry, &temp.local, *selected, size * 0.1f);
    D_L39_0024A9E8 += 1;
}
/* localdecomp:end func_L39_005237D0 */

/* localdecomp:start func_L39_00523860 */
extern Pair D_L39_0024A9E0[];
extern s32 D_L39_0024A9EC;
__asm__(".extern D_L39_0024A9EC, 4");
extern void func_0038CF68(void *, void *, f32);
extern f32 func_L39_005B4410(f32, f32);
extern void *func_L39_005D3B70(void *, void *, s32, f32);

void *func_L39_00523860(char *self, void *position, u128_t *src)
{
    struct { u128_t local; Pair choices; } temp;
    char *state = *(char **)(self + 0x68);
    f32 size;
    void *r;
    s32 *selected;

    temp.local = *src;
    func_0038CF68(&temp.local, &temp.local, 0.05f);
    temp.choices = D_L39_0024A9E0[0];
    selected = temp.choices.values;
    size = func_L39_005B4410(0.05f, 0.1f);
    selected += D_L39_0024A9EC % 2;
    r = func_L39_005D3B70(position, &temp.local, *selected, size * *(f32 *)(state + 0x40) * 0.1f);
    D_L39_0024A9EC += 1;
    return r;
}
/* localdecomp:end func_L39_00523860 */

/* localdecomp:start func_L39_00523948 */
extern s32 *D_001D5A10_sda;
extern s32 func_0038DC20(f32 *, f32);
extern void func_003A9440(s32, unsigned long);
extern void func_L39_00523D38(void *, s32, s32, f32);
extern void func_L39_00523B68(void *, void *, s32, f32);
extern void func_L39_005247C0(void *);

void func_L39_00523948(char *obj)
{
    char *p;
    u128_t local;
    u8 kind;

    if (obj == 0)
        return;
    if (*(s16 *)(obj + 0xAA) != 0x10A4)
        return;
    kind = *(u8 *)(obj + 0x20);
    if (kind == 0xFE)
        return;
    if (kind == 0xFD)
        return;
    p = *(char **)(obj + 0x68);
    if (p == 0)
        return;
    if (*D_001D5A10_sda >= 2) {
        local = *(u128_t *)(obj + 0x10);
        *(f32 *)((char *)&local + 12) = 25.0f;
        if (func_0038DC20((f32 *)&local, 96.0f) < 0)
            return;
    }
    func_003A9440(0x47, 0x53001);
    func_L39_00523D38(obj, 0x7F7F7F7F, 0x4B, 0.05f);
    if (*(f32 *)(p + 0x40) != 0.0f) {
        func_L39_00523B68(obj, p + 0x10, 0x7F10307F, 0.25f);
        func_L39_00523B68(obj, p + 0x10, 0x3F08183F, 0.5f);
    }
    func_L39_005247C0(obj);
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L39_00523948 */
