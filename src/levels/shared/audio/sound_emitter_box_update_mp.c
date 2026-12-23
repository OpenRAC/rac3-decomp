#include "common.h"

/* localdecomp:start func_L39_00573DE0 */
#include "vu0.h"

typedef struct Ent_00573DE0 {
    f32 near_distance;
    f32 far_distance;
    u8 pad8[4];
    s32 volume;
    u8 pad10[8];
    u8 flags;
    u8 pad19[7];
} Ent_00573DE0;

extern s32 D_L39_0024BB6C;
extern u8 D_L39_0024DE00[];
extern u8 D_001FE020[];
extern u8 D_001FE100[];
extern f32 func_0038D000(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern s32 func_0038CAD0(void *);
extern s32 func_L39_005F35D8(s32, s32, void *, s32);
extern void func_L39_005F3088(s32);
extern s32 func_L39_005F3760(u32, s32);
extern s32 func_L39_005B4398(s32);

/* Update of a box-shaped sound emitter with falloff. With the listener inside, it plays the
   sound without a position; outside, it places the sound at the nearest point of the box and
   fades it with distance, crossfading between the two near the edge and stopping beyond the far
   distance. */
void func_L39_00573DE0(u8 *emitter) {
    s32 *pvars = *(s32 **)(emitter + 8);
    vu0_v4 to_listener;
    vu0_v4 local;
    vu0_v4 offset;
    Ent_00573DE0 *sound_def;
    s32 inside;
    s32 flags;
    f32 falloff;
    f32 distance;
    s32 ambient_volume;
    s32 point_volume;
    vu0_q qa, qb;

    if (pvars[6] == 0) return;
    if (pvars[0] == -1) return;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(emitter + 0x40)));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)D_L39_0024DE00));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(to_listener) : "j"(qa));
    to_listener.w = 0;
    inside = 1;
    func_0038D000(&local, &to_listener, emitter + 0x50);
    if (local.x > 1.0f) {
        local.x = 1.0f;
        inside = 0;
    }
    if (local.x < -1.0f) {
        local.x = -1.0f;
        inside = 0;
    }
    if (local.y > 1.0f) {
        local.y = 1.0f;
        inside = 0;
    } else if (local.y < -1.0f) {
        local.y = -1.0f;
        inside = 0;
    }
    if (local.z > 1.0f) {
        local.z = 1.0f;
        inside = 0;
    } else if (local.z < -1.0f) {
        local.z = -1.0f;
        inside = 0;
    }
    sound_def = (Ent_00573DE0 *)(pvars[0] * 32 + D_L39_0024BB6C);
    flags = 0;
    if (sound_def->flags) flags |= 4;
    if (inside == 1) {
        {
            s32 idx = pvars[4];
            u8 *slot;

            if (idx != -1) {
                slot = D_001FE020 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == emitter && slot[0xD0]) func_L39_005F3088(idx);
            }
        }
        pvars[4] = -1;
        {
            s32 idx = pvars[5];
            u8 *slot;

            if (idx == -1 || (slot = D_001FE020 + (idx << 7), *(u8 **)(slot + 0x100) != emitter) || slot[0xD0] == 0) {
                if (func_0038CAD0(pvars + 3)) {
                    pvars[5] = func_L39_005F35D8(pvars[0], flags | 0x110, emitter, 0x400);
                    if (pvars[2] > 0) {
                        pvars[3] = (s32)((pvars[1] + func_L39_005B4398(pvars[2] - pvars[1])) * 50.0f);
                    }
                }
            } else {
                func_L39_005F3760(idx, sound_def->volume);
            }
        }
        return;
    }
    falloff = 1.0f;
    func_0038D000(&local, &local, emitter + 0x10);
    {
        vu0_q pa, pb;

        __asm__("lqc2 %0, %1" : "=j"(pb) : "m"(*(vu0_v4 *)(emitter + 0x40)));
        __asm__("lqc2 %0, %1" : "=j"(pa) : "m"(local));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(pa) : "j"(pa), "j"(pb));
        __asm__("sqc2 %1, %0" : "=m"(local) : "j"(pa));
    }
    {
        vu0_q ra, rb;

        __asm__("lqc2 %0, %1" : "=j"(ra) : "m"(*(vu0_v4 *)D_L39_0024DE00));
        __asm__("lqc2 %0, %1" : "=j"(rb) : "m"(local));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(ra) : "j"(ra), "j"(rb));
        __asm__("sqc2 %1, %0" : "=m"(offset) : "j"(ra));
    }
    distance = func_0038CEA8(&offset);
    if (sound_def->far_distance < distance) {
        {
            s32 idx = pvars[4];
            u8 *slot;

            if (idx != -1) {
                slot = D_001FE020 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == emitter && slot[0xD0]) func_L39_005F3088(idx);
            }
        }
        pvars[4] = -1;
        {
            s32 idx = pvars[5];
            u8 *slot;

            if (idx != -1) {
                slot = D_001FE020 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == emitter && slot[0xD0]) func_L39_005F3088(idx);
            }
        }
        pvars[5] = -1;
    } else {
        falloff = distance * (falloff / (sound_def->far_distance - sound_def->near_distance));
    }
    if (falloff < 0.2f) {
        f32 t = (0.2f - falloff) * 5.0f;
        f32 u = 1.0f - t;
        f32 k = sound_def->volume / sqrt_asm(t * t + u * u);

        point_volume = t * k;
        ambient_volume = u * k;
        {
            s32 idx = pvars[5];
            u8 *slot;

            if (idx == -1 || (slot = D_001FE020 + (idx << 7), *(u8 **)(slot + 0x100) != emitter) || slot[0xD0] == 0) {
                pvars[5] = func_L39_005F35D8(pvars[0], flags | 0x110, emitter, 0x400);
            }
        }
        func_L39_005F3760(pvars[5], point_volume);
    } else {
        {
            s32 idx = pvars[5];
            u8 *slot;

            if (idx != -1) {
                slot = D_001FE020 + (idx << 7);
                if (*(u8 **)(slot + 0x100) == emitter && slot[0xD0]) {
                    func_L39_005F3088(idx);
                    pvars[5] = -1;
                }
            }
        }
        ambient_volume = sound_def->volume * (1.0f - falloff);
    }
    {
        s32 idx = pvars[4];
        u8 *slot;

        if (idx == -1 || (slot = D_001FE020 + (idx << 7), *(u8 **)(slot + 0x100) != emitter) || slot[0xD0] == 0) {
            if (ambient_volume > 0) pvars[4] = func_L39_005F35D8(pvars[0], flags | 0x10, emitter, 0x400);
        }
    }
    if (pvars[4] != -1) {
        *(vu0_q *)(D_001FE100 + (pvars[4] << 7)) = *(vu0_q *)&local;
    }
    func_L39_005F3760(pvars[4], ambient_volume);
}
/* localdecomp:end func_L39_00573DE0 */

