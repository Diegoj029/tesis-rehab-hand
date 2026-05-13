<div align="center">

<img src="docs/images/logo-ITAM.png" alt="ITAM" width="140"/>

# Dispositivo Rehabilitador Mecatrónico para Artritis

### Prototipo de exoesqueleto de mano para asistir ejercicios progresivos de apertura y cierre de los dedos

**Tesis de Ingeniería Mecatrónica — Instituto Tecnológico Autónomo de México (ITAM), 2026**

Autores: **Nuria Hernández Alás** y **Diego Pérez Reyes**
Asesor: **Dr. José Guadalupe Romero Velázquez**

</div>

---

## Tabla de contenido

- [Resumen](#resumen)
- [Características principales](#características-principales)
- [Galería del prototipo](#galería-del-prototipo)
- [Estructura del repositorio](#estructura-del-repositorio)
- [Lista de materiales (BOM)](#lista-de-materiales-bom)
- [Arquitectura del sistema](#arquitectura-del-sistema)
- [Diagrama de conexiones](#diagrama-de-conexiones)
- [Cómo replicar el prototipo](#cómo-replicar-el-prototipo)
  - [1. Imprimir las piezas mecánicas](#1-imprimir-las-piezas-mecánicas)
  - [2. Armar el circuito](#2-armar-el-circuito)
  - [3. Cargar el firmware](#3-cargar-el-firmware)
  - [4. Calibrar los sensores](#4-calibrar-los-sensores)
- [Descripción del firmware](#descripción-del-firmware)
- [Pruebas realizadas](#pruebas-realizadas)
- [Limitaciones y advertencias](#limitaciones-y-advertencias)
- [Trabajo futuro](#trabajo-futuro)
- [Compilar la tesis (LaTeX)](#compilar-la-tesis-latex)
- [Cómo citar este trabajo](#cómo-citar-este-trabajo)
- [Licencia](#licencia)
- [Agradecimientos](#agradecimientos)

---

## Resumen

Este repositorio contiene el código, los modelos CAD, los esquemáticos electrónicos, las piezas imprimibles en 3D y el documento de la tesis del proyecto **"Dispositivo Rehabilitador Mecatrónico para Artritis"**, desarrollado como tesis de licenciatura en Ingeniería Mecatrónica del ITAM.

El sistema es un prototipo de exoesqueleto de mano que **asiste ejercicios progresivos de apertura y cierre de los dedos** en personas con rigidez, agarrotamiento o limitación de movilidad en las falanges, como ocurre en algunos casos de artritis. El dispositivo **no sustituye la función natural de la mano ni actúa como prótesis**: su finalidad es apoyar movimientos repetitivos y controlados para favorecer la apertura gradual sin forzar al usuario.

El prototipo utiliza **cinco actuadores lineales comerciales** (uno por dedo) y **cinco sensores resistivos de presión (FSR402)** colocados en los dedos para detectar la oposición ejercida durante el movimiento. Las lecturas de los sensores permiten **limitar la apertura cuando se detecta una resistencia elevada**, implementando una lógica de seguridad basada en umbrales (no es un control adaptativo en sentido estricto).

> La motivación del proyecto surge de una situación cercana: la abuela de Nuria, quien vivía con artritis severa y mantenía la mano flexionada en forma de garra. Esa experiencia familiar inspiró un dispositivo que pudiera abrir la mano con paciencia, suavidad y respeto por los límites de cada usuario.

---

## Características principales

- **5 actuadores lineales independientes** (Actuonix 12 V, 20 N, carrera de 30 mm), uno por dedo.
- **5 sensores resistivos FSR402** que miden la oposición de cada dedo durante el movimiento.
- **Lógica de seguridad por umbrales:** si la presión supera el valor crítico, el dedo abre para liberar; en una zona intermedia, se detiene; por debajo del umbral, el ciclo continúa.
- **Histéresis en el umbral de liberación** para evitar oscilaciones cuando la presión está cerca del máximo.
- **Estructura modular impresa en 3D** (resina y filamento PLA/PETG en versiones iterativas).
- **Sujeciones ajustables con velcro y foami** para adaptarse a manos con diferentes tamaños o rigidez.
- **Etapa de potencia con puentes H L298N**, controlados desde un **Arduino Mega 2560**.
- **Modo principal** que controla los cinco dedos en paralelo, alternando ciclos de apertura y cierre.
- **Modo de prueba adaptativa por ciclos** (sólo dedo índice): mide el tiempo necesario para alcanzar un umbral de fuerza y lo usa como referencia para 5 ciclos consecutivos, recalibrando periódicamente.

---

## Galería del prototipo

| Mecanismo CAD completo | Componente de falange (CAD) |
|:---:|:---:|
| ![CAD completo](docs/images/cad-mecanismo-completo.png) | ![Componente falange](docs/images/cad-componente-falange.png) |

| Prototipo armado | Circuito en protoboard |
|:---:|:---:|
| ![Mano armada](docs/images/implementacion-mano-completa-armada.jpeg) | ![Circuito físico](docs/images/circuito-fisico-protoboard.jpeg) |

| Iteración inicial (PLA + tornillo sin fin) | Iteración final (resina + actuadores lineales) |
|:---:|:---:|
| ![PLA tornillo sin fin](docs/images/prototipo-mano-tornillo-sinfin.png) | ![Actuadores lineales](docs/images/prototipo-mano-actuadores-lineales.png) |

---

## Estructura del repositorio

```
tesis-rehab-hand/
├── docs/
│   ├── tesis.pdf                       # Documento final compilado de la tesis
│   └── images/                         # Imágenes utilizadas en el README y gráficos clave
│
├── firmware/                           # Código Arduino del prototipo
│   ├── tesisNuria/                     #   Firmware principal: control de 5 dedos
│   ├── pruebaGuardadoMovimiento/       #   Rutina adaptativa por ciclos (dedo índice)
│   └── pruebaSensorFSR/                #   Sketch para caracterizar un solo FSR402
│
├── hardware/
│   ├── cad/                            # Archivos nativos Autodesk Fusion 360 (.f3d)
│   ├── stl/                            # Mallas listas para impresión 3D
│   ├── gcode/                          # G-code de ejemplo (dorso en PLA)
│   └── circuit/                        # Esquemático Fritzing (.fzz) y vistas exportadas
│
├── thesis/                             # Fuentes LaTeX completas de la tesis
│   ├── Main.tex                        #   Documento maestro
│   ├── Capitulos/                      #   Capítulos: intro, estado del arte, diseño, etc.
│   ├── Apendices/                      #   Anexos
│   ├── Imagenes/                       #   Figuras del documento
│   └── Referencias/                    #   Bibliografía (.bib)
│
├── .gitignore
├── LICENSE                             # MIT (software) + CC BY-NC-SA 4.0 (hardware/docs)
└── README.md
```

---

## Lista de materiales (BOM)

### Electrónica

| Cantidad | Componente | Modelo / observación |
|:---:|---|---|
| 1 | Microcontrolador | **Arduino Mega 2560** |
| 5 | Actuadores lineales | **Actuonix L12 / L16 12 V, 20 N, carrera 30 mm** (o equivalentes) |
| 5 | Sensores resistivos de presión | **FSR402** (Interlink Electronics) |
| 3 | Puentes H | Módulos **L298N** (uno por actuador) |
| 5 | Resistencias | **670 Ω** para divisor de voltaje del FSR |
| 1 | Fuente de alimentación | **12 V DC**, capacidad suficiente para 5 actuadores en simultáneo (≥3 A recomendado) |
| 1 | Protoboard, jumpers, cable AWG 22 | — |

### Mecánica / Estructura

- Filamento **PLA** o **PETG** para iteraciones rápidas.
- **Resina** (impresión SLA/MSLA) para la versión final, debido a su mejor acabado y tolerancias.
- **Velcro** para sujeción ajustable.
- **Foami / espuma EVA** como interfaz blanda entre las piezas rígidas y la piel.
- Tornillería M2 / M3, ejes y tapones (ver carpeta `hardware/stl/`).

---

## Arquitectura del sistema

```
                  +---------------------+
                  |   Arduino Mega 2560 |
                  +----+-----------+----+
                       |           |
            PWM D4..D8 |           | D40..D49 (dirección)
                       v           v
                  +---------------------+
                  |  3 x Puente H L298N |
                  +----+-----------+----+
                       |           |
                       |           |   12 V externos
                       v           v
                +-----------------------+
                |  5 x Actuador lineal  |
                |    Actuonix 12V/20N   |
                +-----------------------+

   A0..A4  <----  Divisor de voltaje (FSR402 + 670 Ω)  <----  Dedo del usuario
```

- **PWM (D4–D8):** controla la velocidad/fuerza efectiva del actuador mediante el pin `ENABLE` del L298N.
- **D40–D49:** controlan la dirección de movimiento (extender / retraer / detener) mediante `IN1` e `IN2` de cada L298N.
- **A0–A4:** entradas analógicas que leen el divisor de voltaje formado por el FSR402 y la resistencia fija de 670 Ω.
- **GND común:** la tierra de la fuente de 12 V, el Arduino y los puentes H debe estar unida para que las señales tengan una referencia consistente.

### Mapeo de pines (firmware principal)

| Dedo | ENABLE (PWM) | IN1 | IN2 | FSR (analógico) |
|:---|:---:|:---:|:---:|:---:|
| Pulgar  | D4 | D40 | D41 | A0 |
| Índice  | D5 | D42 | D43 | A1 |
| Medio   | D6 | D44 | D45 | A2 |
| Anular  | D7 | D46 | D47 | A3 |
| Meñique | D8 | D48 | D49 | A4 |

---

## Diagrama de conexiones

El diagrama completo se modeló en Fritzing. El archivo editable está en
[`hardware/circuit/CircuitoTesis.fzz`](hardware/circuit/CircuitoTesis.fzz) y la vista exportada se incluye también como PNG, SVG y PDF para facilitar su consulta.

<div align="center">
  <img src="hardware/circuit/diagrama-fritzing-circuito-completo.png" alt="Diagrama del circuito" width="80%"/>
</div>

---

## Cómo replicar el prototipo

### 1. Imprimir las piezas mecánicas

La carpeta [`hardware/stl/`](hardware/stl/) contiene todas las mallas listas para imprimir:

- **`Dorso_V2.stl`** — base dorsal que sostiene los actuadores. Versión final del dorso.
- **`dedo1*.stl`, `dedo2_2.stl`, `dedo3_2.stl`** — módulos para cada falange.
- **`pulgar_1.stl` a `pulgar_3.stl`** — piezas específicas del pulgar.
- **`Eje9M.stl`, `Eje12M.stl`, `Eje15M.stl`, `TaponEje.stl`** — ejes y tapones de los mecanismos.
- **`Acople motor.stl`, `CaseMotor.stl`, `Lineal1.stl`** — soportes para los actuadores lineales.

Recomendaciones de impresión basadas en la experiencia del proyecto:

| Material | Uso recomendado | Notas |
|---|---|---|
| **Resina (SLA/MSLA)** | Versión final de mecanismos móviles | Mejor tolerancia y acabado; reduce fricción y atascamiento. |
| **PLA** | Iteraciones rápidas, partes estructurales no móviles | Económico y fácil de imprimir. |
| **PETG** | Alternativa al PLA si se requiere más tenacidad | Tolerancias menos finas que la resina. |

El archivo [`hardware/gcode/Dorso_PLA_5h12m.gcode`](hardware/gcode/Dorso_PLA_5h12m.gcode) es un ejemplo de slicing del dorso en PLA (≈ 5 h 12 min de impresión).

Los archivos nativos de Autodesk Fusion 360 (`hardware/cad/Exo_V1_v30.f3d`, `Exo_V1_tesis_v1.f3d`) permiten modificar el diseño antes de imprimir.

### 2. Armar el circuito

1. Conecta cada **L298N** a un actuador según la tabla de [mapeo de pines](#mapeo-de-pines-firmware-principal).
2. Alimenta los L298N con la **fuente externa de 12 V**. **No alimentes los actuadores desde el Arduino.**
3. Une **todas las tierras** (Arduino, L298N, fuente de 12 V).
4. Para cada FSR, arma un divisor de voltaje:

   ```
   5V  ---- [ FSR402 ] ----+---- analogRead (A0..A4)
                           |
                           [ R = 670 Ω ]
                           |
                          GND
   ```

5. Verifica el diagrama Fritzing antes de energizar el sistema.

### 3. Cargar el firmware

Requisitos:

- **Arduino IDE 2.x** (o `arduino-cli`).
- Placa: **Arduino Mega 2560**.

Pasos:

```bash
# Opción con arduino-cli (Windows / macOS / Linux)
arduino-cli core install arduino:avr
arduino-cli compile --fqbn arduino:avr:mega firmware/tesisNuria
arduino-cli upload  --fqbn arduino:avr:mega -p <PUERTO> firmware/tesisNuria
```

O, desde el Arduino IDE: abre [`firmware/tesisNuria/tesisNuria.ino`](firmware/tesisNuria/tesisNuria.ino), selecciona **Arduino Mega 2560** y **carga**.

Para abrir el monitor serial a **115200 baudios** y observar el estado de los 5 dedos en tiempo real:

```
--------------- ESTADO DEL SISTEMA ---------------
Pulgar  | FSR: 178 | Estado: CERRANDO / RETRAYENDO | PWM: 170 | Tiempo estado: 2.41 s
Indice  | FSR: 412 | Estado: DETENIDO CERCA DEL MAXIMO | PWM: 0   | Tiempo estado: 0.10 s
...
```

### 4. Calibrar los sensores

Los umbrales del firmware principal son **valores experimentales** del prototipo construido y casi con certeza deberán ajustarse para otro montaje:

```cpp
const int FSR_SIN_PRESION[NUM_MOTORES]    = {150, 150, 150, 150, 150};
const int FSR_CONTACTO[NUM_MOTORES]       = {230, 230, 230, 230, 230};
const int FSR_PRESION_MAXIMA[NUM_MOTORES] = {450, 450, 450, 450, 450};
const int FSR_LIBERADO_DE_MAXIMA[NUM_MOTORES] = {410, 410, 410, 410, 410};
```

Procedimiento de calibración sugerido:

1. Carga primero [`firmware/pruebaSensorFSR/pruebaSensorFSR.ino`](firmware/pruebaSensorFSR/pruebaSensorFSR.ino) y registra:
   - Lectura de **reposo** (sin contacto).
   - Lectura con **contacto ligero** (sólo apoyar el dedo).
   - Lectura con **resistencia incómoda** (el límite que NUNCA debe pasarse).
2. Sustituye esos valores en `FSR_SIN_PRESION`, `FSR_CONTACTO`, `FSR_PRESION_MAXIMA` y `FSR_LIBERADO_DE_MAXIMA`.
3. Repite la calibración **para cada uno de los 5 sensores** (sus respuestas suelen variar entre unidades).
4. Si las lecturas son demasiado sensibles (la mano cierra al menor contacto), ajusta la **resistencia del divisor** — durante la tesis se eligieron **670 Ω** como compromiso.

---

## Descripción del firmware

El firmware se organiza en tres sketches independientes, cada uno en su propia subcarpeta dentro de [`firmware/`](firmware/).

### `tesisNuria/` — Control principal de los 5 dedos

Máquina de estados por dedo. Cada uno opera de forma independiente y puede estar en alguno de los siguientes estados:

| Estado | Descripción |
|---|---|
| `INICIALIZANDO` | Extiende todos los actuadores durante 6 s al arrancar, para partir de una posición conocida. |
| `CERRANDO` | Retrae el actuador progresivamente. El PWM se reduce conforme la presión se acerca al máximo. |
| `ABRIENDO` | Extiende el actuador con PWM fijo hasta agotar el tiempo de carrera. |
| `LIBERANDO_PRESION` | Activado si el FSR llega al **máximo absoluto**: el actuador abre para liberar inmediatamente. |
| `DETENIDO_CERCA_DEL_MAXIMO` | Activado si el FSR está en la **zona de histéresis**: el motor se detiene sin retroceder, evitando oscilaciones. |

La prioridad de transiciones es: **liberar > detener > reanudar ciclo**. El tiempo de cada ciclo (apertura/cierre) está parametrizado por `TIEMPO_CIERRE_COMPLETO` y `TIEMPO_APERTURA_COMPLETA` (8 s por defecto), aproximando la carrera mecánica del actuador.

### `pruebaGuardadoMovimiento/` — Prueba adaptativa por ciclos (dedo índice)

Implementa una rutina experimental que explora una **estrategia de ajuste por bloques**:

1. Abre el dedo hasta una posición de referencia.
2. Mide el **tiempo** que tarda en alcanzar un umbral de fuerza (`FSR_UMBRAL_FUERZA = 190`).
3. Usa ese tiempo como referencia para ejecutar **5 ciclos consecutivos** de apertura/cierre.
4. Vuelve a medir y, si el dedo tolera más, los ciclos siguientes se ejecutan con un tiempo mayor.

Esta rutina **no** es un control adaptativo clínicamente validado, sino una exploración de cómo podría organizarse una sesión de rehabilitación progresiva basada en mediciones periódicas, sin sensar continuamente durante el movimiento.

<div align="center">
  <img src="docs/images/diagrama-flujo-prueba-ciclos-indice.png" alt="Diagrama de flujo: prueba por ciclos" width="60%"/>
</div>

### `pruebaSensorFSR/` — Caracterización de un sensor

Sketch mínimo que imprime por serie el valor crudo del ADC y el voltaje estimado. Útil para:

- Verificar el cableado del divisor de voltaje.
- Elegir la resistencia (10 kΩ, 47 kΩ, 100 kΩ o, como en este proyecto, 670 Ω).
- Registrar lecturas de reposo, contacto y resistencia.

### Diagrama de flujo del firmware principal

<div align="center">
  <img src="docs/images/diagrama-flujo-codigo-principal.png" alt="Diagrama de flujo del control principal" width="60%"/>
</div>

---

## Pruebas realizadas

Las pruebas documentadas en la tesis fueron **preliminares y cualitativas**, realizadas sobre una **mano real sana** ajustada a las dimensiones del prototipo:

1. **Pruebas modulares con un solo dedo** (índice). Permitieron descartar la versión inicial con motor y tornillo sin fin por fricción, vibración y atascamiento; y motivaron el cambio a **actuadores lineales comerciales** y a la impresión en **resina**.
2. **Pruebas con la mano completa.** El dispositivo logró abrir y cerrar los cinco dedos de manera coordinada. Se realizaron ajustes ergonómicos con foami y reposicionamiento de sujeciones.
3. **Pruebas electrónicas.** Se detectaron problemas con algunos pines del Arduino Mega que se resolvieron reasignando salidas; se verificó la dirección de cada actuador antes de colocarlo sobre la mano.
4. **Prueba por ciclos con medición periódica** (dedo índice). Validación cualitativa de la rutina adaptativa implementada en `pruebaGuardadoMovimiento`.

> **Importante:** no se realizaron pruebas con pacientes ni evaluaciones clínicas. Estos resultados son de **factibilidad técnica**, no de eficacia terapéutica.

---

## Limitaciones y advertencias

- **No es un dispositivo médico.** Es un prototipo de ingeniería sin validación clínica, sin certificación y sin pruebas con pacientes reales.
- **Los sensores FSR402 no entregan medición clínica de fuerza.** Son indicadores **relativos** de oposición; su respuesta depende fuertemente del montaje, la superficie de contacto y la unidad específica.
- **El dispositivo no mide posición angular.** No conoce el ángulo de cada articulación ni la extensión exacta de cada dedo.
- **La calibración actual es preliminar.** Los umbrales del firmware son específicos del montaje original y deben re-calibrarse para cualquier nueva instalación.
- **Electrónica en protoboard.** No hay PCB dedicada; el sistema no es robusto para uso prolongado ni transporte.
- **Sin lazo de control de fuerza adaptativo.** La lógica es por umbrales (encendido/apagado), no por modelo dinámico.

---

## Trabajo futuro

- Calibración formal por sensor y registro de datos por ciclo.
- Migración de la electrónica a una **PCB dedicada** con conectores y carcasa para el antebrazo.
- Incorporación de **medición de posición** (encoders, IMU) para cerrar un lazo de control más sofisticado.
- **Pruebas con pacientes reales** con rigidez de mano, con autorización, supervisión clínica y protocolo formal.
- Personalización de las piezas impresas por talla / antropometría.
- Refinamiento ergonómico de las zonas de contacto y de las sujeciones.

---

## Compilar la tesis (LaTeX)

Las fuentes completas de la tesis están en [`thesis/`](thesis/). El documento usa **XeLaTeX** (por `fontspec` y `unicode-math`).

Requisitos:

- TeX Live 2024+ o MiKTeX recientes.
- Fuentes **TeX Gyre Termes**, **TeX Gyre Heros**, **TeX Gyre Pagella Math** y **JetBrains Mono** instaladas en el sistema.

Compilación (con `latexmk`):

```bash
cd thesis
latexmk -xelatex -interaction=nonstopmode Main.tex
```

O, manualmente:

```bash
cd thesis
xelatex Main.tex
bibtex  Main
xelatex Main.tex
xelatex Main.tex
```

El PDF compilado también se incluye en [`docs/tesis.pdf`](docs/tesis.pdf) para consulta directa.

---

## Cómo citar este trabajo

```bibtex
@thesis{HernandezPerez2026RehabHand,
  author       = {Hern{\'a}ndez Al{\'a}s, Nuria and P{\'e}rez Reyes, Diego},
  title        = {Dispositivo rehabilitador mecatr{\'o}nico para artritis},
  type         = {Tesis de licenciatura},
  school       = {Instituto Tecnol{\'o}gico Aut{\'o}nomo de M{\'e}xico (ITAM)},
  address      = {Ciudad de M{\'e}xico, M{\'e}xico},
  year         = {2026},
  url          = {https://github.com/Diegoj029/tesis-rehab-hand}
}
```

---

## Licencia

- **Software (firmware Arduino):** [MIT](LICENSE).
- **Hardware, modelos CAD, esquemáticos y documentación (incluida la tesis):** [Creative Commons BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/deed.es).

Consulta el archivo [`LICENSE`](LICENSE) para el texto completo y las advertencias sobre uso médico.

---

## Agradecimientos

- **Dr. José Guadalupe Romero Velázquez**, asesor de la tesis, por su guía constante.
- **P4H Bionics Academy**, por el diplomado en prótesis externas y tecnología biónica que aportó criterios prácticos al diseño.
- Familiares y amigos cercanos al proyecto, citados en los agradecimientos de la tesis.

> *Esta tesis está dedicada a la abuelita Rosario.*

---

<div align="center">

**Repositorio:** [`github.com/Diegoj029/tesis-rehab-hand`](https://github.com/Diegoj029/tesis-rehab-hand)

</div>
