#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/gameplay/ground_height_under.h"
#include "vu0.h"

/* localdecomp:start func_L01_004463D0 */
extern void raycast_down_height_front(s32, s32, s32, f32);

/* Returns the ground height under a point, probably with collision mask 32. It is declared void:
   the height stays in f0 for callers that declare a result. */
void ground_height_under(s32 point) {
    raycast_down_height_front(point, 32, 0, 0.5f);
}
/* localdecomp:end func_L01_004463D0 */

/* localdecomp:start func_L01_004463F8 */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} PolygonPoint;

/* Returns 1 if the point lies inside the polygon in x and y, counting how many edges a ray
   towards -x crosses. */
s32 point_in_polygon_xy(PolygonPoint *point, PolygonPoint *vertices, s32 count) {
    s32 i;
    s32 next = 0;
    s32 inside = 0;

    for (i = 0; i < count; i++) {
        next++;
        if (next == count) {
            next = 0;
        }
        if ((vertices[i].y < point->y && point->y <= vertices[next].y) || (vertices[next].y < point->y && point->y <= vertices[i].y)) {
            if (vertices[i].x + (point->y - vertices[i].y) / (vertices[next].y - vertices[i].y) * (vertices[next].x - vertices[i].x) < point->x) {
                inside = !inside;
            }
        }
    }
    return inside;
}
/* localdecomp:end func_L01_004463F8 */

/* localdecomp:start func_L01_004464C8 */
#include "vu0.h"
extern void vec_scale(void *, void *, f32);

typedef struct { vu0_q q; } vu0_s_004464C8;
static __inline__ void vec_seq_004464C8(vu0_v4 *A, vu0_v4 *B, vu0_v4 *C, vu0_v4 *D, vu0_v4 *E, vu0_v4 *N, vu0_v4 *pr, vu0_v4 *p, vu0_v4 *q, vu0_v4 *r) {
    vu0_q a, b;

    __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*q));
    ((vu0_s_004464C8 *)A)->q = a;
    __asm__("lqc2 %0, %1" : "+j"(a) : "m"(*p));
    b = ((vu0_s_004464C8 *)A)->q;
    __asm__("vsub.xyz %0, %0, %1" : "+j"(b) : "j"(a));
    __asm__("sqc2 %1, %0" : "=m"(*A) : "j"(b));
    __asm__("lqc2 %0, %1" : "+j"(a) : "m"(*p));
    __asm__("lqc2 %0, %1" : "+j"(b) : "m"(*r), "j"(a), "j"(a), "j"(a));
    __asm__("sqc2 %1, %0" : "=m"(*B) : "j"(b), "j"(a), "j"(a), "j"(a));
    __asm__("lqc2 %0, %1" : "+j"(b) : "m"(*A));
    __asm__("sqc2 %1, %0" : "=m"(*C) : "j"(b));
    __asm__("lqc2 %0, %1" : "+j"(b) : "m"(*B));
    __asm__("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
    __asm__("sqc2 %1, %0" : "=m"(*pr) : "j"(a));
    __asm__("lqc2 %0, %1" : "+j"(b) : "m"(*r));
    __asm__("lqc2 %0, %1" : "+j"(a) : "m"(*r));
    ((vu0_s_004464C8 *)D)->q = a;
    E->x = C->y;
    E->y = -C->x;
    __asm__("lqc2 %0, %1" : "+j"(a) : "m"(*E));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(b) : "j"(a));
    __asm__("sqc2 %1, %0" : "=m"(*E) : "j"(b));
    __asm__("lqc2 %0, %1" : "+j"(a) : "m"(*E));
    __asm__("lqc2 %0, %1" : "+j"(b) : "m"(*D));
    __asm__("vsub.xyz %0, %1, %0" : "+j"(a) : "j"(b));
    __asm__("sqc2 %1, %0" : "=m"(*N) : "j"(a));
}
/* Finds the point on the segment p to q nearest to r as seen from above, stores it in out and
   returns the unclamped parameter along p to q. A segment with almost no horizontal length gives
   p and 0. */
