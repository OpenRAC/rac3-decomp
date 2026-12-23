#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L14_003622D0 */
typedef struct {
    u8 pad[0x30];
    s32 f30;
    s32 f34;
} S_3622D0;
extern S_3622D0 D_L14_001E6480;
__asm__(".extern D_L14_001DD8CC, 4");
__asm__(".extern D_L14_001DD8D0, 4");
__asm__(".extern D_L14_001DD8D4, 4");
__asm__(".extern D_L14_001DD8D8, 4");
extern s32 D_L14_001DD8CC;
extern s32 D_L14_001DD8D0;
extern f32 D_L14_001DD8D4;
extern f32 D_L14_001DD8D8;
extern s32 func_L01_004BA800(void);
extern u8 *func_L10_00406780(s32);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern void func_0038D308(void *, void *);
extern void func_L14_00361A50(u8 *, u8 *);
extern void func_L01_004450F0(void *, s32, s32);
/* Mode handler of the beam cannon. In cutscenes it aims at the moby of class 0x1C93 on set
   frames or levels out; otherwise it starts a random aim from state 2 and returns from state 6
   to 1. Returns 1 when it changes state. */
s32 func_L14_003622D0(u8 *moby, u8 *pvars) {
    vu0_v4 to_target;
    u8 *target;
    f32 yaw;
    if (func_L01_004BA800() != 0) {
        if (D_L14_001E6480.f30 == 1) {
            if (D_L14_001E6480.f34 == (D_L14_001DD8CC * 5 + 2) / 6) {
                target = func_L10_00406780(0x1C93);
                if (target == 0) {
                    goto state1;
                }
                vec_sub_ab(&to_target, target + 0x10, moby + 0x10);
                to_target.x += D_L14_001DD8D4;
                to_target.z += D_L14_001DD8D8;
                *(f32 *)(pvars + 0x18) = func_0038D160(func_0038CED8(&to_target), to_target.z);
                yaw = func_0038D160(to_target.x, to_target.y);
                *(f32 *)(pvars + 0x1C) = yaw;
                *(f32 *)(moby + 0xF8) = yaw;
                func_0038D308(moby + 0xC0, moby + 0xF0);
                *(s32 *)(pvars + 0x24) = 0;
                *(f32 *)(pvars + 0x1F4) = *(f32 *)(pvars + 0x18);
                *(s32 *)(pvars + 0x20) = 0;
                *(f32 *)(pvars + 0x214) = *(f32 *)(pvars + 0x18);
                goto state1;
            }
            if (D_L14_001E6480.f34 == (D_L14_001DD8D0 * 5 + 2) / 6) {
                target = func_L10_00406780(0x1C93);
                if (target != 0) {
                    vec_sub_ab(&to_target, target + 0x10, moby + 0x10);
                    *(f32 *)(pvars + 0x18) = func_0038D160(func_0038CED8(&to_target), to_target.z);
                    *(f32 *)(pvars + 0x1C) = func_0038D160(to_target.x, to_target.y);
                    func_L01_004450F0(moby, 3, -1);
                return 1;
                }
            }
        } else {
            *(f32 *)(pvars + 0x18) = 0.0f;
            *(f32 *)(pvars + 0x1C) = 0.0f;
            if (moby[0x20] == 2) {
                func_L01_004450F0(moby, 3, -1);
                return 1;
            }
            goto check6;
        }
    }
    if (moby[0x20] == 2) {
        func_L14_00361A50(moby, pvars);
        func_L01_004450F0(moby, 3, -1);
                return 1;
    }
check6:
    if (moby[0x20] == 6) {
        goto state1;
    }
    return 0;
state1:
    func_L01_004450F0(moby, 1, -1);
    return 1;
}
/* localdecomp:end func_L14_003622D0 */

