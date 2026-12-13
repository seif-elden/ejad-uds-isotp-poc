# analyze-safety — engineering work product

Document format: `ejad-stage-v1`

## Review identity

Status: **approved**

Run: `RUN-b44718a7cc364e1e8b2a4e7e82405702`

Exact submitted revision: `2a6e27ab00ce625f604d3814de672b91b10f4ac8081759fb088929dfb74655ca`

An approval applies to the recorded revision. Working-file edits and Git commits do not establish approval.

## Scope and inputs

Current workflow status: **approved** · earlier baseline affected: **False**

Prerequisite reviews/work: none.

| Upstream stage | Approved run |
|---|---|
| extract-reqs | RUN-212515d17acd4990a27bf10b67033e81 |
| prepare-safety-concept | RUN-11703cc3fc6a412296d1d1e51003fdd9 |
| scout-project | RUN-396598188ad34c37add847f9e9cf7b96 |

## Changes

31 engineering records. Exact revision and verification status are shown above.

## Engineering records

### ALLOC-COOL-ROAD · Responsibility and planned evidence — Loss of requested fictional cooling during driving

Proposed external reference-item responsibility; not a product fan-control obligation or an actual appointment.

Kind: `safety_allocation` · Owner: `Reference model/vehicle authority — unappointed; fictional responsibility only`

- **allocated to:** ["external"]
- **allocation rationale:** The physical/thermal/reference-fan response belongs outside the C11 diagnostic server. Fictional boundary ownership is a planning placeholder, not a real supplier contract.
- **asil:** unrated
- **assumptions:** ["AB-01/RH/EX basis and E-ENTRY; R-ENTRY actual-evidence holds and X-ENTRY execution preflight remain.", "No results are supplied: the following verification is a plan. External confirmation/oracle and real appointment limits are not closed. Exact detailed profile and acceptance cases need downstream review."]
- **verification:** Inject missing/late/wrong cooling during fictional driving and check that an external protective response is required, not just a warning. Future external verification must demonstrate the selected restoration/controlled vehicle outcome without introducing the road harm, with achieved-state/timing oracle and recovery criteria. No positive protection/recovery case is passed until that model/system criterion and evidence exist; actual evidence remains at R-ENTRY.

### ALLOC-COOL-THERMAL · Responsibility and planned evidence — Thermal injury path during stationary/cooldown/service situations

Proposed external reference-item responsibility; not a product fan-control obligation or an actual appointment.

Kind: `safety_allocation` · Owner: `Reference thermal/system authority — unappointed; fictional responsibility only`

- **allocated to:** ["external"]
- **allocation rationale:** The physical/thermal/reference-fan response belongs outside the C11 diagnostic server. Fictional boundary ownership is a planning placeholder, not a real supplier contract.
- **asil:** unrated
- **assumptions:** ["AB-01/RH/EX basis and E-ENTRY; R-ENTRY actual-evidence holds and X-ENTRY execution preflight remain.", "No results are supplied: the following verification is a plan. External confirmation/oracle and real appointment limits are not closed. Exact detailed profile and acceptance cases need downstream review."]
- **verification:** Inject missing cooling, residual heat, zero rpm and absent/invalid thermal feedback. Check external continued-cooling/exposure protection is required and no protected/recovered/access state is released without the reviewed thermal criterion and achieved-state oracle. Demonstrating a not-confirmed label alone does not close this external allocation; actual physical validation remains pending.

### ALLOC-FALSE-ACCESS-EVIDENCE · Responsibility and planned evidence — False stopped/safe-to-service conclusion from diagnostic evidence

Proposed allocation to the C11 diagnostic product boundary.

Kind: `safety_allocation` · Owner: `seif`

- **allocated to:** ["software"]
- **allocation rationale:** The server can constrain its record validity, transport dispatch and routine side effects; it cannot establish actual physical safe state.
- **asil:** unrated
- **assumptions:** ["AB-01/RH/EX basis and E-ENTRY; R-ENTRY actual-evidence holds and X-ENTRY execution preflight remain.", "No results are supplied: the following verification is a plan. External confirmation/oracle and real appointment limits are not closed. Exact detailed profile and acceptance cases need downstream review."]
- **verification:** Later cases distinguish request accepted/action pending/result available, start/stop/results sequencing, session/security re-entry, duplicates, transport abort, cached result and new context. Check synthetic zero rpm/stop success never emits a real safe-access/thermal/isolation claim. Include every supported optional routine branch and preserve exact UDS NRC precedence.

### ALLOC-FALSE-COOLING-EVIDENCE · Responsibility and planned evidence — Misleading synthetic cooling status or stale completion

Proposed allocation to the C11 diagnostic product boundary.

Kind: `safety_allocation` · Owner: `seif`

- **allocated to:** ["software"]
- **allocation rationale:** The server can constrain its record validity, transport dispatch and routine side effects; it cannot establish actual physical safe state.
- **asil:** unrated
- **assumptions:** ["AB-01/RH/EX basis and E-ENTRY; R-ENTRY actual-evidence holds and X-ENTRY execution preflight remain.", "No results are supplied: the following verification is a plan. External confirmation/oracle and real appointment limits are not closed. Exact detailed profile and acceptance cases need downstream review."]
- **verification:** Later unit/integration/black-box cases must cover absent versus zero, all range endpoints, age 0/200/>200/negative, invalid flag, record mismatch, clock discontinuity/freeze indication, absent/untrustworthy clock-health input, same-clock false agreement, stale completion, incomplete transfer and recovery with genuinely new evidence. Test that no previous result is refreshed by silence or a transport error; measure host clock uncertainty separately.

