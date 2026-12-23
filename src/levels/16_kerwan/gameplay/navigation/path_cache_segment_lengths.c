#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L16_003457F8 */
typedef struct C_003457F8 {
    u8 pad0[0x10];
    s32 i10;
    u8 pad14[0x30];
    u16 h44;
} C_003457F8;

typedef struct M_003457F8 {
    u8 pad0[0x10];
    vu0_v4 v10;
    u8 b20;
    u8 pad21[3];
    C_003457F8 *p24;
    u8 pad28[8];
    union {
        long d;
        struct {
            u8 b30;
            u8 b31;
            u16 h32;
            u16 h34;
        } s;
    } u30;
    long d38;
    u8 pad40[0x28];
    void *p68;
    u8 pad6C[0x2C];
    s32 i98;
    u8 pad9C[0x54];
    vu0_v4 vF0;
} M_003457F8;

typedef struct T_003457F8 {
    u8 pad0[0x30];
    u8 v30[0x40];
    M_003457F8 *p70;
    u8 pad74[4];
    s32 i78;
} T_003457F8;

struct S_003459A0;
extern u8 *D_L16_0021ED00[];
__asm__(".extern D_L16_0021ED00, 16");
void func_L16_003459A0(struct S_003459A0 *);
void func_L16_00345BB0(void *, s32);
void func_003C7C38(void *);
void func_003C4DA8(void *, void *, void *, void *);
extern void func_003C2880(void *);
extern void func_L01_004AA7E8(void *, s32);

/* Update of a vehicle that follows a path: mirrors its visibility onto its companion moby, sets
   it up, and while running moves it and applies the change in position and angles to what it
   carries. */
void func_L16_003457F8(M_003457F8 *moby) {
    T_003457F8 *pvars = moby->p68;
    vu0_v4 old_pos;
    vu0_v4 old_rot;
    vu0_v4 delta;
    vu0_v4 *new_rot;

    if (pvars->p70 != 0) {
        if ((moby->u30.d & 0x104100000000LL) == 0x4100000000LL && moby->i98 == 0) {
            pvars->p70->u30.s.h34 |= 0x41;
            pvars->p70->u30.s.h34 &= 0xEFFF;
            pvars->p70->i98 = 0;
            func_L01_004AA7E8(pvars->p70, 1);
        } else {
            pvars->p70->u30.s.h34 &= 0xFFBE;
            pvars->p70->u30.s.h34 |= pvars->p70->p24->h44 & 0x1000;
            pvars->p70->i98 = pvars->p70->p24->i10;
        }
    }
    switch (moby->b20) {
    case 0:
        if (pvars->i78 == -1) {
            func_003C2880(moby);
        } else {
            func_L16_003459A0((struct S_003459A0 *)moby);
        }
        break;
    case 1:
        old_pos = moby->v10;
        old_rot = moby->vF0;
        new_rot = &moby->vF0;
        func_L16_00345BB0(moby, (s32)D_L16_0021ED00[pvars->i78]);
        vec_sub_ba(&delta, &moby->v10, &old_pos);
        func_003C4DA8(pvars->v30, &delta, &old_rot, new_rot);
        if (pvars->p70 != 0) {
            pvars->p70->v10 = moby->v10;
            pvars->p70->vF0 = moby->vF0;
            func_003C7C38(pvars->p70);
        }
        break;
    }
}
/* localdecomp:end func_L16_003457F8 */

/* localdecomp:start func_L16_003459A0 */
typedef struct S_003459A0 {
    u8 pad0[0x10];
    vu0_q q10;
    u8 pad20[0xC];
    f32 f2C;
    u8 b30;
    u8 b31;
    u16 h32;
    u8 pad34[4];
    long d38;
    u8 pad40[0x28];
    struct T_003459A0 *p68;
    u8 pad6C[0x3E];
    s16 hAA;
    u8 padAC[0x44];
    vu0_q qF0;
} S_003459A0;

typedef struct T_003459A0 {
    u8 pad0[0x30];
    u8 v30[0x3C];
    s32 i6C;
    S_003459A0 *companion;
    u8 pad74[4];
    s32 path_index;
    u8 pad7C[4];
    f32 target_speed;
    s32 i84;
    s32 i88;
    u8 pad8C[4];
    vu0_q start_pos;
    vu0_q start_rot;
} T_003459A0;

extern f32 D_L16_001DD184;
__asm__(".extern D_L16_001DD184, 4");
extern f32 D_L16_001DD1A0;
__asm__(".extern D_L16_001DD1A0, 4");
extern u8 D_L16_001D66B0;
extern S_003459A0 *func_003C24B0(s32, s32);
extern void func_003C7C38(void *);
extern void func_003C4DA8(void *, void *, void *, void *);
void func_L16_00345AD0(s32);
void func_L01_004450F0(void *, s32, s32);

