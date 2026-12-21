#include "common.h"
#include "structs/mp_dme_item.h"
#include "structs/mp_dme_transport.h"
#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void dme_init_peer_api(void);
extern void dme_register_peer_transport(void);

/* localdecomp:start dme_register_peer_services */
/* dme_register_peer_services: Publish both the high-level peer interface and its endpoint
 * transport at network startup. */
void dme_register_peer_services(void) {
    dme_init_peer_api();
    dme_register_peer_transport();
}
/* localdecomp:end dme_register_peer_services */

/* localdecomp:start dme_init_peer_api */
/* The peer interface (PeerApi in mp_dme_transport.h), every slot as it is filled here. */
typedef struct {
    s32 (*initialize)();
    void (*shutdown)();
    s32 (*resolve)();
    s32 (*getRoute)();
    s32 (*getEndpoint)();
    s32 (*getAddress)();
    s32 (*getClient)();
    s32 (*getQueueUsage)();
    s32 (*getPeerUsage)();
    s32 (*configure)();
    s32 (*becomeHost)();
    s32 (*addPeer)();
    s32 (*connect)();
    void (*disconnect)();
    s32 (*poll)();
    s32 (*update)();
    s32 (*send)();
    s32 (*setPlayerId)();
    s32 (*sendAddress)();
    s32 (*getCapacity)();
    s32 (*setCapacity)();
} PeerDispatch;
extern PeerDispatch dme_peer_operations;
extern PeerDispatch *dme_peer_api;
extern s32 dme_create_peer_service();
extern void dme_destroy_peer_service();
extern s32 dme_peer_resolve();
extern s32 dme_peer_get_route();
extern s32 dme_peer_get_endpoint();
extern s32 dme_peer_get_address();
extern s32 dme_peer_get_host();
extern s32 dme_peer_queue_usage();
extern s32 dme_peer_queue_sizes();
extern s32 dme_peer_configure_discovery();
extern s32 dme_peer_become_host();
extern s32 dme_peer_add();
extern s32 dme_peer_connect();
extern void dme_peer_disconnect_all();
extern s32 dme_peer_poll();
extern s32 dme_peer_update();
extern s32 dme_peer_send(DmeService *svc, s32 target, u8 flags, const void *data, u32 size);
extern s32 dme_peer_set_player_id();
extern s32 dme_peer_send_address();
extern s32 dme_peer_get_capacity();
extern s32 dme_peer_set_capacity();

/* dme_init_peer_api: Fill the peer service table for session setup, route selection and
 * messaging. Publish it in D_001A1B74. */
void dme_init_peer_api(void) {
    dme_peer_operations.initialize = dme_create_peer_service;
    dme_peer_operations.shutdown = dme_destroy_peer_service;
    dme_peer_operations.resolve = dme_peer_resolve;
    dme_peer_operations.getRoute = dme_peer_get_route;
    dme_peer_operations.getEndpoint = dme_peer_get_endpoint;
    dme_peer_operations.getAddress = dme_peer_get_address;
    dme_peer_operations.getClient = dme_peer_get_host;
    dme_peer_operations.getQueueUsage = dme_peer_queue_usage;
    dme_peer_operations.getPeerUsage = dme_peer_queue_sizes;
    dme_peer_operations.configure = dme_peer_configure_discovery;
    dme_peer_operations.becomeHost = dme_peer_become_host;
    dme_peer_operations.addPeer = dme_peer_add;
    dme_peer_operations.connect = dme_peer_connect;
    dme_peer_operations.disconnect = dme_peer_disconnect_all;
    dme_peer_operations.poll = dme_peer_poll;
    dme_peer_operations.update = dme_peer_update;
    dme_peer_operations.send = dme_peer_send;
    dme_peer_operations.setPlayerId = dme_peer_set_player_id;
    dme_peer_operations.sendAddress = dme_peer_send_address;
    dme_peer_operations.getCapacity = dme_peer_get_capacity;
    dme_peer_operations.setCapacity = dme_peer_set_capacity;
    dme_peer_api = &dme_peer_operations;
}
/* localdecomp:end dme_init_peer_api */
/* localdecomp:start dme_create_peer_service */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 3 diffs: with the callbacks read into locals pinned to retail's registers, the
 * load of params->onUpdate (0x38) is scheduled before those of 0x30 and 0x34 where retail loads
 * them in order (reorderings and a barrier give 3-21; without the pins 12, with the plain draft
 * 23). Retail's instructions, with symbol names. */
#if 0 /* C version (3 diffs) */
/* The service func_00162B28 allocates (DmeService in mp_dme_item.h, with the fields this
   function fills). */
