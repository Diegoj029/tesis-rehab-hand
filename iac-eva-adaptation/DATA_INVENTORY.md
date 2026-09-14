# Data Inventory

Complete inventory of every dataset, figure, table, thesis file, G-code, STL,
CAD, and schematic found in the repository as of commit `d8b0fc2`
("Videos agregados") on branch `main`. Paths are relative to the repository
root. This file is the reference index used by `ENGINEERING_SUMMARY.md`,
`VALIDATED_VS_PROPOSED.md`, and `ASSUMPTIONS_GAPS.md`.

No numerical datasets (CSV/logs of force, angle, or time-series sensor data)
were found anywhere in the repository. All "data" is either firmware source
code, CAD/STL/G-code geometry, a schematic, images, or the thesis PDF text.

---

## 1. Root-level documentation

| Path | Type | Description |
|---|---|---|
| `README.md` | Markdown | Main project README: summary, features, BOM, system architecture, pin mapping, replication guide, firmware description, tests performed, limitations, future work, citation, license, acknowledgments. |
| `LICENSE` | Text | MIT license for software; CC BY-NC-SA 4.0 for hardware/CAD/docs; explicit "not a certified medical device" warning. |
| `.gitignore` | Text | Standard ignore rules (not analyzed further; not relevant to technical content). |

## 2. `docs/`

| Path | Type | Size | Description |
|---|---|---|---|
| `docs/tesis.pdf` | PDF | 19.7 MB, 102 pages | Full compiled thesis: "Dispositivo Rehabilitador Mecatrónico para Artritis" (ITAM, 2026). Contains: Ch.1 Introduction (problem statement, justification, objectives, scope), Ch.2 State of the art (6 commercial/experimental hand-rehab devices reviewed + comparison table), Ch.3 Sensors & rehabilitation (FSR theory, placement rationale, limitations), Ch.4 Mechanism design (virtual rotation centers, actuator placement, CAD iteration, worm-screw→linear-actuator pivot), Ch.5 Implementation (materials, actuator/sensor integration, electronics, assembly), Ch.6 Tests (modular finger tests, full-hand tests, electronics debugging, cyclic adaptive test, preliminary results, limitations), Ch.7 Conclusions (objectives review, contributions, limitations, future work), Appendix A (code repository pointer, firmware flowcharts, wiring diagram), References (24 citations). Extracted in full with `pdftotext -layout` for this analysis. |
| `docs/images/cad-mecanismo-completo.png` | Image (PNG) | 1.6 MB | Full CAD assembly render of the finger/hand mechanism (Fusion 360). Referenced in `README.md` gallery and corresponds to thesis Figure 4.6. |
| `docs/images/cad-componente-falange.png` | Image (PNG) | 370 KB | CAD render of an individual phalange/finger-module component. Referenced in `README.md` gallery; corresponds to thesis Figure 4.5. |
| `docs/images/circuito-fisico-protoboard.jpeg` | Image (JPEG) | 2.2 MB | Photo of the physical breadboard circuit (Arduino Mega, L298N modules, wiring). Referenced in `README.md` gallery; corresponds to thesis Figure 5.5. |
| `docs/images/diagrama-flujo-codigo-principal.png` | Image (PNG) | 407 KB | Flowchart of the main 5-finger control firmware (`tesisNuria.ino`). Referenced in `README.md` and `firmware/README.md`; corresponds to thesis Figure A.1. |
| `docs/images/diagrama-flujo-prueba-ciclos-indice.png` | Image (PNG) | 311 KB | Flowchart of the index-finger adaptive cycle-timing test routine (`pruebaGuardadoMovimiento.ino`). Referenced in `README.md` and `firmware/README.md`; corresponds to thesis Figure A.2. |
| `docs/images/diagrama-fritzing-circuito-completo.png` | Image (PNG) | 719 KB | Full Fritzing-exported wiring diagram (duplicate also present at `hardware/circuit/diagrama-fritzing-circuito-completo.png`). Referenced in `README.md` and `hardware/README.md`; corresponds to thesis Figure A.3/A.4. |
| `docs/images/implementacion-mano-completa-armada.jpeg` | Image (JPEG) | 2.0 MB | Photo of the fully assembled prototype mounted on a hand. Referenced in `README.md` gallery. |
| `docs/images/implementacion-petg-vs-resina.jpeg` | Image (JPEG) | 2.7 MB | Side-by-side finish/definition comparison between a PETG-printed part and a resin-printed part. Corresponds to thesis Figure 5.2. Not directly linked from `README.md` (present in folder only). |
| `docs/images/logo-ITAM.png` | Image (PNG) | 22 KB | Institutional logo (Instituto Tecnológico Autónomo de México). Used for document branding in `README.md` header. Not technical content. |
| `docs/images/metodologia.jpg` | Image (JPG) | 25 KB | Methodology diagram. Present in the images folder but not linked from `README.md` or explicitly referenced in the extracted thesis text; likely used in a defense presentation or draft not included in this repo. |
| `docs/images/prototipo-dedo-pla-tornillo-sinfin.jpeg` | Image (JPEG) | 1.8 MB | Photo of the first single-finger prototype: PLA print with motor + worm-screw actuation. Corresponds to thesis Figure 5.1. Not directly linked from `README.md` (present in folder only). |
| `docs/images/prototipo-mano-actuadores-lineales.png` | Image (PNG) | 1.6 MB | Photo/render of the final hand prototype iteration using commercial linear actuators. Referenced in `README.md` gallery. |
| `docs/images/prototipo-mano-tornillo-sinfin.png` | Image (PNG) | 1.8 MB | Photo/render of the discarded early hand prototype iteration using motor + worm-screw actuation. Referenced in `README.md` gallery. |