/* localdecomp:start func_L39_00574308 */
#include "vu0.h"

typedef struct {
    s32 sound_index;
    s32 min_delay;
    s32 max_delay;
    s32 delay_timer;
    s32 slot;
} Sub_00574308;
typedef struct { f32 x, y, z; s32 w; } __attribute__((aligned(16))) V_00574308;

extern u8 D_L39_0024DE00[];
extern u8 D_001FE020[];
extern s32 func_L39_005F35D8(s32, s32, void *, s32);
extern f32 func_0038D000(void *, void *, void *);
extern s32 func_0038CAD0(void *);
extern f32 func_L39_005B4410(f32, f32);
extern s32 func_L39_005B4398(s32);

/* Update of a box sound emitter that plays one-shot sounds at random points inside the box:
   while the listener is within the box plus a margin, a finished sound is restarted somewhere
   else after a random delay. */
void func_L39_00574308(u8 *emitter) {
    V_00574308 to_listener;
    V_00574308 range;
    V_00574308 local_listener;
    V_00574308 local_range;
    V_00574308 point;
    vu0_q qa, qs, qv, qp;
    Sub_00574308 *pvars;
    f32 radius;
    u8 *slot;
    s32 new_slot;

    __asm__("lqc2 %0, %1" : "=j"(qs) : "m"(*(vu0_v4 *)D_L39_0024DE00));
    pvars = *(Sub_00574308 **)(emitter + 8);
    radius = *(f32 *)(emitter + 0xC);
    range.x = radius;
    range.y = radius;
    range.z = radius;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(emitter + 0x40)));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qs) : "j"(qs), "j"(qa));
    __asm__("sqc2 %1, %0" : "=m"(to_listener) : "j"(qs));
    to_listener.w = 0;
    func_0038D000(&local_listener, &to_listener, emitter + 0x50);
    func_0038D000(&local_range, &range, emitter + 0x50);
    if (fabs_asm(local_range.x) + 1.0f >= fabs_asm(local_listener.x)
        && fabs_asm(local_range.y) + 1.0f >= fabs_asm(local_listener.y)
        && fabs_asm(local_range.z) + 1.0f >= fabs_asm(local_listener.z)) {
        slot = D_001FE020 + (pvars->slot << 7);
        if (*(u8 **)(slot + 0x100) == emitter && *(slot + 0xD0) != 0) {
            return;
        }
        if (func_0038CAD0(&pvars->delay_timer) != 0) {
            new_slot = func_L39_005F35D8(pvars->sound_index, 0, emitter, 0x400);
            pvars->slot = new_slot;
            if (new_slot != -1) {
                point.x = func_L39_005B4410(-1.0f, 1.0f);
                point.y = func_L39_005B4410(-1.0f, 1.0f);
                point.z = func_L39_005B4410(-1.0f, 1.0f);
                func_0038D000(&point, &point, emitter + 0x10);
                __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(*(vu0_v4 *)(emitter + 0x40)));
                __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(point));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qv) : "j"(qv), "j"(qp));
                __asm__("sqc2 %1, %0" : "=m"(point) : "j"(qv));
                *(vu0_q *)(D_001FE020 + (pvars->slot << 7) + 0xE0) = *(vu0_q *)&point;
            }
            if (pvars->max_delay > 0) {
                pvars->delay_timer = (s32)((f32)(pvars->min_delay + func_L39_005B4398(pvars->max_delay - pvars->min_delay)) * 50.0f);
            }
        } else {
            pvars->slot = -1;
        }
    }
}
/* localdecomp:end func_L39_00574308 */

