# SOL critical review: adaptation of a rehabilitation hand exoskeleton to EVA-glove applications

## Review recommendation

**Major revision; reject in its present form if the abstract claims a demonstrated EVA grasp-assist device.**

The defensible paper is a **requirements and force-budget study for adapting an existing rehabilitation prototype**, not a validation of an EVA glove, proportional assistance, intent detection, improved grip, reduced fatigue, or passive safety. The repository documents a useful rehabilitation proof of concept, but it does not contain an EVA glove, a pressure chamber, calibrated force measurements, joint-angle measurements, an intent estimator, or human-performance comparisons. Those distinctions must be visible in the title, abstract, methods, results, figures, and conclusion.

This review is based on the repository at commit `d8b0fc2`, including the thesis PDF, README, and firmware, plus the primary sources listed below. No unpublished test result is inferred.

## 1. Abstract-to-evidence mismatch

An abstract that says the device provides “proportional flexion assistance” or responds to “user intent” would describe a different system from the one documented.

### What the thesis and firmware actually support

- The thesis defines the device as a rehabilitation mechanism for repeated opening and closing, explicitly not an everyday assistive prosthesis (thesis Sections 1.2 and 1.5).
- Tests were preliminary and qualitative, on **one healthy hand**, without patients or clinical evaluation (thesis Chapter 6; [repository README](../../README.md#pruebas-realizadas)).
- No external instruments measured actuator force, joint torque, angle, speed, repeatability, or cycle life (thesis Section 6.1).
- The main firmware autonomously alternates timed closing and opening states. It has no user-commanded start of flexion and no intent estimator ([`tesisNuria.ino`](../../firmware/tesisNuria/tesisNuria.ino)).
- The FSR values are uncalibrated ADC counts. They trigger release/stop states and map closing PWM duty downward near a threshold. This is threshold-based protective logic, not measured force control and not proportional assist-as-needed.
- The separate index-finger experiment measures elapsed time to ADC count 190 and reuses that duration for five cycles. The thesis correctly says this is not clinically validated adaptive control (Section 6.7; [`pruebaGuardadoMovimiento.ino`](../../firmware/pruebaGuardadoMovimiento/pruebaGuardadoMovimiento.ino)).

### Required abstract correction

Use language no stronger than:

> This paper evaluates, by traceable force-domain modeling and design review, the changes required to adapt a rehabilitation hand-exoskeleton prototype for possible EVA-glove grasp assistance. The existing prototype was tested qualitatively on a healthy unpressurized hand; no pressurized-glove or human-performance benefit is reported. Manufacturer specifications and published Phase VI glove data are used to define a force budget and passive-safety requirements for a future prototype.

If proportional assistance or intent recognition remains in the abstract, the paper must implement and test it. A proposed block diagram is not a result.

## 2. Backdrivability claim is unsafe as written

The Actuonix L12 is not freely backdrivable on loss of power. The manufacturer specifies static backdrive forces of **12 N, 22 N, and 45 N** for the 50:1, 100:1, and 210:1 ratios, respectively, and states that a powered-off actuator statically holds load up to that value. It is therefore inaccurate to infer passive release from removal of electrical power.

This nuance matters:

- The L12 is not necessarily an infinitely self-locking device; a load above the specified threshold may backdrive it.
- It nevertheless **holds against backdrive below that threshold**. A finger can remain loaded or trapped after power, controller, bridge, wire, or sensor failure.
- The repository identifies only “Actuonix 12 V / 20 N / 30 mm” and sometimes “L12 / L16.” That is not a complete part number and does not establish gearing, controller option, force-speed curve, limit-switch behavior, or backdrive threshold.
- An actuator’s internal end switch prevents powered overtravel at an end of stroke; it does not provide load release at an arbitrary position.

Required wording:

> The present drivetrain has not demonstrated passive release. Depending on the exact actuator configuration, its lead-screw drivetrain can retain load when unpowered up to the manufacturer-rated static backdrive force. A separate mechanical release or normally disengaged transmission is required.

Do not use “backdrivable,” “fail-safe open,” or “safe on power loss” without a measured force-displacement test of the complete worn mechanism and a release requirement.

## 3. Five nominal 20 N actuators do not establish meaningful Phase VI deficit compensation

Mesloh et al. measured eight participants and reported the following group means for maximum grip:

| Condition | Mean grip |
|---|---:|
| Bare hand | 93 lbf = 414 N |
| Phase VI, TMG, unpressurized | 50 lbf = 222 N |
| Phase VI, TMG, 4.3 psi | 43 lbf = 191 N |

Thus the measured mean difference between bare and pressurized-with-TMG conditions is **50 lbf = 222 N**, and the pressurized-with-TMG result is 46% of bare-hand grip. This is a task-level dynamometer result, not a direct measurement of glove resistance and not an actuator requirement by itself.

A deliberately optimistic bound for this prototype is

`5 actuators × 20 N = 100 N`

of summed actuator-axis force. Even before linkage losses, misalignment, force-speed derating, actuator-to-contact geometry, non-simultaneous load sharing, and bridge voltage drop, 100 N is only **45% of the 222 N mean task-level difference**. It cannot justify “restoration of bare-hand grip.” More importantly, actuator-axis force and Jamar dynamometer grip are not directly additive; the comparison is only a screening bound.

The paper may say that the rating is of the same order as a *fraction* of the published aggregate deficit, subject to an unknown transmission map. It may not say that the system meaningfully offsets the deficit until a pressurized Phase VI test measures at least:

1. baseline Phase VI grip,
2. modified-glove grip with assistance off,
3. modified-glove grip with assistance on,
4. actuator force/current and travel,
5. task performance and release behavior,
6. uncertainty and subject-level paired differences.

There is also a component-identification problem. The current L12 datasheet does not list a generic “20 N” rating: for 50:1 gearing it lists 17 N at peak power, 10 N at peak efficiency, and 22 N maximum lifted force. The exact installed part and the meaning of “20 N” must be verified before any calculation.

## 4. Novelty relative to RoboGlove and SSRG is presently overstated

The high-level concept is not new.

### NASA/GM RoboGlove (Diftler et al., 2015)

RoboGlove already used:

- three forearm-mounted linear actuators;
- artificial tendons acting in parallel with human flexor tendons;
- fingertip piezoresistive force sensors;
- threshold and force-control modes;
- actuator current, velocity, position limits, and fault monitoring;
- mechanical backdrivability and a separate unzip/doff path as safety features;
- approximately 15–20 lbf continuous and near 50 lbf peak grasp assistance as reported by its authors.

### Space Suit RoboGlove, SSRG (Rogers et al., 2017; Madden et al., 2017)

SSRG already integrated grasp assistance into an ILC Dover Phase VI glove and used:

- three 163 N-peak, 80 mm-travel linear actuators;
- Bowden conduits and Vectran tendons;
- string potentiometers for finger-motion input;
- FSRs at medial and distal phalanges for contact;
- synchronized “power steering” assistance;
- powered, unpowered, and conventional Phase VI glove comparisons in a pressurized glovebox.

Rogers et al. reported powered-versus-unpowered SSRG grip gains of 10–15 lbf for two subjects in many trials, but only one subject exceeded conventional Phase VI performance. Fine-dexterity results were subject-dependent, and the paper concluded that results were not conclusive. Madden et al. reported reduced flexor effort in more than half of six subjects for two tasks but increased extension effort in many subjects. These mixed results are directly relevant and must not be reduced to “robotic assistance improves EVA performance.”

### Defensible novelty

The paper cannot claim novelty for “linear actuation + FSRs + flexion assistance + EVA glove.” Possible, narrower contributions are:

- a transparent adaptation audit showing why a low-cost rehabilitation linkage does **not** transfer directly to EVA;
- a dimensionally consistent force budget with explicit uncertainty and falsifiable acceptance criteria;
- a passive-release retrofit architecture for a holding lead-screw actuator;
- a benchtop method that separates actuator-axis force, joint torque, and task-level grip.

Those contributions count only if the paper actually provides them. “Lower cost” or “simpler” is not novelty without a like-for-like performance, safety, mass, power, and environmental comparison.

## 5. Mandatory evidence labels

Every number, curve, and performance statement should carry one of these labels in its caption or table column.

| Label | Meaning | Examples allowed in this paper |
|---|---|---|
| **MEASURED—CURRENT PROTOTYPE** | Recorded on the rehabilitation hardware with stated instrument, setup, sample count, and uncertainty | None for absolute force or EVA performance in the current repository; only qualitative operation is documented |
| **MEASURED—LITERATURE** | A result copied from a cited experiment, preserving population, glove, pressure, and metric | Mesloh’s 46% ratio and 43 lbf group mean; Rogers’s subject-level SSRG outcomes |
| **MANUFACTURER-RATED** | Datasheet value, not reproduced on this assembly | L12 force-speed, duty-cycle, backdrive, stroke, and temperature ratings |
| **MODEL** | Computed from equations and declared inputs | 100 N ideal summed-force bound; transmission-force predictions |
| **ASSUMED** | Chosen where evidence is unavailable | efficiency, moment arms, load sharing, friction coefficient |
| **REQUIREMENT/PROPOSED** | A design target, not achieved performance | release force, hard-stop angle, factor of safety |

Do not combine these in a single “system specifications” table without separate columns. In particular:

- ADC count is not force.
- PWM duty is not actuator force.
- rated actuator force is not measured fingertip force.
- fingertip force is not whole-hand grip.
- the 46% literature result is not a measurement of this prototype.
- CAD range is not measured anatomical range.
- a simulation output is not validation.

## 6. Minimum mechanical changes for passive fail-safe behavior

Firmware thresholds, motor disable, and end switches are active protections. They cannot satisfy passive release after total power or controller loss. At minimum, the next prototype needs all of the following before human loading:

1. **Normally released load path.** Add a spring-biased, normally disengaged clutch/cable latch or equivalent architecture so loss of power disconnects actuator force from every digit. Merely commanding extension is not passive.
2. **Independent manual release.** Provide a conspicuous, tool-less release that can be operated under maximum credible load by the wearer’s other hand or by an assistant. Its operation must not depend on the Arduino, battery, bridge, or FSR.
3. **Series force limiter.** Add a characterized elastic element plus mechanical slip/load limiter in each digit path. Define its maximum transmitted force from an injury-informed requirement; do not derive it from the current ADC threshold.
4. **Anatomical hard stops.** Limit travel mechanically at the device level for both flexion and extension. Actuator end stops alone do not account for linkage amplification, fit, or finger posture.
5. **Non-entangling attachment.** Replace closed trapping interfaces with breakaway/openable straps and preserve a doffing path in any actuator position.
6. **Load distribution and alignment.** Use compliant, broad finger interfaces and self-alignment so a linear drive cannot impose concentrated pressure, lateral joint load, or a non-physiological center of rotation.

For an EVA integration, this list is necessary but far from sufficient. The design must also preserve bladder/restraint/TMG integrity; avoid abrasion and sharp hard points; address vacuum, thermal rejection, oxygen compatibility, contamination, radiation, electromagnetic compatibility, battery hazards, and pressure-cycle qualification. The current resin, foam, Velcro, protoboard, L298N modules, exposed wiring, and IP54 commercial actuator have no demonstrated flight suitability.

## 7. Recommended force-domain equation set

Use one coherent symbol set and keep actuator, joint, and task forces separate.

### 7.1 Literature task deficit

\[
r_g = \frac{F_{\mathrm{grip,glove}}}{F_{\mathrm{grip,bare}}}, \qquad
\Delta F_{\mathrm{grip}} = F_{\mathrm{grip,bare}}-F_{\mathrm{grip,glove}}
= (1-r_g)F_{\mathrm{grip,bare}} .
\]

For Mesloh’s group means at 4.3 psi with TMG, \(r_g=0.46\) and
\(\Delta F_{\mathrm{grip}}=50~\mathrm{lbf}=222~\mathrm{N}\). Label both as **MEASURED—LITERATURE**. Do not interpret \(\Delta F_{\mathrm{grip}}\) as a directly measured glove force.

### 7.2 Pressure screening load

\[
\Delta p = p_{\mathrm{inside}}-p_{\mathrm{outside}}, \qquad
F_{p}=\Delta p\,A_{\mathrm{eff}}, \qquad
\tau_{p,j}=F_{p,j}r_{p,j}.
\]

At 4.3 psi, \(\Delta p=29.6~\mathrm{kPa}\). Both \(A_{\mathrm{eff}}\) and \(r_{p,j}\) are geometry- and posture-dependent and must be measured or explicitly assumed. This is a screening model, not a substitute for glove torque-angle data.

### 7.3 Actuator-to-joint mapping by virtual work

\[
\mathbf{x}_a=\mathbf{x}_a(\mathbf{q}), \qquad
\mathbf{J}_a(\mathbf{q})=\frac{\partial \mathbf{x}_a}{\partial\mathbf{q}},
\qquad
\boldsymbol{\tau}_a=\mathbf{J}_a^{T}\boldsymbol{F}_a .
\]

Here \(\mathbf{F}_a\) is actuator-axis force, \(\mathbf{x}_a\) is actuator travel, \(\mathbf{q}\) is joint angle, and \(\boldsymbol{\tau}_a\) is joint assistance torque. Include measured transmission efficiency or loss:

\[
\boldsymbol{\tau}_{a,\mathrm{delivered}}
=\boldsymbol{\eta}_{\mathrm{tr}}\odot
\left(\mathbf{J}_a^{T}\boldsymbol{F}_a\right)
-\boldsymbol{\tau}_{\mathrm{loss}} .
\]

Do not insert one guessed “mechanical advantage” for all postures.

### 7.4 Joint/contact equilibrium

\[
\boldsymbol{\tau}_h+\boldsymbol{\tau}_{a,\mathrm{delivered}}
-\boldsymbol{\tau}_g(\mathbf{q},\Delta p,\text{direction})
-\mathbf{J}_c^{T}(\mathbf{q})\mathbf{f}_c
=\mathbf{0}
\]

for a quasi-static trial. \(\boldsymbol{\tau}_g\) must include glove hysteresis and differs in flexion and extension. The contact Jacobian \(\mathbf{J}_c\) maps object contact force \(\mathbf{f}_c\) to joint torque. This equation exposes why actuator force cannot be added directly to Jamar grip.

### 7.5 Capacity and margin

\[
F_{a,i}^{\mathrm{avail}}
=\min\!\left[
F_{i}^{\mathrm{curve}}(v_i,V_{m,i}),
F_{i}^{\mathrm{thermal}}(t,T_i),
F_{i}^{\mathrm{current}}(I_i)
\right],
\]

\[
M_j=
\frac{\tau_{a,j}^{\mathrm{avail}}}
{\gamma\,\tau_{g,j}^{\mathrm{req}}}-1 .
\]

\(\gamma\) is a declared design factor and \(M_j\ge0\) is the minimum screening condition. Manufacturer maximum force must not be treated as continuous available force; the L12 datasheet also specifies a 20% maximum duty cycle.

### 7.6 Sensor conversion

For the documented divider \(V_{CC}\rightarrow R_{\mathrm{FSR}}\rightarrow V_o\rightarrow R_M\rightarrow\mathrm{GND}\):

\[
V_o=V_{CC}\frac{n}{2^N-1},\qquad
R_{\mathrm{FSR}}=R_M\left(\frac{V_{CC}}{V_o}-1\right).
\]

Force requires a per-sensor, installed-condition calibration:

\[
F_{\mathrm{FSR}}=\mathcal{C}_i(n,\text{loading direction},T,\text{contact geometry},t).
\]

Until \(\mathcal{C}_i\) is obtained against a traceable load cell over loading and unloading cycles, report only ADC count. The current 190, 410, and 450 values are **ASSUMED/SELECTED CONTROL THRESHOLDS in ADC counts**, not newtons and not physiological safety limits.

### 7.7 Power and energy

\[
P_{\mathrm{mech}}=\sum_i F_{a,i}v_{a,i}, \qquad
E_{\mathrm{cycle}}=\sum_i\int F_{a,i}\,dx_{a,i}, \qquad
\eta_{\mathrm{sys}}=\frac{P_{\mathrm{mech}}}{V_s I_s}.
\]

These equations are required for an EVA adaptation because duty cycle, heat rejection, and battery sizing can be limiting even when static force appears adequate.

## 8. Required experiment before an EVA-performance conclusion

The minimum credible sequence is:

1. Identify every installed actuator by full part number and independently measure force versus speed/current at the delivered motor voltage.
2. Measure linkage travel, actuator-to-joint Jacobian, losses, backlash, and release force through the complete worn mechanism.
3. Calibrate each FSR in its installed contact stack over loading/unloading, dwell, repeated cycles, temperature, and likely pressure pre-load.
4. Test on an instrumented hand surrogate first, including single faults and passive/manual release under load.
5. Integrate without compromising a representative glove’s pressure or restraint layers.
6. Use a pressure glovebox and paired off/on/baseline conditions. Report subject-level data and uncertainty; separate grip, pinch, dexterity, extension effort, comfort, and doffing.

Until then, conclusions must be about **modeled feasibility and identified design gaps**, not EVA effectiveness.

## 9. Top 10 must-fix issues before submission

1. **Rewrite the abstract and conclusion** so modeled adaptation is not presented as demonstrated EVA assistance.
2. **Remove proportional-assist and intent-detection claims** or implement and validate those functions; the current controller is timed/threshold-based.
3. **Identify the exact actuator** and distinguish maximum, operating-point, continuous/thermal, and static backdrive forces.
4. **Correct the backdrivability statement** and add a credible normally released mechanical load path plus manual release.
5. **Replace the direct 5×20 N versus grip comparison** with the actuator–joint–contact model and explicitly call the 100 N result an ideal upper bound.
6. **Do not convert Mesloh’s 46% result into glove resistance.** Preserve its meaning as a small-sample, task-level human-performance ratio for a Phase VI glove with TMG at 4.3 psi.
7. **Reframe novelty against RoboGlove and SSRG.** The core architecture and EVA integration have already been built and pressure-tested.
8. **Label every value as MEASURED, MANUFACTURER-RATED, MODEL, ASSUMED, or REQUIREMENT**, with source, setup, and uncertainty where applicable.
9. **Stop treating FSR counts/PWM as force.** Add installed-condition calibration and actuator current/position sensing before making force-control or safety claims.
10. **Add an EVA-relevant validation and hazard plan**, including pressure-glove tests, extension effort, dexterity, release/doffing, thermal/power, pressure-layer integrity, and single-fault behavior.

## Primary sources

1. M. Mesloh et al., “The Effects of Extravehicular Activity (EVA) Glove Pressure on Hand Strength,” 2010, NASA NTRS 20100008464. <https://ntrs.nasa.gov/citations/20100008464>
2. M. A. Diftler et al., “RoboGlove—A Grasp Assist Device for Earth and Space,” ICES 2015, NASA NTRS 20150010420. <https://ntrs.nasa.gov/citations/20150010420>
3. J. M. Rogers et al., “Development and Testing of Robotically Assisted Extravehicular Activity Gloves,” ICES 2017, NASA NTRS 20160013660. <https://ntrs.nasa.gov/citations/20160013660>
4. K. E. Madden et al., “The Influence of Robotic Assistance on Reducing Neuromuscular Effort and Fatigue during Extravehicular Activity Glove Use,” ICES 2017, NASA NTRS 20170002225. <https://ntrs.nasa.gov/citations/20170002225>
5. Actuonix Motion Devices, “Miniature Linear Motion Series · L12,” Rev. F, November 2019. <https://www.actuonix.com/assets/images/datasheets/ActuonixL12Datasheet.pdf>
6. Interlink Electronics, “FSR 400 Series Data Sheet.” <https://www.interlinkelectronics.com/downloads/datasheets/fsr-400-series-datasheet.pdf>
7. M. Mousavi et al., “Stiffness Equations of Astronauts EVA Glove (Orlan-DM),” ICES 2017. <http://hdl.handle.net/2346/73082>
