#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

extern void *mp_lobby_context_us;
extern void net_set_request_status_us(s32);
extern s32 net_get_request_status_us(void);
void *mp_strcpy_us(void *, void *);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
extern void *mp_strcpy_us(void *, void *);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void net_set_world_id_us(s32);
void net_set_world_reporting_us(s32);

/* localdecomp:start func_L39_006D1928 */
typedef struct S_6D40B0_G {
    u8 pad0[0x10];
    s32 error;
    s32 first_error;
    u8 pad18[0x38];
    void *connection;
} S_6D40B0_G;
__asm__(".extern D_L39_0024D860, 16");
extern void net_leave_session_us(void);
extern void net_set_world_reporting_us(s32);
extern void net_set_world_id_us(s32);
extern s32 medius_send_presence_update_us(void *);

/* Opens the named item in mode 2 then mode 1 through the IO calls; on a failure of either it sets
 * two state fields to 4 and returns 0, else returns 1. */
s32 mp_game_leave_us(void) {
    S_6D40B0_G *g = mp_lobby_context_us;
    void *name = g->connection;
    s32 r = 1;
    struct { u8 pad[0x14]; s32 mode; } l;

    net_leave_session_us();
    net_set_world_reporting_us(0);
    net_set_world_id_us(-1);
    mp_strcpy_us(&l, name);
    l.mode = 2;
    net_set_request_status_us(medius_send_presence_update_us(&l));
    if (net_get_request_status_us() != 0) {
        g->error = 4;
        if (g->first_error == 0) {
            g->first_error = 4;
        }
        r = 0;
    }
    l.mode = 1;
    net_set_request_status_us(medius_send_presence_update_us(&l));
    if (net_get_request_status_us() != 0) {
        g->error = 4;
        if (g->first_error == 0) {
            g->first_error = 4;
        }
        r = 0;
    }
    return r;
}
/* localdecomp:end func_L39_006D1928 */
