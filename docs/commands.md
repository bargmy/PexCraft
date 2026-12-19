# PexCraft chat commands

Enter commands in chat. In a connected game PexCraft sends the original line to the server. Its version, permissions and plugins determine the result. Single-player uses a local command handler. The comparison used the 1.2.5 server's console dispatcher and player chat handler. These single-player commands are a PexCraft extension.

| Local command | Effect |
|---|---|
| `/help`, `/?` | Show the local command list. |
| `/list` | Show the local player. |
| `/give [player] id [count] [damage]` | Drop a stack for pickup. For example, `/give Player 35 3 14` drops three red wool. Counts are limited to 1–64. |
| `/xp [player] points` | Add 0–5000 XP points. |
| `/gamemode [player] 0\|1`, `/gm` | Switch to Survival or Creative. Mode names and their initials also work. |
| `/time set ticks`, `/time add ticks` | Set the time of day or advance the clock. Set also accepts day, noon, sunset, night, midnight and sunrise. Numeric inputs are limited to one million in magnitude. |
| `/tp [player] x y z` | Move to integer feet coordinates inside the loaded area. Player-to-player teleport has only one possible local destination, yourself. |
| `/toggledownfall` | Toggle session weather. The default Overworld renderer shows rain or snow depending on biome and shelter. Weather affects sunlight. No storm schedule, lightning, accumulation or persisted weather state. |
| `/kill` | Kill the local player. |
| `/me action`, `/say message`, `/tell player message` | Display an action, announcement or whisper in local chat. |
| `/save-all` | Request a world save. |
| `/save-off`, `/save-on` | Pause or resume periodic autosaves for this session. Explicit saves, death and quitting still save. |
| `/stop` | Save and return to the title screen. |

Local player arguments accept the configured name, `Player` or `@s`. PexCraft also retains `/traceplace` and `/setblock`.

## Multiplayer administration

The client forwards `/kick`, `/ban`, `/pardon`, `/ban-ip`, `/pardon-ip`, `/banlist`, `/op`, `/deop` and `/whitelist` to a connected server like any other chat command. Offline they report that a server is required. PexCraft has no local multiplayer server or account moderation database.
