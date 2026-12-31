# Modkit Limit Adjuster 2.0

*[Español](README.es.md)*

**[Download](../../releases/latest)** · [All my GTA V mods](https://linxklawyt.github.io/klaw-gta-mods/)

Raises the highest id of the tuning kits (`carcols`) that GTA V Legacy accepts, from 1024 to 65535. For added cars that have no tuning parts, or that use ids of 1024 or more. Rewritten from [ModkitLimitAdjusterEnhanced](https://github.com/Chiheb-Bacha/ModkitLimitAdjusterEnhanced).

## Installation

1. You need an ASI loader: `dinput8.dll`, which comes with [ScriptHookV](https://www.dev-c.com/gtav/scripthookv/).
2. Close the game and remove any other mod that changes the same thing.
3. Copy `ModkitLimitAdjuster.asi` and `ModkitLimitAdjuster.ini` from the ZIP next to `GTA5.exe`.
4. Start the story mode, with BattlEye off. `ModkitLimitAdjuster.log`, in the same folder, must have a line like this:

```
OK: modkit limit 1024 -> 65535 (7 references)
```

## Settings

`MODKITARRAY_SIZE` in `ModkitLimitAdjuster.ini`. It does not fix two cars with the same id: each one still needs its own.

## Changes from the original

- The default value of the original, 65536, does not fit in the Legacy edition: it becomes 0 and every kit is rejected. Here the maximum is 65535.
- One function of the game reads the table without checking the limit, so the new table has room for every id.
- If something is not found, the game goes on without the change.

## Status

Works in the game with build **1.0.3889.0** of GTA V Legacy. Story mode only: it does not work in GTA Online. If something does not match (another version of the game, or a similar mod already installed), it changes nothing and writes the reason in the log.

## Build

With [Zig](https://ziglang.org/download/):

```
.\build.ps1 -Zig <zig.exe>
```

`test` needs a copy of the memory of GTA5.exe, which is not included.

## Made with AI

The code was written with an AI (Claude). The idea, the decisions and the tests in the game are by Klaw.

## Credits and licence

Based on the work of Chiheb-Bacha. GPL-3.0: see `LICENSE.txt`.
