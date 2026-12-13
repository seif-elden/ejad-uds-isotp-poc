# swe2 — engineering work product

Document format: `ejad-stage-v1`

## Review identity

Status: **approved**

Run: `RUN-bf25d01ba11a4dbe8654ceb3da971a03`

Exact submitted revision: `42ec3ba5fc483ea18c667fca4bff7b97f7fd0ad201922ea84b292d24bae4fa57`

An approval applies to the recorded revision. Working-file edits and Git commits do not establish approval.

## Scope and inputs

Current workflow status: **blocked** · earlier baseline affected: **True**

Prerequisite reviews/work: swe1.

| Upstream stage | Approved run |
|---|---|
| analyze-safety | RUN-b44718a7cc364e1e8b2a4e7e82405702 |
| extract-reqs | RUN-212515d17acd4990a27bf10b67033e81 |
| prepare-safety-concept | RUN-11703cc3fc6a412296d1d1e51003fdd9 |
| scout-project | RUN-396598188ad34c37add847f9e9cf7b96 |
| swe1 | RUN-8ed00bf4e3474b0ab593e86b30bb72e1 |

## Changes

54 engineering records. Exact revision and verification status are shown above.

## Engineering records

### B-BOUNDARY · Boundary Policy And Synthetic-Only Safeguards scenario

Main path and separately bound approved check alternatives for this proposed single-threaded half-duplex architecture.

Kind: `behavior` · Owner: `seif`

- **acceptance conditions:** ["ACC-UDS-POSITIVE", "ACC-UDS-NEGATIVE", "ACC-ISOTP-MALFORMED"]
- **failure behavior:** Take the linked approved check outcome; suppress invalid positive response, abort partial transport, clear or retain state only as specified by approved requirements. The selected one-path half-duplex profile has no concurrent transfers. Preserve N_Result priority only for genuinely simultaneous outcomes detected in the same reachable state; no pairwise stimulus is added for mutually exclusive states.
- **trigger:** A complete validated UDS request, fixture observation, or transport event enters the applicable serialized scenario.

### B-CLIENT · Independent Python Acceptance Peer scenario

Main path and separately bound approved check alternatives for this proposed single-threaded half-duplex architecture.

Kind: `behavior` · Owner: `seif`

- **acceptance conditions:** ["ACC-UDS-POSITIVE", "ACC-UDS-NEGATIVE", "ACC-SESSION", "ACC-SECURITY-KEY", "ACC-SECURITY-DELAY", "ACC-ISOTP-MULTIFRAME", "ACC-ISOTP-FC", "ACC-ISOTP-SEQUENCE", "ACC-ISOTP-MALFORMED", "ACC-ISOTP-TIMEOUT"]
- **failure behavior:** Take the linked approved check outcome; suppress invalid positive response, abort partial transport, clear or retain state only as specified by approved requirements. The selected one-path half-duplex profile has no concurrent transfers. Preserve N_Result priority only for genuinely simultaneous outcomes detected in the same reachable state; no pairwise stimulus is added for mutually exclusive states.
- **trigger:** A complete validated UDS request, fixture observation, or transport event enters the applicable serialized scenario.

### B-CLOCK · Synthetic Observation Source scenario

Main path and separately bound approved check alternatives for this proposed single-threaded half-duplex architecture.

Kind: `behavior` · Owner: `seif`

- **acceptance conditions:** ["ACC-UDS-POSITIVE", "ACC-UDS-NEGATIVE"]
- **failure behavior:** Take the linked approved check outcome; suppress invalid positive response, abort partial transport, clear or retain state only as specified by approved requirements. The selected one-path half-duplex profile has no concurrent transfers. Preserve N_Result priority only for genuinely simultaneous outcomes detected in the same reachable state; no pairwise stimulus is added for mutually exclusive states.
- **trigger:** A complete validated UDS request, fixture observation, or transport event enters the applicable serialized scenario.

### B-DID · Did Service scenario

Main path and separately bound approved check alternatives for this proposed single-threaded half-duplex architecture.

Kind: `behavior` · Owner: `seif`

- **acceptance conditions:** ["ACC-UDS-POSITIVE", "ACC-UDS-NEGATIVE", "ACC-SESSION"]
- **failure behavior:** Follow the per-check DID matrix: mixed supported/unsupported returns supported records in request order and skips only unsupported DIDs; none supported returns NRC 31; locked secured DID returns NRC 33; malformed grammar/count and oversize use NRC 13/NRC 14. Preserve duplicates and exact record bytes. Invalid/unavailable F1A0 follows its exact vector. Transport failures never produce partial records.
- **trigger:** A complete validated UDS request, fixture observation, or transport event enters the applicable serialized scenario.

### B-PLATFORM · Raw Can Platform Adapter scenario

Main path and separately bound approved check alternatives for this proposed single-threaded half-duplex architecture.

Kind: `behavior` · Owner: `seif`

- **acceptance conditions:** ["ACC-UDS-POSITIVE", "ACC-ISOTP-MULTIFRAME", "ACC-ISOTP-MALFORMED"]
- **failure behavior:** Filter unrelated CAN IDs without changing any active N_AI state, buffer, or timer. Deliver configured-ID raw frames to ISO-TP for protocol-specific acceptance. Actual socket/device or TX/confirmation failures notify transport and abort only the affected active transfer; no partial UDS payload is dispatched.
- **trigger:** A complete validated UDS request, fixture observation, or transport event enters the applicable serialized scenario.

### B-ROUTINE · Memory-Only Routine Service scenario

Main path and separately bound approved check alternatives for this proposed single-threaded half-duplex architecture.

Kind: `behavior` · Owner: `seif`

- **acceptance conditions:** ["ACC-UDS-POSITIVE", "ACC-UDS-NEGATIVE", "ACC-SESSION"]
- **failure behavior:** Take the linked approved check outcome; suppress invalid positive response, abort partial transport, clear or retain state only as specified by approved requirements. The selected one-path half-duplex profile has no concurrent transfers. Preserve N_Result priority only for genuinely simultaneous outcomes detected in the same reachable state; no pairwise stimulus is added for mutually exclusive states.
- **trigger:** A complete validated UDS request, fixture observation, or transport event enters the applicable serialized scenario.

### B-ROUTINE-RESULTS · Independent Per-RID Result Retention scenario

Separates retained-result availability from RID 0202 execution state and preserves independent RID storage.

Kind: `behavior` · Owner: `seif`

- **acceptance conditions:** ["ACC-UDS-POSITIVE", "ACC-UDS-NEGATIVE", "ACC-SESSION"]
- **failure behavior:** Failed commit/read preserves both slots. Unavailable results return no stale bytes. RID-specific invalidation clears only the selected slot; session/context invalidation clears each affected RID by its own approved rule.
- **trigger:** A routine handler commits, reads, or invalidates one retained result slot.

### B-SECURITY · Demonstration Security Manager scenario

Main path and separately bound approved check alternatives for this proposed single-threaded half-duplex architecture.

Kind: `behavior` · Owner: `seif`

- **acceptance conditions:** ["ACC-SECURITY-KEY", "ACC-SECURITY-DELAY", "ACC-SESSION", "ACC-UDS-NEGATIVE"]
- **failure behavior:** Take the linked approved check outcome; suppress invalid positive response, abort partial transport, clear or retain state only as specified by approved requirements. The selected one-path half-duplex profile has no concurrent transfers. Preserve N_Result priority only for genuinely simultaneous outcomes detected in the same reachable state; no pairwise stimulus is added for mutually exclusive states.
- **trigger:** A complete validated UDS request, fixture observation, or transport event enters the applicable serialized scenario.

### B-SESSION · Session Manager scenario

Main path and separately bound approved check alternatives for this proposed single-threaded half-duplex architecture.

Kind: `behavior` · Owner: `seif`

- **acceptance conditions:** ["ACC-SESSION", "ACC-UDS-POSITIVE", "ACC-UDS-NEGATIVE"]
- **failure behavior:** Take the linked approved check outcome; suppress invalid positive response, abort partial transport, clear or retain state only as specified by approved requirements. The selected one-path half-duplex profile has no concurrent transfers. Preserve N_Result priority only for genuinely simultaneous outcomes detected in the same reachable state; no pairwise stimulus is added for mutually exclusive states. On transition to default, notify C-ROUTINE-RESULTS to apply each RID-specific invalidation; clearing either result does not affect the other.
- **trigger:** A complete validated UDS request, fixture observation, or transport event enters the applicable serialized scenario.

### B-TRANSPORT-FLOW · Iso-Tp Flow-Control Engine scenario

Main path and separately bound approved check alternatives for this proposed single-threaded half-duplex architecture.

Kind: `behavior` · Owner: `seif`

- **acceptance conditions:** ["ACC-ISOTP-FC", "ACC-ISOTP-SEQUENCE", "ACC-ISOTP-MALFORMED"]
- **failure behavior:** Apply the linked state-specific branch outcome. Reserved STmin continues at 127 ms. Invalid FS, FC.OVFLW, WAIT exhaustion, timeout, valid replacement request during RX, and unexpected or unawaited PDUs follow their separately specified outcomes; ignore cases do not mutate active transfer state. Only the active path is aborted where its approved outcome requires it.
- **trigger:** A complete validated UDS request, fixture observation, or transport event enters the applicable serialized scenario.

### B-TRANSPORT-MESSAGE · Iso-Tp Message Engine scenario

Main path and separately bound approved check alternatives for this proposed single-threaded half-duplex architecture.

Kind: `behavior` · Owner: `seif`

- **acceptance conditions:** ["ACC-ISOTP-MULTIFRAME", "ACC-ISOTP-SEQUENCE", "ACC-ISOTP-MALFORMED"]
- **failure behavior:** Ignore reserved PCI, invalid SF length/padding and invalid FF length as specified; do not dispatch or send FC for ignored malformed input. A valid oversized FF sends FC.OVFLW and aborts. An awaited wrong-SN CF aborts with N_WRONG_SN and discards partial data. Valid CFs reassemble; only a complete exact-length PDU reaches UDS. Unexpected-PDU handling follows the active flow state. Timer/link failures abort and report their approved outcome.
- **trigger:** A complete validated UDS request, fixture observation, or transport event enters the applicable serialized scenario.

### B-TRANSPORT-TIMERS · Monotonic Timer Service scenario

Main path and separately bound approved check alternatives for this proposed single-threaded half-duplex architecture.

Kind: `behavior` · Owner: `seif`

- **acceptance conditions:** ["ACC-ISOTP-FC", "ACC-ISOTP-TIMEOUT"]
- **failure behavior:** For genuinely simultaneous candidates in one active transfer, select the first applicable result in approved order: N_TIMEOUT_A, N_TIMEOUT_Bs, N_TIMEOUT_Cr, N_WRONG_SN, N_INVALID_FS, N_UNEXP_PDU, N_WFT_OVRN, N_BUFFER_OVFLW, N_ERROR. The single event loop snapshots currently pending outcomes before leaving the active state. TX_WAIT_FC compares N_Bs against invalid/unexpected FC; RX_WAIT_CF compares N_Cr against wrong-SN/unexpected CF. If candidates are not pending together, process events serially. One-path half-duplex precludes concurrent transfer contexts; do not create cross-context stimuli.
- **trigger:** A complete validated UDS request, fixture observation, or transport event enters the applicable serialized scenario.

### B-UDS-COMMON · Uds Common Dispatcher scenario

Main path and separately bound approved check alternatives for this proposed single-threaded half-duplex architecture.

Kind: `behavior` · Owner: `seif`

- **acceptance conditions:** ["ACC-UDS-POSITIVE", "ACC-UDS-NEGATIVE"]
- **failure behavior:** Take the linked approved check outcome; suppress invalid positive response, abort partial transport, clear or retain state only as specified by approved requirements. The selected one-path half-duplex profile has no concurrent transfers. Preserve N_Result priority only for genuinely simultaneous outcomes detected in the same reachable state; no pairwise stimulus is added for mutually exclusive states.
- **trigger:** A complete validated UDS request, fixture observation, or transport event enters the applicable serialized scenario.

### BUD-PLATFORM · Classical CAN frame budget

Proposed architecture budget based on an approved SWE.1 bound; verification and target evidence remain pending.

Kind: `budget` · Owner: `seif`

- **limit:** 8
- **metric:** Configured TX_DL
- **rationale:** Approved Classical CAN profile uses DLC/TX_DL 8 and 0x00 padding. vcan/bench evidence remains pending.
- **unit:** bytes

### BUD-SECURITY · Security delay budget

Proposed architecture budget based on an approved SWE.1 bound; verification and target evidence remain pending.

Kind: `budget` · Owner: `seif`

- **limit:** 10000
- **metric:** Demonstration lockout delay
- **rationale:** Approved demo profile: third wrong key begins 10000 ms delay; unavailable/regressing time remains locked. No production security claim.
- **unit:** ms

### BUD-SESSION · Session inactivity budget

Proposed architecture budget based on an approved SWE.1 bound; verification and target evidence remain pending.

Kind: `budget` · Owner: `seif`

- **limit:** 5000
- **metric:** S3 extended-session inactivity
- **rationale:** Approved profile: S3 restarts on complete physically addressed messages; expiry returns to default and relocks. Target/standard evidence remains open.
- **unit:** ms

### BUD-TRANSPORT-FLOW · Flow-control pacing budget

Proposed architecture budget based on an approved SWE.1 bound; verification and target evidence remain pending.

Kind: `budget` · Owner: `seif`

- **limit:** 5
- **metric:** Selected STmin
- **rationale:** Approved selected receive pacing; enforce from preceding CF data-link confirmation to next L_Data.request; no tolerance weakening. Target timing evidence pending.
- **unit:** ms

### BUD-TRANSPORT-MESSAGE · Application message capacity budget

Proposed architecture budget based on an approved SWE.1 bound; verification and target evidence remain pending.

Kind: `budget` · Owner: `seif`

- **limit:** 4095
- **metric:** Maximum application PDU
- **rationale:** Approved application payload cap; parse extended FF grammar before applying the bounded capacity; overflow aborts without unchecked allocation or truncation.
- **unit:** bytes

### BUD-TRANSPORT-TIMERS · Transport timeout and performance envelope

Proposed architecture budget based on an approved SWE.1 bound; verification and target evidence remain pending.

Kind: `budget` · Owner: `seif`

- **limit:** N_As/N_Ar/N_Bs/N_Cr=1000; expiry<=1500; N_Br+N_Ar<900; N_Cs+N_As<900
- **metric:** N_As/N_Ar/N_Bs/N_Cr and transport inequalities
- **rationale:** Timeouts use the approved origins/ends in B-TRANSPORT-TIMERS. Receiver N_Br+N_Ar starts at block-ending CF L_Data.indication; N_Br includes queue/scheduling/processing through next FC L_Data.request, and N_Ar ends at that FC L_Data.confirm (<900 ms). Sender N_Cs+N_As starts at prior CF L_Data.confirm; N_Cs includes pacing/queue/scheduling through next CF L_Data.request, and N_As ends at that CF L_Data.confirm (<900 ms). Linux timing is host-indicative; target timing, capture-clock mapping and uncertainty remain pending.
- **unit:** ms

### BUD-UDS-COMMON · UDS response timing budget

Proposed architecture budget based on an approved SWE.1 bound; verification and target evidence remain pending.

Kind: `budget` · Owner: `seif`

- **limit:** P2=50; P2*=5000
- **metric:** P2/P2* response parameters
- **rationale:** Approved session profile encodes P2=50 ms and P2*=5000 ms; no missing ISO 14229-2 conformance or target timing claim.
- **unit:** ms

### C-BOUNDARY · Boundary Policy And Synthetic-Only Safeguards

Architecture proposal; implementation and claims are not yet verified.

Kind: `component` · Owner: `seif`

- **deployment:** Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal.
- **responsibility:** boundary policy and synthetic-only safeguards. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence.

### C-CLIENT · Independent Python Acceptance Peer

Architecture proposal; implementation and claims are not yet verified.

Kind: `component` · Owner: `seif`

- **deployment:** Separate pinned Python acceptance environment, outside the diagnostic server process and C11 build.
- **responsibility:** Independent Python acceptance peer; constructs UDS requests and independently observes/decodes raw CAN and ISO-TP responses.

### C-CLOCK · Synthetic Observation Source

Architecture proposal; implementation and claims are not yet verified.

Kind: `component` · Owner: `seif`

- **deployment:** Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal.
- **responsibility:** synthetic observation source. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence.

### C-DID · Did Service

Architecture proposal; implementation and claims are not yet verified.

Kind: `component` · Owner: `seif`

- **deployment:** Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal.
- **responsibility:** DID service. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence.

### C-PLATFORM · Raw Can Platform Adapter

Architecture proposal; implementation and claims are not yet verified.

Kind: `component` · Owner: `seif`

- **deployment:** Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal.
- **responsibility:** raw CAN platform adapter. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence.

### C-ROUTINE · Memory-Only Routine Service

Architecture proposal; implementation and claims are not yet verified.

Kind: `component` · Owner: `seif`

- **deployment:** Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal.
- **responsibility:** memory-only routine service. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence.

### C-ROUTINE-RESULTS · Per-RID Routine Result Store

Owns retained result bytes and availability independently for RIDs 0201 and 0202; it does not execute routines.

Kind: `component` · Owner: `seif`

- **deployment:** In-process memory owned by the C diagnostic server; no physical sensor, actuator, or persistence claim.
- **responsibility:** Store only the last committed RID 0201 u32 sum and RID 0202 six-byte synthetic model status, each with an independent availability flag. A result update or invalidation for one RID never clears, mutates, or makes unavailable the other RID.

### C-SECURITY · Demonstration Security Manager

Architecture proposal; implementation and claims are not yet verified.

Kind: `component` · Owner: `seif`

- **deployment:** Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal.
- **responsibility:** demonstration security manager. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence.

### C-SESSION · Session Manager

Architecture proposal; implementation and claims are not yet verified.

Kind: `component` · Owner: `seif`

- **deployment:** Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal.
- **responsibility:** session manager. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence.

### C-SYNTHETIC-SOURCE · Synthetic RH-01 in-memory observation provider

Supplies only fixture values; it has no physical sensor, actuator, CAN bridge, or protection authority.

Kind: `component` · Owner: `seif`

- **deployment:** In-process fixture provider; synthetic data only.
- **responsibility:** Return one atomic synthetic RH-01 observation snapshot or no-sample indication. Preserve completeness/range validation inputs and acquisition CLOCK_MONOTONIC timestamp/sequence; do not infer clock health.

### C-TRANSPORT-FLOW · Iso-Tp Flow-Control Engine

Architecture proposal; implementation and claims are not yet verified.

Kind: `component` · Owner: `seif`

- **deployment:** Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal.
- **responsibility:** ISO-TP flow-control engine. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence.

### C-TRANSPORT-MESSAGE · Iso-Tp Message Engine

Architecture proposal; implementation and claims are not yet verified.

Kind: `component` · Owner: `seif`

- **deployment:** Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal.
- **responsibility:** ISO-TP message engine. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence.

### C-TRANSPORT-TIMERS · Monotonic Timer Service

Architecture proposal; implementation and claims are not yet verified.

Kind: `component` · Owner: `seif`

- **deployment:** Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal.
- **responsibility:** monotonic timer service. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence.

### C-UDS-COMMON · Uds Common Dispatcher

Architecture proposal; implementation and claims are not yet verified.

Kind: `component` · Owner: `seif`

- **deployment:** Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal.
- **responsibility:** UDS common dispatcher. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence.

### DEC-BOUNDARY-EXTERNAL · Keep physical protection outside diagnostic software

Proposed design choice for human review.

Kind: `design_decision` · Owner: `seif`

- **alternatives:** ["Claim software-confirmed isolation/cooling", "Add actuator control"]
- **rationale:** Product only reports synthetic diagnostic exercise data. Physical isolation, access protection, cooling, thermal safety and motion protection remain external responsibilities; open evidence/qualification/context holds remain open.

### DEC-F1A0-CONSTANTS · F1A0 byte constants from approved field layout

Proposed design choice for human review.

Kind: `design_decision` · Owner: `seif`

