# SOL model notes: dimensional checks and assumptions register

## 1. Purpose and model boundary

These notes define a minimum auditable model for screening adaptation of the existing rehabilitation prototype to EVA-glove flexion assistance. They do **not** predict EVA performance with the evidence currently available.

The model boundary is:

`electrical source → motor/lead screw → exoskeleton linkage → finger joints → glove + human → object/dynamometer`

Quantities at different boundaries must not be equated without a measured transfer relationship.

## 2. Canonical units and conversions

Use SI units internally. Radians are dimensionless but should be shown as `rad` in tables for clarity.

| Quantity | Symbol | SI unit | Dimensional form |
|---|---:|---:|---:|
| Differential pressure | \(\Delta p\) | Pa | N m\(^{-2}\) |
| Linear force | \(F\) | N | kg m s\(^{-2}\) |
| Moment arm / travel | \(r,x\) | m | m |
| Joint torque | \(\tau\) | N m | kg m\(^2\) s\(^{-2}\) |
| Angle | \(q\) | rad | 1 |
| Velocity | \(v\) | m s\(^{-1}\) | m s\(^{-1}\) |
| Angular velocity | \(\dot q\) | rad s\(^{-1}\) | s\(^{-1}\) |
| Mechanical power | \(P\) | W | N m s\(^{-1}\) |
| Energy | \(E\) | J | N m |
| Voltage | \(V\) | V | W A\(^{-1}\) |
| Current | \(I\) | A | A |
| Resistance | \(R\) | \(\Omega\) | V A\(^{-1}\) |
| Efficiency / duty / ratio | \(\eta,D,r_g\) | 1 | 1 |
| ADC code | \(n\) | count | 1 |

Constants used only for unit conversion:

\[
1~\mathrm{lbf}=4.4482216~\mathrm{N},\qquad
1~\mathrm{psi}=6894.757~\mathrm{Pa}.
\]

Therefore:

\[
4.3~\mathrm{psi}=29.65~\mathrm{kPa},
\quad 93~\mathrm{lbf}=413.7~\mathrm{N},
\quad 43~\mathrm{lbf}=191.3~\mathrm{N},
\quad 50~\mathrm{lbf}=222.4~\mathrm{N}.
\]

The values above are conversions, not new measurements.

## 3. Dimensional checks

### 3.1 Pressure to equivalent force

\[
F_p=\Delta p A_{\mathrm{eff}}
\]

Check:

\[
[\mathrm{N\,m^{-2}}][\mathrm{m^2}]=[\mathrm{N}].
\]

`A_eff` is not simply the visible finger area. It is an effective projected area associated with the deformation mode and must be measured or explicitly parameterized.

### 3.2 Linear force to joint torque

\[
\tau=F r_\perp
\]

Check:

\[
[\mathrm{N}][\mathrm{m}]=[\mathrm{N\,m}].
\]

Use the perpendicular moment arm at each posture, not a link length independent of angle.

### 3.3 Actuator Jacobian

\[
J_a=\frac{\partial x_a}{\partial q},\qquad
\tau_a=J_a^T F_a .
\]

Check:

\[
[J_a]=\mathrm{m\,rad^{-1}}\simeq\mathrm{m},\qquad
[\mathrm{m}][\mathrm{N}]=[\mathrm{N\,m}].
\]

For multiple actuators and joints, state matrix dimensions:

\[
\mathbf{J}_a\in\mathbb{R}^{m\times n},\quad
\mathbf{F}_a\in\mathbb{R}^{m},\quad
\boldsymbol{\tau}_a\in\mathbb{R}^{n}.
\]

Do not invert \(\mathbf{J}_a\) unless rank and conditioning are reported. The five-actuator/finger system can still be kinematically coupled within each finger.

### 3.4 Contact Jacobian

\[
\tau_c=J_c^T f_c .
\]

The same dimensional check applies. Whole-hand grip is then a fixture-dependent aggregation of contact-force components; it is not generally \(\sum_i F_{a,i}\).

