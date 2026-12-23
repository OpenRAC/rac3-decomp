#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_004453B8 */
extern f32 func_0038DB00(f32 a, f32 b);
extern f32 func_0038D098(f32 a);
extern f32 func_0038DAB8(f32 a, f32 b);

/* Interpolates between angles a and b the short way round, with cosine ease-in and ease-out; t
   runs from 0 to 1. */
f32 func_L01_004453B8(f32 from_angle, f32 to_angle, f32 t) {
    f32 difference = func_0038DB00(to_angle, from_angle);
    f32 cos_phase = func_0038D098(t * 3.1415927f);
    return func_0038DAB8(from_angle, difference * ((1.0f - cos_phase) * 0.5f));
}
/* localdecomp:end func_L01_004453B8 */

/* localdecomp:start func_L01_00445438 */
extern f32 func_0038D098(f32 a);
extern void func_0038CE20(void *, void *, f32);
/* Interpolates from a to b into out with cosine ease-in and ease-out; t exactly 0 or 1 copies
   the end point. */
void func_L01_00445438(vu0_v4 *out, vu0_v4 *from, vu0_v4 *to, f32 t) {
    vu0_v4 delta;
    f32 eased;
    if (t == 0.0f) *out = *from;
    else if (t == 1.0f) *out = *to;
    else {
        eased = (1.0f - func_0038D098(t * 3.1415927f)) * 0.5f;
        vec_sub_ab(&delta, to, from);
        func_0038CE20(&delta, &delta, eased);
        vec_add_ab(out, from, &delta);
    }
}
/* localdecomp:end func_L01_00445438 */

/* localdecomp:start func_L01_00445510 */
extern f32 func_0038D098(f32 a);
extern f32 func_0038DB00(f32 a, f32 b);
extern f32 func_0038DAB8(f32 a, f32 b);
/* Interpolates three angles from a to b into out, each the short way round, with cosine ease-in
   and ease-out. */
void func_L01_00445510(f32 *out, f32 *from, f32 *to, f32 t) {
    f32 eased = (1.0f - func_0038D098(t * 3.1415927f)) * 0.5f;
    out[0] = func_0038DAB8(from[0], func_0038DB00(to[0], from[0]) * eased);
    out[1] = func_0038DAB8(from[1], func_0038DB00(to[1], from[1]) * eased);
    out[2] = func_0038DAB8(from[2], func_0038DB00(to[2], from[2]) * eased);
}
/* localdecomp:end func_L01_00445510 */

LINKER_REMNANT("asm/levels", func_L01_004455D0);

/* localdecomp:start func_L01_004455E8 */
typedef struct { u8 pad[0xF8]; f32 yaw; } S_004455E8;
/* Turns a moby's yaw (+0xF8) towards target: the turn rate gains accel (scaled down within 9
   degrees of the target) less damp times itself, is capped at limit unless limit is 0, and never
   overshoots. */
void func_L01_004455E8(S_004455E8 *moby, f32 *rate, f32 target, f32 accel, f32 damp, f32 limit) {
    extern f32 func_0038DB00(f32 a, f32 b);
    extern f32 func_0038DAB8(f32 a, f32 b);
    f32 error = func_0038DB00(target, moby->yaw);
    f32 push = error / 0.15707964f;
    f32 a;
    if (push > 1.0f) push = 1.0f;
    else if (push < -1.0f) push = -1.0f;
    *rate += accel * push - damp * *rate;
    if (limit != 0.0f) {
        if (*rate > limit) *rate = limit;
        else if (*rate < -limit) *rate = -limit;
    }
    a = fabs_asm(error);
    if (*rate > a) *rate = a;
    else if (*rate < -a) *rate = -a;
    moby->yaw = func_0038DAB8(moby->yaw, *rate);
}
/* localdecomp:end func_L01_004455E8 */

LINKER_REMNANT("asm/levels", func_L01_00445720);

/* localdecomp:start func_L01_00445728 */
typedef struct {
    u8 pad0[0x18]; s32 f18; s32 f1C;
    vu0_v4 point; vu0_v4 adjusted; vu0_v4 normal;
} Collision_00445728;
extern Collision_00445728 D_L01_001EAA00[];
extern vu0_v4 D_L01_001EAA20[];
/* Moves a sphere (radius, held height above the position) from old towards pos, sliding it along
   walls steeper than max_slope and pushing it out of geometry, and rejecting a move whose ground
   height changes by more than max_step. Corrects pos, copies its x and y into old and returns 1
   if the move went through unhindered, else 0. Flag 1 allows drops; flag 2 skips the push-out
   passes. */
