/* Near miss of func_00162B28 (src/mp_core/1629D0.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 23 diff (tools/check.py --target mp_core), with `#include "structs/mp_dme_transport.h"`
   added to 1629D0.c for PeerParams.
   What differs: only the block that copies params into the new service. Retail loads the six
   callbacks (params 0x24..0x38) into $t5/$t4/$t2/$t3/$t0/$t1 before storing *handle; this C
   loads them in another order and registers and stores *handle earlier. Everything else
   matches (both clear loops, the 0x2C-byte config, the endpoint and key setup). Storing
   *handle first (24), before the clear loop (110) or before the memset (56), s32 count and
   packetSize (24), or the callbacks through a second pointer (110) do not get closer. The
   service and the config func_00165B08 reads are local types. */
#include "structs/mp_dme_item.h"
#include "structs/mp_dme_transport.h"

/* The service func_00162B28 allocates (DmeService in mp_dme_item.h, with the fields this
   function fills). */
typedef struct {
    DmeSlot slots[32];
    void *context;
    DmePeerRef *entries;
    u32 count;
    u32 packetSize;
    void *second;
    u8 pad194[0x14];
    s32 field1c;
    u8 pad1ac[4];
    void (*onClose)(s32);
    void (*onStatus)(s32);
    void (*onClient)(s32, s32);
    void (*onMessage)(s32, void *, s32);
    void (*onAddress)(u32, s32, void *, s32);
    void (*callback)(void *, s32, s32);
    void (*onUpdate)(s32, s32);
} Service_162B28;

/* The settings func_00165B08 reads. */
typedef struct {
    s32 port;
    s32 zero;
    s32 capacity;
    s32 packetSize;
    s32 first;
    s32 second;
    s32 timeout;
    s32 field18;
    s32 field1c;
    void (*handler)();
    Service_162B28 *service;
} Config_162B28;

typedef struct {
    u8 pad00[0x14];
    s32 (*setKeys)(s32, s32, s32);
} KeyApi_162B28;

extern KeyApi_162B28 *D_001A1DE0;
extern s32 func_00152150(void *, unsigned long);
extern s32 func_001520D8(void *, unsigned long);
extern void *func_0011D534(void *, s32, u32);
extern void func_00151D30(s32, const void *);
extern void func_00163E18();
extern s32 func_00165B08();

/* Allocates and sets up the peer service from params and returns it in *handle. */
s32 func_00162B28(PeerParams *params, void **handle) {
    Config_162B28 config;
    Service_162B28 *service = 0;
    u32 i;

    if ((u32)params->channels > 0x100) {
        return 2;
    }
    func_00152150(&service, sizeof(Service_162B28));
    if (!service) {
        return 3;
    }
    for (i = 0; i < 32; i++) {
        service->slots[i].handle = 0;
    }
    service->count = params->channels;
    service->packetSize = params->packetSize;
    service->field1c = params->field1c;
    *handle = service;
    service->onClose = params->onClose;
    service->onStatus = params->onStatus;
    service->onClient = params->onClient;
    service->onMessage = params->onMessage;
    service->onAddress = params->onAddress;
    service->onUpdate = params->onUpdate;
    func_0011D534(&config, 0, sizeof(config));
    config.port = params->port;
    config.zero = 0;
    config.capacity = 0x100;
    config.packetSize = params->packetSize;
    config.first = params->first;
    config.second = params->second;
    config.timeout = params->timeout;
    config.field18 = params->field18;
    config.field1c = params->field1c;
    config.handler = func_00163E18;
    config.service = service;
    func_00152150(&service->entries, 0x100 * sizeof(DmePeerRef));
    if (!service->entries) {
        return 3;
    }
    for (i = 0; i < 0x100; i++) {
        service->entries[i].first = 0;
        service->entries[i].second = 0;
    }
    func_001520D8(&service->second, service->packetSize);
    if (!service->second) {
        return 3;
    }
    func_00165B08(&service->context, &config);
    if (!service->context) {
        return 4;
    }
    if (D_001A1DE0) {
        func_00151D30(-1, params->key);
        D_001A1DE0->setKeys(-1, 0, 0);
    }
    return 0;
}
