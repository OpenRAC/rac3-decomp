#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

typedef struct {
    s32 client;
    void *data;
    u8 pad08[0x100 - 8];
    void *spawn;
    u8 pad104[0x1A0 - 0x104];
    s16 local;
    s16 active;
    s16 pendingRemoval;
    s16 attached;
    u8 pad1A8[8];
    char name[0x40];
    u8 queue[0xA40];
    u8 padC30[4];
    s32 sequence;
    u8 padC38[0xC70 - 0xC38];
} NetPlayer;

extern NetPlayer D_0022F3D0[8];

typedef struct {
    u8 pad0;
    u8 slot;
    u8 pad02[0x1C - 2];
    char name[16];
} PlayerName;

extern void (*D_00240650)(void *);
extern void (*D_00240654)(void *);
extern char *func_001206F4(char *, const char *);
extern s32 func_00197548(void);
extern s32 func_00197520(void);

/* localdecomp:start func_00199868 */
void func_00199868(void (*callback)(void *))
{
    D_00240650 = callback;
}
/* localdecomp:end func_00199868 */

/* localdecomp:start func_00199870 */
void func_00199870(void (*callback)(void *))
{
    D_00240654 = callback;
}
/* localdecomp:end func_00199870 */

/* localdecomp:start func_00199878 */
void func_00199878(void *player)
{
    NetPlayer *p = player;

    if (D_00240650) {
        D_00240650(p);
        p->attached = 1;
    } else {
        p->attached = 0;
    }
}
/* localdecomp:end func_00199878 */

/* localdecomp:start func_001998C0 */
void func_001998C0(void *message)
{
    PlayerName *name = message;
    NetPlayer *p = &D_0022F3D0[name->slot];

    if (p) {
        func_001206F4(p->name, name->name);
    }
}
/* localdecomp:end func_001998C0 */

/* localdecomp:start func_00199900 */
void func_00199900(void *player)
{
    NetPlayer *p = player;

    if (D_00240654) {
        D_00240654(p);
    }
    if (!func_00197548() || func_00197520() != p->client) {
        p->client = -1;
        p->local = 0;
        p->active = 0;
        p->attached = 0;
    }
}
/* localdecomp:end func_00199900 */
