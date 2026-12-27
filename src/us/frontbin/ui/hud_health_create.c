#include "common.h"
#include "names/us/frontbin.h"
#include "structs/ui_types.h"

/* NTSC-U version of `hud_health_create` in src/frontbin/ui/hud_health_draw.c: (frontbin). */
/* localdecomp:start func_U_003DF038 */
/* NTSC-U menu geometry constants, verified against retail instructions. */


__asm__(".extern D_U_001D9594_003DF038, 1");
__asm__(".extern D_U_001D959D_003DF038, 1");
__asm__(".extern D_U_001D959C_003DF038, 1");
__asm__(".extern D_U_001D97A0_003DF038, 4");
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 (*isA)(void *, s32);
} VT_3DF038;
typedef struct {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ VT_3DF038 *vt;
    /* 0x0C */ u8 padC[0x3E];
    /* 0x4A */ s16 unk_4A;
} W_3DF038;

extern u8 D_U_001D9594_003DF038;
extern u8 D_U_001D959D_003DF038;
extern u8 D_U_001D959C_003DF038;
extern s32 D_U_001D97A0_003DF038;
extern s32 D_U_001DA868_003DF038[2];
extern LevelFrameCountView D_U_001DA9B8_003DF038[];

extern void func_U_003E1E48_003E4588_003E4588(s32);
extern void func_U_00388440_003DF038(void *, s32, s32);
extern void func_U_003AFAA8_003DF038(s32);
extern s32 gui_create_model(s32);
extern s32 gui_create_sprite(s32);
extern s32 gui_create_text(s32);
extern s32 func_U_0037DF98_003DF038(s32);
extern s32 func_U_0038E1E0_003DF038(void);
extern s32 func_U_003E3A80_003DF038(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_U_003E3BD0_003DF038(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_U_003E2560_003DF038(s32, s32);
extern s32 func_U_003E23C0_003DF038(s32, s32, s32);
extern s32 func_U_003E22D0_003DF038(s32, s32, s32);
extern s32 func_U_003E2A90_003DF038(s32, s32, s32, s32, s32);
extern s32 func_U_003E2B98_003DF038(s32, s32, s32);
extern s32 func_U_003E1E50_003DF038(s32, f32, f32);
extern s32 func_U_003E2028_003DF038(s32, f32, f32);
extern s32 func_U_003E2C88_003DF038(s32, f32, f32);
extern s32 func_U_003E29B8_003DF038(s32, s32);
extern s32 func_U_003E2808_003DF038(s32, s32);
extern s32 func_U_003E2728_003E4588_003E4588(s32, void *);
extern s32 func_U_003E28E0_003DF038(s32, s32);
extern s32 func_U_003E30C8_003DF038(s32, s32);
extern s32 func_U_003E2DE0_003DF038(s32, s32);
extern void func_U_003E1AA0_003E4588_003E4588(s32, s32);
extern void func_U_003DE8F0_003DF038(void);
extern LevelFrameCountView *func_U_003E16B8_003E4588_003E4588(LevelFrameCountView *);
extern s32 func_U_003E1898_003E4588_003E4588(LevelFrameCountView *);
extern W_3DF038 *func_U_003E0E28_003DF038(s32, s32);

/* Builds the health HUD when its screen starts: creates the model, sprite and text elements,
   places, sizes and colors them, adds them to container 0x90000, puts it in root slot 7 and draws
   the first values. */
void hud_health_create(s32 arg0) {
    LevelFrameCountView *p;
    LevelFrameCountView *q;
    W_3DF038 *t;
    W_3DF038 *v;

    D_U_001D9594_003DF038 = 1;
    func_U_003E1E48_003E4588_003E4588(1);
    func_U_00388440_003DF038(D_U_001DA868_003DF038, 0, 8);
    func_U_003AFAA8_003DF038(0x90000);
    gui_create_model(0x90001);
    gui_create_model(0x90002);
    gui_create_sprite(0x90003);
    gui_create_sprite(0x90004);
    gui_create_sprite(0x90005);
    gui_create_text(0x90006);
    gui_create_sprite(0x90007);
    func_U_003E3A80_003DF038(0x9000C, func_U_0037DF98_003DF038(0x182D), 0x8066CCFF, 0.4285f, 0.1315f, 0.6f, 0.6f);
    func_U_003E2560_003DF038(0x9000C, 1);
    func_U_003E3BD0_003DF038(0x90008, 0x706EC8FF, 0, 0.598917f, 0.074f, 0.043083f, 0.050416f);
    func_U_003E23C0_003DF038(0x90008, 1, 3);
    func_U_003E2A90_003DF038(0x90008, 0x601465B7, 0x6066CCFF, 0x601465B7, 0x6066CCFF);
    func_U_003E2B98_003DF038(0x90002, func_U_0038E1E0_003DF038(), 0x8C);
    func_U_003E2B98_003DF038(0x90001, func_U_0038E1E0_003DF038(), 0x8D);
    func_U_003E1E50_003DF038(0x90003, 0.487997f, 0.074f);
    func_U_003E1E50_003DF038(0x90004, 0.440497f, 0.074f);
    func_U_003E1E50_003DF038(0x90005, 0.39347f, 0.074f);
    func_U_003E1E50_003DF038(0x90006, 0.627999f, 0.069f);
    func_U_003E2028_003DF038(0x90006, 0.003f, 0.003f);
    func_U_003E29B8_003DF038(0x90006, 1);
    func_U_003E1E50_003DF038(0x90007, 0.464136f, 0.1335f);
    func_U_003E2C88_003DF038(0x90003, 0.035f, 0.035f);
    func_U_003E2C88_003DF038(0x90004, 0.035f, 0.035f);
    func_U_003E2C88_003DF038(0x90005, 0.035f, 0.035f);
    func_U_003E2C88_003DF038(0x90006, 1.0f, 1.0f);
    func_U_003E2C88_003DF038(0x90007, 0.0f, 0.008f);
    func_U_003E2808_003DF038(0x90001, 0x331465B7);
    func_U_003E2808_003DF038(0x90002, 0x332299DE);
    func_U_003E2808_003DF038(0x90003, 0x8066CCFF);
    func_U_003E2808_003DF038(0x90004, 0x8066CCFF);
    func_U_003E2808_003DF038(0x90005, 0x8066CCFF);
    func_U_003E2808_003DF038(0x90006, 0x8066CCFF);
    func_U_003E2808_003DF038(0x90007, 0x706EC8FF);
    func_U_003E2728_003E4588_003E4588(0x90006, D_U_001DA868_003DF038);
    func_U_003E23C0_003DF038(0x90006, 1, 1);
    func_U_003E23C0_003DF038(0x90007, 1, 3);
    func_U_003E22D0_003DF038(0x90006, 0x40, 1);
    func_U_003E22D0_003DF038(0x90003, 0x40, 1);
    func_U_003E22D0_003DF038(0x90004, 0x40, 1);
    func_U_003E22D0_003DF038(0x90005, 0x40, 1);
    func_U_003E23C0_003DF038(0x90003, 1, 3);
    func_U_003E23C0_003DF038(0x90004, 1, 3);
    func_U_003E23C0_003DF038(0x90005, 1, 3);

    func_U_003E28E0_003DF038(0x90003, 0xED1C);
    p = D_U_001DA9B8_003DF038;
    if (p->unk_04) q = p; else q = func_U_003E16B8_003E4588_003E4588(p);
    t = func_U_003E0E28_003DF038(func_U_003E1898_003E4588_003E4588(q), 0x90003);
    v = (t != 0 && t->vt->isA(t, D_U_001D97A0_003DF038) != 0) ? t : 0;
    v->unk_4A = 0;

    func_U_003E28E0_003DF038(0x90004, 0xED1D);
    p = D_U_001DA9B8_003DF038;
    if (p->unk_04) q = p; else q = func_U_003E16B8_003E4588_003E4588(p);
    t = func_U_003E0E28_003DF038(func_U_003E1898_003E4588_003E4588(q), 0x90004);
    v = (t != 0 && t->vt->isA(t, D_U_001D97A0_003DF038) != 0) ? t : 0;
    v->unk_4A = 0;

    func_U_003E28E0_003DF038(0x90005, 0xED1E);
    p = D_U_001DA9B8_003DF038;
    if (p->unk_04) q = p; else q = func_U_003E16B8_003E4588_003E4588(p);
    t = func_U_003E0E28_003DF038(func_U_003E1898_003E4588_003E4588(q), 0x90005);
    v = (t != 0 && t->vt->isA(t, D_U_001D97A0_003DF038) != 0) ? t : 0;
    v->unk_4A = 0;

    func_U_003E3BD0_003DF038(0x9000A, 0x59000000, 0, 0.61558104f, 0.0739995f, 0.230333f, 0.049333f);
    func_U_003E23C0_003DF038(0x9000A, 2, 3);
    func_U_003E3BD0_003DF038(0x9000B, 0x59000000, 0, 0.385248f, 0.0739995f, 0.230333f, 0.049333f);
    func_U_003E23C0_003DF038(0x9000B, 1, 3);
    func_U_003E2A90_003DF038(0x9000B, 0x601465B7, 0x6066CCFF, 0x601465B7, 0x6066CCFF);
    func_U_003E30C8_003DF038(0x90000, 0x90001);
    func_U_003E30C8_003DF038(0x90000, 0x90002);
    func_U_003E30C8_003DF038(0x90000, 0x9000A);
    func_U_003E30C8_003DF038(0x90000, 0x9000B);
    func_U_003E30C8_003DF038(0x90000, 0x90006);
    func_U_003E30C8_003DF038(0x90000, 0x90007);
    func_U_003E30C8_003DF038(0x90000, 0x90008);
    func_U_003E30C8_003DF038(0x90000, 0x90003);
    func_U_003E30C8_003DF038(0x90000, 0x90004);
    func_U_003E30C8_003DF038(0x90000, 0x90005);
    func_U_003E30C8_003DF038(0x90000, 0x9000C);
    func_U_003E2DE0_003DF038(7, 0x90000);
    func_U_003E1AA0_003E4588_003E4588(arg0, 1);
    func_U_003DE8F0_003DF038();
    func_U_003E1E48_003E4588_003E4588(0);
    D_U_001D959D_003DF038 = 0;
    D_U_001D959C_003DF038 = 1;
}
/* localdecomp:end func_U_003DF038 */
