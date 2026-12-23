#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U version of func_003BCC10 (boot_elf): 25 -> 30; 25 -> 30 */
#include "common.h"


extern s32 func_12C908(s32);
extern s32 func_13B620(void);



typedef struct {
    char pad_0[0x74];
    s32 field_74;      
    s32 field_78;       
} SaveScreenRequestBlock;
typedef struct { u8 pad[0xC]; u8 *buf[4]; } SaveListTextBuffers;
typedef struct { u32 a; u32 b; } BufferPoolSlot;
typedef struct { s32 id; s32 fl; } BufferPoolEntry;
typedef struct { u8 pad[4]; s16 f4; } MusicStreamView;
extern MusicStreamView D_1CCFD0_003BB820[];
typedef struct { s32 f0; s32 f4; } LevelTextIds;
extern void func_11B2E8();
extern void func_13BC30(s32, void *, unsigned long);
extern void func_11F0A0();
extern void func_13CA20();
extern void func_13CA28();
extern void func_13B620_003BBC00();
extern void func_13C0B8(s32, s32, s32, s32, s32, s32, void *, long);
extern void func_13C230(int, int, int);
typedef struct { u8 pad0[8]; s32 f8; u8 pad1[0x90]; s32 tbl[1]; } TransitionDataHeader;
typedef struct { s32 a[1]; } A_3B6F28;
typedef struct { u8 pad[0xA4]; u32 fA4; } S_1A30B0_3B6F28;
extern void func_11F0A0();
extern void func_13BED0();
typedef struct { u8 p0[0xC]; s32 fC; } P_3B70A8;
extern void func_11F0A0();
typedef struct { s32 off; s32 sz; } SceneChunkEntry;
typedef struct { u8 pad0[0x68]; s32 f68; s32 f6C; u8 pad70[0x20]; s32 f90[0x44]; } SceneBlockPointers;
typedef struct { u8 pad0[8]; s32 f8; u8 pad1[0x60]; s32 tbl[1]; } SceneSetHeader;
typedef struct { u8 pad0[0xC]; s32 fC; s32 f10; u8 *f14; SceneSetHeader *f18; } PacketBufferHeader;
typedef struct { u8 p0[0x44]; s16 n; u8 p1[0x15A]; void *slot[1]; } SceneMobyList;
typedef struct { u8 p0[0xC]; u8 c; u8 p1[0x3B]; s32 q[1]; } SceneMobyClass;
typedef struct { u8 p0[0x24]; SceneMobyClass *in; } SceneListMoby;
extern void transition_draw_overlay_us(void);
typedef struct { u8 p0[0x15C]; s32 f15C; s32 f160; s32 f164; } S_142430_3B7378;
extern S_142430_3B7378 D_142430_003BCC10;
extern s32 save_spinner_frames_us;
extern s32 screen_height_us;
extern s32 frame_counter_total_us;
extern f32 screen_fade_strength_us;
extern void begin_dma_section(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern long fx_tex0(s32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void draw_rotated_quad(f32, f32, f32, f32, f32, s32, s32, long);
extern void dma_close_draw_section(void);
extern void fill_screen_rgba(s32, s32, s32, s32);
/* localdecomp:start func_U_003BCB38 */
__asm__(".extern D_U_001D8D20, 4");
void transition_draw_overlay_us(void) {
    f32 rotation, y, size;
    if ((D_142430_003BCC10.f15C == 15 || D_142430_003BCC10.f15C == 16) ||
        D_142430_003BCC10.f164 == 15 || save_spinner_frames_us != 0) {
        size = 272.0f;
        begin_dma_section(1);
        packet_set_gs_register(0x42, 0x8000000044UL);
        packet_set_gs_register(0x47, 0x3004B);
        fx_screen_rect_textured(0x2C, screen_height_us - 96, 64, 64, 0, 0, 64, 64, 0x80808080UL, fx_tex0(3));
        rotation = (f32)(frame_counter_total_us % 55) * -6.2831855f / 55.0f;
        y = (f32)((screen_height_us - 64) << 4);
        draw_rotated_quad(1216.0f, y, size, size, rotation, 64, 64, fx_tex0(4));
        dma_close_draw_section();
        if ((D_142430_003BCC10.f15C == 15 || D_142430_003BCC10.f15C == 16) ||
            D_142430_003BCC10.f164 == 15) {
            save_spinner_frames_us = 30;
        } else {
            save_spinner_frames_us--;
        }
    }
    packet_set_gs_register(0x42, 0x8000000044UL);
    fill_screen_rgba(0, 0, 0, (s32)(screen_fade_strength_us * 128.0f));
}
/* localdecomp:end func_U_003BCB38 */
