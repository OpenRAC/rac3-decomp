#ifndef STRUCTS_MP_DME_H
#define STRUCTS_MP_DME_H

#include "common.h"

typedef s32 (*ReceiveHandler)(void *connection, s32 index, s32 client, void *payload);

/* PAL DME. Only fields used by the client and session interfaces are named. */
typedef struct DmeConnection DmeConnection;

typedef enum {
    DME_CLIENT_IDLE = 0,
    DME_CLIENT_CONNECTED = 2,
    DME_CLIENT_STATE_3 = 3,
    DME_CLIENT_STATE_4 = 4,
    DME_CLIENT_STATE_5 = 5
} DmeClientState;

typedef enum {
    DME_TARGET_NONE = 0,
    DME_TARGET_SERVER = 1,
    DME_TARGET_PEER = 2,
    DME_TARGET_HOST = 3,
    DME_TARGET_SERVER_4 = 4
} DmeConnectionType;

typedef struct {
    u32 address;
    s32 port;
    DmeClientState state;
    s32 object_count;
    s32 stream_count;
    u16 status;
    u8 pad16[2];
    s32 joinOrder;
    s32 connected;
    s32 unk_20;
    s32 notified;
} DmeClient;

typedef struct {
    DmeConnection *connection;
    s32 client;
    char *address;
    s32 state;
    s32 connect_data;
    void *user;
} DmeClientEvent;

typedef enum {
    DME_LINK_IDLE,
    DME_LINK_READY,
    DME_LINK_PENDING,
    DME_LINK_CLOSED
} DmeLinkState;

struct DmeConnection {
    DmeClient *clients[256];
    DmeClient *local;
    s32 index;
    s32 host;
    u32 field40c;
    char name[16];
    void (*onConnect)(DmeClientEvent *);
    void *connectUser;
    void (*onDisconnect)(DmeClientEvent *);
    void *disconnectUser;
    DmeLinkState active;
    s32 slot;
    s32 pending;
    s32 capacity;
    s32 unk_440;
    DmeConnectionType state;
    s32 transport;
    void *handle;
};

typedef struct ClientInfo {
    u32 time;
    u32 playerObject;
    u32 objectBase;
    u32 objectCount;
    u32 streamBase;
    u32 streamCount;
    char name[12];
} ClientInfo;

typedef struct {
    s32 status;
    void *user;
} SessionEvent;

typedef struct {
    u8 type;
    u8 filter_index;
    u8 state;
    u8 pad03;
    s32 owner;
    s32 creator;
    char name[16];
    void *data;
    void *resource20;
    u8 pad24[0x14];
    void *resource38;
    void *resource3C;
} NetObject;

typedef void (*ObjectEvent)(s32 creator, s32 id);
typedef void (*ObjectUpdate)(s32 creator, s32 id, s32 field);

typedef struct SessionApi {
    u8 pad00[8];
    s32 (*removeClient)(DmeConnection *connection, s32 client);
    s32 (*activateClient)(DmeConnection *connection, s32 client);
    u8 pad10[8];
    s32 (*getStatus)(u16 *status);
    s32 (*leave)(void *connection);
    u8 pad20[4];
    s32 (*updateClient)(DmeConnection *connection, s32 client);
    NetObject *(*getObject)(s32 index);
    s32 (*join)(void *connection, void *options);
    s32 (*getHost)(s32 *host, DmeConnection *connection);
    u8 pad34[0x44 - 0x34];
    s32 (*setClient)(DmeConnection *connection, s32 client);
    ClientInfo *(*getClient)(DmeConnection *connection, s32 client);
    u8 pad4c[4];
    s32 (*poll)(void);
    u8 pad54[4];
    s32 (*registerType)(s32 *id, const char *name, s32 size);
    s32 (*registerCallbacks)(s32 type, ObjectEvent create, ObjectUpdate update, ObjectEvent destroy);
    u8 pad60[12];
    s32 (*sendObject)(s32 target, s32 id);
    s32 (*setFirst)(s32);
    u8 pad74[8];
    s32 (*setLast)(s32);
    s32 (*update)(DmeConnection *connection, s32 a, s32 b, s32 c);
    s32 (*updateObjects)(void);
    s32 (*updateStreams)(void);
    s32 (*updateSession)(void);
    s32 (*shutdown)(void);
    s32 (*updatePeer)(DmeConnection *connection, s32 client, s32 first, s32 second);
    ReceiveHandler handlers[12];
    u8 padc8[4];
    s32 fieldcc;
    s32 fieldd0;
    s32 fieldd4;
    s32 fieldd8;
    s32 fielddc;
    void *sessionData;
    u32 lastPing;
    DmeConnection *connection;
    s32 leaving;
    void (*onLeave)(SessionEvent *);
    void *leaveUser;
    void (*onClientLeave)(void *event); /* a ClientLeaveEvent (001725C0) */
    void *clientLeaveUser;
    void (*onHostChange)(void *event); /* a HostEvent (00172898) */
    void *hostUser;
    s32 running;
    s32 count;
    union {
        s32 field110;
        s8 states[4096];
    } objectState;
    NetObject *objects[4096];
    u32 first[16];
    u32 second[16];
    u32 third[16];
} SessionApi;

