#include "common.h"

/* localdecomp:start func_L40_0041B6B8 */
extern void *func_L39_0066DCC8(void *a, s32 b, s32 c);
extern void func_L39_00662AA0(void *a, void *b, s32 n);

/* crank_event_send_progress: sends the crank's progress event (kind 0): the progress float, a value word, the owner slot (pVar +0x50) and a type byte.
 * @param crank the crank moby */
void func_L40_0041B6B8(void *crank, s32 kind, s32 value, f32 progress) {
    u8 c[16];
    struct {
        f32 progress;
        s32 i;
        s32 p;
    } buf;
    void *crank_vars = *(void **)((u8 *)crank + 104);
    void *event = func_L39_0066DCC8(crank, 0, 0);
    buf.progress = progress;
    func_L39_00662AA0(event, &buf.progress, 4);
    buf.i = value;
    func_L39_00662AA0(event, &buf.i, 4);
    buf.p = *(s32 *)((u8 *)crank_vars + 80);
    func_L39_00662AA0(event, &buf.p, 4);
    c[0] = kind;
    func_L39_00662AA0(event, c, 1);
}
/* localdecomp:end func_L40_0041B6B8 */

/* localdecomp:start func_L40_0041B770 */
extern s32 D_001A5DF8[];

/* crank_event_send_grab: sends the crank's grab event (kind 1): the player slot taking it (-1 to let go; then with a 250-tick delay) and the current net time.
 * @param crank the crank moby
 * @param player_slot the grabbing player's slot, or -1 */
void func_L40_0041B770(void *crank, s32 player_slot) {
    s32 buf[2];
    void *event;
    if (player_slot == -1) {
        event = ((void *(*)(void *, s32, s32, s32))func_L39_0066DCC8)(crank, 1, 0, 250);
    } else {
        event = ((void *(*)(void *, s32, s32, s32))func_L39_0066DCC8)(crank, 1, 0, -1);
    }
    buf[0] = player_slot;
    func_L39_00662AA0(event, &buf[0], 4);
    buf[1] = D_001A5DF8[0];
    func_L39_00662AA0(event, &buf[1], 4);
}
/* localdecomp:end func_L40_0041B770 */