/* Initializes the path vehicle: sets its starting speed, saves its start position and angles,
   spawns the class 0x1BB3 companion for class 0x1BB1, measures its path and enters state 2. */
void func_L16_003459A0(S_003459A0 *moby) {
    T_003459A0 *pvars;
    moby->b30 = 0xFF;
    pvars = moby->p68;
    pvars->i6C |= 3;
    moby->b30 = 0xFF;
    moby->h32 = 0x80;
    pvars->i88 = 0;
    pvars->target_speed = D_L16_001DD184;
    pvars->i84 = 0;
    pvars->start_pos = moby->q10;
    pvars->start_rot = moby->qF0;
    if (moby->hAA == 0x1BB1) {
        moby->f2C *= D_L16_001DD1A0;
        pvars->companion = func_003C24B0(0x1BB3, 0);
        if (pvars->companion != 0) {
            pvars->companion->h32 = moby->h32;
            pvars->companion->b31 = moby->b31;
            pvars->companion->b30 = 0;
            pvars->companion->d38 = moby->d38;
            pvars->companion->f2C *= D_L16_001DD1A0;
            pvars->companion->q10 = moby->q10;
            pvars->companion->qF0 = moby->qF0;
            func_003C7C38(pvars->companion);
        }
    }
    func_003C4DA8(pvars->v30, &D_L16_001D66B0, &moby->qF0, &moby->qF0);
    func_L16_00345AD0(pvars->path_index);
    func_L01_004450F0(moby, 2, -1);
}
/* localdecomp:end func_L16_003459A0 */

/* localdecomp:start func_L16_00345AD0 */
typedef int u128_t __attribute__((mode(TI)));

extern f32 func_0038CF00(void *, void *);
extern u8 *D_L16_0021ED00[];
__asm__(".extern D_L16_0021ED00, 16");
extern f32 D_L16_00278200[];
__asm__(".extern D_L16_00278200, 16");
extern s32 D_L16_001DD1A4;
__asm__(".extern D_L16_001DD1A4, 4");

/* Caches the length of each segment of a looped path (at most 256 points) unless that path is
   already cached. */
void func_L16_00345AD0(s32 path_index) {
    u8 *path;
    s32 i;
    s32 j;
    u128_t from;
    u128_t to;

    if (path_index != D_L16_001DD1A4) {
        path = D_L16_0021ED00[path_index];
        if (*(s32 *)path < 0x101) {
            for (i = 0; i < *(s32 *)path; i++) {
                from = *(u128_t *)(path + i * 16 + 0x10);
                j = (i + 1) % *(s32 *)path;
                to = *(u128_t *)(path + j * 16 + 0x10);
                D_L16_00278200[i] = func_0038CF00(&from, &to);
            }
            D_L16_001DD1A4 = path_index;
        }
    }
}
/* localdecomp:end func_L16_00345AD0 */

