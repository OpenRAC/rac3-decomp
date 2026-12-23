# Source layout

Keep each existing translation unit, section, link position and flag line. Start at
src/boot_elf/core/<library>, src/boot_elf/text/<system>, src/frontbin/<system>,
src/i5bootn/<library> or src/mp_core/<subsystem>. Use libc, kernel, gs, sif,
cdvd, mpeg, mc, pad, sound, startup and libgcc for resident libraries.
Levels use src/levels/shared/<system> or src/levels/NN_planet/<system>. Small
levels may keep files directly under the planet. Mirror these paths under
src/us for native code. Several native files can implement parts of one PAL file.
Use the native function's role when possible. Prefer 10 to 150 files per folder.

Use snake_case names from the routine or group the file contains. Drop compiler
suffixes. Keep an address when the behavior is unclear. Look up the original path
and first key in config/file_names.tsv. File moves preserve ByteMatch history
through config/unit_aliases.tsv for executables and existing level groups.

## Identifiers

Keep real identifiers in mp_core. Its program scope and tools/rename.py
--address-view cover C, assembly and external readers. Keep address symbols in
other programs with config/names.tsv as the lookup table. Two front ends reuse
addresses, level_tree places one catalogue function in many images, and native
joins, DNAS and the port parse the keys. A single reverse lookup would lose
program or placement information. Never include the reference header in C.
Local types and fields may use real names with evidence specific to their file.
Shared definitions live under include/structs or include/enums.
# Game and level systems

* render draws geometry and builds graphics packets.
* hero controls the player and movement.
* moby manages world objects and their callbacks.
* camera tracks viewpoints and projections.
* audio plays sounds and music.
* movie handles movies and cutscenes.
* ui draws menus, maps and the HUD.
* system starts the game and handles memory, input and IO.
* gameplay handles level rules, triggers and events.
* math provides scalar, vector and matrix operations.
* weapons handles weapons, shots and targeting.
* enemies controls hostile actors and bosses.
* vehicles controls vehicles and racing.
* effects draws transient visual effects.
* particles emits and updates particles.
* collision tests surfaces, bounds and hits.
* save handles persistent state and memory cards.
* text formats and displays strings and fonts.
* animation poses characters and plays animations.
* network handles connections and multiplayer messages.