/* localdecomp:start func_L39_00574518 */
#include "vu0.h"

extern s32 D_002412DC;
__asm__(".extern D_002412DC, 16");
extern s32 *D_00241120;
extern u8 *func_L39_0061BF38(s32);
extern f32 func_0038D000(void *, void *, void *);
extern void func_L39_005F38D0(s32, s32, s32, s32, s32);

/* Sets the sound effect settings (probably reverb) of a box zone. In levels 0x30 and 0x15 they
   apply everywhere; otherwise, with one player, the depth rises across the box along its x axis,
   and on leaving it stays full or drops to nothing according to the side left. */
void func_L39_00574518(u8 *zone)
{
    u8 *pvars = *(u8 **)(zone + 8);
    vu0_v4 to_hero;
    vu0_v4 local;
    vu0_v4 hero_pos;
    s32 depth;

    if (D_002412DC == 0x30 || D_002412DC == 0x15) {
        func_L39_005F38D0(0, pvars[0], *(s32 *)(pvars + 4), pvars[1], pvars[2]);
        return;
    }
    if (*D_00241120 < 2) {
        *(vu0_q *)&hero_pos = *(vu0_q *)(func_L39_0061BF38(0) + 0xA0);
        vec_sub_ba(&to_hero, &hero_pos, zone + 0x40);
        to_hero.w = 0.0f;
        func_0038D000(&local, &to_hero, zone + 0x50);
        if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
            depth = (f32)*(s32 *)(pvars + 4) * ((local.x + 1.0f) * 0.5f);
            if (*(s32 *)(pvars + 4) < depth) {
                depth = *(s32 *)(pvars + 4);
            }
            func_L39_005F38D0((s32)zone, pvars[0], depth, pvars[1], pvars[2]);
            pvars[3] = 1;
        } else if (pvars[3] != 0) {
            if (local.x > 0.0f) {
                func_L39_005F38D0(0, pvars[0], *(s32 *)(pvars + 4), pvars[1], pvars[2]);
            } else {
                func_L39_005F38D0((s32)zone, 0, 0, 0, 0);
            }
            pvars[3] = 0;
        }
    }
}
/* localdecomp:end func_L39_00574518 */

