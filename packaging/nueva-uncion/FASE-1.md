# Nueva Unción Studio · Fase 1

Base [OBS 33.0.3](https://github.com/obsproject/obs-studio/releases/tag/33.0.3), commit f2aa9ce. El [flujo original](https://github.com/obsproject/obs-studio/actions/runs/44970766363) pasó en Windows x64 y ARM64. La rama stable/33.0.3 conserva ese código. Abrir el PR de dev/nueva-uncion-fase-1 hacia esa rama en el fork.

El frontend C++/Qt usa una variante de Yami. Se mantienen libobs, módulos, traducciones, autores y licencia GPL. Se conserva obs64.exe por compatibilidad con la cámara virtual. El instalador de desarrollo incluye el árbol install de CMake, guarda la configuración en la carpeta de usuario mediante el modo portátil y desactiva el actualizador de OBS para evitar que sobrescriba el derivado. Los perfiles permanecen al desinstalar. No hay firma ni publicación. Al distribuir binarios se debe proporcionar el código fuente correspondiente, incluidos cambios, scripts y dependencias según sus licencias.

## Verificación

- Linux local. Pasaron git diff --check, lectura YAML y XML, comprobación del identificador del tema y claves en es-ES y en-US. No hay compilador MSVC local.
- El primer push devolvió HTTP 403. Se recuperó el acceso y se subió la rama estable. Al subir la rama de desarrollo con Actions habilitado, revisar Nueva Unción Studio Windows x64. Compila con la acción original e Inno Setup 6, instala, comprueba archivos y desinstala. El artefacto solo se carga si esos pasos pasan.
- Antes de distribuir, probar el EXE en Windows 10 y 11 x64 limpios sin OBS. Verificar dependencias de Visual C++, inicio desde el acceso directo, español e inglés, cambio de tema, modo estudio, cámara, micrófono, captura, navegador, cámara virtual y plugins. Reiniciar y confirmar persistencia y aislamiento de perfiles. Probar desinstalación y coexistencia con OBS.
- Grabar y reproducir muestras a 1280×720, 1920×1080 y 3840×2160 con hardware compatible. Verificar sincronización y fotogramas perdidos. Probar RTMP privado. OAuth puede requerir credenciales propias. Registrar sistema, GPU, controlador, pasos, resultado y log sin claves.

Quedan pendientes iconografía propia, revisión de marca residual, registro de componentes del sistema, pruebas de regresión y firma. Las salidas simultáneas para Facebook, YouTube, Twitch, TikTok, Instagram y RTMP, Shoutcast/Icecast, comerciales, programación y empaquetado macOS corresponden a fases posteriores.

## Escenas opcionales del kit

En Herramientas → Scripts, pulsa + y abre produccion.lua en core/frontend-tools/data/scripts de la instalación. Prueba primero en una colección nueva. El botón crea hasta seis escenas vacías en la colección activa y conserva las fuentes con nombres coincidentes. Añade cámaras y medios manualmente. La escena Publicidad no programa anuncios. En una prueba local de Lua con la API simulada, una fuente existente se conservó y dos pulsaciones crearon cinco escenas y luego cero. Falta validar en la aplicación.

La primera compilación del fork falló en versionconfig.cmake al interpretar el hash como versión. El flujo comprueba el ancestro y crea la etiqueta 33.0.3 solo en el clon temporal de Actions.

En la segunda ejecución MSVC compiló sin errores. La prueba de instalación esperaba obs-outputs.dll en la ruta antigua. Se corrigieron las comprobaciones del módulo de salidas y del script de escenas según el registro de instalación de CMake para OBS 33.
