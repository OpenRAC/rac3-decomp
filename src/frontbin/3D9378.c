#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
typedef struct { u8 pad0[0x24]; f32 f24; f32 f28; u8 pad2C[4]; s32 f30; u8 pad34[4]; s32 f38; s32 f3C; u8 pad40[8]; s32 f48; s32 f4C; } E_3A3028_003A8450;
extern void func_003D9508(E_3A3028_003A8450 *, s32, s32, s32, f32, f32, f32);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void func_003D9CF0(void);
extern void func_003D9C30(void);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003D9DA8();
extern void func_003D9450();
extern void func_003D9740(void *, s32, s32, s32, s32, f32);


LINKER_REMNANT("asm/remnants", func_003D9378);

/* localdecomp:start func_003D93B0 */
extern long func_00389598(s32);
extern u8 D_00380E60[];

/* Fills the render state of an effect quad: the TEX0 of effect texture arg1, a fixed clamp word,
   and the GS alpha-blend word built from entry arg2 of the blend table D_00380E60 with arg3 as
   the fixed alpha. */
void func_003D93B0(void *quad, s32 texture, s32 blend, long fixed_alpha) {
    void *mode;

    (*(long *)((u8 *)(quad) + 0x78)) = func_00389598(texture);
    (*(long *)((u8 *)(quad) + 0x80)) = (long) (0xFF9000000000 | 0x260);
    (*(long *)((u8 *)(quad) + 0x70)) = 0;
    mode = (blend * 0x14) + D_00380E60;
    (*(long *)((u8 *)(quad) + 0x88)) = (long) ((*(s32 *)((u8 *)(mode) + 0)) | ((long) (*(s32 *)((u8 *)(mode) + 4)) * 4) | ((long) (*(s32 *)((u8 *)(mode) + 8)) * 0x10) | ((long) (*(s32 *)((u8 *)(mode) + 0xC)) << 6) | (fixed_alpha << 0x20));
}
/* localdecomp:end func_003D93B0 */

/* localdecomp:start func_003D9450 */
typedef int u128_3D3EE0 __attribute__((mode(TI)));
extern void func_003D93B0(void *, s32, s32, long);
/* Builds an effect quad in p: sets up its texture and blend mode, then copies in the four corner
   positions and texture coordinates and gives all four corners one color. */
void func_003D9450(u8 *quad, s32 texture, s32 color, f32 *uvs, u128_3D3EE0 *corners, s32 blend) {
    s32 i;
    f32 *quad_uvs;
    s32 *quad_colors;
    func_003D93B0(quad, texture, blend, 0x80);
    quad_colors = (s32 *)(quad + 0x40);
    quad_uvs = (f32 *)(quad + 0x54);
    for (i = 0; i < 4; i++) {
        quad_uvs[i * 2 - 1] = uvs[i * 2];
        quad_uvs[i * 2] = uvs[i * 2 + 1];
        quad_colors[i] = color;
        ((u128_3D3EE0 *)quad)[i] = corners[i];
    }
}
/* localdecomp:end func_003D9450 */

LINKER_REMNANT("asm/remnants", func_003D94E8);

/* localdecomp:start func_003D9508 */
#include "vu0.h"
typedef int Q_3D3FA0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3D3FA0;
typedef struct { V_3D3FA0 v[4]; s32 c[4]; f32 uv[8]; long t70, t78, t80, t88; } B_3D3FA0;
extern V_3D3FA0 D_00222400_003D3FA0[];
extern V_3D3FA0 D_001D9180[];
typedef struct { u8 pad[0x80]; f32 f80[4]; u8 pad2[0x3D0]; } G_3D3FA0;
extern G_3D3FA0 D_002225D0_003D3FA0[];
extern u8 D_002225D0[];
extern s32 D_001D52F0;
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_003D2DA0(void *, s32, s32);

/* Draws a camera-facing quad at a position: width/height come from the template corners scaled
   by the size argument, the quad is pulled towards the camera by the second float, and it is
   rolled by the third when that is not zero. */