s32 func_L01_00445728(void *skip_moby, vu0_v4 *old, vu0_v4 *pos, s32 flags,
                     f32 height, f32 radius, f32 max_step, f32 max_slope) {
    extern f32 func_L01_004463D0(void *);
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
    extern f32 func_0038CED8(void *);
    extern f32 func_0038D160(f32, f32);
    extern void func_0012FE98(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern s32 func_L01_003FB640(void *, f32, s32, void *);
    extern f32 func_0038CF38(void *, void *);
    vu0_v4 delta, probe, start, end, offset, centre;
    f32 ground_z, angle, into_wall, distance;
    s32 i;
    s32 unhindered = 1;
    s32 line_flags;
    line_flags = flags & 2;
    pos->z += height;
    ground_z = func_L01_004463D0(pos);
    pos->z -= height;
    if (max_step < fabs_asm(ground_z - old->z)) {
        if ((((flags ^ 1) & 1) && ground_z < old->z) || old->z < ground_z) {
            *(vu0_q *)pos = *(vu0_q *)old;
            unhindered = 0;
        }
    }
    vec_sub_ba(&delta, pos, old);
    func_0038CF68(&probe, &delta, radius * 1.2f);
    *(vu0_q *)&offset = 0;
    offset.z = height;
    vec_add_ab(&start, old, &offset);
    vec_add_ab(&end, &start, &probe);
    if (unhindered && func_003D3CB0(&start, &end, line_flags | 0x24, skip_moby, 0)) {
        Collision_00445728 *hit;
        hit = D_L01_001EAA00;
        if (hit->f1C > 0) {
            distance = func_0038CED8(&hit->normal);
            angle = func_0038D160(hit->normal.z, distance);
            if (max_slope <= angle) {
                hit->normal.z = 0;
                func_0012FE98(&hit->normal, &hit->normal);
                into_wall = -delta.x * hit->normal.x - delta.y * hit->normal.y;
                if (0.0f < into_wall) {
                    unhindered = 0;
                    func_0038CE20(&hit->normal, &hit->normal, into_wall);
                    vec_add_ba(&delta, &delta, &hit->normal);
                }
            }
            vec_add_ab(pos, old, &delta);
        }
    }
    if ((flags & 2) == 0) {
        f32 sphere_offset = height + radius;
        Collision_00445728 *hit;
        i = 0;
        do {
            *(vu0_q *)&centre = *(vu0_q *)pos;
            centre.z += sphere_offset;
            if (!func_L01_003FB640(&centre, radius, 0x24, skip_moby)) break;
            distance = func_0038CF38(pos, D_L01_001EAA20);
            hit = (Collision_00445728 *)((u8 *)D_L01_001EAA20 - 0x20);
            angle = func_0038D160(distance, hit->point.z - pos->z);
            if (hit->f18 != 0) goto push;
            if (max_slope < angle) {
            push:
                *(vu0_q *)pos = *(vu0_q *)&hit->adjusted;
                unhindered = 0;
                pos->z -= sphere_offset;
            }
            i++;
        } while (i < 6);
    }
    pos->z += height;
    ground_z = func_L01_004463D0(pos);
    pos->z -= height;
    if (max_step < fabs_asm(ground_z - old->z)) {
        if ((((flags ^ 1) & 1) && ground_z < old->z) || old->z < ground_z) {
            *(vu0_q *)pos = *(vu0_q *)old;
            unhindered = 0;
        }
    }
    old->x = pos->x;
    old->y = pos->y;
    return unhindered;
}
/* localdecomp:end func_L01_00445728 */

LINKER_REMNANT("asm/levels", func_L01_00445AA8);

/* localdecomp:start func_L01_00445AD0 */
extern s16 *D_L01_0021DE20[];
extern u8 *D_L01_001E001C;
extern f32 *func_L01_00443828(u8 *moby);

/* moby_group_count: counts a moby group's members (lists at 0x21DE20, the last entry's top bit
 * set) whose state (+0x20) is not negative and not state (-1 for any), only those with health
 * left (or no damage record) if alive is set; 0 for group -1 or 0xFF. */
s32 func_L01_00445AD0(s32 group, s32 state, s32 alive) {
    s16 *list;
    s16 *entry;
    s32 count;

    if (group == -1 || group == 0xFF) return 0;
    list = D_L01_0021DE20[group];
    count = 0;
    if (list == 0) return 0;
    entry = list;
    do {
        u8 *moby = (u8 *)(((*(u16 *)entry & 0x7FFF) << 8) + (s32)D_L01_001E001C);
        if ((s8)moby[0x20] >= 0 && (state == -1 || moby[0x20] != state)) {
            if (alive) {
                f32 *health = func_L01_00443828(moby);
                if (health == 0 || 0.0f < *health) count++;
            } else {
                count++;
            }
        }
    } while (*entry++ >= 0);
    return count;
}
/* localdecomp:end func_L01_00445AD0 */

/* localdecomp:start func_L01_00445BE0 */
extern s16 *D_L01_0021DE20[];
extern u8 *D_L01_001E001C;

/* Writes value to byte +0xBC of every moby in the group. */
void func_L01_00445BE0(s32 group, s32 value) {
    s16 *members = D_L01_0021DE20[group];
    s16 *entry;

    if (members != 0) {
        entry = members;
        do {
            u8 *moby = (u8 *)(((*(u16 *)entry & 0x7FFF) << 8) + (s32)D_L01_001E001C);
            moby[0xBC] = value;
        } while (*entry++ >= 0);
    }
}
/* localdecomp:end func_L01_00445BE0 */

LINKER_REMNANT("asm/levels", func_L01_00445C38);

/* localdecomp:start func_L01_00445C48 */
extern u8 *D_L01_001E0214;
extern s32 D_L01_001E0058;
extern s16 *D_L01_001E020C;
extern s16 *D_L01_0021DE20[];
extern u8 *D_L01_001E001C;
extern u16 D_L01_001E0210;
extern s32 func_L01_00445D30(u8 **out, u8 *start, s32 a2, s32 a3);

/* Starts an iteration over a moby group: stores the first member that passes the filter in out
   and returns 0, or -1 when there is none. Live members pass by default; include_dead also lets
   those with a negative state through, and exclude_live then leaves only those. */
s32 func_L01_00445C48(u8 **out, s32 group, s32 include_dead, s32 exclude_live) {
    s16 *entry;
    s32 moby_index;
    s32 dead;

    if (group < 0 || D_L01_001E0058 < group) {
        *out = 0;
        return -1;
    }
    *out = 0;
    D_L01_001E0214 = 0;
    entry = D_L01_0021DE20[group];
    D_L01_001E020C = entry;
    if (entry == 0) {
        return -1;
    }
    moby_index = *(u16 *)entry & 0x7FFF;
    D_L01_001E0210 = moby_index;
    D_L01_001E0214 = D_L01_001E001C + (moby_index << 8);
    *out = D_L01_001E0214;
    dead = (s8)D_L01_001E0214[32] < 0;
    if (!include_dead) {
        if (!exclude_live && !dead) goto found;
    } else if (!exclude_live || dead) {
        goto found;
    }
    return func_L01_00445D30(out, D_L01_001E0214, include_dead, exclude_live);
found:
    return 0;
}
/* localdecomp:end func_L01_00445C48 */

/* localdecomp:start func_L01_00445D30 */
extern u8 *D_L01_001E0214;
extern s32 D_L01_001E0058;
extern s16 *D_L01_001E020C;
extern s16 *D_L01_0021DE20[];
extern u8 *D_L01_001E001C;
extern u16 D_L01_001E0210;
/* Continues a moby group iteration after the moby start, with the same filter as the
   first-member call; if start is not where the iterator stands, it first finds start again in
   its group's list. Returns 0 with the next member in out, or -1 at the end. */
s32 func_L01_00445D30(u8 **out, u8 *start, s32 include_dead, s32 exclude_live) {
    s16 *cursor;
    s32 dead;
    s32 moby_index;
    *out = 0;
    if (start != D_L01_001E0214) {
        if (D_L01_001E0058 < start[33]) {
            goto fail;
        }
        D_L01_001E0214 = 0;
        D_L01_001E020C = D_L01_0021DE20[start[33]];
        if (D_L01_001E020C == 0) {
        fail:
            return -1;
        }
        D_L01_001E020C = D_L01_001E020C - 1;
        do {
            cursor = D_L01_001E020C;
            D_L01_001E020C = cursor + 1;
            moby_index = cursor[1] & 0x7FFF;
            D_L01_001E0210 = moby_index;
            D_L01_001E0214 = D_L01_001E001C + (moby_index << 8);
            if (cursor[1] < 0) {
                goto fail;
            }
        } while (start != D_L01_001E0214);
    } else if (*D_L01_001E020C < 0) {
        goto fail;
    }
    do {
        cursor = D_L01_001E020C;
        D_L01_001E020C = cursor + 1;
        moby_index = cursor[1] & 0x7FFF;
        D_L01_001E0210 = moby_index;
        D_L01_001E0214 = D_L01_001E001C + (moby_index << 8);
        *out = D_L01_001E0214;
        dead = (s8)D_L01_001E0214[32] < 0;
        if (!include_dead) {
            if (exclude_live) {
                continue;
            }
            if (!dead) {
                goto ret0;
            }
        } else if (!exclude_live || dead) {
        ret0:
            return 0;
        }
    } while (*D_L01_001E020C >= 0);
    *out = 0;
    return -1;
}
/* localdecomp:end func_L01_00445D30 */

LINKER_REMNANT("asm/levels", func_L01_00445E98);

/* localdecomp:start func_L01_00445EA8 */
/* Takes amount off the counter held in the top byte of the word, stopping at 0, and returns 1
   when it has reached 0. */
s32 func_L01_00445EA8(s32 *packed, s32 amount) {
    s32 word = *packed;
    s32 count = (word >> 24) - amount;
    if (count < 0) {
        count = 0;
    }
    *packed = (word & 0xFFFFFF) | (count << 24);
    return count == 0;
}
/* localdecomp:end func_L01_00445EA8 */

/* localdecomp:start func_L01_00445EE0 */
/* Returns the highest z a jump reaches when it moves up by the vertical speed once a tick and
   loses gravity each time, and stores the number of ticks to the top in ticks_out if given.
   Probably used to predict jump apexes. */
f32 func_L01_00445EE0(f32 *position, f32 *velocity, s32 *ticks_out, f32 gravity) {
    f32 speed_z = velocity[2];
    f32 start_z = position[2];
    s32 ticks = (s32)(speed_z / gravity);
    f32 apex_z = start_z + speed_z * (f32)ticks - (f32)((ticks * ticks + ticks) >> 1) * gravity;
    if (ticks_out != 0) {
        *ticks_out = ticks;
    }
    return apex_z;
}
/* localdecomp:end func_L01_00445EE0 */

/* localdecomp:start func_L01_00445F40 */
extern u8 D_L01_001FDBD0[];
extern u8 *D_L01_001FD180[];
extern void func_003C29B0(u8 *);
extern void func_003C7C38(u8 *);
/* Gives a moby another class and that class's model, keyframes, scale and flags. Returns 0 if it
   already has that class, else 1. */
s32 func_L01_00445F40(u8 *moby, s32 oclass) {
    u8 *class_data;
    u8 *new_class_data;

    if (*(s16 *)(moby + 170) == oclass) {
        return 0;
    }
    *(s16 *)(moby + 170) = oclass;
    moby[34] = D_L01_001FDBD0[(s16)oclass];

    *(u8 **)(moby + 36) = D_L01_001FD180[moby[34]];
    func_003C29B0(moby);
    class_data = *(u8 **)(moby + 36);
    moby[98] = class_data[14];
    *(f32 *)(moby + 44) = *(f32 *)(class_data + 36);
    if (*(s32 *)(moby + 152) != 0) {
        *(s32 *)(moby + 152) = *(s32 *)(class_data + 16);
    }
    moby[97] = 255;
    new_class_data = *(u8 **)(moby + 36);
    if (new_class_data != 0) {
        if (*(s32 *)(new_class_data + 64) != 0) {
            *(u16 *)(moby + 52) |= 0x10;
            *(s32 *)(moby + 120) = *(s32 *)(new_class_data + 64);
        }
        if ((*(u8 **)(moby + 36))[15] != 0) {
            moby[111] = 24;
            *(u16 *)(moby + 52) |= 0x400;
            *(s32 *)(moby + 112) = 0;
            *(s32 *)(moby + 116) = 0;
            moby[189] = 0;
        }
        if ((*(u8 **)(moby + 36))[6] != 0) {
            moby[99] = 24;
        }
    }
    func_003C7C38(moby);
    return 1;
}
/* localdecomp:end func_L01_00445F40 */

/* localdecomp:start func_L01_00446058 */
extern void func_003C7C38(u8 *);
extern void func_003C29B0(u8 *);
extern u8 *D_L01_001FD180[];
typedef struct { u8 p0[0x6]; u8 b6; u8 p7[7]; u8 bE; u8 bF; s32 w10; u8 p14[0x2C]; s32 w40; } S_442F20;
typedef struct {
    u8 p0[0x22]; u8 b22; u8 p23; S_442F20 *w24; u8 p28[0xC]; u16 h34; u8 p36[0x2B]; u8 b61; u8 b62; u8 b63;
    u8 p64[0xB]; u8 b6F; u8 p70[4]; s32 w74; s32 w78; u16 h7C; u8 p7E[0x1A]; s32 w98; u8 p9C[0xE]; s16 hAA;
} P_442F20;
extern u8 D_L01_001FDBD0[];
extern void func_L01_00443EA0(s32, s32);
extern void func_L01_00439880(P_442F20 *, u16 *, s32 *);

/* Changes a moby's class and resets everything that follows from the class: model, collision,
   mode flags, joint layers and bounds. Returns 0 if it already has that class, else 1. */
s32 func_L01_00446058(P_442F20 *moby, s32 oclass, s32 mode) {
    struct { u16 h; u16 pad; s32 w; } tmp;
    if (moby->hAA == oclass) {
        return 0;
    }
    moby->hAA = oclass;
    moby->b22 = D_L01_001FDBD0[(s16)oclass];
    moby->w24 = ((S_442F20 * *)&D_L01_001FD180)[moby->b22];
    moby->b61 = 0xFF;
    func_L01_00443EA0(oclass, mode);
    ((void (*)(P_442F20 *))func_003C29B0)(moby);
    moby->b62 = moby->w24->bE;
    if (moby->w98 != 0) {
        moby->w98 = moby->w24->w10;
    }
    if (moby->w24 != 0) {
        if (moby->w24->w40 != 0) {
            moby->h34 |= 0x10;
            moby->w78 = moby->w24->w40;
        } else {
            moby->w78 = 0;
            moby->h34 &= ~0x10;
        }
        if (moby->w24->bF != 0) {
            moby->b6F = 0x18;
            moby->h34 |= 0x400;
        } else {
            moby->b6F = 0;
            moby->h34 &= ~0x400;
            moby->w74 = 0;
        }
        if (moby->w24->b6 != 0) {
            moby->b63 = 0x18;
        } else {
            moby->b63 = 0;
        }
        if (moby->h7C != 0) {
            func_L01_00439880(moby, &tmp.h, &tmp.w);
            moby->h7C = tmp.h;
        }
    }
    ((void (*)(P_442F20 *))func_003C7C38)(moby);
    return 1;
}
/* localdecomp:end func_L01_00446058 */

LINKER_REMNANT("asm/levels", func_L01_004461B0);

/* localdecomp:start func_L01_004461B8 */
/* Solves a x^2 + b x + c = 0. A zero discriminant gives one root in root1 and returns 1;
   otherwise both roots are stored, the larger first, and it returns 2 if the discriminant is
   positive or 0 if negative (the roots then come from the absolute value). */
s32 func_L01_004461B8(f32 *root1, f32 *root2, f32 a, f32 b, f32 c) {
    f32 discriminant = b * b - a * 4.0f * c;
    f32 root_of_discriminant;
    f32 x1;
    f32 x2;
    f32 t;
    if (discriminant == 0.0f) {
        *root1 = -b / (a + a);
        return 1;
    }
    root_of_discriminant = sqrt_asm(fabs_asm(discriminant));
    x1 = (-b + root_of_discriminant) / (a + a);
    x2 = (-b - root_of_discriminant) / (a + a);
    *root1 = x1;
    *root2 = x2;
    t = *root1;
    if (t < x2) {
        *root2 = t;
        *root1 = x2;
    }
    return discriminant > 0.0f ? 2 : 0;
}
/* localdecomp:end func_L01_004461B8 */
