#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0019C970();
extern void func_0019C2C0(void);
extern s32 func_0014AB38(s32 *id, s32 (*receive)(void *connection, s32 index, s32 client, void *payload));
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad00[4];
    void *connection;
    u8 pad08[0x120 - 8];
    s32 state;
    u8 pad124[0x168 - 0x124];
    u8 host;
    u8 pad169[3];
    s32 hostClient;
    u8 pad170[8];
    u8 voicePending;
} VoiceNetwork;

typedef struct {
    u8 pad00[0x19e];
    u8 talking;
} VoiceSettings;

typedef struct {
    u8 frame[6][320];
} VoiceBlock;

typedef struct {
    s32 codec;
    s32 client;
    u8 *data;
    u32 size;
    u32 consumed;
} ReceivedVoice;

typedef struct {
    s32 codec;
    void *data;
    s32 capacity;
    s32 size;
} OutgoingVoice;

typedef struct {
    s32 field00;
    s32 enabled;
    s32 mode;
    s32 field0c;
    s32 field10;
    s32 inputChannels;
    s32 inputBits;
    s32 inputRate;
    s32 outputChannels;
    s32 outputBits;
    s32 outputRate;
    void (*send)(OutgoingVoice *);
    s32 field30;
    void (*receive)(ReceivedVoice *);
} VoiceConfig;

typedef struct {
    u8 data[320];
} VoiceFrame;

typedef struct {
    s32 state;
    s32 received;
    s32 codec;
    s32 client;
    s32 duration;
    s32 stream;
} VoiceState;

extern VoiceNetwork D_001A5CD0;
extern VoiceBlock D_0023E6E0;
extern VoiceState D_00240580[] __attribute__((section(".sdata")));
/* The suffixed externs are the gp-relative accesses to the same words. */
extern s32 D_00240580_0019C2C0;
extern s32 D_00240644[] __attribute__((section(".sdata")));
extern s32 D_00240660[8];
extern s32 D_00240680[8];
/* Linker symbol for the first byte of the outgoing voice buffer. */
extern u8 D_002406A8;
extern s32 D_002406C8[] __attribute__((section(".sdata")));
extern s32 D_002406D8[] __attribute__((section(".sdata")));
extern s32 D_002406D8_0019C2C0;
extern VoiceSettings *D_00241640;
/* Updated by the vblank interrupt in func_0019BC10. */
extern volatile s32 D_00241700[] __attribute__((section(".sdata")));
extern volatile s32 D_00241704[] __attribute__((section(".sdata")));
extern s32 D_00241748;
extern s32 D_0024174C;
extern s32 D_00241750;
extern s32 D_00241754;
extern s32 D_00241788;
extern s32 D_0024178C;
extern s32 D_00241790;
extern u8 D_00241794;
extern s32 D_00241798;
extern s32 D_0024179C;
extern s16 D_002417A0;

extern void *func_0011D380(void *dst, const void *src, u32 size);
extern void func_0014AD08(s32 kind, void *connection, s32 client, s32 channel, s32 size, void *payload);
extern s32 func_0014AFD0(s32 *time);
extern void func_0014B0A0(VoiceConfig *config);
extern s32 func_0014B2E8(void *connection, s32 stream, s32 *status);
extern s32 func_0014B368(void *connection, s32 codec);
extern s32 func_0014B3D8(void *connection, s32 *status);
extern s32 func_0019B8B0(void);
extern s32 func_0019B910(void);
extern s32 func_0019B928(s32 *started);
extern s32 func_0019BA98(void *data, s32 size);
extern s32 func_0019BAF0(void *data, s32 size);
extern VoiceBlock *func_0019BD50(void);
extern VoiceFrame *func_0019BD90(void);
extern void func_0019C148(void);
extern s32 func_0019CEB0(s32 encoder, VoiceFrame *frame, u8 *dst, s16 *active);
extern s32 func_0019CF70(void);
extern s32 func_0019CFD0(s32 decoder, u8 *frame);
extern s32 func_0019D248(s32 decoder, u8 *data);
extern s32 func_0019D3A8(void);
extern s32 func_0019D420(s32 decoder);
extern void func_0019D490(void);

