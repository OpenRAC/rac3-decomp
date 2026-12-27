#ifndef STRUCTS_MP_DME_ITEM_H
#define STRUCTS_MP_DME_ITEM_H

#include "structs/mp_socket.h"

struct DmeItem {
    s32 unk_00;
    s32 unk_04;
    s32 index;
    SocketOptions options;
    u32 flags;
    s32 cached;
};

typedef struct DmeEntry {
    struct DmeEntry *prev;
    struct DmeEntry *next;
    u32 address;
    u32 *data;
    void *primary;
    void *secondary;
    u8 *control;
} DmeEntry;

typedef struct DmeNode {
    struct DmeNode *prev;
    struct DmeNode *next;
    DmeEntry *head;
    DmeEntry *tail;
    s32 id;
    s32 value;
    s32 state;
    void *first;
    void *second;
    void *primary;
    void *secondary;
    void *config;
} DmeNode;

/* PAL mp_core. Service choices in 00154288 and 00154608, steps in 00155D00. */
typedef enum {
    UPNP_LAYER3_FORWARDING = 0x20,
    UPNP_WAN_COMMON = 0x40,
    UPNP_WAN_PPP = 0x800,
    UPNP_WAN_IP = 0x1000
} UpnpService;

typedef enum {
    UPNP_IDLE,
    UPNP_WAITING,
    UPNP_DEVICE,
    UPNP_SERVICE,
    UPNP_STATUS,
    UPNP_ADDRESS,
    UPNP_PORT,
    UPNP_ADD,
    UPNP_ENDPOINT
} UpnpStep;

typedef struct DmeRequest DmeRequest;
typedef struct XmlParser XmlParser;

/* 00153BA0 dispatches the ten recognized fields. 00154898 clears 0x100C bytes. */
typedef struct {
    s32 status;
    s32 maxAge;
    s32 contentLength;
    char date[512];
    char usn[512];
    char ext[512];
    char location[512];
    char server[512];
    char target[512];
    char contentType[512];
    char contentLanguage[512];
} HttpHeaders;

typedef struct {
    const char *names[11];
} HeaderNames;

/* 001575F0 fills 256-byte strings. 00154898 copies the 0x1304-byte result. */
typedef struct {
    char serviceId[256];
    char description[256];
    char control[256];
    char events[256];
} ServiceUrls;

typedef struct {
    u32 services;
    char base[256];
    char friendlyName[256];
    char manufacturer[256];
    char manufacturerUrl[256];
    char modelDescription[256];
    char modelName[256];
    char modelNumber[256];
    char modelUrl[256];
    char serialNumber[256];
    char udn[256];
    char upc[256];
    ServiceUrls ppp;
    ServiceUrls ip;
} DeviceDescription;

/* 00155120 and 001556E8 read parallel name and value arrays. */
typedef struct {
    char names[12][256];
    char values[12][256];
    u32 count;
} SoapFields;

/* 00156F98 allocates 0x2E7C bytes. The completion handlers start at 0x2054. */
typedef struct {
    DmeItem *socket;
    XmlParser *parser;
    u32 id; /* service mask */
    s32 state;
    DmeTime timer;
    HttpHeaders discovery;
    HttpHeaders response;
    s32 soap;
    s32 hasHeaders;
    s32 matched;
    s32 retried; /* use the PPP service after the IP attempt */
    s32 addRetried;
    s32 received;
    u32 limit;
    u32 index;
    void (*onDiscovery)(DmeRequest *, s32, u32);
    void (*onDevice)(DmeRequest *, s32, u32);
    void (*onService)(DmeRequest *, s32, u32);
    void (*onStatus)(DmeRequest *, s32, s32, s32);
    void (*onAddress)(DmeRequest *, s32, u32, u32);
    void (*onPort)(DmeRequest *, s32, u32, u32);
    void (*onAdd)(DmeRequest *, s32, u32);
    void (*onVerify)(DmeRequest *, s32, u32);
    void (*onDelete)(DmeRequest *, s32, u32);
    void (*onEndpoint)(DmeRequest *, s32, s32, s32);
    void (*complete)(DmeRequest *, s32, s32, s32, s32, void *);
    char buffer[2048];
    char path[512];
    char arguments[512];
    char headerText[512];
} DmeTransfer;

/* 00156EE0 and 001561A8 store and relay the user argument at 0x40. */
struct DmeRequest {
    DmeItem *socket;
    u32 internalAddress;
    u32 externalAddress;
    u32 internalPort;
    u32 externalPort;
    u32 serverAddress;
    s32 serverPort;
    s32 status;
    DmeTime timer;
    u32 retries;
    s32 connected;
    s32 pending;
    s32 mapped;
    DmeTransfer *transfer;
    u32 context; /* XML buffer budget, passed to 00158FC0 */
    void *user;
};

