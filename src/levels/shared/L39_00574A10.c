#include "common.h"

/* declared by functions of L39_00573DE0.c, which this file was cut from */
extern u8 D_L39_0024DE00[];
extern u8 D_001FE100[];
extern u8 D_001FE020[];
extern s32 func_L39_005F35D8(s32, s32, void *, s32);
extern void func_L39_005F3088(s32);

/* localdecomp:start func_L39_00574A10 */
#include "vu0.h"

extern void func_0038D000(void *, void *, void *);
extern void func_L01_0045F1E8(s32 a0, s32 a1);

/* Update of a music trigger box: when the listener leaves the box, requests one of two tracks
   according to the side it left by. */
void func_L39_00574A10(u8 *zone) {
    s32 *pvars = *(s32 **)(zone + 8);
    vu0_v4 to_listener;
    vu0_v4 local;
    vu0_q qa, qb, qr;

    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)D_L39_0024DE00));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(zone + 0x40)));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(to_listener) : "j"(qr));
    to_listener.w = 0;
    func_0038D000(&local, &to_listener, zone + 0x50);
    if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
        pvars[2] = 1;
    } else if (pvars[2] != 0) {
        if (local.x < 0.0f) {
            func_L01_0045F1E8(pvars[1], pvars[4]);
        } else {
            func_L01_0045F1E8(pvars[0], pvars[3]);
        }
        pvars[2] = 0;
    }
}
/* localdecomp:end func_L39_00574A10 */

/* localdecomp:start func_L39_00574AF0 */
#include "vu0.h"

typedef struct Ent_00574AF0 {
    u8 pad0[0xC];
    s32 volume;
    u8 pad10[8];
    u8 flags;
    u8 pad19[7];
} Ent_00574AF0;

extern s32 D_L39_0024BB6C;
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern s32 func_0038CAD0(void *);
extern s32 func_L39_005F1130(void *, s32, f32, f32, f32);
extern s32 func_L39_005F3760(u32, s32);
extern s32 func_L39_005B4398(s32);

/* Update of a box sound emitter whose volume follows distance: full inside the box, falling off
   outside it, with the sound placed at the nearest point of the box. Beyond the radius stored in
   the emitter the sound stops. */
void func_L39_00574AF0(u8 *emitter) {
    s32 *pvars = *(s32 **)(emitter + 8);
    vu0_v4 to_listener;
    vu0_v4 radius_vec;
    vu0_v4 local;
    vu0_v4 local_radius;
    f32 max_distance;
    f32 listener_distance;
    f32 edge_distance;
    s32 flags;
    s32 volume;
    u8 *sound_slot;
    vu0_q qa, qb;

    radius_vec.z = radius_vec.y = radius_vec.x = *(f32 *)(emitter + 0xC);
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)D_L39_0024DE00));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(emitter + 0x40)));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(to_listener) : "j"(qa));
    to_listener.w = 0;
    func_0038D000(&local, &to_listener, emitter + 0x50);
    func_0038D000(&local_radius, &radius_vec, emitter + 0x50);
    max_distance = func_0038CEA8(&local_radius);
    listener_distance = func_0038CEA8(&local);
    if (listener_distance < max_distance) {
        flags = 0x10;
        if (fabs_asm(local.x) <= 1.0f && fabs_asm(local.y) <= 1.0f && fabs_asm(local.z) <= 1.0f) {
            volume = ((Ent_00574AF0 *)D_L39_0024BB6C)[pvars[0]].volume;
        } else {
            if (local.x > 1.0f) {
                local.x = 1.0f;
            } else if (local.x < -1.0f) {
                local.x = -1.0f;
            }
            if (local.y > 1.0f) {
                local.y = 1.0f;
            } else if (local.y < -1.0f) {
                local.y = -1.0f;
            }
            if (local.z > 1.0f) {
                local.z = 1.0f;
            } else if (local.z < -1.0f) {
                local.z = -1.0f;
            }
            edge_distance = func_0038CEA8(&local);
            volume = func_L39_005F1130(&((Ent_00574AF0 *)D_L39_0024BB6C)[pvars[0]], 0, listener_distance, edge_distance, max_distance);
        }
        if (((Ent_00574AF0 *)D_L39_0024BB6C)[pvars[0]].flags) {
            flags = 0x14;
        }
        sound_slot = D_001FE020 + (pvars[4] << 7);
        if (*(u8 **)(sound_slot + 0x100) != emitter || sound_slot[0xD0] == 0) {
            if (func_0038CAD0(pvars + 3)) {
                pvars[4] = func_L39_005F35D8(pvars[0], flags, emitter, volume);
                if (pvars[2] > 0) {
                    pvars[3] = (s32)((pvars[1] + func_L39_005B4398(pvars[2] - pvars[1])) * 50.0f);
                }
            } else {
                pvars[4] = -1;
            }
        }
        if (pvars[4] != -1) {
            func_L39_005F3760(pvars[4], volume);
            func_0038D000(&to_listener, &local, emitter + 0x10);
            {
                vu0_q pa, pb, pr;

                __asm__("lqc2 %0, %1" : "=j"(pb) : "m"(*(vu0_v4 *)(emitter + 0x40)));
                __asm__("lqc2 %0, %1" : "=j"(pa) : "m"(to_listener));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(pr) : "j"(pa), "j"(pb));
                __asm__("sqc2 %1, %0" : "=m"(to_listener) : "j"(pr));
            }
            *(vu0_q *)(D_001FE100 + (pvars[4] << 7)) = *(vu0_q *)&to_listener;
        }
    } else {
        s32 index = pvars[4];
        if (index != -1) {
            u8 *stop_slot = D_001FE020 + (index << 7);
            if (*(u8 **)(stop_slot + 0x100) == emitter && stop_slot[0xD0]) {
                func_L39_005F3088(index);
            }
        }
        pvars[4] = -1;
    }
}
/* localdecomp:end func_L39_00574AF0 */