### 3.5 Quasi-static balance

\[
\boldsymbol{\tau}_h+\boldsymbol{\tau}_a
-\boldsymbol{\tau}_g-\mathbf{J}_c^T\mathbf{f}_c=\mathbf{0}.
\]

Every term has units N m. If a paper places newtons and newton-metres in this equation without a Jacobian or moment arm, it is dimensionally invalid.

For dynamic work, add

\[
\mathbf{M}(\mathbf{q})\ddot{\mathbf{q}}
+\mathbf{C}(\mathbf{q},\dot{\mathbf{q}})\dot{\mathbf{q}}
+\mathbf{g}(\mathbf{q})
\]

only if inertial parameters and kinematic measurements exist. The present evidence supports a quasi-static screening model only.

### 3.6 Actuator mechanical power and cycle energy

\[
P_i=F_{a,i}v_{a,i},\qquad E_i=\int F_{a,i}\,dx_{a,i}.
\]

Checks:

\[
[\mathrm{N}][\mathrm{m\,s^{-1}}]=[\mathrm{W}],\qquad
[\mathrm{N}][\mathrm{m}]=[\mathrm{J}].
\]

An ideal 20 N force through 30 mm corresponds to

\[
E=20(0.03)=0.6~\mathrm{J}
\]

per loaded stroke and actuator. This is a **MODEL** upper-level mechanical-work calculation, not measured energy consumption. Electrical energy will be larger and holding/idle/controller losses must be included.

### 3.7 Force capacity and safety margin

\[
M_j=\frac{\tau_{a,j}^{\mathrm{avail}}}
{\gamma\,\tau_{g,j}^{\mathrm{req}}}-1 .
\]

The numerator and denominator both have N m, so \(M_j\) is dimensionless. Define the sign convention and require \(M_j\ge0\) for the screened posture. A single scalar margin is insufficient if any joint, posture, direction, or thermal state has a lower margin.

### 3.8 FSR divider

For the repository topology:

\[
V_o=V_{CC}\frac{R_M}{R_{\mathrm{FSR}}+R_M}
=V_{CC}\frac{n}{2^N-1},
\]

\[
R_{\mathrm{FSR}}=R_M\left(\frac{2^N-1}{n}-1\right).
\]

Units:

- \(n/(2^N-1)\): dimensionless;
- \(V_o\): V;
- the parenthetical resistance term: dimensionless;
- \(R_{\mathrm{FSR}}\): \(\Omega\).

Boundary cases must be handled: \(n=0\) makes the reconstructed resistance unbounded, and codes near full scale imply a resistance near zero. Neither ADC code nor voltage has units of force.

### 3.9 PWM and motor voltage

PWM duty \(D\) is dimensionless. A first electrical approximation is

\[
\bar V_m \approx D\left(V_s-V_{\mathrm{bridge}}(I)\right),
\]

not \(\bar V_m=D V_s\) if an L298N bridge is used. Force is then obtained from an identified actuator map,

\[
F_a=\mathcal{A}(\bar V_m,I,v,x,T,\text{gear ratio}),
\]

not from `force = D × rated force`. Static lead-screw friction also means that reducing PWM can stop motion without proportionally reducing retained load.

## 4. Screening calculation using Mesloh (2010)

### 4.1 What can be calculated

From group means:

\[
\Delta F_{\mathrm{grip,mean}}
=(93-43)~\mathrm{lbf}
=50~\mathrm{lbf}
=222.4~\mathrm{N}.
\]

From the repository’s nominal shorthand:

\[
F_{\mathrm{axes,ideal}}=5(20~\mathrm{N})=100~\mathrm{N}.
\]

A dimensionless screening ratio is:

\[
S_{\mathrm{naive}}
=\frac{100}{222.4}=0.45.
\]

Label \(S_{\mathrm{naive}}\) **MODEL—NONPHYSICAL UPPER-BOUND COMPARISON**. It compares different force domains and is useful only to show that full deficit restoration is not established even under optimistic arithmetic.

