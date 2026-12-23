#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_00160c40.h"
#include "names/variants/boot_elf/text/gameplay/scene_chunk_start_actors.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 398040.c's earlier functions (tools/port_from_us.py) */
extern s32 exec_boot_option_prefix[];
extern s32 exec_program_path[];
extern s32 exec_boot_args_second;
extern s32 exec_boot_args;
extern void encode_boot_options();
extern void shutdown_and_exec();
typedef struct { u8 pad[0x10]; s32 a; u16 b; u8 pad2[0x1A]; } S_3934E8;
extern u32 func_00123C90(void);
extern u32 func_00123C20(void);
extern s32 sif_set_dma_syscall();
extern s32 sif_dma_status_syscall();
extern s32 boot_iop_load_module_buffer_no_result();
extern void func_003981B0(void);
extern u8 packet_buffer_info_00398288[];
extern u8 D_3F3777[];
extern u8 D_01FF8000[];
extern u8 D_01FFC000[];
extern u32 packet_buffer_size;
extern s32 func_0011A264(s32, s32, s32);
extern void fonts_init();
extern u8 relocated_asset_data[];
extern s32 relocated_asset_pointers[];
typedef struct { s32 a, b; } P_3936A8;
extern P_3936A8 D_002FC840[];
extern s32 D_001DA5D4;
extern void copy_memory_aligned();
typedef struct { unsigned long z; s16 h8; s16 hA; s16 hC; s16 hE; } SkyTexture;
typedef struct { s16 h0; s16 h2; s16 h4; u8 p6[0x1A]; s32 f20; } SkyLayer;
typedef struct { u8 p0[4]; s16 h4; s16 h6; u8 p8[4]; s16 hC; u8 pE[2]; s32 f10; s32 f14; s32 f18; s32 f1C; s32 f20[1]; } SkyHeader;
extern SkyHeader *sky_data;
typedef struct { s32 a, b, c, d; } ArmorTocEntry;
typedef struct { u8 p0[0x1EB4]; s32 x1EB4; ArmorTocEntry e[1]; } ArmorDiscToc;
typedef struct { u8 p0[0x10]; s32 x10; u8 p14[0x10]; s32 x24; } ArmorVramLayout;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } ArmorImageHeader;
extern ArmorDiscToc disc_toc_00398BE8;
extern ArmorVramLayout gs_buffer_addresses_00398BE8;
extern unsigned long armor_texture_registers_short[1];
extern s32 disc_read_update(s32);
extern s32 disc_read(s32, s32, s32);
extern s32 skin_get(void);
extern int sceGsSetDefLoadImage(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern int sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);
extern unsigned long texture_preset_registers[3];
extern s32 D_002DDC30[];
extern s32 moby_class_defs[];
extern s32 armor_buffer;
extern s32 armor_texture_count;
extern unsigned long armor_texture_registers[1];
extern s32 armor_texture_remap;
extern s32 moby_class_texture_remaps[];
typedef struct { u8 p0[8]; u8 f8; u8 f9; u8 pa[5]; u8 fF; u8 p10[4]; s32 f14; } ArmorMobyClass;
typedef struct { s32 a; s32 b; } ArmorPatchBlock;
extern ArmorPatchBlock armor_patch_blocks[];
extern void armor_relocate();
extern void fill_words();
extern s32 skin_get();
extern void copy_qwords();
typedef struct { u8 p0[0x18]; s32 f18; u8 p1c[0x1C]; unsigned long f38; } HullScreenState;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAD8]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393DC8;
extern HullScreenState D_16C580;
extern S_160C40_00393DC8 disc_toc_short;
extern s32 ship_hull_buffer[];
extern unsigned long texture_preset_registers[3];
extern s32 D_001D5F30;
extern void packet_wait_flags(s32);
extern s32 disc_read(s32, s32, s32);
extern void moby_class_relocate(s32, s32, void *, s32);
typedef struct { u8 p0[0x30]; s32 x30; u8 p34[4]; unsigned long x38; } PaintScreenState;
typedef struct { u8 p0[0x1284]; s32 f1284; u8 p1[0xAF0]; struct { s32 a; s32 b; } e[1]; } S_160C40_00393E90;
typedef struct { u8 p0[0x18]; s32 x18; u8 p1c[0x10]; s32 x2C; } PaintVramLayout;
typedef struct { u8 p0[8]; s16 h8; u8 pA[2]; s16 hC; } PaintImageHeader;
extern PaintScreenState D_16C580_00399060;
extern S_160C40_00393E90 disc_toc_00399060;
extern PaintVramLayout gs_buffer_addresses_00399060;
extern s32 packet_buffer_index;
extern s32 packet_buffer_addresses[];
extern s32 disc_read_update(s32);
extern s32 disc_read(s32, s32, s32);
extern int sceGsSetDefLoadImage(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern int sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);
typedef struct { s32 off; s32 size; } HudBankEntry;
typedef struct { u8 p0[0x18]; s32 f18; s32 f1C; HudBankEntry e[5]; } HudArchive;
typedef struct { u8 p0[4]; s32 f4; s32 f8; s32 fC; s32 f10; u8 p14[0x40]; s32 f54; s32 f58; s32 f5C; s32 f60; s32 f64; u8 p68[0x2C]; s32 f94; u8 p98[4]; s32 f9C; s32 fA0; s32 fA4; } G_94060;
typedef struct { u8 p0[0x10]; s32 f10; } Q_94060;
extern HudArchive *hud_archive_00399230;
extern int hud_header_00399230;
extern s32 hud_bank_sizes[5];
extern u8 D_001D5F50[];
extern u8 D_001D5F60[];
extern u8 D_001D5F70[];
extern u8 D_001D5F80[];
extern u8 D_001D5F90[];
extern s32 hud_anim_defs;
extern s32 hud_frame_refs;
extern s32 hud_image_pages;
extern s32 hud_palette_pages;
extern Q_94060 packet_buffer_info[];
extern s32 hud_heap_alloc();
extern void copy_qwords();
extern void archive_chunk_decompress();
extern s32 queue_buffer_upload();
extern void hud_upload_bank();
extern void flush_cache_syscall();
extern void hud_link_bank();
extern u32 hud_vram_free();
typedef struct { s32 off; s32 x4; } E_394300;
typedef struct { u8 pad[0x18]; E_394300 e[1]; } H_394300;
typedef struct { u8 pad[0x74]; s32 arr[1]; } G_394300;
extern H_394300 *hud_archive;
extern G_394300 *hud_header;
void wad_decompress(u8 *, u32);
extern unsigned long special_texture_registers[];
extern unsigned long special_texture_registers_second[];
typedef struct { u8 p0[0x20]; s32 x20; u8 p24[0x10]; s32 x34; } S_1A1ED0_003947B0;
extern S_1A1ED0_003947B0 gs_buffer_addresses_00399980;
extern s32 vram_alloc_ptr;
extern s32 vram_alloc_base;
extern int sceGsSetDefLoadImage(void *, s16, s16, s32, s32, s32, s16, s16);
typedef s32 (*F12C9A0_3947B0)(void *, s16, s16, s32, s32, s32, s16, s16);
extern void flush_cache_syscall(s32);
extern int sceGsExecLoadImage(void *, void *);
extern s32 WaitGsPathsIdle(s32, s32);
extern void texture_write_gs_regs();
extern void texture_write_preset_gs_regs();
typedef struct { s32 pad[2]; s32 f8; s32 pad2[8]; } S_227600_00394B38;
extern S_227600_00394B38 packet_buffer_info_00399D08;
extern void texture_packets_setup();
typedef int u128_394C58 __attribute__((mode(TI)));
typedef struct 
{
  u8 p0[0xA];
  s16 hA;
  u8 pC[4];
} T_394C58;
typedef struct 
{
  u8 p0[0x20];
  s32 x20;
} ClutVramAddresses;
typedef struct 
{
  u8 p0[0x10];
  u8 b10;
  u8 p11[3];
  s32 x14;
  u8 p18[4];
  s32 x1C[1];
} MobyClassSequence;
typedef struct 
{
  u8 b0;
  u8 p1[0xB];
  s32 xC;
} MobyTextureList;
typedef struct 
{
  s32 x0;
  u8 b4;
  u8 b5;
  u8 b6;
  u8 b7;
  u8 b8;
  u8 b9;
  u8 bA;
  u8 bB;
  u8 bC;
  u8 pD[3];
  s32 x10;
  s32 x14;
  s32 x18;
  s32 x1C;
  s32 x20;
  s32 x24;
  s32 x28;
  u8 b2C;
  u8 p2D[0x1A];
  u8 b47;
  s32 x48[1];
} MobyClassHeader;
extern ClutVramAddresses gs_buffer_addresses_00399E28;
extern u8 moby_class_slots[];
extern s32 moby_class_texture_remaps[];
typedef struct { u8 p[0x2D]; u8 b2D; } S_4F78;
extern u8 moby_class_slots[];
extern s16 moby_class_ids[];
extern s32 moby_class_defs[];
extern s32 D_002DDC30[];
extern s32 moby_class_count;
extern s32 moby_missing_class_count;
extern void moby_class_relocate(s32, s32, void *, s32);
extern void moby_class_set_update();
typedef struct { u8 p0[0x64C]; s32 f64C; u8 p650[0x668 - 0x650]; s32 f668; s32 f66C; } HudDiscToc;
extern HudDiscToc disc_toc;
extern s32 *hud_archive_0039A530;
extern u8 D_01FF7FF0[];
extern s32 disc_read_blocking();
typedef struct { u8 p0[0x79A4]; s32 f79A4; u8 p79A8[8]; s32 f79B0; s32 f79B4; u8 p79B8[8]; s32 f79C0; s32 f79C4; } TransitionDiscToc;
typedef struct { u8 p0[0x90]; u32 f90; u32 f94; } SoundBankStatus;
extern TransitionDiscToc disc_toc_0039A5C0;
extern SoundBankStatus sound_slots_base[];
extern s32 memory_top_address[];
extern s32 transition_load_wait_frames;
extern s32 D_001D4D04;
extern s32 disc_read_spindle_mode;
extern s32 transition_load_progress;
extern s32 transition_load_started;
extern s32 level_wad_buffer;
extern void func_13CA28(void);
extern s32 snd_Pump(void);
extern s32 snd_CheckLoadInProgress(s32);
extern s32 CdStopRead(void);
extern s32 sce_cd_get_error(void);
extern void func_003A4660(void);
extern void sound_bank_load_global(void);
extern void sound_bank_load_entry(s32);
extern s32 snd_queue_command_08(void);

