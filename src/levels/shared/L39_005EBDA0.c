#include "common.h"

/* localdecomp:start func_L39_005EBDA0 */
extern s32 func_L01_00517688(void);
typedef struct { u8 pad[0x4500]; } D_002FB100_t;
extern D_002FB100_t *func_L39_0061BF38(s32 i);
typedef struct { s32 v[4]; } S_005EBDA0;
extern s32 D_L39_0024C878;
extern s32 D_L39_0024C868[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024C868, 4");
extern s32 D_001D865C_sda;
extern s32 D_001D8660_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8660_sda, 4");
extern s32 D_001D8658_sda;
extern s32 D_001D8580_sda;
typedef struct { u8 pad[0x1C0]; s32 held; s32 pressed; } P_005EBDA0;
typedef struct { u8 pad[0x2534]; P_005EBDA0 *pad_; } Q_005EBDA0;

/* Returns the buttons pressed this frame on the current context's controller, with auto-repeat:
   while the same buttons stay held, those in the repeat mask are reported again after a first
   delay and then every repeat period. */
s32 func_L39_005EBDA0(void) {
    s32 context;
    Q_005EBDA0 *hero;
    s32 held, pressed;
    if (D_L39_0024C878 == 0) {
        D_L39_0024C878 = 1;
        *(S_005EBDA0 *)D_L39_0024C868 = (S_005EBDA0){ { D_001D865C_sda, D_001D865C_sda, D_001D865C_sda, D_001D865C_sda } };
    }
    context = func_L01_00517688();
    hero = (Q_005EBDA0 *)func_L39_0061BF38(context);
    held = hero->pad_->held;
    pressed = hero->pad_->pressed;
    if (held != 0 && held == D_001D8660_sda[context]) {
        if (--D_L39_0024C868[context] == 0 || D_L39_0024C868[context] == 0xFF) {
            D_L39_0024C868[context] = D_001D8658_sda;
            pressed = hero->pad_->held & D_001D8580_sda;
        }
    } else {
        D_L39_0024C868[context] = D_001D865C_sda;
    }
    D_001D8660_sda[context] = hero->pad_->held;
    return pressed;
}
/* localdecomp:end func_L39_005EBDA0 */
