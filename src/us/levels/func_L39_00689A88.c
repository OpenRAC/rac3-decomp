#include "common.h"

/* NTSC-U counterpart of func_L39_0068C4E0. */
/* localdecomp:start func_L39_00689A88 */
typedef struct {
    u8 key[0x20];
    char name[0x13];
    u8 flags;
    u8 pad34[0x1BC];
} Entry_00689A88;

typedef struct {
    u8 pad0[0x6C];
    s32 error;
} Connection_00689A88;

typedef struct {
    u8 pad0[0x30];
    Connection_00689A88 *connection;
    u8 pad34[4];
    u8 *p38;
    u8 pad3C[0x18];
    void *p54;
} Network_00689A88;

typedef struct {
    u8 pad0[0x2B9];
    u8 connected;
    u8 pad2BA[0x7E];
    s32 pending;
} Menu_00689A88;

extern Entry_00689A88 D_L39_001FC84D[];
extern Network_00689A88 *D_L39_0024D860;
extern void *D_001DC204_sda;
__asm__(".extern D_001DC204_sda, 4");
extern void *D_L39_00247A74_00689A88;
extern char D_L39_00247C70[];
extern void func_0011D534(void *, s32, s32);
extern void func_00120D28(void *, const void *, s32);
extern s32 func_00120884(const void *);
extern char *func_0037DF98(s32);
extern s32 func_L39_00684930(void *, char *, void *, s32, s32, s32, s32);
extern s32 func_L39_006847C8(void *, char *, char *, s32, f32, s32);
extern void func_L39_00686F20(void *, char *);
extern s32 func_L39_006CA580(void *, void *, void *);
extern s32 func_L39_006DB4D0(void *);
extern s32 func_L39_006CC290(void *, s32);
extern void func_L39_006D0768(void *, s32, s32);
extern void func_L39_00599390(s32, s32);
extern s32 func_L39_00689D88(void *, void *, char *);

s32 func_L39_00689A88(Menu_00689A88 *menu, s32 index)
{
    char name[0x11];
    s32 repeat = 1;
    Entry_00689A88 *entry = &D_L39_001FC84D[index];
    s32 result;
    u8 *player;

    menu->pending++;
    func_0011D534(name, 0, sizeof(name));
    if (D_L39_001FC84D[index].flags & 1) {
        func_00120D28(name, D_L39_001FC84D[index].name, 0x10);
    } else {
        while (!func_00120884(name)) {
            void *ui = D_001DC204_sda;
            func_L39_00684930(ui, func_0037DF98(0x1183), name, 3, 0x11, 0, 0);
            if (!func_00120884(name)) {
                ui = D_001DC204_sda;
                func_L39_006847C8(ui, 0, func_0037DF98(0x1B9E), 4, 0.6f, 0);
            }
        }
    }

    do {
        func_L39_00686F20(menu, func_0037DF98(0xF76));
        result = func_L39_006CA580(D_L39_0024D860->connection, entry, name);
        if (result != 0) {
            menu->connected = 1;
            func_L39_006DB4D0(D_L39_0024D860->p54);
            func_L39_006CC290(D_L39_0024D860->p38, 1);
            player = D_L39_0024D860->p38;
            if (*(s32 *)player >= 0 && player[0x34]) {
                func_L39_006D0768(player, -1, -1);
            }
            func_L39_00599390(index, 0);
            repeat = 0;
            func_L39_00686F20(menu, func_0037DF98(0xF77));
        } else {
            switch (D_L39_0024D860->connection->error) {
            case -0x3E6: {
                char *prompt;
                void *ui;

                func_L39_00686F20(menu, func_0037DF98(0x12D5));
                prompt = func_0037DF98(0xF61);
                ui = D_L39_00247A74_00689A88;
                func_L39_006847C8(ui, D_L39_00247C70, func_0037DF98(0x12D5), 4, 0.6f, 0);
                if (func_L39_006847C8(D_L39_00247A74_00689A88, D_L39_00247C70, prompt, 3, 0.6f, 0) == 2) {
                    repeat = 0;
                    func_L39_00686F20(menu, func_0037DF98(0xF78));
                } else if (func_L39_00689D88(menu, entry, name) == 0) {
                    repeat = 0;
                    func_L39_00686F20(menu, func_0037DF98(0xF78));
                }
                break;
            }
            case -0x3D2:
                repeat = 0;
                func_L39_00686F20(menu, func_0037DF98(0x12D0));
                break;
            default:
                func_L39_00686F20(menu, func_0037DF98(0xF78));
                repeat = 0;
                break;
            }
        }
    } while (repeat);
    menu->pending--;
    return result;
}
/* localdecomp:end func_L39_00689A88 */
