# No Man's Sea

**Español** · [English](README.en.md)

![No Man's Sea: una lancha y una avioneta dejan atrás el límite del mapa al atardecer](arte/cartel.png)

Quita el límite del mapa en la campaña y en el modo libre. Vete mar adentro a pie, nadando, en coche, en barco o en avión: el juego ya no te mata ni te rompe el vehículo por alejarte.

**[Descargar](../../releases/latest)** · **[Cómo se instala](INSTALACION.md)** · **[Cambios](CHANGELOG.md)**

## Qué hace

Cuando te alejas de la costa, el juego le quita la vida a tu vehículo y, a los 60 segundos, te mata. Este mod quita los dos límites que lo provocan:

- la caja que rodea el mapa;
- la zona de juego, que es la que daña el vehículo y cuenta los 60 segundos.

Está siempre activo. No tiene menú, teclas ni ajustes, y no cambia los archivos del juego.

## Qué no hace

- **No te hace invencible.** Los golpes, los tiros y las caídas dañan igual que siempre.
- **No añade tierra.** Fuera del mapa solo hay mar.
- **No cambia las misiones.** Si una falla por alejarte, seguirá fallando.
- **No es para jugar en línea.**

## Requisitos

El juego, versión 1.0.2.1 en PC, y uno de estos cargadores de mods. El archivo es el mismo para todos:

| Cargador de mods | Versión | Dónde va el mod |
|---|---|---|
| [ViceHook](https://github.com/0x000NULL/vicehook/releases/latest) | 0.31.0 o posterior | en `mods`, junto a `ViceHook.dll` |
| [VISE](https://github.com/letilav0/VISE/releases/latest) | con ABI 1.2 o posterior | en `plugins` |

Iremos añadiendo más. Si usas otro, pídelo en una incidencia.

Con otra versión del juego, el mod no toca nada y lo dice en su registro.

## Si algo va mal

Mira primero [los problemas más comunes](INSTALACION.md#si-algo-va-mal). Si no se arregla, abre una incidencia con:

- la versión del mod, y qué cargador usas y su versión;
- el archivo `NoMansSea.log`;
- dónde estabas y en qué vehículo ibas.

## Compilarlo

Con Visual Studio 2022 o sus Build Tools (con C++), ejecuta `build.cmd`. Compila, pasa las pruebas y deja el zip en `dist`.

| Archivo | Qué es |
|---|---|
| `nms_core.h` | los dos límites y cómo se quitan |
| `nms.cpp` | el mod, y su conexión con los cargadores |
| `tests/` | las pruebas, sin juego |
| `vicemod.json` | la ficha del paquete; aquí se cambia la versión |

## Licencia

[MIT](LICENSE): puedes usarlo y modificarlo si conservas el aviso con el autor. Incluye una parte pequeña de la interfaz de [VISE](https://github.com/letilav0/VISE), también [MIT](third_party/vise/LICENSE).

Proyecto de aficionados, sin relación con los creadores del juego. No incluye archivos suyos.
