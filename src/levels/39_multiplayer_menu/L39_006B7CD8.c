#include "common.h"

/* localdecomp:start func_L39_006B7CD8 */
typedef struct ProfileEditorWidgetMethods { u8 pad[0xF0]; void (*close)(void *); } ProfileEditorWidgetMethods;
typedef struct ProfileEditorWidget { u8 pad[0x60]; ProfileEditorWidgetMethods *methods; } ProfileEditorWidget;
extern s32 D_001DDA44_sda;
extern s32 D_001DDA64_sda;
extern u8 D_001D82EC_sda;
extern s32 D_00241440;
__asm__(".extern D_00241440, 16");
extern u8 D_L39_0037C848[];
extern void func_L39_006B6BD0(void);
extern void func_L39_006B6C30(void);
extern void func_L01_004792D8(void (*)(void));
extern s32 func_L39_005BF798(int, int, int, int, int);
extern void func_L39_00689A70(void);

/* mp_profile_editor_save: (screen) Mark the record in use, clear an unused password and request
 * a save with a completion callback. */
void func_L39_006B7CD8(ProfileEditorWidget *screen) {
    ProfileEditorWidgetMethods *methods;
    u8 *record = D_L39_0037C848 + D_001DDA44_sda * 0x1F0;

    record[0xEC] = 1;
    if (!(record[0x50] & 1)) {
        record[0x3D] = 0;
    }
    func_L39_006B6BD0();
    func_L01_004792D8(func_L39_006B6C30);
    D_001D82EC_sda = 0;
    /* Mode 0x12 handles storage. Operation 1 saves the profiles. */
    func_L39_005BF798(0x12, 1, 1, 0, 0);
    methods = screen->methods;
    D_00241440 = 1;
    methods->close(screen);
    func_L39_00689A70();
    D_001DDA64_sda = 0;
}
/* localdecomp:end func_L39_006B7CD8 */