void func_003D9508(E_3A3028_003A8450 *position, s32 texture, s32 color, s32 blend, f32 size, f32 camera_pull, f32 roll) {
    B_3D3FA0 quad;
    V_3D3FA0 basis[4];
    V_3D3FA0 offset;
    V_3D3FA0 roll_matrix[3];
    s32 i;
    G_3D3FA0 *view;

    func_003D93B0(&quad, texture, blend, 0x80);
    *(Q_3D3FA0 *)&basis[3] = *(Q_3D3FA0 *)position;
    quad.c[0] = quad.c[1] = quad.c[2] = quad.c[3] = color;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    vec_sub_ab(&basis[0], &D_00222400_003D3FA0[0], &basis[3]);
    func_0038CF68(&basis[0], &basis[0], 1.0f);
    view = &D_002225D0_003D3FA0[D_001D52F0];
    func_0038CE90(&basis[1], &basis[0], view->f80);
    func_0038CF68(&basis[1], &basis[1], 1.0f);
    func_0038CE90(&basis[2], &basis[1], &basis[0]);
    if (roll != 0.0f) {
        *(Q_3D3FA0 *)&offset = 0;
        offset.x = roll;
        func_0038D308(roll_matrix, &offset);
        func_0038D5F0(basis, basis, roll_matrix);
    }
    /* basis[0] is the unit vector from the position to the camera. */
    func_0038CE20(&offset, &basis[0], camera_pull);
    vec_add_ab(&basis[3], &basis[3], &offset);
    for (i = 0; i < 4; i++) {
        func_0038CE20(&quad.v[i], &D_001D9180[i], size);
        func_0038D028(&quad.v[i], &quad.v[i], basis);
    }
    func_003D2DA0(&quad, 0, 0);
}
/* localdecomp:end func_003D9508 */

LINKER_REMNANT("asm/remnants", func_003D9700);

/* localdecomp:start func_003D9740 */
typedef struct { f32 x, y, z; } P_3D41E0;
typedef struct { f32 a, b; } T_3D41E0;
__asm__(".extern D_001D9390, 4");
__asm__(".extern D_001D93C0, 4");
extern f32 D_001D9390;
extern f32 D_001D93C0;
extern s32 D_001D9348;
extern P_3D41E0 D_002FF880[];
extern s32 D_002FF988[];
extern T_3D41E0 D_002FF9E0[];
extern void func_003A9440(s32, unsigned long);
extern long func_00389598(s32);
extern void func_0038C750(void);
extern void func_0038D028();
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_003D3A24(s32, void *, void *, void *, s32);
/* Draws a dome of textured bands, up to 10 rings of 22-vertex strips, around the matrix m: each
   ring is 18 degrees further up and the color fades towards transparent over cnt rings. A
   negative cnt turns the fade off; mode 0 blends normally, other modes add, and mode 2 also sets
   bit 0 of D_001D9348. t scrolls the texture. */
void func_003D9740(void *matrix, s32 texture, s32 rgba, s32 ring_count, s32 mode, f32 scroll) {
    f32 local[4];
    f32 world[4];
    s32 i, rings_left, ring_color, faded_color, mask;
    f32 angle_step, angle, fade, fade_step, radius;
    s32 k;
    func_003A9440(8, 0);
    angle_step = 0.31415927f;
    func_003A9440(0x14, 0xFF9000000260UL);
    func_003A9440(6, func_00389598(texture));
    if (mode != 0) {
        if (mode == 2) {
            func_003A9440(0x47, 0x513F1);
            D_001D9348 |= 1;
        } else {
            func_003A9440(0x47, 0x53001);
        }
        func_003A9440(0x42, 0x8000000048UL);
        mask = 0xFF000000;
        faded_color = rgba & mask;
    } else {
        func_003A9440(0x47, 0x513F1);
        func_003A9440(0x42, 0x8000000044UL);
        faded_color = rgba & 0xFFFFFF;
    }
    func_0038C750();
    scroll = scroll - (f32)(s32)scroll + 7.0f;
    local[0] = 0;
    local[1] = 0;
    local[2] = 1.0f;
    local[3] = 1.0f;
    func_0038D028(world, local, matrix);
    for (i = 0; i < 22; i++) {
        D_002FF9E0[i].a = (f32)((i / 2) & 1);
        if ((i ^ 1) & 1) {
            D_002FF880[i].x = world[0];
            D_002FF880[i].y = world[1];
            D_002FF880[i].z = world[2];
            D_002FF988[i] = rgba;
            D_002FF9E0[i].b = scroll;
        }
    }
    if (ring_count < 0) {
        fade_step = 0;
        ring_count = -ring_count;
    } else {
        fade_step = 1.0f / (f32)ring_count;
    }
    fade = 0;
    if (ring_count > 10) ring_count = 10;
    rings_left = ring_count;
    angle = fade;
    while (rings_left != 0) {
        angle += angle_step;
        fade += fade_step;
        scroll -= 1.0f;
        radius = func_0038D0B0(angle);
        local[2] = func_0038D098(angle);
        ring_color = func_0038DBD8(rgba, faded_color, fade);
        for (i = 1, k = 0; i < 22; i += 2, k++) {
            local[0] = radius * (&D_001D9390)[k];
            local[1] = radius * (&D_001D93C0)[k];
            func_0038D028(world, local, matrix);
            D_002FF880[i].x = world[0];
            D_002FF880[i].y = world[1];
            D_002FF880[i].z = world[2];
            D_002FF988[i] = ring_color;
            D_002FF9E0[i].b = scroll;
        }
        func_003D3A24(0x16, D_002FF880, D_002FF988, D_002FF9E0, 1);
        rings_left--;
        if (rings_left == 0) break;
        angle += angle_step;
        fade += fade_step;
        scroll -= 1.0f;
        radius = func_0038D0B0(angle);
        local[2] = func_0038D098(angle);
        ring_color = func_0038DBD8(rgba, faded_color, fade);
        for (i = 0, k = 0; i < 22; i += 2, k++) {
            local[0] = radius * (&D_001D9390)[k];
            local[1] = radius * (&D_001D93C0)[k];
            func_0038D028(world, local, matrix);
            D_002FF880[i].x = world[0];
            D_002FF880[i].y = world[1];
            D_002FF880[i].z = world[2];
            D_002FF988[i] = ring_color;
            D_002FF9E0[i].b = scroll;
        }
        func_003D3A24(0x16, D_002FF880, D_002FF988, D_002FF9E0, 1);
        rings_left--;
    }
}
/* localdecomp:end func_003D9740 */