### 4.2 What cannot be calculated

The following cannot be obtained from the 46% ratio:

- glove force at each finger;
- torque at MCP, PIP, or DIP joints;
- required actuator force or stroke;
- assistance delivered at a particular object contact;
- fatigue reduction;
- performance of this mechanism inside a Phase VI glove.

Mesloh’s minima and maxima are group extrema by condition and should not be subtracted as if they were paired subjects. The mean difference also needs subject-level paired data for an uncertainty interval.

### 4.3 Correct next calculation

For each posture \(k\), calculate:

\[
\boldsymbol{\tau}_{g,k}^{\mathrm{req}}
=\boldsymbol{\tau}_{g}(\mathbf{q}_k,\Delta p,\mathrm{TMG},\text{direction})
\]

from measured torque-angle data for the target glove, then:

\[
\boldsymbol{\tau}_{a,k}^{\mathrm{avail}}
=\boldsymbol{\eta}_{k}\odot
\mathbf{J}_{a,k}^{T}\mathbf{F}_{a,k}^{\mathrm{avail}}.
\]

Report residual torque:

\[
\boldsymbol{\tau}_{\mathrm{residual},k}
=\boldsymbol{\tau}_{g,k}^{\mathrm{req}}
-\boldsymbol{\tau}_{a,k}^{\mathrm{avail}}.
\]

Only a contact model or a direct paired dynamometer test should translate that result to grip.

## 5. Recommended parameter table for the paper

Do not populate blank cells with guessed values. “TBD by measurement” is preferable.

| Parameter | Symbol | Unit | Evidence class | Current value/status |
|---|---:|---:|---|---|
| Target glove differential pressure | \(\Delta p\) | kPa | MEASURED—LITERATURE / REQUIREMENT | 29.65 kPa only for Mesloh Phase VI comparison |
| Bare-hand group mean grip | \(F_{\mathrm{bare}}\) | N | MEASURED—LITERATURE | 413.7 N |
| Phase VI + TMG + 4.3 psi group mean grip | \(F_{\mathrm{glove}}\) | N | MEASURED—LITERATURE | 191.3 N |
| Installed actuator full part number | — | — | MEASURED—CURRENT PROTOTYPE | Not documented |
| Actuator travel | \(x_{\max}\) | m | MANUFACTURER-RATED / MEASURED | Nominally 0.030 m; verify installed hardware |
| Available actuator force | \(F_a(v,T,t)\) | N | MANUFACTURER-RATED then MEASURED | “20 N” shorthand is insufficient |
| Static backdrive force | \(F_{\mathrm{bd}}\) | N | MANUFACTURER-RATED then MEASURED | Depends on gearing; exact unit unknown |
| Actuator-joint Jacobian | \(J_a(q)\) | m rad\(^{-1}\) | MEASURED—CURRENT PROTOTYPE | Not measured |
| Transmission efficiency/loss | \(\eta_{\mathrm{tr}},\tau_{\mathrm{loss}}\) | 1, N m | MEASURED—CURRENT PROTOTYPE | Not measured |
| Glove resisting torque | \(\tau_g(q,p)\) | N m | MEASURED—TARGET GLOVE | Not measured |
| FSR calibration | \(\mathcal C_i\) | N count\(^{-1}\) or fitted map | MEASURED—CURRENT PROTOTYPE | Not available |
| Manual-release operating force | \(F_{\mathrm{release}}\) | N | REQUIREMENT then MEASURED | Requirement not defined |
| Mechanical force-limit setting | \(F_{\mathrm{limit},i}\) | N | REQUIREMENT then MEASURED | Requirement not defined |
| Continuous duty and thermal limit | \(D_{\mathrm{cont}},T_{\max}\) | 1, °C | MANUFACTURER-RATED then MEASURED | System-level values unknown |

## 6. Assumptions register

Every active assumption should appear in the paper or supplement, with sensitivity analysis where it affects the conclusion.