f32 segment_closest_point_xy(vu0_v4 *out, vu0_v4 *start, vu0_v4 *end, vu0_v4 *point) {
    vu0_v4 segment, normal, from_point, E, B, D, A;
    f32 denom, t, clamped;
    vec_seq_004464C8(&A, &B, &segment, &D, &E, &normal, &from_point, start, end, point);
    /* N is C turned a quarter turn, so this is minus the squared xy length of C. */
    denom = segment.y * normal.x - segment.x * normal.y;
    if (fabs_asm(denom) < 0.0001f) {
        *out = *start;
        return 0.0f;
    }
    denom = 1.0f / denom;
    t = normal.y * from_point.x - normal.x * from_point.y;
    t *= denom;
    clamped = t;
    if (clamped < 0.0f) {
        clamped = 0.0f;
    }
    if (1.0f < clamped) {
        clamped = 1.0f;
    }
    vec_scale(out, &segment, clamped);
    vec_add_ba(out, out, start);
    return t;
}
/* localdecomp:end func_L01_004464C8 */

/* localdecomp:start func_L01_00446630 */
extern f32 vec3_dot(void *, void *);
extern void vec_scale(void *, void *, f32);

/* Finds the point on the segment from p to a that is nearest to b, stores it in out and returns
   how far along it lies, from 0 to 1. */
f32 segment_closest_point(vu0_v4 *out, vu0_v4 *start, vu0_v4 *end, vu0_v4 *point) {
    vu0_v4 segment;
    vu0_v4 to_point;
    vu0_q qa, qb, qp, qp2, r1, r2;
    f32 t;

    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*end));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*point));
    __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(*start));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(r1) : "j"(qa), "j"(qp));
    __asm__("lqc2 %0, %1" : "=j"(qp2) : "m"(*start));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(r2) : "j"(qb), "j"(qp2));
    __asm__("sqc2 %1, %0" : "=m"(segment) : "j"(r1));
    __asm__("sqc2 %1, %0" : "=m"(to_point) : "j"(r2));
    t = vec3_dot(&segment, &to_point) / vec3_dot(&segment, &segment);
    t = t < 0.0f ? 0.0f : t;
    t = 1.0f < t ? 1.0f : t;
    vec_scale(&segment, &segment, t);
    vec_add_ab(out, start, &segment);
    return t;
}
/* localdecomp:end func_L01_00446630 */

/* localdecomp:start func_L01_00446720 */
/* Returns 1 if the moby can take damage: it has a record at +0x98 whose word at +8 is set. From
   rac2-decomp's func_L00_0031BE88. */
s32 moby_damageable(char *moby) {
    if (*(s32 **)(moby + 0x98) != 0 && *(s32 *)(*(char **)(moby + 0x98) + 8) != 0)
        return 1;
    return 0;
}
/* localdecomp:end func_L01_00446720 */

/* localdecomp:start func_L01_00446748 */
/* Fills a damage record with no push: the attacker, its flags and the damage. */
void damage_info_fill_unpushed(u8 *info, s32 attacker, s32 flags, f32 damage) {
    *(s32 *)(info + 0x10) = attacker;
    qzero(info);
    *(s32 *)(info + 0x14) = flags;
    *(f32 *)(info + 0x1c) = damage;
    *(s32 *)(info + 0x20) = 0;
}
/* localdecomp:end func_L01_00446748 */

/* localdecomp:start func_L01_00446760 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_443;
typedef struct { V4_443 v; s32 a; s32 b; s32 pad; f32 f; s32 one; } S443;
/* Fills the damage record a hit passes to its target: attacker, flags, damage and push vector. */
void damage_info_fill(S443 *info, s32 attacker, s32 flags, f32 damage, V4_443 *push) {
    info->a = attacker;
    info->b = flags;
    info->f = damage;
    info->one = 1;
    info->v = *push;
}
/* localdecomp:end func_L01_00446760 */

/* localdecomp:start func_L01_00446780 */




typedef int TI128_00446780 __attribute__((mode(TI)));
typedef union { TI128_00446780 q; float f[4]; } Vector_00446780;

typedef struct { int a,b,c,d; } __attribute__((aligned(16))) Quad16_00446780;
/* Known 36-byte query fields; alignment supplies the measured 48-byte slot. */
typedef struct {
    Vector_00446780 direction;
    int owner, queryMode;
    u8 first, second;
    u16 objectId;
    float distance;
    int enabled;
} CollisionQuery_00446780;
/* Damages everything within radius of start, pushing it along the attacker's facing and upwards,
   scaled by scale. An attacker with mode flag 0x100 takes the facing from its matrix, others
   from their yaw. Returns the collision result. */