typedef struct { u8 p0[6]; u8 b6; u8 p7[5]; u8 bC; u8 pD[0x3B]; s32 w48[1]; } SceneActorClass;
typedef struct { u8 p0[0x24]; SceneActorClass *w24; u8 p28[0xA]; u16 h32; u16 h34; u8 p36[2]; long d38; u8 p40[2]; u8 b42; u8 b43; u8 p44[0x1E]; u8 b62; u8 b63; u8 p64[4]; s32 w68; u8 p6C[0x2C]; s32 w98; u8 p9C[0xE]; s16 hAA; u8 pAC[8]; s16 hB4; } SceneActorMoby;
typedef struct { u8 p0[0x38]; s32 w38; u8 p3C[4]; s16 h40; u8 p42[2]; s16 h44; u8 p46[2]; s16 h48; u8 p4A[0xA]; s32 w54; u8 p58[0xC]; s32 w64; u8 *w68; s32 w6C; u8 p70[0xC]; s16 h7C; s16 h7E; u8 p80[0x120]; SceneActorMoby *arr[1]; } SceneActorState;
typedef struct { u8 p0[0x25C0]; u8 *q25C0; } Q_395648;
extern SceneActorState moby_display_holder_0039A818;
extern Q_395648 hero;
extern SceneActorMoby *cutscene_class0_moby;
extern void flush_cache_syscall(s32);
extern SceneActorMoby *moby_spawn(s32, s32);
/* localdecomp:start func_0039A818 */
extern void moby_init();
/* Decompresses a scene block and creates or reuses one moby for each actor in it (class 0 uses
   an existing moby), then points each moby and its class at that actor's animation data.
   Probably sets up an in-engine cutscene. */
