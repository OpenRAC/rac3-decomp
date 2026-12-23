#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/guber_event_find.h"

typedef struct GuberEvent { u32 w0; s32 w4; s32 w8; u8 p0[0x49]; u8 b55; u8 p1x; struct GuberEvent *next; } GuberEvent;
typedef struct N_65FE10 { u8 pad[0x58]; struct N_65FE10 *next; } N_65FE10;
typedef void (*Fn_6600D8)(void *, void *);
typedef struct {
    u32 pad0 : 4;
    u32 cap : 6;
    u32 pad1 : 22;
} GuberEventHeader;

/* localdecomp:start func_L39_00662678 */
extern GuberEvent *guber_event_active_list;
/* Returns the first active event of the given type for the guber whose id is at key, or 0. A
   nonzero flag restricts the search to events still waiting to be sent. */
GuberEvent *guber_event_find(s32 *guber_id, u32 type, s32 unsent_only) {
    GuberEvent *event;
    s32 id = *guber_id;
    for (event = guber_event_active_list; event != 0; event = event->next) {
        if (event->w8 == id && (event->w0 & 0xF) == type) {
            if (unsent_only == 0 || event->b55 != 0) {
                break;
            }
        }
    }
    return event;
}
/* localdecomp:end func_L39_00662678 */

/* localdecomp:start func_L39_006626C8 */
extern GuberEvent *guber_event_find_006626C8(s32 *key, u32 type, s32 flag);
/* Returns 1 if the guber has an active event of type b, else 0. */
s32 guber_event_exists_mp(void *guber_id, s32 type) {
    return ((s32 (*)(void *, s32, s32))guber_event_find_006626C8)(guber_id, type, 0) != 0;
}
/* localdecomp:end func_L39_006626C8 */

/* localdecomp:start func_L39_006626E8 */
extern void guber_event_free(u8 *a0);
extern GuberEvent *guber_event_active_list;
/* Unlinks the event from the active list and returns it to the free list. Does nothing if it is
   not active. */
void guber_event_remove(N_65FE10 *event) {
    N_65FE10 *prev = 0;
    N_65FE10 *node = (*(N_65FE10 * *)&guber_event_active_list);
    while (node) {
        if (node == event) {
            if (prev == 0) {
                (*(N_65FE10 * *)&guber_event_active_list) = event->next;
            } else {
                prev->next = event->next;
            }
            event->next = 0;
            ((void (*)(N_65FE10 *))guber_event_free)(event);
            break;
        }
        prev = node;
        node = node->next;
    }
}
/* localdecomp:end func_L39_006626E8 */

/* localdecomp:start func_L39_00662748 */
extern u8 mp_network_state_short[];
__asm__(".extern D_L39_0024D75C, 16");
extern s32 guber_client_index;
extern void guber_event_deliver(u8 *a0);

/* Retires every sent event whose run time has come: each one aimed at everyone or at this client
   is first delivered to its guber, then the record is freed. */
void guber_events_run_due(void) {
    GuberEvent *event = guber_event_active_list;
    GuberEvent *prev = 0;
    GuberEvent *due = 0;
    while (event) {
        u8 *net_state = mp_network_state_short;
        if (event->b55 == 0 && event->w4 + (s32)(event->w0 >> 13) <= *(s32 *)(net_state + 0x128)) {
            GuberEvent *next = event->next;
            if (prev == 0) {
                guber_event_active_list = next;
            } else {
                prev->next = next;
            }
            event->next = due;
            due = event;
            event = next;
        } else {
            prev = event;
            event = event->next;
        }
    }
    while (due) {
        event = due;
        if (*(s32 *)((u8 *)due + 0x50) == -1 || *(s32 *)((u8 *)due + 0x50) == guber_client_index) {
            guber_event_deliver((u8 *)due);
        }
        due = due->next;
        guber_event_free((u8 *)event);
    }
}
/* localdecomp:end func_L39_00662748 */