int ball_damage_pushed(void *attacker, f32 radius, f32 *start, s32 damage_flags, f32 damage, f32 push_strength,
                      s32 first, s32 second, s32 collision_mask) {
    extern void vec_set_length(void *, void *, float);
    extern void damage_info_fill(S443 *, s32, s32, f32, V4_443 *);
    extern float fast_cos(float);
    extern float fast_sin(float);
    extern void vec_scale(void *, void *, float);
    extern int ball_damage(void *, float, int, char *, void *);
    char *moby = attacker;
    Vector_00446780 push;
    CollisionQuery_00446780 query;
    if (*(u16 *)(moby + 0x34) & 0x100) {
        vec_set_length(&push, moby + 0xE0, 0.25f);
        __asm__(
            "lqc2 $vf1, %1\n"
            "lqc2 $vf2, %2\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "=m" (push)
            : "m" (push), "m" (*(Vector_00446780 *)(moby + 0xC0))
            : "vf1", "vf2");
    } else {
        push.f[0] = fast_cos(*(float *)(moby + 0xF8));
        push.f[1] = fast_sin(*(float *)(moby + 0xF8));
        push.f[2] = 1.0f;
    }
    vec_scale(&push, &push, push_strength);
    push.f[3] = 5627.9248046875f;
    damage_info_fill((S443 *)&query, (s32)moby, damage_flags, damage, (V4_443 *)&push);
    query.first = first;
    query.second = second;
    query.objectId = *(u16 *)(moby + 0xAA);
    return ball_damage(start, radius, collision_mask, moby, &query);
}
/* localdecomp:end func_L01_00446780 */

/* localdecomp:start func_L01_004468C8 */
extern void moby_point_position(void *, int, float *);
extern int ball_damage_pushed(void *, float, float *, int, float, float, int, int, int);

/* Runs an attack ball at one of the moby's joint points: finds the point's world position and
   damages what lies within x of it. From rac2-decomp's func_002A8D70. */
int ball_damage_pushed_at_joint(void *moby, int joint, float radius, int damage_flags, float damage, float push_strength, int first, int second, int collision_mask)
{
    float position[4];
    moby_point_position(moby, joint, position);
    return ball_damage_pushed(moby, radius, position, damage_flags, damage, push_strength, first, second, collision_mask);
}
/* localdecomp:end func_L01_004468C8 */

LINKER_REMNANT("asm/levels", func_L01_00446970);

/* localdecomp:start func_L01_00446978 */
#include "vu0.h"

typedef struct {
    vu0_q v0;
    s32 attacker;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 damage;
    s32 w20;
    f32 f24;
    s32 w28;
} DamageRecord;

typedef struct {
    vu0_q v0;
    vu0_q push;
    s32 attacker;
    s32 flags;
    u8 b28;
    u8 b29;
    u16 h2A;
    f32 damage;
    s32 w30;
    f32 f34;
    u8 *victim;
    s32 w3C;
} QueuedDamage;

typedef struct {
    u8 pad0[20];
    s32 next;
} DamageQueue;

extern DamageQueue coll_result_00446978;
extern QueuedDamage damage_queue_entries_00446978[];

/* Queues a damage record against a moby in the 64-entry ring. A moby keeps one pending record: a
   hit at least as strong takes a new slot and keeps the old flags, a weaker one only adds its
   flags. */
void damage_queue(u8 *moby, DamageRecord *info) {
    s32 slot = coll_result_00446978.next;
    s32 flags = 0;
    QueuedDamage *entry;
    QueuedDamage *pending;

    if (moby[168] != 255) {
        pending = &damage_queue_entries_00446978[moby[168]];
        if (pending->victim == moby) {
            if (pending->damage > info->damage) {
                pending->flags |= info->flags;
                return;
            }
            flags = pending->flags;
        }
    }
    entry = &damage_queue_entries_00446978[slot];
    qzero(&entry->v0);
    damage_queue_entries_00446978[slot].push = info->v0;
    entry->flags = info->flags | flags;
    entry->attacker = info->attacker;
    entry->b28 = info->b18;
    entry->b29 = info->b19;
    entry->h2A = info->h1A;
    entry->damage = info->damage;
    entry->f34 = info->f24;
    entry->w30 = info->w20;
    entry->victim = moby;
    entry->w3C = info->w28;
    moby[168] = slot;
    coll_result_00446978.next = (slot + 1) & 63;
}
/* localdecomp:end func_L01_00446978 */