void front_scene_load(void) {
    u8 *scene;
    s32 *actor_offsets;
    s32 *actor;
    s32 i, k, class_id, b, x;
    s32 anim_data;
    SceneActorMoby *moby;
    flush_cache_syscall(0);
    wad_decompress((u8 *)moby_display_holder_0039A818.w6C, (u32)moby_display_holder_0039A818.w68);
    flush_cache_syscall(0);
    scene = moby_display_holder_0039A818.w68;
    moby_display_holder_0039A818.w38 = 0;
    actor_offsets = (s32 *)(scene + 0x14);
    moby_display_holder_0039A818.h40 = *(u16 *)(scene + 0);
    x = *(s32 *)(scene + 4);
    moby_display_holder_0039A818.h48 = *(u16 *)(scene + 8);
    moby_display_holder_0039A818.h44 = *(u16 *)(scene + 0xC);
    moby_display_holder_0039A818.w64 = (s32)scene + *(s32 *)(scene + 0x10);
    if (x != 0) {
        moby_display_holder_0039A818.h7C = x;
        moby_display_holder_0039A818.h7E = (x >> 16) + 1;
    }
    for (i = 0; i < moby_display_holder_0039A818.h44; i++) {
        actor = (s32 *)(scene + *actor_offsets++);
        class_id = *actor;
        actor += 3;
        anim_data = (s32)scene + *actor++;
        if (class_id == 0x215 || class_id == 0x10D1) class_id = 0xD54;
        moby = moby_display_holder_0039A818.arr[i];
        if (moby == 0) {
            if (class_id == 0) {
                moby = cutscene_class0_moby;
                moby_init(moby, 0);
            } else {
                moby = moby_spawn(class_id, 0);
            }
            moby->h32 = 0x1FF;
            moby->b62 = 0xFF;
            moby->h34 |= 6;
            moby->w98 = 0;
            moby->hB4 = 0;
            if (hero.q25C0 == 0) {
                moby->d38 = 0x0038383800000000L;
            } else {
                moby->d38 = *(long *)(hero.q25C0 + 0x38);
            }
            if (moby->w24->b6 != 0) moby->b63 = 0x18;
            b = moby->w24->bC;
            moby->w24->bC = b + 1;
            moby->b42 = b;
            moby->b43 = b;
            moby_display_holder_0039A818.arr[i] = moby;
            if (moby->hAA == 0xD54) moby_display_holder_0039A818.w54 = (s32)moby;
        }
        moby->w68 = anim_data;
        moby->w24->w48[moby->b42] = (s32)actor;
        for (k = 0; k < ((u8 *)actor)[0x10]; k++) {
            s32 *q = (s32 *)((u8 *)actor + 0x1C);
            q[k] = (s32)actor + q[k];
        }
    }
}
/* localdecomp:end func_0039A818 */

/* localdecomp:start func_0039AA70 */
typedef struct {
    u8 pad0[0x6C];
    u32 f6C;
    u8 pad1[0x20];
    u32 slots[1];
} SceneChunkTable;

extern SceneChunkTable moby_display_holder[];
extern u32 D_00227590[];
extern u32 packet_buffer_size;
extern void front_scene_load(void);

/* Loads scene number scene_index with `front_scene_load`, using that scene's entry as the source,
   then restores the default source pointer. */
void front_scene_load_set(s32 scene_index) {
    u32 scene_source = moby_display_holder[0].slots[scene_index];

    moby_display_holder[0].f6C = scene_source;
    front_scene_load();
    moby_display_holder[0].f6C = D_00227590[0] + packet_buffer_size;
}
/* localdecomp:end func_0039AA70 */
