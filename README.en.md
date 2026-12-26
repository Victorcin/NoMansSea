# No Man's Sea

[Español](README.md) · **English**

![No Man's Sea: a speedboat and a seaplane leave the map limit behind at sunset](arte/cartel.png)

Removes the map limit in story mode and free roam. Head out to sea on foot, swimming, by car, boat or plane: the game no longer kills you or wrecks your vehicle for going too far.

**[Download](../../releases/latest)** · **[How to install](INSTALL.md)** · **[Changes](CHANGELOG.md)**

## What it does

When you go far from the coast, the game drains your vehicle's health and kills you after 60 seconds. This mod removes the two limits behind that:

- the box around the map;
- the play area, which damages the vehicle and counts the 60 seconds.

It's always on. It has no menu, keys or settings, and it doesn't change the game's files.

## What it doesn't do

- **It isn't god mode.** Crashes, bullets and falls hurt as usual.
- **It doesn't add land.** There's only sea outside the map.
- **It doesn't change missions.** If one fails when you leave, it still fails.
- **It isn't for online play.**

## Requirements

The game, version 1.0.2.1 on PC, and one of these mod loaders. The file is the same for all of them:

| Mod loader | Version | Where the mod goes |
|---|---|---|
| [ViceHook](https://github.com/0x000NULL/vicehook/releases/latest) | 0.31.0 or newer | in `mods`, next to `ViceHook.dll` |
| [VISE](https://github.com/letilav0/VISE/releases/latest) | with ABI 1.2 or newer | in `plugins` |

More will follow. If you use another one, ask for it in an issue.

On any other version of the game, the mod changes nothing and says so in its log.

## If something goes wrong

Check [the common problems](INSTALL.md#if-something-goes-wrong) first. If that doesn't fix it, open an issue with:

- the mod's version, and which loader you use and its version;
- the `NoMansSea.log` file;
- where you were and which vehicle you were in.

## Building it

With Visual Studio 2022 or its Build Tools (with C++), run `build.cmd`. It builds the mod, runs the tests and leaves the zip in `dist`.

| File | What it is |
|---|---|
| `nms_core.h` | the two limits and how they are removed |
| `nms.cpp` | the mod and its link to the loaders |
| `tests/` | the tests, no game needed |
| `vicemod.json` | the package's details; the version is changed here |

## License

[MIT](LICENSE): you can use it and change it if you keep the notice with the author. It includes a small part of [VISE](https://github.com/letilav0/VISE)'s interface, also [MIT](third_party/vise/LICENSE).

A fan project, not related to the makers of the game. It includes none of their files.