/* localdecomp:start func_L16_00345BB0 */
extern f32 D_L16_001DD184;
__asm__(".extern D_L16_001DD184, 4");
extern u8 *D_L16_001E015C;
__asm__(".extern D_L16_001E015C, 16");
extern f32 D_L16_001DD188;
__asm__(".extern D_L16_001DD188, 4");
extern f32 D_L16_001DD18C;
__asm__(".extern D_L16_001DD18C, 4");
extern f32 D_L16_001DD190;
__asm__(".extern D_L16_001DD190, 4");
extern f32 D_L16_001DD194;
__asm__(".extern D_L16_001DD194, 4");
extern f32 D_L16_001DD198;
__asm__(".extern D_L16_001DD198, 4");
extern f32 D_L16_001DD19C;
__asm__(".extern D_L16_001DD19C, 4");
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003C4138(f32 *, f32, f32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038D160(f32, f32);
extern void func_0038CE20(void *, void *, f32);
f32 func_L16_00345DE8(s32, f32, f32, f32);
f32 func_L16_00345E98(s32, f32, f32, f32);
void func_L16_00345F50(s32, void *, f32, f32);

/* Advances the vehicle along its path and places it between points ahead and behind. A follower
   keeps a gap behind its leader; a leader speeds up on straights and slows in turns. */
void func_L16_00345BB0(void *moby, s32 path) {
    u8 *vehicle = moby;
    u8 *pvars;
    u8 *leader;
    u8 *leader_pvars;
    vu0_v4 front;
    vu0_v4 back;
    vu0_v4 middle;
    f32 old_yaw;
    f32 turn_sine;
    f32 speed;
    f32 clamped;
    f32 straightness;
    f32 gap;
    f32 front_pos;
    f32 back_pos;

    pvars = *(u8 **)(vehicle + 0x68);
    if (*(s32 *)(pvars + 0x74) >= 0) {
        leader = D_L16_001E015C + (*(s32 *)(pvars + 0x74) << 8);
        gap = *(f32 *)(pvars + 0x7C);
        leader_pvars = *(u8 **)(leader + 0x68);
        turn_sine = func_0038D0B0(func_0038DBA0(*(f32 *)(vehicle + 0xF8), *(f32 *)(leader + 0xF8)));
        *(f32 *)(pvars + 0x88) = func_L16_00345E98(path, *(f32 *)(leader_pvars + 0x88),
            gap + (turn_sine * (D_L16_001DD194 * *(f32 *)(pvars + 0x8C) + D_L16_001DD198) + D_L16_001DD19C), *(f32 *)(pvars + 0x8C));
    } else {
        func_003C4138((f32 *)(pvars + 0x84), *(f32 *)(pvars + 0x80), D_L16_001DD18C);
        speed = *(f32 *)(pvars + 0x84);
        if (D_L16_001DD188 < speed) {
            *(f32 *)(pvars + 0x84) = D_L16_001DD188;
        } else if (speed < D_L16_001DD184) {
            *(f32 *)(pvars + 0x84) = D_L16_001DD184;
        }
        *(f32 *)(pvars + 0x88) = func_L16_00345DE8(path, *(f32 *)(pvars + 0x88), *(f32 *)(pvars + 0x84), *(f32 *)(pvars + 0x8C));
    }
    front_pos = func_L16_00345DE8(path, *(f32 *)(pvars + 0x88), D_L16_001DD190, *(f32 *)(pvars + 0x8C));
    func_L16_00345F50(path, &front, front_pos, *(f32 *)(pvars + 0x8C));
    back_pos = func_L16_00345E98(path, *(f32 *)(pvars + 0x88), D_L16_001DD190, *(f32 *)(pvars + 0x8C));
    func_L16_00345F50(path, &back, back_pos, *(f32 *)(pvars + 0x8C));
    vec_add_ab(&middle, &front, &back);
    func_0038CE20(&middle, &middle, 0.5f);
    *(f32 *)(pvars + 0x84) = func_0038CF00(vehicle + 0x10, &middle);
    *(u128_t *)(vehicle + 0x10) = *(u128_t *)&middle;
    old_yaw = *(f32 *)(vehicle + 0xF8);
    *(f32 *)(vehicle + 0xF8) = func_0038D160(front.x - back.x, front.y - back.y);
    straightness = 1.0f - fabs_asm(old_yaw - *(f32 *)(vehicle + 0xF8)) / 1.5707964f;
    clamped = (((straightness < 0.0f) ? 0.0f : straightness) > 1.0f) ? 1.0f : ((straightness < 0.0f) ? 0.0f : straightness);
    *(f32 *)(pvars + 0x80) = D_L16_001DD184 + (D_L16_001DD188 - D_L16_001DD184) * clamped;
}
/* localdecomp:end func_L16_00345BB0 */

/* localdecomp:start func_L16_00345DE8 */
extern f32 D_L16_00278200[];

/* Moves a path parameter (segment index plus fraction) forward by a distance, using the cached
   segment lengths. Returns the new parameter. */
f32 func_L16_00345DE8(s32 path, f32 position, f32 distance, f32 unused) {
    s32 point_count;
    s32 index;
    f32 fraction_left;
    f32 length;
    s32 next;
    f32 step;

    if (0.0f < distance) {
        point_count = *(s32 *)path;
        do {
            index = (s32)position;
            fraction_left = 1.0f - (position - cvtsw_asm(cvtws_asm(position)));
            length = D_L16_00278200[index];
            next = (index + 1) % point_count;
            step = distance / length;

            if (fraction_left < step) {
                distance = distance - fraction_left * length;
                position = (f32)next;
            } else {
                position = position + step;
                distance = 0.0f;
            }
        } while (0.0f < distance);
    }
    return position;
}
/* localdecomp:end func_L16_00345DE8 */

/* localdecomp:start func_L16_00345E98 */
/* Moves a path parameter back by a distance, using the cached segment lengths, and returns the
   new parameter. */
f32 func_L16_00345E98(s32 path, f32 position, f32 distance, f32 unused) {
    f32 fraction = position - cvtsw_asm(cvtws_asm(position));
    s32 index = (s32)position;

    while (distance > 0.0f) {
        f32 length = D_L16_00278200[index];
        f32 step = distance / length;
        if (fraction < step) {
            distance -= fraction * length;
            index--;
            if (index < 0) {
                index = *(s32 *)path - 1;
            }
            fraction = 1.0f;
            position = (f32)index;
        } else {
            position = (f32)index + (fraction - step);
            distance = 0.0f;
        }
    }
    return position;
}
/* localdecomp:end func_L16_00345E98 */

/* localdecomp:start func_L16_00345F50 */
/* Writes the point at a path parameter, offset sideways by a distance, interpolating between the
   two neighbouring offset points. */
void func_L16_00345F50(s32 path_addr, void *out, f32 position, f32 side_offset) {
    extern void func_L16_00346010(void *, s32, void *, f32);
    extern void func_0038CE20(void *, void *, f32);
    s32 *path = (s32 *)path_addr;
    struct {
        vu0_v4 a;
        vu0_v4 b;
        vu0_v4 c;
    } l;
    s32 i = (s32)position;

    func_L16_00346010(path, (i + 1) % path[0], &l.a, side_offset);
    func_L16_00346010(path, i, &l.b, side_offset);
    vec_sub_ba(&l.c, &l.a, &l.b);
    func_0038CE20(&l.c, &l.c, position - cvtsw_asm(cvtws_asm(position)));
    vec_add_ab(out, &l.b, &l.c);
}
/* localdecomp:end func_L16_00345F50 */

/* localdecomp:start func_L16_00346010 */

extern void func_0038CE90(float *, float *, float *);
extern void func_0038CF68(float, float *, float *);

/* Writes path point `index` moved sideways, level with the ground and at right angles to the
   line between its neighbors. */
void func_L16_00346010(void *path, s32 index, void *out, f32 side_offset) {
    s32 point_count;
    vu0_v4 cur, prev, next, tangent, up, offset;

    point_count = *(s32 *)path;
    cur = *(vu0_v4 *)((u8 *)path + 0x10 + 16 * (index % point_count));
    prev = *(vu0_v4 *)((u8 *)path + 0x10 + 16 * ((index + point_count - 1) % point_count));
    next = *(vu0_v4 *)((u8 *)path + 0x10 + 16 * ((index + 1) % point_count));
    vec_sub_ba(&tangent, &next, &prev);
    *(u128_t *)&up = 0;
    up.z = 1.0f;
    func_0038CE90((float *)&offset, (float *)&up, (float *)&tangent);
    func_0038CF68(side_offset, (float *)&offset, (float *)&offset);
    vec_add_ab(out, &cur, &offset);
}
/* localdecomp:end func_L16_00346010 */

/* localdecomp:start func_L16_00346100 */
extern u8 *D_L16_001E015C;
__asm__(".extern D_L16_001E015C, 16");
__asm__(".extern D_L16_0021ED00, 16");
extern u8 D_L16_001D66B0;
__asm__(".extern D_L16_001D66B0, 16");
void func_L16_00346100(u8 *, s32);
void func_L16_00345BB0(void *, s32);
void func_003C7C38(void *);
void func_L01_004450F0(void *, s32, s32);
void func_003C4DA8(void *, void *, void *, void *);

/* Starts or resets a path vehicle and, first, the leader it follows: non-zero places it on its
   path and runs it; zero returns it and its companion to the start. */
void func_L16_00346100(u8 *moby, s32 start) {
    u8 *pvars;
    s32 leader_index;
    u8 *rotation;

    pvars = *(u8 **)(moby + 0x68);
    leader_index = *(s32 *)(pvars + 0x74);
    if (leader_index >= 0) {
        func_L16_00346100(D_L16_001E015C + (leader_index << 8), start);
    }
    if (start != 0) {
        func_L16_00345BB0(moby, D_L16_0021ED00[*(s32 *)(pvars + 0x78)]);
        func_L01_004450F0(moby, 1, -1);
    } else {
        *(u128_t *)(moby + 0x10) = *(u128_t *)(pvars + 0x90);
        *(u128_t *)(moby + 0xF0) = *(u128_t *)(pvars + 0xA0);
        func_003C7C38(moby);
        if (*(u8 **)(pvars + 0x70) != 0) {
            *(u128_t *)(*(u8 **)(pvars + 0x70) + 0x10) = *(u128_t *)(moby + 0x10);
            *(u128_t *)(*(u8 **)(pvars + 0x70) + 0xF0) = *(u128_t *)(moby + 0xF0);
            func_003C7C38(*(u8 **)(pvars + 0x70));
        }
        func_L01_004450F0(moby, 2, -1);
    }
    rotation = moby + 0xF0;
    func_003C4DA8(pvars + 0x30, &D_L16_001D66B0, rotation, rotation);
}
/* localdecomp:end func_L16_00346100 */
