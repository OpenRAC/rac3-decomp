#include "structs/mp_dme.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 net_reset_voice_settings(s32 *);
extern s32 net_start_dme(void);
extern s32 net_register_handlers(void);
/* --- end of declarations from other files --- */

typedef struct {
    u8 status;
    u8 second;
    u8 minute;
    u8 hour;
    u8 pad04;
    u8 day;
    u8 month;
    u8 year;
} DmeClock;

extern u8 net_server_name_switch[];
extern void func_0014BCF8(void);
extern void rt_register_message_client(void);
extern void dme_register_peer_services(void);
extern void rt_register_client(void);
extern void dme_register_session_api(void);
extern void rt_register_sockets(void);
extern void dme_stream_startup(void);
extern void *mp_dme_alloc(s32 size);
extern void mp_dme_free(void *block);
extern s32 dme_set_allocator(DmeAllocate allocate, DmeFree release);
extern void *func_0011D534(void *dst, s32 fill, u32 size);
extern s32 dme_default_config(DmeConfig *config);
extern void medius_copy_server_names(char *name, char *domain);
extern s32 sce_cd_read_clock(DmeClock *clock);
extern void func_0019D500(u32 seed);
extern s32 func_0019D510(void);
extern s32 medius_get_application_id(void);
extern void net_save_incoming_message(IncomingMessage *message);
extern s32 dme_initialize(DmeConfig *config, DmeInitResult *status);
extern void dme_set_buffer_sizes(s32 sendSize, s32 receiveSize);

/* localdecomp:start net_start_dme */
/* net_start_dme: Initialize transport and stream services, install the allocator hooks and
 * configure the server and receive callback. Return 1 on startup failure or 0 after setting both
 * buffer sizes. */
s32 net_start_dme(void) {
    DmeConfig config;
    DmeInitResult initResult;
    char serverName[64];
    char domain[64];
    DmeClock clock;
    s32 port;

    func_0014BCF8();
    rt_register_message_client();
    dme_register_peer_services();
    rt_register_client();
    dme_register_session_api();
    rt_register_sockets();
    dme_stream_startup();
    dme_set_allocator(mp_dme_alloc, mp_dme_free);

    func_0011D534(&config, 0, sizeof(config));
    func_0011D534(&initResult, 0, sizeof(initResult));
    dme_default_config(&config);
    medius_copy_server_names(serverName, domain);
    sce_cd_read_clock(&clock);
    /* Mix the EE timer 1 count with the calendar clock. */
    func_0019D500(((u32)clock.second << 24 | (u32)clock.minute << 16 |
                  (u32)clock.hour << 8 | clock.day) ^ *(volatile u32 *)0x10000800);
    /* Use a different range from the later connection attempt. */
    port = 6000 + func_0019D510() % 500;
    config.address = medius_get_application_id();
    config.port = port;
    config.alias = config.name = net_server_name_switch[0] ? serverName : 0;
    config.callback = net_save_incoming_message;
    if (dme_initialize(&config, &initResult)) {
        return 1;
    }
    dme_set_buffer_sizes(0x2000, 0x2000);
    return 0;
}
/* localdecomp:end net_start_dme */

extern s32 net_register_app_channels(void);
extern s32 net_register_objects(void);

/* localdecomp:start net_register_handlers */
/* net_register_handlers: Register the application channels before the replicated object types.
 * Return the first failure status or 0. */
s32 net_register_handlers(void) {
    s32 status = net_register_app_channels();

    if (status != 0) {
        return status;
    }
    return net_register_objects();
}
/* localdecomp:end net_register_handlers */

/* localdecomp:start net_reset_voice_settings */
/* net_reset_voice_settings: Initialize the ten words in settings. Set word 2 to one and the rest
 * to zero. Return 1 for null or 0 on success. */
s32 net_reset_voice_settings(s32 *settings) {
    if (settings == 0) {
        return 1;
    }
    settings[2] = 1;
    settings[0] = 0;
    settings[1] = 0;
    settings[3] = 0;
    settings[4] = 0;
    settings[5] = 0;
    settings[7] = 0;
    settings[8] = 0;
    settings[9] = 0;
    settings[6] = 0;
    return 0;
}
/* localdecomp:end net_reset_voice_settings */