LINKER_REMNANT("asm/remnants", func_003D9BE0);

/* func_003D9C00: PAL frontbin.
 *
 * Retail (PAL, 0x003D9C00):
 *   addiu $sp, $sp, -0x10
 *   lui   $4, 0x1d
 *   lw    $4, 0x4bb0($4)
 *   sd    $31, 0($sp)
 *   jal   func_003DCBF0
 *   jal   func_003A9618
 *   ld    $31, 0($sp)
 *   jr    $31
 *
 * The global read is the "no split" form: the high part of the address is
 * materialised in the destination register itself ($4), so the load reads
 * %lo(D)($4) instead of %lo(D)($2).  With a plain, size-less declaration
 * gcc materialises the address in the split-address register ($2), giving
 * "lui $2 / lw $4, lo($2)".  A sized declaration makes gcc emit a $gp
 * relative reference, and the assembler expands that back into the
 * lui/lw pair with the destination register as the base, which is exactly
 * what retail has.
 */

/* localdecomp:start func_003D9C00 */
extern s32 D_001D4BB0_003D9C00;
__asm__(".extern D_001D4BB0_003D9C00, 16");
extern void func_003DCBF0(s32);
extern void func_003A9618(void);
/* Uploads the used moby textures into the display list at D_001D4BB0, then calls func_003A9618. */
void func_003D9C00(void) {
    func_003DCBF0(D_001D4BB0_003D9C00);
    func_003A9618();
}
/* localdecomp:end func_003D9C00 */

/* localdecomp:start func_003D9C30 */
typedef struct { s16 a; s16 b; } T_D46E0;
typedef struct { u8 p0[0x33]; u8 f33; } E_D46E0;
typedef struct { u8 p0[0xF]; u8 cnt; u8 q[0xC]; E_D46E0 *ent; } O_D46E0;
extern s32 D_00304EC0[];
extern O_D46E0 *D_002FFAC0[];
extern T_D46E0 D_003048C0[];
/* For every tie class listed in D_00304EC0, rewrites the low 14 bits of two GS register words in
   each of its texture entries with the VRAM addresses that D_003048C0 holds for the entry's
   texture index (zero means leave as is). */
void func_003D9C30(void) {
    s32 *class_id;
    s32 i;
    O_D46E0 *tie_class;
    u8 *entry;
    for (class_id = D_00304EC0; *class_id >= 0; class_id++) {
        tie_class = D_002FFAC0[*class_id];
        entry = (u8 *)tie_class->ent;
        for (i = 0; i < tie_class->cnt; i++) {
            T_D46E0 *t = &D_003048C0[entry[0x33]];
            if (t->a != 0) { *(u32 *)entry = (*(u32 *)entry & 0xFFFFC000) | t->a; }
            if (t->b != 0) { *(u32 *)(entry + 0x20) = (*(u32 *)(entry + 0x20) & 0xFFFFC000) | t->b; }
            entry += 0x50;
        }
    }
}
/* localdecomp:end func_003D9C30 */