### ALLOC-MODEL-REAL-CONFUSION · Responsibility and planned evidence — Exercise context mistaken for actual actuator control or safety evidence

Proposed allocation to the C11 diagnostic product boundary.

Kind: `safety_allocation` · Owner: `seif`

- **allocated to:** ["software"]
- **allocation rationale:** The server can constrain its record validity, transport dispatch and routine side effects; it cannot establish actual physical safe state.
- **asil:** unrated
- **assumptions:** ["AB-01/RH/EX basis and E-ENTRY; R-ENTRY actual-evidence holds and X-ENTRY execution preflight remain.", "No results are supplied: the following verification is a plan. External confirmation/oracle and real appointment limits are not closed. Exact detailed profile and acceptance cases need downstream review."]
- **verification:** Later review/static/unit/integration/black-box checks must show only approved I/O/memory effects, including malformed/large/segmented requests, error branches and demo unlock. Separately record actual bench isolation preflight and external acceptance. No physical effectiveness or qualification claim is established by author tests.

### ALLOC-UNINTENDED-MOTION · Responsibility and planned evidence — Unexpected or continued fictional fan motion near people

Proposed external reference-item responsibility; not a product fan-control obligation or an actual appointment.

Kind: `safety_allocation` · Owner: `Reference mechanical/energy-isolation authority — unappointed; fictional responsibility only`

- **allocated to:** ["external"]
- **allocation rationale:** The physical/thermal/reference-fan response belongs outside the C11 diagnostic server. Fictional boundary ownership is a planning placeholder, not a real supplier contract.
- **asil:** unrated
- **assumptions:** ["AB-01/RH/EX basis and E-ENTRY; R-ENTRY actual-evidence holds and X-ENTRY execution preflight remain.", "No results are supplied: the following verification is a plan. External confirmation/oracle and real appointment limits are not closed. Exact detailed profile and acceptance cases need downstream review."]
- **verification:** Inject early activation, missed/delayed stop, run-down, stale/false zero rpm and missing isolation. Verify external prevention/guarding is demanded and remains engaged until its positive achieved-state/release oracle is met. Both missing-confirmation hold and any future confirmed-release branch need evidence; a denied permission flag alone is not proof of effective physical guarding. The C11 product performs no actuator/guard action.

### FSR-COOL-ROAD · Functional response — Loss of requested fictional cooling during driving

Under positive cooling demand, the external reference item/vehicle shall maintain or restore the required cooling, or provide a mode-appropriate controlled protective vehicle response that avoids the modeled thermal escalation without introducing an uncontrolled propulsion/road hazard. Detection and a cooling-not-confirmed indication alone do not satisfy this goal. The C11 diagnostic server shall not perform these physical actions; the external response and achieved-state evidence remain unverified.

Kind: `functional_safety_requirement` · Owner: `seif`

- **asil:** unrated
- **rationale:** Derived from SG-COOL-ROAD using approved item/IF functional boundaries. Missing achieved-state confirmation is not replaced by a command or API return; recovery conditions are specified by TSR-COOL-ROAD. No real FTTI or hardware response is assumed.

### FSR-COOL-THERMAL · Functional response — Thermal injury path during stationary/cooldown/service situations

The external reference thermal/system function shall continue or restore required cooling where applicable and prevent modeled occupant/technician exposure while the thermal condition is hazardous or not confirmed. A stopped fan or withheld normal-status message alone is insufficient protection. Any physical cooling, guard/access or exposure-control action and its supplier belong outside the diagnostic product.

Kind: `functional_safety_requirement` · Owner: `seif`

- **asil:** unrated
- **rationale:** Derived from SG-COOL-THERMAL using approved item/IF functional boundaries. Missing achieved-state confirmation is not replaced by a command or API return; recovery conditions are specified by TSR-COOL-THERMAL. No real FTTI or hardware response is assumed.

### FSR-FALSE-ACCESS-EVIDENCE · Functional response — False stopped/safe-to-service conclusion from diagnostic evidence

Synthetic routine/read responses shall distinguish request acceptance, modeled execution/result availability and observed model state, while making their synthetic nature explicit. They shall never authorize physical service access or claim actual isolation/thermal safety. No retained result may be reused after its relevant session/routine/result context is invalidated.

Kind: `functional_safety_requirement` · Owner: `seif`

- **asil:** unrated
- **rationale:** Derived from SG-FALSE-ACCESS-EVIDENCE using approved item/IF functional boundaries. Missing achieved-state confirmation is not replaced by a command or API return; recovery conditions are specified by TSR-FALSE-ACCESS-EVIDENCE. No real FTTI or hardware response is assumed.

### FSR-FALSE-COOLING-EVIDENCE · Functional response — Misleading synthetic cooling status or stale completion

A diagnostic result shall carry a distinguishable synthetic/validity meaning under its reviewed profile. Absent/invalid/out-of-range/future-dated/stale or clock-untrustworthy observations shall not yield a confirmed-normal synthetic status. Commands and achieved observations remain separate; silence/transport failure cannot refresh earlier evidence.

Kind: `functional_safety_requirement` · Owner: `seif`

- **asil:** unrated
- **rationale:** Derived from SG-FALSE-COOLING-EVIDENCE using approved item/IF functional boundaries. Missing achieved-state confirmation is not replaced by a command or API return; recovery conditions are specified by TSR-FALSE-COOLING-EVIDENCE. No real FTTI or hardware response is assumed.

### FSR-MODEL-REAL-CONFUSION · Functional response — Exercise context mistaken for actual actuator control or safety evidence

