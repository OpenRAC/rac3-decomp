#include "common.h"
#include "version.h"
#include "names/us/frontbin.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/render_types.h"

/*
 * NTSC-U version of `emit_thruster_flame` in src/frontbin/render/draw_jittered_sprite_line.c: 1/60
 * for 0.02, no 50 to 60 Hz scaling of the f40 count.
 */
/* localdecomp:start func_U_003A0EB0 */
extern s32 thruster_emitter_offsets_us[2];
__asm__(".extern D_U_001D6FA0, 8");
extern s32 particle_start_velocity_us[2];
extern s32 scene_frame_count_us[];
extern void moby_joint_matrix();
extern void vec4_transform();
extern s32 colour_lerp(s32, s32, f32);
extern void vec_scale(f32 *, void *, f32);
extern void draw_jittered_sprite_line(void *, void *, s32, f32, f32, f32, s32);
extern void func_U_003A2EE0_003A0EB0(void *, s32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void spawn_particle(s32, u8 *);
extern f32 rand_angle(void);
/* from the NTSC decomp's func_003A0EB0 */
void emit_thruster_flame_us(void *op, s32 idx, s32 flag) {
    u8 *o = op;
    f32 m0[4];
    f32 v[4];
    f32 m1[16];
    ThrusterFlameParticle t;
    Vec4f *e;
    f32 s;
    f32 f24, f28, f27, f25, f22, f23, f26, f21;
    s32 i20, i21, c1, c2, x;
    moby_joint_matrix(o, 0, m1);
    e = &((Vec4f *)thruster_emitter_offsets_us)[idx];
    vec4_transform(m0, e, m1);
    s = (f32)o[0x95] * 0.0078125f * e->w;
    f24 = s * 0.0599999987f + 0.0599999987f;
    i20 = s * 5.0f + 25.0f;
    f25 = s * 0.0399999991f + 0.0399999991f;
    f22 = s * 0.375f + 0.375f;
    f27 = s * 0.0249999911f + 0.174999997f;
    i21 = s * 5.0f + 15.0f;
    f28 = s * 0.0f + 0.0749999955f;
    f23 = s * 0.099999994f + 0.099999994f;
    f26 = s * 0.0249999985f + 0.0249999985f;
    f21 = s * 0.0749999955f + 0.0749999955f;
    c1 = colour_lerp(0x40204080, 0x40205080, s);
    c2 = colour_lerp(-1, -1, s);
    if (flag == 0 && (s8)o[0x95] >= 0) {
        c1 = (c1 & 0xFFFFFF) | ((((c1 >> 24) * o[0x95]) >> 7) << 24);
        c2 = (c2 & 0xFFFFFF) | ((((c2 >> 24) * o[0x95]) >> 7) << 24);
    }
    vec_scale(v, m1, -f24);
    draw_jittered_sprite_line(m0, v, i20, f22, f23, f21, c1);
    if (idx == 0) {
        vec_scale(v, m1, -f25);
        draw_jittered_sprite_line(m0, v, i21, f27, f26, f28, c2);
    }
    func_U_003A2EE0_003A0EB0(o, 0x3F3F3F);
    x = colour_lerp(0x2F7F, 0x7F7F, rand_range(0.0f, 1.0f));
    *(vu0_q *)&t.v = *(vu0_q *)m0;
    t.unk_2C = x;
    t.unk_30 = x;
    t.v.x += rand_range(-0.0250000004f, 0.0250000004f);
    t.v.y += rand_range(-0.0250000004f, 0.0250000004f);
    t.v.z += rand_range(-0.0250000004f, 0.0250000004f);
    t.unk_10 = *(vu0_q *)particle_start_velocity_us;
    t.angle = rand_angle();
    t.unk_20 = rand_range(90.0f, 180.0f) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
    t.unk_4C = 5;
    t.unk_3C = 1;
    if (flag != 0) {
        t.unk_38 = t.unk_34 = rand_int(0x28, 0x38);
        t.unk_40 = t.unk_44 = rand_int(0x32, 0x3C);
        t.unk_28 = rand_range(0.800000012f, 1.5f);
        if (o[0x95] >= 0x41) spawn_particle((s32)o, (u8 *)&t);
    } else {
        t.unk_38 = t.unk_34 = rand_int(0x1F, 0x3F);
        t.unk_40 = t.unk_44 = rand_int(0x46, 0x5A);
        t.unk_28 = rand_range(1.0f, 2.0f);
        t.unk_3C |= ((scene_frame_count_us[0] & 1) + 1) << 1;
        spawn_particle((s32)o, (u8 *)&t);
    }
}
/* localdecomp:end func_U_003A0EB0 */