extern s32 D_001D4BB4;
void func_0038CD28(s32, s32 *, s32);
void func_003A8F90(s32 *);
extern void func_003A9440(s32, unsigned long);
void func_003DAD90();
void func_003DC160();
void func_003DCEA0();
void func_11F0A0(s32);
extern s32 D_001D4BB0_003D9CF0;
extern u8 D_001D7960[];
extern s32 D_001DA050_003D9CF0;
extern u8 D_100AE0[];
extern u8 D_1159B0[];
/* localdecomp:start func_003D9CF0 */
/* Candidate for func_003D9CF0 (PAL retail, file flags -mvu0-use-vf0-vf2 -O2 -G8
   -fopt-stack -mno-check-zero-division).  Starts from the US near miss in draft.c. */

extern s32 D_001D4BB4_003D9CF0_k;
__asm__(".extern D_001D4BB4_003D9CF0_k, 16");
extern s32 D_001DA050_003D9CF0_h;
__asm__(".extern D_001DA050_003D9CF0_h, 16");
extern s32 D_001DA050_003D9CF0_i;
__asm__(".extern D_001DA050_003D9CF0_i, 16");
extern s32 D_001DA050_003D9CF0_j;
__asm__(".extern D_001DA050_003D9CF0_j, 16");
void func_003D9C00();
void func_003D9E28();

/* Probably builds the tie part of the frame's display list: sets the GS test register, restarts
   D_001D4BB0 from D_001D4BB4, runs the tie passes, and copies the 0x20 bytes at D_001D7960 to
   the display-list cursor D_001DA050. */
void func_003D9CF0(void) {
    func_003A9440(0x47, 0x5340B);
    D_001D4BB0_003D9CF0 = D_001D4BB4_003D9CF0_k;
    func_11F0A0(0);
    func_003D9E28();
    func_003D9C00();
    func_11F0A0(0);
    func_003DCEA0();
    func_003A8F90(D_1159B0);
    func_003DAD90();
    func_003DC160();
    func_003A8F90(D_100AE0);
    func_0038CD28(D_001DA050_003D9CF0_h, D_001D7960, 0x20);
    D_001DA050_003D9CF0_j = D_001DA050_003D9CF0_i + 0x20;
}
/* localdecomp:end func_003D9CF0 */

LINKER_REMNANT("asm/remnants", func_003D9DA0);

typedef struct {
    u8 pad[0x7614];
    s32 value;
} SourceBlock_003D4858;
extern u8 *D_001DA704;
extern u8 *D_001DA708;
extern s32 D_001DA710;
extern s32 D_001DA728;
extern s32 D_001DA72C;
extern s32 D_001DA730;
extern u8 *D_001DA734;
/* localdecomp:start func_003D9DA8 */
/* Retail reaches these through lui/%lo, not $gp: the size hints tell the assembler they are not small data. */
__asm__(".extern D_001DA704, 16");
__asm__(".extern D_001DA708, 16");
__asm__(".extern D_001DA710, 16");
__asm__(".extern D_001DA728, 16");
__asm__(".extern D_001DA72C, 16");
__asm__(".extern D_001DA734, 16");
extern s32 D_00227594[];
extern u8 D_002FFCC0[];

typedef struct { u8 p0[0x14]; u16 h14; s16 h16; u8 p18[7]; u8 b1F; } Entry_003D9DA8;

/* Resets the per-frame tie drawing state: takes the source pointer from D_00227594 and the
   buffer D_002FFCC0, zeroes three counters, and clears each 0x20-byte record from D_001DA704 to
   D_001DA708. */
void func_003D9DA8(void) {
    s32 source;
    u8 *buffer;
    Entry_003D9DA8 *entry;

    source = D_00227594[0];
    buffer = D_002FFCC0;
    entry = (Entry_003D9DA8 *)D_001DA704;
    D_001DA710 = source;
    D_001DA734 = buffer;
    D_001DA728 = 0;
    D_001DA72C = 0;
    D_001DA730 = 0;
    if (entry != (Entry_003D9DA8 *)D_001DA708) {
        u16 empty = 0xFFFF;
        for (; entry != (Entry_003D9DA8 *)D_001DA708; entry++) {
            entry->b1F = 0xFF;
            entry->h16 = 0;
            entry->h14 = empty;
        }
    }
}
/* localdecomp:end func_003D9DA8 */
