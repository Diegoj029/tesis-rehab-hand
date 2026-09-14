# Assumptions & Gaps Blocking EVA Claims

This document lists every gap in the validated source material that would
**block** a credible technical claim about adapting this system to an "EVA
glove" concept for an IAC paper. For each gap: what is missing, why it
matters for an EVA adaptation, and what was searched to confirm the gap
(so the search is auditable and not just an assertion of ignorance).

**Ground rule applied throughout this analysis:** the only place "EVA"
appears in the entire repository (README, hardware docs, firmware, thesis
PDF) is as **"foami / espuma EVA"** — i.e., **EVA foam**, a soft padding
material used as a skin interface (`README.md` BOM: *"Foami / espuma EVA
como interfaz blanda entre las piezas rígidas y la piel"*;
`docs/tesis.pdf` §5.3.1, §5.3.4). **There is no "EVA glove" of any kind in
the source repository.** This confirms that any EVA-glove concept for the
IAC paper is a **new proposal**, not a documented or validated variant of
the thesis device. This distinction must be stated explicitly and
prominently in any downstream IAC document.

Search methodology used to confirm gaps below: full-text extraction of
`docs/tesis.pdf` (102 pages, `pdftotext -layout`) plus keyword grep across
the extracted text and all `README.md`/`hardware/README.md`/`firmware/README.md`
files for terms including: `peso`, `gramos`, `kg`, `masa`, `potencia`,
`corriente`, `amperios`, `watts`, `dimensiones`, `mm x`, `cm x`, `fuerza`,
`newton`, `backdriv`, `Actuonix`, `20 N`. Results of each search are cited
inline below.

---

## 1. Mass (device, per-component)

**Gap.** No total device mass, no per-finger-module mass, no dorsal-base
mass, no actuator mass is documented anywhere.