typedef struct {
    DmeSlot slots[32];
    void *context;
    DmePeerRef *entries;
    u32 count;
    u32 packetSize;
    void *packetBuffer;
    u8 pad194[0x14];
    s32 useQueue;
    u8 pad1ac[4];
    void (*onClose)(s32);
    void (*onStatus)(s32);
    void (*onClient)(s32, s32);
    void (*onMessage)(s32, void *, s32);
    void (*onAddress)(u32, s32, void *, s32);
    void (*callback)(void *, s32, s32);
    void (*onUpdate)(s32, s32);
} PeerServiceSetup;

/* The settings func_00165B08 reads. */
typedef struct {
    s32 port;
    s32 channel;
    s32 capacity;
    s32 packetSize;
    s32 queueSize;
    s32 collectionSize;
    s32 interval;
    s32 discoveryConfig;
    s32 useQueue;
    void (*handler)();
    PeerServiceSetup *service;
} PeerEndpointConfig;

typedef struct {
    u8 pad00[0x14];
    s32 (*setKeys)(s32, s32, s32);
} PeerKeySetup;

extern PeerKeySetup *dme_client_api;
extern s32 dme_heap_calloc(void *, unsigned long);
extern s32 dme_heap_alloc(void *, unsigned long);
extern void *func_0011D534(void *, s32, u32);
extern void dme_store_key(s32, const void *);
extern void dme_peer_dispatch_event();
extern s32 dme_endpoint_create();

/* dme_create_peer_service: Allocate a peer service using the callbacks and settings in params.
 * Start the endpoint and write the service to handle. Return zero or a setup error. */