typedef struct {
    u32 words[19];
} LanProfile;

typedef void (*ObserveMessage)(u32, u32, void *, s32, s32, void *);

typedef struct {
    u8 isInitialized;
    u8 pad01[3];
    u32 depth;
    s32 owner;
    s32 semaphore;
    s32 unk_10;
} DmeLock;

typedef struct DmeRuntime {
    s32 application;
    LanProfile profile;
    u32 time;
    u32 address;
    s32 peerPort;
    s32 port;
    s32 socket_options;
    s32 lockReady;
    DmeLock lock;
} DmeRuntime;

typedef struct StreamApi {
    s32 (*initialize)(void);
    s32 (*shutdown)(void);
    s32 (*poll)(DmeConnection *connection, s32 mode);
    s32 (*open)(s32 slot, s32 capacity, void *config);
    s32 (*disconnect)(DmeConnection *connection);
    s32 (*connect)(DmeConnection *connection, s32 client);
    s32 (*isActive)(DmeConnection *connection);
    s32 (*openClient)(DmeConnection *connection, s32 client);
    s32 (*closeClient)(DmeConnection *connection, s32 client);
    u8 pad24[4];
    s32 (*configure)(void *connection, void *options);
    u8 pad2c[4];
    s32 (*getStream)(void *connection, s32 stream, void *out);
    u8 pad34[4];
    s32 (*stopStream)(void *connection, s32 stream);
    s32 (*getStatus)(void *connection, void *out);
} StreamApi;

typedef void *(*DmeAllocate)(s32 size);
typedef void (*DmeFree)(void *block);
typedef void (*NextClient)(void **, s32 *, s32 *);

typedef struct {
    u32 seconds;
    u32 microseconds;
} DmeTime;

/* KEPT: nothing uses this type. Without it ee-gcc 2.96 makes other instructions for dme_open_server. */
typedef struct {
    u32 seconds;
    u32 cycles;
    u32 microseconds;
    u32 previous;
} DmeClockState;

typedef struct {
    void *base;
    void *data;
} DmeBuffer;

typedef struct LobbyNode LobbyNode;

typedef struct {
    u8 pad00[0x5C];
    u32 value;
} Field_165E40;

typedef struct {
    u32 readIndex;
    u32 writeIndex;
    u32 capacity;
    u32 used;
    u8 *data;
    u8 *scratch;
} DmeRing;

typedef struct {
    u32 samples[100];
    u32 count;
    s32 next;
    DmeTime timer;
} DmeTiming;

typedef struct LanRequest LanRequest;
typedef struct LanReply LanReply;
typedef s32 (*LanResponder)(LanRequest *request, LanReply *reply);
typedef enum {
    DME_REASON_SUCCESS = 0,
    DME_REASON_UNKNOWN = 1,
    DME_REASON_LAST = 9
} DmeReason;

typedef struct ServerParams ServerParams;
typedef struct PeerParams PeerParams;
typedef struct PeerRequest PeerRequest;

typedef enum {
    INIT_SUCCESS = 0,
    INIT_FAILED = 18,
    INIT_INVALID = 23,
    INIT_VERSION = 38
} InitStatus;

typedef enum {
    ADDRESS_LOCAL = 1,
    ADDRESS_EXTERNAL = 2
} AddressType;

typedef struct {
    void *source;
    u8 kind;
    u8 pad05[3];
    s32 first;
    s32 second;
    u8 flags;
    u8 pad11;
    u16 size;
    void *data;
    void *user;
} IncomingMessage;
typedef void (*MessageCallback)(IncomingMessage *message);

typedef struct {
    s32 version;
    s32 address;
    LanProfile profile;
    char *name;
    char *alias;
    s32 port;
    s32 socket_options;
    s32 unk_64;
    LanResponder responder;
    MessageCallback callback;
    void *user;
} DmeConfig;
typedef struct {
    s32 version;
    InitStatus status;
    char library[16];
} DmeInitResult;

typedef struct {
    s32 version;
    s32 enabled;
    s32 mode;
    s32 field0c;
    s32 unk_10;
    s32 inputChannels;
    s32 inputBits;
    s32 inputRate;
    s32 outputChannels;
    s32 outputBits;
    s32 outputRate;
    u8 pad2c[0x54 - 0x2c];
} VoiceConfig;

#endif
