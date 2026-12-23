#include "common.h"

/* localdecomp:start func_L39_00662510 */
extern u8 D_L39_0047AA10[];
/* Base constructor shared by the hero records: installs the base method table and returns the
   record. */
void *func_L39_00662510(u8 *hero) {
    *(void **)(hero + 20) = D_L39_0047AA10;
    return hero;
}
/* localdecomp:end func_L39_00662510 */

/* localdecomp:start func_L39_00662528 */
typedef struct S_65FC50 S_65FC50;

struct S_65FC50 {
    u8 pad[88];
    S_65FC50 *next;
};

extern S_65FC50 D_L39_0030C400[];
extern S_65FC50 *D_L39_002461F0;
extern void func_L39_00662A48(S_65FC50 *);

/* Clears all 192 guber event records and chains them into the free list. */
void func_L39_00662528(void) {
    s32 i;

    for (i = 0; i < 192; i++) {
        func_L39_00662A48(&D_L39_0030C400[i]);
    }
    for (i = 190; i >= 0; i--) {
        D_L39_0030C400[i].next = &D_L39_0030C400[i + 1];
    }
    D_L39_002461F0 = D_L39_0030C400;
}
/* localdecomp:end func_L39_00662528 */

/* localdecomp:start func_L39_006625A8 */
typedef struct { unsigned a:4; unsigned b:6; unsigned c:3; unsigned rest:19; int pad; int f8; char pad2[68]; int f50; char f54; char f55; } Type1;
extern Type1 *func_L39_006629F8(void);
extern void func_L39_00662B68(Type1 *, int, int);
extern int D_001A5CD8[];

/* from rac4-decomp's func_0053C920 */
/* Takes a new event for the guber whose id is at arg0, of type arg1: marks it unsent with no
   target client, records the local client as sender and sets its send and run times from arg2
   and arg3. Returns the event. */
Type1 *func_L39_006625A8(int *arg0, int arg1, int arg2, int arg3) {
 Type1 *event = func_L39_006629F8();
 event->a = arg1;
 event->f8 = *arg0;
 event->b = 0;
 event->c = D_001A5CD8[0];
 event->f54 = 0;
 event->f50 = -1;
 event->f55 = 1;
 func_L39_00662B68(event, arg2, arg3);
 return event;
}
/* localdecomp:end func_L39_006625A8 */