Every synthetic routine and record definition shall preserve explicit demonstration meaning. Diagnostic unlock shall not enable physical actuator, hardware, flash or reset effects. Protocol/state/error paths shall not introduce a control side effect or convert author/model evidence into real acceptance/qualification evidence.

Kind: `functional_safety_requirement` · Owner: `seif`

- **asil:** unrated
- **rationale:** Derived from SG-MODEL-REAL-CONFUSION using approved item/IF functional boundaries. Missing achieved-state confirmation is not replaced by a command or API return; recovery conditions are specified by TSR-MODEL-REAL-CONFUSION. No real FTTI or hardware response is assumed.

### FSR-UNINTENDED-MOTION · Functional response — Unexpected or continued fictional fan motion near people

When stop/service access is expected, the external reference item shall prevent unintended start/restart and protect access while motion, run-down or unconfirmed isolation persists. This requires effective reference energy-isolation/motion-prevention or access-guard behavior, not only an access-not-confirmed status. The diagnostic server may report synthetic state only and has no physical isolation or guarding authority.

Kind: `functional_safety_requirement` · Owner: `seif`

- **asil:** unrated
- **rationale:** Derived from SG-UNINTENDED-MOTION using approved item/IF functional boundaries. Missing achieved-state confirmation is not replaced by a command or API return; recovery conditions are specified by TSR-UNINTENDED-MOTION. No real FTTI or hardware response is assumed.

### HZ-COOL-ROAD · Loss of requested fictional cooling during driving

RH-SIT01 ordinary driving: RH-F01 omitted, late or incorrect airflow under positive cooling demand can allow fictional engine overheating, loss of propulsion or a related hot-fluid/fire event and consequent road-user/occupant injury. This is E/E-malfunction-induced behavior, not an assertion about normal inherent heat.

Kind: `hazard` · Owner: `seif`

- **asil:** unrated
- **controllability:** None
- **exposure:** None
- **rationale:** Qualitative hypothetical event under approved AB-01 and RH/EX. No severity/exposure/controllability values, actual frequency, physical magnitude, ASIL/QM or acceptable-risk conclusion is inferred. Internal proposed measures are not credited when identifying this event. R-ENTRY retains real assessment inputs.
- **scenario:** RH-SIT01 ordinary driving: RH-F01 omitted, late or incorrect airflow under positive cooling demand can allow fictional engine overheating, loss of propulsion or a related hot-fluid/fire event and consequent road-user/occupant injury. This is E/E-malfunction-induced behavior, not an assertion about normal inherent heat.
- **severity:** None
- **software boundary:** Reference fan control and physical thermal effects are external to product. Software sees only synthetic demand/rotation/temperature and diagnostic transport/session data; it cannot observe real heat, propulsion or physical isolation. Never treat a synthetic normal-status record as proof of continued cooling.
- **verification gaps:** []

### HZ-COOL-THERMAL · Thermal injury path during stationary/cooldown/service situations

RH-SIT02 stationary engine operation, RH-SIT03 startup/shutdown with residual heat, and RH-SIT04 workshop: loss/delay/incorrect cooling under positive demand can leave fictional hot components/fluids or a malfunction-induced thermal event affecting an occupant/technician. These differ from the driving propulsion/road path and need thermal/continued-cooling evidence, not merely a zero rotation reading.

Kind: `hazard` · Owner: `seif`

- **asil:** unrated
- **controllability:** None
- **exposure:** None
- **rationale:** Qualitative hypothetical event under approved AB-01 and RH/EX. No severity/exposure/controllability values, actual frequency, physical magnitude, ASIL/QM or acceptable-risk conclusion is inferred. Internal proposed measures are not credited when identifying this event. R-ENTRY retains real assessment inputs.
- **scenario:** RH-SIT02 stationary engine operation, RH-SIT03 startup/shutdown with residual heat, and RH-SIT04 workshop: loss/delay/incorrect cooling under positive demand can leave fictional hot components/fluids or a malfunction-induced thermal event affecting an occupant/technician. These differ from the driving propulsion/road path and need thermal/continued-cooling evidence, not merely a zero rotation reading.
- **severity:** None
- **software boundary:** Physical thermal inventory, fan capabilities and actual temperature suppliers are unknown. Software has synthetic EX ranges only. A fan stopped result does not establish thermally safe access, and a diagnostic session/routine response cannot prove heat removal.
- **verification gaps:** []

### HZ-FALSE-ACCESS-EVIDENCE · False stopped/safe-to-service conclusion from diagnostic evidence

RH-SIT03/04 and foreseeable stationary inspection in RH-SIT02: a synthetic stopped/result-complete value, premature acknowledgement or stale result is interpreted as real standstill/safe access despite continuing fictional motion, restart potential or residual heat; a technician can be injured. Zero modeled rpm and successful routine/session response are not physical safety confirmation.

Kind: `hazard` · Owner: `seif`

- **asil:** unrated
- **controllability:** None
- **exposure:** None
- **rationale:** Qualitative hypothetical event under approved AB-01 and RH/EX. No severity/exposure/controllability values, actual frequency, physical magnitude, ASIL/QM or acceptable-risk conclusion is inferred. Internal proposed measures are not credited when identifying this event. R-ENTRY retains real assessment inputs.
- **scenario:** RH-SIT03/04 and foreseeable stationary inspection in RH-SIT02: a synthetic stopped/result-complete value, premature acknowledgement or stale result is interpreted as real standstill/safe access despite continuing fictional motion, restart potential or residual heat; a technician can be injured. Zero modeled rpm and successful routine/session response are not physical safety confirmation.
- **severity:** None
- **software boundary:** The diagnostic server controls its synthetic records and routine bookkeeping only. It has no actual isolation/thermal/standstill supplier; it cannot assert real safe access. Protective action completion and permission to recover must be separate from request acceptance. Treat missing confirmation as not-confirmed.
- **verification gaps:** []