- **alternatives:** ["Hand-maintained literal full vectors"]
#### c_constants

| name | unit | value |
|---|---|---|
| F1A0_VERSION | byte | 1 |
| F1A0_SYNTHETIC_FLAG | bitmask | 128 |
| F1A0_PRESENT_FLAG | bitmask | 1 |
| F1A0_VALID_FLAG | bitmask | 2 |
| F1A0_FRESHNESS_CONFIRMED_FLAG | bitmask | 4 |
| F1A0_CLOCK_HEALTH_AVAILABLE_FLAG | bitmask | 8 |
| F1A0_RECORD_LENGTH | byte | 11 |
| F1A0_UDS_RESPONSE_LENGTH | byte | 14 |
| F1A0_UNAVAILABLE_AGE | u16 | 65535 |

- **rationale:** Generate record bytes from declared fields and assert 11-byte record and 14-byte UDS response. Absent response: 62 F1 A0 01 80 00 00 00 00 00 00 00 FF FF; present-invalid: 62 F1 A0 01 81 00 00 00 00 00 00 00 FF FF; valid: 62 F1 A0 01 83 32 01 F4 FF 9C 00 2A FF FF. These are generated from the field layout, not independently maintained literals.

### DEC-SERIAL-HALF-DUPLEX · Serialized userspace C11 transport and service execution

Proposed design choice for human review.

Kind: `design_decision` · Owner: `seif`

- **alternatives:** ["Concurrent worker queues with shared state", "Kernel-managed ISO-TP"]
- **rationale:** One active single-path half-duplex exchange avoids unsupported simultaneous error stimuli and keeps the existing C-owned transport boundary; concurrency changes require re-review.

### DEC-SYNTHETIC-OBSERVATION · Synthetic-only atomic observation and unavailable health

Proposed design choice for human review.

Kind: `design_decision` · Owner: `seif`

- **alternatives:** ["Physical sensor adapter", "Infer health from host clock"]
#### c_constants

| name | unit | value |
|---|---|---|
| OBS_PRESENT_DEMAND | bitmask | 1 |
| OBS_PRESENT_RPM | bitmask | 2 |
| OBS_PRESENT_TEMPERATURE | bitmask | 4 |
| OBS_PRESENT_SEQUENCE | bitmask | 8 |
| OBS_PRESENT_TIMESTAMP | bitmask | 16 |
| OBS_PRESENT_REQUIRED_MASK | bitmask | 31 |

- **rationale:** The declared input is an RH-01 fixture source, not a sensor. Atomic validation prevents mixed partial values. Clock health and freshness remain unavailable; exact no-sample and present-invalid bytes are generated from fields.

### DEC-TIMING-SOURCES · Separate protocol timer clock from capture evidence clock

Proposed design choice for human review.

Kind: `design_decision` · Owner: `seif`

- **alternatives:** ["Treat host send return as physical confirmation", "Conflate capture and protocol clock"]
- **rationale:** Use monotonic clock for software timer events and explicitly identified capture clock with mapping/uncertainty; host-simulated timing does not establish target or physical timing.

### DEC-TRANSPORT-RESULT-SELECTION · Single-path timer and transport-result arbitration

Proposed event-selection policy for human review; simultaneous-result tests remain conditional on observable same-state overlap.

Kind: `design_decision` · Owner: `seif`

- **alternatives:** ["First callback/event wins without collecting same-state candidates", "Collect candidates pending for one active protocol state before selecting a result"]
- **rationale:** Within one transfer, the event loop snapshots timeout and PDU outcomes pending for the active protocol state before selecting a result. If both exist, reduce them using the full approved N_Result order before changing state. In TX_WAIT_FC the candidate pair is N_Bs expiry versus invalid/unexpected FC; in RX_WAIT_CF it is N_Cr expiry versus wrong-SN/unexpected CF. This comparison applies only when the timer/PDU candidates are simultaneously pending; separate selection points are processed serially. Pair fixtures are run only if implementation evidence shows both candidates can be exposed together. No concurrent transfer contexts or cross-context stimuli are modeled.

### IF-BOUNDARY · Boundary Policy And Synthetic-Only Safeguards contract

Proposed interface contract for the approved requirement.

Kind: `interface` · Owner: `seif`

- **contract:** C-BOUNDARY reviews classifications from all server components and evidence owners; it exchanges synthetic-output labels, scope/hold status and approved boundary decisions. Each source component owns its behavior; physical protection remains external.
- **direction:** C-BOUNDARY reviews classifications from all server components and evidence owners; it exchanges synthetic-output labels, scope/hold status and approved boundary decisions. Each source component owns its behavior; physical protection remains external.
- **failure behavior:** No record may be labeled physical confirmation; missing evidence stays open and invalid/missing software data is reported unavailable.

### IF-CLIENT · Independent Python Acceptance Peer contract

Proposed interface contract for the approved requirement.

Kind: `interface` · Owner: `seif`

- **contract:** External Python acceptance peer ↔ C-PLATFORM over configured CAN IDs. It owns client request construction, response observation and independent UDS/ISO-TP decode; the C server never links or calls the peer.
- **direction:** External Python acceptance peer ↔ C-PLATFORM over configured CAN IDs. It owns client request construction, response observation and independent UDS/ISO-TP decode; the C server never links or calls the peer.
- **failure behavior:** Peer timeout, malformed response or CAN error is a test failure; it cannot alter server state or be treated as product response data.

### IF-CLOCK · Synthetic Observation Source contract

Proposed interface contract for the approved requirement.

Kind: `interface` · Owner: `seif`

- **contract:** C-DID calls C-CLOCK for F1A0 encoding; C-CLOCK reads the atomic sample from C-SYNTHETIC-SOURCE through IF-SYNTHETIC-OBSERVATION and returns the exact 11-byte record.
- **direction:** C-DID calls C-CLOCK for F1A0 encoding; C-CLOCK reads the atomic sample from C-SYNTHETIC-SOURCE through IF-SYNTHETIC-OBSERVATION and returns the exact 11-byte record.
- **failure behavior:** Absent or present-invalid sample returns the approved unavailable vectors/flags; clock-health and freshness remain unavailable (bits3/2=0, age=FFFF).

### IF-DID · Did Service contract

Proposed interface contract for the approved requirement.

Kind: `interface` · Owner: `seif`

- **contract:** C-UDS-COMMON sends the complete ordered ReadDataByIdentifier request plus session/security context to C-DID. C-DID owns DID lookup, per-DID permission/record acquisition, and ordered response assembly; it returns supported records in request order to C-UDS-COMMON, which owns UDS framing. Unsupported/unavailable DIDs are skipped when another requested DID is readable and no applicable access/error condition blocks the request; duplicates remain duplicated.
- **direction:** C-UDS-COMMON sends complete ReadDataByIdentifier payload and session/security context to C-DID; C-DID returns ordered DID response records or an approved NRC. C-DID owns DID lookup and record assembly; common owns UDS framing.
- **failure behavior:** For mixed supported/unsupported requests, skip only unsupported DIDs and return readable supported records in original request order. Return NRC 31 when none is supported/available in the active session; do not send an empty positive response. A secured supported DID that is locked returns its approved NRC 33, not a silent skip. Malformed grammar/count and oversize response retain their approved NRC 13/NRC 14 outcomes. F1A0 absent/present-invalid inputs return their exact approved records; never return stale bytes.

### IF-PLATFORM · Raw Can Platform Adapter contract

Proposed interface contract for the approved requirement.

Kind: `interface` · Owner: `seif`

- **contract:** An RX frame on the configured physical ID is delivered unchanged with its DLC and data; C-PLATFORM does not parse ISO-TP PCI or padding. Frames on unrelated CAN IDs are filtered before the active N_AI path and do not alter its state, buffers, or timers. Transport owns protocol-level frame acceptance. Platform owns socket/device I/O and raw-frame identity.
- **direction:** C-PLATFORM filters RX by configured CAN ID and passes matching raw frames {ID,DLC,data,timestamp} to C-TRANSPORT-MESSAGE. C-TRANSPORT-MESSAGE/FLOW request TX frames {configured ID,DLC,data[8]}; C-PLATFORM returns L_Data.confirm or link status.
- **failure behavior:** Unrelated CAN IDs are filtered silently and never abort an active transfer. Malformed ISO-TP PCI, DLC, or padding on a configured ID is passed to C-TRANSPORT-MESSAGE for its specified ignore/abort rule, not reported as a link fault. Actual socket/device read errors, TX submission errors, or failed/missing L_Data.confirm are reported to transport; the affected active transfer aborts with its approved transport result and no partial UDS payload is delivered.

### IF-ROUTINE · Memory-Only Routine Service contract

Proposed interface contract for the approved requirement.

Kind: `interface` · Owner: `seif`

- **contract:** C-UDS-COMMON sends complete RoutineControl payload plus accepted session/security context to C-ROUTINE; C-ROUTINE calls C-ROUTINE-RESULTS for one RID and returns complete service response/NRC. Handler owns per-RID validation and execution; store owns retained bytes/availability. Proposed invalidation is RID-specific: extended-session exit/result-context reset clears RID 0201; session exit or synthetic model-context invalidation clears RID 0202. Neither routine operation invalidates the other slot.
- **direction:** C-UDS-COMMON sends complete RoutineControl payload plus accepted session/security context to C-ROUTINE; C-ROUTINE calls C-ROUTINE-RESULTS for one RID and returns complete service response/NRC. Handler owns per-RID validation and execution; store owns retained bytes/availability.
- **failure behavior:** Return approved NRC for malformed, unsupported, locked, invalid-option, sequence or unavailable-result cases; rejected calls leave both RID stores unchanged and never cause physical effects.

### IF-ROUTINE-RESULTS · Independent retained routine results

Proposed in-process interface between routine execution and retained result storage.

Kind: `interface` · Owner: `seif`

- **contract:** Store two independent slots: RID 0201 availability plus u32 BE sum; RID 0202 availability plus its six-byte synthetic status record. Commit RID 0201 only after valid sum start. Commit RID 0202 on accepted start and update its demand-zero record on accepted stop; keep it available for the required start→stop→results sequence. Results reads do not change execution. Clear RID 0201 only on its approved result-context invalidation; clear RID 0202 only on its synthetic model-context invalidation. One slot operation cannot alter the other slot. Proposed invalidation triggers: clear the RID 0201 sum on extended-session exit/result-context reset; clear the RID 0202 model record on session exit or invalidation of its synthetic model context. Each clear operation is RID-local.
- **direction:** C-ROUTINE writes/reads the selected RID through C-ROUTINE-RESULTS; C-ROUTINE-RESULTS returns that RID availability and value to C-ROUTINE.
- **failure behavior:** Unavailable selected slot returns unavailable to C-ROUTINE, which emits the approved NRC 24; never return stale bytes. Failed commit/read leaves both slots unchanged. No physical state is inferred.

### IF-SECURITY · Demonstration Security Manager contract

Proposed interface contract for the approved requirement.

Kind: `interface` · Owner: `seif`

- **contract:** C-UDS-COMMON supplies complete SecurityAccess subfunction/key bytes and current session to C-SECURITY; C-SECURITY returns seed/key result, lockout state and NRC/permission outcome. Security owns demonstration level-01 state and delay counter.
- **direction:** C-UDS-COMMON supplies complete SecurityAccess subfunction/key bytes and current session to C-SECURITY; C-SECURITY returns seed/key result, lockout state and NRC/permission outcome. Security owns demonstration level-01 state and delay counter.
- **failure behavior:** Malformed or wrong keys follow the approved NRC/lockout transition; do not grant permission on error, reset, stale seed or other security level.

### IF-SESSION · Session Manager contract

Proposed interface contract for the approved requirement.

Kind: `interface` · Owner: `seif`

- **contract:** C-UDS-COMMON supplies complete DiagnosticSessionControl request and current session state to C-SESSION; C-SESSION returns target session, positive response parameters or NRC and any deferred post-response transition. Session owns S3 timer and session state. On an accepted transition from extended to default or S3 expiry, C-SESSION sends RID-scoped invalidation events to C-ROUTINE-RESULTS: RID 0201 sum clears on extended-session exit; RID 0202 synthetic status clears on session exit. Store applies each slot rule independently; clearing one never mutates the other.
- **direction:** C-UDS-COMMON supplies complete DiagnosticSessionControl request and current session state to C-SESSION; C-SESSION returns target session, positive response parameters or NRC and any deferred post-response transition. Session owns S3 timer and session state. C-SESSION also notifies C-ROUTINE-RESULTS of accepted session exit.
- **failure behavior:** Reject unsupported/malformed/condition-failing requests with the approved NRC and preserve state; timeout returns to default and performs approved security relock/cleanup.

### IF-SYNTHETIC-OBSERVATION · Synthetic observation source to DID consumer

Proposed in-process supplier interface for the sole declared SWE.1 input; not a physical sensor interface.

Kind: `interface` · Owner: `seif`

#### c_operations

| name | parameters | return_type |
|---|---|---|
| read_synthetic_observation | [{"name": "present_mask", "type": "uint8_t *"}, {"name": "demand_percent", "type": "uint8_t *"}, {"name": "rpm", "type": "uint16_t *"}, {"name": "temperature_deci_c", "type": "int16_t *"}, {"name": "sequence", "type": "uint16_t *"}, {"name": "acquisition_monotonic_ns", "type": "uint64_t *"}] | bool |

- **contract:** Atomic in-process snapshot. read_synthetic_observation returns false for no sample. On true, present_mask bit0=demand, bit1=rpm, bit2=temperature, bit3=sequence, bit4=acquisition timestamp; mask must equal 0x1F with reserved bits zero for a complete sample. Any missing required bit or reserved bit set is present-invalid and the consumer discards every value. Consumer validates demand 0..100%, rpm 0..5000, temperature -400..1500 deci°C and retains sequence/timestamp. Timestamp is CLOCK_MONOTONIC only; no age/freshness or clock-health claim is made.
- **direction:** C-SYNTHETIC-SOURCE supplies to C-CLOCK consumer
- **failure behavior:** False means no sample and encodes the absent vector. True with mask other than 0x1F or any malformed/out-of-range field means present-invalid and encodes the invalid vector. Both outcomes force bit3=0, bit2=0, age=0xFFFF.
#### input_bindings

| access | consumer | input | requirement | supplier |
|---|---|---|---|---|
| read_synthetic_observation() requires non-null pointers and returns one atomic snapshot. False means absent; true means present. present_mask bit0=demand, bit1=rpm, bit2=temperature, bit3=sequence, bit4=timestamp; only exact mask 0x1F with reserved bits zero is complete. | C-CLOCK | synthetic_observation | SR-CLOCK | C-SYNTHETIC-SOURCE |


### IF-TRANSPORT-FLOW · Iso-Tp Flow-Control Engine contract

Proposed interface contract for the approved requirement.

Kind: `interface` · Owner: `seif`

- **contract:** C-TRANSPORT-MESSAGE supplies parsed N_PCI, active N_AI, protocol state, declared length, sequence and timer outcomes. C-TRANSPORT-FLOW owns BS, WAIT count, STmin decoding and sender permission; it sends FC {FS,BS,STmin} requests to C-PLATFORM or grants CF pacing after valid CTS. Reserved STmin 0x80–0xF0 and 0xFA–0xFF decode to 127 ms for the remainder of the active transfer.
- **direction:** C-TRANSPORT-MESSAGE → C-TRANSPORT-FLOW for parsed events/state; C-TRANSPORT-FLOW → C-PLATFORM for FC TX requests and → C-TRANSPORT-MESSAGE for receive/send permissions and outcomes.
- **failure behavior:** Reserved STmin uses 127 ms and does not abort. Invalid FS 3–15 aborts the active sender with N_INVALID_FS; peer FC.OVFLW aborts with N_BUFFER_OVFLW; WAIT exhaustion and timer expiry use their approved N_Result. Unexpected-PDU policy is state-specific: IDLE ignores CF/FC/unknown; RX processes valid expected CF, aborts old RX with N_UNEXP_PDU then processes a valid replacement SF/physical FF, and ignores unawaited CF/unknown/unexpected FC; TX processes valid FC and ignores unexpected SF/FF/CF, while malformed FC follows its specific error rule. Unrelated IDs are filtered by C-PLATFORM.

### IF-TRANSPORT-MESSAGE · Iso-Tp Message Engine contract

Proposed interface contract for the approved requirement.

Kind: `interface` · Owner: `seif`

- **contract:** C-PLATFORM supplies configured-ID raw CAN {ID,DLC,data,timestamp}. C-TRANSPORT-MESSAGE owns PCI parsing, RX_DL, padding, sequence, reassembly buffers and complete-PDU delivery to C-UDS-COMMON. It sends parsed FC/FF/CF events and active state to C-TRANSPORT-FLOW, and segments complete response PDUs returned for TX.
- **direction:** C-PLATFORM → C-TRANSPORT-MESSAGE for raw RX frames; C-TRANSPORT-MESSAGE → C-UDS-COMMON for one complete exact-length UDS PDU; reverse direction for complete response PDU and outbound frames via C-PLATFORM.
- **failure behavior:** Ignore reserved/unknown PCI types, invalid SF length/padding, and invalid FF length without UDS dispatch or FC. For a valid over-limit FF send FC.OVFLW and abort that receive. For an awaited CF with wrong SN abort with N_WRONG_SN, discard partial data and notify the transport result path; valid CFs update reassembly and only a complete exact-length payload reaches UDS. Unexpected/unawaited PDUs use the state-specific IF-TRANSPORT-FLOW rules. Timer or actual platform link failure aborts the affected active transfer and reports its approved transport outcome; never deliver partial UDS data.

### IF-TRANSPORT-TIMERS · Monotonic Timer Service contract

Proposed interface contract for the approved requirement.

Kind: `interface` · Owner: `seif`

- **contract:** C-TRANSPORT-MESSAGE/FLOW arm, cancel and poll monotonic N_As/N_Ar/N_Bs/N_Cr deadlines; C-TRANSPORT-TIMERS returns due expiries and same-state pending candidates. Timer service owns monotonic deadlines, not capture-clock evidence.
- **direction:** C-TRANSPORT-MESSAGE/FLOW arm, cancel and poll monotonic N_As/N_Ar/N_Bs/N_Cr deadlines; C-TRANSPORT-TIMERS returns due expiries and same-state pending candidates. Timer service owns monotonic deadlines, not capture-clock evidence.
- **failure behavior:** Expiry emits the corresponding N_TIMEOUT result to the active transport state; abort cancels related timers and partial payload is not delivered.

### IF-UDS-COMMON · Uds Common Dispatcher contract

Proposed interface contract for the approved requirement.

Kind: `interface` · Owner: `seif`

- **contract:** C-TRANSPORT-MESSAGE supplies one complete UDS PDU and length; C-UDS-COMMON parses SID/subfunction/service data, checks session/security and calls the selected handler. It accepts handler response payload/NRC, applies suppression/framing and returns one complete response PDU to transport.
- **direction:** C-TRANSPORT-MESSAGE supplies one complete UDS PDU and length; C-UDS-COMMON parses SID/subfunction/service data, checks session/security and calls the selected handler. It accepts handler response payload/NRC, applies suppression/framing and returns one complete response PDU to transport.
- **failure behavior:** Reject malformed/unknown/unsupported/unauthorized requests with the approved exact NRC and order; never invoke a handler before common checks or dispatch partial data.

## Components