typedef struct ChannelLink {
    struct ChannelLink *prev;
    struct ChannelLink *next;
    LobbyNode *info;
    u32 slots[4];
} ChannelLink;
typedef struct {
    u32 count;
    ChannelLink *head;
} ChannelChain;

typedef struct PeerLink {
    struct PeerLink *next;
    struct PeerLink *prev;
} PeerLink;

typedef struct DmeBlock {
    u32 size;
    struct DmeBlock *next;
} DmeBlock;

typedef struct {
    u32 minimum;
    u32 offset;
    u32 size;
    u32 used;
    u8 *data;
    struct DmeBlock *field;
} DmeWriteCursor;

typedef struct PeerState {
    u8 pad00[0x48];
    s32 (*receive)(struct PeerState *, s32 *, u8 *, s32);
    u8 pad4c[12];
    u32 lastReceive;
    void *resource;
    s32 active;
    void *channels;
    LobbyNode *record;
    LobbyNode *entries;
    u32 flags;
    u8 pad74[4];
    u32 localId;
    u8 pad7c[0x10];
    void *handle;
    s32 peer;
    u8 pad94[4];
    s32 current;
    u8 pad9c[8];
    void *buffers[6];
    u8 padbc[4];
    char address[16];
    u32 port;
} PeerState;

typedef struct {
    u8 pad00[0xC];
    u16 type;
    u8 pad0e[2];
    char name[64];
    ChannelChain chain;
    u16 owner;
    u8 pad5a[2];
    s32 count;
    void *entries;
} ChannelOwner;

typedef struct {
    u8 pad00[0x8000];
    u32 capacity;
    u8 pad8004[0x8410 - 0x8004];
    s32 state;
    u8 pad8414[0x8C18 - 0x8414];
    s32 field8c18;
    u8 pad8c1c[8];
    s32 field8c24;
    s32 field8c28;
    u8 pad8c2c[4];
} XmlSession;

/* 00158C28 installs the callbacks and allocates the per-parser result. */
struct XmlParser {
    XmlSession *session;
    s32 mode;
    char element[256];
    char stack[256];
    u32 used;
    s32 failed;
    void *buffer;
};

typedef struct {
    u32 total;
    f32 rate;
    f32 peakRate;
} DmeCounter;

typedef struct {
    DmeTime timer;
    DmeCounter counters[4];
} DmeStatistics;

typedef struct DmeRemote {
    s32 state;
    s32 tag;
    u32 destination;
    u32 channel;
    DmeWriteCursor first;
    DmeWriteCursor second;
    DmeTime timeout;
    DmeTime timer;
    DmeTime ackTimer;
    u32 ackSequence;
    u8 pad5c[8];
    u32 interval;
    u32 value;
    u32 alternate;
    u32 sequence;
    u8 pad74[4];
    u32 detail;
    u32 pending;
    s32 handle;
} DmeRemote;

typedef struct DmeEndpointState {
    DmeItem *handle;
    DmeRemote *entries;
    DmeRequest *request;
    DmeWriteCursor collection;
    DmeWriteCursor queue;
    DmeTime timer;
    u8 *buffer;
    u8 *receiveBuffer;
    u32 count;
    u8 pad50[8];
    u32 capacity;
    u32 interval;
    u32 config;
    u32 connection_id;
    u32 sequence;
    u8 pad6c[4];
    s32 active;
    u32 address;
    u32 port;
    union {
        u8 playerId;
        u32 index;
    } slot;
    void (*callback)(struct DmeEndpointState *, s32, s32, s32, void *);
    void *context;
} DmeEndpointState;

/* What a peer slot holds: nothing, a connection this side opened (func_00163788), or a peer
   added by address (func_00163560). */
typedef enum { DME_PEER_UNUSED, DME_PEER_CONNECTED, DME_PEER_ADDED } DmePeerType;

typedef struct {
    DmePeerType type;
    DmeRemote *first;
    DmeRemote *second;
    s32 primaryEnabled;
    s32 secondaryEnabled;
    s32 active;
    s32 ready;
    u8 pad1c[0xC];
    u32 valueA;
    u32 valueB;
    s32 client;
} DmePeerRef;

typedef struct {
    DmeRemote *handle;
    DmeTime timer;
} DmeSlot;

typedef struct {
    DmeSlot slots[32];
    DmeEndpointState *context;
    DmePeerRef *entries;
    u32 count;
    u8 pad18c[4];
    void *second;
    s32 pending;
    DmeTime pendingTimer;
    s32 active;
    u8 pad1a4[8];
    s32 connectValue;
    u8 pad1b0[0x14];
    void (*callback)(void *, s32, s32);
} DmeService;

