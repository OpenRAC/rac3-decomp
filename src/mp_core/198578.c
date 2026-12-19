#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00198578(void);
/* --- end of declarations from other files --- */

typedef struct {
    s32 uid;
    void *connection;
    s32 client;
    s32 localCount;
    u8 pad10[0x120 - 0x10];
    s32 state;
    u8 pad124[0x168 - 0x124];
    u8 host;
    u8 changed;
} Network;

extern Network D_001A5CD0;
extern struct VoiceCodec *D_00241754;
extern void func_0019C0C0(void);
extern s32 func_0019BA28(void);
extern void func_0019CE60(struct VoiceCodec *);
extern void func_00198560(void);
extern s32 func_0014B218(void *);
extern s32 func_0014A988(void);

/* localdecomp:start func_00198578 */
s32 func_00198578(void)
{
    func_0019C0C0();
    func_0019BA28();
    func_0019CE60(D_00241754);
    D_00241754 = 0;
    func_00198560();
    if (D_001A5CD0.connection) {
        func_0014B218(D_001A5CD0.connection);
        D_001A5CD0.connection = 0;
        D_001A5CD0.uid = 1;
        D_001A5CD0.localCount = 1;
    }
    if (D_001A5CD0.state > 3) {
        D_001A5CD0.state = 3;
    }
    D_001A5CD0.host = 0;
    D_001A5CD0.changed = 0;
    return func_0014A988() != 0;
}
/* localdecomp:end func_00198578 */