/* localdecomp:start func_L01_00446A70 */
typedef int u128_443938 __attribute__((mode(TI)));

typedef struct {
    u128_443938 v0;
    u128_443938 push;
    s32 attacker;
    s32 flags;
    u8 b28;
    u8 pad29[3];
    f32 damage;
    s32 has_push;
    f32 f34;
    u8 *victim;
    s32 w3C;
} Entry_443938;

typedef struct {
    u8 pad0[20];
    s32 next;
} Ring_443938;

extern Ring_443938 coll_result;
extern Entry_443938 damage_queue_entries[];
extern f32 vec_length(u128_443938 *a0);

/* Queues damage against a moby from separate values (attacker, flags, position, push and
   amount). A pending hit that is stronger only gains the new flags. */
void damage_queue_add(u8 *moby, s32 attacker, s32 hit_flags, u128_443938 *position, u128_443938 *push, f32 damage) {
    s32 slot = coll_result.next;
    s32 flags = 0;
    Entry_443938 *entry;
    Entry_443938 *pending;

    if (moby[168] != 255) {
        pending = &damage_queue_entries[moby[168]];
        if (pending->victim == moby) {
            if (damage < pending->damage) {
                pending->flags |= hit_flags;
                return;
            }
            flags = pending->flags;
        }
    }
    entry = &damage_queue_entries[slot];
    entry->flags = hit_flags | flags;
    entry->attacker = attacker;
    entry->b28 = 0;
    entry->victim = moby;
    entry->f34 = entry->damage = damage;
    entry->w3C = 0;
    if (vec_length(push) > 0.0001f) {
        entry->has_push = 1;
    } else {
        entry->has_push = 0;
    }
    damage_queue_entries[slot].v0 = *position;
    damage_queue_entries[slot].push = *push;
    moby[168] = slot;
    coll_result.next = (slot + 1) & 63;
}
/* localdecomp:end func_L01_00446A70 */

/* localdecomp:start func_L01_00446BC8 */
extern void damage_queue_add(u8 *a0, s32 a1, s32 a2, u128_443938 *a3, u128_443938 *t0, f32 f);
extern s8 zero_vector;

/* Queues damage against a moby with a zero push vector. From rac2-decomp's func_002A90C8. */
void damage_queue_add_unpushed(u8 *moby, s32 attacker, s32 flags, u128_443938 *position, f32 damage) {
    damage_queue_add(moby, attacker, flags, position, (u128_443938 *)&zero_vector, damage);
}
/* localdecomp:end func_L01_00446BC8 */

/* localdecomp:start func_L01_00446BF0 */
#include "vu0.h"
static __inline__ void vec_add_copy_00446BF0(void *d, void *a, void *b, void *cd, void *cs) {
    vu0_q x, y;
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(y) : "j"(x));
    __asm__("lqc2 %0, %1" : "+j"(x) : "m"(*(vu0_v4 *)cs));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)cd) : "j"(x));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(y));
}
static __inline__ void vec_add_l_00446BF0(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b), "j"(qa), "j"(qa));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(qr));
}
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
/* Tests a swing for hits: steps between the two ends' old positions (p, q) and new ones (a, b),
   casting a line between the interpolated points. Returns 1 at the first line that hits, else 0. */
s32 wrench_sweep_test(f32 *new_start, f32 *new_end, f32 *old_start, f32 *old_end, void *skip_moby, s32 damage_info, s32 steps) {
    vu0_v4 start_motion, end_motion, line_start, line_end, qv;
    f32 step = 1.0f / (f32)steps;
    f32 t = step;
    s32 i;

    vec_sub_ba(&start_motion, new_start, old_start);
    vec_sub_ab(&end_motion, new_end, old_end);
    for (i = 0; i < steps; i++) {
        vec_scale(&line_start, &start_motion, t);
        vec_scale(&line_end, &end_motion, t);
        vec_add_copy_00446BF0(&line_start, &line_start, old_start, &qv, old_end);
        vec_add_l_00446BF0(&line_end, &line_end, &qv);
        if (coll_line(&line_start, &line_end, 0, skip_moby, damage_info) != 0) {
            return 1;
        }
        t += step;
    }
    return 0;
}
/* localdecomp:end func_L01_00446BF0 */
