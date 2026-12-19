/* PAL mp_core near miss for src/mp_core/179128.c, flags `@ee296 @newas -O2 -G0` (the file's).
 * 8 differing words (tools/check.py): retail stores message->type before loading the
 * two source fields and then stores +6, +2, +4 in that order; this C stores type last.
 * An earlier draft reported a match only because it stored `index` before assigning it
 * (an uninitialized read), which is not usable. */
#include "common.h"

typedef struct {
    u8 pad00[0x0C];
    u16 field0c;
    u8 pad0e[2];
    char name[0x48];
    u16 field58;
} Source_179448;

typedef struct {
    u16 type;
    u16 field02;
    u16 field04;
    u16 field06;
    char name[0x3C];
} Message_179448;

extern char *func_00120D28(char *, const char *, u32);

void func_00179448(Source_179448 *source, Message_179448 *message) {
    u16 id = source->field58;
    u16 index = source->field0c;

    message->type = 0x44;
    message->field06 = id;
    message->field02 = index;
    message->field04 = id;
    func_00120D28(message->name, source->name, 0x3C);
    message->name[0x3B] = 0;
}