| ID | Responsibility | Deployment |
|---|---|---|
| C-BOUNDARY | boundary policy and synthetic-only safeguards. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence. | Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal. |
| C-CLIENT | Independent Python acceptance peer; constructs UDS requests and independently observes/decodes raw CAN and ISO-TP responses. | Separate pinned Python acceptance environment, outside the diagnostic server process and C11 build. |
| C-CLOCK | synthetic observation source. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence. | Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal. |
| C-DID | DID service. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence. | Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal. |
| C-PLATFORM | raw CAN platform adapter. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence. | Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal. |
| C-ROUTINE | memory-only routine service. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence. | Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal. |
| C-ROUTINE-RESULTS | Store only the last committed RID 0201 u32 sum and RID 0202 six-byte synthetic model status, each with an independent availability flag. A result update or invalidation for one RID never clears, mutates, or makes unavailable the other RID. | In-process memory owned by the C diagnostic server; no physical sensor, actuator, or persistence claim. |
| C-SECURITY | demonstration security manager. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence. | Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal. |
| C-SESSION | session manager. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence. | Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal. |
| C-SYNTHETIC-SOURCE | Return one atomic synthetic RH-01 observation snapshot or no-sample indication. Preserve completeness/range validation inputs and acquisition CLOCK_MONOTONIC timestamp/sequence; do not infer clock health. | In-process fixture provider; synthetic data only. |
| C-TRANSPORT-FLOW | ISO-TP flow-control engine. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence. | Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal. |
| C-TRANSPORT-MESSAGE | ISO-TP message engine. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence. | Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal. |
| C-TRANSPORT-TIMERS | monotonic timer service. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence. | Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal. |
| C-UDS-COMMON | UDS common dispatcher. Proposed C11 userspace implementation; all time/performance values remain subject to downstream validation and target evidence. | Single-process simulator/bench application; serialized single-path half-duplex event loop unless a later reviewed design changes this proposal. |

## Interfaces

| ID | Direction | Contract | Failure behavior |
|---|---|---|---|
| IF-BOUNDARY | C-BOUNDARY reviews classifications from all server components and evidence owners; it exchanges synthetic-output labels, scope/hold status and approved boundary decisions. Each source component owns its behavior; physical protection remains external. | C-BOUNDARY reviews classifications from all server components and evidence owners; it exchanges synthetic-output labels, scope/hold status and approved boundary decisions. Each source component owns its behavior; physical protection remains external. | No record may be labeled physical confirmation; missing evidence stays open and invalid/missing software data is reported unavailable. |
| IF-CLIENT | External Python acceptance peer ↔ C-PLATFORM over configured CAN IDs. It owns client request construction, response observation and independent UDS/ISO-TP decode; the C server never links or calls the peer. | External Python acceptance peer ↔ C-PLATFORM over configured CAN IDs. It owns client request construction, response observation and independent UDS/ISO-TP decode; the C server never links or calls the peer. | Peer timeout, malformed response or CAN error is a test failure; it cannot alter server state or be treated as product response data. |
| IF-CLOCK | C-DID calls C-CLOCK for F1A0 encoding; C-CLOCK reads the atomic sample from C-SYNTHETIC-SOURCE through IF-SYNTHETIC-OBSERVATION and returns the exact 11-byte record. | C-DID calls C-CLOCK for F1A0 encoding; C-CLOCK reads the atomic sample from C-SYNTHETIC-SOURCE through IF-SYNTHETIC-OBSERVATION and returns the exact 11-byte record. | Absent or present-invalid sample returns the approved unavailable vectors/flags; clock-health and freshness remain unavailable (bits3/2=0, age=FFFF). |
| IF-DID | C-UDS-COMMON sends complete ReadDataByIdentifier payload and session/security context to C-DID; C-DID returns ordered DID response records or an approved NRC. C-DID owns DID lookup and record assembly; common owns UDS framing. | C-UDS-COMMON sends the complete ordered ReadDataByIdentifier request plus session/security context to C-DID. C-DID owns DID lookup, per-DID permission/record acquisition, and ordered response assembly; it returns supported records in request order to C-UDS-COMMON, which owns UDS framing. Unsupported/unavailable DIDs are skipped when another requested DID is readable and no applicable access/error condition blocks the request; duplicates remain duplicated. | For mixed supported/unsupported requests, skip only unsupported DIDs and return readable supported records in original request order. Return NRC 31 when none is supported/available in the active session; do not send an empty positive response. A secured supported DID that is locked returns its approved NRC 33, not a silent skip. Malformed grammar/count and oversize response retain their approved NRC 13/NRC 14 outcomes. F1A0 absent/present-invalid inputs return their exact approved records; never return stale bytes. |
| IF-PLATFORM | C-PLATFORM filters RX by configured CAN ID and passes matching raw frames {ID,DLC,data,timestamp} to C-TRANSPORT-MESSAGE. C-TRANSPORT-MESSAGE/FLOW request TX frames {configured ID,DLC,data[8]}; C-PLATFORM returns L_Data.confirm or link status. | An RX frame on the configured physical ID is delivered unchanged with its DLC and data; C-PLATFORM does not parse ISO-TP PCI or padding. Frames on unrelated CAN IDs are filtered before the active N_AI path and do not alter its state, buffers, or timers. Transport owns protocol-level frame acceptance. Platform owns socket/device I/O and raw-frame identity. | Unrelated CAN IDs are filtered silently and never abort an active transfer. Malformed ISO-TP PCI, DLC, or padding on a configured ID is passed to C-TRANSPORT-MESSAGE for its specified ignore/abort rule, not reported as a link fault. Actual socket/device read errors, TX submission errors, or failed/missing L_Data.confirm are reported to transport; the affected active transfer aborts with its approved transport result and no partial UDS payload is delivered. |
| IF-ROUTINE | C-UDS-COMMON sends complete RoutineControl payload plus accepted session/security context to C-ROUTINE; C-ROUTINE calls C-ROUTINE-RESULTS for one RID and returns complete service response/NRC. Handler owns per-RID validation and execution; store owns retained bytes/availability. | C-UDS-COMMON sends complete RoutineControl payload plus accepted session/security context to C-ROUTINE; C-ROUTINE calls C-ROUTINE-RESULTS for one RID and returns complete service response/NRC. Handler owns per-RID validation and execution; store owns retained bytes/availability. Proposed invalidation is RID-specific: extended-session exit/result-context reset clears RID 0201; session exit or synthetic model-context invalidation clears RID 0202. Neither routine operation invalidates the other slot. | Return approved NRC for malformed, unsupported, locked, invalid-option, sequence or unavailable-result cases; rejected calls leave both RID stores unchanged and never cause physical effects. |
| IF-ROUTINE-RESULTS | C-ROUTINE writes/reads the selected RID through C-ROUTINE-RESULTS; C-ROUTINE-RESULTS returns that RID availability and value to C-ROUTINE. | Store two independent slots: RID 0201 availability plus u32 BE sum; RID 0202 availability plus its six-byte synthetic status record. Commit RID 0201 only after valid sum start. Commit RID 0202 on accepted start and update its demand-zero record on accepted stop; keep it available for the required start→stop→results sequence. Results reads do not change execution. Clear RID 0201 only on its approved result-context invalidation; clear RID 0202 only on its synthetic model-context invalidation. One slot operation cannot alter the other slot. Proposed invalidation triggers: clear the RID 0201 sum on extended-session exit/result-context reset; clear the RID 0202 model record on session exit or invalidation of its synthetic model context. Each clear operation is RID-local. | Unavailable selected slot returns unavailable to C-ROUTINE, which emits the approved NRC 24; never return stale bytes. Failed commit/read leaves both slots unchanged. No physical state is inferred. |
| IF-SECURITY | C-UDS-COMMON supplies complete SecurityAccess subfunction/key bytes and current session to C-SECURITY; C-SECURITY returns seed/key result, lockout state and NRC/permission outcome. Security owns demonstration level-01 state and delay counter. | C-UDS-COMMON supplies complete SecurityAccess subfunction/key bytes and current session to C-SECURITY; C-SECURITY returns seed/key result, lockout state and NRC/permission outcome. Security owns demonstration level-01 state and delay counter. | Malformed or wrong keys follow the approved NRC/lockout transition; do not grant permission on error, reset, stale seed or other security level. |
| IF-SESSION | C-UDS-COMMON supplies complete DiagnosticSessionControl request and current session state to C-SESSION; C-SESSION returns target session, positive response parameters or NRC and any deferred post-response transition. Session owns S3 timer and session state. C-SESSION also notifies C-ROUTINE-RESULTS of accepted session exit. | C-UDS-COMMON supplies complete DiagnosticSessionControl request and current session state to C-SESSION; C-SESSION returns target session, positive response parameters or NRC and any deferred post-response transition. Session owns S3 timer and session state. On an accepted transition from extended to default or S3 expiry, C-SESSION sends RID-scoped invalidation events to C-ROUTINE-RESULTS: RID 0201 sum clears on extended-session exit; RID 0202 synthetic status clears on session exit. Store applies each slot rule independently; clearing one never mutates the other. | Reject unsupported/malformed/condition-failing requests with the approved NRC and preserve state; timeout returns to default and performs approved security relock/cleanup. |
| IF-SYNTHETIC-OBSERVATION | C-SYNTHETIC-SOURCE supplies to C-CLOCK consumer | Atomic in-process snapshot. read_synthetic_observation returns false for no sample. On true, present_mask bit0=demand, bit1=rpm, bit2=temperature, bit3=sequence, bit4=acquisition timestamp; mask must equal 0x1F with reserved bits zero for a complete sample. Any missing required bit or reserved bit set is present-invalid and the consumer discards every value. Consumer validates demand 0..100%, rpm 0..5000, temperature -400..1500 deci°C and retains sequence/timestamp. Timestamp is CLOCK_MONOTONIC only; no age/freshness or clock-health claim is made. | False means no sample and encodes the absent vector. True with mask other than 0x1F or any malformed/out-of-range field means present-invalid and encodes the invalid vector. Both outcomes force bit3=0, bit2=0, age=0xFFFF. |
| IF-TRANSPORT-FLOW | C-TRANSPORT-MESSAGE → C-TRANSPORT-FLOW for parsed events/state; C-TRANSPORT-FLOW → C-PLATFORM for FC TX requests and → C-TRANSPORT-MESSAGE for receive/send permissions and outcomes. | C-TRANSPORT-MESSAGE supplies parsed N_PCI, active N_AI, protocol state, declared length, sequence and timer outcomes. C-TRANSPORT-FLOW owns BS, WAIT count, STmin decoding and sender permission; it sends FC {FS,BS,STmin} requests to C-PLATFORM or grants CF pacing after valid CTS. Reserved STmin 0x80–0xF0 and 0xFA–0xFF decode to 127 ms for the remainder of the active transfer. | Reserved STmin uses 127 ms and does not abort. Invalid FS 3–15 aborts the active sender with N_INVALID_FS; peer FC.OVFLW aborts with N_BUFFER_OVFLW; WAIT exhaustion and timer expiry use their approved N_Result. Unexpected-PDU policy is state-specific: IDLE ignores CF/FC/unknown; RX processes valid expected CF, aborts old RX with N_UNEXP_PDU then processes a valid replacement SF/physical FF, and ignores unawaited CF/unknown/unexpected FC; TX processes valid FC and ignores unexpected SF/FF/CF, while malformed FC follows its specific error rule. Unrelated IDs are filtered by C-PLATFORM. |
| IF-TRANSPORT-MESSAGE | C-PLATFORM → C-TRANSPORT-MESSAGE for raw RX frames; C-TRANSPORT-MESSAGE → C-UDS-COMMON for one complete exact-length UDS PDU; reverse direction for complete response PDU and outbound frames via C-PLATFORM. | C-PLATFORM supplies configured-ID raw CAN {ID,DLC,data,timestamp}. C-TRANSPORT-MESSAGE owns PCI parsing, RX_DL, padding, sequence, reassembly buffers and complete-PDU delivery to C-UDS-COMMON. It sends parsed FC/FF/CF events and active state to C-TRANSPORT-FLOW, and segments complete response PDUs returned for TX. | Ignore reserved/unknown PCI types, invalid SF length/padding, and invalid FF length without UDS dispatch or FC. For a valid over-limit FF send FC.OVFLW and abort that receive. For an awaited CF with wrong SN abort with N_WRONG_SN, discard partial data and notify the transport result path; valid CFs update reassembly and only a complete exact-length payload reaches UDS. Unexpected/unawaited PDUs use the state-specific IF-TRANSPORT-FLOW rules. Timer or actual platform link failure aborts the affected active transfer and reports its approved transport outcome; never deliver partial UDS data. |
| IF-TRANSPORT-TIMERS | C-TRANSPORT-MESSAGE/FLOW arm, cancel and poll monotonic N_As/N_Ar/N_Bs/N_Cr deadlines; C-TRANSPORT-TIMERS returns due expiries and same-state pending candidates. Timer service owns monotonic deadlines, not capture-clock evidence. | C-TRANSPORT-MESSAGE/FLOW arm, cancel and poll monotonic N_As/N_Ar/N_Bs/N_Cr deadlines; C-TRANSPORT-TIMERS returns due expiries and same-state pending candidates. Timer service owns monotonic deadlines, not capture-clock evidence. | Expiry emits the corresponding N_TIMEOUT result to the active transport state; abort cancels related timers and partial payload is not delivered. |
| IF-UDS-COMMON | C-TRANSPORT-MESSAGE supplies one complete UDS PDU and length; C-UDS-COMMON parses SID/subfunction/service data, checks session/security and calls the selected handler. It accepts handler response payload/NRC, applies suppression/framing and returns one complete response PDU to transport. | C-TRANSPORT-MESSAGE supplies one complete UDS PDU and length; C-UDS-COMMON parses SID/subfunction/service data, checks session/security and calls the selected handler. It accepts handler response payload/NRC, applies suppression/framing and returns one complete response PDU to transport. | Reject malformed/unknown/unsupported/unauthorized requests with the approved exact NRC and order; never invoke a handler before common checks or dispatch partial data. |

## States