/* localdecomp:start func_L14_003624B0 */
extern s32 func_L01_004561B8(u8 *a0);
extern s32 func_00382498(s32, s32);
extern s32 func_0038CAD0(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 D_L14_001DD828;
extern s32 D_L14_001DD82C;

/* Idle state of the cannon: on entry picks a random wait, and goes to state 2 when it runs out.
   Returns 1 on the change. */
s32 func_L14_003624B0(u8 *moby, u8 *pvars) {
    if (func_L01_004561B8(moby)) {
        *(s32 *)(pvars + 0x14) = func_00382498(D_L14_001DD828, D_L14_001DD82C);
    }
    if (func_0038CAD0(pvars + 0x14)) {
        func_L01_004450F0(moby, 2, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L14_003624B0 */

/* localdecomp:start func_L14_00362520 */
extern s32 D_001DD830;
extern s32 func_L01_004561B8(u8 *);
extern s32 func_L14_00361B30(u8 *, u8 *);
extern s32 func_0038CAD0(void *);
extern void func_L01_004450F0(void *, s32, s32);

/* Turning state of the cannon: keeps aiming while a timer runs, then goes to state 4. Returns 1
   on the change. */
s32 func_L14_00362520(u8 *moby, u8 *pvars) {
    if (func_L01_004561B8(moby) != 0) {
        *(s32 *)(pvars + 0x14) = D_001DD830;
    }
    func_L14_00361B30(moby, pvars);
    if (func_0038CAD0(pvars + 0x14) != 0) {
        func_L01_004450F0(moby, 4, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L14_00362520 */

/* localdecomp:start func_L14_00362590 */
extern s32 func_L01_004561B8(u8 *);
extern s32 func_L14_00361B30(u8 *, u8 *);
extern s32 func_0038CAD0(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 D_001DD834;

/* Goes to state 5 (firing) once the cannon is aimed and then a timer has run out. Returns 1 on
   the change. */
s32 func_L14_00362590(u8 *moby, u8 *pvars) {
    if (func_L01_004561B8(moby)) {
        *(s32 *)(pvars + 0x14) = D_001DD834;
    }
    if (func_L14_00361B30(moby, pvars)) {
        if (func_0038CAD0(pvars + 0x14)) {
            func_L01_004450F0(moby, 5, -1);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L14_00362590 */

/* localdecomp:start func_L14_00362608 */
__asm__(".extern D_L14_001DD838, 4");
__asm__(".extern D_L14_001DD83C, 4");
__asm__(".extern D_L14_001DD850, 4");
__asm__(".extern D_L14_001DD854, 4");
__asm__(".extern D_L14_001DD858, 4");
__asm__(".extern D_L14_001DD8E0, 4");
extern s32 D_L14_001DD838;
extern f32 D_L14_001DD83C;
extern f32 D_L14_001DD850;
extern f32 D_L14_001DD854;
extern f32 D_L14_001DD858;
extern s32 D_L14_001DD8E0;
extern s32 func_L01_004561B8(u8 *);
extern void func_L14_00361DC0(void *, u8 *);
extern void func_L01_004AADE8(s32, s32, void *, s32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
/* Firing state: on entry finds the beam's end and starts the sounds, then recoils the two
   barrels, the second one later. Goes to state 6 and returns 1 when the recoil is over. */
s32 func_L14_00362608(u8 *moby, u8 *pvars) {
    s32 frames_left;
    f32 progress;
    f32 angle;
    f32 recoil;
    if (func_L01_004561B8(moby) != 0) {
        *(s32 *)(pvars + 0x14) = D_L14_001DD838;
        func_L14_00361DC0(moby, pvars);
        func_L01_004AADE8(0x12, 0, moby, 0);
        func_L01_004AADE8(0x11, 0, moby, 0);
        func_L01_004AADE8(0x14, 0, moby, 0);
        func_L01_004AADE8(0x13, 0, moby, D_L14_001DD8E0);
    }
    frames_left = *(s32 *)(pvars + 0x14) - 1;
    progress = 1.0f - (f32)frames_left / (f32)D_L14_001DD838;
    *(s32 *)(pvars + 0x14) = frames_left;
    if (0.5f < progress) {
        progress = (progress - 0.5f) * D_L14_001DD83C + 0.5f;
    }
    angle = progress * 3.1415927f;
    recoil = func_0038D0B0(angle);
    if (0.0f < recoil) {
        if (progress < 0.5f) {
            recoil = 1.0f - recoil * recoil;
            *(f32 *)(pvars + 0x200) = -D_L14_001DD850 + recoil * D_L14_001DD850;
        } else {
            *(f32 *)(pvars + 0x200) = recoil * -D_L14_001DD850;
        }
    } else {
        *(f32 *)(pvars + 0x200) = 0.0f;
    }
    recoil = func_0038D0B0(func_0038DAB8(angle, -(D_L14_001DD858 * 0.017453292f)));
    if (0.0f < recoil) {
        if (progress < 0.5f) {
            recoil = 1.0f - recoil * recoil;
            *(f32 *)(pvars + 0x220) = -D_L14_001DD854 + recoil * D_L14_001DD854;
        } else {
            *(f32 *)(pvars + 0x220) = recoil * -D_L14_001DD854;
        }
    } else {
        if (0.5f < progress) {
            *(f32 *)(pvars + 0x200) = 0.0f;
            *(f32 *)(pvars + 0x220) = 0.0f;
            func_L01_004450F0(moby, 6, -1);
            return 1;
        }
        *(f32 *)(pvars + 0x220) = 0.0f;
    }
    return 0;
}
/* localdecomp:end func_L14_00362608 */

/* localdecomp:start func_L14_00362868 */
typedef s32 (*S_362868_fn)(u8 *, u8 *);
typedef struct {
    S_362868_fn f[7];
} S_362868_tab;
__asm__(".extern D_L14_001DD8E8, 8");
extern S_362868_fn D_L14_001DD8E8[2];
extern S_362868_tab D_L14_001DD8F8;
/* Runs the cannon's state machine: first the mode handler picked by moby byte +0x95, then the
   handler for the current state, rerunning on request up to five times. Returns 0 only when a
   handler returns 5. */
s32 func_L14_00362868(u8 *moby, u8 *pvars) {
    S_362868_tab state_handlers;
    s32 reruns;
    s32 result;
    state_handlers = D_L14_001DD8F8;
    reruns = 0;
    result = 0;
    do {
        if (D_L14_001DD8E8[moby[0x95]] != 0) {
            while (reruns < 5) {
                result = D_L14_001DD8E8[moby[0x95]](moby, pvars);
                switch (result) {
                case 4:
                    return 1;
                case 5:
                    return 0;
                case 2:
                    reruns++;
                    continue;
                }
                break;
            }
            if (result == 3) {
                reruns++;
                continue;
            }
        }
        if (state_handlers.f[moby[0x20]] == 0) {
            break;
        }
            if (reruns < 5) {
                do {
                result = state_handlers.f[moby[0x20]](moby, pvars);
                switch (result) {
                case 4:
                    return 1;
                case 5:
                    return 0;
                case 2:
                    reruns++;
                    continue;
                }
                break;
                } while (reruns < 5);
            }
        if (result != 3) {
            break;
        }
        reruns++;
    } while (reruns < 5);
    return 1;
}
/* localdecomp:end func_L14_00362868 */

/* localdecomp:start func_L14_00362A50 */
extern f32 D_L14_00286520[];
extern void func_0038CDF8(f32 *, f32 *, f32 *, f32);
extern void func_0038CE20(f32 *, void *, f32);
/* Builds the four vertices of a tapered ribbon between two points. Each template pair gives the
   position along it and which side, and the width goes from the first value to the second. */
void func_L14_00362A50(f32 start_width, f32 end_width, s32 u0, s32 u1, f32 *side, f32 *start, f32 *end, f32 *corners) {
    f32 center[4];
    f32 offset[4];
    s32 i;
    f32 *out = D_L14_00286520;
    for (i = 3; i >= 0; i--) {
        func_0038CDF8(center, start, end, corners[0]);
        func_0038CE20(offset, side, (start_width + (end_width - start_width) * corners[0]) * ((corners[1] - 0.5f) * 2.0f));
        corners += 2;
        out[0] = center[0] + offset[0];
        out[1] = center[1] + offset[1];
        out[2] = center[2] + offset[2];
        out += 3;
    }
}
/* localdecomp:end func_L14_00362A50 */

/* localdecomp:start func_L14_00362B68 */
__asm__(".extern D_L14_001DD988, 4");
extern f32 D_L14_001DD988;

extern f32 D_L14_001E1220[] __attribute__((section(".sdata")));
extern f32 D_L14_001E1224[] __attribute__((section(".sdata")));
/* Writes the texture coordinates of a beam quad from a scroll position advanced by the segment
   length, and keeps the scroll's fraction for next time. */
void func_L14_00362B68(f32 length, s32 a0, s32 a1, f32 *scroll, f32 *uv_template) {
    f32 end_u;
    s32 i;
    end_u = *scroll + length * (1.0f / D_L14_001DD988);
    for (i = 0; i < 4; i++) {
        D_L14_001E1220[i * 2] = end_u + (*scroll - end_u) * uv_template[i * 2];
        D_L14_001E1224[i * 2] = uv_template[i * 2 + 1];
    }
    *scroll = end_u - (f32)(s32)end_u;
}
/* localdecomp:end func_L14_00362B68 */

/* localdecomp:start func_L14_00362BF8 */
extern int D_L14_001E1200[] __attribute__((section(".sdata")));
/* Fills the four vertex colors of the beam quad with one value. */
void func_L14_00362BF8(int a, int b, int color)
{
    int i;
    for (i = 3; i >= 0; i--)
        D_L14_001E1200[i] = color;
}
/* localdecomp:end func_L14_00362BF8 */

/* localdecomp:start func_L14_00362C28 */
extern f32 D_L14_00286520[];
extern int D_L14_001E1200[] __attribute__((section(".sdata")));
extern f32 D_L14_001E1220[] __attribute__((section(".sdata")));
extern void func_003A9440(s32, unsigned long);
extern void func_003D3A24(s32, void *, void *, void *, s32);
extern void func_L14_00362B68(f32, s32, s32, f32 *, f32 *);
/* Draws the current beam quad twice with two GS blend settings, each pass with its own scrolling
   texture coordinates. */
void func_L14_00362C28(s32 a0, s32 a1, s32 scroll_add, s32 scroll_blend, s32 uv_add, s32 uv_blend, f32 length) {
    func_003A9440(0x42, 0x800000006AUL);
    func_L14_00362B68(length, a0, a1, (f32 *)scroll_add, (f32 *)uv_add);
    func_003D3A24(4, D_L14_00286520, D_L14_001E1200, D_L14_001E1220, 1);
    func_003A9440(0x42, 0x8000000058UL);
    func_L14_00362B68(length, a0, a1, (f32 *)scroll_blend, (f32 *)uv_blend);
    func_003D3A24(4, D_L14_00286520, D_L14_001E1200, D_L14_001E1220, 1);
}
/* localdecomp:end func_L14_00362C28 */

/* localdecomp:start func_L14_00362D30 */
__asm__(".extern D_L14_001DD838, 4");
__asm__(".extern D_L14_001DD988, 4");
__asm__(".extern D_L14_001DD918, 4");
__asm__(".extern D_L14_001DD938, 4");
__asm__(".extern D_L14_001DD958, 4");
__asm__(".extern D_L14_001DD9A8, 4");
__asm__(".extern D_L14_001DD9AC, 4");
__asm__(".extern D_L14_001DD9B0, 4");
__asm__(".extern D_L14_001DD9B4, 4");
__asm__(".extern D_L14_001DD9B8, 4");
__asm__(".extern D_L14_001DD9BC, 4");
__asm__(".extern D_L14_001DD978, 4");
__asm__(".extern D_L14_001DD97C, 4");
__asm__(".extern D_L14_001DD9C0, 4");
__asm__(".extern D_L14_001DD9C4, 4");
__asm__(".extern D_L14_001DD9C8, 4");
__asm__(".extern D_L14_001DD9CC, 4");
__asm__(".extern D_L14_001DD9D0, 4");
__asm__(".extern D_L14_001DD9D4, 4");
__asm__(".extern D_L14_001DD9D8, 4");
__asm__(".extern D_L14_001DD9DC, 4");
__asm__(".extern D_L14_001DD9E0, 4");
__asm__(".extern D_L14_001DD9E4, 4");
__asm__(".extern D_L14_001DD9A0, 4");
__asm__(".extern D_L14_001DD9A4, 4");
__asm__(".extern D_L14_001DD990, 4");
__asm__(".extern D_L14_001DD994, 4");
__asm__(".extern D_L14_001DD998, 4");
__asm__(".extern D_L14_001DD984, 4");
__asm__(".extern D_L14_001DD98C, 4");
extern f32 D_L14_001DD9A8;
extern f32 D_L14_001DD9AC;
extern f32 D_L14_001DD9B0;
extern f32 D_L14_001DD9B4;
extern f32 D_L14_001DD9B8;
extern f32 D_L14_001DD9BC;
extern f32 D_L14_001DD978;
extern f32 D_L14_001DD97C;
extern s32 D_L14_001DD9C0;
extern f32 D_L14_001DD9C4;
extern f32 D_L14_001DD9C8;
extern f32 D_L14_001DD9CC;
extern f32 D_L14_001DD9D0;
extern s32 D_L14_001DD9D4;
extern s32 D_L14_001DD9D8;
extern s32 D_L14_001DD9DC;
extern s32 D_L14_001DD9E0;
extern f32 D_L14_001DD9E4;
extern s32 D_L14_001DD9A0;
extern s32 D_L14_001DD9A4;
extern f32 D_L14_001DD990;
extern f32 D_L14_001DD994;
extern f32 D_L14_001DD998;
extern f32 D_L14_001DD984;
extern f32 D_L14_001DD98C;
extern f32 D_L14_001DD918;
extern f32 D_L14_001DD938;
extern f32 D_L14_001DD958;
extern vu0_v4 D_L14_001E20C0;

/* Draw callback for the cannon's shot while it is firing: a camera-facing beam from the muzzle
   towards the hit point, built from a tapered tip and fixed-length segments with scrolling
   textures, plus sparks along it late in the shot. */
void func_L14_00362D30(u8 *moby) {
    extern void func_L14_00361D00(u8 *, u8 *, void *, void *);
    extern f32 func_0038CF00(void *, void *);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_003824E0(f32, f32);
    extern void func_L01_00466588(void *, void *, s32, s32, s32, s32, f32);
    extern unsigned long func_00389598(s32);
    extern void func_0038C750(void);
    extern void func_L14_00362A50_00362D30(s32 u0, s32 u1, f32 *p6, f32 *p7, f32 *p8, f32 a, f32 b, f32 *p9);
    extern void func_L14_00362BF8(int a, int b, int v);
    extern void func_L14_00362C28_00362D30(s32 a0, s32 a1, f32 t, s32 a2, s32 a3, s32 a4, s32 a5);
    vu0_v4 muzzle;
    vu0_v4 dir;
    vu0_v4 to_camera;
    vu0_v4 side;
    vu0_v4 seg_start;
    vu0_v4 seg_end;
    vu0_v4 spark_pos;
    vu0_v4 spark_step;
    vu0_v4 spark_at;
    vu0_v4 spark_velocity;
    f32 u0, u1, u2, u3, u4, u5;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 t;
    f32 a;
    f32 b;
    f32 length;
    f32 covered;
    f32 segment_length;
    f32 scroll0;
    f32 scroll1;
    f32 scroll2;
    f32 scroll3;
    s32 spark_count;
    s32 i;

    if (moby[0x20] != 5) {
        return;
    }
    t = 1.0f - (f32)*(s32 *)(pvars + 0x14) / (f32)D_L14_001DD838;
    t = t * 0.75f;
    if (1.0f < t) {
        return;
    }
    covered = 0.0f;
    func_L14_00361D00(moby, pvars, &muzzle, &dir);
    length = func_0038CF00(&muzzle, pvars + 0x230);
    vec_sub_ba(&to_camera, &D_L14_001E20C0, &muzzle);
    func_0038CE90(&side, &to_camera, &dir);
    func_0038CF68(&side, &side, 1.0f);
    if (t < D_L14_001DD9A8) {
        t = t * (1.0f / D_L14_001DD9A8);
        a = D_L14_001DD9AC + (D_L14_001DD9B0 - D_L14_001DD9AC) * t;
        b = a * D_L14_001DD97C;
        a = a * D_L14_001DD978;
    } else {
        t = (t - D_L14_001DD9A8) / (1.0f - D_L14_001DD9A8);
        a = D_L14_001DD9B4 + (D_L14_001DD9B8 - D_L14_001DD9B4) * t;
        b = a * D_L14_001DD97C;
        a = a * D_L14_001DD978;
        if (D_L14_001DD9BC < t) {
            t = (t - D_L14_001DD9BC) / (1.0f - D_L14_001DD9BC);
            vec_sub_ab(&spark_step, pvars + 0x230, &muzzle);
            if (D_L14_001DD9C4 < length) {
                func_0038CF68(&spark_step, &spark_step, D_L14_001DD9C4);
                spark_count = D_L14_001DD9C0;
            } else {
                spark_count = (s32)((f32)D_L14_001DD9C0 * (length / D_L14_001DD9C4));
            }
            func_0038CE20((f32 *)&spark_step, &spark_step, 1.0f / (f32)(D_L14_001DD9C0 + 1));
            func_0038CE20((f32 *)&spark_pos, &spark_step, t);
            vec_add_ab(&spark_pos, &spark_pos, &muzzle);
            for (i = 0; i < spark_count; i++) {
                func_0038CE20((f32 *)&spark_at, &dir, func_003824E0(1.0f - D_L14_001DD9C8, D_L14_001DD9C8 + 1.0f));
                vec_add_ab(&spark_at, &spark_at, &spark_pos);
                func_0038CE20((f32 *)&spark_velocity, &dir, func_003824E0(D_L14_001DD9CC, D_L14_001DD9D0) * 0.020000001f);
                func_L01_00466588(&spark_at, &spark_velocity, D_L14_001DD9D4, D_L14_001DD9D8,
                                  func_00382498(D_L14_001DD9DC, D_L14_001DD9E0), 1, D_L14_001DD9E4 * 210000.0f);
                vec_add_ab(&spark_pos, &spark_pos, &spark_step);
            }
        }
    }
    func_L14_00362BF8((s32)moby, (s32)pvars, D_L14_001DD9A0);
    scroll0 = *(f32 *)(pvars + 0x38) + D_L14_001DD990;
    scroll1 = *(f32 *)(pvars + 0x3C) + D_L14_001DD994;
    scroll2 = *(f32 *)(pvars + 0x40) + D_L14_001DD990 * D_L14_001DD998;
    scroll3 = *(f32 *)(pvars + 0x44) + D_L14_001DD994 * D_L14_001DD998;
    scroll0 = scroll0 - (f32)(s32)scroll0;
    scroll1 = scroll1 - (f32)(s32)scroll1;
    scroll2 = scroll2 - (f32)(s32)scroll2;
    scroll3 = scroll3 - (f32)(s32)scroll3;
    *(f32 *)(pvars + 0x38) = scroll0;
    u1 = scroll0;
    *(f32 *)(pvars + 0x3C) = scroll1;
    u0 = scroll1;
    *(f32 *)(pvars + 0x40) = scroll2;
    u3 = scroll2;
    u5 = scroll2;
    *(f32 *)(pvars + 0x44) = scroll3;
    u2 = scroll3;
    u4 = scroll3;
    func_003A9440(8, 0);
    func_003A9440(0x14, 0xFF9000000260UL);
    func_003A9440(0x47, 0x513F1);
    func_003A9440(6, func_00389598(*(s32 *)(pvars + 0x34) + 0x64));
    func_0038C750();
    *(vu0_q *)&seg_start = *(vu0_q *)&muzzle;
    func_0038CE20((f32 *)&seg_end, &dir, D_L14_001DD984);
    vec_add_ab(&seg_end, &seg_end, &muzzle);
    t = D_L14_001DD984;
    func_L14_00362BF8((s32)moby, (s32)pvars, D_L14_001DD9A0);
    func_L14_00362A50_00362D30((s32)moby, (s32)pvars, (f32 *)&side, (f32 *)&seg_start, (f32 *)&seg_end, b, a, &D_L14_001DD938);
    func_L14_00362C28_00362D30((s32)moby, (s32)pvars, t, (s32)&u0, (s32)&u1, (s32)&D_L14_001DD918, (s32)&D_L14_001DD938);
    func_L14_00362BF8((s32)moby, (s32)pvars, D_L14_001DD9A4);
    func_L14_00362A50_00362D30((s32)moby, (s32)pvars, (f32 *)&side, (f32 *)&seg_start, (f32 *)&seg_end, b, a, &D_L14_001DD958);
    func_L14_00362C28_00362D30((s32)moby, (s32)pvars, t, (s32)&u2, (s32)&u3, (s32)&D_L14_001DD918, (s32)&D_L14_001DD958);
    func_L14_00362A50_00362D30((s32)moby, (s32)pvars, (f32 *)&side, (f32 *)&seg_start, (f32 *)&seg_end, -b, -a, &D_L14_001DD958);
    func_L14_00362C28_00362D30((s32)moby, (s32)pvars, t, (s32)&u4, (s32)&u5, (s32)&D_L14_001DD918, (s32)&D_L14_001DD958);
    covered = covered + D_L14_001DD984;

    while (covered < length - 0.1f) {
        f32 next;
        segment_length = length - covered;
        if (D_L14_001DD988 * D_L14_001DD98C < segment_length) {
            segment_length = D_L14_001DD988 * D_L14_001DD98C;
        }
        func_0038CE20((f32 *)&seg_start, &dir, covered);
        next = covered + segment_length;
        vec_add_ab(&seg_start, &seg_start, &muzzle);
        func_0038CE20((f32 *)&seg_end, &dir, next);
        vec_add_ab(&seg_end, &seg_end, &muzzle);
        func_L14_00362BF8((s32)moby, (s32)pvars, D_L14_001DD9A0);
        func_L14_00362A50_00362D30((s32)moby, (s32)pvars, (f32 *)&side, (f32 *)&seg_start, (f32 *)&seg_end, a, a, &D_L14_001DD938);
        func_L14_00362C28_00362D30((s32)moby, (s32)pvars, segment_length, (s32)&u0, (s32)&u1, (s32)&D_L14_001DD918, (s32)&D_L14_001DD938);
        func_L14_00362BF8((s32)moby, (s32)pvars, D_L14_001DD9A4);
        func_L14_00362A50_00362D30((s32)moby, (s32)pvars, (f32 *)&side, (f32 *)&seg_start, (f32 *)&seg_end, a, a, &D_L14_001DD958);
        func_L14_00362C28_00362D30((s32)moby, (s32)pvars, segment_length, (s32)&u2, (s32)&u3, (s32)&D_L14_001DD918, (s32)&D_L14_001DD958);
        func_L14_00362A50_00362D30((s32)moby, (s32)pvars, (f32 *)&side, (f32 *)&seg_start, (f32 *)&seg_end, -a, -a, &D_L14_001DD958);
        func_L14_00362C28_00362D30((s32)moby, (s32)pvars, segment_length, (s32)&u4, (s32)&u5, (s32)&D_L14_001DD918, (s32)&D_L14_001DD958);
        covered = next;
    }
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L14_00362D30 */