typedef struct {
    u32 first;
    u32 second;
} DmeEndpointOptions;

typedef struct {
    u8 flags;
    u8 channel;
    u16 length;
    u32 connection_id;
    u32 sequence;
} DmePacketHeader;

typedef struct {
    u32 first;
    u32 id;
    u32 last;
} PacketAddress;

typedef struct {
    u32 type;
    u32 id;
    u32 value;
} DmePeerInfo;

typedef struct {
    u8 pad00[0x18];
    void *handle;
} TransportEndpoint;

typedef struct {
    u8 pad00[8];
    s32 type;
    u8 pad0c[0x54];
    s32 value;
    u8 pad64[0x14];
    TransportEndpoint *endpoint;
} TransportLink;

typedef struct {
    /* 0x00 */ void *data;
} ObjectRequest;
typedef struct {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 status;
} ObjectResponse;

typedef struct {
    u8 state;
    u8 pad01;
    u8 allocated;
    u8 type;
    u8 active;
    u8 enabled;
    u8 pad06[6];
    s32 ownerId;
    void *destination;
    u32 size;
    u8 pad18[0x14];
    DmeRing buffer;
} ObjectSlot;

typedef struct {
    u16 type;
    u16 count;
    char name[60];
} ChannelSummary;

typedef struct {
    void *data;
    s32 size;
    s32 result;
    void *context;
} PeerDataEvent;

typedef struct {
    u32 destination;
    s32 active;
    s32 configured;
    s32 complete;
} PeerRecipient;

typedef struct {
    DmeConnection *connection;
    u32 index;
    u32 value;
} PeerSelection;

typedef struct {
    DmeConnection *connection;
    u32 index;
    u32 value;
    u32 status;
} PeerLookup;

typedef struct {
    void *first;
    void *second;
    void *third;
    s32 result;
    void *context;
} PeerCallbackArgs;

typedef void (*PeerCallback)(PeerCallbackArgs *);

typedef struct {
    u32 id;
    s32 capacity;
    s32 active;
    s32 status;
    u8 pad10[8];
    u32 count;
    u8 pad1c[0x54 - 0x1C];
    PeerCallback query;
    void *queryContext;
    void (*callback)(PeerDataEvent *);
    void *context;
    PeerState *handle;
    s32 ready;
    s32 enabled;
    u32 keys[64];
    s32 selected;
    u32 selectedIndex;
    PeerRecipient *items;
    s32 pending;
    PeerSelection selection;
    PeerLookup lookup;
} PeerSlot;

typedef s32 (*ChannelVisitor)(void *, PeerSlot *, const ChannelSummary *);
typedef s32 (*ClientVisitor)(void *, PeerSlot *, const void *);

typedef struct {
    u32 primary_address;
    u32 alternate_address;
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    u32 member_id;
    u32 flags;
    u32 reserved;
} PeerParamsBlock;

typedef struct {
    u32 first;
    u32 second;
    u32 third;
    u32 fourth;
    u32 fifth;
    u32 fields[3];
} PeerRecord;

typedef struct {
    s32 type;
    u8 address[4];
    u8 pad08[8];
} AddressRecord;

typedef struct {
    u8 pad00[0x2C];
    void (*positive)(s32, s32, void *);
    void (*negative)(s32, s32, void *);
    s32 (*check)(s32, s32, void *);
} DmeHandshakeApi;

typedef struct {
    u32 words[16];
} DmeHandshake;

typedef struct {
    s32 status;
    void *entry;
    u8 *stack;
    s32 unk_0C; /* the stack's size */
    u8 pad10[8];
    s32 unk_18;
    u8 pad1C[20];
} ThreadStatus;

typedef struct {
    s32 active;
    DmeItem *handle;
    void (*callback)(void *, s32);
} AddressState;

typedef struct {
    u32 words[2];
} AddressHeader;

typedef struct {
    s32 id;
    f32 x;
    f32 y;
} AddressPoint;

typedef struct {
    AddressHeader header;
    AddressPoint points[4];
} AddressInfo;

typedef struct {
    u8 pad00[8];
    s32 (*getValue)(void);
    u8 pad0c[8];
    s32 (*create)(DmeItem **, u32, s32, SocketOptions *);
    u8 pad18[12];
    s32 (*invoke)(DmeItem *, s32 *, u32, s32);
    u8 pad28[8];
    s32 (*receiveEvent)(DmeItem *, s32 *, void **, s32 *);
    u8 pad34[0x14];
    void (*read)(AddressInfo *);
    u8 pad4c[0xc];
    s32 (*poll)(DmeItem *, s32 *);
    void (*update)(void);
} AddressOps;