| Behavior | State | Meaning | Entry events and guards | Exit events and destinations |
|---|---|---|---|---|
| B-BOUNDARY | LABELED_OUTPUT | Active state in Boundary Policy And Synthetic-Only Safeguards scenario | synthetic diagnostic result produced if always marked as synthetic; never an achieved physical state | source/result invalidated or unavailable → UNAVAILABLE if do not retain an apparently current result |
| B-BOUNDARY | SYNTHETIC_ONLY | Initial state in Boundary Policy And Synthetic-Only Safeguards scenario | Initial entry | synthetic diagnostic result produced → LABELED_OUTPUT if always marked as synthetic; never an achieved physical state |
| B-BOUNDARY | UNAVAILABLE | Terminal state in Boundary Policy And Synthetic-Only Safeguards scenario | source/result invalidated or unavailable if do not retain an apparently current result | Terminal exit |
| B-CLIENT | Not stateful | This scenario is request scoped and has no additional persistent lifecycle beyond state explicitly owned by the linked session/security/routine component. | — | — |
| B-CLOCK | Not stateful | This scenario is request scoped and has no additional persistent lifecycle beyond state explicitly owned by the linked session/security/routine component. | — | — |
| B-DID | Not stateful | This scenario is request scoped and has no additional persistent lifecycle beyond state explicitly owned by the linked session/security/routine component. | — | — |
| B-PLATFORM | Not stateful | This scenario is request scoped and has no additional persistent lifecycle beyond state explicitly owned by the linked session/security/routine component. | — | — |
| B-ROUTINE | FAN_ACTIVE | Active state in Memory-Only Routine Service scenario | RID 0202 selected if Authorized, exact one-byte demand 0..100; update only synthetic fan execution and publish RID 0202 result.; RID 0202 results requested while active if Read retained RID 0202 status; do not mutate execution or RID 0201.; RID 0202 start rejected while active if Return NRC 24; preserve current execution and both RID result stores. | RID 0202 stop accepted → IDLE if No options; stop modeled fan and set demand zero; update and retain RID 0202 result.; RID 0202 results requested while active → FAN_ACTIVE if Read retained RID 0202 status; do not mutate execution or RID 0201.; RID 0202 start rejected while active → FAN_ACTIVE if Return NRC 24; preserve current execution and both RID result stores.; RID 0202 execution context invalidated → IDLE if Stop/invalidate only modeled RID 0202 execution; result invalidation is owned by the per-RID store.; session exit invalidates RID 0202 execution context → IDLE if Stop only modeled RID 0202 execution; each retained slot follows its own invalidation rule. |
| B-ROUTINE | IDLE | Initial state in Memory-Only Routine Service scenario | RID 0201 sum committed if Finish synchronous sum; return exact four-byte start response; retained sum is owned separately.; RID 0201 results requested if Read only RID 0201 store; return exact sum if available, otherwise NRC 24; execution unchanged.; RID 0202 stop accepted if No options; stop modeled fan and set demand zero; update and retain RID 0202 result.; RID operation rejected by sequence if Return NRC 24; do not alter execution or either retained result.; RID 0202 execution context invalidated if Stop/invalidate only modeled RID 0202 execution; result invalidation is owned by the per-RID store.; RID 0201 result unavailable if Store reports no sum; return NRC 24 without stale bytes or execution-state change.; RID 0202 stop rejected while inactive if Return NRC 24; leave execution and both result slots unchanged.; RID 0202 results requested after stop if Return retained demand-zero synthetic record; execution remains idle and RID 0201 is unchanged.; session exit invalidates RID 0202 execution context if Stop only modeled RID 0202 execution; each retained slot follows its own invalidation rule. | RID 0201 or RID 0202 start accepted after full request → START_ACCEPTED if Start state change occurs after full request reception and before/by the first start response completion; follow the selected RID-specific path.; RID 0201 results requested → IDLE if Read only RID 0201 store; return exact sum if available, otherwise NRC 24; execution unchanged.; RID operation rejected by sequence → IDLE if Return NRC 24; do not alter execution or either retained result.; RID 0201 result unavailable → IDLE if Store reports no sum; return NRC 24 without stale bytes or execution-state change.; RID 0202 stop rejected while inactive → IDLE if Return NRC 24; leave execution and both result slots unchanged.; RID 0202 results requested after stop → IDLE if Return retained demand-zero synthetic record; execution remains idle and RID 0201 is unchanged. |
| B-ROUTINE | START_ACCEPTED | Active state in Memory-Only Routine Service scenario | RID 0201 or RID 0202 start accepted after full request if Start state change occurs after full request reception and before/by the first start response completion; follow the selected RID-specific path. | RID 0201 selected → SUM_EXECUTING if Exact four operand bytes; compute u32 sum in memory and publish only RID 0201 result.; RID 0202 selected → FAN_ACTIVE if Authorized, exact one-byte demand 0..100; update only synthetic fan execution and publish RID 0202 result. |
| B-ROUTINE | SUM_EXECUTING | Active state in Memory-Only Routine Service scenario | RID 0201 selected if Exact four operand bytes; compute u32 sum in memory and publish only RID 0201 result. | RID 0201 sum committed → IDLE if Finish synchronous sum; return exact four-byte start response; retained sum is owned separately. |
| B-ROUTINE-RESULTS | BOTH_AVAILABLE | Active state in Independent Per-RID Result Retention scenario | RID 0202 start committed if Add only RID 0202 slot; preserve RID 0201 sum.; RID 0201 sum committed if Add only RID 0201 slot; preserve RID 0202 model result.; RID 0202 stop committed if Update only RID 0202 record to demand zero; preserve RID 0201 sum.; Either available RID results read if Return only selected RID; leave both slots unchanged. | RID 0202 stop committed → BOTH_AVAILABLE if Update only RID 0202 record to demand zero; preserve RID 0201 sum.; RID 0201 extended-session result context invalidated → RID0202_ONLY if Clear only RID 0201 sum; retain RID 0202 status.; RID 0202 session/model context invalidated → RID0201_ONLY if Clear only RID 0202 status; retain RID 0201 sum.; Either available RID results read → BOTH_AVAILABLE if Return only selected RID; leave both slots unchanged. |
| B-ROUTINE-RESULTS | NONE_AVAILABLE | Initial state in Independent Per-RID Result Retention scenario | RID 0201 extended-session result context invalidated if Clear only RID 0201 sum.; RID 0202 session/model context invalidated if Clear only RID 0202 status. | RID 0201 sum committed → RID0201_ONLY if Store only u32 BE sum; RID 0202 remains unavailable.; RID 0202 start committed → RID0202_ONLY if Store synthetic status; RID 0201 remains unavailable. |
| B-ROUTINE-RESULTS | RID0201_ONLY | Active state in Independent Per-RID Result Retention scenario | RID 0201 sum committed if Store only u32 BE sum; RID 0202 remains unavailable.; RID 0202 session/model context invalidated if Clear only RID 0202 status; retain RID 0201 sum.; RID 0201 results read if Return stored sum without changing availability. | RID 0202 start committed → BOTH_AVAILABLE if Add only RID 0202 slot; preserve RID 0201 sum.; RID 0201 extended-session result context invalidated → NONE_AVAILABLE if Clear only RID 0201 sum.; RID 0201 results read → RID0201_ONLY if Return stored sum without changing availability. |
| B-ROUTINE-RESULTS | RID0202_ONLY | Active state in Independent Per-RID Result Retention scenario | RID 0202 start committed if Store synthetic status; RID 0201 remains unavailable.; RID 0202 stop committed if Update its retained record to modeled demand zero; remain available.; RID 0201 extended-session result context invalidated if Clear only RID 0201 sum; retain RID 0202 status.; RID 0202 results read if Return stored synthetic status without changing availability. | RID 0201 sum committed → BOTH_AVAILABLE if Add only RID 0201 slot; preserve RID 0202 model result.; RID 0202 stop committed → RID0202_ONLY if Update its retained record to modeled demand zero; remain available.; RID 0202 session/model context invalidated → NONE_AVAILABLE if Clear only RID 0202 status.; RID 0202 results read → RID0202_ONLY if Return stored synthetic status without changing availability. |
| B-SECURITY | DELAY | Active state in Demonstration Security Manager scenario | third wrong key if threshold reached for active level; start 10000 ms delay; seed requested during delay if return NRC 37; no seed issued; secured DID/routine attempted during active lockout if return applicable security-denied NRC and remain locked | delay expires with trustworthy non-regressing elapsed time → SECURED if full 10000 ms elapsed; otherwise remain in DELAY; seed requested during delay → DELAY if return NRC 37; no seed issued; secured DID/routine attempted during active lockout → DELAY if return applicable security-denied NRC and remain locked |
| B-SECURITY | SECURED | Initial state in Demonstration Security Manager scenario | session exit or approved relock if clear unlocked and pending-seed state; delay expires with trustworthy non-regressing elapsed time if full 10000 ms elapsed; otherwise remain in DELAY; malformed or mismatched key path if apply only the approved state effect; never unlock | valid sendKey → UNLOCKED if matching unexpired seed and correct key for requested level; third wrong key → DELAY if threshold reached for active level; start 10000 ms delay; malformed or mismatched key path → SECURED if apply only the approved state effect; never unlock |
| B-SECURITY | UNLOCKED | Active state in Demonstration Security Manager scenario | valid sendKey if matching unexpired seed and correct key for requested level | session exit or approved relock → SECURED if clear unlocked and pending-seed state |
| B-SESSION | DEFAULT | Initial state in Session Manager scenario | positive session response transmitted if valid request for 0x01; perform defined session cleanup after response; notify C-ROUTINE-RESULTS to apply independent RID 0201/0202 session-exit invalidation.; S3 inactivity expires if 5000 ms since last complete physically addressed message; notify C-ROUTINE-RESULTS to apply independent RID 0201/0202 session-exit invalidation.; startup or default-session request if profile initialization or same-session request; routine permission checked in default session if DEFAULT; selected RID is unavailable; return NRC 31 and preserve all state | positive session response transmitted → EXTENDED if valid request for 0x03; activate new timing only after response transmission; startup or default-session request → DEFAULT if profile initialization or same-session request; routine permission checked in default session → DEFAULT if DEFAULT; selected RID is unavailable; return NRC 31 and preserve all state |
| B-SESSION | EXTENDED | Active state in Session Manager scenario | positive session response transmitted if valid request for 0x03; activate new timing only after response transmission; complete physical message received if restart S3 according to approved profile; session request rejected if retain current state and timer unless approved behavior says otherwise; positive same-session response transmitted if apply approved reinitialization and security relock after response; routine permission checked in extended session with demo level 01 unlocked if EXTENDED and C-SECURITY=UNLOCKED; permit routine-specific checks; routine permission checked in extended session with demo level 01 locked if EXTENDED and C-SECURITY=LOCKED; return NRC 33 without routine dispatch | positive session response transmitted → DEFAULT if valid request for 0x01; perform defined session cleanup after response; notify C-ROUTINE-RESULTS to apply independent RID 0201/0202 session-exit invalidation.; S3 inactivity expires → DEFAULT if 5000 ms since last complete physically addressed message; notify C-ROUTINE-RESULTS to apply independent RID 0201/0202 session-exit invalidation.; complete physical message received → EXTENDED if restart S3 according to approved profile; session request rejected → EXTENDED if retain current state and timer unless approved behavior says otherwise; positive same-session response transmitted → EXTENDED if apply approved reinitialization and security relock after response; routine permission checked in extended session with demo level 01 unlocked → EXTENDED if EXTENDED and C-SECURITY=UNLOCKED; permit routine-specific checks; routine permission checked in extended session with demo level 01 locked → EXTENDED if EXTENDED and C-SECURITY=LOCKED; return NRC 33 without routine dispatch |
| B-TRANSPORT-FLOW | IDLE | Initial state in Iso-Tp Flow-Control Engine scenario | complete CF or receive abort if complete dispatchable message or contracted error; no partial dispatch; OVFLW, invalid FS, timeout, or WAIT exhaustion if abort with exact N_Result; no continued CF; overflow or malformed receive event if abort; never dispatch partial request; oversized valid FF received if send only FC.OVFLW and abort without buffer allocation; WAIT limit exhausted if after three WAIT frames report N_WFT_OVRN; do not send fourth; peer N_Bs expires | valid FF received → RX_WAIT_CF if physical single path and declared length within receive bound; send CTS; segmented response starts → TX_WAIT_FC if send FF and await peer FC; oversized valid FF received → IDLE if send only FC.OVFLW and abort without buffer allocation |
| B-TRANSPORT-FLOW | RX_WAIT_CF | Active state in Iso-Tp Flow-Control Engine scenario | valid FF received if physical single path and declared length within receive bound; send CTS; block boundary reached if send next CTS with BS=8/STmin=5ms; valid replacement SF/FF received if abort old transfer with N_UNEXP_PDU, then process new request on same path | block boundary reached → RX_WAIT_CF if send next CTS with BS=8/STmin=5ms; complete CF or receive abort → IDLE if complete dispatchable message or contracted error; no partial dispatch; overflow or malformed receive event → IDLE if abort; never dispatch partial request; WAIT limit exhausted → IDLE if after three WAIT frames report N_WFT_OVRN; do not send fourth; peer N_Bs expires; valid replacement SF/FF received → RX_WAIT_CF if abort old transfer with N_UNEXP_PDU, then process new request on same path |
| B-TRANSPORT-FLOW | TX_SEND_CF | Active state in Iso-Tp Flow-Control Engine scenario | peer CTS received if obey BS=0 or current block size and decoded STmin | block exhausted → TX_WAIT_FC if wait for CTS when BS is nonzero |
| B-TRANSPORT-FLOW | TX_WAIT_FC | Active state in Iso-Tp Flow-Control Engine scenario | block exhausted if wait for CTS when BS is nonzero; segmented response starts if send FF and await peer FC | peer CTS received → TX_SEND_CF if obey BS=0 or current block size and decoded STmin; OVFLW, invalid FS, timeout, or WAIT exhaustion → IDLE if abort with exact N_Result; no continued CF |
| B-TRANSPORT-MESSAGE | COMPLETE | Terminal state in Iso-Tp Message Engine scenario | exact final CF accepted if SN, RX_DL, remaining length and padding valid | Terminal exit |
| B-TRANSPORT-MESSAGE | IDLE | Initial state in Iso-Tp Message Engine scenario | invalid CF, timeout, or abort if discard partial payload; no UDS dispatch; valid SF accepted if exact SF_DL; dispatch complete payload; invalid SF/FF ignored if no FC where invalid FF requires ignore; no upper-layer dispatch; over-limit valid FF if send FC.OVFLW and abort without allocation | valid FF accepted → RX_REASSEMBLY if parse FF length before buffer decision; within bound; valid SF accepted → IDLE if exact SF_DL; dispatch complete payload; invalid SF/FF ignored → IDLE if no FC where invalid FF requires ignore; no upper-layer dispatch; over-limit valid FF → IDLE if send FC.OVFLW and abort without allocation |
| B-TRANSPORT-MESSAGE | RX_REASSEMBLY | Active state in Iso-Tp Message Engine scenario | valid FF accepted if parse FF length before buffer decision; within bound | exact final CF accepted → COMPLETE if SN, RX_DL, remaining length and padding valid; invalid CF, timeout, or abort → IDLE if discard partial payload; no UDS dispatch |
| B-TRANSPORT-TIMERS | ABORT_A | Terminal state in Monotonic Timer Service scenario | N_As or N_Ar expires if 1000 ms nominal; expiry no later than 1500 ms; report N_TIMEOUT_A. | Terminal exit |
| B-TRANSPORT-TIMERS | ABORT_BS | Terminal state in Monotonic Timer Service scenario | N_Bs expires if 1000 ms nominal; expiry no later than 1500 ms; report N_TIMEOUT_Bs. | Terminal exit |
| B-TRANSPORT-TIMERS | ABORT_CR | Terminal state in Monotonic Timer Service scenario | N_Cr expires if 1000 ms nominal; expiry no later than 1500 ms; report N_TIMEOUT_Cr. | Terminal exit |
| B-TRANSPORT-TIMERS | IDLE | Initial state in Monotonic Timer Service scenario | matching L_Data.confirm if For an unsegmented/other confirmed N_PDU, cancel its N_As or N_Ar.; final CF L_Data.confirm if Cancel N_As; outbound transfer is complete.; final CF L_Data.indication if Cancel N_Cr and deliver only the complete exact-length payload.; receive abort or invalid CF if Cancel N_Cr, discard partial payload and do not dispatch to UDS. | L_Data.request → WAIT_CONFIRM if Arm N_As for sender or N_Ar for receiver at request time. |
| B-TRANSPORT-TIMERS | RX_WAIT_CF | Active state in Monotonic Timer Service scenario | receiver FC L_Data.confirm if Cancel N_Ar and start receiver N_Cr only after FC confirmation.; non-final CF L_Data.indication if Check SN/length and restart N_Cr from this CF indication. | non-final CF L_Data.indication → RX_WAIT_CF if Check SN/length and restart N_Cr from this CF indication.; final CF L_Data.indication → IDLE if Cancel N_Cr and deliver only the complete exact-length payload.; receive abort or invalid CF → IDLE if Cancel N_Cr, discard partial payload and do not dispatch to UDS.; N_Cr expires → ABORT_CR if 1000 ms nominal; expiry no later than 1500 ms; report N_TIMEOUT_Cr.; block-ending CF L_Data.indication → WAIT_CONFIRM if Stop N_Cr; start N_Br processing and queue the next receiver FC L_Data.request, where N_Ar begins. |
| B-TRANSPORT-TIMERS | TX_SEND_CF | Active state in Monotonic Timer Service scenario | peer CTS FC L_Data.indication if Cancel N_Bs and send CF under the received BS/STmin.; non-final CF L_Data.confirm if Cancel N_As; continue the current block when more CFs remain. | CF L_Data.request → WAIT_CONFIRM if Apply N_Cs scheduling, then arm N_As for this transmitted CF. |
| B-TRANSPORT-TIMERS | TX_WAIT_FC | Active state in Monotonic Timer Service scenario | FF or last block CF L_Data.confirm if Cancel N_As and start/restart sender N_Bs while more response data awaits peer FC.; peer WAIT FC L_Data.indication if Restart N_Bs; do not send CF while WAIT is active.; last block CF L_Data.confirm if Cancel N_As and start N_Bs when more response data awaits CTS. | peer WAIT FC L_Data.indication → TX_WAIT_FC if Restart N_Bs; do not send CF while WAIT is active.; peer CTS FC L_Data.indication → TX_SEND_CF if Cancel N_Bs and send CF under the received BS/STmin.; N_Bs expires → ABORT_BS if 1000 ms nominal; expiry no later than 1500 ms; report N_TIMEOUT_Bs. |
| B-TRANSPORT-TIMERS | WAIT_CONFIRM | Active state in Monotonic Timer Service scenario | L_Data.request if Arm N_As for sender or N_Ar for receiver at request time.; CF L_Data.request if Apply N_Cs scheduling, then arm N_As for this transmitted CF.; block-ending CF L_Data.indication if Stop N_Cr; start N_Br processing and queue the next receiver FC L_Data.request, where N_Ar begins. | matching L_Data.confirm → IDLE if For an unsegmented/other confirmed N_PDU, cancel its N_As or N_Ar.; FF or last block CF L_Data.confirm → TX_WAIT_FC if Cancel N_As and start/restart sender N_Bs while more response data awaits peer FC.; non-final CF L_Data.confirm → TX_SEND_CF if Cancel N_As; continue the current block when more CFs remain.; last block CF L_Data.confirm → TX_WAIT_FC if Cancel N_As and start N_Bs when more response data awaits CTS.; final CF L_Data.confirm → IDLE if Cancel N_As; outbound transfer is complete.; receiver FC L_Data.confirm → RX_WAIT_CF if Cancel N_Ar and start receiver N_Cr only after FC confirmation.; N_As or N_Ar expires → ABORT_A if 1000 ms nominal; expiry no later than 1500 ms; report N_TIMEOUT_A. |
| B-UDS-COMMON | Not stateful | This scenario is request scoped and has no additional persistent lifecycle beyond state explicitly owned by the linked session/security/routine component. | — | — |

## Transitions

