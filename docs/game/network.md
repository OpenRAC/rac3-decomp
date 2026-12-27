# The multiplayer game

Levels 39 to 53 (55 on the NTSC-U disc) are another program than the story levels: they run on the multiplayer core
(`src/mp_core/`), with their own hero, weapons and menus. Level 39 is the menu, the others are maps
([the maps](levels/39_multiplayer_menu.md#the-maps)).

## Layers

| Layer | Where | What it does |
|---|---|---|
| sockets | `mp_core/net`, `mp_core/upnp` | the network adaptor, its settings, addresses, opening ports |
| RT | `mp_core/rt`, level 39 | the messages between a console and the servers, and their encryption |
| Medius | `mp_core/medius`, level 39 | the lobby: accounts, buddies, clans, ladders, games |
| DME | `mp_core/dme` | the connection between the consoles of a game, and the objects that they share |
| peer, voice | `mp_core/peer`, `mp_core/voice` | speech over the headset: packing, sending, mixing |
| gubers | `shared/network` | the objects of the game that all consoles know |

## Gubers

A guber is the network side of a thing ([`guber.h`](../../include/structs/guber.h)). It has a number that is the same on
all consoles (`guber_make_uid`: who made it, its type, its age, its place in the table), and one console owns it. The owner
runs the thinking. The others get events and copies of its state.

| Type | What |
|---|---|
| 0 | a player |
| 2 | a unit: Rangers, Shock Droids, Ball Bots |
| 3 | a vehicle |
| 7 | a placed moby: turrets, nodes, bases |

An **event** goes to all consoles with a time, so that they do the same thing at the same moment
(`moby_guber_event_new`, `net_msg_*`). When a console leaves, another takes over what it owned (`net_client_is_heir`).

Shots are not copied one by one. A shot event says who fired what at whom, and each console flies its own shot
(`shot_event_send`, `shot_event_replay`).

## A match

`mp_match_controller_update` takes the time and the rules from the settings, and `mp_l39_match_update` runs each frame of
the match: it waits for the players, counts, and ends it. Siege has nodes to capture (`node_update`, `crank_update`), bases
with parts that can be destroyed (`base_structure_update`) and units that fight. In Capture the Flag `ctf_flag_update` runs
the flags. In Deathmatch only the players count.

## Against cheating

Health, ammo and other values are scrambled in memory ([protected-values.md](protected-values.md)). `check_moby_update`
compares sums of the settings of the consoles, and part of the online code on the disc is encrypted
([dnas.md](../build/dnas.md)).

## Split screen

Up to four players can use one console. Each has a local hero, a view, a HUD and a pad. Functions take the number of the
view, and names of functions for this end in `_mp`.

## Code

See [network](code/network.md) for the shared part, [level 39](levels/39_multiplayer_menu.md) for the menu and
[mp_core](code/mp_core.md) for the core.
