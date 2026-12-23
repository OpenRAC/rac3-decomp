#include "common.h"

/* localdecomp:start func_L39_006B71B8 */
typedef struct ProfileEditorWidgetMethods {
    char _p0[0x44];
    void (*setTextOffset)(void *, s32, f32, f32);
} ProfileEditorWidgetMethods;
typedef struct ProfileEditorWidget {
    char _p0[0x60];
    ProfileEditorWidgetMethods *methods;
} ProfileEditorWidget;
typedef struct ProfileEditorScreen {
    char _p0[0x110];
    ProfileEditorWidget *firstItem;
    char _p1[0xC];
    ProfileEditorWidget *choice;
    char _p2[0x184];
    s32 editorState;
    char _p3[8];
    s32 skin21Progress;
    s32 skin18Progress;
} ProfileEditorScreen;

extern s32 func_L39_0067F100(s32);
extern void func_L39_0068A9B8(s32);
extern s32 func_L01_00517918(s32);
extern s32 func_00381FF0(s32);
extern void func_L39_00689BD8(void *, s32);
extern void func_L39_00689D28(void *, s32);
extern void func_L39_00689B80(void *);
extern void func_L39_0068AAB8(void *);
extern void func_L39_006B8458(void *);
extern void func_L39_006B8698(void *);
extern void func_L01_00480B10(s32);
__asm__(".extern D_001DDA54_sda, 4");
extern s32 D_001DDA54_sda;

/* mp_profile_editor_open: (screen) Screen 29 (profile editor). Prepare the profile widgets,
 * skin choices and preview placement. */
void func_L39_006B71B8(ProfileEditorScreen *screen) {
    f32 offset;
    func_L39_0067F100(0x3D0000);
    offset = 0.4f;
    func_L39_0068A9B8(0);
    func_L01_00517918(2);
    func_L39_00689BD8(screen, func_00381FF0(0x10C7));
    func_L39_00689D28(screen, func_00381FF0(0x124));
    func_L39_00689B80(screen);
    func_L39_0068AAB8(screen);
    func_L39_006B8458(screen);
    func_L39_006B8698(screen);
    screen->editorState = 1;
    func_L01_00480B10(0xA);
    D_001DDA54_sda = 0;
    screen->skin21Progress = -1;
    screen->skin18Progress = -1;
    screen->firstItem->methods->setTextOffset(screen->firstItem, 1, offset, 0.0f);
    screen->choice->methods->setTextOffset(screen->choice, 1, 0.15f, offset);
}
/* localdecomp:end func_L39_006B71B8 */
