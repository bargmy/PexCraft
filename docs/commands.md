# PexCraft chat commands

Press **T** (or your chat binding) to type, or **/** to start a command. Enter submits the line after trimming outer spaces. Esc discards it. A message can use up to 100 UTF-16 units. Most characters count as one, while emoji such as 🌍 count as two.

## Chat controls

| Input | Effect |
|---|---|
| Up / Down | Browse sent lines. Down past the newest entry restores the draft. Consecutive duplicates share a history entry. |
| Tab | Complete a player name. Press again to cycle through matches. Offline, the local name is available. |
| Left / Right, Home / End, click | Move the cursor. Hold Shift with navigation keys to select text. Ctrl with arrows, Backspace or Delete moves or deletes by word. |
| Ctrl+A / C / X / V | Select all, copy, cut or paste. Clipboard access depends on the platform. |
| Page Up / Page Down | Scroll 19 lines in the 100-line chat log. The open view shows up to 20 lines. |
| Wheel / Shift+wheel | Scroll seven lines or one. A red scrollbar marks new messages while reading older ones. |
| Click a web address | Review the destination, open it, copy the displayed address or cancel. Bare domains open over HTTP. The 1.2.5 pattern accepts two or three lowercase letters in the final domain component. |
| Enter while sleeping | Send a message and stay in bed. Esc or Leave Bed wakes you. Controller layouts can open the virtual keyboard separately. |

## Command routing

The supplied Fancraft 1.2.5 client has no local command registry. Its `Minecraft.lineIsCommand` returns false, `EntityPlayerSP.sendChatMessage` is empty and `EntityClientPlayerMP` sends the trimmed line to the server. PexCraft likewise forwards multiplayer messages without parsing command names, arguments, selectors, quoting or internal spaces. The connected server determines syntax, permissions and plugin behavior. A backend with a smaller packet limit can reject a long line.

## Local PexCraft commands

PexCraft keeps offline chat and its local commands. Use `/gamemode` or `/time` without arguments to inspect the current value.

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
| `/traceplace village`, `/traceplace stronghold [1-3]`, `/traceplace mineshaft` | Find a structure in a Default world. The aliases `portalroom` and `mine` also work. |
| `/setblock block`, `/setblock name x y z`, `/setblock x y z block` | Place a block by name or ID. Use coordinates first with numeric IDs. Relative coordinates accept `~` offsets. |

Local player arguments accept the configured name, `Player` or `@s`.

## Multiplayer administration

The client forwards `/kick`, `/ban`, `/pardon`, `/ban-ip`, `/pardon-ip`, `/banlist`, `/op`, `/deop` and `/whitelist` to a connected server like any other chat command. Offline they report that a server is required. PexCraft has no local multiplayer server or account moderation database.