/* localdecomp:start func_0019C2C0 */
void func_0019C2C0(void) {
    s32 active;
    s32 i;

    D_00240580[0].received = 0;
    D_00241748++;
    func_0019B8B0();
    func_0014B2E8(D_001A5CD0.connection, D_00240580[0].stream, D_002406C8);
    func_0014B3D8(D_001A5CD0.connection, D_002406D8);
    if (!D_00241788) {
        func_0019B928(&D_00241788);
    }
    if (D_0024174C && D_00241788 && func_0019B910()) {
        active = 1;
    } else {
        active = 0;
    }

    if (!D_00241794 && active) {
        if (!D_00240580_0019C2C0 && D_002406D8_0019C2C0 == 1 && func_0019B910()) {
            D_00240580_0019C2C0 = 2;
        }
    } else if (D_00241794 && active) {
        if (D_00241788 == 1 && D_00240580_0019C2C0 == 2) {
            func_0014AFD0(&D_0024178C);
            D_00240580_0019C2C0 = 1;
        }
    } else if (D_00241794 && !active) {
        if (D_00240580[0].state == 1) {
            func_0014B368(D_001A5CD0.connection, D_00240580[0].codec);
            D_00240580[0].duration = 0;
            D_00240580_0019C2C0 = 0;
            D_0024178C = 0;
        } else if (D_00240580[0].state == 2) {
            D_00240580_0019C2C0 = 0;
            D_00240580[0].duration = 0;
            D_0024178C = 0;
        }
    } else if (D_00240580_0019C2C0) {
        D_00240580[0].state = 0;
        D_00240580[0].duration = 0;
        D_0024178C = 0;
    }

    func_0014AFD0(&D_00241790);
    if (D_00241748 % 30 == 0 && D_00240580[0].state == 1) {
        D_00240580[0].duration++;
    }
    D_00241794 = active;

    if (D_00241798 != D_00241704[0] && D_00241700[0] < 120000 && func_0019CF70()) {
        s32 remaining;
        u8 *frame = D_0023E6E0.frame[6 - D_00241750];

        D_00241798 = D_00241704[0];
        /* Decode one 320-byte frame per update and queue six at a time. */
        remaining = 1;
        while (remaining) {
            remaining--;
            func_0019CFD0(D_00241754, frame);
            if (--D_00241750 == 0) {
                goto queueBlock;
            }
        }
        goto voiceReady;
    queueBlock:
        {
            VoiceBlock *block = func_0019BD50();
            if (block) {
                *block = D_0023E6E0;
                D_00241750 = 6;
            }
        }
    voiceReady:
        D_001A5CD0.voicePending = 1;
    }

    func_0019D490();
    for (i = 0; i < 8; i++) {
        if (D_00240660[i] != -1 && func_0019D420(D_00240660[i]) == 1) {
            D_00240660[i] = -1;
        }
    }
    func_0019C148();

    /* Publish the talking flag once every 60 vblanks. */
    if (D_00241704[0] % 60 == 0) {
        s32 talking = func_0019B910();

        if (D_001A5CD0.host) {
            if (D_00241640) {
                s32 mask = 1 << D_001A5CD0.hostClient;

                if (talking) {
                    D_00241640->talking |= mask;
                } else {
                    D_00241640->talking &= ~mask;
                }
            }
        } else {
            s32 payload = talking;

            func_0014AD08(0x50, D_001A5CD0.connection, D_001A5CD0.hostClient,
                          D_00240644[0], sizeof(payload), &payload);
        }
    }
}
/* localdecomp:end func_0019C2C0 */

/* localdecomp:start func_0019C6E8 */
void func_0019C6E8(ReceivedVoice *packet) {
    u32 offset;
    u8 *data;
    s32 decoder;
    s32 i;

    /* PAL consumes the packet immediately when the stream is closed. */
    if (!func_0019B910()) {
        packet->consumed = packet->size;
        return;
    }
    if (!packet || !packet->size) {
        return;
    }

    if (packet->codec == 1) {
        offset = 0;
        data = packet->data;
        decoder = -1;
        if (D_00240680[packet->client]) {
            packet->consumed = packet->size;
            return;
        }

        /* An unassigned speaker needs a decoder from the shared pool. */
        if (D_00240660[packet->client] != decoder) {
            decoder = D_00240660[packet->client];
        } else {
            s32 available = func_0019D3A8();

            if (available != -1) {
                /* A recycled decoder can still be assigned to a previous speaker. */
                for (i = 0; i < 8; i++) {
                    if (D_00240660[i] == available) {
                        D_00240660[i] = -1;
                    }
                }
                D_00240660[packet->client] = available;
                decoder = D_00240660[packet->client];
            } else {
                packet->consumed = packet->size;
                return;
            }
        }
        while (offset < packet->size) {
            func_0019D248(decoder, data + offset);
            offset += 8;
        }
        packet->consumed = offset;
    } else {
        D_00240580[0].received = 1;
        packet->consumed = func_0019BAF0(packet->data, packet->size);
        D_00240580[0].client = packet->client;
    }
}
/* localdecomp:end func_0019C6E8 */

/* localdecomp:start func_0019C870 */
void func_0019C870(OutgoingVoice *packet) {
    void *dst;
    VoiceFrame *frame;
    s32 bytes;

    if (!packet || D_001A5CD0.state < 10) {
        return;
    }
    packet->size = 0;
    packet->codec = D_00240580[0].codec;
    if (packet->codec == 1) {
        dst = packet->data;
        frame = func_0019BD90();
        if (frame) {
            bytes = func_0019CEB0(D_00241754, frame, &D_002406A8 + D_0024179C, &D_002417A0);
            D_0024174C = D_002417A0;
            if (D_0024174C) {
                D_0024179C += bytes;
            }
        }
        if (D_0024179C < 32) {
            D_001A5CD0.voicePending = 1;
            return;
        }
        func_0011D380(dst, &D_002406A8, D_0024179C);
        packet->size = D_0024179C;
        D_001A5CD0.voicePending = 1;
        D_0024179C = 0;
    } else {
        packet->size = func_0019BA98(packet->data, packet->capacity);
    }
}
/* localdecomp:end func_0019C870 */

/* localdecomp:start func_0019C970 */
void func_0019C970(VoiceConfig *config) {
    func_0014B0A0(config);
    config->field0c = 4;
    config->mode = 3;
    config->receive = func_0019C6E8;
    config->send = func_0019C870;
    config->field10 = 1;
    config->enabled = 1;
    config->inputChannels = 1;
    config->inputBits = 16;
    config->inputRate = 8000;
    config->outputChannels = 1;
    config->outputBits = 16;
    config->outputRate = 8000;
}
/* localdecomp:end func_0019C970 */