**Search performed.** Grepped the full extracted thesis text and all
READMEs for `peso`, `gramos`, `kg`, `masa`. Every hit found (e.g.
`docs/tesis.pdf` lines 514, 911, 913, 978, 984, 999, 1273, 2113) is a
**qualitative** statement about design trade-offs ("actuación remota puede
disminuir la masa," "reduce el peso," "distribuir mejor el peso") — none
contain a numeric value.

**Why it blocks EVA claims.** Any comfort, wearability, fatigue, or
form-factor comparison for an EVA glove needs a mass baseline from the
validated device to compare against (or explicitly state there is none).
Without it, statements like "the EVA glove is lighter than the validated
prototype" cannot be substantiated even qualitatively with numbers.

**What would resolve it.** Weighing the physical assembled prototype (if
it still exists) or the individual actuators/printed parts; there is no
way to derive this from CAD files without opening `.f3d` in Fusion 360 and
reading material densities, which were not verified as part of this
analysis.

---

## 2. Force/torque delivered to the finger (transmitted, not actuator-rated)

**Gap.** The actuator's *rated* force (20 N) is documented, but there is
**no measurement or estimate of the force actually delivered to the
finger** after passing through the mechanism's virtual-center linkage.
Mechanical advantage/disadvantage of the linkage is never quantified.

**Search performed.** Grepped for `fuerza`, `newton`, `torque` across the
thesis; all hits (`docs/tesis.pdf` §3.5, §3.9, §4.x, throughout Ch. 6) are
qualitative discussions of "opposition force" as sensed by the FSR, not
mechanical force analysis of the linkage.

**Why it blocks EVA claims.** For an EVA glove (likely a soft/compliant
form factor), any claim about "equivalent assistive force" relative to the
rigid rehab prototype would need the actual delivered force at the finger,
not just the actuator's catalog rating.

**What would resolve it.** A static force analysis of the CAD linkage (not
present in the repo) or an instrumented bench test with a load cell at the
fingertip.

---

## 3. Force-vs-ADC calibration curve for FSR402

**Gap.** The FSR402 threshold constants (150/230/450/410 raw ADC counts,
per `firmware/tesisNuria/tesisNuria.ino`) are **prototype-specific,
empirically-tuned integers**, not derived from a Newton-to-ADC calibration
curve. No such curve exists in the repo.

**Search performed.** Full read of `docs/tesis.pdf` Ch. 3 (Sensors) and
§5.5, §6.6; explicit authorial statement: *"no se definieron valores
clínicos de fuerza ni se validaron las lecturas con instrumentos
externos"* (§6.6). `firmware/pruebaSensorFSR/pruebaSensorFSR.ino` only
prints raw ADC + estimated voltage, no force conversion.

**Why it blocks EVA claims.** Any claim that maps a specific ADC threshold
to a specific force value (in Newtons) for either the validated device or
an EVA adaptation is unsupported. Even continuing to use FSR-style sensing
in an EVA glove would need this calibration work done from scratch.

**What would resolve it.** A bench calibration: apply known point loads
(via calibrated weights or a force gauge) to a sensor mounted the same way
as in the prototype and record ADC output.

---

## 4. Backdrivability evidence

**Gap.** No test, measurement, or even qualitative statement about whether
the mechanism/actuator combination is backdrivable (i.e., whether a user
could move their finger against actuator resistance, or vice versa, without
damage or excessive force) exists anywhere in the repo.

**Search performed.** Grepped for `backdriv`, `retrodrive`, `contragolpe`
(no hits) and manually read all of Ch. 4 (mechanism design), Ch. 5
(implementation), and Ch. 6 (tests) — no backdrivability discussion of any
kind appears. The closest related content is the **FSR-based pressure
release logic** (stop/release states in the firmware), which is a
*sensed-and-commanded* response, not a measurement of *passive* mechanical
backdrivability.

**Why it blocks EVA claims.** Backdrivability is often central to
soft-glove/EVA-based assistive device safety arguments (a soft actuator
should ideally yield to unexpected forces). Since it was never measured on
the rigid-linkage validated device, no comparison or inheritance of this
property can be claimed for an EVA adaptation.

**What would resolve it.** A bench test measuring the force required to
manually move a finger against a powered-off (or powered) actuator, or an
analysis of the linkage's mechanical advantage/self-locking behavior.

---

## 5. Power / current consumption (measured, not just supply sizing)

**Gap.** The only power-related figure in the repo is a **supply sizing
recommendation** (12 V, ≥3 A for 5 actuators concurrently) — this is a
"don't undersize your power supply" guideline, not a measured or
datasheet-derived per-actuator current draw.

**Search performed.** Grepped for `potencia`, `corriente`, `amperios`,
`watts` across all documentation. All hits
(`README.md` BOM, `hardware/README.md` electrical summary,
`docs/tesis.pdf` §5.3, §5.7, §A.3) refer to either the supply
recommendation or the general concept of a "power stage" (etapa de
potencia), never a measured value.

**Why it blocks EVA claims.** A power budget for an EVA glove (especially
if battery-powered/portable, which a rigid dorsal-mounted, wall-powered
prototype is not) cannot be derived from this repo's data. Any power/battery
runtime claim for an EVA variant would be a pure assumption unless new
measurements are taken.

**What would resolve it.** Measuring actual current draw per actuator
under load (e.g., with a bench power supply and multimeter/current clamp)
or obtaining a datasheet for the specific Actuonix SKU actually used (not
just the family name).

---

## 6. Exact actuator SKU / datasheet

**Gap.** The README states the actuator family as "Actuonix L12 / L16 ...
o equivalentes" — i.e., the authors did not commit to one exact,
verifiable part number.

**Search performed.** Grepped for `Actuonix` across the repo: 3 hits, all
in `README.md` and the firmware header comments, all using the same
non-specific "L12/L16 ... or equivalent" phrasing. No datasheet PDF for any
specific SKU is present in the repo.

**Why it blocks EVA claims.** Without an exact SKU, no external datasheet
values (exact stall force curve, exact current-vs-load curve, exact mass)
can be responsibly attributed to "the validated device" — doing so would
require importing a number not actually confirmed by the authors as the
part they built with.

**What would resolve it.** Confirming the exact part number from the
physical prototype's actuator label (if it still exists) or from purchase
records not present in this repo.

---

## 7. Dimensions of mechanism / hand fit range

**Gap.** No numeric dimensions (length/width/height of dorsal base or
finger modules, adjustable range of the straps, target hand-size range)
are documented. The thesis states the prototype was "adjusted to the test
subject's hand" without giving that person's hand measurements or the
mechanism's adjustable range.

**Search performed.** Grepped for `dimensiones`, `mm x`, `cm x` (see line
citations in `ENGINEERING_SUMMARY.md` §2.6). All hits are prose statements
about the *process* of fitting the device to a hand, never a number.

**Why it blocks EVA claims.** A glove-based (EVA) form factor inherently
needs a size range or sizing strategy; there is no baseline anthropometric
range from the validated device to build on or contrast against.

**What would resolve it.** Measuring the physical prototype (if available)
or extracting dimensions from the `.f3d` CAD files in Fusion 360 (not done
in this analysis — the files were not opened in Fusion 360, only their
existence and metadata were confirmed).

---

## 8. Mechanical transmission ratio (linear stroke → finger angle)

**Gap.** The actuator's 30 mm linear stroke is documented, but there is no
stated or measured relationship between that stroke and the resulting
finger flexion/extension angle.

**Search performed.** Read all of Ch. 4 (§4.2 "Movimiento circular y
centros virtuales," §4.6 "Modelado CAD e iteración del mecanismo") — the
virtual-center-of-rotation concept is explained geometrically/qualitatively
but never reduced to a stroke-to-angle formula or measured value.

**Why it blocks EVA claims.** Without this ratio, it's impossible to state
what range of motion (in degrees) the validated device actually achieves,
which is foundational for any claim that an EVA adaptation preserves,
improves, or reduces range of motion.

**What would resolve it.** Either a kinematic analysis of the CAD linkage
(not performed here) or direct angular measurement (e.g., goniometer or
motion capture) on the physical prototype, neither of which exists in the
repo.

---

## 9. L298N module count discrepancy (documentation inconsistency, not an EVA gap per se, but must be resolved before reuse)

**Gap.** `README.md`'s BOM table lists **3** L298N H-bridge modules with the
annotation "uno por actuador" (one per actuator), while the system has
**5** actuators and the architecture diagram/pin table implies 5 independent
ENABLE/IN1/IN2 triplets (`README.md` "Arquitectura del sistema" and
"Mapeo de pines"). This is an unresolved internal inconsistency in the
source repository.

**Search performed.** Cross-checked `README.md` BOM table row ("3 | Puentes
H | Módulos L298N (uno por actuador)") against the pin-mapping table (5
distinct ENABLE/IN1/IN2 sets) and against `hardware/README.md`'s "Resumen
eléctrico" (states "5 puentes H L298N"). The two READMEs **disagree with
each other**: `hardware/README.md` says 5, the root `README.md` BOM table
says 3.

**Why it flag this.** Any EVA-adaptation BOM that reuses this driver
architecture should not silently inherit an ambiguous count; it should be
explicitly re-verified against the actual circuit (`hardware/circuit/CircuitoTesis.fzz`)
before being treated as ground truth. This analysis does not resolve the
discrepancy — it is presented as-is in both `ENGINEERING_SUMMARY.md` and
`VALIDATED_VS_PROPOSED.md`, with this note as the single source of the
caveat.

**What would resolve it.** Opening `hardware/circuit/CircuitoTesis.fzz` in
Fritzing to count the actual number of L298N footprints placed (not done in
this text-based analysis, since Fritzing project files are binary/XML
project bundles not reliably parsable as plain text without the
application).

---

## 10. Statistical/experimental rigor

**Gap.** All testing was performed on a **single, non-clinical, healthy
test subject**, with **no instrumentation**, **no statistics**, and **no
repeatability data**. This is stated explicitly by the authors themselves
(`docs/tesis.pdf` §6.9), not inferred.

**Why it blocks EVA claims.** No claim of efficacy, comfort improvement, or
safety margin for an EVA-glove adaptation can be grounded in comparative
statistics from this prototype, because none exist to compare against. Any
IAC paper section discussing expected performance of an EVA variant must
rely on new pilot testing or be framed as a design hypothesis, not a
data-backed projection from the thesis.

---

## 11. Summary table — gaps and blocking severity

| # | Gap | Blocks | Severity |
|---|---|---|---|
| 1 | Total/component mass | Wearability/comfort comparisons | High |
| 2 | Delivered (post-linkage) force | Assistive-force claims | High |
| 3 | FSR force calibration curve | Any force-in-Newtons claim | High |
| 4 | Backdrivability | Safety/compliance claims for soft EVA design | High |
| 5 | Measured power/current | Portability/battery claims | Medium |
| 6 | Exact actuator SKU | Sourcing external datasheet numbers | Medium |
| 7 | Device/hand dimensions | Sizing strategy for EVA glove | Medium |
| 8 | Stroke→angle transmission ratio | Range-of-motion claims | High |
| 9 | L298N qty discrepancy (3 vs 5) | BOM reuse accuracy | Low (documentation bug, not missing data) |
| 10 | Statistical/experimental rigor (n=1, non-clinical, non-instrumented) | Any efficacy/comfort/safety projection | High |

Any IAC/EVA paper section that references "the validated rehab prototype"
should link back to this file when making a claim that touches one of the
above rows, and should explicitly state whether the corresponding EVA claim
is a **new assumption** or a **new measurement**, per the rule in
`VALIDATED_VS_PROPOSED.md`.
