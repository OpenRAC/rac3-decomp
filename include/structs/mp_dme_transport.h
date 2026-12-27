#ifndef STRUCTS_MP_DME_TRANSPORT_H
#define STRUCTS_MP_DME_TRANSPORT_H

#include "structs/mp_socket.h"

typedef struct {
    u32 address;
    s32 port;
} PeerEndpoint;

typedef struct {
    AddressType type;
    u32 address;
    s32 port;
} Endpoint;

typedef struct {
    u8 state;
    u8 client;
    u8 object_count;
    u8 stream_count;
    u16 status;
    u8 pad06[2];
    s32 joinOrder;
    s32 field0c;
} ClientStatus;

typedef struct {
    s32 (*open)(void **handle, ServerParams *params);
    u8 pad04[8];
    s32 (*initialize)(const void *key);
    s32 (*shutdown)(void);
    s32 (*stopDiscovery)(void);
    u8 pad18[4];
    s32 (*disconnect)(void *handle);
    u8 pad20[4];
    s32 (*poll)(void *handle, s32 mode);
    s32 (*pollDiscovery)(void);
    u8 pad2c[12];
    s32 (*probe)(s32 *accepted, u32 address, s32 port);
    u8 pad3c[16];
    s32 (*getAddress)(void *handle, u32 *address);
    s32 (*configure)(void *handle, s32 value);
    u8 pad54[4];
    s32 (*setFirst)(void *handle, s32 value);
    s32 (*setSecond)(void *handle, s32 value);
    void (*defaults)(ServerParams *params);
} ServerApi;

typedef struct {
    s32 (*initialize)(PeerParams *params, void **handle);
    s32 (*shutdown)(void *handle);
    s32 (*resolve)(void *handle, PeerEndpoint *endpoint, s32 (*reply)(u32, s32, s32));
    s32 (*getRoute)(void *handle, s32 client, s32 *route);
    s32 (*getEndpoint)(void *handle, s32 client, s32 route, u32 *address, s32 *port);
    s32 (*getAddress)(void *handle, s32 local, u32 *address, s32 *port);
    s32 (*getClient)(void *handle, s32 *client);
    u8 pad1c[8];
    s32 (*configure)(void *handle, s32 value);
    u8 pad28[8];
    s32 (*connect)(void *handle, PeerRequest *request, void (*callback)(s32, s32, s32));
    s32 (*disconnect)(void *handle);
    s32 (*poll)(void *handle);
    s32 (*update)(void *handle);
    s32 (*send)(void *handle, s32 target, u8 kind, void *payload, u16 size);
    s32 (*setValue)(void *handle, s32 value);
    s32 (*sendAddress)(void *handle, u32 address, s32 port, void *payload, s32 size);
    u8 pad4c[4];
    s32 (*setCapacity)(void *handle, s32 capacity);
} PeerApi;

typedef struct {
    u8 bytes[4];
} DmeAddress;

typedef struct {
    u8 transport;
    u8 index;
    DmeAddress address;
    u8 pad06[2];
    u8 key[64];
} PeerHello;

typedef struct {
    u8 bits[32];
    s32 first;
    s32 last;
} DmeRecipients;

typedef struct {
    u8 group;
    u8 id;
    u8 payload[510];
} DmeMessage;

typedef struct {
    u8 group;
    u8 id;
    u16 length;
    u16 count;
    u16 index;
    u8 tag;
    u8 pad09[3];
    s32 total;
    s32 offset;
} Fragment;

typedef struct {
    s32 type;
    char address[16];
    u16 port;
    u8 pad16[2];
} ServerAddress;

typedef struct {
    s32 type;
    char address[16];
    s32 port;
} TextEndpoint;

typedef struct {
    s32 version;
    s32 status;
    TextEndpoint addresses[2];
} AddressResult;

typedef s32 (*AddressCallback)(AddressResult *result);

typedef struct {
    s32 version;
    AddressCallback callback;
    ServerAddress address;
} AddressOptions;

typedef void (*PingCallback)(s32 status, char *address, u32 sample, u32 time,
                             DmeConnection *connection, s32 client);

typedef struct {
    u32 address;
    s32 port;
    s32 internal;
    PingCallback callback;
    u32 sent;
    DmeConnection *connection;
    s32 client;
} PingSlot;

typedef struct {
    u32 time;
    s8 dme_pending_ping_index;
    u8 request;
    u8 pad06[2];
} PingMessage;

