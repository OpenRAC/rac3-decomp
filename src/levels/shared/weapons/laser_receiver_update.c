#include "common.h"
#include "vu0.h"

__asm__(".extern D_001D545C, 16");
__asm__(".extern D_L04_001DD988, 8");

/* localdecomp:start func_L04_00379A18 */
extern s32 D_L04_001DD988[2];

/* For query kind 0, sets the count to 8 and returns the table at D_L04_001DD988; returns 0 for
   other kinds. */
s32 *func_L04_00379A18(s32 a0, s32 kind, s32 *out_count) {
    if (kind == 0) {
        *out_count = 8;
        return D_L04_001DD988;
    }
    return 0;
}
/* localdecomp:end func_L04_00379A18 */

/* localdecomp:start func_L04_00379A38 */
extern void func_L04_00379B28(u8 *, u8 *);
extern s32 func_0038DC20(void *, f32);
extern s32 func_L01_00456250(void *);
extern void func_L01_00404A10_00379A38(void *, void *);
extern void func_L04_00379D10(u8 *);
extern void func_L04_0037A190(u8 *);
extern s32 D_001D545C;

/* Update for a laser receiver: initializes it, then each frame, while on screen, queues its lit
   glow if triggered, or its unlit glow unless its mount kind (+4) is 6. */
void func_L04_00379A38(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 bounds;
    f32 radius;
    if (*(u16 *)(moby + 0x34) & 0x80) {
        return;
    }
    switch (moby[0x20]) {
    case 0:
        func_L04_00379B28(moby, pvars);
        break;
    case 1:
        *(vu0_q *)&bounds = *(vu0_q *)(moby + 0x10);
        bounds.w = 4.0f;
        radius = 40.0f;
        if (D_001D545C == 11) {
            radius = 255.0f;
        }
        if (func_0038DC20(&bounds, radius) != -1) {
            if (func_L01_00456250(moby) != 0) {
                func_L01_00404A10_00379A38(func_L04_00379D10, moby);
            } else if (*(s32 *)(pvars + 4) != 6) {
                func_L01_00404A10_00379A38(func_L04_0037A190, moby);
            }
        }
        break;
    }
}
/* localdecomp:end func_L04_00379A38 */

/* localdecomp:start func_L04_00379B28 */
extern u8 *func_L04_003BAA98(u8 *);
extern u8 *func_L04_003BAF58(u8 *);
extern u8 *func_L04_003BB2E0(u8 *);
extern void func_L01_004AA7E8(void *, s32);

/* Initializes a laser receiver: sets its draw distance and spawns the matching body piece (one
   of two kinds of mount, or a plain one). Mount kind 6 hides both and turns off collision; kind
   5 hides the body. */
void func_L04_00379B28(u8 *moby, u8 *pvars) {
    u8 *body;
    s32 t;
    if (D_001D545C == 11) {
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
    } else {
        moby[0x30] = 0x28;
        *(s16 *)(moby + 0x32) = 0x28;
    }
    *(s32 *)pvars = 0;
    moby[0x20] = 1;
    body = 0;
    t = *(s32 *)(pvars + 4);
    if (t != -1 || *(s32 *)(pvars + 8) != t) {
        if (t != 0) {
            body = func_L04_003BAA98(moby);
        } else if (*(s32 *)(pvars + 8) != 0) {
            body = func_L04_003BAF58(moby);
        } else {
            body = func_L04_003BB2E0(moby);
        }
    }
    if (*(s32 *)(pvars + 4) == 6) {
        *(s32 *)(body + 0x98) = 0;
        *(u16 *)(body + 0x34) = (*(u16 *)(body + 0x34) | 0x41) & 0xEFFF;
        func_L01_004AA7E8(body, 1);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
    }
    if (*(s32 *)(pvars + 4) == 5) {
        *(u16 *)(body + 0x34) |= 0x41;
    }
    *(u16 *)(moby + 0x34) |= 0x41;
}
/* localdecomp:end func_L04_00379B28 */

/* localdecomp:start func_L04_00379C68 */
/* Returns how far in front of the receiver its beam point lies: 0.5 for a mounted receiver, 0.25
   otherwise. */
f32 func_L04_00379C68(void *moby) {
    s32 mount_a;
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    mount_a = *(s32 *)((u8 *)pvars + 4);
    if (((mount_a != -1) || ((*(s32 *)((u8 *)pvars + 8)) != mount_a)) && ((mount_a != 0) || ((*(s32 *)((u8 *)pvars + 8)) != 0))) {
        return 0.5f;
    }
    return 0.25f;
}
/* localdecomp:end func_L04_00379C68 */

