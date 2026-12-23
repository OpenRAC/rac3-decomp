#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006B7EB0 (src/levels/39_multiplayer_menu/L39_006B7EB0.c) */
extern s32 mp_preview_clip_pending_us;
extern s32 D_001DDBAC_sda;
extern s32 D_001DDBB0_sda_006B54A8;
extern s32 D_001DDBB4_sda;
extern s32 D_001DDBB8_sda;

/* localdecomp:start func_L39_006B54A8 */
typedef int u128_006B7EB0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_006B7EB0;

typedef struct {
    u8 pad0[0x10];
    V4_006B7EB0 q10;
    u8 pad20[0x12];
    s16 h32;
    u16 h34;
    u8 pad36[0x12];
    f32 f48;
    u8 pad4C[0x14];
    u8 b60;
    u8 pad61[0x1D];
    u8 b7E;
    u8 pad7F[0x41];
    V4_006B7EB0 mC0;
    V4_006B7EB0 mD0;
    V4_006B7EB0 mE0;
    V4_006B7EB0 mF0;
} ProfileEditorPositionData;

typedef struct {
    V4_006B7EB0 r[4];
} ProfileEditorRowsRef;


__asm__(".extern D_L39_0024145C, 16");
__asm__(".extern D_L39_00242A90, 16");
__asm__(".extern D_L39_0024D358, 16");
__asm__(".extern D_001DDA60_sda, 4");
__asm__(".extern D_001DDA50_sda_006B54A8, 4");
__asm__(".extern D_001DDB80_sda, 4");
__asm__(".extern D_001DDB90_sda, 4");
__asm__(".extern D_001DDB68_sda, 4");
__asm__(".extern D_001DDB58_sda, 4");
__asm__(".extern D_001DDBA8_sda, 4");
__asm__(".extern D_001DDA10_sda, 4");
__asm__(".extern D_001DDA14_sda, 1");
__asm__(".extern D_001E1AC8_sda, 4");
__asm__(".extern D_001E0404_sda, 4");
__asm__(".extern D_001DDBAC_sda, 4");
__asm__(".extern D_001DDBB0_sda_006B54A8, 4");
__asm__(".extern D_001DDBB4_sda, 4");
__asm__(".extern D_001DDBB8_sda, 4");
extern s32 current_level_mp_us;
extern s32 mp_pending_game_mode_us;
extern ProfileEditorPositionData *mp_preview_models_us[];
extern s32 mp_preview_skin_class_ids_us[];
extern ProfileEditorPositionData *mp_preview_attachment_us;
typedef struct {
    u128_006B7EB0 pos;
    u128_006B7EB0 unk10;
    u8 pad20[0x380 - 0x20];
    f32 c[12];
    u8 pad3B0[0x460 - 0x3B0];
} ProfileEditorVectorData;
typedef struct {
    u128_006B7EB0 pos;
    u128_006B7EB0 unk10;
    u8 unk20[48];
} ProfileEditorVectorData5;
extern ProfileEditorVectorData mp_game_cameras_us[];
extern ProfileEditorVectorData5 view_camera_mp_us;
extern s32 D_001DDBA8_sda;
extern s32 D_001DDA10_sda;
extern u8 D_001DDA14_sda;
extern ProfileEditorPositionData *D_001E1AC8_sda;
extern V4_006B7EB0 D_001DDA60_sda __attribute__((section(".sdata")));
extern V4_006B7EB0 D_001DDA50_sda_006B54A8 __attribute__((section(".sdata")));
extern V4_006B7EB0 D_001DDB80_sda __attribute__((section(".sdata")));
extern V4_006B7EB0 D_001DDB90_sda __attribute__((section(".sdata")));
extern f32 D_001DDB68_sda[] __attribute__((section(".sdata")));
extern s32 D_001DDB58_sda[] __attribute__((section(".sdata")));
extern s32 D_001E0404_sda;
extern f32 mp_view_context_us[];