/* localdecomp:start func_L39_005746B8 */
#include "vu0.h"

typedef struct {
    s32 sound_index;
    f32 base_volume;
    s32 slot;
} Sub_005746B8;

typedef struct {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0xF];
    vu0_v4 posE0;
    u8 padF0[0x10];
    void *p100;
} Slot_005746B8;

extern u8 D_L39_0024DE00[];
extern u8 D_001FE020[];
extern s32 func_L39_005F35D8(s32, s32, void *, s32);
__asm__(".extern D_L39_0024B798, 4");
__asm__(".extern D_001D5A8C_sda, 4");
extern f32 D_L39_0024B798 __attribute__((section(".sdata")));   /* level data: $gp + 0x37D8 in level 39 */
extern f32 D_001D5A8C_sda;
typedef struct {
    u8 pad0[0x148];
    f32 f148;
} G_005746B8;
extern G_005746B8 D_L39_0024DCC0;
extern void func_0038D890(void *, void *, void *, f32);
extern f32 func_L01_00451768(vu0_v4 *);
extern s32 func_L39_005F3760(u32, s32);

/* Update of an ambient sound that follows the listener: samples 20 points on a ring of radius 4
   around it and, the more of them have ground below the listener's height, the louder it gets
   (probably wind). The level is smoothed over time. */
void func_L39_005746B8(u8 *emitter) {
    vu0_v4 ring_point;
    vu0_v4 ring_arm;
    vu0_v4 axis;
    Sub_005746B8 *pvars;
    Slot_005746B8 *sound_slot;
    Slot_005746B8 *current_slot;
    vu0_v4 *pos;
    vu0_q qp, qc;
    f32 open_fraction;
    f32 angle;

    pvars = *(Sub_005746B8 **)(emitter + 8);
    open_fraction = 0.0f;
    ring_arm.x = 4.0f;
    ring_arm.y = 0.0f;
    ring_arm.z = 0.0f;
    ring_arm.w = 1.0f;
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    angle = 0.0f;
    do {
        pos = (vu0_v4 *)D_L39_0024DE00;
        func_0038D890(&ring_point, &ring_arm, &axis, angle);
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(ring_point));
        __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(*pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qc) : "j"(qc), "j"(qp));
        __asm__("sqc2 %1, %0" : "=m"(ring_point) : "j"(qc));
        if (func_L01_00451768(&ring_point) < D_L39_0024DCC0.f148) {
            open_fraction += 0.05f;
        }
        angle += 0.31415927f;
    } while (angle < 6.2831855f);
    if (D_L39_0024B798 < open_fraction) {
        D_L39_0024B798 = D_L39_0024B798 + D_001D5A8C_sda * 0.2f;
    } else {
        D_L39_0024B798 = D_L39_0024B798 - D_001D5A8C_sda * 0.75f;
    }
    if (1.0f < D_L39_0024B798) {
        D_L39_0024B798 = 1.0f;
    } else if (D_L39_0024B798 < 0.0f) {
        D_L39_0024B798 = 0.0f;
    }
    sound_slot = (Slot_005746B8 *)(D_001FE020 + (pvars->slot << 7));
    if (sound_slot->p100 == emitter && sound_slot->bD0 != 0) {
        func_L39_005F3760(pvars->slot, (s32)((pvars->base_volume + D_L39_0024B798) / (pvars->base_volume + 1.0f) * 1024.0f));
    }
    pos = &((Slot_005746B8 *)(D_001FE020 + (pvars->slot << 7)))->posE0;
    *(vu0_q *)pos = *(vu0_q *)D_L39_0024DE00;
    current_slot = (Slot_005746B8 *)(D_001FE020 + (pvars->slot << 7));
    if (current_slot->p100 != emitter || current_slot->bD0 == 0) {
        pvars->slot = func_L39_005F35D8(pvars->sound_index, 0x15, emitter, 0x400);
    }
}
/* localdecomp:end func_L39_005746B8 */
