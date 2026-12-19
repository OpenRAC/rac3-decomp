/* PAL mp_core near miss for src/mp_core/174BE0.c. The file's committed flags are the
 * SN line `-O2 -G8 -fopt-stack -mno-check-zero-division`: 146 differing words (tools/check.py). The code is ee-gcc
 * 2.96's: with `@ee296 @newas -O2 -G0` the same C gives 4, the order of four stores into
 * `config` (retail stores +0x08 first, then +0x00, +0x04, +0x10). The flags line was not
 * changed, since the function does not match either way. func_0017C130 is defined void in
 * 17C130.c, but it leaves func_00175FB8's result in $v0 and this caller passes that
 * value on, so it is declared s32 here. */
#include "structs/mp_dme.h"

typedef struct {
    s32 field00;
    s32 field04;
    u32 count;
    s32 field0C;
    s32 mode;
    s32 field14;
    s32 field18;
    s32 field1C;
    s32 field20;
    s32 field24;
    s32 field28;
    s32 field2C;
    s32 field30;
    s32 field34;
    s32 field38;
    s32 field3C;
    s32 field40;
    void *onQuery;
    void *queryContext;
    void *onData;
    void *dataContext;
} StreamParams;

typedef struct {
    s32 id;
    s32 capacity;
    s32 active;
    s32 status;
    StreamParams params;
    void *handle;
    s32 ready;
    s32 enabled;
    s32 keys[64];
} StreamGroup;

typedef struct {
    s32 port;
    s32 field04;
    s32 field08;
    s32 field0C;
    s32 field10;
    s32 field14;
    s32 field18;
    s32 field1C;
    s32 field20;
    u8 pad24[4];
    s32 field28;
    s32 field2C;
    void *onOpen;
    void *onClose;
    void *onQuery;
    void *onData;
} StreamConfig;

typedef struct {
    s32 type;
    u8 address[16];
    s32 port;
} StreamServer;

extern DmeRuntime *D_001A1B38;
extern char D_001BC228[];
extern StreamGroup *func_00174F58(s32 id, s32 count);
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
/* 0017C130.c defines it void, but it leaves func_00175FB8's result in $v0 and this caller uses it. */
extern s32 func_0017C130(void **out, void *params);
extern s32 func_00175AC0(s32, s32);
extern s32 func_00175438(s32 mode, s32 *value);
extern s32 func_00120048(char *dst, const char *format, ...);
extern s32 func_0017C198(void *handle, s32 mode, s32 *key, char *name);
extern s32 func_0017C288(void *handle, s32 key);
extern s32 func_0014FF00(void **out);
extern s32 func_0017C180(void *handle, u8 *address, s32 port, void *callback);
extern s32 func_00175670(s32 id, s32 *out, s32 x, s32 y);
extern s32 func_00175708(s32 id, s32 key, s32 x, s32 y, s32 z);
extern s32 func_001757C0(void *id, void *first, void *second, void *third);
extern s32 func_00175868(void *id, void *data, s32 size);
extern s32 func_00175A18(void *handle);

s32 func_00174BE0(s32 id, s32 count, StreamParams *params) {
    char name[64];
    StreamConfig config;
    s32 mode;
    StreamServer *server = 0;
    s32 key = 0;
    StreamGroup *group;
    s32 result;
    u32 i;

    if (params->count > 64) {
        return 23;
    }
    group = func_00174F58(id, count);
    if (group == 0) {
        return 41;
    }
    func_0011D380(&group->params, params, sizeof(StreamParams));
    func_0011D534(&config, 0, sizeof(config));
    config.field28 = group->params.field0C;
    config.port = D_001A1B38->port;
    config.field04 = params->field14;
    config.field10 = params->field20;
    config.field08 = params->field18;
    config.field14 = params->field24;
    config.field0C = params->field1C;
    config.field18 = params->field28;
    config.field1C = params->field3C;
    config.field20 = params->field40;
    config.field2C = D_001A1B38->field60;
    if (params->field34 != 0 || params->field2C != 0) {
        config.onOpen = func_00175670;
        config.onClose = func_00175708;
    }
    if (params->onQuery != 0) {
        config.onQuery = func_001757C0;
    }
    if (params->onData != 0) {
        config.onData = func_00175868;
    }
    result = func_00175AC0(func_0017C130(&group->handle, &config), 42);
    if (result != 0) {
        return result;
    }
    result = func_00175438(group->params.mode, &mode);
    if (result != 0) {
        return result;
    }
    i = 0;
    if (group->params.count != 0) {
        do {
            func_00120048(name, D_001BC228, i);
            result = func_00175AC0(func_0017C198(group->handle, mode, &key, name), 42);
            if (result != 0) {
                return result;
            }
            group->keys[i] = key;
            i++;
        } while (i < group->params.count);
    }
    if (i != 0) {
        result = func_00175AC0(func_0017C288(group->handle, key), 42);
        if (result != 0) {
            return result;
        }
    }
    group->active = 1;
    result = func_0014FF00((void **)&server);
    if (result != 0) {
        return result;
    }
    if (server == 0) {
        return 10;
    }
    if (server->type == 3) {
        group->ready = 0;
        result = func_00175AC0(func_0017C180(group->handle, server->address, server->port, func_00175A18), 42);
        if (result != 0) {
            return result;
        }
    } else {
        group->enabled = 1;
    }
    group->status = 1;
    return 0;
}