/* localdecomp:start func_L39_00662830 */
typedef struct S_00662830G { u8 pad0[4]; s32 f4; u8 pad8[0x120]; s32 f128; u8 pad12C[0x44]; s32 f170; u8 pad174[0x660]; u8 b7D4; } S_00662830G;
typedef struct N_00662830 { u8 pad0[0x4C]; s32 f4C; s32 f50; u8 pad54; u8 b55; u8 pad56[2]; struct N_00662830 *next; } N_00662830;
extern N_00662830 *guber_event_active_list_sda;
extern u8 mp_network_state_short[];
__asm__(".extern D_L39_0024D75C, 16");
extern s32 guber_client_index;
__asm__(".extern D_L39_002405D8, 16");
extern s32 guber_event_message_id;
extern u32 guber_event_size(u32 *);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/* Sends each unsent event whose send time has come to its target client, or skips the send when
   it targets this client, and marks it sent. */
void guber_events_send(void) {
    N_00662830 *event = guber_event_active_list_sda;
    while (event != 0) {
        if (event->b55 != 0 && ((S_00662830G *)mp_network_state_short)->f128 >= event->f4C) {
            if (event->f50 != guber_client_index && ((S_00662830G *)mp_network_state_short)->f170 == 0) {
                s32 client = ((S_00662830G *)mp_network_state_short)->b7D4 | 0x40;
                dme_send_app(client, ((S_00662830G *)mp_network_state_short)->f4, event->f50, guber_event_message_id, guber_event_size((u32 *)event), event);
            }
            event->b55 = 0;
        }
        event = event->next;
    }
}
/* localdecomp:end func_L39_00662830 */

/* localdecomp:start func_L39_006628F0 */
extern u8 mp_network_state_short[];
extern u8 *guber_event_alloc(void);
extern void copy_memory_aligned(void *dst, void *src, s32 n);
extern void guber_event_payload_noop(u8 *a0);

/* Receive handler for a guber event message: unless it came from this client, copies it into a
   new event with no target client. Returns the message's size in bytes. */
u32 guber_event_receive(s32 a0, s32 a1, s32 sender, u32 *message) {
    u8 *event;
    u8 *net_state = mp_network_state_short;
    u32 header;
    u32 size = ((*message >> 4) & 0x3f) + 12;

    if (*(s32 *)(net_state + 8) != sender) {
        event = guber_event_alloc();
        copy_memory_aligned(event, message, size);
        header = *(u32 *)event;
        *(s32 *)(event + 0x50) = -1;
        if (*(s32 *)(event + 4) + (s32)(header >> 13) - *(s32 *)(net_state + 0x128) < 0) {
            if (header & 0xFFFFE000) {
                guber_event_payload_noop(event);
            }
        }
    }
    return size;
}
/* localdecomp:end func_L39_006628F0 */

/* localdecomp:start func_L39_006629B0 */
extern u8 *guber_find(s32 a0);
/* Delivers an event to its guber: clears the payload read position, looks the guber up by id and
   calls its event method if it exists. */
void guber_event_deliver(u8 *event) {
    u8 *guber = guber_find(*(s32 *)(event + 8));
    event[84] = 0;
    if (guber) {
        (*(Fn_6600D8 *)(*(u8 **)(guber + 20) + 20))(guber, event);
    }
}
/* localdecomp:end func_L39_006629B0 */

/* localdecomp:start func_L39_006629F8 */
extern GuberEvent *guber_event_active_list;
extern u8 *guber_event_free_list;

/* Takes a record from the head of the free list, puts it at the head of the active list and
   returns it. */
u8 *guber_event_alloc(void) {
    u8 *event = guber_event_free_list;
    guber_event_free_list = *(u8 **)(event + 88);
    *(u8 **)(event + 88) = (*(u8 * *)&guber_event_active_list);
    (*(u8 * *)&guber_event_active_list) = event;
    return event;
}
/* localdecomp:end func_L39_006629F8 */

/* localdecomp:start func_L39_00662A18 */
extern void guber_event_clear(s32 *p);
extern u8 *guber_event_free_list;
/* Clears an event record and puts it back on the free list. The record must already be off the
   active list. */
void guber_event_free(u8 *event) {
    ((void (*)(void *))guber_event_clear)(event);
    *(void **)(event + 88) = (*(void * *)&guber_event_free_list);
    (*(void * *)&guber_event_free_list) = event;
}
/* localdecomp:end func_L39_00662A18 */

/* localdecomp:start func_L39_00662A48 */
extern void fill_words(void *, s32, s32);

