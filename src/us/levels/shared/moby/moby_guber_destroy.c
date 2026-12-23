#include "common.h"
#include "names/us/levels/shared.h"

typedef struct {
    s32 identifier;
    u8 reserved4[0x2D];
    u8 active;
    u8 reserved32[6];
    void *head;
} State_L40_0053CE30;

typedef struct {
    u8 reserved[0x90];
    State_L40_0053CE30 *state;
} Actor_L40_0053CE30;

typedef struct {
    s32 result;
} Output_L40_0053CE30;

extern s32 net_time_us __attribute__((section(".data")));
extern s32 moby_guber_kind(Actor_L40_0053CE30 *);
extern Output_L40_0053CE30 *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, s32, s32, s32, Output_L40_0053CE30 *);
extern void *net_msg_recv_free(void *, void **);
extern void target_registry_remove(s32);
/* This eight-byte callee has several catalogue names across level copies. */
extern void func_L40_0053CBE0(void);

/* localdecomp:start func_L40_0053CE30 */
/* Shuts down an actor: when `moby_guber_kind` says so, allocates an output and stores the result of
 * `net_msg_header_us` there, then frees its linked list, clears its active flag and runs two cleanup
 * calls. */
void moby_guber_destroy_us(Actor_L40_0053CE30 *actor) {
    State_L40_0053CE30 *state = actor->state;
    s32 identifier = state->identifier;
    if (moby_guber_kind(actor) != 0) {
        Output_L40_0053CE30 *output = net_msg_alloc();
        if (output == 0) {
            return;
        }
        output->result = net_msg_header_us(2, identifier,
                                            net_time_us,
                                            identifier, output);
    }
    if (state != 0) {
        void *current = state->head;
        while (current != 0) {
            current = net_msg_recv_free(current, &state->head);
        }
        state->active = 0;
    }
    target_registry_remove(identifier);
    func_L40_0053CBE0();
}
/* localdecomp:end func_L40_0053CE30 */
