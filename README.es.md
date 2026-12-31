# Modkit Limit Adjuster 2.0

*[English](README.md)*

**[Descargar](../../releases/latest)** · [Todos mis mods de GTA V](https://linxklawyt.github.io/klaw-gta-mods/)

Sube el número más alto de los kits de tuning (`carcols`) que acepta GTA V Legacy, de 1024 a 65535. Para coches añadidos que no tienen piezas de tuning, o que usan números de 1024 o más. Reescrito a partir de [ModkitLimitAdjusterEnhanced](https://github.com/Chiheb-Bacha/ModkitLimitAdjusterEnhanced).

## Instalación

1. Necesitas un cargador ASI: `dinput8.dll`, que viene con [ScriptHookV](https://www.dev-c.com/gtav/scripthookv/).
2. Cierra el juego y quita cualquier otro mod que cambie lo mismo.
3. Copia `ModkitLimitAdjuster.asi` y `ModkitLimitAdjuster.ini` del ZIP junto a `GTA5.exe`.
4. Entra en el modo historia, con BattlEye desactivado. `ModkitLimitAdjuster.log`, en la misma carpeta, debe tener una línea como esta:

```
OK: modkit limit 1024 -> 65535 (7 references)
```

## Ajustes

`MODKITARRAY_SIZE` en `ModkitLimitAdjuster.ini`. No arregla dos coches con el mismo número: cada uno sigue necesitando el suyo.

## Cambios respecto al original

- El valor de serie del original, 65536, no cabe en la edición Legacy: se convierte en 0 y rechaza todos los kits. Aquí el máximo es 65535.
- Una función del juego lee la tabla sin mirar el límite, así que la tabla nueva tiene sitio para todos los números.
- Si no encuentra algo, el juego sigue sin el cambio.

## Estado

Funciona en el juego con la versión **1.0.3889.0** de GTA V Legacy. Solo para el modo historia: no funciona en GTA Online. Si algo no encaja (otra versión del juego, o un mod parecido ya instalado), no cambia nada y escribe el motivo en el registro.

## Compilar

Con [Zig](https://ziglang.org/download/):

```
.\build.ps1 -Zig <zig.exe>
```

`test` necesita una copia de la memoria de GTA5.exe, que no se incluye.

## Hecho con IA

El código está escrito con una IA (Claude). La idea, las decisiones y las pruebas en el juego son de Klaw.

## Créditos y licencia

Basado en el trabajo de Chiheb-Bacha. GPL-3.0: mira `LICENSE.txt`.
