#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/emit_thruster_flame_pair.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
typedef int u128_t __attribute__((mode(TI)));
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

typedef struct { f32 x, y, z, w; } V_3A0EB0;
typedef struct { f32 x, y, z, w; } E_3A0EB0;
typedef struct {
    V_3A0EB0 v;
    u128_t q10;
    f32 f20; f32 f24; f32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C; s32 f40; s32 f44; s32 f48; s32 f4C;
} FlameParticle;
extern s32 thruster_emitter_offsets[2];
extern s32 particle_start_velocity[2];
extern s32 scene_frame_count[];
extern void moby_joint_matrix();
extern void vec4_transform();
extern s32 colour_lerp(s32, s32, f32);
extern void draw_jittered_sprite_line(void *, void *, s32, f32, f32, f32, s32);
extern void update_particles(void *, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 rand_int(s32, s32);
extern void spawn_particle(s32, u8 *);

/* PAL version of `emit_thruster_flame_pair` (US rac3-uya-decomp func_003A6A20).
   The US draft called func_003A6590; that address has no PAL counterpart.
   In PAL the helper lives at 0x003A66D0 (`emit_thruster_flame`, declared by
   src/boot_elf/text/3A6578.c), which is what the retail code calls. */

/* localdecomp:start func_003A6B90 */
extern void emit_thruster_flame(void *, s32, s32);
/* Runs the flame emitter for the moby's points 1 and 2, without the special setting. */
void emit_thruster_flame_pair(void *moby) {
    emit_thruster_flame(moby, 1, 0);
    emit_thruster_flame(moby, 2, 0);
}
/* localdecomp:end func_003A6B90 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003A6BD0);

/* localdecomp:start func_003A6C08 */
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
/* localdecomp:end func_003A6C08 */
