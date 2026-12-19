#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_001970F8(void *);
/* --- end of declarations from other files --- */

typedef struct {
    char name[8][16];
    char tag[8][8];
    s16 skin[8];
    s16 team[8];
    s16 client[8];
    s16 state[8];
    s16 reserved[8];
    f32 rating[8];
    f32 value[8];
    s32 account[8];
    s32 mapStart;
    s32 matchStart;
    s32 playerCount;
    s16 level;
    s16 mapOption;
    s32 mode;
    s32 rules;
    s8 options[22];
    u8 talking;
    u8 option16;
    s32 id;
} GameSettings;

extern GameSettings *D_00241640;

typedef struct {
    u8 pad0[0x12C];
    s32 clientCount;
    s32 playerCount;
    u8 pad134[4];
    s32 publicSlots;
    s32 privateSlots;
    u8 pad140[8];
    s32 clients[8];
    u8 host;
    u8 pad169[0x6AD - 0x169];
    u8 indices[8];
    u8 pad6B5[0x7D5 - 0x6B5];
    u8 saved[8];
    char names[8][16];
} ClientSession;

typedef struct {
    s32 kind;
    s32 field04;
    s32 client;
} ClientEvent;

extern ClientSession D_001A5CD0;
extern void (*D_00240538)(s32);
extern s32 D_00240540[] __attribute__((section(".sdata")));
extern s32 D_00241508;
extern s32 func_00197548(void);
extern s32 func_00197520(void);
extern char *func_001206F4(char *, const char *);
extern void func_00196468(void);

/* Ps2EeAs needs the compiler-declared object sizes before the first access. */
__asm__(".extern D_00241508, 4");

/* localdecomp:start func_001970F8 */
void func_001970F8(void *payload)
{
    ClientEvent *event = payload;
    s32 i;
    s32 remove;

    if (!event) {
        return;
    }
    if (event->kind == 0) {
        D_001A5CD0.clients[D_001A5CD0.clientCount] = event->client;
        D_001A5CD0.indices[event->client] = D_001A5CD0.clientCount;
        D_001A5CD0.clientCount++;
        if (D_001A5CD0.host && D_00240538) {
            D_00240540[D_00241508++] = event->client;
        }
    }
    if (event->kind == 1) {
        remove = 1;
        if (func_00197548() && event->client == func_00197520()) {
            remove = 0;
        }
        if (D_00241640 && remove) {
            for (i = 0; i < 8; i++) {
                if (D_00241640->client[i] != event->client) {
                    continue;
                }
                if (!D_001A5CD0.saved[i]) {
                    func_001206F4(D_001A5CD0.names[i], D_00241640->name[i]);
                    D_001A5CD0.saved[i] = 1;
                }
                D_00241640->playerCount--;
                D_001A5CD0.playerCount = D_00241640->playerCount;
                D_00241640->name[i][0] = 0;
                if (i == 0 && D_001A5CD0.host && D_00241640->state[0] < 7) {
                    D_00241640->state[0] = 7;
                } else if (i != 0) {
                    D_00241640->state[i] = 0;
                }
                D_00241640->client[i] = -1;
                D_00241640->team[i] = -1;
                D_00241640->skin[i] = -1;
                D_00241640->rating[i] = -1.0f;
                D_00241640->value[i] = -1.0f;
                D_00241640->account[i] = -1;
                D_00241640->tag[i][0] = 0;
                switch (D_00241640->reserved[i]) {
                case 1:
                case 7:
                    D_001A5CD0.publicSlots++;
                    break;
                case 2:
                case 8:
                    D_001A5CD0.privateSlots++;
                    break;
                }
                D_00241640->reserved[i] = 0;
            }
            func_00196468();
        }
        if (remove) {
            for (i = 0; i < D_001A5CD0.clientCount; i++) {
                if (D_001A5CD0.clients[i] == event->client) {
                    D_001A5CD0.clients[i] = D_001A5CD0.clients[D_001A5CD0.clientCount - 1];
                    D_001A5CD0.indices[D_001A5CD0.clients[i]] = i;
                    break;
                }
            }
            D_001A5CD0.clientCount--;
        }
    }
}
/* localdecomp:end func_001970F8 */
