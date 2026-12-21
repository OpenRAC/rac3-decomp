# Multiplayer documentation

Follow the [repository guide](../AGENTS.md) and the
[source move procedure](build/targets.md#moving-multiplayer-sources).

When documenting a PAL multiplayer function, link its current
`src/mp_core/<subsystem>/<file>.c` file and give the function name or address.
Find the file in [link order](../config/mp_core/src_files.txt). Check its section
when looking up an address near the gap between `core.text` and `.text`.
The last component of a progress unit can be a historical address or a library name.
Use the report's `metadata.source_path` for links. The native NTSC-U files in
`src/us/mp_core/` have their own names and addresses.
