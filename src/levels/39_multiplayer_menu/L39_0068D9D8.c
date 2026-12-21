#include "common.h"

/* localdecomp:start func_L39_0068D9D8 */
/*
 * mp_announcements_screen_enter: Opens the ANNOUNCEMENTS screen (screen 2, vtable
 * D_L39_0047C620) (vtable +0xEC): sets the title (text 0xFFE), the footers (0x218, 0x1924 and
 * 0xCD5) and the two panels, opens the menu and fills the list widget (+0x114) with the
 * announcement line (text 0x1014), and, when a clan record exists, also two separators and
 * texts 0x1608 and 0x1010. It then sets the list's modes, marks it active and starts the scroll
 * at 0 with a range of 50.0 (+0x770, +0x774).
 */
__asm__(".extern D_L39_0024D760, 16");
extern s32 *D_L39_0024D760;
extern u8 D_L39_00247C30[];
extern s32 func_L39_0067F100(s32);
extern void func_L39_0068A9B8(s32);
extern u8 *func_00381FF0(s32);
extern void func_L39_00689BD8(void *, u8 *);
extern void func_L39_00689D28(void *, u8 *);
extern void func_L39_00689E58(void *, u8 *, u32, f32, f32);
extern void func_L39_00689DB8(void *, u8 *);
extern void func_L39_0068A6D0(void *, s32, f32, f32, f32, f32, u32);
extern void func_L39_0068A7B8(void *, s32, u32, f32, f32, f32, f32);
extern void func_L39_0068AAB8(void *);

void func_L39_0068D9D8(u8 *menu) {
    void *lines[5];
    s32 *clan;
    s32 line_count;

    func_L39_0067F100(0x220000);
    func_L39_0068A9B8(0);
    func_L39_00689BD8(menu, func_00381FF0(0xFFE));
    func_L39_00689D28(menu, func_00381FF0(0x218));
    func_L39_00689E58(menu, func_00381FF0(0x1924), 0x706EC8FF, 0.7f, 1.0f);
    func_L39_00689DB8(menu, func_00381FF0(0xCD5));
    func_L39_0068A6D0(menu, 0, 0.5f, 0.27f, 0.82f, 0.27f, 0x332299DE);
    func_L39_0068A6D0(menu, 1, 0.5f, 0.635f, 0.82f, 0.45f, 0x332299DE);
    func_L39_0068A7B8(menu, 0, 0x331465B7, 0.5f, 0.43f, 0.41f, 0.78f);
    func_L39_0068AAB8(menu);
    clan = (s32 *)D_L39_0024D760[0x38 / 4];
    lines[0] = func_00381FF0(0x1014);
    line_count = 1;
    if (*clan >= 0) {
        u8 *separator = D_L39_00247C30;
        lines[1] = separator;
        lines[2] = func_00381FF0(0x1608);
        lines[3] = separator;
        lines[4] = func_00381FF0(0x1010);
        line_count = 5;
    }
    {
        u8 *list = *(u8 **)(menu + 0x114);
        (*(void (**)(void *, s32, void **))(*(u8 **)(list + 0x60) + 0x6C))(list, line_count, lines);
    }
    {
        u8 *list = *(u8 **)(menu + 0x114);
        (*(void (**)(void *, s32, s32))(*(u8 **)(list + 0x60) + 0x20))(list, 2, 0);
    }
    {
        u8 *list = *(u8 **)(menu + 0x114);
        (*(void (**)(void *, s32, s32))(*(u8 **)(list + 0x60) + 0x1C))(list, 1, 0);
    }
    {
        u8 *list = *(u8 **)(menu + 0x114);
        (*(void (**)(void *, s32))(*(u8 **)(list + 0x60) + 0x84))(list, 1);
    }
    {
        u8 *list = *(u8 **)(menu + 0x114);
        (*(void (**)(void *, s32))(*(u8 **)(list + 0x60) + 0x40))(list, 1);
    }
    menu[0x2A8] = 1;
    *(s32 *)(menu + 0x770) = 0;
    *(f32 *)(menu + 0x774) = 50.0f;
    menu[0x2B8] = 1;
}
/* localdecomp:end func_L39_0068D9D8 */
