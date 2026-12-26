# Instalar No Man's Sea

**Español** · [English](INSTALL.md)

## Antes de empezar

1. Ten el juego, versión 1.0.2.1, funcionando en tu PC.
2. Instala un cargador de mods: [ViceHook](https://github.com/0x000NULL/vicehook/releases/latest) 0.31.0 o posterior, o [VISE](https://github.com/letilav0/VISE/releases/latest). En sus páginas explican cómo. Si ya tienes uno, no necesitas el otro.
3. Haz una copia de tu partida guardada. Este mod no la toca, pero conviene hacerlo siempre que se usan mods.
4. Descarga `NoMansSea-1.1.0.zip` de la [página de versiones](../../releases/latest).

Si tienes una versión anterior del mod, no hace falta quitarla: la nueva la sustituye.

## Con ViceHook

1. Cierra el juego.
2. Abre el zip y entra en la carpeta `asi`.
3. Copia `NoMansSea.asi` en tu carpeta `mods`, la misma donde está `ViceHook.dll`. [Dónde está según el programa con el que abres el juego](https://github.com/0x000NULL/vicehook/blob/main/docs/wiki/launchers.md).
4. Abre el juego.

También puedes usar su instalador: con el juego cerrado, arrastra el zip, sin abrirlo, sobre el `install.bat` de la carpeta de ViceHook.

## Con VISE

1. Cierra el juego.
2. Abre el zip y entra en la carpeta `asi`.
3. Copia `NoMansSea.asi` en la carpeta `plugins`, que está junto al programa con el que abres el juego.
4. Abre el juego.

## Comprobar que funciona

Entra en la partida y abre `NoMansSea.log`, que se crea junto al mod. Tiene que decir:

```text
Listo: sin límite del mapa.
```

Cuando salgas del mapa añadirá líneas como esta:

```text
Fuera del mapa (raya 2): límite quitado, 2 veces.
```

Lo mismo sale en el registro del cargador: `ViceHook.log` o `vise.log`. Si tu Windows no está en español, los mensajes salen en inglés.

## Actualizar

Cierra el juego y repite la instalación con el zip nuevo.

## Quitar

Cierra el juego y borra `NoMansSea.asi` y `NoMansSea.log`. Si usaste el instalador de ViceHook, ejecuta en su carpeta:

```bat
install.bat -RemoveMod no-mans-sea
```

El límite vuelve la próxima vez que abras el juego.

## Si algo va mal

| Qué pasa | Qué hacer |
|---|---|
| No aparece `NoMansSea.log` | El mod no se ha cargado. Comprueba que está en la carpeta de tu cargador: `mods` con ViceHook, `plugins` con VISE. Si tampoco hay un `ViceHook.log` o `vise.log` reciente, el problema está en el cargador |
| El registro dice que esta versión del juego no es la que conoce | Tu juego no es la versión 1.0.2.1. Busca una versión nueva del mod |
| El registro solo dice «No Man's Sea» y la versión | El juego aún no ha terminado de cargar. Entra en la partida y vuelve a mirarlo |
| Dice «Listo» y aun así mueres lejos de la costa | Abre una incidencia con el registro y el sitio donde te pasó |
| Falla una misión al alejarte | Es de la propia misión. El mod no la cambia |
| Tu antivirus avisa | Pasa con muchos mods, porque se cargan dentro del juego. Descárgalo solo de aquí y comprueba la huella |

Para comprobar la huella, ejecuta esto y compara el resultado con el archivo `.sha256` de la misma versión:

```bat
certutil -hashfile NoMansSea-1.1.0.zip SHA256
```