/* Resets an event record: zeroes its header, fills the payload with 0xCD and sets the target
   client to -1. */
void guber_event_clear(s32 *event) {
    event[2] = 0;
    event[1] = 0;
    event[0] = 0;
    fill_words(&event[3], 0xCDCDCDCD, 64);
    event[19] = 0;
    ((u8 *)event)[84] = 0;
    event[20] = -1;
    ((u8 *)event)[85] = 0;
}
/* localdecomp:end func_L39_00662A48 */

/* localdecomp:start func_L39_00662AA0 */
extern void copy_memory_aligned(void *dst, void *src, s32 n);
/* Appends a2 bytes to the event's payload and grows the payload size in its header to match. */
void guber_event_write(u8 *event, void *data, s32 size) {
    copy_memory_aligned(event + 12 + event[84], data, size);
    event[84] += size;
    if (((GuberEventHeader *)event)->cap < (u32)event[84]) {
        ((GuberEventHeader *)event)->cap = event[84];
    }
}
/* localdecomp:end func_L39_00662AA0 */

/* localdecomp:start func_L39_00662B18 */
typedef struct Buf {
    char pad0[0x54];
    u8 used;
} Buf;

/* from rac4-decomp's func_0053CB20, renamed */
void guber_event_read(Buf *b, void *a, s32 n) {
    copy_memory_aligned(a, (s32)((char *)b + (b->used + 0xC)), n);
    b->used = b->used + n;
}
/* localdecomp:end func_L39_00662B18 */

/* localdecomp:start func_L39_00662B68 */
typedef struct {
    u32 f0;
    u32 f4;
    char p8[0x44];
    u32 f4C;
} S_662B68_A;
typedef struct {
    u8 pad[0x128];
    u32 tick;
} S_662B68_P;
extern S_662B68_P mp_network_state;

/* from rac4-decomp's func_0053CB70 */
void guber_event_set_times(S_662B68_A *a, s32 b, s32 c)
{
    u32 p = mp_network_state.tick;
    a->f4 = p;
    if (c > 0)
        a->f0 = (a->f0 & 0x1fff) |
                ((mp_network_state.tick + b + c - p) << 13);
    else
        a->f0 &= 0x1fff;
    a->f4C = mp_network_state.tick + b;
}
/* localdecomp:end func_L39_00662B68 */

/* localdecomp:start func_L39_00662BC8 */
/* Returns the event's size as sent: the payload size from its header plus the 12 header bytes. */
u32 guber_event_size(u32 *event) {
    return ((*event >> 4) & 0x3f) + 12;
}
/* localdecomp:end func_L39_00662BC8 */

/* localdecomp:start func_L39_00662BE0 */
/* Counts through the event's payload size, at most 16, in an empty loop and changes nothing.
   Probably what is left of debug output. */
void guber_event_payload_noop(u8 *event) {
    u32 header = *(u32 *)event;
    u32 count;
    s32 i;
    if (header & 0x3F0) {
        count = header >> 4;
        count &= 0x3F;
        if (count > 16) {
            count = 16;
        }
        for (i = 0; i < (s32)count; i++) {
        }
    }
}
/* localdecomp:end func_L39_00662BE0 */

/* localdecomp:start func_L39_00662C30 */
extern void fill_words(void *, s32, s32);
extern void *hero_construct_base_mp(u8 *p);
extern u8 hero_remote_mp_vtable[];

/* Constructs a remote player's hero record: clears its 0x4DC0 bytes, runs the base constructor,
   installs the remote hero method table and points the camera and pad at storage inside the
   record. */
void hero_construct_remote_mp(u8 *ratchet) {
    u8 *pad;
    fill_words(ratchet, 0, 0x4DC0);
    hero_construct_base_mp(ratchet);
    pad = ratchet + 0x4760;
    *(u8 **)(ratchet + 0x14) = hero_remote_mp_vtable;
    *(u8 **)(ratchet + 0x2530) = ratchet + 0x4300;
    *(u8 **)(ratchet + 0x2534) = pad;
    pad[0x557] = 0xFF;
    *(s32 *)(ratchet + 0x24AC) = 0;
}
/* localdecomp:end func_L39_00662C30 */
