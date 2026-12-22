# 503-guardia

Llegada de una ambulancia de noche con lluvia, en C++ puro (rasterizador por CPU, sin GPU ni librerías).

Adaptado del estudio 503 / 126c, "calles mojadas de noche", de
[petergpt/cpp-3d-styles](https://github.com/petergpt/cpp-3d-styles) (MIT, ver `LICENSE`).
De ahí vienen `film.hpp`, la base de `city.hpp`, `rain.hpp` y `main.cpp`. Son nuevos `urgencias.hpp` y `ambulancia.hpp`.

`./render a ANCHO ALTO PRIMER_CUADRO CANTIDAD` escribe RGB24 crudo a 24 fps.