| Behavior | # | From | Event | Guard | To |
|---|---|---|---|---|---|
| B-BOUNDARY | 1 | SYNTHETIC_ONLY | synthetic diagnostic result produced | always marked as synthetic; never an achieved physical state | LABELED_OUTPUT |
| B-BOUNDARY | 2 | LABELED_OUTPUT | source/result invalidated or unavailable | do not retain an apparently current result | UNAVAILABLE |
| B-ROUTINE | 1 | IDLE | RID 0201 or RID 0202 start accepted after full request | Start state change occurs after full request reception and before/by the first start response completion; follow the selected RID-specific path. | START_ACCEPTED |
| B-ROUTINE | 2 | START_ACCEPTED | RID 0201 selected | Exact four operand bytes; compute u32 sum in memory and publish only RID 0201 result. | SUM_EXECUTING |
| B-ROUTINE | 3 | SUM_EXECUTING | RID 0201 sum committed | Finish synchronous sum; return exact four-byte start response; retained sum is owned separately. | IDLE |
| B-ROUTINE | 4 | IDLE | RID 0201 results requested | Read only RID 0201 store; return exact sum if available, otherwise NRC 24; execution unchanged. | IDLE |
| B-ROUTINE | 5 | START_ACCEPTED | RID 0202 selected | Authorized, exact one-byte demand 0..100; update only synthetic fan execution and publish RID 0202 result. | FAN_ACTIVE |
| B-ROUTINE | 6 | FAN_ACTIVE | RID 0202 stop accepted | No options; stop modeled fan and set demand zero; update and retain RID 0202 result. | IDLE |
| B-ROUTINE | 7 | FAN_ACTIVE | RID 0202 results requested while active | Read retained RID 0202 status; do not mutate execution or RID 0201. | FAN_ACTIVE |
| B-ROUTINE | 8 | FAN_ACTIVE | RID 0202 start rejected while active | Return NRC 24; preserve current execution and both RID result stores. | FAN_ACTIVE |
| B-ROUTINE | 9 | IDLE | RID operation rejected by sequence | Return NRC 24; do not alter execution or either retained result. | IDLE |
| B-ROUTINE | 10 | FAN_ACTIVE | RID 0202 execution context invalidated | Stop/invalidate only modeled RID 0202 execution; result invalidation is owned by the per-RID store. | IDLE |
| B-ROUTINE | 11 | IDLE | RID 0201 result unavailable | Store reports no sum; return NRC 24 without stale bytes or execution-state change. | IDLE |
| B-ROUTINE | 12 | IDLE | RID 0202 stop rejected while inactive | Return NRC 24; leave execution and both result slots unchanged. | IDLE |
| B-ROUTINE | 13 | IDLE | RID 0202 results requested after stop | Return retained demand-zero synthetic record; execution remains idle and RID 0201 is unchanged. | IDLE |
| B-ROUTINE | 14 | FAN_ACTIVE | session exit invalidates RID 0202 execution context | Stop only modeled RID 0202 execution; each retained slot follows its own invalidation rule. | IDLE |
| B-ROUTINE-RESULTS | 1 | NONE_AVAILABLE | RID 0201 sum committed | Store only u32 BE sum; RID 0202 remains unavailable. | RID0201_ONLY |
| B-ROUTINE-RESULTS | 2 | NONE_AVAILABLE | RID 0202 start committed | Store synthetic status; RID 0201 remains unavailable. | RID0202_ONLY |
| B-ROUTINE-RESULTS | 3 | RID0201_ONLY | RID 0202 start committed | Add only RID 0202 slot; preserve RID 0201 sum. | BOTH_AVAILABLE |
| B-ROUTINE-RESULTS | 4 | RID0202_ONLY | RID 0201 sum committed | Add only RID 0201 slot; preserve RID 0202 model result. | BOTH_AVAILABLE |
| B-ROUTINE-RESULTS | 5 | RID0202_ONLY | RID 0202 stop committed | Update its retained record to modeled demand zero; remain available. | RID0202_ONLY |
| B-ROUTINE-RESULTS | 6 | BOTH_AVAILABLE | RID 0202 stop committed | Update only RID 0202 record to demand zero; preserve RID 0201 sum. | BOTH_AVAILABLE |
| B-ROUTINE-RESULTS | 7 | RID0201_ONLY | RID 0201 extended-session result context invalidated | Clear only RID 0201 sum. | NONE_AVAILABLE |
| B-ROUTINE-RESULTS | 8 | BOTH_AVAILABLE | RID 0201 extended-session result context invalidated | Clear only RID 0201 sum; retain RID 0202 status. | RID0202_ONLY |
| B-ROUTINE-RESULTS | 9 | RID0202_ONLY | RID 0202 session/model context invalidated | Clear only RID 0202 status. | NONE_AVAILABLE |
| B-ROUTINE-RESULTS | 10 | BOTH_AVAILABLE | RID 0202 session/model context invalidated | Clear only RID 0202 status; retain RID 0201 sum. | RID0201_ONLY |
| B-ROUTINE-RESULTS | 11 | RID0201_ONLY | RID 0201 results read | Return stored sum without changing availability. | RID0201_ONLY |
| B-ROUTINE-RESULTS | 12 | RID0202_ONLY | RID 0202 results read | Return stored synthetic status without changing availability. | RID0202_ONLY |
| B-ROUTINE-RESULTS | 13 | BOTH_AVAILABLE | Either available RID results read | Return only selected RID; leave both slots unchanged. | BOTH_AVAILABLE |
| B-SECURITY | 1 | SECURED | valid sendKey | matching unexpired seed and correct key for requested level | UNLOCKED |
| B-SECURITY | 2 | UNLOCKED | session exit or approved relock | clear unlocked and pending-seed state | SECURED |
| B-SECURITY | 3 | SECURED | third wrong key | threshold reached for active level; start 10000 ms delay | DELAY |
| B-SECURITY | 4 | DELAY | delay expires with trustworthy non-regressing elapsed time | full 10000 ms elapsed; otherwise remain in DELAY | SECURED |
| B-SECURITY | 5 | DELAY | seed requested during delay | return NRC 37; no seed issued | DELAY |
| B-SECURITY | 6 | SECURED | malformed or mismatched key path | apply only the approved state effect; never unlock | SECURED |
| B-SECURITY | 7 | DELAY | secured DID/routine attempted during active lockout | return applicable security-denied NRC and remain locked | DELAY |
| B-SESSION | 1 | DEFAULT | positive session response transmitted | valid request for 0x03; activate new timing only after response transmission | EXTENDED |
| B-SESSION | 2 | EXTENDED | positive session response transmitted | valid request for 0x01; perform defined session cleanup after response; notify C-ROUTINE-RESULTS to apply independent RID 0201/0202 session-exit invalidation. | DEFAULT |
| B-SESSION | 3 | EXTENDED | S3 inactivity expires | 5000 ms since last complete physically addressed message; notify C-ROUTINE-RESULTS to apply independent RID 0201/0202 session-exit invalidation. | DEFAULT |
| B-SESSION | 4 | DEFAULT | startup or default-session request | profile initialization or same-session request | DEFAULT |
| B-SESSION | 5 | EXTENDED | complete physical message received | restart S3 according to approved profile | EXTENDED |
| B-SESSION | 6 | EXTENDED | session request rejected | retain current state and timer unless approved behavior says otherwise | EXTENDED |
| B-SESSION | 7 | EXTENDED | positive same-session response transmitted | apply approved reinitialization and security relock after response | EXTENDED |
| B-SESSION | 8 | DEFAULT | routine permission checked in default session | DEFAULT; selected RID is unavailable; return NRC 31 and preserve all state | DEFAULT |
| B-SESSION | 9 | EXTENDED | routine permission checked in extended session with demo level 01 unlocked | EXTENDED and C-SECURITY=UNLOCKED; permit routine-specific checks | EXTENDED |
| B-SESSION | 10 | EXTENDED | routine permission checked in extended session with demo level 01 locked | EXTENDED and C-SECURITY=LOCKED; return NRC 33 without routine dispatch | EXTENDED |
| B-TRANSPORT-FLOW | 1 | IDLE | valid FF received | physical single path and declared length within receive bound; send CTS | RX_WAIT_CF |
| B-TRANSPORT-FLOW | 2 | RX_WAIT_CF | block boundary reached | send next CTS with BS=8/STmin=5ms | RX_WAIT_CF |
| B-TRANSPORT-FLOW | 3 | RX_WAIT_CF | complete CF or receive abort | complete dispatchable message or contracted error; no partial dispatch | IDLE |
| B-TRANSPORT-FLOW | 4 | TX_WAIT_FC | peer CTS received | obey BS=0 or current block size and decoded STmin | TX_SEND_CF |
| B-TRANSPORT-FLOW | 5 | TX_SEND_CF | block exhausted | wait for CTS when BS is nonzero | TX_WAIT_FC |
| B-TRANSPORT-FLOW | 6 | TX_WAIT_FC | OVFLW, invalid FS, timeout, or WAIT exhaustion | abort with exact N_Result; no continued CF | IDLE |
| B-TRANSPORT-FLOW | 7 | IDLE | segmented response starts | send FF and await peer FC | TX_WAIT_FC |
| B-TRANSPORT-FLOW | 8 | RX_WAIT_CF | overflow or malformed receive event | abort; never dispatch partial request | IDLE |
| B-TRANSPORT-FLOW | 9 | IDLE | oversized valid FF received | send only FC.OVFLW and abort without buffer allocation | IDLE |
| B-TRANSPORT-FLOW | 10 | RX_WAIT_CF | WAIT limit exhausted | after three WAIT frames report N_WFT_OVRN; do not send fourth; peer N_Bs expires | IDLE |
| B-TRANSPORT-FLOW | 11 | RX_WAIT_CF | valid replacement SF/FF received | abort old transfer with N_UNEXP_PDU, then process new request on same path | RX_WAIT_CF |
| B-TRANSPORT-MESSAGE | 1 | IDLE | valid FF accepted | parse FF length before buffer decision; within bound | RX_REASSEMBLY |
| B-TRANSPORT-MESSAGE | 2 | RX_REASSEMBLY | exact final CF accepted | SN, RX_DL, remaining length and padding valid | COMPLETE |
| B-TRANSPORT-MESSAGE | 3 | RX_REASSEMBLY | invalid CF, timeout, or abort | discard partial payload; no UDS dispatch | IDLE |
| B-TRANSPORT-MESSAGE | 4 | IDLE | valid SF accepted | exact SF_DL; dispatch complete payload | IDLE |
| B-TRANSPORT-MESSAGE | 5 | IDLE | invalid SF/FF ignored | no FC where invalid FF requires ignore; no upper-layer dispatch | IDLE |
| B-TRANSPORT-MESSAGE | 6 | IDLE | over-limit valid FF | send FC.OVFLW and abort without allocation | IDLE |
| B-TRANSPORT-TIMERS | 1 | IDLE | L_Data.request | Arm N_As for sender or N_Ar for receiver at request time. | WAIT_CONFIRM |
| B-TRANSPORT-TIMERS | 2 | WAIT_CONFIRM | matching L_Data.confirm | For an unsegmented/other confirmed N_PDU, cancel its N_As or N_Ar. | IDLE |
| B-TRANSPORT-TIMERS | 3 | WAIT_CONFIRM | FF or last block CF L_Data.confirm | Cancel N_As and start/restart sender N_Bs while more response data awaits peer FC. | TX_WAIT_FC |
| B-TRANSPORT-TIMERS | 4 | TX_WAIT_FC | peer WAIT FC L_Data.indication | Restart N_Bs; do not send CF while WAIT is active. | TX_WAIT_FC |
| B-TRANSPORT-TIMERS | 5 | TX_WAIT_FC | peer CTS FC L_Data.indication | Cancel N_Bs and send CF under the received BS/STmin. | TX_SEND_CF |
| B-TRANSPORT-TIMERS | 6 | TX_SEND_CF | CF L_Data.request | Apply N_Cs scheduling, then arm N_As for this transmitted CF. | WAIT_CONFIRM |
| B-TRANSPORT-TIMERS | 7 | WAIT_CONFIRM | non-final CF L_Data.confirm | Cancel N_As; continue the current block when more CFs remain. | TX_SEND_CF |
| B-TRANSPORT-TIMERS | 8 | WAIT_CONFIRM | last block CF L_Data.confirm | Cancel N_As and start N_Bs when more response data awaits CTS. | TX_WAIT_FC |
| B-TRANSPORT-TIMERS | 9 | WAIT_CONFIRM | final CF L_Data.confirm | Cancel N_As; outbound transfer is complete. | IDLE |
| B-TRANSPORT-TIMERS | 10 | WAIT_CONFIRM | receiver FC L_Data.confirm | Cancel N_Ar and start receiver N_Cr only after FC confirmation. | RX_WAIT_CF |
| B-TRANSPORT-TIMERS | 11 | RX_WAIT_CF | non-final CF L_Data.indication | Check SN/length and restart N_Cr from this CF indication. | RX_WAIT_CF |
| B-TRANSPORT-TIMERS | 12 | RX_WAIT_CF | final CF L_Data.indication | Cancel N_Cr and deliver only the complete exact-length payload. | IDLE |
| B-TRANSPORT-TIMERS | 13 | RX_WAIT_CF | receive abort or invalid CF | Cancel N_Cr, discard partial payload and do not dispatch to UDS. | IDLE |
| B-TRANSPORT-TIMERS | 14 | WAIT_CONFIRM | N_As or N_Ar expires | 1000 ms nominal; expiry no later than 1500 ms; report N_TIMEOUT_A. | ABORT_A |
| B-TRANSPORT-TIMERS | 15 | TX_WAIT_FC | N_Bs expires | 1000 ms nominal; expiry no later than 1500 ms; report N_TIMEOUT_Bs. | ABORT_BS |
| B-TRANSPORT-TIMERS | 16 | RX_WAIT_CF | N_Cr expires | 1000 ms nominal; expiry no later than 1500 ms; report N_TIMEOUT_Cr. | ABORT_CR |
| B-TRANSPORT-TIMERS | 17 | RX_WAIT_CF | block-ending CF L_Data.indication | Stop N_Cr; start N_Br processing and queue the next receiver FC L_Data.request, where N_Ar begins. | WAIT_CONFIRM |

## Interactions