| ID | Assumption or uncertainty | Current status | Risk if hidden | Required disposition |
|---|---|---|---|---|
| A-01 | The installed devices are Actuonix L12 rather than L16 or another equivalent. | **Unknown**; repository uses “L12 / L16.” | Wrong force, speed, current, mass, and backdrive values. | Photograph label and record complete part number for all five units. |
| A-02 | “20 N” means usable actuator force across the stroke. | **Unsupported.** | Overstates assistance; confuses maximum lifted force with operating force. | Measure force-speed-current curves at delivered voltage; state rating definition. |
| A-03 | Five actuators can provide their rated force simultaneously. | **Unsupported.** | Ignores supply sag, bridge loss, thermal limits, and duty cycle. | Test simultaneous worst-case operation and report bus voltage/current/temperature. |
| A-04 | The L298N PWM command is proportional to actuator force. | **False as a general model.** | Invalid force-control claim. | Identify motor current and actuator force; model deadband, friction, voltage drop, and speed. |
| A-05 | Power loss releases the fingers. | **Contradicted by L12 holding specification unless separate release exists.** | Entrapment or sustained joint load. | Add passive disconnect/manual release and test under load. |
| A-06 | Internal actuator end switches are anatomical limits. | **False.** | Linkage can reach unsafe posture before actuator end travel. | Add posture-specific mechanical stops and measure fitted range. |
| A-07 | Linkage mechanical advantage is constant and unity. | **Unsupported.** | Makes actuator and grip forces appear directly comparable. | Measure \(x_a(q)\), derive \(J_a(q)\), and quantify losses through the full range. |
| A-08 | All five actuator-axis forces add to Jamar grip. | **Unsupported.** | Invalid 100 N-to-grip inference. | Use joint/contact Jacobians or direct paired grip tests. |
| A-09 | Mesloh’s 54% reduction is glove resistance. | **Incorrect interpretation.** | Converts a human-performance outcome into a mechanical load. | Call it a task-level difference; obtain glove torque-angle measurements. |
| A-10 | The Mesloh mean represents every astronaut and grasp. | **Unsupported.** | Hides subject, fit, posture, training, and task variation. | Preserve \(n=8\), group-mean context; use paired subject data in new tests. |
| A-11 | 4.3 psi represents all EVA gloves and missions. | **Scope-limited.** | Generalizes Phase VI EMU data to other pressure garments. | State target glove and operating pressure; do not transfer to xEMU/other gloves without data. |
| A-12 | Unpressurized healthy-hand operation predicts pressurized-glove operation. | **Unsupported.** | Ignores pressure preload, bulk, stiffness, fit, and TMG interaction. | Perform representative glovebox tests after surrogate safety tests. |
| A-13 | The existing mechanism assists flexion in response to user intent. | **Not implemented.** | Abstract/method mismatch. | Reframe as a proposed controller or add position/force/intent sensing and validation. |
| A-14 | ADC thresholds 190/410/450 correspond to safe force levels. | **Unsupported.** | False physiological safety boundary. | Calibrate every installed FSR and derive limits from a reviewed safety requirement. |
| A-15 | FSR output is independent of contact stack and pressure preload. | **False in practice.** | Threshold shifts after glove integration. | Calibrate in final stack under pressure, loading/unloading, dwell, temperature, and cycles. |
| A-16 | FSR repeatability specifications equal system accuracy. | **Unsupported.** | Omits mounting, electronics, hysteresis, drift, and part variation. | Report complete installed-system calibration error and uncertainty. |
| A-17 | Quasi-static behavior is sufficient for all EVA tasks. | **Open.** | Misses impacts, rapid release, tool vibration, and dynamic overshoot. | Limit claims to slow grasp or add dynamic characterization. |
| A-18 | Flexion assistance cannot increase extension effort. | **Contradicted by SSRG literature.** | Omits antagonist burden and release delay. | Measure extension effort, opening speed, and residual tendon/linkage resistance. |
| A-19 | Added dorsal hardware does not impair dexterity, wrist motion, tactility, or fit. | **Unsupported.** | Assistance can worsen actual task performance. | Compare off/on/baseline in grip and dexterity tasks; report bulk and contact interference. |
| A-20 | Current materials/electronics tolerate EVA environments. | **Unsupported.** | Flight-safety and reliability overclaim. | Treat current hardware as terrestrial lab equipment; define material, thermal-vacuum, power, EMC, and qualification plan. |
| A-21 | A modified glove preserves pressure integrity and TMG/restraint life. | **Unsupported.** | Catastrophic pressure-garment risk. | Keep prototype outside the pressure boundary initially; conduct suit-vendor structural and wear review. |
| A-22 | Nominal 30 mm stroke covers required finger motion. | **Unverified.** | Insufficient closure or unsafe end posture. | Map travel to joint posture across target anthropometry and glove sizes. |
| A-23 | One linkage geometry fits the target population. | **Unsupported.** | Misalignment and concentrated joint/contact load. | Define anthropometric range, sizing, self-alignment, and fit verification. |
| A-24 | Human contribution remains unchanged when assistance is active. | **Unsupported.** | Double-counts assistance and voluntary effort. | Use paired human-in-the-loop measurements; do not algebraically add literature bare-hand force. |
| A-25 | Friction and hysteresis are negligible. | **Contradicted by prototype observations and glove literature.** | Underpredicts force, retained load, and extension effort. | Measure both motion directions over repeated cycles and include uncertainty bands. |
| A-26 | Maximum actuator force is thermally sustainable. | **Unsupported; L12 datasheet states 20% maximum duty cycle.** | Overheating, derating, or shortened life. | Define duty profile and test thermal steady state in representative surroundings. |
| A-27 | A force-limiting clutch setting can be chosen from the present thesis. | **Unsupported.** | Arbitrary “safe” limit. | Establish injury-informed requirements with human-factors/medical and EVA-system review before setting it. |
| A-28 | Qualitative “functional opening/closing” is a measured performance metric. | **Insufficient for comparison.** | Non-reproducible result. | Define success metrics, instruments, trials, raw data, and uncertainty. |

