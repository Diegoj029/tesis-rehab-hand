# Validated Existing System vs. Proposed EVA Adaptation

> Two-column separation of fact vs. proposal. The **left column** contains
> only claims traceable to a specific file in this repository (thesis
> "Dispositivo Rehabilitador Mecatrónico para Artritis," ITAM 2026, by Nuria
> Hernández Alás and Diego Pérez Reyes). The **right column ("EVA — TBD")**
> is intentionally left as placeholders: **no EVA-glove design decisions,
> numbers, or claims have been made yet.** This file exists to prevent
> conflating the validated rehab prototype with any future IAC/EVA glove
> concept. Do not fill in the right column with invented values — every
> future entry there must eventually cite its own source (a new design doc,
> a new test, or an explicit engineering assumption clearly marked as such).

Source-path citations use the same convention as
[`ENGINEERING_SUMMARY.md`](ENGINEERING_SUMMARY.md).

---

## Mechanical architecture

| Aspect | VALIDATED — Existing rehab prototype | EVA glove adaptation |
|---|---|---|
| Mounting location | Dorsal (back-of-hand), actuators on top of the palm/hand dorsum (`docs/tesis.pdf` §4.5) | TBD |
| Actuation per finger | 1 linear actuator per finger, actuates proximal phalanx; middle/distal move passively via linkage geometry (`docs/tesis.pdf` §4.3) | TBD |
| Kinematic principle | Planar mechanism with virtual centers of rotation (no physical hinge at anatomical joint axis) (`docs/tesis.pdf` §4.2) | TBD |
| Structural material (final) | Resin (SLA/MSLA) for moving finger modules (`README.md`; `docs/tesis.pdf` §5.3.1) | TBD |
| Structural material (early iterations) | PLA / PETG (`README.md`; `docs/tesis.pdf` §5.4) | TBD |
| Skin interface | Foami (EVA foam) padding at contact points (`README.md` BOM; `docs/tesis.pdf` §5.3.4) | TBD |
| Fastening | Adjustable Velcro straps (`README.md`; `docs/tesis.pdf` §5.3.4) | TBD |
| CAD tool | Autodesk Fusion 360, native `.f3d` files (`hardware/cad/`) | TBD |
| Formal drawings / tolerances / FEA | Not present in repo (UNKNOWN) | TBD |
| Assembled device mass | UNKNOWN — not documented anywhere | TBD |
| Overall dimensions | UNKNOWN — only "fit to test subject's hand," no numeric dimensions | TBD |
| Range of motion (angular) | UNKNOWN — no angle sensor exists; only 30 mm linear actuator stroke is documented | TBD |
| Backdrivability | UNKNOWN / not characterized | TBD |

## Actuators

| Aspect | VALIDATED — Existing rehab prototype | EVA glove adaptation |
|---|---|---|
| Type | Commercial linear actuator | TBD |
| Model family | "Actuonix L12 / L16 (or equivalents)" (`README.md` BOM) — exact SKU not committed in docs | TBD |
| Voltage | 12 V DC (`README.md`; firmware header comment) | TBD |
| Rated force | 20 N (`README.md`; firmware header comment) | TBD |
| Stroke | 30 mm (`README.md`; `docs/tesis.pdf` §5.6) | TBD |
| Quantity | 5 (one per finger) (`README.md`) | TBD |
| Mass per actuator | UNKNOWN | TBD |
| Measured current draw | UNKNOWN (only a system-level supply sizing recommendation of ≥3 A @ 12 V exists) | TBD |
| End-of-travel sensing | None; approximated by an 8 s fixed timeout in firmware (`firmware/tesisNuria/tesisNuria.ino`) | TBD |
| Power stage | L298N H-bridge module(s), external 12 V supply (`README.md`) | TBD |

## Sensors

| Aspect | VALIDATED — Existing rehab prototype | EVA glove adaptation |
|---|---|---|
| Type | Resistive force sensor (FSR) | TBD |
| Model | FSR402, Interlink Electronics (`README.md` BOM) | TBD |
| Quantity/placement | 1 per finger, mounted at the finger's mechanical contact zone with the device (`docs/tesis.pdf` §3.3, §5.5) | TBD |
| Signal conditioning | Voltage divider with 670 Ω fixed resistor to GND, read on Arduino analog pin (`README.md`; `hardware/README.md`) | TBD |
| Filtering | 10-sample rolling average, 1 ms/sample (`firmware/tesisNuria/tesisNuria.ino`) | TBD |
| What it measures | Relative/qualitative opposition indicator; explicitly **not** a calibrated absolute force (`docs/tesis.pdf` §3.2, §3.7) | TBD |
| Force calibration curve (N vs. ADC) | Does not exist (UNKNOWN) | TBD |
| Position/angle sensing | None present in the system (`docs/tesis.pdf` §3.1, §5.10) | TBD |
| Unit-to-unit variability | Acknowledged qualitatively, never measured (`docs/tesis.pdf` §3.7) | TBD |