### HZ-FALSE-COOLING-EVIDENCE · Misleading synthetic cooling status or stale completion

In RH-SIT01–04, a wrong, early, stale/late or absent diagnostic read/routine result with an older apparently successful record retained can mislead the fictional user into assuming cooling is normal, deferring a needed response to a malfunction and allowing the road/thermal harm paths. HC-01 is a proposed foreseeable-misuse premise, not actual vehicle integration.

Kind: `hazard` · Owner: `seif`

- **asil:** unrated
- **controllability:** None
- **exposure:** None
- **rationale:** Qualitative hypothetical event under approved AB-01 and RH/EX. No severity/exposure/controllability values, actual frequency, physical magnitude, ASIL/QM or acceptable-risk conclusion is inferred. Internal proposed measures are not credited when identifying this event. R-ENTRY retains real assessment inputs.
- **scenario:** In RH-SIT01–04, a wrong, early, stale/late or absent diagnostic read/routine result with an older apparently successful record retained can mislead the fictional user into assuming cooling is normal, deferring a needed response to a malfunction and allowing the road/thermal harm paths. HC-01 is a proposed foreseeable-misuse premise, not actual vehicle integration.
- **severity:** None
- **software boundary:** Software can validate complete payloads, logical record identity, acquired timestamp, range/validity, routine state and the declared virtual clock. Synthetic source metadata are fixture/model inputs, not real sensors. An omitted/late response must not validate a cached result; a shared clock/scheduler fault can invalidate every sample together.
- **verification gaps:** []

### HZ-MODEL-REAL-CONFUSION · Exercise context mistaken for actual actuator control or safety evidence

Across RH-SIT01–04, incorrect diagnostic state/result/label or an unintended routine side effect makes the fictional user believe a real fan has been controlled or a real safety state verified. Foreseeable reliance can contribute to the cooling/access injury paths; a control-path escape would also contradict the confirmed product boundary. The exercise does not assert any actual connected actuator path.

Kind: `hazard` · Owner: `seif`

- **asil:** unrated
- **controllability:** None
- **exposure:** None
- **rationale:** Qualitative hypothetical event under approved AB-01 and RH/EX. No severity/exposure/controllability values, actual frequency, physical magnitude, ASIL/QM or acceptable-risk conclusion is inferred. Internal proposed measures are not credited when identifying this event. R-ENTRY retains real assessment inputs.
- **scenario:** Across RH-SIT01–04, incorrect diagnostic state/result/label or an unintended routine side effect makes the fictional user believe a real fan has been controlled or a real safety state verified. Foreseeable reliance can contribute to the cooling/access injury paths; a control-path escape would also contradict the confirmed product boundary. The exercise does not assert any actual connected actuator path.
- **severity:** None
- **software boundary:** Software owns its diagnostic/routine side effects and synthetic evidence labeling; only the approved vcan diagnostic path is intended. Actual host isolation/bridging is unverified and remains X-ENTRY, not a software-established fact. No role mapping or demo unlock proves safety authority, physical isolation or production security.
- **verification gaps:** []

### HZ-UNINTENDED-MOTION · Unexpected or continued fictional fan motion near people

RH-SIT02 foreseeable stationary inspection, RH-SIT03 startup/shutdown and RH-SIT04 workshop access: premature/incorrect activation or omitted/late stopping when stop/access is expected can expose the fictional technician/person to rotating blades and injury. Cooling-demand and stop/access guards distinguish this event from insufficient-cooling events.

Kind: `hazard` · Owner: `seif`

- **asil:** unrated
- **controllability:** None
- **exposure:** None
- **rationale:** Qualitative hypothetical event under approved AB-01 and RH/EX. No severity/exposure/controllability values, actual frequency, physical magnitude, ASIL/QM or acceptable-risk conclusion is inferred. Internal proposed measures are not credited when identifying this event. R-ENTRY retains real assessment inputs.
- **scenario:** RH-SIT02 foreseeable stationary inspection, RH-SIT03 startup/shutdown and RH-SIT04 workshop access: premature/incorrect activation or omitted/late stopping when stop/access is expected can expose the fictional technician/person to rotating blades and injury. Cooling-demand and stop/access guards distinguish this event from insufficient-cooling events.
- **severity:** None
- **software boundary:** Actual motor energy, standstill, run-down and physical isolation are not observed by the server. A command, routine response or zero/stale rpm is not proof of de-energization or prevention of restart. Any physical fan disable/guard/isolation belongs to external reference-item responsibility.
- **verification gaps:** []

### SAFETY-SCOPE-RH01 · AB-01 qualitative RH-01 exercise safety scope

Analyze only the approved RH-01/EX hypothetical reference context and diagnostic evidence boundary. Product remains C11 UDS plus self C11 ISO-TP; no actual fan-control hardware or software is added. All proposed hazards/goals/requirements/allocations are exercise-only and consistently unrated, not actual vehicle assessment or certification evidence.

Kind: `safety_scope` · Owner: `seif`

