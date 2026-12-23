#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/emit_thruster_flame_pair.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
typedef int u128_t __attribute__((mode(TI)));
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);


typedef struct { f32 x, y, z, w; } V_3A0EB0;
typedef struct { f32 x, y, z, w; } E_3A0EB0;
typedef struct {
    V_3A0EB0 v;
    u128_t q10;
    f32 f20; f32 f24; f32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C; s32 f40; s32 f44; s32 f48; s32 f4C;
} T_3A0EB0;
extern s32 front_thruster_emitter_offsets[2];
extern s32 front_particle_start_velocity[2];
extern s32 scene_frame_count[];
extern void moby_joint_matrix();
extern void vec4_transform();
extern s32 colour_lerp(s32, s32, f32);
extern void draw_jittered_sprite_line(void *, void *, s32, f32, f32, f32, s32);
extern void update_particles(void *, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 rand_int(s32, s32);

/* PAL candidate for `emit_thruster_flame_pair`. The US draft called the US build's func_003A0EB0;
   in the PAL retail the same callee lives at 0x3A62D0, so only the call target
   changes (the argument passing is identical). */


/* localdecomp:start func_003A6790 */
extern void emit_thruster_flame(void *, s32, s32);
/* Runs the flame emitter for the moby's points 1 and 2, without the special setting. */
void emit_thruster_flame_pair(void *moby) {
    emit_thruster_flame(moby, 1, 0);
    emit_thruster_flame(moby, 2, 0);
}
/* localdecomp:end func_003A6790 */

LINKER_REMNANT("asm/remnants", func_003A67D0);

/* localdecomp:start func_003A6808 */
typedef struct { u8 pad[0x30]; s32 f30; u8 pad2[0x38]; s32 f6C; } CutsceneReadState;
typedef struct { s32 v[0x53]; } CutsceneChunkSectors;
typedef struct { u8 pad[0x1284]; s32 f1284; u8 pad2[0xB0]; CutsceneChunkSectors e[1]; } CutsceneChunkToc;
extern CutsceneReadState moby_display_holder;
extern CutsceneChunkToc disc_toc;
extern s32 disc_read_start(s32, s32, s32);
extern s32 disc_read_update(s32);
/* Reads chunk number chunk of the current cutscene from disc into the compressed-data buffer and
   waits for it. Does nothing for an empty chunk; always returns 1. */
s32 read_cutscene_chunk(s32 chunk) {
    s32 slot = moby_display_holder.f30;
    s32 buffer = moby_display_holder.f6C;
    s32 start_sector = disc_toc.e[slot].v[chunk];
    s32 sector_count = disc_toc.e[slot].v[chunk + 1] - start_sector;
    if (sector_count > 0) {
        disc_read_start(buffer, start_sector + disc_toc.f1284, sector_count);
        disc_read_update(0);
    }
    return 1;
}
/* localdecomp:end func_003A6808 */
