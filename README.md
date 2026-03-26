# Symulacja Akwarium — OpenGL

Interaktywna scena 3D przedstawiająca podwodny świat z animowanymi rybami, roślinnością, kamieniami oraz efektami świetlnymi, zrealizowana w C++ z użyciem OpenGL 3.3 Core Profile.

## Opis

Projekt renderuje scenę akwarium zawierającą:

- **15 animowanych ryb** poruszających się autonomicznie po scenie i unikających przeszkód
- **Dynamiczne oświetlenie Phonga** ze specular highlights
- **Efekt kaustyki** — animowana tekstura symulująca odbicia światła pod wodą
- **Mgłę podwodną** — oddalające się obiekty zanikają w mgle
- **Podłogę z piaskiem**, roślinami i kamieniami
- **4 predefiniowane kamery** do oglądu sceny z różnych stron

## Struktura projektu

```
projektOpenGL/
├── main.cpp                  # Punkt wejścia, pętla główna, inicjalizacja sceny
├── Camera.cpp / .hpp         # Kamera z obsługą yaw/pitch
├── FishFactory.cpp / .hpp    # Klasy Fish i FishFactory — ryby i ich zachowanie
├── Floor.cpp / .hpp          # Renderowanie podłogi
├── MultiMeshModel.cpp / .hpp # Ładowanie i renderowanie modeli OBJ z wieloma siatkami
├── Shader.cpp / .hpp         # Kompilacja i zarządzanie shaderami GLSL
├── Texture.cpp / .hpp        # Ładowanie tekstur (stb_image)
├── Renderer.cpp / .hpp       # Obsługa błędów OpenGL, wywołanie rysowania
├── VertexArray / Buffer / BufferLayout
│                             # Abstrakcje nad VAO/VBO/IBO
├── LightBeam.cpp / .hpp      # Efekt promienia światła
├── other.hpp                 # Dane pozycji kamieni i roślin
└── res/
    ├── shaders/              # Shadery GLSL (vertex + fragment w jednym pliku)
    │   ├── basicV4.shader    # Główny shader sceny (Phong + kaustyka + mgła)
    │   └── ...
    ├── model/                # Modele 3D w formacie OBJ
    │   ├── rekinV3.obj       # Model ryby
    │   ├── rocks.obj         # Kamienie
    │   └── plants.obj        # Rośliny
    └── textures/             # Tekstury JPG/PNG
```

## Sterowanie

| Klawisz | Akcja |
|---------|-------|
| `1`     | Kamera z zachodu |
| `2`     | Kamera z południa |
| `3`     | Kamera z północy |
| `4`     | Kamera ze wschodu |

## Wymagania

- **OpenGL 3.3+** (Core Profile)
- **GLFW 3** — tworzenie okna i obsługa wejścia
- **GLEW** — ładowanie rozszerzeń OpenGL
- **GLM** — matematyka wektorowa/macierzowa
- **stb_image** — ładowanie tekstur (dołączone do projektu)

## Kompilacja

```bash
make        # buduje binarke w build/akwarium
make run    # buduje i uruchamia
make clean  # usuwa katalog build/
```

> Katalog `res/` jest automatycznie kopiowany obok binarki.

## Architektura renderowania

Shader `basicV4.shader` implementuje:

1. **Oświetlenie Phonga** — ambient + diffuse + specular
2. **Tłumienie** kwadratowe (attenuation) zależne od odległości
3. **Nakładanie kaustyki** — animowana tekstura `Caustics1.png` przesuwana po czasie
4. **Mgłę** — liniowe mieszanie koloru sceny z kolorem mgły `(0, 0.2, 0.3)`