typedef struct {
    DmeConnection *connection;
    s32 status;
} PollResult;

typedef struct {
    s32 size;
    PollResult slots[4];
    s32 peerStatus;
} DmePoll;

typedef struct {
    DmeConnection *connection;
    s32 active;
    s32 reason;
    s32 field0c;
    void *user;
} DisconnectEvent;

typedef struct {
    DmeConnection *connection;
    s32 status;
    void *user;
} StatusEvent;

typedef void (*StatusCallback)(StatusEvent *event);
typedef void (*ExternalPingCallback)(s32 status, char *address, u32 elapsed, u32 time);

typedef struct {
    u8 state;
    u8 pad01[3];
    u32 address;
    s32 port;
    DmeTime timer;
    s32 unk_14;
    void (*callback)(s32 status, char *address, s32 value);
} Probe;

typedef struct {
    u8 pad00[0x18];
    s32 (*setKey)(s32 id, u32 key, const void *src);
    u8 pad1c[0x24 - 0x1C];
    s32 (*onControl)(s32 id, s32 value, const void *config);
    u8 pad28[0x3C - 0x28];
    s32 (*lookup)(u32 address, u32 port, s32 first, s32 second);
    s32 (*onReliable)(s32 id, u32 address, u32 header, u8 *data, u32 size);
    u8 pad44[0x50 - 0x44];
    void (*clearKey)(s32 context, s32 key);
    u8 pad54[4];
    void (*setClient)(s32 oldClient, s32 client);
    void (*stopFirst)(s32 handle);
    void (*stopSecond)(s32 handle);
} ClientApi;

typedef struct {
    struct DmeNode *head;
    u32 primary[32];
    u32 secondary[32];
    u32 peer[32];
    u8 key[128];
} KeyStore;

typedef struct {
    DmeConnection *connection;
    DmeLinkState state;
    DmeReason reason;
    s32 status;
    void *user;
} ConnectEvent;

typedef struct {
    char bytes[17];
} SessionText;

typedef struct {
    u8 bytes[64];
} SessionKey;

typedef struct {
    s32 type;
    char address[16];
    s32 port;
} PeerAddress;

typedef union {
    ServerAddress server[2];
    PeerAddress peer[2];
} TargetAddresses;

typedef struct {
    DmeConnectionType type;
    TargetAddresses addresses;
    s32 slot;
    SessionKey key;
    SessionText text[2];
    u8 pad9a[2];
} ConnectTarget;

typedef struct {
    s32 version;
    s32 capacity;
    ConnectTarget target;
    void (*onReady)(ConnectEvent *);
    void *readyUser;
    void (*onClose)(DisconnectEvent *);
    void *closeUser;
    void (*onConnect)(DmeClientEvent *);
    void *connectUser;
    void (*onDisconnect)(DmeClientEvent *);
    void *disconnectUser;
    StatusCallback onStatus;
    void *statusUser;
    VoiceConfig voice;
    s32 unk_120;
    s32 port;
} ConnectInfo;

typedef struct {
    s32 version;
    s32 status;
    DmeConnection *connection;
} ConnectResult;

struct ServerParams {
    s32 mode;
    u32 address;
    s32 port;
    s32 slot;
    s32 localPort;
    SessionKey *key;
    s32 timeout;
    s32 field1c;
    s32 first;
    s32 second;
    void *payload;
    s32 size;
    DmeConnection *connection;
    void (*onReady)(DmeConnection *, s32, s32, s32, s32);
    void (*onClient)(DmeConnection *, s32, u32, s32);
    void (*onMessage)(DmeConnection *, s32, void *, s32);
    void (*onClose)(DmeConnection *);
    void (*onEvent)(void *, u8, s32, s32, s32, s32, void *);
};

struct PeerParams {
    s32 port;
    s32 channels;
    s32 packetSize;
    s32 first;
    s32 second;
    s32 timeout;
    s32 discovery_config;
    s32 use_queue;
    u8 *key;
    void (*onClose)(s32);
    void (*onStatus)(s32);
    void (*onClient)(s32, s32);
    void (*onMessage)(s32, void *, s32);
    void (*onAddress)(u32, s32, void *, s32);
    void (*onUpdate)(s32, s32);
};

struct PeerRequest {
    SessionKey key;
    u32 address;
    u32 localAddress;
    s32 port;
    s32 localPort;
};

#endif