/* localdecomp:start func_L04_00379CC0 */
extern f32 func_L04_00379C68(void *arg0);
extern void func_0038CE20(void *, void *, f32);

/* Writes the point on the receiver that a beam should hit: its position moved forward by the
   point offset. */
void func_L04_00379CC0(u8 *moby, void *point) {
    f32 offset = func_L04_00379C68(moby);
    func_0038CE20(point, moby + 0xC0, offset);
    vec_add_ba(point, point, moby + 0x10);
}
/* localdecomp:end func_L04_00379CC0 */

/* localdecomp:start func_L04_00379D10 */
extern s32 D_001D545C;
extern u8 D_L04_001E2840[];
extern f32 func_L04_00379C68(void *arg0);
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_003A9440(s32, unsigned long);
extern f32 func_00382538(void);
extern f32 func_L01_00443A18(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_0040A8C0(void *, void *, s32, s32, f32, f32, f32, u32, u32, u32, u32);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);

/* Draw callback for a lit receiver: five short random sparks and a glow at its beam point, faded
   out with distance from the camera. Mount kind 6 gets a much larger glow. */
void func_L04_00379D10(u8 *moby) {
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 scaled_axis;
    s32 *pvars = *(s32 **)(moby + 0x68);
    f32 offset, camera_dist_sq, fade, angle, radius, size;
    s32 glow_color, color;
    s32 i;

    offset = func_L04_00379C68(moby);
    camera_dist_sq = func_L01_0040E548(D_L04_001E2840, moby + 0x10);
    if (D_001D545C == 11) {
        if (camera_dist_sq > 65025.0f) {
            return;
        }
        if (camera_dist_sq > 46225.0f) {
            fade = (sqrt_asm(camera_dist_sq) - 215.0f) * 0.025f;
            color = func_0038DBD8(0x7FD00250, 0x7F000000, fade);
            glow_color = func_0038DBD8(0xD03050, 0, fade);
        } else {
            fade = 0.0f;
            color = 0x7FD00250;
            glow_color = 0xD03050;
        }
    } else {
        if (camera_dist_sq > 1600.0f) {
            return;
        }
        if (camera_dist_sq > 1024.0f) {
            fade = (sqrt_asm(camera_dist_sq) - 32.0f) * 0.125f;
            color = func_0038DBD8(0x7FD00250, 0x7F000000, fade);
            glow_color = func_0038DBD8(0xD03050, 0, fade);
        } else {
            fade = 0.0f;
            color = 0x7FD00250;
            glow_color = 0xD03050;
        }
    }
    func_003A9440(0x47, 0x53001);
    for (i = 0; i < 5; i++) {
        angle = func_00382538();
        radius = func_L01_00443A18(0.35f, 0.5f);
        func_0038CE20(&scaled_axis, moby + 0xC0, offset);
        vec_add_ab(&start, &scaled_axis, moby + 0x10);
        func_0038CE20(&scaled_axis, moby + 0xD0, func_0038D098(angle) * radius * 0.25f);
        vec_add_ab(&start, &scaled_axis, &start);
        func_0038CE20(&scaled_axis, moby + 0xE0, func_0038D0B0(angle) * radius * 0.25f);
        vec_add_ab(&start, &scaled_axis, &start);
        func_0038CE20(&scaled_axis, moby + 0xC0, func_003824E0(2.0f, 3.5f));
        vec_add_ab(&end, &scaled_axis, &start);
        func_0038CE20(&scaled_axis, moby + 0xD0, func_0038D098(angle) * radius);
        vec_add_ab(&end, &scaled_axis, &end);
        func_0038CE20(&scaled_axis, moby + 0xE0, func_0038D0B0(angle) * radius);
        vec_add_ab(&end, &scaled_axis, &end);
        func_L01_0040A8C0(&start, &end, 0x2B, 1, func_003824E0(0.1f, 0.2f), 3.5f, 0.0f, color, color, glow_color, glow_color);
    }
    func_0038CE20(&start, moby + 0xC0, offset);
    vec_add_ba(&start, &start, moby + 0x10);
    color = func_0038DBD8(0xF0FF6070, 0xF0000000, fade);
    if (pvars[1] == 6) {
        size = func_003824E0(3.9f, 4.3f);
        func_003D9508(&start, 0x31, color, 1, size, 1.5f, func_00382538());
    } else {
        size = func_003824E0(0.6f, 0.9f);
        func_003D9508(&start, 0x31, color, 1, size, 0.5f, func_00382538());
    }
}
/* localdecomp:end func_L04_00379D10 */

