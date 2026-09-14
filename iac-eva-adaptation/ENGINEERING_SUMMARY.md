# Engineering Summary — Rehab Hand Exoskeleton (validated prototype)

> **Purpose of this document.** This is a from-scratch reconstruction of the
> **actual, validated** mechatronic hand-rehabilitation prototype described in
> the thesis *"Dispositivo Rehabilitador Mecatrónico para Artritis"* (ITAM,
> 2026) by **Nuria Hernández Alás** and **Diego Pérez Reyes**, advisor **Dr.
> José Guadalupe Romero Velázquez**. It is written so that an engineer can
> understand what was actually built and tested **without opening the
> original thesis PDF**. Every claim below is tagged with the repository
> file it comes from. Nothing here is invented, extrapolated, or estimated —
> where the source material does not state a number, it is marked
> `UNKNOWN`. This document does **not** describe or propose anything about
> an "EVA glove" adaptation; that separation is intentional and lives in
> [`VALIDATED_VS_PROPOSED.md`](VALIDATED_VS_PROPOSED.md).
>
> Sources consulted (full inventory in
> [`DATA_INVENTORY.md`](DATA_INVENTORY.md)): `README.md`, `hardware/README.md`,
> `firmware/README.md`, `firmware/tesisNuria/tesisNuria.ino`,
> `firmware/pruebaGuardadoMovimiento/pruebaGuardadoMovimiento.ino`,
> `firmware/pruebaSensorFSR/pruebaSensorFSR.ino`, `docs/tesis.pdf` (102 pages,
> extracted with `pdftotext -layout`, all chapters and the reference list read
> in full), `hardware/cad/*.f3d`, `hardware/stl/*`, `hardware/gcode/*`,
> `hardware/circuit/*`, `docs/images/*`, `LICENSE`.

---

## 1. What the device is (and is not)

- It is an **engineering prototype**, not a certified medical device. It has
  **no clinical validation and was never tested on patients**
  (`README.md` "Limitaciones y advertencias"; `docs/tesis.pdf` §1.5, §6,
  §7.3; `LICENSE` medical-use warning).
- It **assists repetitive, controlled finger opening/closing exercises** for
  people with stiffness/clawed-hand posture (e.g., arthritis); it does **not**
  act as a prosthesis and does not assist activities of daily living
  (`README.md` "Resumen"; `docs/tesis.pdf` §1.2).
- Origin story: the project was motivated by a family member with severe
  arthritis whose hand remained flexed in a claw-like posture
  (`README.md`; `docs/tesis.pdf` Dedicatoria, §1.1).

---

## 2. Mechanical architecture

