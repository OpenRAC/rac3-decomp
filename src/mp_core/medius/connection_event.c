#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    void *connection;
    s32 mode;
} LobbyEvent;

extern void *medius_connection;
extern s16 medius_restore_channel_filter;
extern void medius_restore_filter(void *);
extern LobbyEventCallback medius_connection_listener(void);
extern void *medius_connection_context(void);

/* localdecomp:start medius_connection_event */
/* medius_connection_event: Save the connection from event, restore the channel filter on a
 * successful reconnect and notify the registered listener. */
void medius_connection_event(LobbyEvent *event) {
    if (event->mode == 1) {
        medius_connection = event->connection;
        if (medius_restore_channel_filter == 1) {
            medius_restore_filter(medius_connection);
        }
    } else {
        medius_connection = event->connection;
    }

    if (medius_connection_listener() != 0) {
        medius_connection_listener()(medius_connection, medius_connection_context());
    }
}
/* localdecomp:end medius_connection_event */

extern LobbyEventCallback medius_on_connection;
extern void *medius_on_connection_context;

/* localdecomp:start medius_set_connection_listener */
/* medius_set_connection_listener: Store callback and context for a lobby connection event. */
void medius_set_connection_listener(LobbyEventCallback callback, void *context) {
    medius_on_connection = callback;
    medius_on_connection_context = context;
}
/* localdecomp:end medius_set_connection_listener */

/* localdecomp:start medius_connection_listener */
/* medius_connection_listener: Return the callback waiting for a lobby connection. */
LobbyEventCallback medius_connection_listener(void) {
    return medius_on_connection;
}
/* localdecomp:end medius_connection_listener */

/* localdecomp:start medius_connection_context */
/* medius_connection_context: Return the user context saved with the connection callback. */
void *medius_connection_context(void) {
    return medius_on_connection_context;
}
/* localdecomp:end medius_connection_context */

/* localdecomp:start medius_clear_connection_listener */
/* medius_clear_connection_listener: Drop the connection callback and its context after a failed
 * attempt. */
void medius_clear_connection_listener(void) {
    medius_on_connection = 0;
    medius_on_connection_context = 0;
}
/* localdecomp:end medius_clear_connection_listener */