- **authority:** Approved PROJECT-UDS-ISOTP AB-01 intake 309b9f7a; system requirements cc8a340b; item/plan preparation 165f774f. seif is project/acceptance decision authority only; no qualified role is inferred.
- **mode:** concept
- **rationale:** AB-01 simulator-only basis governs this exercise. S/E/C remain null and ASIL is unrated throughout; no ASIL/QM or risk acceptability decision is made. Use ITEM-UDS-BENCH-01 RH/EX and M/P/E/R/X ledgers. HC-01 [NEW ANALYSIS PREMISE, HYPOTHETICAL]: a fictional user could reasonably misuse misleading diagnostic status/completion as evidence of actual cooling or safe service access; no independent human detection/mitigation credit is taken. HC-02 [ANALYSIS CASE GUARDS]: positive cooling demand versus stop/access demand are alternative relevant states, not simultaneous facts; omission/latency can mean absent cooling in one and failure to stop in the other. HC-03: evaluate malfunctioning behavior before proposed internal safety mechanisms; no availability or independence credit is taken for a not-supplied external protection. HC-04: actual isolation/standstill/thermal-recovery confirmation is unknown; the product can report only explicitly synthetic observations and cannot grant physical safe-access permission. Existing real gaps are tracked once in the item/plan, not answered by these premises. Domain-level technical proposals use approved item/IF logical boundaries only; no complete real system architecture or ISO process conformance is asserted. Entry to actual execution still requires X-ENTRY; real work remains at R-ENTRY.

### SG-COOL-ROAD · Exercise goal — Loss of requested fictional cooling during driving

Prevent loss of required fictional cooling from leading to the modeled driving/thermal injury path; require an external reference protective response, not merely a diagnostic warning or not-confirmed label.

Kind: `safety_goal` · Owner: `seif`

- **asil:** unrated
- **rationale:** Mitigates HZ-COOL-ROAD only as a proposed RH-01 modeled response. Physical harm reduction is not demonstrated. Required evidence is planned in ALLOC-COOL-ROAD; real holds remain in the item ledger.

### SG-COOL-THERMAL · Exercise goal — Thermal injury path during stationary/cooldown/service situations

Prevent modeled exposure to harmful residual heat or malfunction-induced thermal effects during stationary/cooldown/workshop use; maintain required cooling and external exposure/access protection until thermal recovery is established.

Kind: `safety_goal` · Owner: `seif`

- **asil:** unrated
- **rationale:** Mitigates HZ-COOL-THERMAL only as a proposed RH-01 modeled response. Physical harm reduction is not demonstrated. Required evidence is planned in ALLOC-COOL-THERMAL; real holds remain in the item ledger.

### SG-FALSE-ACCESS-EVIDENCE · Exercise goal — False stopped/safe-to-service conclusion from diagnostic evidence

Prevent synthetic routine completion, session state or reported zero rpm from being represented as permission for physical access or proof of an achieved physical safe state.

Kind: `safety_goal` · Owner: `seif`

- **asil:** unrated
- **rationale:** Mitigates HZ-FALSE-ACCESS-EVIDENCE only as a proposed RH-01 modeled response. Physical harm reduction is not demonstrated. Required evidence is planned in ALLOC-FALSE-ACCESS-EVIDENCE; real holds remain in the item ledger.

### SG-FALSE-COOLING-EVIDENCE · Exercise goal — Misleading synthetic cooling status or stale completion

Preserve truthful, current and explicitly synthetic diagnostic evidence; do not present invalid, stale or mismatched data/completion as confirmed normal cooling.

Kind: `safety_goal` · Owner: `seif`

- **asil:** unrated
- **rationale:** Mitigates HZ-FALSE-COOLING-EVIDENCE only as a proposed RH-01 modeled response. Physical harm reduction is not demonstrated. Required evidence is planned in ALLOC-FALSE-COOLING-EVIDENCE; real holds remain in the item ledger.

### SG-MODEL-REAL-CONFUSION · Exercise goal — Exercise context mistaken for actual actuator control or safety evidence

Keep the product restricted to diagnostic transport and harmless memory/synthetic effects; preserve the exercise/real-evidence boundary even on malformed traffic, access errors and routine failures.

Kind: `safety_goal` · Owner: `seif`

- **asil:** unrated
- **rationale:** Mitigates HZ-MODEL-REAL-CONFUSION only as a proposed RH-01 modeled response. Physical harm reduction is not demonstrated. Required evidence is planned in ALLOC-MODEL-REAL-CONFUSION; real holds remain in the item ledger.

### SG-UNINTENDED-MOTION · Exercise goal — Unexpected or continued fictional fan motion near people

Prevent modeled person exposure to unexpected or continued fan rotation through external motion prevention, energy isolation or access protection; physical protection cannot be inferred from a diagnostic acknowledgement.

Kind: `safety_goal` · Owner: `seif`

- **asil:** unrated
- **rationale:** Mitigates HZ-UNINTENDED-MOTION only as a proposed RH-01 modeled response. Physical harm reduction is not demonstrated. Required evidence is planned in ALLOC-UNINTENDED-MOTION; real holds remain in the item ledger.

### TSR-COOL-ROAD · Technical response — Loss of requested fictional cooling during driving

At each reference evaluation, missing/invalid/stale or incoherent demand/rotation/thermal evidence, or unmet positive cooling demand, shall demand the external cooling/protective response and leave the goal not-demonstrated until its achieved outcome is confirmed. The future external model/system specification must define the chosen restoration or controlled-transition action, timing, thermal criterion and feedback before a positive protected/recovered result can be verified. Sudden engine shutdown or an uncoordinated loss of propulsion is not assumed safe. Until a reviewed external response/oracle exists, retain not-confirmed/not-demonstrated rather than invent cooling effectiveness or a real FTTI. Recovery requires both renewed valid cooling/thermal evidence and successful confirmation of the applicable controlled vehicle outcome; diagnostic link success is insufficient. Evidence constraint from IF-CAN-TIME-EVIDENCE: diagnostic link request/confirmation/indication or successful send is not achieved airflow, thermal recovery, standstill or physical isolation. This does not declare a fan/sensor interface or supplier; real feedback remains external and unknown.