s32 dme_create_peer_service(PeerParams *params, void **handle) {
    PeerEndpointConfig config;
    PeerServiceSetup *service = 0;
    u32 index;

    if ((u32)params->channels > 0x100) {
        return 2;
    }
    dme_heap_calloc(&service, sizeof(PeerServiceSetup));
    if (!service) {
        return 3;
    }
    for (index = 0; index < 32; index++) {
        service->slots[index].handle = 0;
    }
    {
        register PeerServiceSetup *setup __asm__("$7"); /* FAKEMATCH: register pin */
        register void (*onClose)(s32) __asm__("$13"); /* FAKEMATCH: register pin */
        register void (*onStatus)(s32) __asm__("$12"); /* FAKEMATCH: register pin */
        register void (*onClient)(s32, s32) __asm__("$10"); /* FAKEMATCH: register pin */
        register void (*onMessage)(s32, void *, s32) __asm__("$11"); /* FAKEMATCH: register pin */
        register void (*onAddress)(u32, s32, void *, s32) __asm__("$8"); /* FAKEMATCH: register pin */
        register void (*onUpdate)(s32, s32) __asm__("$9"); /* FAKEMATCH: register pin */

        setup = service;
        onClose = params->onClose;
        setup->count = params->channels;
        onStatus = params->onStatus;
        service->packetSize = params->packetSize;
        onClient = params->onClient;
        onMessage = params->onMessage;
        service->useQueue = params->field1c;
        onAddress = params->onAddress;
        onUpdate = params->onUpdate;
        *handle = setup;
        service->onClose = onClose;
        service->onStatus = onStatus;
        service->onClient = onClient;
        service->onMessage = onMessage;
        service->onAddress = onAddress;
        service->onUpdate = onUpdate;
    }
    func_0011D534(&config, 0, sizeof(config));
    config.port = params->port;
    config.channel = 0;
    /* Reserve all 256 peer slots even if the initial channel limit is lower. */
    config.capacity = 0x100;
    config.packetSize = params->packetSize;
    config.queueSize = params->first;
    config.collectionSize = params->second;
    config.interval = params->timeout;
    config.discoveryConfig = params->field18;
    config.useQueue = params->field1c;
    config.handler = dme_peer_dispatch_event;
    config.service = service;
    dme_heap_calloc(&service->entries, 0x100 * sizeof(DmePeerRef));
    if (!service->entries) {
        return 3;
    }
    for (index = 0; index < 0x100; index++) {
        service->entries[index].first = 0;
        service->entries[index].second = 0;
    }
    dme_heap_alloc(&service->packetBuffer, service->packetSize);
    if (!service->packetBuffer) {
        return 3;
    }
    dme_endpoint_create(&service->context, &config);
    if (!service->context) {
        return 4;
    }
    if (dme_client_api) {
        dme_store_key(-1, params->key);
        dme_client_api->setKeys(-1, 0, 0);
    }
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl dme_create_peer_service\n"
    ".ent dme_create_peer_service\n"
    "dme_create_peer_service:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x60\n"
    "	addiu $2, $0, 0x2\n"
    "	sd $16, 0x40($sp)\n"
    "	daddu $16, $4, $0\n"
    "	sd $17, 0x48($sp)\n"
    "	sd $31, 0x50($sp)\n"
    "	sw $0, 0x30($sp)\n"
    "	lw $3, 0x4($16)\n"
    "	sltiu $3, $3, 0x101\n"
    "	beqz $3, .L00162D5C\n"
    "	daddu $17, $5, $0\n"
    "	addiu $4, $sp, 0x30\n"
    "	jal dme_heap_calloc\n"
    "	addiu $5, $0, 0x1CC\n"
    "	lw $4, 0x30($sp)\n"
    "	beqz $4, .L00162D5C\n"
    "	addiu $2, $0, 0x3\n"
    "	b .L00162B80\n"
    "	daddu $6, $0, $0\n"
    "	nop\n"
    ".L00162B78:\n"
    "	lw $4, 0x30($sp)\n"
    "	nop\n"
    ".L00162B80:\n"
    "	sll $2, $6, 1\n"
    "	addu $2, $2, $6\n"
    "	addiu $6, $6, 0x1\n"
    "	sll $2, $2, 2\n"
    "	sltiu $3, $6, 0x20\n"
    "	addu $2, $4, $2\n"
    "	.word 0x1460FFF7\n" /* bnez $3, .L00162B78 -- raw so ee-as can't pad the short loop */
    "	sw $0, 0x0($2)\n"
    "	lw $7, 0x30($sp)\n"
    "	daddu $4, $sp, $0\n"
    "	lw $2, 0x4($16)\n"
    "	daddu $5, $0, $0\n"
    "	lw $13, 0x24($16)\n"
    "	addiu $6, $0, 0x2C\n"
    "	sw $2, 0x188($7)\n"
    "	lw $12, 0x28($16)\n"
    "	lw $3, 0x30($sp)\n"
    "	lw $2, 0x8($16)\n"
    "	lw $10, 0x2C($16)\n"
    "	sw $2, 0x18C($3)\n"
    "	lw $11, 0x30($16)\n"
    "	lw $3, 0x30($sp)\n"
    "	lw $2, 0x1C($16)\n"
    "	lw $8, 0x34($16)\n"
    "	sw $2, 0x1A8($3)\n"
    "	lw $9, 0x38($16)\n"
    "	lw $3, 0x30($sp)\n"
    "	sw $7, 0x0($17)\n"
    "	sw $13, 0x1B0($3)\n"
    "	lw $2, 0x30($sp)\n"
    "	sw $12, 0x1B4($2)\n"
    "	lw $3, 0x30($sp)\n"
    "	sw $10, 0x1B8($3)\n"
    "	lw $2, 0x30($sp)\n"
    "	sw $11, 0x1BC($2)\n"
    "	lw $3, 0x30($sp)\n"
    "	sw $8, 0x1C0($3)\n"
    "	lw $2, 0x30($sp)\n"
    "	jal func_0011D534\n"
    "	sw $9, 0x1C8($2)\n"
    "	lw $12, 0x0($16)\n"
    "	lw $13, 0x30($sp)\n"
    "	lui $2, %hi(dme_peer_dispatch_event)\n"
    "	lw $11, 0x8($16)\n"
    "	addiu $3, $0, 0x100\n"
    "	lw $10, 0xC($16)\n"
    "	addiu $2, $2, %lo(dme_peer_dispatch_event)\n"
    "	lw $9, 0x10($16)\n"
    "	addiu $4, $13, 0x184\n"
    "	lw $8, 0x14($16)\n"
    "	addiu $5, $0, 0x3400\n"
    "	lw $6, 0x18($16)\n"
    "	lw $7, 0x1C($16)\n"
    "	sw $2, 0x24($sp)\n"
    "	sw $3, 0x8($sp)\n"
    "	sw $12, 0x0($sp)\n"
    "	sw $11, 0xC($sp)\n"
    "	sw $10, 0x10($sp)\n"
    "	sw $9, 0x14($sp)\n"
    "	sw $8, 0x18($sp)\n"
    "	sw $6, 0x1C($sp)\n"
    "	sw $7, 0x20($sp)\n"
    "	sw $0, 0x4($sp)\n"
    "	jal dme_heap_calloc\n"
    "	sw $13, 0x28($sp)\n"
    "	lw $4, 0x30($sp)\n"
    "	lw $3, 0x184($4)\n"
    "	beqz $3, .L00162D5C\n"
    "	addiu $2, $0, 0x3\n"
    "	b .L00162CA8\n"
    "	daddu $6, $0, $0\n"
    "	nop\n"
    ".L00162CA0:\n"
    "	lw $4, 0x30($sp)\n"
    "	nop\n"
    ".L00162CA8:\n"
    "	sll $2, $6, 1\n"
    "	lw $4, 0x184($4)\n"
    "	addu $2, $2, $6\n"
    "	sll $2, $2, 2\n"
    "	addu $2, $2, $6\n"
    "	addiu $6, $6, 0x1\n"
    "	sll $2, $2, 2\n"
    "	sltiu $5, $6, 0x100\n"
    "	addu $4, $2, $4\n"
    "	sw $0, 0x4($4)\n"
    "	lw $3, 0x30($sp)\n"
    "	lw $4, 0x184($3)\n"
    "	addu $2, $2, $4\n"
    "	.word 0x14A0FFF0\n" /* bnez $5, .L00162CA0 -- raw so ee-as can't pad the short loop */
    "	sw $0, 0x8($2)\n"
    "	lw $4, 0x30($sp)\n"
    "	lwu $5, 0x18C($4)\n"
    "	jal dme_heap_alloc\n"
    "	addiu $4, $4, 0x190\n"
    "	lw $4, 0x30($sp)\n"
    "	lw $3, 0x190($4)\n"
    "	beqz $3, .L00162D5C\n"
    "	addiu $2, $0, 0x3\n"
    "	addiu $4, $4, 0x180\n"
    "	jal dme_endpoint_create\n"
    "	daddu $5, $sp, $0\n"
    "	lw $3, 0x30($sp)\n"
    "	lw $4, 0x180($3)\n"
    "	beqz $4, .L00162D5C\n"
    "	addiu $2, $0, 0x4\n"
    "	lui $2, %hi(dme_client_api_short)\n"
    "	addiu $17, $2, %lo(dme_client_api_short)\n"
    "	lw $3, 0x0($17)\n"
    "	beql $3, $0, .L00162D5C\n"
    "	daddu $2, $0, $0\n"
    "	lw $5, 0x20($16)\n"
    "	jal dme_store_key\n"
    "	addiu $4, $0, -0x1\n"
    "	lw $3, 0x0($17)\n"
    "	addiu $4, $0, -0x1\n"
    "	daddu $5, $0, $0\n"
    "	lw $2, 0x14($3)\n"
    "	jalr $2\n"
    "	daddu $6, $0, $0\n"
    "	daddu $2, $0, $0\n"
    ".L00162D5C:\n"
    "	ld $16, 0x40($sp)\n"
    "	ld $17, 0x48($sp)\n"
    "	ld $31, 0x50($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x60\n"
    ".set at\n"
    ".set reorder\n"
    ".end dme_create_peer_service\n"
);
#endif
/* localdecomp:end dme_create_peer_service */

