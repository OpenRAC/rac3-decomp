#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/draw_jittered_sprite_line.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3A56A8.c's earlier functions (tools/port_from_us.py) */
extern u8 sound_slots_base[];
#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))
extern s32 sound_stop_timeout;
extern u8 D_1A3100[];
extern void func_13CA28(void);
extern s32 snd_Pump(void);
extern void snd_queue_command_18(void);
extern s32 sce_gs_sync_v(s32);
extern void sound_records_reset_front(void);
typedef struct { u8 x0; s8 x1; s8 x2; s8 x3; u16 x4; u16 x6; s32 x8; s32 xC; u32 x10; s32 x14; s32 x18; u8 pad[0x60-0x1C]; } SoundRecord;
extern SoundRecord D_0022D430[];
extern s32 ship_part_mobys[];
extern void moby_remove(s32 p);
typedef struct O2_3A02D8 { u8 pad[8]; void *f8; } O2_3A02D8;
typedef struct { u8 pad[0x30]; u8 f30; u8 pad31; s16 f32; u16 f34; u8 pad36[0x63 - 0x36]; u8 f63; u8 pad64[4]; O2_3A02D8 *f68; } ShipPartMoby;
typedef struct { ShipPartMoby *f0; u8 pad[0x40]; } S_16C580_3A02D8;
extern S_16C580_3A02D8 D_0016C580_003A5AF8;
extern u32 ship_config;
extern s16 ship_body_classes[4];
extern s16 ship_single_part_class;
extern s16 ship_first_pair_class;
extern s16 ship_second_pair_class;
extern s16 ship_third_pair_class;
extern ShipPartMoby *moby_spawn(s32, s32);
extern void ship_parts_remove_front(void);

typedef struct { u8 p0[0x20]; s16 f20; } S_16C580_3A0D58;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A0D58;
extern S_16C580_3A0D58 D_16C580_003A6578;
extern f32 rand_angle(void);
extern void vec_jitter(f32 *v, f32 r);
/* localdecomp:start func_003A6578 */
#include "vu0.h"
/* Draws a row of count sprites starting at start and advancing by step, each jittered by up to
   scale on every axis and turned by a random angle. Sprite size goes linearly from a toward b;
   the texture is 5 when the word at D_16C580 + 0x20 is 2, else 0x2E. */
void draw_jittered_sprite_line(V4_3A0D58 *start, V4_3A0D58 *step, s32 count, f32 size_start, f32 size_end, f32 jitter, s32 color) {
    extern f32 rand_angle(void);
    extern void vec_jitter(f32 *, f32);
    extern void fx_billboard(f32 *, s32, s32, s32, f32, f32, f32);
    V4_3A0D58 pos;
    V4_3A0D58 jittered;
    f32 inv_count;
    s32 i;
    *(vu0_q *)&pos = *(vu0_q *)start;
    inv_count = 1.0f / count;
    for (i = 0; i < count; i++) {
        f32 size = size_start + (size_end - size_start) * ((f32)i * inv_count);
        f32 angle = rand_angle();
        *(vu0_q *)&jittered = *(vu0_q *)&pos;
        vec_jitter((f32 *)&jittered, jitter);
        fx_billboard((f32 *)&jittered, D_16C580_003A6578.f20 == 2 ? 5 : 0x2E, color, 1, size, 0.0f, angle);
        vec_add_ab(&pos, &pos, step);
    }
}
/* localdecomp:end func_003A6578 */