| Behavior | Path | Sender | Message / outcome | Receiver |
|---|---|---|---|---|
| B-BOUNDARY | step 1 | C-UDS-COMMON | Dispatch complete validated request to this requirement service. | C-BOUNDARY |
| B-BOUNDARY | step 2 | C-BOUNDARY | Return only the approved response/outcome or explicit failure result. | C-UDS-COMMON |
| B-BOUNDARY | branch 1: Inspect all proposed records/outputs and their evidence labels. | C-BOUNDARY | Check SR-BOUNDARY-CHK-SYS-PROJECT-EXERCISE-BASIS: RH-01 is identified as hypothetical AB-01; exercise safety chain remains unrated/null/no ASIL-QM; no real evidence, HARA, rating or certification claim is made. | C-BOUNDARY |
| B-BOUNDARY | branch 2: Review release/evidence ledger with acceptance and safety result statuses. | C-BOUNDARY | Check SR-BOUNDARY-CHK-SYS-PROJECT-EVIDENCE: Acceptance stays pending until engineer supplies candidate-bound evidence; actual context/qualification/source/physical/target holds remain explicit. | C-BOUNDARY |
| B-BOUNDARY | branch 3: Review exact service/DID/routine/session/security/timer profile against references. | C-BOUNDARY | Check SR-BOUNDARY-CHK-SYS-PROJECT-PROFILE-REVIEW: Only this proposal is submitted for human review; no design or implementation begins until approved; historical profile proposals do not override normative behavior. | C-BOUNDARY |
| B-BOUNDARY | branch 4: Exercise configured services and transport entry. | C-BOUNDARY | Check SR-BOUNDARY-CHK-SYS-PROJECT-SERVICES: Only selected services 0x10/27/22/31 are dispatched after complete C11 ISO-TP payload; no extra services are implied. | C-BOUNDARY |
| B-BOUNDARY | branch 5: Inspect all operations and side effects including malformed, error, and demo-unlocked paths. | C-BOUNDARY | Check SR-BOUNDARY-CHK-ALLOC-MODEL-REAL-CONFUSION: No control/flash/reset/hardware effect is reachable; any unverified physical isolation stays external/preflight. | C-BOUNDARY |
| B-BOUNDARY | branch 6: Inspect valid/missing/stale/source-quality status report and its user-facing labels. | C-BOUNDARY | Check SR-BOUNDARY-CHK-ALLOC-FALSE-COOLING-EVIDENCE: Synthetic values are distinguishable; unavailable/untrusted input cannot yield a confirmed-normal status. | C-BOUNDARY |
| B-BOUNDARY | branch 7: Inspect routine/status wording and retained-result lifecycle. | C-BOUNDARY | Check SR-BOUNDARY-CHK-ALLOC-FALSE-ACCESS-EVIDENCE: No physical service access or safe-state conclusion is encoded; stale/invalid context cannot leave an apparently current result. | C-BOUNDARY |
| B-BOUNDARY | branch 8: Review normal/error protocol flows after demonstration security succeeds. | C-BOUNDARY | Check SR-BOUNDARY-CHK-FSR-MODEL-REAL-CONFUSION: Exercise data/effects remain modeled and never claim actual actuator control or qualified evidence. | C-BOUNDARY |
| B-BOUNDARY | branch 9: Review F1A0 status under invalid/unavailable-clock outcomes. | C-BOUNDARY | Check SR-BOUNDARY-CHK-FSR-FALSE-COOLING-EVIDENCE: No confirmed-normal synthetic status is possible for absent/invalid/out-of-range/future/stale/clock-health-unavailable observations. | C-BOUNDARY |
| B-BOUNDARY | branch 10: Review status and routine result for external achieved-state meaning. | C-BOUNDARY | Check SR-BOUNDARY-CHK-FSR-FALSE-ACCESS-EVIDENCE: Synthetic state is not an access permit or actual thermal/isolation confirmation; old result is invalidated when relevant context changes. | C-BOUNDARY |
| B-CLIENT | step 1 | C-CLIENT | Initiate approved request and bind it to candidate, executable, configuration, fixture and case identities. | IF-TEST-PEER |
| B-CLIENT | step 2 | IF-TEST-PEER | Deliver raw request frames to the configured product CAN adapter. | C-PLATFORM |
| B-CLIENT | step 3 | C-PLATFORM | Capture returned raw frames and observed times; compare response and report uncertainty for engineer review. | C-CLIENT |
| B-CLIENT | branch 1: Run the approved separate Python peer after review/bench setup against frozen candidate and fixtures. | C-CLIENT | Check SR-CLIENT-CHK-SYS-PROJECT-CLIENT: All ten ACC cases compare exact reviewed raw-byte/state/timing expectations; report candidate/test identities and uncertainty. No result is PASS until actual engineer-supplied evidence is reviewed. | C-CLIENT |
| B-CLIENT | branch 2: Build/link the frozen C11 candidate and inspect declared source/link inputs plus the C-side external-peer declaration. | C-CLIENT | Check SR-CLIENT-CHK-SYS-PROJECT-C-BOUNDARY: C build contains the C declaration boundary and no Python peer implementation in compile/link inputs; this does not execute or pass any ACC case. | C-CLIENT |
| B-CLOCK | step 1 | C-UDS-COMMON | Dispatch complete validated request to this requirement service. | C-CLOCK |
| B-CLOCK | step 2 | C-CLOCK | Return only the approved response/outcome or explicit failure result. | C-UDS-COMMON |
| B-CLOCK | branch 1: Exercise age=0, 200, 201 ms, negative/future time, missing/invalid/out-of-range observations, and unavailable health. | C-CLOCK | Check SR-CLOCK-CHK-ALLOC-FALSE-COOLING-EVIDENCE: At 0/200 ms only a later approved health contract could set freshness confirmed; with current missing health bit3=0, bit2=0, age=0xFFFF and not-confirmed result. At >200, negative, future, missing | C-CLOCK |
| B-CLOCK | branch 2: Request synthetic status when sensor fields appear plausible but clock health is absent or untrusted. | C-CLOCK | Check SR-CLOCK-CHK-FSR-FALSE-COOLING-EVIDENCE: No synthetic observation is declared fresh/confirmed-normal; no same-clock agreement or transport event upgrades its validity. | C-CLOCK |
| B-DID | step 1 | C-UDS-COMMON | Dispatch complete validated request to this requirement service. | C-DID |
| B-DID | step 2 | C-DID | Return only the approved response/outcome or explicit failure result. | C-UDS-COMMON |
| B-DID | branch 1: Request supported secured F1A0 in extended session while level 01 is locked. | C-DID | Check SR-DID-CHK-RDBI-LOCKED: Return NRC 33; do not return F1A0 record bytes. | C-DID |
| B-DID | branch 2: Request F190 216 times in one valid request; each encoded record is 2-byte DID plus 17 data bytes. | C-DID | Check SR-DID-CHK-RDBI-OVERSIZE: Return NRC 14 because response length 1 + 216×19 = 4105 exceeds the 4095-byte application message limit; do not send a truncated positive response. | C-DID |
| B-DID | branch 3: Request supported F190 plus one unsupported DID. | C-DID | Check SR-DID-CHK-RDBI-MIXED-SUPPORTED: Return readable supported records in request order and skip only unsupported DIDs unless an applicable access/error condition blocks reading. | C-DID |
| B-DID | branch 4: Request only DIDs unavailable in the active session. | C-DID | Check SR-DID-CHK-RDBI-NONE-SUPPORTED: Return NRC 31; do not send a positive response containing no supported record. | C-DID |
| B-DID | branch 5: Request F190 twice in one request. | C-DID | Check SR-DID-CHK-SYS-RDBI-REPEATED: Response contains two F190 records in request order; no deduplication. | C-DID |
| B-DID | branch 6: Send SID 22 with no DID and with an odd DID-byte count. | C-DID | Check SR-DID-CHK-RDBI-GRAMMAR: Return NRC 13 for either malformed request; require at least one complete two-byte DID after SID and do not interpret a subfunction byte. | C-DID |
| B-DID | branch 7: Send 256 DIDs then 257 DIDs. | C-DID | Check SR-DID-CHK-RDBI-COUNT: Accept count up to 256 subject to complete request; return NRC 13 for count above 256. | C-DID |
| B-DID | branch 8: Read each supported DID and inspect raw response. | C-DID | Check SR-DID-CHK-SYS-RDBI-RESPONSE: Response begins 0x62 and repeats DID echo plus exact record bytes/length; no generic length byte is added. | C-DID |
| B-DID | branch 9: Read synthetic state around routine acceptance/completion and result invalidation. | C-DID | Check SR-DID-CHK-ALLOC-FALSE-ACCESS-EVIDENCE: Record never asserts physical stop/access/thermal safety; no retained record survives invalidated context as current evidence. | C-DID |
| B-DID | branch 10: Read F1A0 when no sample is supplied. | C-DID | Check SR-DID-CHK-F1A0-NO-SAMPLE: Return exactly 14 UDS response bytes '62 F1 A0 01 80 00 00 00 00 00 00 00 FF FF' (11-byte F1A0 record): SID 62, DID F1 A0, version 01, flags 80, zero demand/RPM/temperature/sequence, age FFFF. | C-DID |
| B-DID | branch 11: Read F1A0 with complete valid sample demand=50, rpm=500, temperature=−100 deci°C, sequence=42. | C-DID | Check SR-DID-CHK-F1A0-VALID-SAMPLE: Return exactly 14 UDS response bytes '62 F1 A0 01 83 32 01 F4 FF 9C 00 2A FF FF' (11-byte F1A0 record); bits2–3 remain zero and age FFFF because clock health is unavailable. | C-DID |
| B-DID | branch 12: Read F1A0 with a present sample missing any required field or malformed field structure. | C-DID | Check SR-DID-CHK-F1A0-INVALID-INCOMPLETE: Discard the whole present sample and return exactly 14 UDS response bytes '62 F1 A0 01 81 00 00 00 00 00 00 00 FF FF' (11-byte record): sample-present=1, source-valid=0, demand/RPM/temperature/sequence=0 | C-DID |
| B-DID | branch 13: Read F1A0 with any present sample value outside demand 0–100%, rpm 0–5000, or temperature −400..1500 deci°C. | C-DID | Check SR-DID-CHK-F1A0-INVALID-RANGE: Discard the whole present sample and return exactly 14 UDS response bytes '62 F1 A0 01 81 00 00 00 00 00 00 00 FF FF' (11-byte record): sample-present=1, source-valid=0, demand/RPM/temperature/sequence=0, age | C-DID |
| B-DID | branch 14: Send valid one-DID and multi-DID ReadDataByIdentifier requests. | C-DID | Check SR-DID-CHK-RDBI-VALID-REQUEST: Decode one or more big-endian two-byte DIDs after SID 22 in request order; do not interpret a subfunction byte. | C-DID |
| B-PLATFORM | step 1 | C-UDS-COMMON | Dispatch complete validated request to this requirement service. | C-PLATFORM |
| B-PLATFORM | step 2 | C-PLATFORM | Return only the approved response/outcome or explicit failure result. | C-UDS-COMMON |
| B-PLATFORM | branch 1: Compile the server/transport as C11 with /usr/bin/gcc and confirm no kernel ISO-TP socket or service performs segmentation/reassembly. | C-PLATFORM | Check SR-PLATFORM-CHK-SYS-PROJECT-C11: No source/build path uses kernel ISO-TP; build is C11 and owned by the C implementation. | C-PLATFORM |
| B-PLATFORM | branch 2: Observe configured RX/TX IDs while an unrelated CAN ID arrives during an active transfer. | C-PLATFORM | Check SR-PLATFORM-CHK-SYS-PROJECT-CAN: Use RX 0x7E0/TX 0x7E8 on the configured vcan0 physical path; filter unrelated IDs without changing or aborting active-path state. | C-PLATFORM |
| B-PLATFORM | branch 3: Exchange a request and response on the configured normal-addressed path. | C-PLATFORM | Check SR-PLATFORM-CHK-SYS-TP-NORMAL-MAPPING: Each PDU maps the configured N_AI to 0x7E0/0x7E8 and begins data with N_PCI; no address prefix is added. | C-PLATFORM |
| B-PLATFORM | branch 4: Transfer each supported message across all constituent frames. | C-PLATFORM | Check SR-PLATFORM-CHK-SYS-TP-PATH-IDENTITY: Retain configured N_AI per PDU; unconfigured CAN IDs are filtered and cannot change payload, state, or timers. | C-PLATFORM |
| B-PLATFORM | branch 5: Transmit SF, FC and final CF with unused bytes. | C-PLATFORM | Check SR-PLATFORM-CHK-PADDING-TX: Use DLC=8 and 0x00 for every unused TX byte. | C-PLATFORM |
| B-PLATFORM | branch 6: Receive padded frames with correct DLC/pad and with short DLC or nonzero pad. | C-PLATFORM | Check SR-PLATFORM-CHK-PADDING-RX: Accept only configured DLC=8 frames with 0x00 unused bytes under this proposed profile; reject invalid pad before UDS dispatch. | C-PLATFORM |
| B-ROUTINE | step 1 | C-UDS-COMMON | Invoke with complete SID 31/control/RID/options plus authorized session/security context; routine owns sequence validation and modeled execution. | C-ROUTINE |
| B-ROUTINE | step 2 | C-ROUTINE | Commit or read only the selected RID result; include exact typed record and availability, without touching another RID. | C-ROUTINE-RESULTS |
| B-ROUTINE | step 3 | C-ROUTINE-RESULTS | Return that RID value or unavailable; owner retains per-RID data and reports no cross-RID invalidation. | C-ROUTINE |
| B-ROUTINE | step 4 | C-ROUTINE | Return complete positive response bytes or exact NRC; no hardware effect and no partial service response. | C-UDS-COMMON |
| B-ROUTINE | branch 1: Send RoutineControl with fewer than SID, control type and two-byte RID. | C-ROUTINE | Check SR-ROUTINE-CHK-RC-MINIMUM: Return NRC 13 after common checks. | C-ROUTINE |
| B-ROUTINE | branch 2: Send unsupported RID 0xFFFF. | C-ROUTINE | Check SR-ROUTINE-CHK-RC-UNSUPPORTED-RID: Return NRC 31 at the RID/session-support step. | C-ROUTINE |
| B-ROUTINE | branch 3: Request a supported secured RID in extended session while level 01 is locked. | C-ROUTINE | Check SR-ROUTINE-CHK-RC-LOCKED: Return NRC 33 before control-type validation. | C-ROUTINE |
| B-ROUTINE | branch 4: Request unsupported control type for supported unlocked RID. | C-ROUTINE | Check SR-ROUTINE-CHK-RC-UNSUPPORTED-CONTROL: Return NRC 12 after RID security check. | C-ROUTINE |
| B-ROUTINE | branch 5: Send supported start control with wrong option-record length. | C-ROUTINE | Check SR-ROUTINE-CHK-RC-OPTION-LENGTH: Return NRC 13. | C-ROUTINE |
| B-ROUTINE | branch 6: Send RID 0202 start with demand value 101. | C-ROUTINE | Check SR-ROUTINE-CHK-RC-OPTION-RANGE: Return NRC 31 for invalid profile option value. | C-ROUTINE |
| B-ROUTINE | branch 7: No operating-condition input is configured for selected routines. | C-ROUTINE | Check SR-ROUTINE-CHK-RC-CONDITION: Do not invent an NRC 22 condition; if a condition is later approved, check it after option validation. | C-ROUTINE |
| B-ROUTINE | branch 8: Exercise a start/stop/results operation that violates its current routine sequence. | C-ROUTINE | Check SR-ROUTINE-CHK-RC-SEQUENCE: Return NRC 24 and do not change modeled routine state. | C-ROUTINE |
| B-ROUTINE | branch 9: Exercise each supported RID/control with missing, exact, and extra option bytes; include control suppression bit. | C-ROUTINE | Check SR-ROUTINE-CHK-SYS-RC-REQUEST: Decode SID/control/RID order; preserve suppression bit; accept only exact selected per-RID option grammar and reject reserved/unsupported controls. | C-ROUTINE |
| B-ROUTINE | branch 10: Start 0202 with demand 50 and no valid model observation, then stop and request results. | C-ROUTINE | Check SR-ROUTINE-CHK-RC-FAN-RESPONSE: Start 71 01 02 02 32 00 00 00 00 80; stop 71 02 02 02 00 00 00 00 00 80; results 71 03 02 02 00 00 00 00 00 80. No physical effect. | C-ROUTINE |
| B-ROUTINE | branch 11: Stop RID 0202 before it has been started. | C-ROUTINE | Check SR-ROUTINE-CHK-RC-STOP-INACTIVE: Return NRC 24. | C-ROUTINE |
| B-ROUTINE | branch 12: Request results for RID 0201 before any sum has been generated. | C-ROUTINE | Check SR-ROUTINE-CHK-RC-RESULT-UNAVAILABLE: Return NRC 24 and no stale result record. | C-ROUTINE |
| B-ROUTINE | branch 13: Start RID 0202 while its model execution is already active. | C-ROUTINE | Check SR-ROUTINE-CHK-RC-RESTART-ACTIVE: Return NRC 24 under the proposed no-restart-while-active policy. | C-ROUTINE |
| B-ROUTINE | branch 14: Start RID 0201/0202 and observe request reception completion and first response. | C-ROUTINE | Check SR-ROUTINE-CHK-RC-START-WINDOW: Start modeled routine after full request reception and by completion of first response indicating started/in-progress; no numeric deadline is claimed. | C-ROUTINE |
| B-ROUTINE | branch 15: Stop active RID 0202 and observe request reception completion and first response. | C-ROUTINE | Check SR-ROUTINE-CHK-RC-STOP-WINDOW: Stop modeled routine after full request reception and by completion of first response indicating stopped/in-progress. | C-ROUTINE |
| B-ROUTINE | branch 16: Exercise start accepted/pending, result availability, stop and invalidation paths; try to infer safe access. | C-ROUTINE | Check SR-ROUTINE-CHK-ALLOC-FALSE-ACCESS-EVIDENCE: Acceptance, modeled action and observed model state remain distinct; no routine result authorizes physical access or confirms isolation/temperature safety. | C-ROUTINE |
| B-ROUTINE | branch 17: Invoke routine in each protocol/security/error branch and inspect effects. | C-ROUTINE | Check SR-ROUTINE-CHK-ALLOC-MODEL-REAL-CONFUSION: Only approved memory/synthetic-state effects occur; no hardware, actuator, flash or reset side effect, including after demo unlock. | C-ROUTINE |
| B-ROUTINE | branch 18: Start RID 0201 with operand bytes 00 02 00 03. | C-ROUTINE | Check SR-ROUTINE-CHK-RC-SUM-START-RESPONSE: Return exactly four bytes '71 01 02 01'; no routineStatusRecord or other bytes follow. | C-ROUTINE |
| B-ROUTINE | branch 19: After the specified RID 0201 start, request results. | C-ROUTINE | Check SR-ROUTINE-CHK-RC-SUM-RESULT-RESPONSE: Return exactly eight bytes '71 03 02 01 00 00 00 05'; the final four bytes are the u32 BE sum. | C-ROUTINE |
| B-ROUTINE-RESULTS | step 1 | C-ROUTINE | Commit or read only RID 0201 sum or RID 0202 synthetic status; identify operation and RID. | C-ROUTINE-RESULTS |
| B-ROUTINE-RESULTS | step 2 | C-ROUTINE-RESULTS | Return selected slot availability/value; an unavailable slot returns no bytes and cannot alter the other slot. | C-ROUTINE |
| B-SECURITY | step 1 | C-UDS-COMMON | Dispatch complete validated request to this requirement service. | C-SECURITY |
| B-SECURITY | step 2 | C-SECURITY | Return only the approved response/outcome or explicit failure result. | C-UDS-COMMON |
| B-SECURITY | branch 1: During active lockout, request F1A0 or a protected routine. | C-SECURITY | Check SR-SECURITY-CHK-SA-LOCKED-SECURED: Reject secured service with its applicable security-denied NRC; remain locked. | C-SECURITY |
| B-SECURITY | branch 2: During active lockout, read unsecured F190 and use other permitted diagnostic communication. | C-SECURITY | Check SR-SECURITY-CHK-SA-LOCKED-UNSECURED: Other diagnostic communication remains available; security delay does not block unrelated diagnostics. | C-SECURITY |
| B-SECURITY | branch 3: Reach failed-key threshold, restart in locked state, then test delay boundary. | C-SECURITY | Check SR-SECURITY-CHK-SYS-SA-DELAY-RESET: Delay activates at selected threshold; restart with prior failure or indeterminate history conservatively enforces delay; success clears restart-delay indication; no early unlock. | C-SECURITY |
| B-SECURITY | branch 4: With an active pending seed, send a different sendKey type. | C-SECURITY | Check SR-SECURITY-CHK-SA-PENDING-WRONG-TYPE: Return NRC 24 and do not perform key comparison. | C-SECURITY |
| B-SECURITY | branch 5: With matching pending seed, send sendKey with wrong length. | C-SECURITY | Check SR-SECURITY-CHK-SA-MALFORMED-KEY: Return NRC 13; apply only the state action required for this malformed branch. | C-SECURITY |
| B-SECURITY | branch 6: Request seed when a configured seed precondition is unsatisfied. | C-SECURITY | Check SR-SECURITY-CHK-SA-SEED-CONDITION: Return NRC 22. No vehicle condition is configured for this exercise profile. | C-SECURITY |
| B-SECURITY | branch 7: Request seed while 10000 ms delay remains active. | C-SECURITY | Check SR-SECURITY-CHK-SA-SEED-DURING-LOCKOUT: Return NRC 37; remain locked until delay is known to have expired. | C-SECURITY |
| B-SECURITY | branch 8: Request a fresh seed and send a well-formed wrong key for attempts one and two, each in sequence. | C-SECURITY | Check SR-SECURITY-CHK-SA-WRONG-KEY-BELOW-THRESHOLD: Each attempt returns NRC 35 and consumes its seed; the active-level failure count advances to two and no lockout starts before the third failure. | C-SECURITY |
| B-SECURITY | branch 9: Send the third well-formed wrong key in the active level. | C-SECURITY | Check SR-SECURITY-CHK-SA-WRONG-KEY-THRESHOLD: Return NRC 36, increment that level counter and start the 10000 ms delay. | C-SECURITY |
| B-SECURITY | branch 10: Request seed for locked level 01. | C-SECURITY | Check SR-SECURITY-CHK-SA-SEED-RESPONSE: Return exactly 67 01 01 02 03 04. | C-SECURITY |
| B-SECURITY | branch 11: Request seed for already unlocked level 01. | C-SECURITY | Check SR-SECURITY-CHK-SA-SEED-UNLOCKED: Return all-zero four-byte seed. | C-SECURITY |
| B-SECURITY | branch 12: Send key without a current matching requestSeed. | C-SECURITY | Check SR-SECURITY-CHK-SA-KEY-WITHOUT-SEED: Reject with NRC 24 and do not unlock. | C-SECURITY |
| B-SECURITY | branch 13: Send key A4 A7 A6 A1 for seed 01 02 03 04. | C-SECURITY | Check SR-SECURITY-CHK-SA-VALID-KEY: For seed '01 02 03 04', send key 'A4 A7 A6 A1'. Return exactly '67 02' (two bytes), unlock only level 01, reset its failed-attempt counter and clear its active seed/delay indication. | C-SECURITY |
| B-SECURITY | branch 14: No second security level is configured in this profile. | C-SECURITY | Check SR-SECURITY-CHK-SA-FAILED-OTHER-LEVEL: No second-level request is accepted; no other-level unlock behavior is claimed. | C-SECURITY |
| B-SECURITY | branch 15: Send requestSeed type 01 with one or more extra securityAccessDataRecord bytes. | C-SECURITY | Check SR-SECURITY-CHK-SA-SEED-EXTRA-DATA: Return NRC 13; do not issue or retain a seed. | C-SECURITY |
| B-SECURITY | branch 16: Send a well-formed SecurityAccess request with unsupported securityAccessType. | C-SECURITY | Check SR-SECURITY-CHK-SA-UNSUPPORTED-TYPE: Return NRC 12; do not compare a key or change unlock/failure state. | C-SECURITY |
| B-SESSION | step 1 | C-UDS-COMMON | Dispatch complete validated request to this requirement service. | C-SESSION |
| B-SESSION | step 2 | C-SESSION | Return only the approved response/outcome or explicit failure result. | C-UDS-COMMON |
| B-SESSION | branch 1: Request reserved/unsupported session value with correct length. | C-SESSION | Check SR-SESSION-CHK-DSC-UNSUPPORTED-SESSION: Return NRC 12; reserved values have no manufacturer-specific assignment. | C-SESSION |
| B-SESSION | branch 2: Send DiagnosticSessionControl with missing or extra request bytes. | C-SESSION | Check SR-SESSION-CHK-DSC-LENGTH: Return NRC 13. | C-SESSION |
| B-SESSION | branch 3: Exercise a session transition only if a reviewed configured transition condition is unsatisfied. | C-SESSION | Check SR-SESSION-CHK-DSC-CONDITIONS: Return NRC 22 and retain the current session. No vehicle interlock condition is configured by this profile. | C-SESSION |
| B-SESSION | branch 4: Send SID 0x10 with suppression/session bits and extra or missing bytes. | C-SESSION | Check SR-SESSION-CHK-SYS-DSC-REQUEST: Decode one session-type byte; bits 6–0 select 01/03 and bit 7 suppression; no data parameters; reserved values have no assigned manufacturer meaning. | C-SESSION |
| B-SESSION | branch 5: Request default and extended session and inspect raw response. | C-SESSION | Check SR-SESSION-CHK-SYS-DSC-RESPONSE: For sent positive response emit 0x50, echoed bits 6–0, P2=0x0032 and P2*=0x01F4 in big-endian; fields denote 50 ms and 5000 ms. | C-SESSION |
| B-SESSION | branch 6: Send SID 10 in default and extended sessions. | C-SESSION | Check SR-SESSION-CHK-PERMISSION-10: Accept selected session requests in both sessions, subject to exact session type validation. | C-SESSION |
| B-SESSION | branch 7: Read F190 in default and extended sessions. | C-SESSION | Check SR-SESSION-CHK-PERMISSION-F190: Read unsecured F190 in both sessions. | C-SESSION |
| B-SESSION | branch 8: Request only F1A0 in defaultSession. | C-SESSION | Check SR-SESSION-CHK-PERMISSION-F1A0-DEFAULT: Treat F1A0 as unavailable in this session and return NRC 31 because no requested DID is supported in the active session. | C-SESSION |
| B-SESSION | branch 9: Request F1A0 in extended session while level 01 is locked. | C-SESSION | Check SR-SESSION-CHK-PERMISSION-F1A0-LOCKED: Return NRC 33 and no record bytes. | C-SESSION |
| B-SESSION | branch 10: Request F1A0 in extended session after demo level 01 unlock. | C-SESSION | Check SR-SESSION-CHK-PERMISSION-F1A0-UNLOCKED: Return exactly the 11-byte synthetic status record, with clock-health unavailable fields as specified. | C-SESSION |
| B-SESSION | branch 11: Request SecurityAccess in default and extended sessions. | C-SESSION | Check SR-SESSION-CHK-PERMISSION-27: Reject in default session; permit supported 01/02 exchange only in extended session. | C-SESSION |
| B-SESSION | branch 12: Session state is DEFAULT (0x01); request is RID 0201 or RID 0202. | C-SESSION | Deny routine before dispatch with NRC 31; leave session, security and routine state unchanged. | C-UDS-COMMON |
| B-SESSION | branch 13: Session state is EXTENDED (0x03), and C-SECURITY reports demo level 01 locked. | C-SESSION | Check level 01 for the selected RID. | C-SECURITY |
| B-SESSION | branch 13: Session state is EXTENDED (0x03), and C-SECURITY reports demo level 01 locked. | C-SECURITY | Deny protected routine with NRC 33; do not dispatch or change routine state. | C-UDS-COMMON |
| B-SESSION | branch 14: Session state is EXTENDED (0x03), and C-SECURITY reports demo level 01 unlocked. | C-SESSION | Confirm level 01 unlock for the selected RID. | C-SECURITY |
| B-SESSION | branch 14: Session state is EXTENDED (0x03), and C-SECURITY reports demo level 01 unlocked. | C-SECURITY | Permit routine-specific validation and execution. | C-ROUTINE |
| B-SESSION | branch 14: Session state is EXTENDED (0x03), and C-SECURITY reports demo level 01 unlocked. | C-ROUTINE | Apply RID/control/option/sequence rules; return only the specified positive response or failure. | C-UDS-COMMON |
| B-SESSION | branch 15: Start the server and observe its active session. | C-SESSION | Check SR-SESSION-CHK-DSC-STARTUP: Exactly one session is active and it is defaultSession 01. | C-SESSION |
| B-SESSION | branch 16: Leave the server powered in defaultSession without requests. | C-SESSION | Check SR-SESSION-CHK-DSC-DEFAULT-IDLE: DefaultSession remains active; it has no S3 expiry or TesterPresent requirement. | C-SESSION |
| B-SESSION | branch 17: Enter extended session then allow 5000 ms proposed inactivity interval to expire without requests. | C-SESSION | Check SR-SESSION-CHK-DSC-EXTENDED-EXPIRY: Return to defaultSession and clear/relock the profile state required on that transition. | C-SESSION |
| B-SESSION | branch 18: Request transition from default to extended session. | C-SESSION | Check SR-SESSION-CHK-DSC-SWITCH-SUCCESS: Transmit the positive response with old protocol timings through completion, then activate new-session timings. | C-SESSION |
| B-SESSION | branch 19: Request unsupported/reserved transition. | C-SESSION | Check SR-SESSION-CHK-DSC-SWITCH-REJECT: Transmit applicable negative response and retain the active session. | C-SESSION |
| B-SESSION | branch 20: Request the already active session. | C-SESSION | Check SR-SESSION-CHK-DSC-SAME-SESSION: Follow positive-response and session reinitialization semantics for that session. | C-SESSION |
| B-SESSION | branch 21: Switch default to extended session. | C-SESSION | Check SR-SESSION-CHK-DSC-TRANSITION-TO-EXT: Apply entry reinitialization and destination-session service set; no unsupported service state is enabled. | C-SESSION |
| B-SESSION | branch 22: Request extended session while already in extended session. | C-SESSION | Check SR-SESSION-CHK-DSC-TRANSITION-REENTER: Apply same-session reinitialization: stop configured events (none selected), relock security and reset dependent state while preserving supported destination functions. | C-SESSION |
| B-SESSION | branch 23: Switch extended session back to default. | C-SESSION | Check SR-SESSION-CHK-DSC-TRANSITION-DEFAULT: Stop configured events (none selected), relock security, clear unsupported session-dependent behavior and reset session state; retain long-term data. | C-SESSION |
| B-TRANSPORT-FLOW | step 1 | C-UDS-COMMON | Dispatch complete validated request to this requirement service. | C-TRANSPORT-FLOW |
| B-TRANSPORT-FLOW | step 2 | C-TRANSPORT-FLOW | Return only the approved response/outcome or explicit failure result. | C-UDS-COMMON |
| B-TRANSPORT-FLOW | branch 1: Transmit a segmented UDS response after peer CTS values BS=0, 1, 8 and a short final block. | C-TRANSPORT-FLOW | Check SR-TRANSPORT-FLOW-CHK-FC-SENDER-CTS: Obey each received CTS: BS=0 sends all remaining CFs; BS=1–255 waits at the block boundary; final block may be shorter. | C-TRANSPORT-FLOW |
| B-TRANSPORT-FLOW | branch 2: Receive segmented UDS requests requiring initial and nonzero-BS continuation CTS. | C-TRANSPORT-FLOW | Check SR-TRANSPORT-FLOW-CHK-FC-RECEIVER-CTS: Send CTS after each acceptable FF and at the required nonzero-BS block boundary, using the selected receive BS=8/STmin=5 ms. | C-TRANSPORT-FLOW |
| B-TRANSPORT-FLOW | branch 3: Receive peer FC.OVFLW during an active segmented response. | C-TRANSPORT-FLOW | Check SR-TRANSPORT-FLOW-CHK-FC-SENDER-OVERFLOW: Abort transmission and report N_BUFFER_OVFLW; ignore BS/STmin fields. | C-TRANSPORT-FLOW |
| B-TRANSPORT-FLOW | branch 4: Receive a valid FF whose declared length exceeds the 4095-byte receive limit. | C-TRANSPORT-FLOW | Check SR-TRANSPORT-FLOW-CHK-FC-RECEIVER-OVERFLOW: Send FC.OVFLW only as the response to that FF; abort without truncation or UDS dispatch. | C-TRANSPORT-FLOW |
| B-TRANSPORT-FLOW | branch 5: Change peer BS/STmin between CTS frames during one response. | C-TRANSPORT-FLOW | Check SR-TRANSPORT-FLOW-CHK-SYS-TP-FC-PARAMETER-POLICY: Sender adapts each CTS; server’s own BS/STmin remain the proposed fixed (8, 5 ms) policy across receive FCs. | C-TRANSPORT-FLOW |
| B-TRANSPORT-FLOW | branch 6: Inject FC.WAIT with nonzero BS/STmin and then CTS. | C-TRANSPORT-FLOW | Check SR-TRANSPORT-FLOW-CHK-SYS-TP-FC-WAIT: Continue waiting, ignore WAIT BS/STmin, restart N_Bs, and send no CF until CTS. | C-TRANSPORT-FLOW |
| B-TRANSPORT-FLOW | branch 7: Inject reserved FC FlowStatus 3–15 during active transmission. | C-TRANSPORT-FLOW | Check SR-TRANSPORT-FLOW-CHK-SYS-TP-FS-ERROR: Abort and report N_INVALID_FS; do not treat as CTS, WAIT, or overflow. | C-TRANSPORT-FLOW |
| B-TRANSPORT-FLOW | branch 8: Measure CF data-link confirmation to next CF data-link request for each valid encoded STmin. | C-TRANSPORT-FLOW | Check SR-TRANSPORT-FLOW-CHK-SYS-TP-STMIN: Each next request is no earlier than the decoded gap: 0–127 ms or 100–900 µs. | C-TRANSPORT-FLOW |
| B-TRANSPORT-FLOW | branch 9: Inject reserved STmin values 0x80–0xF0 and 0xFA–0xFF. | C-TRANSPORT-FLOW | Check SR-TRANSPORT-FLOW-CHK-SYS-TP-STMIN-RESERVED: Use 127 ms for the rest of the active transfer; do not set zero delay or misclassify as invalid FlowStatus. | C-TRANSPORT-FLOW |
| B-TRANSPORT-FLOW | branch 10: Cause receiver resource delay during segmented reception. | C-TRANSPORT-FLOW | Check SR-TRANSPORT-FLOW-CHK-SYS-TP-NWFTMAX: No more than three WAIT FCs are sent consecutively; N_WFTmax governs transmitted WAIT count. | C-TRANSPORT-FLOW |
| B-TRANSPORT-FLOW | branch 11: After three transmitted WAITs, prevent CTS meeting the performance deadline. | C-TRANSPORT-FLOW | Check SR-TRANSPORT-FLOW-CHK-SYS-TP-WAIT-OVERRUN: Abort reception with N_WFT_OVRN; do not send a fourth WAIT; peer observes no further FC and times out N_Bs. | C-TRANSPORT-FLOW |
| B-TRANSPORT-FLOW | branch 12: Inject valid SF/FF and unexpected CF/FC/unknown PDU while idle on same or unrelated N_AI. | C-TRANSPORT-FLOW | Check SR-TRANSPORT-FLOW-CHK-SYS-TP-UNEXPECTED-IDLE: Valid same-path SF/physical FF can start reception; unexpected CF/FC/unknown and functional FF are ignored; unrelated identity does not disturb state. | C-TRANSPORT-FLOW |
| B-TRANSPORT-FLOW | branch 13: Inject a new SF/FF, awaited/unawaited CF, unknown PDU, or FC during reception. | C-TRANSPORT-FLOW | Check SR-TRANSPORT-FLOW-CHK-SYS-TP-UNEXPECTED-RX: Same-path valid SF/physical FF terminates old reception with N_UNEXP_PDU then starts new; unawaited CF/unknown is ignored; half-duplex unexpected FC is ignored. | C-TRANSPORT-FLOW |
| B-TRANSPORT-FLOW | branch 14: Inject SF/FF/CF/FC during active response transmission. | C-TRANSPORT-FLOW | Check SR-TRANSPORT-FLOW-CHK-SYS-TP-UNEXPECTED-TX: Apply the selected half-duplex rule: ignore incoming SF/FF/CF as specified and route valid FC to the active sender; malformed FC follows its specific error rule. | C-TRANSPORT-FLOW |
| B-TRANSPORT-MESSAGE | step 1 | C-UDS-COMMON | Dispatch complete validated request to this requirement service. | C-TRANSPORT-MESSAGE |
| B-TRANSPORT-MESSAGE | step 2 | C-TRANSPORT-MESSAGE | Return only the approved response/outcome or explicit failure result. | C-UDS-COMMON |
| B-TRANSPORT-MESSAGE | branch 1: Exercise valid SF and segmented transfers and inject a mid-transfer failure. | C-TRANSPORT-MESSAGE | Check SR-TRANSPORT-MESSAGE-CHK-SYS-TP-MESSAGE: Only complete, error-free payload bytes reach UDS; failed/partial transfers produce the contracted result and no UDS request. | C-TRANSPORT-MESSAGE |
| B-TRANSPORT-MESSAGE | branch 2: Inject all PCI high-nibble values and compare payload length against DLC. | C-TRANSPORT-MESSAGE | Check SR-TRANSPORT-MESSAGE-CHK-SYS-TP-PCI: SF/FF/CF/FC are distinguished by PCI type; reserved types are ignored as unknown PDUs; DLC is not treated as UDS length. | C-TRANSPORT-MESSAGE |
| B-TRANSPORT-MESSAGE | branch 3: Send payload lengths 1, 7, and 8 bytes on Classical CAN. | C-TRANSPORT-MESSAGE | Check SR-TRANSPORT-MESSAGE-CHK-SYS-TP-SF: Lengths 1–7 use SF with exact SF_DL; length 8 uses FF. | C-TRANSPORT-MESSAGE |
| B-TRANSPORT-MESSAGE | branch 4: Inject SF_DL=0, SF_DL larger than data, short padded DLC, and bad pad bytes. | C-TRANSPORT-MESSAGE | Check SR-TRANSPORT-MESSAGE-CHK-SYS-TP-SF-ERROR: Invalid SF or padding is ignored and never dispatched; valid SF is accepted only under the selected DLC=8/0x00 receive policy. | C-TRANSPORT-MESSAGE |
| B-TRANSPORT-MESSAGE | branch 5: Exercise FF lengths 8, 4095, 4096, and the 2016 escape form above 4095. | C-TRANSPORT-MESSAGE | Check SR-TRANSPORT-MESSAGE-CHK-SYS-TP-FF-ENCODING: Lengths 8–4095 use 12-bit FF_DL; >4095 uses zero FF_DL prefix and 32-bit big-endian length, parsed before buffer decision. | C-TRANSPORT-MESSAGE |
| B-TRANSPORT-MESSAGE | branch 6: Inject FF with CAN_DL<8, FF_DL below minimum, or invalid escape length <=4095. | C-TRANSPORT-MESSAGE | Check SR-TRANSPORT-MESSAGE-CHK-FF-INVALID-LENGTH: Ignore invalid FF without sending FC and without upper-layer delivery. | C-TRANSPORT-MESSAGE |
| B-TRANSPORT-MESSAGE | branch 7: Inject valid FF declaring a message longer than 4095 bytes, including valid escape encoding. | C-TRANSPORT-MESSAGE | Check SR-TRANSPORT-MESSAGE-CHK-FF-OVERSIZE: Send FC.OVFLW, abort without allocating unchecked length, truncating, or dispatching a partial message. | C-TRANSPORT-MESSAGE |
| B-TRANSPORT-MESSAGE | branch 8: Vary FF CAN_DL and subsequent CF CAN_DL. | C-TRANSPORT-MESSAGE | Check SR-TRANSPORT-MESSAGE-CHK-SYS-TP-RXDL: An 8-byte Classical CAN FF establishes RX_DL=8; non-final CFs obey that length and only permitted final shortening/padding is accepted. | C-TRANSPORT-MESSAGE |
| B-TRANSPORT-MESSAGE | branch 9: Reassemble payload across CF SN 15→0 and a block boundary. | C-TRANSPORT-MESSAGE | Check SR-TRANSPORT-MESSAGE-CHK-SYS-TP-CF: First CF uses SN=1; SN increments modulo 16 without reset at FC; final padding is excluded and only declared bytes are delivered. | C-TRANSPORT-MESSAGE |
| B-TRANSPORT-MESSAGE | branch 10: Inject duplicate, skipped, or out-of-order awaited CF, then a fresh valid request. | C-TRANSPORT-MESSAGE | Check SR-TRANSPORT-MESSAGE-CHK-SYS-TP-SN-ERROR: Abort with N_WRONG_SN, deliver no partial request, and recover for the next valid transfer. | C-TRANSPORT-MESSAGE |
| B-TRANSPORT-TIMERS | step 1 | C-UDS-COMMON | Dispatch complete validated request to this requirement service. | C-TRANSPORT-TIMERS |
| B-TRANSPORT-TIMERS | step 2 | C-TRANSPORT-TIMERS | Return only the approved response/outcome or explicit failure result. | C-UDS-COMMON |
| B-TRANSPORT-TIMERS | branch 1: Measure receiver N_Br + N_Ar from the applicable data-link events. | C-TRANSPORT-TIMERS | Check SR-TRANSPORT-TIMERS-CHK-NBR-NAR-PERFORMANCE: N_Br + N_Ar < 900 ms for proposed N_Bs_timeout 1000 ms. | C-TRANSPORT-TIMERS |
| B-TRANSPORT-TIMERS | branch 2: Measure sender N_Cs + N_As from the applicable data-link events. | C-TRANSPORT-TIMERS | Check SR-TRANSPORT-TIMERS-CHK-NCS-NAS-PERFORMANCE: N_Cs + N_As < 900 ms for proposed N_Cr_timeout 1000 ms. | C-TRANSPORT-TIMERS |
| B-TRANSPORT-TIMERS | branch 3: Withhold matching L_Data.confirm for that transmitted N_PDU after Sender L_Data.request until the N-AS timer expires. | C-TRANSPORT-TIMERS | Check SR-TRANSPORT-TIMERS-CHK-N-AS: Abort the applicable transfer and report N_TIMEOUT_A; do not deliver partial application data. The proposed timeout is 1000 ms and expiry is no later than 1500 ms from the stated start. | C-TRANSPORT-TIMERS |
| B-TRANSPORT-TIMERS | branch 4: Withhold matching L_Data.confirm for the receiver-generated N_PDU after Receiver L_Data.request until the N-AR timer expires. | C-TRANSPORT-TIMERS | Check SR-TRANSPORT-TIMERS-CHK-N-AR: Abort the applicable transfer and report N_TIMEOUT_A; do not deliver partial application data. The proposed timeout is 1000 ms and expiry is no later than 1500 ms from the stated start. | C-TRANSPORT-TIMERS |
| B-TRANSPORT-TIMERS | branch 5: Withhold required FC L_Data.indication after FF/last block-CF L_Data.confirm or received WAIT until the N-BS timer expires. | C-TRANSPORT-TIMERS | Check SR-TRANSPORT-TIMERS-CHK-N-BS: Abort the applicable transfer and report N_TIMEOUT_Bs; do not deliver partial application data. The proposed timeout is 1000 ms and expiry is no later than 1500 ms from the stated start. | C-TRANSPORT-TIMERS |
| B-TRANSPORT-TIMERS | branch 6: Withhold next required CF L_Data.indication after FC L_Data.confirm or preceding CF L_Data.indication until the N-CR timer expires. | C-TRANSPORT-TIMERS | Check SR-TRANSPORT-TIMERS-CHK-N-CR: Abort the applicable transfer and report N_TIMEOUT_Cr; do not deliver partial application data. The proposed timeout is 1000 ms and expiry is no later than 1500 ms from the stated start. | C-TRANSPORT-TIMERS |
| B-TRANSPORT-TIMERS | branch 7: In TX_WAIT_FC or RX_WAIT_CF, the event loop has both the timer deadline and PDU-error candidate pending before selecting an outcome. | C-TRANSPORT-TIMERS | Snapshot same-state candidates: TX_WAIT_FC N_TIMEOUT_Bs beats N_INVALID_FS/N_UNEXP_PDU; RX_WAIT_CF N_TIMEOUT_Cr beats N_WRONG_SN/N_UNEXP_PDU. Separate selections stay serial; pair fixtures only if both are pending. | C-TRANSPORT-TIMERS |
| B-UDS-COMMON | step 1 | C-CLIENT | Acceptance peer sends request CAN frame(s) on configured RX ID; owns client request and observes response frames. | C-PLATFORM |
| B-UDS-COMMON | step 2 | C-PLATFORM | Deliver each received raw frame as {CAN ID,DLC,8 data bytes,timestamp}; platform owns CAN socket/frame integrity. | C-TRANSPORT-MESSAGE |
| B-UDS-COMMON | step 3 | C-TRANSPORT-MESSAGE | For FF/CF/FC, deliver parsed N_PCI, path ID, declared length, sequence and timer event; transport owns reassembly state. | C-TRANSPORT-FLOW |
| B-UDS-COMMON | step 4 | C-TRANSPORT-FLOW | For a required FC, request TX frame with configured ID, FC status, BS and STmin; platform returns L_Data.confirm or send error. | C-PLATFORM |
| B-UDS-COMMON | step 5 | C-TRANSPORT-MESSAGE | After exact complete ISO-TP reassembly, deliver one UDS request PDU and length; never dispatch partial payload. | C-UDS-COMMON |
| B-UDS-COMMON | step 6 | C-UDS-COMMON | Dispatch complete SID/control/RID/options and verified session/security context to selected handler; handler owns RID-specific validation/state. | C-ROUTINE |
| B-UDS-COMMON | step 7 | C-ROUTINE | Return complete service response payload or approved NRC; UDS common owns SID 71/7F framing and suppression policy. | C-UDS-COMMON |
| B-UDS-COMMON | step 8 | C-UDS-COMMON | Submit one complete response PDU and length for ISO-TP segmentation; UDS owns response contents. | C-TRANSPORT-MESSAGE |
| B-UDS-COMMON | step 9 | C-TRANSPORT-MESSAGE | Transmit ordered raw CAN frame(s) with configured TX ID/DLC/padding; transport owns PCI/sequence, platform reports each confirm/error. | C-PLATFORM |
| B-UDS-COMMON | step 10 | C-PLATFORM | Acceptance peer receives response frame(s) and reassembles them independently; error/timeout is reported as transport failure, not a service payload. | C-CLIENT |
| B-UDS-COMMON | branch 1: Send one supported positive request for each selected service. | C-UDS-COMMON | Check SR-UDS-COMMON-CHK-UDS-POSITIVE-SID: Use response SIDs 50, 67, 62 and 71 for 10, 27, 22 and 31 respectively. | C-UDS-COMMON |
| B-UDS-COMMON | branch 2: Send a request that must be rejected for each selected service. | C-UDS-COMMON | Check SR-UDS-COMMON-CHK-UDS-NEGATIVE-SID: Encode exactly 7F, original request SID, applicable NRC. | C-UDS-COMMON |
| B-UDS-COMMON | branch 3: Send an unsupported SID in a complete physical request. | C-UDS-COMMON | Check SR-UDS-COMMON-CHK-UDS-UNKNOWN-SID: Return negative response 7F, original SID, NRC 11. | C-UDS-COMMON |
| B-UDS-COMMON | branch 4: Send a known service that is unavailable in the active session. | C-UDS-COMMON | Check SR-UDS-COMMON-CHK-UDS-SID-SESSION: Return 7F, original SID, NRC 7F after the applicable common checks. | C-UDS-COMMON |
| B-UDS-COMMON | branch 5: Send a selected subfunction service with fewer than SID plus subfunction bytes. | C-UDS-COMMON | Check SR-UDS-COMMON-CHK-UDS-SUB-LENGTH: Return NRC 13 before support/session checks. | C-UDS-COMMON |
| B-UDS-COMMON | branch 6: Send a well-formed unsupported subfunction. | C-UDS-COMMON | Check SR-UDS-COMMON-CHK-UDS-SUB-UNSUPPORTED: Return NRC 12 after common checks and before active-session eligibility. | C-UDS-COMMON |
| B-UDS-COMMON | branch 7: Send a supported subfunction unavailable in the active session. | C-UDS-COMMON | Check SR-UDS-COMMON-CHK-UDS-SUB-SESSION: Return NRC 7E after support check. | C-UDS-COMMON |
| B-UDS-COMMON | branch 8: Send an otherwise-successful physical subfunction request with suppression bit 0. | C-UDS-COMMON | Check SR-UDS-COMMON-CHK-UDS-POSITIVE-SENT: Transmit the positive response. | C-UDS-COMMON |
| B-UDS-COMMON | branch 9: Send an otherwise-successful physical subfunction request with suppression bit 1. | C-UDS-COMMON | Check SR-UDS-COMMON-CHK-UDS-POSITIVE-SUPPRESSED: Do not transmit the positive response. | C-UDS-COMMON |
| B-UDS-COMMON | branch 10: Send a malformed or unsupported subfunction request with suppression bit 1. | C-UDS-COMMON | Check SR-UDS-COMMON-CHK-UDS-NEGATIVE-NOT-SUPPRESSED: Transmit the applicable negative response; suppression affects only a positive response. | C-UDS-COMMON |
| B-UDS-COMMON | branch 11: Confirm only physical 0x7E0 path is configured. | C-UDS-COMMON | Check SR-UDS-COMMON-CHK-SYS-UDS-FUNCTIONAL-CONDITIONAL: No functional-address response behavior or functional ID is claimed; if later enabled, specified negative suppression exceptions are exercised. | C-UDS-COMMON |
| B-UDS-COMMON | branch 12: Exercise each currently selected synchronous service/routine operation. | C-UDS-COMMON | Check SR-UDS-COMMON-CHK-UDS-PENDING-CURRENT-PROFILE: The current profile completes these operations synchronously and emits no 0x78; if an asynchronous action is later selected, its 0x78/final-response path requires a reviewed change and separat | C-UDS-COMMON |