extern ClientApi *dme_client_api_00162D70;
extern void dme_endpoint_destroy(void *);
extern s32 dme_heap_free(void *);

/* localdecomp:start dme_destroy_peer_service */
/* dme_destroy_peer_service: Stop the service's key records and transport and free its packet
 * buffer, peer entries and handle. */
void dme_destroy_peer_service(DmeService *service) {
    if (service == 0) {
        return;
    }

    if (dme_client_api_00162D70 != 0) {
        dme_client_api_00162D70->stopFirst(-1);
        dme_client_api_00162D70->stopSecond(-1);
    }

    dme_endpoint_destroy(service->context);
    dme_heap_free(&service->second);
    dme_heap_free(&service->entries);
    dme_heap_free(&service);
}
/* localdecomp:end dme_destroy_peer_service */

extern s32 dme_endpoint_discover(DmeEndpointState *, DmeEndpointOptions *);

/* localdecomp:start dme_peer_resolve */
/* dme_peer_resolve: Start endpoint discovery with the service's transport and given options.
 * Save the completion callback and return zero or an error. */
s32 dme_peer_resolve(DmeService *service, DmeEndpointOptions *options, void (*callback)(void *, s32, s32)) {
    if (!service) {
        return 2;
    }
    if (!callback) {
        return 2;
    }
    if (dme_endpoint_discover(service->context, options)) {
        return 5;
    }
    service->callback = callback;
    return 0;
}
/* localdecomp:end dme_peer_resolve */

typedef struct {
    u32 type;
    s32 primary;
    s32 secondary;
    u8 pad0C[0x28];
} PeerRoutes;
typedef struct {
    u8 pad00[0x184];
    PeerRoutes *entries;
    u32 count;
} PeerRouteTable;

/* localdecomp:start dme_peer_get_route */
/* dme_peer_get_route: Write route 0 for a primary handle, 1 for a secondary handle alone or -1
 * for neither at the peer index. Return the lookup status. */
s32 dme_peer_get_route(PeerRouteTable *service, u32 index, s32 *route) {
    *route = -1;
    if (service == 0) {
        return 2;
    }
    if (index >= service->count) {
        return 8;
    }

    if (service->entries[index].primary != 0) {
        *route = 0;
    } else if (service->entries[index].secondary != 0) {
        *route = 1;
    }
    return 0;
}
/* localdecomp:end dme_peer_get_route */