## 7. Measurement and uncertainty notes

### 7.1 Minimum uncertainty budget

For delivered joint torque,

\[
\tau_a=\eta_{\mathrm{tr}}J_aF_a,
\]

a first-order independent-input approximation is:

\[
\left(\frac{u_{\tau}}{\tau_a}\right)^2
\approx
\left(\frac{u_\eta}{\eta_{\mathrm{tr}}}\right)^2+
\left(\frac{u_J}{J_a}\right)^2+
\left(\frac{u_F}{F_a}\right)^2.
\]

Use covariance terms if inputs are correlated. Report expanded uncertainty only with a stated coverage factor. Do not assign uncertainties without calibration evidence.

### 7.2 Required raw records

For each run retain:

- actuator full part number and channel;
- supply and motor-terminal voltage;
- motor current;
- actuator displacement and velocity;
- load-cell force;
- joint angles;
- FSR raw count and reconstructed voltage;
- glove condition, pressure, TMG condition, size, and fit;
- command/state timestamps;
- loading direction and cycle number;
- temperature at actuator, bridge/controller, and contact stack;
- fault and release events.

### 7.3 Comparisons

Use paired comparisons for:

1. conventional Phase VI;
2. modified glove, assistance off;
3. modified glove, assistance on.

Condition 2 isolates the penalty from added bulk and passive resistance. Condition 3 versus 2 isolates powered assistance. Condition 3 versus 1 determines whether assistance overcomes the modification penalty. This distinction was important in Rogers et al. and is essential here.

## 8. Model validity statement recommended for the manuscript

> The model is a quasi-static engineering screen that maps manufacturer-rated or bench-measured actuator-axis force through a measured linkage Jacobian to estimated joint assistance. Published Phase VI grip ratios are retained as external human-performance benchmarks and are not treated as direct glove loads. Predictions remain MODEL results until validated with calibrated force/position measurements in a representative pressurized glove configuration.