typedef struct {
    u8 pad00[0x18];
    DmeItem *handle;
    u8 pad1c[8];
    DmeTime timer;
    s32 running;
} TransportStatus;

typedef struct {
    u8 pad00[4];
    s32 active;
    u32 id;
    s32 state;
    u8 pad10[0xC];
    DmeTime first;
    DmeTime second;
    u8 pad2c[4];
    DmeTime third;
    s32 pending;
    u8 pad3c[0x14];
    DmeRing incoming;
    DmeRing outgoing;
} TransportPeer;

typedef void (*EntryCallback)(void *, s32, s32, s32, s32);

typedef struct {
    s32 saved_id;
    s32 mode;
    s32 state;
    u8 pad0c[0x64];
    TransportPeer *peers[2];
    TransportStatus *session;
    void *context;
    EntryCallback callback;
} TransportConnection;

typedef struct TreeNode TreeNode;
struct TreeNode {
    s32 type;
    u32 id;
    void *value;
    char name[0x100];
    TreeNode **children;
    u32 childCount;
};
typedef struct TreeContext {
    u8 pad0000[0x8008];
    TreeNode *root;
    TreeNode *entries[256];
    u32 count;
    u8 pad8410[0x808];
    void *userData;
    u8 pad8C1C[8];
    void (*onEnter)(u32, char *, void *);
    void (*onLeave)(u32, void *);
    void (*onValue)(u32, void *, void *);
} TreeContext;

typedef struct {
    u32 state[24];
} DigestState;

typedef struct {
    u8 *bytes;
    u16 size;
    u8 pad[10];
    u16 *position;
    u8 *bit;
} BitWriter;

typedef struct {
    DmeConnection *session;
    s32 owner;
    s32 object_id;
    s32 type;
    void *context;
} ObjectOwnerEvent;

typedef struct {
    DmeConnection connection;
    void (*onOwnerChange)(ObjectOwnerEvent *);
    void *ownerContext;
} OwnerSession;

struct LobbyNode {
    LobbyNode *prev;
    LobbyNode *next;
    PeerState *context;
    u32 mode;
    u8 pad10[8];
    u32 unk_18;
    u8 pad1c[4];
    union {
        PeerParamsBlock params;
        PeerRecord record;
    } payload;
    u8 pad40[0x800];
    void *resource;
    void *component;
    void *attachment;
    void *binding;
    u8 pad850[16];
};

typedef struct {
    u8 pad00[8];
    void (*release)(void *);
    u8 pad0c[0x14];
    s32 (*connect)(void *handle, void *address);
    u8 pad24[8];
    void (*getAddress)(void *, s32, u32 *, u32 *);
    u8 pad30[0x14];
    s32 (*send)(void *, u32, u32, const void *, u16);
    u8 pad48[4];
    s32 (*receive)(void *, s32, void *, s32, s32 *);
    u8 pad50[0x18];
    void (*refresh)(void *);
} PeerTransportApi;

typedef struct {
    u8 pad00[12];
    void (*releaseBuffer)(void *);
    u8 pad10[4];
    void (*release)(void *);
} PeerResourceApi;

typedef struct {
    u32 id;
    LobbyNode *entry;
    u32 flags;
    u32 time;
    u32 status;
} LobbyRequest;

typedef struct {
    u8 header[8];
    PeerState *transport;
    s32 id;
    u8 pad10[0x40];
    ChannelChain chain;
    s32 enabled;
    s32 count;
    LobbyRequest *entries;
    u8 pad64[4];
    s32 active;
    u32 lastBroadcast;
    u32 lastRefresh;
    u32 pendingTime;
    struct {
        u32 first;
        u32 second;
        u32 address;
    } pending;
} PeerRoom;

typedef struct {
    u32 address;
    u32 port;
    s32 size;
} PeerReceiveInfo;

typedef struct {
    s32 active;
    u32 size;
    u8 pad08[248];
} ChannelSlot;

typedef struct {
    s32 state;
    s32 unk_04;
    u32 count;
    u32 cursor;
    ChannelSlot slots[64];
} ChannelSet;

typedef struct {
    u32 words[12];
} LobbyRecord;

typedef struct {
    s32 valid;
    s32 status;
    LobbyRecord data;
} LobbyReply;

/* A session's pool of remotes as 001674C8 scans it: a slot is free while `active` is 0. */
typedef struct {
    u32 active;
    u8 data[0x80];
} PoolEntry;

typedef struct {
    u8 pad0[4];
    PoolEntry *entries;
    u8 pad8[0x44];
    u32 count;
} DmePool;

typedef void (*LobbyEventCallback)(void *, void *);

#endif