extern s32 dme_endpoint_remote_address(DmeEndpointState *, DmeRemote *, u32 *, u32 *);
extern s32 dme_endpoint_local_address(void *, u32 *, s32 *);
extern s32 dme_endpoint_public_address(DmeEndpointState *, u32 *, s32 *);
extern s32 dme_endpoint_queue_usage(void *, DmeRemote *, s32, u32 *, u32 *, u32 *);

/* localdecomp:start dme_peer_get_endpoint */
/* dme_peer_get_endpoint: Read a peer's address and port by index and route. Fall back to the
 * saved endpoint when the route has closed. Return zero or an error. */
s32 dme_peer_get_endpoint(DmeService *service, u32 index, s32 route, u32 *address, u32 *port)
{
    if (service == 0) {
        return 2;
    }
    if (index >= service->count) {
        return 8;
    }
    if (route == 0) {
        if (service->entries[index].first != 0) {
            if (dme_endpoint_remote_address(service->context, service->entries[index].first, address, port) != 0) {
                return 7;
            }
        } else {
            *address = service->entries[index].valueA;
            *port = service->entries[index].valueB;
        }
    } else if (route == 1) {
        if (service->entries[index].second != 0) {
            if (dme_endpoint_remote_address(service->context, service->entries[index].second, address, port) != 0) {
                return 7;
            }
        } else {
            *address = service->entries[index].valueA;
            *port = service->entries[index].valueB;
        }
    } else {
        return 2;
    }
    return 0;
}
/* localdecomp:end dme_peer_get_endpoint */
/* localdecomp:start dme_peer_get_address */
/* dme_peer_get_address: Write the service's local address and port for route 0 or its
 * discovered endpoint for route 1. Return zero or a route or lookup error. */