## 3. `firmware/`

| Path | Type | Size | Description |
|---|---|---|---|
| `firmware/README.md` | Markdown | 4.8 KB | Firmware-specific documentation: sketch list, `arduino-cli` compile/upload commands, key firmware parameters, control-state table, serial monitor example output, flowchart references, note about a fixed typo (`pinFSR = A;` → `A0`) in the copy of `pruebaSensorFSR.ino` included here. |
| `firmware/tesisNuria/tesisNuria.ino` | Arduino sketch (C++) | 11.6 KB | **Main control firmware.** Independent 5-state finite-state machine per finger (`INICIALIZANDO`, `CERRANDO`, `ABRIENDO`, `LIBERANDO_PRESION`, `DETENIDO_CERCA_DEL_MAXIMO`), FSR-based threshold/hysteresis safety logic with a proportional PWM ramp-down during closing, fixed 8 s open/close cycle timing, 10-sample FSR averaging, serial telemetry at 115200 baud every 500 ms. Contains all numeric control constants (pin maps, PWM levels, FSR thresholds, timing constants) — see `parameters/rehab_prototype_params.json`. |
| `firmware/pruebaGuardadoMovimiento/pruebaGuardadoMovimiento.ino` | Arduino sketch (C++) | 12.4 KB | **Experimental index-finger-only adaptive cycle-timing test.** 9-state routine that measures time-to-force-threshold, then reuses that time for 5 consecutive open/close cycles before re-measuring. Contains its own set of constants (thresholds, timing, margins) distinct from the main firmware. |
| `firmware/pruebaSensorFSR/pruebaSensorFSR.ino` | Arduino sketch (C++) | 847 B | **Minimal FSR characterization sketch.** Reads a single FSR (A0), prints raw ADC value (20-sample average) and estimated voltage over serial at 115200 baud. Used for manual per-sensor calibration (rest/contact/max readings) before entering values into the main firmware's threshold constants. |

## 4. `hardware/`