/* localdecomp:start func_L04_0037A190 */
/* Draw callback for an unlit receiver: three shorter random sparks and a small flickering glow
   at its beam point, faded out with distance from the camera. */
void func_L04_0037A190(u8 *moby) {
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 scaled_axis;
    f32 offset, camera_dist_sq, fade, angle, radius, size;
    s32 glow_color, color;
    s32 i;

    offset = func_L04_00379C68(moby);
    camera_dist_sq = func_L01_0040E548(D_L04_001E2840, moby + 0x10);
    if (D_001D545C == 11) {
        if (camera_dist_sq > 10200.0f) {
            return;
        }
        if (camera_dist_sq > 46225.0f) {
            fade = (sqrt_asm(camera_dist_sq) - 215.0f) * 0.025f;
            color = func_0038DBD8(0x7FC00000, 0x7F000000, fade);
            glow_color = func_0038DBD8(0xD00000, 0, fade);
        } else {
            fade = 0.0f;
            color = 0x7FC00000;
            glow_color = 0xD00000;
        }
    } else {
        if (camera_dist_sq > 1600.0f) {
            return;
        }
        if (camera_dist_sq > 1024.0f) {
            fade = (sqrt_asm(camera_dist_sq) - 32.0f) * 0.125f;
            color = func_0038DBD8(0x7FC00000, 0x7F000000, fade);
            glow_color = func_0038DBD8(0xD00000, 0, fade);
        } else {
            fade = 0.0f;
            color = 0x7FC00000;
            glow_color = 0xD00000;
        }
    }
    func_003A9440(0x47, 0x53001);
    for (i = 0; i < 3; i++) {
        angle = func_00382538();
        radius = func_L01_00443A18(0.35f, 0.5f);
        func_0038CE20(&scaled_axis, moby + 0xC0, offset);
        vec_add_ab(&start, &scaled_axis, moby + 0x10);
        func_0038CE20(&scaled_axis, moby + 0xD0, func_0038D098(angle) * radius * 0.25f);
        vec_add_ab(&start, &scaled_axis, &start);
        func_0038CE20(&scaled_axis, moby + 0xE0, func_0038D0B0(angle) * radius * 0.25f);
        vec_add_ab(&start, &scaled_axis, &start);
        func_0038CE20(&scaled_axis, moby + 0xC0, func_003824E0(1.0f, 1.5f));
        vec_add_ab(&end, &scaled_axis, &start);
        func_0038CE20(&scaled_axis, moby + 0xD0, func_0038D098(angle) * radius);
        vec_add_ab(&end, &scaled_axis, &end);
        func_0038CE20(&scaled_axis, moby + 0xE0, func_0038D0B0(angle) * radius);
        vec_add_ab(&end, &scaled_axis, &end);
        func_L01_0040A8C0(&start, &end, 0x2B, 1, func_003824E0(0.1f, 0.2f), 3.5f, 0.0f, color, color, glow_color, glow_color);
    }
    func_0038CE20(&start, moby + 0xC0, offset);
    vec_add_ab(&start, &start, moby + 0x10);
    color = func_0038DBD8(func_0038DBD8(0x7FFF2020, 0x50FF2020, func_003824E0(0.0f, 1.0f)), 0x50000000, fade);
    size = func_003824E0(0.5f, 0.8f);
    func_003D9508(&start, 0x31, color, 1, size, 0.3f, func_00382538());
}
/* localdecomp:end func_L04_0037A190 */

/* localdecomp:start func_L04_0037A5B8 */
typedef struct {
    u8 pad[0x68];
    s32 *w68;
} Moby_003791A0;

extern void func_L01_00456230(Moby_003791A0 *, s32);

/* Lights or unlights a receiver on behalf of a source: stores the source in its pvars and sets
   its triggered bit to `on`. Turning off is ignored unless the same source lit it. */
void func_L04_0037A5B8(Moby_003791A0 *receiver, s32 source, s32 on) {
    s32 *pvars = receiver->w68;
    if (pvars == 0) return;
    if (on == 0 && *pvars != source) return;
    *pvars = source;
    func_L01_00456230(receiver, on);
}
/* localdecomp:end func_L04_0037A5B8 */