s32 dme_peer_get_address(DmeService *service, s32 route, u32 *address, s32 *port)
{
    if (service == 0) {
        return 2;
    }
    if (route == 0) {
        if (dme_endpoint_local_address(service->context, address, port) != 0) {
            return 7;
        }
    } else if (route == 1) {
        if (dme_endpoint_public_address(service->context, address, port) != 0) {
            return 7;
        }
    } else {
        return 2;
    }
    return 0;
}
/* localdecomp:end dme_peer_get_address */
/* localdecomp:start dme_peer_get_host */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 9 diffs: retail returns 2 for svc == 0 through an inline `jr $ra` and 0 with
 * `move $v0, $zero`, where this C keeps result = 2 in $t1 (early returns, a pinned result and the
 * permuter's forms give 9-29). Retail's instructions, with symbol names. */
#if 0 /* C version (9 diffs) */
/* dme_peer_get_host: Find the first peer in host state 4 or 7 and write its index, or -2 if
 * absent. Return zero or 2 for invalid arguments. */
s32 dme_peer_get_host(DmeService *service, u32 *hostIndex)
{
    u32 index;
    s32 type;
    s32 result = 2;

    if (hostIndex != 0) {
        *hostIndex = -2;
        if (service == 0) {
            return 2;
        }
        result = 0;
        for (index = 0; index < service->count; index++) {
            type = service->entries[index].type;
            if (type == 4 || type == 7) {
                *hostIndex = index;
                break;
            }
        }
    }
    return result;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl dme_peer_get_host\n"
    ".ent dme_peer_get_host\n"
    "dme_peer_get_host:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	daddu $7, $4, $0\n"
    "	beqz $5, .L00163044\n"
    "	addiu $2, $0, 0x2\n"
    "	addiu $2, $0, -0x2\n"
    "	bnez $7, .L00162FF0\n"
    "	sw $2, 0x0($5)\n"
    "	jr $31\n"
    "	addiu $2, $0, 0x2\n"
    ".L00162FF0:\n"
    "	daddu $6, $0, $0\n"
    "	lw $8, 0x188($7)\n"
    ".L00162FF8:\n"
    "	sltu $2, $6, $8\n"
    "	beqz $2, .L00163044\n"
    "	daddu $2, $0, $0\n"
    "	sll $2, $6, 1\n"
    "	lw $3, 0x184($7)\n"
    "	addu $2, $2, $6\n"
    "	addiu $4, $0, 0x4\n"
    "	sll $2, $2, 2\n"
    "	addu $2, $2, $6\n"
    "	sll $2, $2, 2\n"
    "	addu $2, $2, $3\n"
    "	lw $3, 0x0($2)\n"
    "	beql $3, $4, .L00163040\n"
    "	sw $6, 0x0($5)\n"
    "	addiu $2, $0, 0x7\n"
    "	.word 0x5462FFF0\n" /* bnel $3, $2, .L00162FF8 -- raw so ee-as can't pad the short loop */
    "	addiu $6, $6, 0x1\n"
    "	sw $6, 0x0($5)\n"
    ".L00163040:\n"
    "	daddu $2, $0, $0\n"
    ".L00163044:\n"
    "	jr $31\n"
    "	nop\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end dme_peer_get_host\n"
);
#endif
/* localdecomp:end dme_peer_get_host */
/* localdecomp:start dme_peer_queue_usage */
/* dme_peer_queue_usage: Collect send and receive queue usage and percentages across both routes
 * of each peer. Return 2 for invalid arguments or zero otherwise. */
s32 dme_peer_queue_usage(DmeService *service, u32 *sendUsedOut, u32 *receiveUsedOut, u32 *sendPercent, u32 *receivePercent)
{
    u32 capacity = 0;
    u32 used = 0;
    u32 percent = 0;
    u32 sendCapacity = 0;
    u32 sendUsed = 0;
    u32 receiveCapacity = 0;
    u32 receiveUsed = 0;
    u32 index;
    DmePeerRef *ref;

    if (!service) {
        return 2;
    }
    if (!sendUsedOut) {
        return 2;
    }
    if (!receiveUsedOut) {
        return 2;
    }
    if (!sendPercent) {
        return 2;
    }
    if (!receivePercent) {
        return 2;
    }

    *receiveUsedOut = 0;
    *sendUsedOut = 0;
    *receivePercent = 0;
    *sendPercent = 0;

    ref = service->entries;
    for (index = 0; index < service->count; index++, ref++) {
        if (ref->first != 0) {
            if (dme_endpoint_queue_usage(service->context, ref->first, 0, &capacity, &used, &percent) != 0) {
                return 0;
            }
            sendCapacity += capacity;
            sendUsed += used;
            if (dme_endpoint_queue_usage(service->context, ref->first, 1, &capacity, &used, &percent) != 0) {
                return 0;
            }
            receiveCapacity += capacity;
            /* Both receive values go into the capacity sum. The receive usage stays zero. */
            receiveCapacity += used;
        }
        if (ref->second != 0) {
            if (dme_endpoint_queue_usage(service->context, ref->second, 0, &capacity, &used, &percent) != 0) {
                return 0;
            }
            sendCapacity += capacity;
            sendUsed += used;
            if (dme_endpoint_queue_usage(service->context, ref->second, 1, &capacity, &used, &percent) != 0) {
                return 0;
            }
            receiveCapacity += capacity;
            receiveCapacity += used;
        }
    }

    *sendUsedOut = sendUsed;
    *receiveUsedOut = receiveUsed;
    if (sendCapacity != 0) {
        *sendPercent = sendUsed / sendCapacity * 100;
    } else {
        *sendPercent = 0;
    }
    if (receiveCapacity != 0) {
        *receivePercent = receiveUsed / receiveCapacity * 100;
    } else {
        *receivePercent = 0;
    }
    return 0;
}
/* localdecomp:end dme_peer_queue_usage */

extern s32 dme_endpoint_queue_usage(void *, DmeRemote *, s32, u32 *, u32 *, u32 *);

/* localdecomp:start dme_peer_queue_sizes */
/* dme_peer_queue_sizes: Sum the used and total bytes of both queues across the indexed peer's
 * routes. Return 2 for invalid arguments or zero otherwise. */
s32 dme_peer_queue_sizes(DmeService *service, u32 index, u32 *sendUsed, u32 *sendCapacity, u32 *receiveUsed, u32 *receiveCapacity) {
    u32 capacity = 0;
    u32 used = 0;
    u32 percent = 0;

    if (!service) {
        return 2;
    }
    if (index >= service->count) {
        return 2;
    }
    if (!sendUsed) {
        return 2;
    }
    if (!receiveUsed) {
        return 2;
    }
    if (!sendCapacity) {
        return 2;
    }
    if (!receiveCapacity) {
        return 2;
    }

    *sendCapacity = 0;
    *sendUsed = 0;
    *receiveCapacity = 0;
    *receiveUsed = 0;

    if (service->entries[index].first != 0) {
        if (dme_endpoint_queue_usage(service->context, service->entries[index].first, 0, &capacity, &used, &percent) != 0) {
            return 0;
        }
        *sendCapacity += capacity;
        *sendUsed += used;
        if (dme_endpoint_queue_usage(service->context, service->entries[index].first, 1, &capacity, &used, &percent) != 0) {
            return 0;
        }
        *receiveCapacity += capacity;
        *receiveUsed += used;
    }

    if (service->entries[index].second != 0) {
        if (dme_endpoint_queue_usage(service->context, service->entries[index].second, 0, &capacity, &used, &percent) != 0) {
            return 0;
        }
        *sendCapacity += capacity;
        *sendUsed += used;
        if (dme_endpoint_queue_usage(service->context, service->entries[index].second, 1, &capacity, &used, &percent) != 0) {
            return 0;
        }
        *receiveCapacity += capacity;
        *receiveUsed += used;
    }
    return 0;
}
/* localdecomp:end dme_peer_queue_sizes */

extern s32 dme_endpoint_set_xml_budget(Field_165E40 *, u32);

/* localdecomp:start dme_peer_configure_discovery */
/* dme_peer_configure_discovery: Set the service endpoint's discovery option. Return zero or a
 * service or transport error. */
s32 dme_peer_configure_discovery(void **service, u32 config) {
    if (!service) {
        return 2;
    }
    return dme_endpoint_set_xml_budget(service[96], config) ? 7 : 0;
}
/* localdecomp:end dme_peer_configure_discovery */

typedef struct {
    s32 type;
    s32 primary;
    s32 secondary;
} HostEntry;
typedef struct {
    u8 pad[0x184];
    HostEntry *entries;
} HostSetup;
extern void dme_peer_local_state(DmeService *, s32 *, s32 *);

/* localdecomp:start dme_peer_become_host */
/* dme_peer_become_host: Reserve service slot zero as the local host and write its index. Return
 * 9 if already in a session, 2 for invalid arguments or zero. */
s32 dme_peer_become_host(HostSetup *service, s32 *hostIndex) {
    s32 currentType = 0;
    s32 currentIndex = -2;
    HostEntry *host;

    if (!hostIndex) {
        return 2;
    }
    *hostIndex = -2;
    if (!service) {
        return 2;
    }
    dme_peer_local_state((DmeService *)service, &currentType, &currentIndex);
    if (currentType) {
        return 9;
    }
    host = service->entries;
    *hostIndex = 0;
    host->type = 7;
    host->primary = 0;
    host->secondary = 0;
    return 0;
}
/* localdecomp:end dme_peer_become_host */

/* localdecomp:start dme_peer_add */
/* The peer func_00163560 adds and func_00163788 connects to: 0x40 bytes of key data, then
   two addresses and their ports. */
typedef struct {
    u8 key[0x40];
    u32 firstAddress;
    u32 secondAddress;
    u32 firstPort;
    u32 secondPort;
} PeerAddPair;

typedef struct {
    u32 address;
    u32 port;
    s32 index;
} PeerTarget;

typedef struct {
    s32 (*getHandle)(s32);
    s32 (*getClient)(s32, s32);
    u8 pad08[0x10];
    s32 (*setKey)(s32, s32, PeerAddPair *);
    u8 pad1c[0x10];
    s32 (*setLocalKey)(s32, s32, u8 *);
    u8 pad30[0x24];
    void (*makeKey)(u8 *);
} PeerKeyApi;

extern PeerKeyApi *dme_client_api_00163560;
extern void dme_peer_local_state(DmeService *, s32 *, s32 *);
extern s32 dme_peer_take_slot(DmeService *ctx);
extern void *func_0011D534(void *, s32, u32);

/* dme_peer_add: As host, reserve a service slot, set up keys and try each route in pair. Return
 * zero on success, 9 for a known peer, 10 for a full table, 7 on connection failure or the
 * validation error. */
s32 dme_peer_add(DmeService *service, PeerAddPair *pair) {
    extern s32 dme_peer_find_endpoint(DmeService *, PeerAddPair *, s32 *);
    extern s32 dme_endpoint_add_peer(void *, PeerTarget *, DmeRemote **);
    PeerTarget target;
    u8 localKey[0x40];
    s32 localType = 0;
    s32 peerIndex = -2;
    DmePeerRef *ref;
    s32 status;

    if (!service) {
        return 2;
    }
    dme_peer_local_state(service, &localType, &peerIndex);
    if (localType == 7) {
        peerIndex = -2;
        status = dme_peer_find_endpoint(service, pair, &peerIndex);
        if (status) {
            return status;
        }
        if (peerIndex == -2) {
            peerIndex = dme_peer_take_slot(service);
            if (peerIndex == -2) {
                return 10;
            }
            ref = &service->entries[peerIndex];
            if (dme_client_api_00163560) {
                dme_client_api_00163560->setKey(-1, peerIndex, pair);
                ref->client = dme_client_api_00163560->getClient(dme_client_api_00163560->getHandle(-1), peerIndex);
                dme_client_api_00163560->makeKey(localKey);
                dme_client_api_00163560->setLocalKey(-1, peerIndex, localKey);
            } else {
                func_0011D534(pair, 0, 0x40);
            }
            target.index = peerIndex;
            /* Keep only the second route when both endpoints are identical. */
            if (pair->firstAddress == pair->secondAddress && pair->firstPort == pair->secondPort) {
                pair->firstAddress = 0;
                pair->firstPort = 0;
            }
            if (pair->firstAddress && pair->firstPort) {
                target.address = pair->firstAddress;
                target.port = pair->firstPort;
                status = dme_endpoint_add_peer(service->context, &target, &ref->first);
                if (status != 0x15) {
                    if (status) {
                        return 7;
                    }
                    ref->type = DME_PEER_ADDED;
                }
            }
            if (pair->secondAddress && pair->secondPort) {
                target.address = pair->secondAddress;
                target.port = pair->secondPort;
                status = dme_endpoint_add_peer(service->context, &target, &ref->second);
                if (status != 0x15) {
                    if (status) {
                        return 7;
                    }
                    ref->type = DME_PEER_ADDED;
                }
            }
        } else {
            return 9;
        }
    }
    return 0;
}
/* localdecomp:end dme_peer_add */
/* localdecomp:start dme_peer_connect */
/* dme_peer_connect: Open the initial host connection in service slot zero. Try the second
 * address in pair first and save connectValue on success. Return zero, 2 for a missing service,
 * 9 if busy or 7 on connection failure. */
s32 dme_peer_connect(DmeService *service, PeerAddPair *pair, s32 connectValue) {
    extern s32 dme_endpoint_connect(void *, PeerTarget *, DmeRemote **);
    PeerTarget primary;
    PeerTarget secondary;
    u8 localKey[0x40];
    s32 localType = 0;
    s32 localIndex = -2;
    DmePeerRef *ref;
    s32 status;

    if (!service) {
        return 2;
    }
    dme_peer_local_state(service, &localType, &localIndex);
    if (!localType) {
        ref = service->entries;
        func_0011D534(ref, 0, sizeof(DmePeerRef));
        ref->first = 0;
        ref->second = 0;
        if (dme_client_api_00163560) {
            dme_client_api_00163560->setKey(-1, 0, pair);
            ref->client = dme_client_api_00163560->getClient(dme_client_api_00163560->getHandle(-1), 0);
            dme_client_api_00163560->makeKey(localKey);
            dme_client_api_00163560->setLocalKey(-1, 0, localKey);
        }
        if (pair->firstAddress == pair->secondAddress && pair->firstPort == pair->secondPort) {
            pair->firstAddress = 0;
            pair->firstPort = 0;
        }
        if (pair->secondAddress && pair->secondPort) {
            func_0011D534(&secondary, 0, sizeof(secondary));
            secondary.address = pair->secondAddress;
            secondary.port = pair->secondPort;
            secondary.index = 0;
            status = dme_endpoint_connect(service->context, &secondary, &ref->second);
            /* The transport skips a target that matches our own address and port. */
            if (status != 0x15) {
                if (status) {
                    return 7;
                }
                if (!ref->second) {
                    return 7;
                }
                ref->type = DME_PEER_CONNECTED;
            }
        }
        if (pair->firstAddress && pair->firstPort) {
            func_0011D534(&primary, 0, sizeof(primary));
            primary.address = pair->firstAddress;
            primary.port = pair->firstPort;
            primary.index = 0;
            status = dme_endpoint_connect(service->context, &primary, &ref->first);
            if (status != 0x15) {
                if (status) {
                    return 7;
                }
                if (!ref->first) {
                    return 7;
                }
                ref->type = DME_PEER_CONNECTED;
            }
        }
        if (ref->type != DME_PEER_CONNECTED) {
            return 7;
        }
        service->connectValue = connectValue;
        return 0;
    }
    return 9;
}
/* localdecomp:end dme_peer_connect */

extern void dme_endpoint_close_remote(DmeEndpointState *, DmeRemote *);
extern s32 dme_endpoint_reject(DmeEndpointState *, DmeRemote *);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start dme_peer_disconnect_all */
/* dme_peer_disconnect_all: Close both routes of every peer on the service, clear the entries
 * and reject all pending connections. */
void dme_peer_disconnect_all(DmeService *service) {
    u32 index;
    DmePeerRef *entry;
    DmeSlot *slot;

    if (service != 0) {
        index = 0;
        entry = service->entries;
        while (index < service->count) {
            index++;
            dme_endpoint_close_remote(service->context, entry->first);
            dme_endpoint_close_remote(service->context, entry->second);
            func_0011D534(entry, 0, sizeof(*entry));
            entry->second = 0;
            entry->first = 0;
            entry++;
        }

        index = 0;
        slot = service->slots;
        do {
            void *handle = slot->handle;
            if (handle) {
                dme_endpoint_reject(service->context, handle);
                slot->handle = 0;
            }
            index++;
            slot++;
        } while (index < 32);
    }
}
/* localdecomp:end dme_peer_disconnect_all */

extern s32 dme_endpoint_poll(DmeEndpointState *, u32);

/* localdecomp:start dme_peer_poll */
/* dme_peer_poll: Pass the time argument to the service's endpoint poll. Return zero, 2 for a
 * null service or 7 for a transport error. */
s32 dme_peer_poll(void **service, u32 time) {
    if (!service) {
        return 2;
    }
    return dme_endpoint_poll(service[96], time) ? 7 : 0;
}
/* localdecomp:end dme_peer_poll */
