#include "common.h"

/* localdecomp:start func_L39_00689D88 */
typedef struct {
    u8 pad0[0x338];
    s32 pending;
} Menu_00689D88;

typedef struct {
    u8 pad0[0x30];
    void *connection;
    u8 pad34[0x20];
    void *status;
} Network_00689D88;

extern Network_00689D88 *D_L39_0024D860;
extern Network_00689D88 *D_001E1FD0_sda;
__asm__(".extern D_001E1FD0_sda, 4");
extern char *func_0037DF98(s32);
extern void func_L39_00686F20(void *, char *);
extern s32 func_L39_006CA210(void *, void *, void *);
extern void func_L39_006DA8D8(void *);
extern void func_L39_006CA198(void *);

s32 func_L39_00689D88(Menu_00689D88 *menu, void *entry, char *name)
{
    s32 result;

    menu->pending++;
    func_L39_00686F20(menu, func_0037DF98(0xF70));
    result = func_L39_006CA210(D_L39_0024D860->connection, entry, name);
    if (result != 0) {
        func_L39_00686F20(menu, func_0037DF98(0xF71));
    } else {
        func_L39_006DA8D8(D_001E1FD0_sda->status);
        func_L39_006CA198(D_L39_0024D860->connection);
        func_L39_00686F20(menu, func_0037DF98(0xF72));
    }
    menu->pending--;
    return result;
}
/* localdecomp:end func_L39_00689D88 */
