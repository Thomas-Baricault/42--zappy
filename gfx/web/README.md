# Zappy graphic client

The interface uses the native Ultralight host to connect to the Zappy server and
renders the received world with Three.js' CPU-based SVG renderer. The connection
handshake and graphic protocol are handled by the native host; the web UI consumes
the initial map snapshot and subsequent server events.

## Build and launch

From the repository root:

```sh
make -C gfx
./bin/gfx -p <port> [-H <hostname>]
```

The host defaults to `localhost` and the port to `7373`, matching the server.
The native client uses the project's `tbaricault::sockets` library. It performs
the `BIENVENUE` / `GRAPHIC` handshake and consumes the monitor protocol events.

The map can be orbited and zoomed. Selecting a tile shows its resource counts and
players; the sidebar tracks team levels, recent events, and the winner. Broadcasts
are shown in the activity feed and visualized on the map. The monitor can refresh
the map and teams, inspect a player's position, level, and inventory, and request
a live time-unit update using the protocol's `msz`, `mct`, `tna`, `ppo`, `plv`,
`pin`, `sgt`, `sst`, `mrz`, and `mgn` commands.