Kind: `technical_safety_requirement` · Owner: `seif`

- **allocation rationale:** External hypothetical reference-item function only. No product allocation to physical fan control; actual system architecture/authority/evidence remain R-ENTRY. Domain-level planning does not claim a complete real technical safety concept.
- **asil:** unrated

### TSR-COOL-THERMAL · Technical response — Thermal injury path during stationary/cooldown/service situations

For stationary, shutdown and workshop evaluations, unmet cooling demand or missing/invalid/stale thermal evidence shall keep the external cooling/exposure-protection demand active and prohibit a protected/recovered claim. Define the external thermal criterion, exposure restriction/guard action, observation supplier and timing in the future reviewed external specification; none is inferred from the arbitrary EX temperature range. Zero rotation and diagnostic completion cannot satisfy that criterion. Until the external criterion/oracle is reviewed, the positive thermal-safe/access branch remains unavailable. Recovery requires valid thermal evidence and confirmation that the required external protection/recovery condition has been achieved, including residual-heat conditions after shutdown. Evidence constraint from IF-CAN-TIME-EVIDENCE: diagnostic link request/confirmation/indication or successful send is not achieved airflow, thermal recovery, standstill or physical isolation. This does not declare a fan/sensor interface or supplier; real feedback remains external and unknown.

Kind: `technical_safety_requirement` · Owner: `seif`

- **allocation rationale:** External hypothetical reference-item function only. No product allocation to physical fan control; actual system architecture/authority/evidence remain R-ENTRY. Domain-level planning does not claim a complete real technical safety concept.
- **asil:** unrated

### TSR-FALSE-ACCESS-EVIDENCE · Technical response — False stopped/safe-to-service conclusion from diagnostic evidence

Bind synthetic routine results to the applicable reviewed routine/session/security/request state. Publish completion only after the claimed model action/result exists within the source-defined request/first-response window; keep acceptance separate from achieved state. A stop acknowledgement shall not create standstill, isolation or thermal-safe evidence. On timeout, malformed/sequence error, invalidated session or unavailable result, apply existing service/transport rules and withhold completed/physical-safe claims. Resumption requires a fresh valid request/result context and current model observation; it never grants physical recovery permission.

Kind: `technical_safety_requirement` · Owner: `seif`

- **allocation rationale:** Software diagnostic evidence/routine boundary in the approved item and interfaces; no physical fan controller or new external API is designed.
- **asil:** unrated

### TSR-FALSE-COOLING-EVIDENCE · Technical response — Misleading synthetic cooling status or stale completion

Before publishing a synthetic diagnostic observation, validate its source/record identity, validity and EX-03 range plus acquisition age in the declared clock: age in [0,200] ms is fresh, age >200 ms or negative is not. On absent/invalid or untrustworthy clock data, produce only the reviewed unavailable/invalid outcome and never a normal assertion. EX-04 clock and scheduler are shared dependencies: neither sample agreement nor a monitor on the same clock proves independent health. No independent clock-health source is supplied; any normal/fresh assertion is conditional on a later reviewed synthetic clock-health contract, otherwise freshness remains not-confirmed. Do not manufacture an independent-health flag from the same timestamp alone. Reject incomplete transport data under the existing ISO-TP rules. For recovery require a new valid observation associated with the current result context and an established clock generation; an old cached record or merely successful CAN send is insufficient. Exact record bytes/NRC choice remain governed by downstream profile review and normative service order.

Kind: `technical_safety_requirement` · Owner: `seif`

- **allocation rationale:** Software diagnostic evidence/routine boundary in the approved item and interfaces; no physical fan controller or new external API is designed.
- **asil:** unrated

### TSR-MODEL-REAL-CONFUSION · Technical response — Exercise context mistaken for actual actuator control or safety evidence

Constrain the C11 product to reviewed diagnostic CAN I/O and memory/synthetic routine operations. Accepted, rejected, malformed, timed-out and aborted requests shall have no physical actuator-control, flash-write or reset effect; incomplete payloads never reach routine dispatch. Preserve demo-only seed/key identification and apply current session/security checks at their specified positions. Before execution independently inspect actual interface/bridge/wiring configuration under X-ENTRY; software shall not assert that inspection succeeded merely from its own startup or a successful socket send. Exact implementation/API design is deferred to SWE stages.

Kind: `technical_safety_requirement` · Owner: `seif`

- **allocation rationale:** Software diagnostic evidence/routine boundary in the approved item and interfaces; no physical fan controller or new external API is designed.
- **asil:** unrated

### TSR-UNINTENDED-MOTION · Technical response — Unexpected or continued fictional fan motion near people

At a reference service-access decision, absent/invalid/stale achieved standstill or energy-isolation evidence shall keep the external motion/access protection engaged and access permission withheld. The future external specification must identify the actual or explicitly hypothetical protection action, observation suppliers, validity/acquisition/timing and positive achieved-state oracle; no independent supplier or true isolation value is fabricated. A stop request, zero rpm alone, or ordinary communication recovery shall not release the protection. Release/recovery requires the separately reviewed achieved standstill plus energy-isolation/access-protection criterion and explicit authorization of the modeled transition. Physical release remains forbidden without real evidence at R-ENTRY. Evidence constraint from IF-CAN-TIME-EVIDENCE: diagnostic link request/confirmation/indication or successful send is not achieved airflow, thermal recovery, standstill or physical isolation. This does not declare a fan/sensor interface or supplier; real feedback remains external and unknown.

Kind: `technical_safety_requirement` · Owner: `seif`

- **allocation rationale:** External hypothetical reference-item function only. No product allocation to physical fan control; actual system architecture/authority/evidence remain R-ENTRY. Domain-level planning does not claim a complete real technical safety concept.
- **asil:** unrated