| Path | Type | Size | Description |
|---|---|---|---|
| `hardware/README.md` | Markdown | 5.0 KB | Hardware-specific documentation: CAD file list, STL part list with function notes, print-material recommendations (resin vs. PLA vs. PETG), G-code example, circuit file list, electrical summary, pin-mapping table (duplicate of README.md), electrical safety warnings. |
| `hardware/cad/Exo_V1_v30.f3d` | Autodesk Fusion 360 native file | 15.3 MB | Iterative CAD model, "revision 30." Binary/proprietary format — not text-parsable without Fusion 360. Contains the parametric mechanism design (dimensions not extractable without the application). |
| `hardware/cad/Exo_V1_tesis_v1.f3d` | Autodesk Fusion 360 native file | 15.0 MB | Final CAD model as delivered with the thesis. Same format limitations as above. |
| `hardware/circuit/CircuitoTesis.fzz` | Fritzing native file | 134 KB | Editable Fritzing project containing the full electrical schematic (Arduino Mega, 3–5 L298N modules, 5 linear actuators, 5 FSR402 + 670 Ω dividers, external 12 V supply). |
| `hardware/circuit/diagrama-electronica-fritzing-preview.pdf` | PDF export | 62 KB | PDF-exported view of the Fritzing schematic. |
| `hardware/circuit/diagrama-electronica-fritzing-preview.svg` | Vector image (SVG) | 21 KB | SVG-exported view of the Fritzing schematic. |
| `hardware/circuit/diagrama-fritzing-circuito-completo.png` | Raster image (PNG) | 719 KB | PNG-exported view of the Fritzing schematic (duplicate of the `docs/images/` copy). |
| `hardware/gcode/Dorso_PLA_5h12m.gcode` | G-code | 15.6 MB | Example slicer output for printing the dorsal base (`Dorso_V2`) in PLA. Filename encodes the documented print-time estimate: **≈5 h 12 min**. |
| `hardware/stl/Dorso.stl` | STL mesh | 1.9 MB | Original (V1) dorsal base. |
| `hardware/stl/Dorso_V2.stl` | STL mesh | 2.0 MB | **Final** dorsal base that holds the 5 actuators. |
| `hardware/stl/dedo1.stl` | STL mesh | 80 KB | Finger module subpart, version 1. |
| `hardware/stl/dedo1_1.stl` … `dedo1_7.stl` | STL meshes | 23–80 KB each | Sub-parts/revisions of the version-1 finger module (7 files). |
| `hardware/stl/dedo2_2.stl` | STL mesh | 58 KB | Second finger module, revision 2. |
| `hardware/stl/dedo3_2.stl` | STL mesh | 58 KB | Third finger module, revision 2. |
| `hardware/stl/pulgar_1.stl` | STL mesh | 46 KB | Thumb sub-module 1. |
| `hardware/stl/pulgar_2.stl` | STL mesh | 45 KB | Thumb sub-module 2. |
| `hardware/stl/pulgar_3.stl` | STL mesh | 27 KB | Thumb sub-module 3. |
| `hardware/stl/Eje9M.stl` | STL mesh | 196 KB | 9 mm shaft. |
| `hardware/stl/Eje12M.stl` | STL mesh | 180 KB | 12 mm shaft. |
| `hardware/stl/Eje15M.stl` | STL mesh | 175 KB | 15 mm shaft. |
| `hardware/stl/TaponEje.stl` | STL mesh | 65 KB | Shaft retainer/end cap. |
| `hardware/stl/Acople motor.stl` | STL mesh | 53 KB | Coupling between actuator and finger mechanism. |
| `hardware/stl/CaseMotor.stl` | STL mesh | 29 KB | Motor housing for the **first** (discarded, worm-screw) prototype; not used in the final linear-actuator version. |
| `hardware/stl/Lineal1.stl` | STL mesh | 20 KB | Linear guide/transmission element. |
| `hardware/stl/dedos.7z` | Compressed archive | 109 KB | Packaged bundle of finger-part variants. Not decompressed for this analysis (contents inferred from `hardware/README.md` description only). |
| `hardware/stl/pulgar.zip` | Compressed archive | 167 KB | Packaged bundle of thumb-part variants. Not decompressed for this analysis. |
| `hardware/stl/Ejes_ExoMano.rar` | Compressed archive | 107 KB | Packaged bundle of shaft variants. Not decompressed for this analysis (RAR format). |

## 5. Tables found inside `docs/tesis.pdf`

| Location (thesis) | Table | Description |
|---|---|---|
| §2.4, Table 2.1 | "Comparación general de dispositivos rehabilitadores de mano revisados" | Compares 7 reviewed devices/architectures (Gloreha Sinfonia, Hand of Hope, CyberGrasp, HANDEXOS, pneumatic exoskeleton, circuitous-joint exoskeleton, ExoK'ab, EMG-driven system) across actuation type, sensorization, main advantage, main limitation. This is a **literature-review comparison table**, not data from the built prototype. |

No other numeric or tabulated experimental-results tables exist in the
thesis. Chapter 6 ("Pruebas") is entirely prose-based, qualitative
description — confirmed by full-text extraction and keyword search for
mass/force/dimension terms (see `ASSUMPTIONS_GAPS.md` for the exact search
methodology).

## 6. External (non-repository) media referenced

| Reference | Type | Description |
|---|---|---|
| `https://youtu.be/ez9ZWNlQk38` | YouTube video | "Prueba sin sensores FSR" — demonstration video, referenced in `README.md`. Not a repo asset; not analyzed as part of this documentation (no video file present in the repo). |
| `https://youtube.com/shorts/3dVblkjnkpI` | YouTube video | "Prueba con sensores FSR" — demonstration video, referenced in `README.md`. Not a repo asset. |

## 7. Explicitly absent data types

Searched for and **not found** anywhere in the repository:
- CSV/log files with sensor or actuator time-series data.
- A dimensioned/quantitative mechanical BOM (with lengths, masses, etc.).
- A force-calibration table or curve for the FSR402 sensors.
- Any statistical analysis file, spreadsheet, or notebook.
- Any firmware version tags/releases beyond the single commit history.
- Photographs or videos with on-screen force/angle/telemetry overlays.
