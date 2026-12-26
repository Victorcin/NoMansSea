# Install No Man's Sea

[Español](INSTALACION.md) · **English**

## Before you start

1. Have the game, version 1.0.2.1, running on your PC.
2. Install a mod loader: [ViceHook](https://github.com/0x000NULL/vicehook/releases/latest) 0.31.0 or newer, or [VISE](https://github.com/letilav0/VISE/releases/latest). Their pages explain how. If you already have one, you don't need the other.
3. Back up your save. This mod doesn't touch it, but it's a good habit with any mod.
4. Download `NoMansSea-1.1.0.zip` from the [releases page](../../releases/latest).

If you have an older version of the mod, you don't need to remove it: the new one replaces it.

## With ViceHook

1. Close the game.
2. Open the zip and go into the `asi` folder.
3. Copy `NoMansSea.asi` into your `mods` folder, the one with `ViceHook.dll` in it. [Where it is, depending on the program you start the game with](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/launchers.md).
4. Start the game.

You can also use its installer: with the game closed, drop the unopened zip on `install.bat` in the ViceHook folder.

## With VISE

1. Close the game.
2. Open the zip and go into the `asi` folder.
3. Copy `NoMansSea.asi` into the `plugins` folder, next to the program you start the game with.
4. Start the game.

## Check that it works

Load your save and open `NoMansSea.log`, which is created next to the mod. It should say:

```text
Ready: no map limit.
```

When you leave the map it adds lines like this one:

```text
Outside the map (line 2): limit removed, 2 times.
```

The loader's own log, `ViceHook.log` or `vise.log`, has the same lines. If your Windows is in Spanish, the messages are in Spanish.

## Update

Close the game and install the new zip the same way.

## Remove

Close the game and delete `NoMansSea.asi` and `NoMansSea.log`. If you used ViceHook's installer, run this in its folder:

```bat
install.bat -RemoveMod no-mans-sea
```

The limit is back the next time you start the game.

## If something goes wrong

| What happens | What to do |
|---|---|
| There's no `NoMansSea.log` | The mod didn't load. Check that it's in your loader's folder: `mods` with ViceHook, `plugins` with VISE. If there's no recent `ViceHook.log` or `vise.log` either, the problem is in the loader |
| The log says the mod doesn't know this version of the game | Your game isn't version 1.0.2.1. Look for a newer version of the mod |
| The log only has "No Man's Sea" and the version | The game hasn't finished loading. Load your save and look again |
| It says "Ready" and you still die far from the coast | Open an issue with the log and the place where it happened |
| A mission fails when you go too far | That's the mission itself. The mod doesn't change it |
| Your antivirus complains | It happens with many mods, because they load inside the game. Download it only from here and check the hash |

To check the hash, run this and compare the result with the `.sha256` file of the same version:

```bat
certutil -hashfile NoMansSea-1.1.0.zip SHA256
```
