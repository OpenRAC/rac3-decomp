#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_003E51D0 */
typedef struct { u8 pad_0[0xB0]; u8 progress_flag; } MobyA_003E51D0;
typedef struct { u8 pad_0[0x70]; s32 trigger_index; } MobyB_003E51D0;

extern u8 *D_L04_001DFD9C;
__asm__(".extern D_L04_001DFD9C, 16");
extern u8 D_001BBC40[];
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern s32 func_L01_00456250(u8 *);

/* Returns 1 if the moby has been switched on: the level moby numbered in its pvars is triggered,
   or its progress flag for the current level is set. Otherwise returns 0. */
s32 func_L04_003E51D0(MobyA_003E51D0 *moby, MobyB_003E51D0 *pvars) {
    s32 trigger_index;

    trigger_index = pvars->trigger_index;
    if (trigger_index >= 0) {
        if (func_L01_00456250(D_L04_001DFD9C + (trigger_index << 8)) != 0) {
            return 1;
        }
    }
    if (moby->progress_flag != 0xFF) {
        if ((D_001BBC40[moby->progress_flag + (D_001D545C_sda << 4)] & 0x80) != 0) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L04_003E51D0 */

/* localdecomp:start func_L04_003E5250 */
typedef struct R_3E5250 { u8 pad_0[0x10]; u8 f10; } R_3E5250;
typedef struct Q_3E5250 { u8 pad_0[0x10]; s32 f10; u8 pad_14[0x34]; R_3E5250 *f48; } Q_3E5250;
typedef struct V4_3E5250 { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3E5250;
typedef struct B_3E5250 {
    u8 pad_0[0x30];
    u8 f30[0x40];
    s32 f70;
    s32 f74;
    f32 f78;
    f32 f7C;
    s32 f80;
    s32 f84;
    s32 f88;
    f32 f8C;
} B_3E5250;
typedef struct A_3E5250 {
    u8 pad_0[0x20];
    u8 f20;
    u8 pad_21[0x3];
    Q_3E5250 *f24;
    u8 pad_28[0x1A];
    u8 f42;
    u8 f43;
    u8 pad_44[0x4];
    f32 f48;
    u8 pad_4c[0x14];
    u8 f60;
    u8 pad_61[0x7];
    B_3E5250 *f68;
    u8 pad_6c[0x2A];
    u16 f96;
    s32 f98;
    u8 pad_9c[0x54];
    V4_3E5250 vec;
} A_3E5250;
typedef struct G_3E5250 { u8 pad_0[0x35C]; void *f35C; s32 f360; } G_3E5250;

extern G_3E5250 D_001A4BE0;
__asm__(".extern D_001A4BE0, 16");
extern u8 D_L04_001D66B0[8];
extern f32 D_001DF1BC_sda;
__asm__(".extern D_001DF1BC_sda, 4");
extern f32 D_001DF1B8_sda;
__asm__(".extern D_001DF1B8_sda, 4");
extern f32 D_001DF1C0_sda;
__asm__(".extern D_001DF1C0_sda, 4");
extern s32 D_001DF1C4_sda;
__asm__(".extern D_001DF1C4_sda, 4");
extern s32 D_001DF1C8_sda;
__asm__(".extern D_001DF1C8_sda, 4");
extern f32 D_001DF1CC_sda;
__asm__(".extern D_001DF1CC_sda, 4");
extern f32 D_001DF1D0_sda;
__asm__(".extern D_001DF1D0_sda, 4");
extern f32 D_001DF1D4_sda;
__asm__(".extern D_001DF1D4_sda, 4");
extern u8 *D_001DFD9C_sda;
__asm__(".extern D_001DFD9C_sda, 4");

extern s32 func_L04_003E5788(void *);
extern s32 func_L04_003E5898(u8 *, s32);
extern void func_L04_003E5D88(void *);
extern void func_L04_003E5FB8(u8 *, f32);
extern f32 func_L04_003E5E78(void *);
extern void func_L04_003E5940();
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern f32 func_L01_004395E0(void *);
extern f32 func_003824E0(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern s32 func_0038CAD0(void *);
extern void func_003C4138(f32, f32, void *);
extern void func_003C4DA8(void *, void *, void *, void *);
extern void func_L01_00448690(void *, s32, f32, f32);
extern void func_L01_00404808(void *, void *);

/* Update for one segment of a chain of platforms, probably a light bridge. Once switched on, the
   segments unfold one after another and then stay solid, swaying together and chiming when the
   hero stands on them; if their trigger moby stops being triggered they can fold away again. */
void func_L04_003E5250(A_3E5250 *moby) {
    B_3E5250 *pvars;
    V4_3E5250 old_position;
    s32 random_value;
    f32 swing;
    V4_3E5250 *position;

    pvars = moby->f68;
    switch (moby->f20) {
    case 0:
        moby->f98 = 0;
        pvars->f74 = func_L04_003E5788(moby);
        random_value = func_00382468(moby->f24->f48->f10);
        func_003C3A10(moby, 0, random_value, 1);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_L04_003E51D0((MobyA_003E51D0 *)moby, (MobyB_003E51D0 *)pvars) == 0) break;
        if (func_L04_003E5898((u8 *)moby, 0) == 0) break;
        func_L01_004450F0(moby, 2, -1);
        break;
    case 2:
        /* Each segment waits 12 frames longer than the one before it. */
        if (moby->f43 == 0) {
            s32 timer = moby->f96;
            moby->f96 = timer + 1;
            if ((pvars->f74 + 1) * 12 < timer) {
                if (pvars->f74 == 0) func_003A52A0(1, 4, moby);
                if (moby->f43 == 1) break;
                func_003C3A10(moby, 1, 0, 4);
                break;
            }
        }
        if (moby->f42 != 1) break;
        if ((moby->f60 & 2) == 0) break;
        func_L01_004450F0(moby, 3, -1);
        if (moby->f43 == 2) break;
        func_003C3A10(moby, 2, 0, 4);
        break;
    case 3:
        moby->f48 = 0.0f;
        if (func_L04_003E5898((u8 *)moby, 2) == 0) break;
        func_L01_004450F0(moby, 4, -1);
        if (pvars->f74 == 0) {
            moby->f48 = D_001DF1BC_sda + 0.01f;
        } else {
            moby->f48 = func_003824E0(D_001DF1B8_sda, D_001DF1BC_sda);
        }
        break;
    case 4:
        if (moby->f42 != moby->f43) break;
        if (54.0f < func_L01_004395E0(moby)) {
            swing = func_L01_00443A18(0.0f, D_001DF1C0_sda) * 0.0174532924f;
            pvars->f7C = 1.0f;
            pvars->f78 = swing * 0.0200000014f;
            if (pvars->f70 != -1 && func_L01_00456250(D_L04_001DFD9C + (pvars->f70 << 8)) != 0) {
                pvars->f8C = 0.0f;
            } else {
                pvars->f8C = 1.0f;
            }
            if (moby->f43 != 3) func_003C3A10(moby, 3, 0, 1);
            moby->f98 = moby->f24->f10;
            func_L01_004450F0(moby, 5, -1);
            func_L04_003E5D88(moby);
        }
        break;
    /* Solid. The first segment of the chain queues the drawing for all of them. */
    case 5:
        if (pvars->f74 == 0) func_L01_00404808((void *)func_L04_003E5940, moby);
        if (D_001A4BE0.f35C == moby && D_001A4BE0.f360 != 0) {
            if (pvars->f84 == 0) {
                func_L04_003E5D88(moby);
                pvars->f84 = 1;
            }
        } else {
            pvars->f84 = 0;
        }
        if (func_0038CAD0(&pvars->f80) != 0 && D_001A4BE0.f35C == moby && D_001A4BE0.f360 != 0) {
            pvars->f7C = 1.0f;
            random_value = func_00382498(D_001DF1C4_sda, D_001DF1C8_sda);
            pvars->f80 = (random_value * 5 + 2) / 6;
        } else {
            func_003C4138(0.0f, D_001DF1CC_sda * 0.0200000014f, &pvars->f7C);
        }
        position = &moby->vec;
        old_position = *position;
        swing = func_L04_003E5E78(moby);
        func_L04_003E5FB8((u8 *)moby, swing);
        func_003C4DA8(pvars->f30, D_L04_001D66B0, &old_position, position);
        if (pvars->f70 != -1 && func_L01_00456250(D_001DFD9C_sda + (pvars->f70 << 8)) == 0) {
            func_003C4138(1.0f, D_001DF1D4_sda * 0.0200000014f, &pvars->f8C);
            if (pvars->f88 != 0 && func_L04_003E5898((u8 *)moby, 3) != 0) {
                func_L01_004450F0(moby, 6, -1);
                moby->f98 = 0;
            }
        } else {
            func_003C4138(0.0f, D_001DF1D0_sda * 0.0200000014f, &pvars->f8C);
        }
        break;
    case 6:
        func_L01_00448690(&moby->vec, 0, 0.0f, 0.0209439527f);
        if (moby->f43 == 3) {
            s32 timer = moby->f96++;
            if (pvars->f74 * 12 < timer) func_003C3A10(moby, 4, 0, 4);
        } else if (moby->f42 == 4 && (moby->f60 & 2) != 0) {
            func_L01_004450F0(moby, 1, -1);
            if (moby->f43 != 0) func_003C3A10(moby, 0, 0, 4);
        }
        break;
    }
}
/* localdecomp:end func_L04_003E5250 */

/* localdecomp:start func_L04_003E5788 */
extern u16 *D_L04_0021C9A0[];
extern u8 *D_L04_001DFD9C;
__asm__(".extern D_L04_001DFD9C, 16");
extern s32 D_L04_001DFDD8;
extern void func_003C5060(u8 *, void *, void *, void *);

/* Returns how many other mobys of the moby's group lie on the negative side of its own x axis,
   which gives its place in the chain. */
s32 func_L04_003E5788(void *moby) {
    u8 *moby_bytes = moby;
    u16 *member;
    u8 *other;
    s32 count = 0;
    vu0_v4 offset;
    for (member = D_L04_0021C9A0[moby_bytes[0x21]];
         moby_bytes[0x21] != 0xFF && moby_bytes[0x21] <= D_L04_001DFDD8 && member != 0 &&
         ((s16)member[-1] >= 0 || member == D_L04_0021C9A0[moby_bytes[0x21]]);
         member++) {
        other = D_L04_001DFD9C + ((*member & 0x7FFF) << 8);
        if (other == 0)
            return count;
        if (other != moby_bytes) {
            vec_sub_ab(&offset, other + 0x10, moby_bytes + 0x10);
            func_003C5060(moby_bytes, &offset, &offset, 0);
            if (offset.x < 0.0f)
                count++;
        }
    }
    return count;
}
/* localdecomp:end func_L04_003E5788 */

/* localdecomp:start func_L04_003E5898 */
extern u16 *D_L04_0021C9A0[];
extern u8 *D_L04_001DFD9C;
__asm__(".extern D_L04_001DFD9C, 16");
extern s32 D_L04_001DFDD8;

/* Returns 1 if every moby of the moby's group is on the animation sequence given (the byte at
   +0x43), and 0 as soon as one is not. */
s32 func_L04_003E5898(u8 *moby, s32 sequence) {
    u16 *member;
    u8 *other;
    member = D_L04_0021C9A0[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L04_001DFDD8 && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L04_0021C9A0[moby[0x21]])) {
        other = D_L04_001DFD9C + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        member++;
        if (other[0x43] != sequence) return 0;
    }
    return 1;
}
/* localdecomp:end func_L04_003E5898 */

/* localdecomp:start func_L04_003E5940 */
typedef int u128_t_3E5940 __attribute__((mode(TI)));
typedef struct { f32 x, y; } UV_3E5940;
typedef struct {
    vu0_v4 corners[4];
    s32 colors[4];
    f32 uv[4][2];
    long gif[4];
} Q_3E5940;
extern u16 *D_L04_0021C9A0[];
extern u8 *D_L04_001DFD9C;
__asm__(".extern D_L04_001DFD9C, 16");
extern s32 D_L04_001DFDD8;
extern u8 D_L04_001E2680[];
__asm__(".extern D_L04_001DF1D8, 4");
__asm__(".extern D_L04_001DF1DC, 4");
__asm__(".extern D_L04_001DF1E0, 4");
__asm__(".extern D_L04_001DF1E8, 4");
__asm__(".extern D_L04_001DF1F0, 4");
__asm__(".extern D_L04_001DF1F8, 4");
__asm__(".extern D_L04_001DF200, 4");
__asm__(".extern D_L04_001DF208, 4");
__asm__(".extern D_L04_001DF20C, 4");
__asm__(".extern D_L04_001DF210, 4");
__asm__(".extern D_L04_001DF230, 4");
extern s32 D_L04_001DF1D8;
extern s32 D_L04_001DF1DC;
extern f32 D_L04_001DF1E0;
extern s32 D_L04_001DF1E8;
__asm__(".extern D_L04_001DF1EC, 16");
extern s32 D_L04_001DF1EC;
extern s32 D_L04_001DF1F0;
__asm__(".extern D_L04_001DF1F4, 16");
extern s32 D_L04_001DF1F4;
extern s32 D_L04_001DF1F8;
__asm__(".extern D_L04_001DF1FC, 16");
extern s32 D_L04_001DF1FC;
extern s32 D_L04_001DF200;
__asm__(".extern D_L04_001DF204, 16");
extern s32 D_L04_001DF204;
extern s32 D_L04_001DF208;
extern s32 D_L04_001DF20C;
extern f32 D_L04_001DF210[8] __attribute__((section(".sdata")));
extern f32 D_L04_001DF214[] __attribute__((section(".sdata")));
extern vu0_v4 D_L04_001DF230[4] __attribute__((section(".sdata")));
extern long func_00389598(s32);
extern void func_0038D570(void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_L01_0040A8C0(void *, void *, s32, s32, u32, u32, u32, u32, f32, f32, f32);
extern void func_003D2DA0(void *, void *, s32);
extern void func_0038CE20(f32 *, void *, f32);

/* Draw callback for the whole chain. For every segment whose previous animation sequence is 3 it
   draws a textured quad and four beams along its edges, then the same mirrored across the
   segment's y axis. The colors brighten with the flash value and shift when the chain is
   switching off. */
void func_L04_003E5940(u8 *moby) {
    Q_3E5940 quad;
    vu0_v4 matrix[4];
    UV_3E5940 uv_offset;
    u16 *member;
    u8 *segment;
    u8 *pvars;
    u8 *view;
    s32 i;
    s32 j;
    s32 k;
    s32 next_corner;
    s32 face_color;
    s32 edge_color;
    s32 off_face_color;
    s32 off_edge_color;

    quad.gif[1] = func_00389598(D_L04_001DF1D8);
    view = D_L04_001E2680;
    quad.gif[2] = 0xFF9000000260L;
    quad.gif[0] = 0;
    quad.gif[3] = ((long)D_L04_001DF208 << 2) | ((long)D_L04_001DF20C << 6) | 0x8000000000L;
    uv_offset = (UV_3E5940){ *(f32 *)(view + 0x154) / 3.14159f, *(f32 *)(view + 0x158) / 3.14159f };
    for (i = 0; i < 4; i++) {
        *(u128_t_3E5940 *)&quad.corners[i] = *(u128_t_3E5940 *)&D_L04_001DF230[i];
        quad.uv[i][0] = D_L04_001DF210[i * 2] + uv_offset.x;
        quad.uv[i][1] = D_L04_001DF214[i * 2] + uv_offset.y;
    }
    for (member = D_L04_0021C9A0[moby[0x21]];
         moby[0x21] != 0xFF && moby[0x21] <= D_L04_001DFDD8 && member != 0 &&
         ((s16)member[-1] >= 0 || member == D_L04_0021C9A0[moby[0x21]]);
         member++) {
        segment = D_L04_001DFD9C + ((*member & 0x7FFF) << 8);
        if (segment == 0)
            return;
        if (segment[0x42] != 3)
            continue;
        func_0038D570(matrix, segment + 0xC0);
        *(u128_t_3E5940 *)&matrix[3] = *(u128_t_3E5940 *)(segment + 0x10);
        matrix[3].w = 1.0f;
        pvars = *(u8 **)(segment + 0x68);
        face_color = func_0038DBD8(D_L04_001DF1E8, D_L04_001DF1EC, *(f32 *)(pvars + 0x7C));
        edge_color = func_0038DBD8(D_L04_001DF1F0, D_L04_001DF1F4, *(f32 *)(pvars + 0x7C));
        if (*(f32 *)(pvars + 0x8C) != 0.0f) {
            off_face_color = func_0038DBD8(D_L04_001DF1F8, D_L04_001DF1FC, *(f32 *)(pvars + 0x7C));
            off_edge_color = func_0038DBD8(D_L04_001DF200, D_L04_001DF204, *(f32 *)(pvars + 0x7C));
            face_color = func_0038DBD8(face_color, off_face_color, *(f32 *)(pvars + 0x8C));
            edge_color = func_0038DBD8(edge_color, off_edge_color, *(f32 *)(pvars + 0x8C));
        }
        for (j = 0; j < 4; j++)
            quad.colors[j] = face_color;
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 4; k++) {
                vu0_v4 edge_start;
                vu0_v4 edge_end;
                switch (k) {
                case 0:
                    next_corner = 1;
                    break;
                case 1:
                    next_corner = 3;
                    break;
                case 2:
                    next_corner = 0;
                    break;
                case 3:
                    next_corner = 2;
                    break;
                }
                func_0038D028(&edge_start, &quad.corners[k], matrix);
                func_0038D028(&edge_end, &quad.corners[next_corner], matrix);
                func_L01_0040A8C0(&edge_start, &edge_end, D_L04_001DF1DC, 1, edge_color, edge_color, edge_color, edge_color, D_L04_001DF1E0, 1.0f, 0.0f);
            }
            func_003D2DA0(&quad, matrix, 1);
            func_0038CE20(&matrix[1].x, &matrix[1], -1.0f);
        }
    }
}
/* localdecomp:end func_L04_003E5940 */

/* localdecomp:start func_L04_003E5D88 */
typedef struct { f32 f[6]; } V_003E5D88;

extern u8 D_L04_001DF278[];
extern s32 D_001DF270_sda;
__asm__(".extern D_001DF270_sda, 4");
extern s32 func_00382468(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_L04_004BA9F8(s32, s32);

/* Plays the segment's sound 0 at one of six pitches picked at random, never the same one twice
   in a row; the pitch is halved in scale while the switched-off blend is non-zero. */
void func_L04_003E5D88(void *moby) {
    u8 *pvars;
    V_003E5D88 pitches;
    s32 pitch_index;
    s32 sound_slot;
    f32 pitch_scale;
    f32 off_blend;

    pvars = *(u8 **)((u8 *)moby + 0x68);
    pitches = *(V_003E5D88 *)D_L04_001DF278;
    pitch_index = func_00382468(5);
    pitch_scale = 1024.0f;
    off_blend = *(f32 *)(pvars + 0x8C);
    if (pitch_index == D_001DF270_sda) {
        pitch_index++;
    }
    D_001DF270_sda = pitch_index;
    if (off_blend != 0.0f) {
        pitch_scale = 512.0f;
    }

    sound_slot = func_003A52A0(0, 0, moby);
    if (sound_slot != -1) {
        func_L04_004BA9F8(sound_slot, (s32)(pitch_scale * pitches.f[pitch_index]));
    }
}
/* localdecomp:end func_L04_003E5D88 */

/* localdecomp:start func_L04_003E5E78 */
extern u16 *D_L04_0021C9A0[];
extern u8 *D_L04_001DFD9C;
__asm__(".extern D_L04_001DFD9C, 16");
extern s32 D_L04_001DFDD8;
extern G_3E5250 D_001A4BE0;
__asm__(".extern D_L04_001DF290, 4");
extern f32 D_L04_001DF290;
extern void func_003C5060(u8 *, void *, void *, void *);

/* Returns the angle this segment should lean to: the average of the x angles of the segments
   before and after it (0 for a missing one), plus, while the hero stands on this segment, an
   amount proportional to how far to the side he is. */
f32 func_L04_003E5E78(void *moby) {
    u8 *moby_bytes = moby;
    u8 *pvars = *(u8 **)(moby_bytes + 0x68);
    u16 *member;
    u8 *other;
    f32 next_angle = 0.0f;
    f32 prev_angle = next_angle;
    f32 target_angle;
    vu0_v4 hero_offset;

    for (member = D_L04_0021C9A0[moby_bytes[0x21]];
         moby_bytes[0x21] != 0xFF && moby_bytes[0x21] <= D_L04_001DFDD8 && member != 0 &&
         ((s16)member[-1] >= 0 || member == D_L04_0021C9A0[moby_bytes[0x21]]);
         member++) {
        other = D_L04_001DFD9C + ((*member & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (*(s32 *)(*(u8 **)(other + 0x68) + 0x74) == *(s32 *)(pvars + 0x74) - 1) {
            prev_angle = *(f32 *)(other + 0xF0);
        } else if (*(s32 *)(*(u8 **)(other + 0x68) + 0x74) == *(s32 *)(pvars + 0x74) + 1) {
            next_angle = *(f32 *)(other + 0xF0);
        }
    }
    target_angle = (prev_angle + next_angle) * 0.5f;
    if (D_001A4BE0.f360 != 0) {
        if (D_001A4BE0.f35C != moby_bytes)
            return target_angle;
        vec_sub_ba(&hero_offset, (u8 *)&D_001A4BE0 + 0x80, moby_bytes + 0x10);
        func_003C5060(moby_bytes, &hero_offset, &hero_offset, 0);
        target_angle += hero_offset.y * D_L04_001DF290;
    }
    return target_angle;
}
/* localdecomp:end func_L04_003E5E78 */

/* localdecomp:start func_L04_003E5FB8 */
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 D_001DF294_sda;
__asm__(".extern D_001DF294_sda, 4");
extern f32 D_001DF298_sda;
__asm__(".extern D_001DF298_sda, 4");

/* Advances the segment's swing by one frame: a damped spring turns its x angle towards the
   target angle. */
void func_L04_003E5FB8(u8 *moby, f32 target_angle) {
    u8 *pvars;
    f32 angle_error;
    f32 swing_speed;

    pvars = *(u8 **)(moby + 0x68);
    angle_error = func_0038DB00(target_angle, *(f32 *)(moby + 0xF0));
    swing_speed = *(f32 *)(pvars + 0x78);
    *(f32 *)(pvars + 0x78) = swing_speed + (angle_error * D_001DF294_sda + swing_speed * D_001DF298_sda);
    *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), *(f32 *)(pvars + 0x78));
}
/* localdecomp:end func_L04_003E5FB8 */