extern void mp_class_interfaces_copy(void);
extern ProfileEditorPositionData *func_003BCFB0(s32, s32);
extern void func_003BD0D8(void *, s32);
extern void func_003C1A40(void *, s32, s32, s32, s32);
extern s32 rand_below_mp_us(s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_003C26C8(void *);
extern void func_00388BD0(void *, void *);
extern void func_00382F40(void);
extern void func_00388550(void *, void *, s32);
extern void func_00381F18(void);
extern void view_projection_setup_mp(void);
extern s32 func_0012CD60(void);
extern void func_003BE1A0(void);
extern void func_003BE118(void);
extern void func_003BE140(void);
extern void func_003BD8A0(void);
extern void func_L39_00586D40(void);
extern void func_003BD9A0(void *, s32, void *);
extern void func_003C1A90(void *);
extern void func_003A3FB0(s32, s32, s32, s32);
extern void func_L39_005AA108(void *, s32);
extern void func_003BE170(void);
extern void func_003BE2E0(void);
extern void func_003A4720(s32);
extern void func_0012CDB0(void);
extern void func_003A3DA0(s32);
extern void func_003BDC90(void);

void mp_profile_editor_draw_preview_us(void) {
    ProfileEditorRowsRef m;
    ProfileEditorPositionData *list[4];
    s32 n = 0;
    s32 i;
    f32 save;

    if (current_level_mp_us != 0x27) {
        return;
    }
    if (--D_001DDBA8_sda <= 0) {
        D_001DDBA8_sda = 0;
    } else {
        D_001DDA10_sda = -1;
    }
    if (D_001DDA10_sda == -1) {
        return;
    }
    mp_class_interfaces_copy();
    if (mp_pending_game_mode_us == 0) {
        return;
    }
    if (mp_preview_models_us[D_001DDA10_sda] == 0) {
        mp_preview_models_us[D_001DDA10_sda] = func_003BCFB0(mp_preview_skin_class_ids_us[D_001DDA10_sda], 0);
        func_003BD0D8(mp_preview_models_us[D_001DDA10_sda], mp_preview_skin_class_ids_us[D_001DDA10_sda]);
        mp_preview_models_us[D_001DDA10_sda]->h32 = 0xC0;
        func_003C1A40(mp_preview_models_us[D_001DDA10_sda], 0x808080, 0, 0, 0);
        *(u128_006B7EB0 *)&mp_preview_models_us[D_001DDA10_sda]->mF0 = *(u128_006B7EB0 *)&D_001DDA60_sda;
        mp_preview_models_us[D_001DDA10_sda]->b7E |= 0x80;
        mp_preview_models_us[D_001DDA10_sda]->b7E &= 0x8F;
        i = rand_below_mp_us(4);
        mp_preview_models_us[D_001DDA10_sda]->f48 = D_001DDB68_sda[i];
        func_003BE4F0(mp_preview_models_us[D_001DDA10_sda], D_001DDB58_sda[i], 0, 10);
        func_003C26C8(mp_preview_models_us[D_001DDA10_sda]);
    }
    if (mp_preview_attachment_us == 0) {
        mp_preview_attachment_us = func_003BCFB0(0x1094, 0);
        func_003C1A40(mp_preview_attachment_us, 0x808080, 0, 0, 0);
        func_003BD0D8(mp_preview_attachment_us, 0x1094);
        mp_preview_attachment_us->h32 = 0xC0;
        mp_preview_attachment_us->mF0.z = 3.1415927f;
        func_003BE4F0(mp_preview_attachment_us, 1, 0, 10);
    }
    func_00388BD0(view_camera_mp_us.unk20, &D_001DDA50_sda_006B54A8);
    D_001E0404_sda = 0;
    func_00382F40();
    mp_game_cameras_us[0].pos = view_camera_mp_us.pos;
    mp_game_cameras_us[0].unk10 = view_camera_mp_us.unk10;
    func_00388550(mp_game_cameras_us[0].c, view_camera_mp_us.unk20, 0x30);
    func_00381F18();
    save = mp_view_context_us[44];
    mp_view_context_us[44] = 0.62f;
    view_projection_setup_mp();
    func_0012CD60();
    func_003BE1A0();
    func_003BE118();
    func_003BE140();
    view_camera_mp_us.pos = *(u128_006B7EB0 *)&D_001DDB80_sda;
    func_00381F18();
    func_003BD8A0();
    func_L39_00586D40();
    mp_preview_models_us[D_001DDA10_sda]->b7E &= 0x8F;
    mp_preview_models_us[D_001DDA10_sda]->b7E |= (D_001DDA14_sda << 4) & 0x70;
    *(u128_006B7EB0 *)&mp_preview_models_us[D_001DDA10_sda]->q10 = *(u128_006B7EB0 *)&D_001DDB90_sda;
    if ((mp_preview_models_us[D_001DDA10_sda]->b60 & 2) && rand_below_mp_us(2) == 0) {
        i = rand_below_mp_us(4);
        func_003BE4F0(mp_preview_models_us[D_001DDA10_sda], D_001DDB58_sda[i], 0, 10);
        mp_preview_models_us[D_001DDA10_sda]->f48 = D_001DDB68_sda[i];
    }
    func_003BD9A0(mp_preview_models_us[D_001DDA10_sda], 0, &m);
    *(u128_006B7EB0 *)&mp_preview_attachment_us->q10 = *(u128_006B7EB0 *)&m.r[3];
    *(u128_006B7EB0 *)&mp_preview_attachment_us->mC0 = *(u128_006B7EB0 *)&m.r[0];
    *(u128_006B7EB0 *)&mp_preview_attachment_us->mD0 = *(u128_006B7EB0 *)&m.r[1];
    *(u128_006B7EB0 *)&mp_preview_attachment_us->mE0 = *(u128_006B7EB0 *)&m.r[2];
    *(u128_006B7EB0 *)&mp_preview_attachment_us->mF0 = *(u128_006B7EB0 *)&m.r[3];
    mp_preview_attachment_us->h34 |= 0x100;
    func_003C1A90(mp_preview_models_us[D_001DDA10_sda]);
    func_003C1A90(D_001E1AC8_sda);
    func_003C26C8(mp_preview_models_us[D_001DDA10_sda]);
    func_003C26C8(D_001E1AC8_sda);
    if (mp_preview_clip_pending_us == 1) {
        func_003A3FB0(D_001DDBAC_sda, D_001DDBB0_sda_006B54A8, D_001DDBB4_sda, D_001DDBB8_sda);
        mp_preview_clip_pending_us = 0;
    }
    func_L39_005AA108(mp_preview_models_us[D_001DDA10_sda], 1);
    func_L39_005AA108(mp_preview_attachment_us, 1);
    list[n++] = mp_preview_models_us[D_001DDA10_sda];
    func_003BE170();
    func_003BE2E0();
    func_003A4720(0x2080000);
    func_003A3FB0(0, 0x1FF, 0, 0x19F);
    func_0012CDB0();
    func_003A3DA0(0x10);
    func_003BDC90();
    mp_view_context_us[44] = save;
    view_projection_setup_mp();
    D_001DDA10_sda = -1;
}
/* localdecomp:end func_L39_006B54A8 */