LINKER_REMNANT("asm/mp_core/remnants", func_00198860);

extern s32 net_app_channel_0[] __attribute__((section(".sdata")));
extern s32 net_app_channel_1[] __attribute__((section(".sdata")));
extern s32 net_app_channel_2[] __attribute__((section(".sdata")));
extern s32 net_app_channel_3[] __attribute__((section(".sdata")));
extern s32 net_app_channel_4[] __attribute__((section(".sdata")));
extern s32 net_app_channel_5[] __attribute__((section(".sdata")));
extern s32 net_app_channel_6[] __attribute__((section(".sdata")));
extern s32 net_app_channel_7[] __attribute__((section(".sdata")));
extern s32 net_app_channel_8[] __attribute__((section(".sdata")));
extern s32 net_app_channel_9[] __attribute__((section(".sdata")));
extern s32 net_app_channel_10[] __attribute__((section(".sdata")));
extern s32 net_app_channel_11[] __attribute__((section(".sdata")));
extern s32 net_app_channel_12[] __attribute__((section(".sdata")));
extern s32 net_app_channel_13[] __attribute__((section(".sdata")));
extern s32 net_app_channel_14[] __attribute__((section(".sdata")));
extern s32 net_app_channel_15[] __attribute__((section(".sdata")));

extern s32 net_channel_recv_0(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_1(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_2(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_3(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_4(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_5(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_6(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_7(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_8(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_9(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_10(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_11(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_12(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_13(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_14(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_15(void *connection, s32 index, s32 client, void *payload);
extern s32 dme_register_app_handler(s32 *id, s32 (*receive)(void *connection, s32 index, s32 client, void *payload));

/* localdecomp:start net_register_app_channels */
/* net_register_app_channels: Register the receive wrappers in order for channels 0 through 15.
 * Return 1 on the first error or 0 when all succeed. */
s32 net_register_app_channels(void) {
    s32 result;

    if (dme_register_app_handler(net_app_channel_0, net_channel_recv_0)) {
        result = 1;
        goto done;
    }
    if (dme_register_app_handler(net_app_channel_1, net_channel_recv_1)) {
        result = 1;
        goto done;
    }
    if (dme_register_app_handler(net_app_channel_2, net_channel_recv_2)) {
        result = 1;
        goto done;
    }
    if (dme_register_app_handler(net_app_channel_3, net_channel_recv_3)) {
        result = 1;
        goto done;
    }
    if (dme_register_app_handler(net_app_channel_4, net_channel_recv_4)) {
        result = 1;
        goto done;
    }
    if (dme_register_app_handler(net_app_channel_5, net_channel_recv_5)) {
        result = 1;
        goto done;
    }
    if (dme_register_app_handler(net_app_channel_6, net_channel_recv_6)) {
        result = 1;
        goto done;
    }
    if (dme_register_app_handler(net_app_channel_7, net_channel_recv_7)) {
        result = 1;
        goto done;
    }
    if (dme_register_app_handler(net_app_channel_8, net_channel_recv_8)) {
        result = 1;
        goto done;
    }
    if (dme_register_app_handler(net_app_channel_9, net_channel_recv_9)) {
        result = 1;
        goto done;
    }
    if (dme_register_app_handler(net_app_channel_10, net_channel_recv_10)) {
        result = 1;
        goto done;
    }
    if (dme_register_app_handler(net_app_channel_11, net_channel_recv_11)) {
        result = 1;
        goto done;
    }
    if (dme_register_app_handler(net_app_channel_12, net_channel_recv_12)) {
        result = 1;
        goto done;
    }
    if (dme_register_app_handler(net_app_channel_13, net_channel_recv_13)) {
        result = 1;
        goto done;
    }
    if (dme_register_app_handler(net_app_channel_14, net_channel_recv_14)) {
        result = 1;
        goto done;
    }
    result = dme_register_app_handler(net_app_channel_15, net_channel_recv_15) != 0;
done:
    return result;
}
/* localdecomp:end net_register_app_channels */