### 2.1 Overall concept
- **Dorsal mounting**: all five actuators are mounted on the **dorsal
  (back-of-hand) side**, one per finger. This was a deliberate design
  decision explained in the thesis: dorsal placement (a) keeps the palm free
  for grip/contact/sensing, (b) shortens/simplifies the transmission path from
  actuator to finger (no cable-driven remote actuation), and (c) keeps
  actuators accessible for maintenance and testing, at the cost of added bulk
  on the back of the hand (`docs/tesis.pdf` §4.5 "Ubicación de los
  actuadores", §5.3.3, §5.6).
- **Actuation strategy**: one **linear actuator per finger** (5 total),
  driving primarily the **proximal phalanx**; the middle and distal phalanges
  are moved **passively**, following the mechanism geometry rather than being
  independently actuated (`docs/tesis.pdf` §4.3 "Definición de movimientos
  actuados en los dedos"). This reduces actuator count, wiring, mass, and
  control complexity relative to one-actuator-per-joint designs.
- **Kinematic approach — virtual rotation centers**: because the actuators
  push/pull linearly while the fingers must approximate a rotational
  (flexion/extension) motion, the mechanism design uses **planar linkages
  with virtual centers of rotation** (a point on a link traces a circular arc
  around a center that has no physical joint located there), rather than a
  hinge placed exactly at the anatomical joint axis (`docs/tesis.pdf` §4.2
  "Movimiento circular y centros virtuales", Figures 4.1–4.3).
- The mechanism **does not attempt to reproduce full anatomical DOF** of the
  finger; it approximates a functional flexion/extension trajectory only
  (`docs/tesis.pdf` §4.2, §4.7).

### 2.2 Design evolution (both iterations were physically built and tested)
| Iteration | Actuation | Structural material | Outcome |
|---|---|---|---|
| V1 (discarded) | DC motor + worm screw (tornillo sin fin) per finger | PLA / PETG | High friction, vibration, jamming; mechanism did not slide smoothly even after manual sanding. Discarded after single-finger (index) testing (`docs/tesis.pdf` §4.6, §5.4, §6.2). |
| V2 (final, validated) | Commercial linear actuator per finger | Resin (SLA/MSLA) for moving mechanism parts | Lower friction/vibration, better dimensional tolerance, functional on single finger then full hand (`docs/tesis.pdf` §4.6, §5.4, §6.2–6.3). |

- The switch from worm-screw to commercial linear actuators, and from
  PLA/PETG to resin, is described by the authors as **"one of the most
  important results of the testing stage"** (`docs/tesis.pdf` §6.8).

### 2.3 Materials
- **PLA** and **PETG**: used for early/rapid iterations and non-moving
  structural parts; cheap and fast to print but insufficient tolerance for
  the finger mechanism's sliding parts (`README.md` BOM; `hardware/README.md`;
  `docs/tesis.pdf` §5.3.1, §5.4).
- **Resin (SLA/MSLA)**: used for the **final mechanism**, specifically the
  moving finger modules, because it gave better dimensional tolerance and
  surface finish, reducing jamming between moving parts (`README.md`;
  `hardware/README.md`; `docs/tesis.pdf` §5.3.1, §5.4, Figure 5.2).
- **Foami / EVA foam**: used as a **soft interface layer** between rigid
  printed parts and the skin, to distribute pressure and avoid sharp edges
  (`README.md` BOM; `docs/tesis.pdf` §5.3.1, §5.3.4, §6.4). Note: this is the
  *only* place "EVA" (as EVA foam, not "EVA glove") appears in the source
  material — see the explicit callout in
  [`ASSUMPTIONS_GAPS.md`](ASSUMPTIONS_GAPS.md).
- **Velcro straps**: adjustable fastening to accommodate different hand sizes
  and stiffness levels without requiring a closed glove shape (`README.md`;
  `docs/tesis.pdf` §5.3.4).
- Print time example: `hardware/gcode/Dorso_PLA_5h12m.gcode` — dorsal base
  (Dorso V2) in PLA, **≈5 h 12 min** slicer estimate (`README.md`,
  `hardware/README.md`).

### 2.4 CAD / mechanical files present in the repo
- `hardware/cad/Exo_V1_v30.f3d` — iterative Fusion 360 revision 30.
- `hardware/cad/Exo_V1_tesis_v1.f3d` — final version delivered with the
  thesis.
- Modeled in **Autodesk Fusion 360**, organized modularly: each finger =
  mounting base + transmission element + sensor contact zone
  (`docs/tesis.pdf` §4.6).
- STL parts (see [`DATA_INVENTORY.md`](DATA_INVENTORY.md) for the full list):
  dorsal base (`Dorso.stl`, `Dorso_V2.stl` — final), finger modules
  (`dedo1.stl` … `dedo1_7.stl`, `dedo2_2.stl`, `dedo3_2.stl`), thumb modules
  (`pulgar_1.stl`–`pulgar_3.stl`), shafts/retainers (`Eje9M.stl`,
  `Eje12M.stl`, `Eje15M.stl`, `TaponEje.stl`), actuator mounts
  (`Acople motor.stl`, `CaseMotor.stl` — first-prototype motor housing, not
  used in the final linear-actuator version, `Lineal1.stl`).
- **No formal engineering drawings, tolerance stack-up, FEA, or dimensioned
  mechanical BOM with part dimensions were found.** The `.f3d` files are
  native, parametric Fusion 360 files not text-parsable without the
  application.

### 2.5 Mechanical parameters that ARE documented
See [`parameters/rehab_prototype_params.json`](parameters/rehab_prototype_params.json)
for the machine-readable version. Key figures:
- Actuator stroke: **30 mm** (`README.md` BOM and Arquitectura; `docs/tesis.pdf`
  §5.6 "En el prototipo se utilizó una carrera de 30 mm").
- Dorsal-base PLA print time: **≈5 h 12 min** (`hardware/gcode/Dorso_PLA_5h12m.gcode`
  filename; `README.md`, `hardware/README.md`).
- Voltage divider fixed resistor: **670 Ω** (chosen empirically to reduce FSR
  over-sensitivity) (`README.md`; `hardware/README.md`; `docs/tesis.pdf` §5.5,
  §6.6).

### 2.6 What is explicitly NOT documented (mechanical)
- Total device mass (assembled, per-finger, or dorsal base): **UNKNOWN** —
  not stated anywhere in README, hardware docs, or the thesis text.
- Overall/per-part dimensions (length/width/height of dorsal base, finger
  modules): **UNKNOWN** beyond "adjusted to the tested user's hand" — no
  numeric dimensions given (`docs/tesis.pdf` §6.1, §6.3).
- Range of motion in degrees per joint: **UNKNOWN** — the system does not
  measure angular position at all (see §5 below), so no angular ROM figures
  exist, only the 30 mm linear stroke of the actuator (`docs/tesis.pdf` §5.10,
  §7.3).
- Mechanical transmission ratio (how 30 mm of linear stroke maps to finger
  opening angle): **UNKNOWN** — never quantified; the thesis states the
  mechanism was validated qualitatively/visually, not measured
  (`docs/tesis.pdf` §4.6, §6.1).
- Material stiffness/durometer of the foami layer: **UNKNOWN**.
- Any FEA, stress analysis, or backdrivability measurement of the mechanism:
  **UNKNOWN / not performed** — no such analysis appears anywhere in the
  thesis (see limitations, §5.10, §7.3, §6.9).

---

## 3. Actuators

| Field | Value | Source |
|---|---|---|
| Type | Commercial linear actuator | `README.md`, `hardware/README.md`, `docs/tesis.pdf` §5.3.3 |
| Model family (README/BOM) | "Actuonix L12 / L16" | `README.md` BOM table: *"Actuonix L12 / L16 12 V, 20 N, carrera 30 mm (o equivalentes)"* |
| Voltage | 12 V DC | `README.md`; `firmware/tesisNuria/tesisNuria.ino` header comment "5 actuadores lineales Actuonix 12V / 20N" |
| Force | 20 N | `README.md` BOM and "Características principales"; firmware header comment |
| Stroke | 30 mm | `README.md`; `docs/tesis.pdf` §5.6 |
| Quantity | 5 (one per finger) | `README.md`; firmware `NUM_MOTORES = 5` |
| Mass per actuator | **UNKNOWN** | Not documented anywhere in the repo |
| Power/current draw per actuator | **UNKNOWN** (only a system-level "≥3 A recommended" supply guideline is given, not a measured/rated per-actuator current) | `README.md` BOM: *"Fuente de alimentación: 12 V DC, capacidad suficiente para 5 actuadores en simultáneo (≥3 A recomendado)"* |
| Backdrivability | **UNKNOWN / not characterized** | Not mentioned in any document |
| Internal limit switch / end-of-travel sensing | **Not used.** The Actuonix actuators are noted to typically have an internal end-of-travel limit, but the Arduino has no external sensor to detect it; the firmware instead uses a fixed **time-based approximation** (8 s) to assume the actuator reached full stroke | `firmware/tesisNuria/tesisNuria.ino` header comment and `TIEMPO_CIERRE_COMPLETO`/`TIEMPO_APERTURA_COMPLETA` |

**Important scoping note:** the exact commercial part number (e.g. Actuonix
L12-30-12-P) is **not stated precisely** — the README says "Actuonix L12 / L16
... o equivalentes" (i.e., "or equivalents"), meaning the authors did not
commit to a single exact SKU in the documentation. Treat "Actuonix L12/L16,
12 V, 20 N, 30 mm stroke" as the documented nameplate spec, not a verified
datasheet citation.

Power stage: each actuator is driven through a dedicated **L298N H-bridge
module** (3 modules total per README's BOM count, though the system uses 5
actuators — see discrepancy noted in
[`ASSUMPTIONS_GAPS.md`](ASSUMPTIONS_GAPS.md)), controlled by the Arduino Mega
2560 via PWM (speed/effort) and two digital direction pins per actuator
(`README.md` "Arquitectura del sistema", "Mapeo de pines"; `hardware/README.md`).

---

## 4. Sensors

| Field | Value | Source |
|---|---|---|
| Type | Resistive force sensor (FSR) | `README.md`, `docs/tesis.pdf` Ch. 3 |
| Model | **FSR402** (Interlink Electronics) | `README.md` BOM; `firmware/pruebaSensorFSR/pruebaSensorFSR.ino` header |
| Quantity | 5 (one per finger) | `README.md`; firmware `PIN_FSR[NUM_MOTORES]` |
| Signal conditioning | Voltage divider: 5 V → FSR402 → analog pin, with a **670 Ω** fixed resistor to GND | `README.md` "Cómo replicar"; `hardware/README.md`; `docs/tesis.pdf` §5.5, §6.6 |
| Read pins | Arduino Mega analog inputs A0–A4 | `README.md` pin mapping table |
| Sampling / filtering | 10-sample rolling average (`NUM_MUESTRAS = 10`), 1 ms delay between samples | `firmware/tesisNuria/tesisNuria.ino` `leerFSRPromediado()` |
| Placement/architecture | **One sensor per finger**, positioned at the finger's contact zone with the mechanism so it registers the finger's opposition force during actuation. Sensor location is mechanically integrated into the finger module, not on a separate glove layer | `docs/tesis.pdf` §3.3, §4.4, §5.3.2, §5.5 |
| What it measures | **Relative opposition/contact force indicator**, not a calibrated absolute force value. Explicitly **not** a clinical force measurement | `docs/tesis.pdf` §3.2, §3.7, §5.10, "Limitaciones y advertencias" in `README.md` |
| Position/angle sensing | **None.** The system has no position or angle sensors of any kind (no encoders, no IMU, no potentiometers) | `docs/tesis.pdf` §3.1, §5.10; `README.md` "Limitaciones y advertencias" |

### 4.1 Documented FSR calibration thresholds (firmware, prototype-specific)
From `firmware/tesisNuria/tesisNuria.ino` (identical thresholds replicated
across all 5 fingers as of the last commit):

| Constant | Value (raw ADC, 0–1023) | Meaning |
|---|---|---|
| `FSR_SIN_PRESION` | 150 | No-pressure baseline reading |
| `FSR_CONTACTO` | 230 | Contact-detected threshold |
| `FSR_PRESION_MAXIMA` | 450 | Maximum-pressure / release trigger |
| `FSR_LIBERADO_DE_MAXIMA` | 410 | Hysteresis floor below max (stop zone: 410–449) |

The thesis and both READMEs explicitly state these are **prototype- and
mounting-specific experimental values that must be recalibrated for any new
assembly** (`README.md` "Calibrar los sensores"; `docs/tesis.pdf` §5.5, §6.6,
§7.3). A dedicated firmware sketch, `firmware/pruebaSensorFSR/pruebaSensorFSR.ino`,
exists solely to print raw ADC value + estimated voltage for manual
calibration (rest / light-contact / max-tolerable readings).

### 4.2 What is NOT documented (sensors)
- No force-vs-ADC calibration curve (Newtons vs. raw counts) exists anywhere
  in the repo.
- No sensor datasheet, sensing area, or response-time spec beyond the generic
  "FSR402" model name.
- No repeatability/hysteresis measurement across units — the thesis explicitly
  states unit-to-unit variability exists but was not characterized
  numerically (`docs/tesis.pdf` §3.7, §5.10).
- No validation against an external reference force sensor
  (`docs/tesis.pdf` §5.10, §6.6, §7.3: *"no se validaron las lecturas con
  instrumentos externos"*).

---

## 5. Electronics / firmware / control logic

### 5.1 Electronics architecture
- **Microcontroller**: Arduino Mega 2560 (`README.md` BOM, "Arquitectura del
  sistema").
- **Power stage**: 3× L298N H-bridge modules (per README BOM line item; the
  system drives 5 actuators — see the noted discrepancy in
  [`ASSUMPTIONS_GAPS.md`](ASSUMPTIONS_GAPS.md)), powered from an **external
  12 V DC supply**, sized for ≥3 A to run all 5 actuators concurrently
  (`README.md` BOM and safety warnings).
- **Sensing**: 5× FSR402 in voltage-divider configuration with 670 Ω fixed
  resistors, read on Arduino analog pins A0–A4.
- **Prototyping platform**: circuit built and tested on a **breadboard**, not
  a dedicated PCB (`README.md` "Limitaciones y advertencias";
  `hardware/README.md`; `docs/tesis.pdf` §5.7, §6.5, §7.3). Schematic
  captured in Fritzing (`hardware/circuit/CircuitoTesis.fzz`, with PNG/SVG/PDF
  exports).
- **Common ground** is required across Arduino, all L298N modules, and the
  12 V supply for stable analog readings (`README.md`, `hardware/README.md`).

### 5.2 Pin mapping (main firmware, `tesisNuria.ino`)
| Finger | ENABLE (PWM) | IN1 | IN2 | FSR (analog) |
|---|:---:|:---:|:---:|:---:|
| Thumb (Pulgar) | D4 | D40 | D41 | A0 |
| Index (Índice) | D5 | D42 | D43 | A1 |
| Middle (Medio) | D6 | D44 | D45 | A2 |
| Ring (Anular) | D7 | D46 | D47 | A3 |
| Pinky (Meñique) | D8 | D48 | D49 | A4 |

Source: `README.md` pin table; matches `firmware/tesisNuria/tesisNuria.ino`
arrays `PIN_ENABLE`, `PIN_IN1`, `PIN_IN2`, `PIN_FSR`.

### 5.3 Control logic — main firmware (`firmware/tesisNuria/tesisNuria.ino`)
This is a **per-finger, independent finite-state machine** running on a
single Arduino Mega loop (all 5 fingers updated every loop iteration). There
is **no cross-finger coordination or shared control law** — each finger's
state machine is fully independent.

**States** (`enum EstadoMotor`):
1. `INICIALIZANDO` — On boot, extends all 5 actuators for a fixed
   **6000 ms** (`TIEMPO_EXTENSION_INICIAL`) at PWM 220
   (`PWM_EXTENSION_INICIAL`) to reach a known starting position. No sensor
   feedback used during this phase.
2. `CERRANDO` (closing/retracting) — Retracts the actuator. PWM is **linearly
   mapped down** from `PWM_RETRACCION_MAX` (170) to 0 as the FSR reading
   rises from `FSR_CONTACTO` (230) to `FSR_PRESION_MAXIMA` (450), via
   `map()` + `constrain()`. If the computed PWM falls below
   `PWM_MIN_UTIL` (70), it is forced to 0 (avoids ineffective/vibrating PWM).
   This is the closest thing to **"proportional assistance"** in the system —
   see §5.5 below for exact characterization of what this is and is not.
   Exits to `ABRIENDO` after a fixed **8000 ms** (`TIEMPO_CIERRE_COMPLETO`)
   timeout (assumed full stroke reached — **not based on a position sensor**).
3. `ABRIENDO` (opening/extending) — Extends the actuator at a **fixed** PWM
   of 200 (`PWM_APERTURA_MAX`) for up to **8000 ms**
   (`TIEMPO_APERTURA_COMPLETA`), then transitions back to `CERRANDO`.
4. `LIBERANDO_PRESION` (pressure release) — Triggered immediately whenever
   `FSR ≥ FSR_PRESION_MAXIMA` (450), from **any** other state (highest
   priority). Extends the actuator at PWM 200 (`PWM_LIBERACION`) to relieve
   pressure.
5. `DETENIDO_CERCA_DEL_MAXIMO` (stopped near maximum) — Triggered when
   `FSR_LIBERADO_DE_MAXIMA (410) ≤ FSR < FSR_PRESION_MAXIMA (450)`. Motor
   PWM forced to 0 (full stop, no retraction/extension) — this is the
   **hysteresis band** that prevents oscillation right at the pressure
   ceiling.

**Transition priority** (from `actualizarMotor()`, evaluated in this order
every loop iteration): **(1) release if at/above max pressure → (2) stop if
in the hysteresis band → (3) resume closing if coming from
release/stop → (4) otherwise continue the normal open/close cycle**
(`README.md` "Descripción del firmware"; `firmware/tesisNuria/tesisNuria.ino`
`actualizarMotor()`).

**Cycle timing is time-based, not position-based**: because there is no
end-of-travel sensor, the firmware simply assumes 8 s of closing/opening PWM
drive corresponds to a full actuator stroke. This is explicitly called out as
an approximation in the firmware's own header comment.

**Serial telemetry**: every 500 ms (`INTERVALO_SERIAL`), prints per-finger
FSR raw value, current state name, current PWM, and time-in-state, at
**115200 baud** (`firmware/tesisNuria/tesisNuria.ino` `imprimirEstadoGeneral()`;
matches the example output block in `README.md`/`firmware/README.md`).

### 5.4 Secondary firmware — adaptive cycle-timing test (index finger only)
`firmware/pruebaGuardadoMovimiento/pruebaGuardadoMovimiento.ino` implements a
**separate, experimental 9-state routine for the index finger only** (pin
map: ENABLE=D6, IN1=D42, IN2=D43, FSR=A1 — note this uses the *middle*
finger's ENABLE pin from the main firmware's table, but is a standalone
sketch not run concurrently with `tesisNuria.ino`):

1. Fully open the finger for a fixed **4000 ms** reference time
   (`TIEMPO_APERTURA_REFERENCIA`) — reduced from an earlier 8000 ms value per
   an in-code comment.
2. Fixed **500 ms** pause (`TIEMPO_ESPERA_FIJO`).
3. Close while **timing** how long it takes to reach `FSR_UMBRAL_FUERZA = 190`
   (raw ADC units), capped at **4000 ms** (`TIEMPO_MEDICION_MAXIMO`) and
   floored at **300 ms** (`TIEMPO_MINIMO_UTIL`) to reject noise-triggered
   near-zero measurements.
4. Store that measured time (`tiempoMedido`) as a **proxy for the finger's
   current functional range**.
5. Run **5 consecutive cycles** (`CICLOS_ENTRE_MEDICION`) of open/close using
   that stored time as the open and close duration (with a release-on-threshold
   safety check during the closing phase, using a margin of
   `FSR_MARGEN_LIBERACION = 40` below the threshold, i.e. releases until FSR
   drops back to 150).
6. After 5 cycles, re-measure the threshold time from scratch and repeat.

This is explicitly described by the authors as **"a strategy for organizing a
progressive rehabilitation session based on periodic measurements, not a
continuously-sensed control during the movement"** and **"not a clinically
validated adaptive control"** (`docs/tesis.pdf` §5.9, §6.7, `README.md`
"pruebaGuardadoMovimiento"). It was tested only qualitatively on the index
finger of a single healthy test hand (see §6 below).

### 5.5 Characterization of the control law — precise language
Because the user's request specifically asks about "proportional assistance,"
it is important to state precisely what is and is not implemented, per the
source material itself:

- **What exists**: a **PWM ramp-down proportional to FSR reading** during the
  closing phase only (`calcularPWMRetraccion()` in `tesisNuria.ino`), which
  linearly reduces motor drive strength as the finger approaches the pressure
  ceiling. This is a **proportional element inside a threshold/hysteresis
  safety logic**, not a full closed-loop force or position controller.
- **What does NOT exist** (explicitly stated by the authors, not inferred):
  - No position/angle feedback loop of any kind (`docs/tesis.pdf` §3.1,
    §5.10).
  - No model-based, adaptive, or learning control
    (`docs/tesis.pdf` §5.9: *"No se considera un control adaptativo en
    sentido estricto, ya que no estima parámetros del usuario ni modifica un
    modelo dinámico interno"*).
  - No intent-detection in the sense of predicting user movement intention
    (e.g., no EMG, no user-command interface). The system reacts only to
    measured opposition force during an actuator-driven cycle that the
    device itself initiates — the "intent" is not inferred from the user, it
    is a **safety threshold reaction**, not a volitional-intent detector.
    The thesis explicitly reviews EMG-based intent detection as *related
    work* (§2.3.6) and states the prototype does **not** use it
    (`docs/tesis.pdf` §2.3.6, §3.1).
  - No closed-loop force control to a force setpoint — only a binary/ternary
    threshold response (continue / ramp down / stop / release).

**Conclusion for control-law claims**: describe this system as *"threshold-based
safety logic with a proportional PWM ramp-down near the pressure limit"*, not
as *"proportional myoelectric or intent-based assistance."* Any IAC-EVA
document that uses the phrase "proportional assistance" or "intent detection"
must qualify it exactly as above to avoid overstating the validated system.

---

## 6. BOM (as documented in `README.md`, `hardware/README.md`)

### 6.1 Electronics
| Qty | Component | Model/notes | Source |
|:---:|---|---|---|
| 1 | Microcontroller | Arduino Mega 2560 | `README.md` BOM |
| 5 | Linear actuators | Actuonix L12/L16, 12 V, 20 N, 30 mm stroke (or equivalents) | `README.md` BOM |
| 5 | Resistive pressure sensors | FSR402 (Interlink Electronics) | `README.md` BOM |
| 3 | H-bridge modules | L298N | `README.md` BOM (states "one per actuator" in prose, but lists qty 3 for 5 actuators — see discrepancy note below) |
| 5 | Fixed resistors | 670 Ω (FSR voltage divider) | `README.md` BOM |
| 1 | Power supply | 12 V DC, ≥3 A recommended | `README.md` BOM |
| 1 | Breadboard, jumpers, AWG 22 wire | — | `README.md` BOM |

> **Discrepancy note** (not resolved by the source material): the BOM table
> lists **3** L298N modules with the annotation "uno por actuador" (one per
> actuator), but there are **5** actuators. This inconsistency exists in the
> repository as-is; it is flagged, not resolved, in
> [`ASSUMPTIONS_GAPS.md`](ASSUMPTIONS_GAPS.md).

### 6.2 Mechanical / structural
- PLA or PETG filament (rapid iterations).
- Resin (SLA/MSLA) for the final moving mechanism parts.
- Velcro (adjustable fastening).
- Foami / EVA foam (soft skin interface).
- M2/M3 screws, shafts and end caps (see `hardware/stl/`).

(`README.md` "Lista de materiales (BOM)")

### 6.3 Mass / power budget
**No system-level mass or power budget table exists in the repo.** No
per-component mass values, no total device mass, no measured current draw,
no battery/runtime figures. The only power-related figure is the
**recommended supply capacity (≥3 A at 12 V)**, which is a sizing
recommendation, not a measured consumption value.
See [`ASSUMPTIONS_GAPS.md`](ASSUMPTIONS_GAPS.md).

---

## 7. Experiments — what was measured, methods, results, limitations

### 7.1 Test subject and scope (critical caveat)
- Tests were performed on **a single real, healthy hand belonging to a person
  close to the project**, with the prototype's dimensions adjusted to that
  person (`docs/tesis.pdf` §6.0 intro, §6.1, §6.3, §6.10).
- **No patients, no clinical trial, no IRB/ethics protocol, no comparison
  group.** Explicitly stated: *"no se realizaron pruebas clínicas ni ensayos
  con pacientes reales"* (`docs/tesis.pdf` §6, opening paragraph).
- All tests are described by the authors as **qualitative and preliminary**
  (`docs/tesis.pdf` §6.1: *"En todos los casos, las pruebas fueron
  cualitativas"*).

### 7.2 Test groups actually performed
1. **Modular single-finger tests** (index finger) — Compared the discarded
   worm-screw/PLA-PETG version against the final linear-actuator/resin
   version. **Result**: worm-screw version jammed / high friction even after
   sanding; abandoned. Resin + linear actuator version worked acceptably on
   the single finger (`docs/tesis.pdf` §6.2).
2. **Full-hand assembly tests** — Verified the 5-finger assembly could open
   and close "in a coordinated manner." Ergonomic adjustments (foami padding,
   strap repositioning, per-finger alignment) were made iteratively during
   this phase (`docs/tesis.pdf` §6.3, §6.4).
3. **Electronics/actuator checks** — Found that some Arduino Mega pins were
   possibly damaged/non-functional; fixed by reassigning pins. Verified
   actuator extend/retract direction before mounting on the hand
   (`docs/tesis.pdf` §6.5).
4. **Cyclic adaptive-timing test** (index finger only, using
   `pruebaGuardadoMovimiento.ino`) — Described as a qualitative validation of
   the block-based adaptive-cycle routine (§5.4 above)
   (`docs/tesis.pdf` §6.7).

### 7.3 Results — precisely as stated (no embellishment)
- The full hand **"achieved opening and closing of all five fingers in a
  coordinated manner"** — a qualitative, observational result, not a
  quantitative one (`docs/tesis.pdf` §6.3, §6.8).
- The material/actuator change (PLA/PETG+worm-screw → resin+linear-actuator)
  is called out as the most significant outcome of the test phase
  (`docs/tesis.pdf` §6.8).
- Two demonstration videos exist (external YouTube links, not repo assets):
  "Prueba sin sensores FSR" (https://youtu.be/ez9ZWNlQk38) and "Prueba con
  sensores FSR" (https://youtube.com/shorts/3dVblkjnkpI) (`README.md`
  "Videos de demostración").
- **No numeric results exist**: no force values (N), no angles (°), no
  cycle counts to failure, no repeatability statistics, no response-time
  measurements, no statistical analysis of any kind. This is explicitly
  confirmed by the authors: *"No se midieron fuerzas, ángulos, tiempos de
  respuesta, número de ciclos sin falla ni repetibilidad del movimiento"*
  (`docs/tesis.pdf` §6.9).
- No external reference instrument (load cell, goniometer, motion capture)
  was used at any point to validate the FSR or actuator behavior
  (`docs/tesis.pdf` §5.10, §6.6, §6.9).

### 7.4 Experimental evidence strength — explicit assessment
**Evidence level: engineering feasibility demonstration only, single
non-clinical subject, qualitative/observational, non-instrumented, not
statistically analyzed, not peer-reviewed beyond the thesis committee.**
There is **no quantitative or statistical evidence** in this repository that
would support therapeutic-efficacy, force-accuracy, or comfort claims for the
device. Any IAC/EVA document must not imply otherwise.

---

## 8. Photos / figures available

All images live in `docs/images/` and `hardware/circuit/` (duplicated PNG).
Full descriptions and paths are catalogued in
[`DATA_INVENTORY.md`](DATA_INVENTORY.md). Summary of what each **shows**:

| File | Shows |
|---|---|
| `cad-mecanismo-completo.png` | Full CAD assembly of the mechanism (Fusion 360 render) |
| `cad-componente-falange.png` | CAD of a single phalange/finger-module component |
| `implementacion-mano-completa-armada.jpeg` | Photo of the fully assembled prototype on a hand |
| `circuito-fisico-protoboard.jpeg` | Photo of the physical breadboard circuit |
| `prototipo-mano-tornillo-sinfin.png` | Early iteration: hand prototype with worm-screw actuation |
| `prototipo-mano-actuadores-lineales.png` | Final iteration: hand prototype with commercial linear actuators |
| `prototipo-dedo-pla-tornillo-sinfin.jpeg` | Single-finger PLA prototype with worm-screw drive (thesis Fig. 5.1) |
| `implementacion-petg-vs-resina.jpeg` | Side-by-side finish comparison: PETG vs. resin print (thesis Fig. 5.2) |
| `diagrama-flujo-codigo-principal.png` | Flowchart of the main 5-finger control firmware |
| `diagrama-flujo-prueba-ciclos-indice.png` | Flowchart of the index-finger adaptive-cycle test routine |
| `diagrama-fritzing-circuito-completo.png` | Full Fritzing wiring diagram (Arduino, L298N×3/5, actuators, FSRs) |
| `metodologia.jpg` | Methodology diagram (referenced only in the images folder; not linked from README) |
| `logo-ITAM.png` | Institutional logo (ITAM), used for document branding only, not technical content |

No photographs of a force/load-cell test rig, no photos with measurement
overlays (angle markers, force readouts), and no video with on-screen
telemetry/data overlay were found.

---

## 9. Explicit list of what was NOT tested or NOT documented

This section exists so no one has to infer gaps from silence elsewhere in
this document. Compiled from `docs/tesis.pdf` §5.10, §6.9, §7.3 and cross-
checked against README files.

- **No clinical or patient testing** of any kind.
- **No quantitative measurements**: no force (N), no torque, no joint angle
  (°), no velocity, no cycle-count-to-failure, no repeatability statistics.
- **No statistical analysis** (no sample size beyond n=1 hand, no error bars,
  no significance testing).
- **No external reference instrumentation** used to validate FSR readings or
  actuator behavior (no load cell, no calibrated force gauge, no goniometer,
  no motion capture).
- **No force-vs-ADC calibration curve** for the FSR402 sensors.
- **No total device mass** measurement or estimate.
- **No measured power/current consumption** (only a recommended supply
  sizing of ≥3 A at 12 V).
- **No backdrivability test or measurement** of the actuator or mechanism.
- **No mechanical durability / fatigue / cycle-life testing.**
- **No PCB** — electronics remain on breadboard; explicitly flagged as a
  robustness/reliability limitation by the authors.
- **No position/angle sensing** of any kind (no encoders, no IMU, no
  potentiometers) — acknowledged as a design limitation, not an oversight.
- **No formal, documented sensor calibration procedure** — thresholds are
  stated as "experimental values from the built prototype" that need
  re-calibration for any other assembly.
- **No user/patient comfort survey or ergonomic scoring** — ergonomic
  adjustments were made ad hoc during assembly, not measured.
- **No enclosure/casing** for electronics — components sit on an external
  surface during testing.
- **No software or firmware unit tests, no version-tagged firmware releases.**