## Allocation

| Record | Requirement |
|---|---|
| B-BOUNDARY | SR-BOUNDARY |
| B-CLIENT | SR-CLIENT |
| B-CLOCK | SR-CLOCK |
| B-DID | SR-DID |
| B-PLATFORM | SR-PLATFORM |
| B-ROUTINE | SR-ROUTINE |
| B-ROUTINE-RESULTS | SR-ROUTINE |
| B-SECURITY | SR-SECURITY |
| B-SESSION | SR-SESSION |
| B-TRANSPORT-FLOW | SR-TRANSPORT-FLOW |
| B-TRANSPORT-MESSAGE | SR-TRANSPORT-MESSAGE |
| B-TRANSPORT-TIMERS | SR-TRANSPORT-TIMERS |
| B-UDS-COMMON | SR-UDS-COMMON |
| BUD-PLATFORM | SR-PLATFORM |
| BUD-SECURITY | SR-SECURITY |
| BUD-SESSION | SR-SESSION |
| BUD-TRANSPORT-FLOW | SR-TRANSPORT-FLOW |
| BUD-TRANSPORT-MESSAGE | SR-TRANSPORT-MESSAGE |
| BUD-TRANSPORT-MESSAGE | SR-DID |
| BUD-TRANSPORT-TIMERS | SR-TRANSPORT-TIMERS |
| BUD-UDS-COMMON | SR-UDS-COMMON |
| C-BOUNDARY | SR-BOUNDARY |
| C-CLIENT | SR-CLIENT |
| C-CLOCK | SR-CLOCK |
| C-DID | SR-DID |
| C-PLATFORM | SR-PLATFORM |
| C-ROUTINE | SR-ROUTINE |
| C-ROUTINE-RESULTS | SR-ROUTINE |
| C-SECURITY | SR-SECURITY |
| C-SESSION | SR-SESSION |
| C-SYNTHETIC-SOURCE | SR-CLOCK |
| C-TRANSPORT-FLOW | SR-TRANSPORT-FLOW |
| C-TRANSPORT-MESSAGE | SR-TRANSPORT-MESSAGE |
| C-TRANSPORT-TIMERS | SR-TRANSPORT-TIMERS |
| C-UDS-COMMON | SR-UDS-COMMON |
| IF-BOUNDARY | SR-BOUNDARY |
| IF-CLIENT | SR-CLIENT |
| IF-CLOCK | SR-CLOCK |
| IF-DID | SR-DID |
| IF-PLATFORM | SR-PLATFORM |
| IF-ROUTINE | SR-ROUTINE |
| IF-ROUTINE-RESULTS | SR-ROUTINE |
| IF-SECURITY | SR-SECURITY |
| IF-SESSION | SR-SESSION |
| IF-SYNTHETIC-OBSERVATION | SR-CLOCK |
| IF-TRANSPORT-FLOW | SR-TRANSPORT-FLOW |
| IF-TRANSPORT-MESSAGE | SR-TRANSPORT-MESSAGE |
| IF-TRANSPORT-TIMERS | SR-TRANSPORT-TIMERS |
| IF-UDS-COMMON | SR-UDS-COMMON |