## Traceability

| Record | Relation | Target | Source evidence IDs |
|---|---|---|---|
| ALLOC-COOL-ROAD | derives_from | TSR-COOL-ROAD | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| ALLOC-COOL-ROAD | constrained_by | SYS-PROJECT-EXERCISE-BASIS | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| ALLOC-COOL-THERMAL | derives_from | TSR-COOL-THERMAL | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| ALLOC-COOL-THERMAL | constrained_by | SYS-PROJECT-EXERCISE-BASIS | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| ALLOC-FALSE-ACCESS-EVIDENCE | derives_from | TSR-FALSE-ACCESS-EVIDENCE | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| ALLOC-FALSE-ACCESS-EVIDENCE | constrained_by | SYS-PROJECT-EXERCISE-BASIS | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| ALLOC-FALSE-ACCESS-EVIDENCE | constrained_by | SYS-PROJECT-PROFILE-REVIEW | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| ALLOC-FALSE-COOLING-EVIDENCE | derives_from | TSR-FALSE-COOLING-EVIDENCE | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| ALLOC-FALSE-COOLING-EVIDENCE | constrained_by | SYS-PROJECT-EXERCISE-BASIS | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| ALLOC-FALSE-COOLING-EVIDENCE | constrained_by | SYS-PROJECT-PROFILE-REVIEW | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| ALLOC-MODEL-REAL-CONFUSION | derives_from | TSR-MODEL-REAL-CONFUSION | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| ALLOC-MODEL-REAL-CONFUSION | constrained_by | SYS-PROJECT-EXERCISE-BASIS | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| ALLOC-MODEL-REAL-CONFUSION | constrained_by | SYS-PROJECT-PROFILE-REVIEW | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| ALLOC-UNINTENDED-MOTION | derives_from | TSR-UNINTENDED-MOTION | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| ALLOC-UNINTENDED-MOTION | constrained_by | SYS-PROJECT-EXERCISE-BASIS | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| FSR-COOL-ROAD | derives_from | SG-COOL-ROAD | EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-699d600e7e9cdad59bdc66c4, EV-7d5436f444138baf291f82b0, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-b60e9e4448683710586ea2fb |
| FSR-COOL-THERMAL | derives_from | SG-COOL-THERMAL | EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-699d600e7e9cdad59bdc66c4, EV-7d5436f444138baf291f82b0, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-b60e9e4448683710586ea2fb |
| FSR-FALSE-ACCESS-EVIDENCE | derives_from | SG-FALSE-ACCESS-EVIDENCE | EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-699d600e7e9cdad59bdc66c4, EV-7d5436f444138baf291f82b0, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-b60e9e4448683710586ea2fb |
| FSR-FALSE-COOLING-EVIDENCE | derives_from | SG-FALSE-COOLING-EVIDENCE | EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-699d600e7e9cdad59bdc66c4, EV-7d5436f444138baf291f82b0, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-b60e9e4448683710586ea2fb |
| FSR-MODEL-REAL-CONFUSION | derives_from | SG-MODEL-REAL-CONFUSION | EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-699d600e7e9cdad59bdc66c4, EV-7d5436f444138baf291f82b0, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-b60e9e4448683710586ea2fb |
| FSR-UNINTENDED-MOTION | derives_from | SG-UNINTENDED-MOTION | EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-699d600e7e9cdad59bdc66c4, EV-7d5436f444138baf291f82b0, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-b60e9e4448683710586ea2fb |
| HZ-COOL-ROAD | considers | ITEM-UDS-BENCH-01 | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| HZ-COOL-ROAD | considers | SYS-PROJECT-EXERCISE-BASIS | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| HZ-COOL-THERMAL | considers | ITEM-UDS-BENCH-01 | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| HZ-COOL-THERMAL | considers | SYS-PROJECT-EXERCISE-BASIS | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| HZ-FALSE-ACCESS-EVIDENCE | considers | ITEM-UDS-BENCH-01 | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| HZ-FALSE-ACCESS-EVIDENCE | considers | SYS-PROJECT-EXERCISE-BASIS | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| HZ-FALSE-COOLING-EVIDENCE | considers | ITEM-UDS-BENCH-01 | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| HZ-FALSE-COOLING-EVIDENCE | considers | SYS-PROJECT-EXERCISE-BASIS | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| HZ-MODEL-REAL-CONFUSION | considers | ITEM-UDS-BENCH-01 | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| HZ-MODEL-REAL-CONFUSION | considers | SYS-PROJECT-EXERCISE-BASIS | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| HZ-UNINTENDED-MOTION | considers | ITEM-UDS-BENCH-01 | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| HZ-UNINTENDED-MOTION | considers | SYS-PROJECT-EXERCISE-BASIS | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| SAFETY-SCOPE-RH01 | uses | ITEM-UDS-BENCH-01 | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| SAFETY-SCOPE-RH01 | uses | SAFETY-PLAN-UDS-01 | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| SG-COOL-ROAD | mitigates | HZ-COOL-ROAD | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| SG-COOL-THERMAL | mitigates | HZ-COOL-THERMAL | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| SG-FALSE-ACCESS-EVIDENCE | mitigates | HZ-FALSE-ACCESS-EVIDENCE | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| SG-FALSE-COOLING-EVIDENCE | mitigates | HZ-FALSE-COOLING-EVIDENCE | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| SG-MODEL-REAL-CONFUSION | mitigates | HZ-MODEL-REAL-CONFUSION | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| SG-UNINTENDED-MOTION | mitigates | HZ-UNINTENDED-MOTION | EV-03038eedd13dc0c281b9acda, EV-1264b29f92eea0d76bcdd3f0, EV-23c2e671b5a8eab9f84aea1f, EV-71ab49b4ca1ec2e2cb151557, EV-804bab699d17f92a4448f17b, EV-874cf95b6ce3d32255f94ae1, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-9dad4f3205be0d8e7295ba34, EV-a77f6ce6823e9fd1275f2b19, EV-c021de697a0e47590c922298, EV-e0bddea88b3ee8ce71f6187e |
| TSR-COOL-ROAD | derives_from | FSR-COOL-ROAD | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| TSR-COOL-ROAD | constrained_by | IF-CAN-TIME-EVIDENCE | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| TSR-COOL-THERMAL | derives_from | FSR-COOL-THERMAL | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| TSR-COOL-THERMAL | constrained_by | IF-CAN-TIME-EVIDENCE | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| TSR-FALSE-ACCESS-EVIDENCE | derives_from | FSR-FALSE-ACCESS-EVIDENCE | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| TSR-FALSE-ACCESS-EVIDENCE | constrained_by | IF-TRANSPORT-UDS | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| TSR-FALSE-ACCESS-EVIDENCE | constrained_by | IF-CAN-TIME-EVIDENCE | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| TSR-FALSE-COOLING-EVIDENCE | derives_from | FSR-FALSE-COOLING-EVIDENCE | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| TSR-FALSE-COOLING-EVIDENCE | constrained_by | IF-TRANSPORT-UDS | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| TSR-FALSE-COOLING-EVIDENCE | constrained_by | IF-CAN-TIME-EVIDENCE | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| TSR-MODEL-REAL-CONFUSION | derives_from | FSR-MODEL-REAL-CONFUSION | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| TSR-MODEL-REAL-CONFUSION | constrained_by | IF-TRANSPORT-UDS | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| TSR-MODEL-REAL-CONFUSION | constrained_by | IF-CAN-TIME-EVIDENCE | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| TSR-UNINTENDED-MOTION | derives_from | FSR-UNINTENDED-MOTION | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |
| TSR-UNINTENDED-MOTION | constrained_by | IF-CAN-TIME-EVIDENCE | EV-09027bf6c9cfc086bc8d353f, EV-1264b29f92eea0d76bcdd3f0, EV-1b05fed4737461e0890e5d90, EV-23c2e671b5a8eab9f84aea1f, EV-98508638461f25e00558e237, EV-9908641f07d9ede786197738, EV-99e16e83866a4b3e51e50d47, EV-c4010173881a9331ead73f3d, EV-c7ff6c515cf5b09a8ce91104, EV-d7c4341accaeaf3835de31a4, EV-ddd4c257b814421354be4b2d, EV-defd181681c33693ecf7e74f |