/* localdecomp:start func_003A66D0 */
typedef int Quad_003A66D0 __attribute__((mode(TI)));
typedef struct ParticleTemplate {
    f32 pos[4];
    f32 vel[4];
    f32 f20, f24, f28;
    s32 color0, color1, time0, time1, flags, time2, time3;
    u8 pad48[4];
    s32 kind;
} ParticleTemplate;
extern s32 thruster_emitter_offsets[2];
__asm__(".extern D_001D6FA0, 8");
extern s32 particle_start_velocity[2];
extern s32 scene_frame_count[];
extern void moby_joint_matrix(u8 *, s32, u8 *);
extern void draw_jittered_sprite_line(V4_3A0D58 *, V4_3A0D58 *, s32, f32, f32, f32, s32);
extern void vec4_transform(f32 *, f32 *, f32 *);
extern s32 colour_lerp(s32, s32, f32);
extern void vec_scale(f32 *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void update_particles(s32, s32);
extern void spawn_particle(s32, u8 *);
/* Draws the flame at one of a moby's emitter points (row n of the offset table `thruster_emitter_offsets`, in
   the moby's joint 0 space) and spawns one particle there. The byte at moby+0x95 scales the
   flame's size and, unless special is set, its alpha; n == 0 adds a second, shorter row of
   sprites. Probably an engine exhaust. */
void emit_thruster_flame(u8 *moby, s32 n, s32 special) {
    f32 pos[4] __attribute__((aligned(16)));
    f32 step[4] __attribute__((aligned(16)));
    f32 mat[16] __attribute__((aligned(16)));
    ParticleTemplate particle __attribute__((aligned(16)));
    f32 f, j, e, g, a, d, h, c, b;
    s32 color0, color1, time0, time1;
    f32 *offset;

    moby_joint_matrix(moby, 0, (u8 *)mat);
    offset = (f32 *)thruster_emitter_offsets + n * 4;
    vec4_transform(pos, offset, mat);
    f = moby[0x95] * 0.0078125f * offset[3];
    time0 = f * 5.0f + 25.0f;
    time1 = f * 5.0f + 15.0f;
    a = f * 0.0599999987f + 0.0599999987f;
    d = f * 0.0399999991f + 0.0399999991f;
    e = f * 0.375f + 0.375f;
    g = f * 0.099999994f + 0.099999994f;
    h = f * 0.0249999985f + 0.0249999985f;
    j = f * 0.0749999955f + 0.0749999955f;
    c = f * 0.0249999911f + 0.174999997f;
    b = f * 0.0f + 0.0749999955f;
    color0 = colour_lerp(0x40204080, 0x40205080, f);
    color1 = colour_lerp(-1, -1, f);
    if (!special && (s8)moby[0x95] >= 0) {
        color0 = (color0 & 0xFFFFFF) | ((((color0 >> 24) * moby[0x95]) >> 7) << 24);
        color1 = (color1 & 0xFFFFFF) | ((((color1 >> 24) * moby[0x95]) >> 7) << 24);
    }
    vec_scale(step, mat, -a);
    draw_jittered_sprite_line((V4_3A0D58 *)pos, (V4_3A0D58 *)step, time0, e, g, j, color0);
    if (!n) {
        vec_scale(step, mat, -d);
        draw_jittered_sprite_line((V4_3A0D58 *)pos, (V4_3A0D58 *)step, time1, c, h, b, color1);
    }
    update_particles((s32)moby, 0x3F3F3F);
    particle.color1 = particle.color0 = colour_lerp(0x2F7F, 0x7F7F, rand_range(0.0f, 1.0f));
    *(Quad_003A66D0 *)particle.pos = *(Quad_003A66D0 *)pos;
    particle.pos[0] += rand_range(-0.025f, 0.025f);
    particle.pos[1] += rand_range(-0.025f, 0.025f);
    particle.pos[2] += rand_range(-0.025f, 0.025f);
    *(Quad_003A66D0 *)particle.vel = *(Quad_003A66D0 *)particle_start_velocity;
    particle.f24 = rand_angle();
    particle.f20 = rand_range(90.0f, 180.0f) * 0.0174532924f * 0.0200000014f;
    particle.kind = 5;
    particle.flags = 1;
    if (special) {
        particle.time1 = particle.time0 = rand_int(40, 56);
        particle.time2 = particle.time3 = (rand_int(50, 60) * 5 + 2) / 6;
        particle.f28 = rand_range(0.8f, 1.5f);
        if (moby[0x95] > 64) {
            spawn_particle((s32)moby, (u8 *)&particle);
        }
    } else {
        particle.time1 = particle.time0 = rand_int(31, 63);
        particle.time2 = particle.time3 = (rand_int(70, 90) * 5 + 2) / 6;
        particle.f28 = rand_range(1.0f, 2.0f);
        particle.flags |= ((scene_frame_count[0] & 1) + 1) * 2;
        spawn_particle((s32)moby, (u8 *)&particle);
    }
}
/* localdecomp:end func_003A66D0 */