## Traceability

| Record | Relation | Target | Source evidence IDs |
|---|---|---|---|
| B-BOUNDARY | describes | C-BOUNDARY |  |
| B-BOUNDARY | describes | C-UDS-COMMON |  |
| B-BOUNDARY | describes | IF-BOUNDARY |  |
| B-BOUNDARY | realizes | SR-BOUNDARY |  |
| B-CLIENT | describes | C-CLIENT |  |
| B-CLIENT | describes | C-UDS-COMMON |  |
| B-CLIENT | describes | IF-CLIENT |  |
| B-CLIENT | describes | C-PLATFORM |  |
| B-CLIENT | realizes | SR-CLIENT |  |
| B-CLOCK | describes | C-CLOCK |  |
| B-CLOCK | describes | C-UDS-COMMON |  |
| B-CLOCK | describes | IF-CLOCK |  |
| B-CLOCK | realizes | SR-CLOCK |  |
| B-DID | describes | C-DID |  |
| B-DID | describes | C-UDS-COMMON |  |
| B-DID | describes | IF-DID |  |
| B-DID | realizes | SR-DID |  |
| B-PLATFORM | describes | C-PLATFORM |  |
| B-PLATFORM | describes | C-UDS-COMMON |  |
| B-PLATFORM | describes | IF-PLATFORM |  |
| B-PLATFORM | realizes | SR-PLATFORM |  |
| B-ROUTINE | describes | C-ROUTINE |  |
| B-ROUTINE | describes | C-UDS-COMMON |  |
| B-ROUTINE | describes | IF-ROUTINE |  |
| B-ROUTINE | realizes | SR-ROUTINE |  |
| B-ROUTINE-RESULTS | describes | C-ROUTINE-RESULTS |  |
| B-ROUTINE-RESULTS | describes | C-ROUTINE |  |
| B-ROUTINE-RESULTS | describes | IF-ROUTINE-RESULTS |  |
| B-ROUTINE-RESULTS | realizes | SR-ROUTINE |  |
| B-SECURITY | describes | C-SECURITY |  |
| B-SECURITY | describes | C-UDS-COMMON |  |
| B-SECURITY | describes | IF-SECURITY |  |
| B-SECURITY | realizes | SR-SECURITY |  |
| B-SESSION | describes | C-SESSION |  |
| B-SESSION | describes | C-UDS-COMMON |  |
| B-SESSION | describes | IF-SESSION |  |
| B-SESSION | realizes | SR-SESSION |  |
| B-SESSION | describes | C-SECURITY |  |
| B-SESSION | describes | C-ROUTINE |  |
| B-TRANSPORT-FLOW | describes | C-TRANSPORT-FLOW |  |
| B-TRANSPORT-FLOW | describes | C-UDS-COMMON |  |
| B-TRANSPORT-FLOW | describes | IF-TRANSPORT-FLOW |  |
| B-TRANSPORT-FLOW | realizes | SR-TRANSPORT-FLOW |  |
| B-TRANSPORT-MESSAGE | describes | C-TRANSPORT-MESSAGE |  |
| B-TRANSPORT-MESSAGE | describes | C-UDS-COMMON |  |
| B-TRANSPORT-MESSAGE | describes | IF-TRANSPORT-MESSAGE |  |
| B-TRANSPORT-MESSAGE | realizes | SR-TRANSPORT-MESSAGE |  |
| B-TRANSPORT-TIMERS | describes | C-TRANSPORT-TIMERS |  |
| B-TRANSPORT-TIMERS | describes | C-UDS-COMMON |  |
| B-TRANSPORT-TIMERS | describes | IF-TRANSPORT-TIMERS |  |
| B-TRANSPORT-TIMERS | realizes | SR-TRANSPORT-TIMERS |  |
| B-UDS-COMMON | describes | C-UDS-COMMON |  |
| B-UDS-COMMON | describes | IF-UDS-COMMON |  |
| B-UDS-COMMON | realizes | SR-UDS-COMMON |  |
| B-UDS-COMMON | describes | C-CLIENT |  |
| B-UDS-COMMON | describes | C-PLATFORM |  |
| B-UDS-COMMON | describes | C-TRANSPORT-MESSAGE |  |
| B-UDS-COMMON | describes | C-TRANSPORT-FLOW |  |
| B-UDS-COMMON | describes | C-ROUTINE |  |
| BUD-PLATFORM | allocated_to | C-PLATFORM |  |
| BUD-PLATFORM | allocated_to | B-PLATFORM |  |
| BUD-PLATFORM | realizes | SR-PLATFORM |  |
| BUD-SECURITY | allocated_to | C-SECURITY |  |
| BUD-SECURITY | allocated_to | B-SECURITY |  |
| BUD-SECURITY | realizes | SR-SECURITY |  |
| BUD-SESSION | allocated_to | C-SESSION |  |
| BUD-SESSION | allocated_to | B-SESSION |  |
| BUD-SESSION | realizes | SR-SESSION |  |
| BUD-TRANSPORT-FLOW | allocated_to | C-TRANSPORT-FLOW |  |
| BUD-TRANSPORT-FLOW | allocated_to | B-TRANSPORT-FLOW |  |
| BUD-TRANSPORT-FLOW | realizes | SR-TRANSPORT-FLOW |  |
| BUD-TRANSPORT-MESSAGE | allocated_to | C-TRANSPORT-MESSAGE |  |
| BUD-TRANSPORT-MESSAGE | allocated_to | C-DID |  |
| BUD-TRANSPORT-MESSAGE | allocated_to | B-TRANSPORT-MESSAGE |  |
| BUD-TRANSPORT-MESSAGE | allocated_to | B-DID |  |
| BUD-TRANSPORT-MESSAGE | realizes | SR-TRANSPORT-MESSAGE |  |
| BUD-TRANSPORT-MESSAGE | realizes | SR-DID |  |
| BUD-TRANSPORT-TIMERS | allocated_to | C-TRANSPORT-TIMERS |  |
| BUD-TRANSPORT-TIMERS | allocated_to | B-TRANSPORT-TIMERS |  |
| BUD-TRANSPORT-TIMERS | realizes | SR-TRANSPORT-TIMERS |  |
| BUD-UDS-COMMON | allocated_to | C-UDS-COMMON |  |
| BUD-UDS-COMMON | allocated_to | B-UDS-COMMON |  |
| BUD-UDS-COMMON | realizes | SR-UDS-COMMON |  |
| C-BOUNDARY | realizes | SR-BOUNDARY |  |
| C-BOUNDARY | constrained_by | ALLOC-FALSE-ACCESS-EVIDENCE |  |
| C-BOUNDARY | constrained_by | ALLOC-FALSE-COOLING-EVIDENCE |  |
| C-BOUNDARY | constrained_by | ALLOC-MODEL-REAL-CONFUSION |  |
| C-CLIENT | realizes | SR-CLIENT |  |
| C-CLOCK | realizes | SR-CLOCK |  |
| C-CLOCK | constrained_by | ALLOC-FALSE-ACCESS-EVIDENCE |  |
| C-CLOCK | constrained_by | ALLOC-FALSE-COOLING-EVIDENCE |  |
| C-CLOCK | constrained_by | ALLOC-MODEL-REAL-CONFUSION |  |
| C-DID | realizes | SR-DID |  |
| C-DID | constrained_by | ALLOC-FALSE-ACCESS-EVIDENCE |  |
| C-DID | constrained_by | ALLOC-FALSE-COOLING-EVIDENCE |  |
| C-DID | constrained_by | ALLOC-MODEL-REAL-CONFUSION |  |
| C-PLATFORM | realizes | SR-PLATFORM |  |
| C-PLATFORM | constrained_by | IF-CAN-BENCH |  |
| C-PLATFORM | constrained_by | IF-TRANSPORT-UDS |  |
| C-ROUTINE | realizes | SR-ROUTINE |  |
| C-ROUTINE | constrained_by | ALLOC-FALSE-ACCESS-EVIDENCE |  |
| C-ROUTINE | constrained_by | ALLOC-FALSE-COOLING-EVIDENCE |  |
| C-ROUTINE | constrained_by | ALLOC-MODEL-REAL-CONFUSION |  |
| C-ROUTINE-RESULTS | realizes | SR-ROUTINE |  |
| C-SECURITY | realizes | SR-SECURITY |  |
| C-SESSION | realizes | SR-SESSION |  |
| C-SYNTHETIC-SOURCE | realizes | SR-CLOCK |  |
| C-SYNTHETIC-SOURCE | constrained_by | ALLOC-FALSE-COOLING-EVIDENCE |  |
| C-SYNTHETIC-SOURCE | constrained_by | ALLOC-MODEL-REAL-CONFUSION |  |
| C-TRANSPORT-FLOW | realizes | SR-TRANSPORT-FLOW |  |
| C-TRANSPORT-FLOW | constrained_by | IF-CAN-BENCH |  |
| C-TRANSPORT-FLOW | constrained_by | IF-TRANSPORT-UDS |  |
| C-TRANSPORT-MESSAGE | realizes | SR-TRANSPORT-MESSAGE |  |
| C-TRANSPORT-MESSAGE | constrained_by | IF-CAN-BENCH |  |
| C-TRANSPORT-MESSAGE | constrained_by | IF-TRANSPORT-UDS |  |
| C-TRANSPORT-TIMERS | realizes | SR-TRANSPORT-TIMERS |  |
| C-TRANSPORT-TIMERS | constrained_by | IF-CAN-BENCH |  |
| C-TRANSPORT-TIMERS | constrained_by | IF-TRANSPORT-UDS |  |
| C-UDS-COMMON | realizes | SR-UDS-COMMON |  |
| DEC-BOUNDARY-EXTERNAL | explains | C-CLOCK |  |
| DEC-BOUNDARY-EXTERNAL | explains | C-DID |  |
| DEC-BOUNDARY-EXTERNAL | explains | IF-SYNTHETIC-OBSERVATION |  |
| DEC-BOUNDARY-EXTERNAL | explains | B-CLOCK |  |
| DEC-BOUNDARY-EXTERNAL | explains | B-DID |  |
| DEC-BOUNDARY-EXTERNAL | explains | SR-CLOCK |  |
| DEC-BOUNDARY-EXTERNAL | explains | SR-BOUNDARY |  |
| DEC-BOUNDARY-EXTERNAL | explains | C-BOUNDARY |  |
| DEC-F1A0-CONSTANTS | explains | C-CLOCK |  |
| DEC-F1A0-CONSTANTS | explains | C-DID |  |
| DEC-F1A0-CONSTANTS | explains | IF-SYNTHETIC-OBSERVATION |  |
| DEC-F1A0-CONSTANTS | explains | B-CLOCK |  |
| DEC-F1A0-CONSTANTS | explains | B-DID |  |
| DEC-F1A0-CONSTANTS | explains | SR-CLOCK |  |
| DEC-F1A0-CONSTANTS | explains | SR-BOUNDARY |  |
| DEC-SERIAL-HALF-DUPLEX | explains | C-CLOCK |  |
| DEC-SERIAL-HALF-DUPLEX | explains | C-DID |  |
| DEC-SERIAL-HALF-DUPLEX | explains | IF-SYNTHETIC-OBSERVATION |  |
| DEC-SERIAL-HALF-DUPLEX | explains | B-CLOCK |  |
| DEC-SERIAL-HALF-DUPLEX | explains | B-DID |  |
| DEC-SERIAL-HALF-DUPLEX | explains | SR-CLOCK |  |
| DEC-SERIAL-HALF-DUPLEX | explains | SR-BOUNDARY |  |
| DEC-SYNTHETIC-OBSERVATION | explains | C-CLOCK |  |
| DEC-SYNTHETIC-OBSERVATION | explains | C-DID |  |
| DEC-SYNTHETIC-OBSERVATION | explains | IF-SYNTHETIC-OBSERVATION |  |
| DEC-SYNTHETIC-OBSERVATION | explains | B-CLOCK |  |
| DEC-SYNTHETIC-OBSERVATION | explains | B-DID |  |
| DEC-SYNTHETIC-OBSERVATION | explains | SR-CLOCK |  |
| DEC-SYNTHETIC-OBSERVATION | explains | SR-BOUNDARY |  |
| DEC-TIMING-SOURCES | explains | C-CLOCK |  |
| DEC-TIMING-SOURCES | explains | C-DID |  |
| DEC-TIMING-SOURCES | explains | IF-SYNTHETIC-OBSERVATION |  |
| DEC-TIMING-SOURCES | explains | B-CLOCK |  |
| DEC-TIMING-SOURCES | explains | B-DID |  |
| DEC-TIMING-SOURCES | explains | SR-CLOCK |  |
| DEC-TIMING-SOURCES | explains | SR-BOUNDARY |  |
| DEC-TRANSPORT-RESULT-SELECTION | explains | B-TRANSPORT-TIMERS |  |
| DEC-TRANSPORT-RESULT-SELECTION | explains | C-TRANSPORT-TIMERS |  |
| DEC-TRANSPORT-RESULT-SELECTION | explains | IF-TRANSPORT-TIMERS |  |
| DEC-TRANSPORT-RESULT-SELECTION | explains | SR-TRANSPORT-TIMERS |  |
| IF-BOUNDARY | connects | C-BOUNDARY |  |
| IF-BOUNDARY | realizes | SR-BOUNDARY |  |
| IF-BOUNDARY | constrained_by | ALLOC-FALSE-ACCESS-EVIDENCE |  |
| IF-BOUNDARY | constrained_by | ALLOC-FALSE-COOLING-EVIDENCE |  |
| IF-BOUNDARY | constrained_by | ALLOC-MODEL-REAL-CONFUSION |  |
| IF-CLIENT | connects | C-CLIENT |  |
| IF-CLIENT | realizes | SR-CLIENT |  |
| IF-CLOCK | connects | C-CLOCK |  |
| IF-CLOCK | realizes | SR-CLOCK |  |
| IF-CLOCK | constrained_by | ALLOC-FALSE-ACCESS-EVIDENCE |  |
| IF-CLOCK | constrained_by | ALLOC-FALSE-COOLING-EVIDENCE |  |
| IF-CLOCK | constrained_by | ALLOC-MODEL-REAL-CONFUSION |  |
| IF-DID | connects | C-DID |  |
| IF-DID | realizes | SR-DID |  |
| IF-DID | constrained_by | ALLOC-FALSE-ACCESS-EVIDENCE |  |
| IF-DID | constrained_by | ALLOC-FALSE-COOLING-EVIDENCE |  |
| IF-DID | constrained_by | ALLOC-MODEL-REAL-CONFUSION |  |
| IF-PLATFORM | connects | C-PLATFORM |  |
| IF-PLATFORM | realizes | SR-PLATFORM |  |
| IF-PLATFORM | constrained_by | IF-CAN-BENCH |  |
| IF-PLATFORM | constrained_by | IF-TRANSPORT-UDS |  |
| IF-ROUTINE | connects | C-ROUTINE |  |
| IF-ROUTINE | realizes | SR-ROUTINE |  |
| IF-ROUTINE | constrained_by | ALLOC-FALSE-ACCESS-EVIDENCE |  |
| IF-ROUTINE | constrained_by | ALLOC-FALSE-COOLING-EVIDENCE |  |
| IF-ROUTINE | constrained_by | ALLOC-MODEL-REAL-CONFUSION |  |
| IF-ROUTINE | connects | C-ROUTINE-RESULTS |  |
| IF-ROUTINE-RESULTS | connects | C-ROUTINE |  |
| IF-ROUTINE-RESULTS | connects | C-ROUTINE-RESULTS |  |
| IF-ROUTINE-RESULTS | realizes | SR-ROUTINE |  |
| IF-SECURITY | connects | C-SECURITY |  |
| IF-SECURITY | realizes | SR-SECURITY |  |
| IF-SESSION | connects | C-SESSION |  |
| IF-SESSION | realizes | SR-SESSION |  |
| IF-SESSION | connects | C-ROUTINE-RESULTS |  |
| IF-SYNTHETIC-OBSERVATION | connects | C-CLOCK |  |
| IF-SYNTHETIC-OBSERVATION | connects | C-SYNTHETIC-SOURCE |  |
| IF-SYNTHETIC-OBSERVATION | realizes | SR-CLOCK |  |
| IF-SYNTHETIC-OBSERVATION | constrained_by | ALLOC-FALSE-COOLING-EVIDENCE |  |
| IF-SYNTHETIC-OBSERVATION | constrained_by | ALLOC-MODEL-REAL-CONFUSION |  |
| IF-TRANSPORT-FLOW | connects | C-TRANSPORT-FLOW |  |
| IF-TRANSPORT-FLOW | realizes | SR-TRANSPORT-FLOW |  |
| IF-TRANSPORT-FLOW | constrained_by | IF-CAN-BENCH |  |
| IF-TRANSPORT-FLOW | constrained_by | IF-TRANSPORT-UDS |  |
| IF-TRANSPORT-MESSAGE | connects | C-TRANSPORT-MESSAGE |  |
| IF-TRANSPORT-MESSAGE | realizes | SR-TRANSPORT-MESSAGE |  |
| IF-TRANSPORT-MESSAGE | constrained_by | IF-CAN-BENCH |  |
| IF-TRANSPORT-MESSAGE | constrained_by | IF-TRANSPORT-UDS |  |
| IF-TRANSPORT-TIMERS | connects | C-TRANSPORT-TIMERS |  |
| IF-TRANSPORT-TIMERS | realizes | SR-TRANSPORT-TIMERS |  |
| IF-TRANSPORT-TIMERS | constrained_by | IF-CAN-BENCH |  |
| IF-TRANSPORT-TIMERS | constrained_by | IF-TRANSPORT-UDS |  |
| IF-UDS-COMMON | connects | C-UDS-COMMON |  |
| IF-UDS-COMMON | realizes | SR-UDS-COMMON |  |

## Verification evidence

| Evidence | Recorded result |
|---|---|
| semantic_evaluation | {"findings": 0, "status": "completed"} |

Measured coverage follows its actual source scope. Mapped checks and missing fixtures are not executed passes.

## Open items and decisions

- {"description": "Architecture is a proposal for review. vcan0 provisioning, target timing evidence, actual acceptance results and all fixture execution remain pending. Numeric allocations are made only where approved profile bounds exist; other resource bounds remain unallocated pending evidence. Existing context, qualified-role, standards, bench and acceptance holds remain open. Physical protection responsibilities remain external.", "severity": "note"}
- {"blocking": false, "description": "Raw-CAN boundary is proposed; vcan provisioning is unauthorized and bench evidence remains pending.", "id": "GAP-22eab8f1d2d6b08d12c4", "target": "IF-CAN-BENCH"}
- {"blocking": false, "description": "Capture-clock mapping and uncertainty are external evidence inputs; timing/target evidence remains pending.", "id": "GAP-cec908197bb20d94a787", "target": "IF-CAN-TIME-EVIDENCE"}
- {"blocking": false, "description": "The independent Python acceptance peer is a separate external test tool; execution evidence remains pending.", "id": "GAP-9e29c1104032284d630a", "target": "IF-TEST-PEER"}
- {"blocking": false, "description": "The complete-payload boundary is captured in product interfaces; interface acceptance evidence remains pending.", "id": "GAP-d2ba385d4d11662c690e", "target": "IF-TRANSPORT-UDS"}
