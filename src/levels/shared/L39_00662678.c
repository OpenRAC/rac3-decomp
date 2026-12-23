#include "common.h"

typedef struct N_65FDA0 { u32 w0; s32 w4; s32 w8; u8 p0[0x49]; u8 b55; u8 p1x; struct N_65FDA0 *next; } N_65FDA0;
typedef struct N_65FE10 { u8 pad[0x58]; struct N_65FE10 *next; } N_65FE10;
typedef void (*Fn_6600D8)(void *, void *);
typedef struct {
    u32 pad0 : 4;
    u32 cap : 6;
    u32 pad1 : 22;
} S_6601C8;

/* localdecomp:start func_L39_00662678 */
extern N_65FDA0 *D_L39_002461F4;
/* Returns the first active event of the given type for the guber whose id is at key, or 0. A
   nonzero flag restricts the search to events still waiting to be sent. */
N_65FDA0 *func_L39_00662678(s32 *guber_id, u32 type, s32 unsent_only) {
    N_65FDA0 *event;
    s32 id = *guber_id;
    for (event = D_L39_002461F4; event != 0; event = event->next) {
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
extern N_65FDA0 *func_L39_00662678_006626C8(s32 *key, u32 type, s32 flag);
/* Returns 1 if the guber has an active event of type b, else 0. */
s32 func_L39_006626C8(void *guber_id, s32 type) {
    return ((s32 (*)(void *, s32, s32))func_L39_00662678_006626C8)(guber_id, type, 0) != 0;
}
/* localdecomp:end func_L39_006626C8 */

/* localdecomp:start func_L39_006626E8 */
extern void func_L39_00662A18(u8 *a0);
extern N_65FDA0 *D_L39_002461F4;
/* Unlinks the event from the active list and returns it to the free list. Does nothing if it is
   not active. */
void func_L39_006626E8(N_65FE10 *event) {
    N_65FE10 *prev = 0;
    N_65FE10 *node = (*(N_65FE10 * *)&D_L39_002461F4);
    while (node) {
        if (node == event) {
            if (prev == 0) {
                (*(N_65FE10 * *)&D_L39_002461F4) = event->next;
            } else {
                prev->next = event->next;
            }
            event->next = 0;
            ((void (*)(N_65FE10 *))func_L39_00662A18)(event);
            break;
        }
        prev = node;
        node = node->next;
    }
}
/* localdecomp:end func_L39_006626E8 */

/* localdecomp:start func_L39_00662748 */
extern u8 D_1A5CD0[];
__asm__(".extern D_L39_0024D75C, 16");
extern s32 D_L39_0024D75C;
extern void func_L39_006629B0(u8 *a0);

/* Retires every sent event whose run time has come: each one aimed at everyone or at this client
   is first delivered to its guber, then the record is freed. */
void func_L39_00662748(void) {
    N_65FDA0 *event = D_L39_002461F4;
    N_65FDA0 *prev = 0;
    N_65FDA0 *due = 0;
    while (event) {
        u8 *net_state = D_1A5CD0;
        if (event->b55 == 0 && event->w4 + (s32)(event->w0 >> 13) <= *(s32 *)(net_state + 0x128)) {
            N_65FDA0 *next = event->next;
            if (prev == 0) {
                D_L39_002461F4 = next;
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
        if (*(s32 *)((u8 *)due + 0x50) == -1 || *(s32 *)((u8 *)due + 0x50) == D_L39_0024D75C) {
            func_L39_006629B0((u8 *)due);
        }
        due = due->next;
        func_L39_00662A18((u8 *)event);
    }
}
/* localdecomp:end func_L39_00662748 */

/* localdecomp:start func_L39_00662830 */
typedef struct S_00662830G { u8 pad0[4]; s32 f4; u8 pad8[0x120]; s32 f128; u8 pad12C[0x44]; s32 f170; u8 pad174[0x660]; u8 b7D4; } S_00662830G;
typedef struct N_00662830 { u8 pad0[0x4C]; s32 f4C; s32 f50; u8 pad54; u8 b55; u8 pad56[2]; struct N_00662830 *next; } N_00662830;
extern N_00662830 *D_001DAAE4_sda;
extern u8 D_1A5CD0[];
__asm__(".extern D_L39_0024D75C, 16");
extern s32 D_L39_0024D75C;
__asm__(".extern D_L39_002405D8, 16");
extern s32 D_L39_002405D8;
extern u32 func_L39_00662BC8(u32 *);
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);

/* Sends each unsent event whose send time has come to its target client, or skips the send when
   it targets this client, and marks it sent. */
void func_L39_00662830(void) {
    N_00662830 *event = D_001DAAE4_sda;
    while (event != 0) {
        if (event->b55 != 0 && ((S_00662830G *)D_1A5CD0)->f128 >= event->f4C) {
            if (event->f50 != D_L39_0024D75C && ((S_00662830G *)D_1A5CD0)->f170 == 0) {
                s32 client = ((S_00662830G *)D_1A5CD0)->b7D4 | 0x40;
                func_0014AD08(client, ((S_00662830G *)D_1A5CD0)->f4, event->f50, D_L39_002405D8, func_L39_00662BC8((u32 *)event), event);
            }
            event->b55 = 0;
        }
        event = event->next;
    }
}
/* localdecomp:end func_L39_00662830 */

/* localdecomp:start func_L39_006628F0 */
extern u8 D_1A5CD0[];
extern u8 *func_L39_006629F8(void);
extern void func_0038CC88(void *dst, void *src, s32 n);
extern void func_L39_00662BE0(u8 *a0);

/* Receive handler for a guber event message: unless it came from this client, copies it into a
   new event with no target client. Returns the message's size in bytes. */
u32 func_L39_006628F0(s32 a0, s32 a1, s32 sender, u32 *message) {
    u8 *event;
    u8 *net_state = D_1A5CD0;
    u32 header;
    u32 size = ((*message >> 4) & 0x3f) + 12;

    if (*(s32 *)(net_state + 8) != sender) {
        event = func_L39_006629F8();
        func_0038CC88(event, message, size);
        header = *(u32 *)event;
        *(s32 *)(event + 0x50) = -1;
        if (*(s32 *)(event + 4) + (s32)(header >> 13) - *(s32 *)(net_state + 0x128) < 0) {
            if (header & 0xFFFFE000) {
                func_L39_00662BE0(event);
            }
        }
    }
    return size;
}
/* localdecomp:end func_L39_006628F0 */

/* localdecomp:start func_L39_006629B0 */
extern u8 *func_L39_0061D1D8(s32 a0);
/* Delivers an event to its guber: clears the payload read position, looks the guber up by id and
   calls its event method if it exists. */
void func_L39_006629B0(u8 *event) {
    u8 *guber = func_L39_0061D1D8(*(s32 *)(event + 8));
    event[84] = 0;
    if (guber) {
        (*(Fn_6600D8 *)(*(u8 **)(guber + 20) + 20))(guber, event);
    }
}
/* localdecomp:end func_L39_006629B0 */

/* localdecomp:start func_L39_006629F8 */
extern N_65FDA0 *D_L39_002461F4;
extern u8 *D_L39_002461F0;

/* Takes a record from the head of the free list, puts it at the head of the active list and
   returns it. */
u8 *func_L39_006629F8(void) {
    u8 *event = D_L39_002461F0;
    D_L39_002461F0 = *(u8 **)(event + 88);
    *(u8 **)(event + 88) = (*(u8 * *)&D_L39_002461F4);
    (*(u8 * *)&D_L39_002461F4) = event;
    return event;
}
/* localdecomp:end func_L39_006629F8 */

/* localdecomp:start func_L39_00662A18 */
extern void func_L39_00662A48(s32 *p);
extern u8 *D_L39_002461F0;
/* Clears an event record and puts it back on the free list. The record must already be off the
   active list. */
void func_L39_00662A18(u8 *event) {
    ((void (*)(void *))func_L39_00662A48)(event);
    *(void **)(event + 88) = (*(void * *)&D_L39_002461F0);
    (*(void * *)&D_L39_002461F0) = event;
}
/* localdecomp:end func_L39_00662A18 */

/* localdecomp:start func_L39_00662A48 */
extern void func_0038CB78(void *, s32, s32);

/* Resets an event record: zeroes its header, fills the payload with 0xCD and sets the target
   client to -1. */
void func_L39_00662A48(s32 *event) {
    event[2] = 0;
    event[1] = 0;
    event[0] = 0;
    func_0038CB78(&event[3], 0xCDCDCDCD, 64);
    event[19] = 0;
    ((u8 *)event)[84] = 0;
    event[20] = -1;
    ((u8 *)event)[85] = 0;
}
/* localdecomp:end func_L39_00662A48 */

/* localdecomp:start func_L39_00662AA0 */
extern void func_0038CC88(void *dst, void *src, s32 n);
/* Appends a2 bytes to the event's payload and grows the payload size in its header to match. */
void func_L39_00662AA0(u8 *event, void *data, s32 size) {
    func_0038CC88(event + 12 + event[84], data, size);
    event[84] += size;
    if (((S_6601C8 *)event)->cap < (u32)event[84]) {
        ((S_6601C8 *)event)->cap = event[84];
    }
}
/* localdecomp:end func_L39_00662AA0 */

/* localdecomp:start func_L39_00662B18 */
typedef struct Buf {
    char pad0[0x54];
    u8 used;
} Buf;

/* from rac4-decomp's func_0053CB20, renamed */
void func_L39_00662B18(Buf *b, void *a, s32 n) {
    func_0038CC88(a, (s32)((char *)b + (b->used + 0xC)), n);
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
extern S_662B68_P D_001A5CD0;

/* from rac4-decomp's func_0053CB70 */
void func_L39_00662B68(S_662B68_A *a, s32 b, s32 c)
{
    u32 p = D_001A5CD0.tick;
    a->f4 = p;
    if (c > 0)
        a->f0 = (a->f0 & 0x1fff) |
                ((D_001A5CD0.tick + b + c - p) << 13);
    else
        a->f0 &= 0x1fff;
    a->f4C = D_001A5CD0.tick + b;
}
/* localdecomp:end func_L39_00662B68 */

/* localdecomp:start func_L39_00662BC8 */
/* Returns the event's size as sent: the payload size from its header plus the 12 header bytes. */
u32 func_L39_00662BC8(u32 *event) {
    return ((*event >> 4) & 0x3f) + 12;
}
/* localdecomp:end func_L39_00662BC8 */

/* localdecomp:start func_L39_00662BE0 */
/* Counts through the event's payload size, at most 16, in an empty loop and changes nothing.
   Probably what is left of debug output. */
void func_L39_00662BE0(u8 *event) {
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
extern void func_0038CB78(void *, s32, s32);
extern void *func_L39_00662510(u8 *p);
extern u8 D_L39_0047B338[];

/* Constructs a remote player's hero record: clears its 0x4DC0 bytes, runs the base constructor,
   installs the remote hero method table and points the camera and pad at storage inside the
   record. */
void func_L39_00662C30(u8 *hero) {
    u8 *pad;
    func_0038CB78(hero, 0, 0x4DC0);
    func_L39_00662510(hero);
    pad = hero + 0x4760;
    *(u8 **)(hero + 0x14) = D_L39_0047B338;
    *(u8 **)(hero + 0x2530) = hero + 0x4300;
    *(u8 **)(hero + 0x2534) = pad;
    pad[0x557] = 0xFF;
    *(s32 *)(hero + 0x24AC) = 0;
}
/* localdecomp:end func_L39_00662C30 */