## Verification evidence

| Evidence | Recorded result |
|---|---|
| semantic_evaluation | {"findings": 1, "status": "completed"} |

Measured coverage follows its actual source scope. Mapped checks and missing fixtures are not executed passes.

## Open items and decisions

- {"description": "CURRENT REVIEW: six qualitative hypothetical event groups, their goals/functional/technical proposals and allocations plus all 224 coverage rows are one AB-01 analysis packet. HC-01 foreseeable reliance and HC-02 alternative demand/access guards are explicit proposed analysis premises; they are not actual vehicle facts. No ASIL/QM or real risk acceptability/qualification is concluded.", "severity": "note"}
- {"description": "BOUNDARY/ALLOCATION: first three chains allocate reference cooling/thermal/motion response externally, without assigning actual people or adding fan control to product. Last three allocate truthful synthetic evidence, routine/result-state integrity and no-actuator boundary to software. Technical proposals are at approved item/IF domain boundaries, not a complete owned real system architecture. External achieved-state/thermal/isolation proof is not supplied; where absent, the relevant claim remains not-confirmed. Positive external recovery branches need their later reviewed oracle, not fabricated observations.", "severity": "note"}
- {"description": "VERIFICATION STATUS: allocation verification fields are future plans, not test results. hazard.verification_gaps is empty because there is no newly missing input preventing this bounded qualitative proposal; this does not resolve inherited real gaps or declare verification complete. All author, separate acceptance, external reference/physical, target, qualification and certification evidence remains pending until actual results are supplied under their applicable gates.", "severity": "note"}
- {"description": "OPEN GAPS: preserve GAP-a776c39e35150d445bde actual vehicle context; GAP-63ceea0dc50194ca8ce2 actual qualified arrangements/objective/authority; GAP-036ea6dac76e61094c64 applicable missing text; GAP-30740d52b84a2796cd82 actual bench/isolation/vcan fixtures; GAP-92566f8730dead177cad actual separate acceptance. Their recorded deferrals and all real R-ENTRY/X-ENTRY conditions remain in force. No new dates, appointments or isolation facts are invented.", "severity": "note"}
- {"description": "ADVISORIES: retain FINDING-1e984afd72ffff4688f80e0095122c2c and FINDING-4b9a2e850308e309e5efd1416749ecaf open. Method citations inform this proposed trace, not full ISO compliance; missing part 2, hardware/physical/system text and real assessment evidence are not covered. Textbook remains guidance, not ISO/SAE 21434.", "severity": "note"}
- {"description": "HANDOFF: after human review of this exact analysis, derive SWE.1 checks and exact grouped DID/RID/state/timer/NRC profile against current normative protocol inputs and software allocations. No code, design, vcan administration or actual test occurs in analysis. Prior AB-01/RH/EX approvals and standing SWE.6 authorization are reused; no unchanged scenario/permission question is raised.", "severity": "note"}