## Electronics / firmware / control

| Aspect | VALIDATED — Existing rehab prototype | EVA glove adaptation |
|---|---|---|
| Microcontroller | Arduino Mega 2560 (`README.md`) | TBD |
| Circuit implementation | Breadboard prototype, no PCB (`README.md`; `docs/tesis.pdf` §5.7) | TBD |
| Control architecture | 5 independent per-finger finite-state machines, no cross-finger coordination (`firmware/tesisNuria/tesisNuria.ino`) | TBD |
| Cycle timing | Fixed time-based (8 s close / 8 s open), not position-based (`firmware/tesisNuria/tesisNuria.ino`) | TBD |
| Force-responsive behavior | PWM ramp-down proportional to FSR reading during closing, plus threshold-based stop/release states (`firmware/tesisNuria/tesisNuria.ino` `calcularPWMRetraccion()`) | TBD |
| "Intent detection" | **Not implemented.** No EMG, no volitional-intent inference; the system reacts to measured opposition force during a device-initiated cycle only (`docs/tesis.pdf` §2.3.6, §3.1, §5.9) | TBD |
| Adaptive control (formal) | **Not implemented.** Authors explicitly state it is *not* a clinically validated adaptive control (`docs/tesis.pdf` §5.9) | TBD |
| Adaptive-cycle-timing experiment | Index-finger-only, block-based re-measurement of a time-to-threshold proxy every 5 cycles, tested qualitatively (`firmware/pruebaGuardadoMovimiento/pruebaGuardadoMovimiento.ino`; `docs/tesis.pdf` §5.9, §6.7) | TBD |
| Serial telemetry | 115200 baud, per-finger status every 500 ms (`firmware/tesisNuria/tesisNuria.ino`) | TBD |

## BOM / mass / power

| Aspect | VALIDATED — Existing rehab prototype | EVA glove adaptation |
|---|---|---|
| Full electronics BOM | Documented in `README.md` (Arduino Mega, 5 actuators, 5 FSR402, L298N modules [qty inconsistency: 3 listed vs. 5 actuators — see `ASSUMPTIONS_GAPS.md`], 5×670 Ω resistors, 12 V supply) | TBD |
| Mechanical BOM w/ dimensions | Not present (only STL/CAD file list, no dimensioned BOM) | TBD |
| Total mass | UNKNOWN | TBD |
| Total power/current budget | UNKNOWN (only supply sizing guidance: ≥3 A @ 12 V) | TBD |

## Experiments

| Aspect | VALIDATED — Existing rehab prototype | EVA glove adaptation |
|---|---|---|
| Test subject(s) | One real, healthy hand, dimensions fit to that person (`docs/tesis.pdf` §6.1, §6.3) | TBD |
| Clinical/patient testing | None performed (`docs/tesis.pdf` §6 intro) | TBD |
| Test type | Qualitative/observational only, no instrumentation (`docs/tesis.pdf` §6.1) | TBD |
| Quantitative results (force, angle, timing, repeatability) | None exist (`docs/tesis.pdf` §6.9) | TBD |
| Statistical analysis | None performed | TBD |
| External reference instrumentation used | None (no load cell, no goniometer, no motion capture) (`docs/tesis.pdf` §5.10, §6.6, §6.9) | TBD |
| Demonstration media | 2 external YouTube videos (no repo-hosted raw data) (`README.md`) | TBD |
| Evidence strength | Engineering feasibility demonstration only, n=1, non-instrumented, non-clinical (see `ENGINEERING_SUMMARY.md` §7.4) | TBD |

## Licensing / provenance

| Aspect | VALIDATED — Existing rehab prototype | EVA glove adaptation |
|---|---|---|
| Software license | MIT (`LICENSE`) | TBD |
| Hardware/CAD/docs license | CC BY-NC-SA 4.0 (`LICENSE`) | TBD |
| Medical-device status | Explicitly **not** a certified medical device, no clinical validation (`LICENSE`, `README.md`) | TBD |
| Authors | Nuria Hernández Alás, Diego Pérez Reyes; advisor Dr. José Guadalupe Romero Velázquez (`README.md`; `docs/tesis.pdf` title page) | TBD |

---

## How to use this file going forward

When the EVA-glove adaptation work begins, each "TBD" cell should be replaced
with either:
1. A cited fact from a new EVA-specific design document or test (with its own
   file path), or
2. An explicit, clearly-labeled **design assumption/proposal** (never
   presented as if it were measured or validated).

Do not backfill this table from memory, intuition, or generic
industry specs — that would defeat the purpose of this document.
