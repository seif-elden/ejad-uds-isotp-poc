# swe3 — engineering work product

Document format: `ejad-stage-v1`

## Review identity

Status: **changes_requested**

Run: `RUN-9a46f1af60d6479bb0b33ac6246500ae`

Exact submitted revision: `06a8ffd751b2e1e9443bf000208d97f5db24a67009c025ac2d6834d4011c10e4`

An approval applies to the recorded revision. Working-file edits and Git commits do not establish approval.

## Scope and inputs

Current workflow status: **changes_requested** · earlier baseline affected: **True**

Prerequisite reviews/work: none.

| Upstream stage | Approved run |
|---|---|
| analyze-safety | RUN-b44718a7cc364e1e8b2a4e7e82405702 |
| extract-reqs | RUN-212515d17acd4990a27bf10b67033e81 |
| plan-implementation | RUN-7fe4e30be913426089c79ca3aa693758 |
| prepare-safety-concept | RUN-11703cc3fc6a412296d1d1e51003fdd9 |
| scout-project | RUN-396598188ad34c37add847f9e9cf7b96 |
| swe1 | RUN-43490d88bfb74a179c561da0b5a325f7 |
| swe2 | RUN-b6f175d8f9554541809a7320229e1180 |

## Changes

30 engineering records. Exact revision and verification status are shown above.

## Engineering records

### SWU-C-BOUNDARY · Boundary Policy And Synthetic-Only Safeguards — detailed unit

Detailed C11 unit design for C-BOUNDARY. This is a host candidate design; behavior-level and independent evidence remains pending.

Kind: `software_unit` · Owner: `seif`

- **algorithm:** All application outputs are explicitly synthetic. F1A0 forces clock health/freshness unavailable; routines update only in-memory state. The platform opens only the configured CAN socket and never calls an actuator, flash, reset, or hardware API.
- **failure behavior:** Missing/invalid input stays unavailable; loss of physical protection or safety evidence remains external and open.
- **files:** ["src/ejad_server.c", "src/ejad_server.h"]
- **inputs:** Diagnostic request bytes, fixture observations, and scope state.
- **outputs:** Raw diagnostic responses and modeled state only; no physical command or protection authority.

### SWU-C-CLIENT · C-side external Python peer boundary declaration — detailed unit

C-side declaration boundary only; the independent Python peer and acceptance execution remain external and pending.

Kind: `software_unit` · Owner: `seif`

- **algorithm:** Compile the candidate-side boundary declaration only. The separate Python acceptance peer is neither compiled nor linked into the server and is verified only by the SWE.6 acceptance obligation.
- **failure behavior:** The boundary marker can establish separation only. Missing Python peer, fixtures, bench, or reviewed receipt leaves all ten ACC cases pending; no C unit test may claim peer acceptance.
- **files:** ["src/ejad_server.c", "src/client_peer_boundary.h"]
- **inputs:** The separately pinned Python acceptance peer configuration is external to the C build.
- **outputs:** A C declaration marker that identifies acceptance as an external peer; no Python execution or acceptance result.

### SWU-C-CLOCK · Synthetic Observation Source — detailed unit

Detailed C11 unit design for C-CLOCK. This is a host candidate design; behavior-level and independent evidence remains pending.

Kind: `software_unit` · Owner: `seif`

- **algorithm:** DID handler calls the approved read operation. Require exact mask 0x1F and value bounds; discard the full sample on any incomplete/reserved/out-of-range field. Never infer freshness or clock health.
- **failure behavior:** Absent sample emits absent record; present-invalid emits present-invalid record; both zero all value bytes and retain unavailable age. No sample cannot be upgraded by clock reads or transport.
- **files:** ["src/ejad_server.c"]
- **inputs:** Atomic synthetic observation snapshot from C-SYNTHETIC-SOURCE.
- **outputs:** F1A0 record with exact version, availability/validity flags, values when valid, sequence, and age FFFF.

### SWU-C-DID · Did Service — detailed unit

Detailed C11 unit design for C-DID. This is a host candidate design; behavior-level and independent evidence remains pending.

Kind: `software_unit` · Owner: `seif`

- **algorithm:** Parse complete big-endian DID pairs; preserve duplicates/order; append supported F190/F1A0 records; skip unsupported or session-unavailable DIDs when another is supported; locked F1A0 returns NRC 33; empty result NRC 31; enforce 4095-byte cap before append.
- **failure behavior:** Malformed grammar/count returns NRC 13; response over cap returns NRC 14 without truncated output; no stale record is returned.
- **files:** ["src/ejad_server.c"]
- **inputs:** Complete 0x22 payload and session/security state from UDS common.
- **outputs:** Ordered 0x62 response records or exact NRC.

### SWU-C-PLATFORM · Raw Can Platform Adapter — detailed unit

Detailed C11 unit design for C-PLATFORM. This is a host candidate design; behavior-level and independent evidence remains pending.

Kind: `software_unit` · Owner: `seif`

- **algorithm:** Open PF_CAN/SOCK_RAW/CAN_RAW, bind the named interface, and filter standard non-RTR 11-bit RX 0x7E0 and TX 0x7E8 frames while preserving identifier flags on input. Enable SocketCAN own-message loopback; pass RX frames unchanged to transport and use matching MSG_CONFIRM own echoes as L_Data.confirm. Transmit only transport-produced 0x7E8 frames; failed submission or missing confirmation reports the transport link error. The standalone C11 main is enabled only for the executable build with EJAD_SERVER_STANDALONE; the factory contract-link smoke build omits that macro and supplies its own main.
- **failure behavior:** Unrelated IDs, extended frames and RTR frames are filtered/rejected without altering transfer state; malformed ISO-TP on configured RX reaches transport. Actual socket/device errors, failed writes or missing L_Data.confirm abort the active transfer with N_TIMEOUT_A. Socket/device absence is reported by run() failure.
- **files:** ["src/ejad_server.c", "src/ejad_server.h", "src/ejad_main.c"]
- **inputs:** Linux SocketCAN interface name and raw CAN frame events.
- **outputs:** Raw Classical CAN frames on 0x7E0/0x7E8 with DLC 8 and zero padding.

### SWU-C-ROUTINE · Memory-Only Routine Service — detailed unit

Detailed C11 unit design for C-ROUTINE. This is a host candidate design; behavior-level and independent evidence remains pending.

Kind: `software_unit` · Owner: `seif`

- **algorithm:** Decode RID 0201 options as two u16 BE operands; compute and retain the u32 BE sum synchronously, with execution inactive and retained result available after the start response. RID 0201 stop is unsupported (NRC 12). RID 0202 start accepts one demand byte 0..100 and updates only the synthetic requested value; it remains active until stop. Stop sets requested demand to zero and retains its six-byte modeled record; results is non-destructive. Restart while active, stop while inactive, and unavailable results return NRC 24.
- **failure behavior:** NRC 13 for grammar/options length, 31 unsupported RID/range, 33 locked, 12 unsupported control, 24 invalid sequence/unavailable. No routine drives hardware.
- **files:** ["src/ejad_server.c"]
- **inputs:** Complete RoutineControl payload after session/security checks.
- **outputs:** Exact positive response, NRC, and in-memory execution state.

### SWU-C-ROUTINE-RESULTS · Per-RID Routine Result Store — detailed unit

Detailed C11 unit design for C-ROUTINE-RESULTS. This is a host candidate design; behavior-level and independent evidence remains pending.

Kind: `software_unit` · Owner: `seif`

- **algorithm:** Keep 'sum_active'/'fan_active' separate from 'sum_available'/'fan_available'. Store each result only in its RID slot; session exit and synthetic generation changes invalidate only the applicable slot; reads are non-destructive.
- **failure behavior:** Unavailable or invalidated result returns NRC 24; no stale bytes and no cross-RID mutation.
- **files:** ["src/ejad_server.c"]
- **inputs:** RID-local execution commit/read/invalidation operations inside the server context.
- **outputs:** Independent retained availability and bytes for RID 0201 sum and RID 0202 synthetic status.

### SWU-C-SECURITY · Demonstration Security Manager — detailed unit

Detailed C11 unit design for C-SECURITY. This is a host candidate design; behavior-level and independent evidence remains pending.

Kind: `software_unit` · Owner: `seif`

- **algorithm:** Extended session only. Demo requestSeed 01 issues 01020304 and sendKey 02 uses XOR A5A5A5A5. After masking suppression, reject a different defined sendKey type while the seed is pending before generic unsupported-type handling. Do not compare key bytes or change the attempt counter on that path. Consume the seed on a formatted matching key attempt. Retain the startup delay and 10000 ms lockout after three failures across session changes.
- **failure behavior:** NRC 24 for a pending seed and mismatched sendKey (even 04 through 42 hex or 60 hex) or a matching key without seed. Other unsupported or reserved types return NRC 12. Malformed matching key returns 13. Preserve 35 for wrong key, 36 at threshold and 37 during seed delay. Only demonstration access is in scope.
- **files:** ["src/ejad_server.c"]
- **inputs:** SecurityAccess subfunction/key, session, monotonic time, and process-local failure state.
- **outputs:** Demo seed/key result, unlock flag, NRC, and delay state.

### SWU-C-SESSION · Session Manager — detailed unit

Detailed C11 unit design for C-SESSION. This is a host candidate design; behavior-level and independent evidence remains pending.

Kind: `software_unit` · Owner: `seif`

- **algorithm:** Support default 01/extended 03. Build positive 50 with P2=0032 and P2*=01F4; keep old session until positive TX confirmation; suppression commits without response. Extended S3 is 5000 ms; expiry relocks and invalidates the approved RID-local results.
- **failure behavior:** Bad length NRC 13, unsupported session NRC 12; rejected request preserves state. Active security delay survives session transitions.
- **files:** ["src/ejad_server.c"]
- **inputs:** Complete 0x10 request and monotonic event time.
- **outputs:** Session state, P2/P2* response, and deferred transition.

### SWU-C-SYNTHETIC-SOURCE · Synthetic RH-01 in-memory observation provider — detailed unit

Detailed C11 unit design for C-SYNTHETIC-SOURCE. This is a host candidate design; behavior-level and independent evidence remains pending.

Kind: `software_unit` · Owner: `seif`

- **algorithm:** Store presence mask, fields, sequence, and caller-provided monotonic acquisition timestamp in process memory. Serialized single-path event loop owns access. Maintain a generation counter for model-context invalidation.
- **failure behavior:** Clear returns absent. Present incomplete/reserved/out-of-range values are retained as a single snapshot for consumer validation; supplier never declares clock health.
- **files:** ["src/ejad_server.c"]
- **inputs:** In-process fixture writes or explicit clear operation; no physical source.
- **outputs:** One atomic snapshot through the approved read_synthetic_observation operation.

### SWU-C-TRANSPORT-FLOW · Iso-Tp Flow-Control Engine — detailed unit

Detailed C11 unit design for C-TRANSPORT-FLOW. This is a host candidate design; behavior-level and independent evidence remains pending.

Kind: `software_unit` · Owner: `seif`

- **algorithm:** Receive CTS/WAIT/OVFLW/invalid FS. Honor peer BS and STmin; CTS BS=0 sends without block waits, BS>0 waits at each boundary. A reserved STmin (0x80–0xF0 or 0xFA–0xFF) selects 127 ms for the remainder of that segmented transfer even if later CTS values are valid and lower; reset the fallback only at transfer start, completion, or abort. WAIT restarts N_Bs; CTS cancels N_Bs and starts a fresh N_Cs interval for the next CF. Restart N_Cs after each non-final CF confirmation; at a block boundary cancel N_Cs and start N_Bs from CF confirmation. RX uses BS=8/STmin=5 ms. One shared receiver-FC decision runs at the initial FF, every BS=8 block boundary, and each resource-wait poll: if ready, issue CTS and reset the consecutive WAIT count; if unavailable, issue up to three consecutive FC.WAIT frames, then report N_WFT_OVRN without a fourth WAIT and clear only partial RX. A CF arriving before CTS confirmation is ignored; after resource recovery, CF acceptance resumes only after the CTS confirmation.
- **failure behavior:** OVFLW aborts with N_BUFFER_OVFLW; invalid FS N_INVALID_FS; timeout/sequence/WFT/transport results clear only active transfer. At both initial and later receive block boundaries, resource delay uses the same maximum-three-WAIT decision; exhaustion reports N_WFT_OVRN, sends no fourth WAIT and clears only partial RX. Incoming CF is ignored while WAIT is active and until the recovered CTS is confirmed. One serialized path prevents simultaneous transfer arbitration races.
- **files:** ["src/ejad_server.c", "src/ejad_server.h"]
- **inputs:** Parsed FC and one active TX/RX state, plus the internal receive-buffer readiness flag (initialized available; transiently unavailable in the host demonstrator).
- **outputs:** Next-frame permission, FC CTS/WAIT/OVFLW response, pacing, or N_Result.

### SWU-C-TRANSPORT-MESSAGE · Iso-Tp Message Engine — detailed unit

Detailed C11 unit design for C-TRANSPORT-MESSAGE. This is a host candidate design; behavior-level and independent evidence remains pending.

Kind: `software_unit` · Owner: `seif`

- **algorithm:** Parse SF/FF/CF/FC PCI; require DLC 8 and zero padding, use 4095-byte fixed buffers, RX_DL 8, first CF SN=1 and modulo-16 sequence, declared-length-only copies; segment responses with FF/CF. Dispatch only complete payload.
- **failure behavior:** Ignore unknown/reserved PCI, malformed SF/FF, unexpected state PDUs per state rule; overflow sends FC.OVFLW; wrong SN/timeouts abort and discard partial data; unrelated IDs are filtered in platform.
- **files:** ["src/ejad_server.c", "src/ejad_server.h"]
- **inputs:** Configured-ID raw CAN frame, DLC, bytes, and single-path transport state.
- **outputs:** Complete exact-length UDS PDU or one padded outgoing ISO-TP frame.

### SWU-C-TRANSPORT-TIMERS · Monotonic Timer Service — detailed unit

Detailed C11 unit design for C-TRANSPORT-TIMERS. This is a host candidate design; behavior-level and independent evidence remains pending.

Kind: `software_unit` · Owner: `seif`

- **algorithm:** Use separate N_Bs and N_Cs deadlines plus a per-frame confirmation deadline. Start N_Bs at FF/last-block-CF L_Data.confirm or received WAIT and cancel it at FC indication. Start N_Cs at the sender-visible CTS indication and restart it after each non-final CF L_Data.confirm; at a block boundary cancel N_Cs and start a fresh N_Bs only at that CF confirmation. Start N_As/N_Ar at raw TX submission and conclude at matching SocketCAN MSG_CONFIRM. Anchor RX N_Cr to CTS confirmation or the preceding CF indication. Anchor subsequent CF requests to prior CF confirmation plus peer STmin. All transport intervals use CLOCK_MONOTONIC; target timing evidence remains pending.
- **failure behavior:** On expiry abort selected transfer, report internal N_Result, clear partial RX; capture-clock evidence is kept separate and target timing remains pending.
- **files:** ["src/ejad_server.c"]
- **inputs:** CLOCK_MONOTONIC nanoseconds and active transfer/session deadlines.
- **outputs:** N_As/N_Ar synchronous I/O error, N_Bs/N_Cr/N_Cs timeout outcomes, S3 expiry.

### SWU-C-UDS-COMMON · Uds Common Dispatcher — detailed unit

Detailed C11 unit design for C-UDS-COMMON. This is a host candidate design; behavior-level and independent evidence remains pending.

Kind: `software_unit` · Owner: `seif`

- **algorithm:** Validate SID and active-session permission, dispatch 10/27/22/31 handlers, centralize '7F SID NRC', and preserve positive-only suppression. Raw receive assembles the full request first; response bytes return to ISO-TP segmentation.
- **failure behavior:** Unknown SID NRC 11; service/session/security/length/control errors map to their approved NRC. Never dispatch a partial transport payload.
- **files:** ["src/ejad_server.c", "src/ejad_server.h"]
- **inputs:** One complete ISO-TP UDS payload and exact length.
- **outputs:** Complete positive/negative UDS PDU or suppressed positive outcome.

### VO-C-BOUNDARY · Boundary Policy And Synthetic-Only Safeguards — unit verification obligation

Pending verification plan for the exact unit candidate; a trace link is not a test result.

Kind: `verification_obligation` · Owner: `seif`

- **acceptance:** The configured independent checker must exercise every named criterion on the frozen candidate and report exact outputs/state. Until that receipt exists, this obligation is open. Compile/link success alone is insufficient.
- **future stage:** swe4
- **method:** SWE.4 unit tests with boundary, malformed-input, state-transition and error-path cases; peer-visible obligations continue to SWE.6.
- **verifies checks:** ["SR-BOUNDARY-CHK-SYS-PROJECT-EXERCISE-BASIS", "SR-BOUNDARY-CHK-SYS-PROJECT-EVIDENCE", "SR-BOUNDARY-CHK-SYS-PROJECT-PROFILE-REVIEW", "SR-BOUNDARY-CHK-SYS-PROJECT-SERVICES", "SR-BOUNDARY-CHK-ALLOC-MODEL-REAL-CONFUSION", "SR-BOUNDARY-CHK-ALLOC-FALSE-COOLING-EVIDENCE", "SR-BOUNDARY-CHK-ALLOC-FALSE-ACCESS-EVIDENCE", "SR-BOUNDARY-CHK-FSR-MODEL-REAL-CONFUSION", "SR-BOUNDARY-CHK-FSR-FALSE-COOLING-EVIDENCE", "SR-BOUNDARY-CHK-FSR-FALSE-ACCESS-EVIDENCE"]

### VO-C-CLIENT · C external-peer boundary declaration — SWE.4 obligation

Verify only that the C candidate declares the Python acceptance peer as external and excludes any Python implementation from C compile/link inputs; this does not execute or pass ACC acceptance.

Kind: `verification_obligation` · Owner: `seif`

- **acceptance:** The candidate build contains the declared external-peer boundary and does not compile or link Python peer implementation. This obligation verifies only the C-side build boundary. It does not run any ACC case; all Python acceptance remains pending under VO-CLIENT-ACCEPTANCE at SWE.6.
- **future stage:** swe4
- **method:** SWE.4 host build and focused unit assertion on the frozen C candidate declaration and compile/link inputs.
- **verifies checks:** ["SR-CLIENT-CHK-SYS-PROJECT-C-BOUNDARY"]

### VO-C-CLOCK · Synthetic Observation Source — unit verification obligation

Pending verification plan for the exact unit candidate; a trace link is not a test result.

Kind: `verification_obligation` · Owner: `seif`

- **acceptance:** The configured independent checker must exercise every named criterion on the frozen candidate and report exact outputs/state. Until that receipt exists, this obligation is open. Compile/link success alone is insufficient.
- **future stage:** swe4
- **method:** SWE.4 unit tests with boundary, malformed-input, state-transition and error-path cases; peer-visible obligations continue to SWE.6.
- **verifies checks:** ["SR-CLOCK-CHK-ALLOC-FALSE-COOLING-EVIDENCE", "SR-CLOCK-CHK-FSR-FALSE-COOLING-EVIDENCE"]

### VO-C-DID · Did Service — unit verification obligation

Pending verification plan for the exact unit candidate; a trace link is not a test result.

Kind: `verification_obligation` · Owner: `seif`

- **acceptance:** The configured independent checker must exercise every named criterion on the frozen candidate and report exact outputs/state. Until that receipt exists, this obligation is open. Compile/link success alone is insufficient.
- **future stage:** swe4
- **method:** SWE.4 unit tests with boundary, malformed-input, state-transition and error-path cases; peer-visible obligations continue to SWE.6.
- **verifies checks:** ["SR-DID-CHK-RDBI-LOCKED", "SR-DID-CHK-RDBI-OVERSIZE", "SR-DID-CHK-RDBI-MIXED-SUPPORTED", "SR-DID-CHK-RDBI-NONE-SUPPORTED", "SR-DID-CHK-SYS-RDBI-REPEATED", "SR-DID-CHK-RDBI-GRAMMAR", "SR-DID-CHK-RDBI-COUNT", "SR-DID-CHK-SYS-RDBI-RESPONSE", "SR-DID-CHK-ALLOC-FALSE-ACCESS-EVIDENCE", "SR-DID-CHK-F1A0-NO-SAMPLE", "SR-DID-CHK-F1A0-VALID-SAMPLE", "SR-DID-CHK-F1A0-INVALID-INCOMPLETE", "SR-DID-CHK-F1A0-INVALID-RANGE", "SR-DID-CHK-RDBI-VALID-REQUEST"]

### VO-C-PLATFORM · Raw Can Platform Adapter — unit verification obligation

Pending verification plan for the exact unit candidate; a trace link is not a test result.

Kind: `verification_obligation` · Owner: `seif`

- **acceptance:** The configured independent checker must exercise every named criterion on the frozen candidate and report exact outputs/state. Until that receipt exists, this obligation is open. Compile/link success alone is insufficient.
- **future stage:** swe4
- **method:** SWE.4 unit tests with boundary, malformed-input, state-transition and error-path cases; peer-visible obligations continue to SWE.6.
- **verifies checks:** ["SR-PLATFORM-CHK-SYS-PROJECT-C11", "SR-PLATFORM-CHK-SYS-PROJECT-CAN", "SR-PLATFORM-CHK-SYS-TP-NORMAL-MAPPING", "SR-PLATFORM-CHK-SYS-TP-PATH-IDENTITY", "SR-PLATFORM-CHK-PADDING-TX", "SR-PLATFORM-CHK-PADDING-RX", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SID", "SR-UDS-COMMON-CHK-UDS-NEGATIVE-SID", "SR-UDS-COMMON-CHK-UDS-UNKNOWN-SID", "SR-UDS-COMMON-CHK-UDS-SID-SESSION", "SR-UDS-COMMON-CHK-UDS-SUB-LENGTH", "SR-UDS-COMMON-CHK-UDS-SUB-UNSUPPORTED", "SR-UDS-COMMON-CHK-UDS-SUB-SESSION", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SENT", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SUPPRESSED", "SR-UDS-COMMON-CHK-UDS-NEGATIVE-NOT-SUPPRESSED", "SR-UDS-COMMON-CHK-SYS-UDS-FUNCTIONAL-CONDITIONAL", "SR-UDS-COMMON-CHK-UDS-PENDING-CURRENT-PROFILE"]

### VO-C-ROUTINE · Memory-Only Routine Service — unit verification obligation

Pending verification plan for the exact unit candidate; a trace link is not a test result.

Kind: `verification_obligation` · Owner: `seif`

- **acceptance:** The configured independent checker must exercise every named criterion on the frozen candidate and report exact outputs/state. Until that receipt exists, this obligation is open. Compile/link success alone is insufficient.
- **future stage:** swe4
- **method:** SWE.4 unit tests with boundary, malformed-input, state-transition and error-path cases; peer-visible obligations continue to SWE.6.
- **verifies checks:** ["SR-ROUTINE-CHK-RC-MINIMUM", "SR-ROUTINE-CHK-RC-UNSUPPORTED-RID", "SR-ROUTINE-CHK-RC-LOCKED", "SR-ROUTINE-CHK-RC-UNSUPPORTED-CONTROL", "SR-ROUTINE-CHK-RC-OPTION-LENGTH", "SR-ROUTINE-CHK-RC-OPTION-RANGE", "SR-ROUTINE-CHK-RC-CONDITION", "SR-ROUTINE-CHK-RC-SEQUENCE", "SR-ROUTINE-CHK-SYS-RC-REQUEST", "SR-ROUTINE-CHK-RC-FAN-RESPONSE", "SR-ROUTINE-CHK-RC-STOP-INACTIVE", "SR-ROUTINE-CHK-RC-RESULT-UNAVAILABLE", "SR-ROUTINE-CHK-RC-RESTART-ACTIVE", "SR-ROUTINE-CHK-RC-START-WINDOW", "SR-ROUTINE-CHK-RC-STOP-WINDOW", "SR-ROUTINE-CHK-ALLOC-FALSE-ACCESS-EVIDENCE", "SR-ROUTINE-CHK-ALLOC-MODEL-REAL-CONFUSION", "SR-ROUTINE-CHK-RC-SUM-START-RESPONSE", "SR-ROUTINE-CHK-RC-SUM-RESULT-RESPONSE", "SR-SESSION-CHK-DSC-UNSUPPORTED-SESSION", "SR-SESSION-CHK-DSC-LENGTH", "SR-SESSION-CHK-DSC-CONDITIONS", "SR-SESSION-CHK-SYS-DSC-REQUEST", "SR-SESSION-CHK-SYS-DSC-RESPONSE", "SR-SESSION-CHK-PERMISSION-10", "SR-SESSION-CHK-PERMISSION-F190", "SR-SESSION-CHK-PERMISSION-F1A0-DEFAULT", "SR-SESSION-CHK-PERMISSION-F1A0-LOCKED", "SR-SESSION-CHK-PERMISSION-F1A0-UNLOCKED", "SR-SESSION-CHK-PERMISSION-27", "SR-SESSION-CHK-DSC-STARTUP", "SR-SESSION-CHK-DSC-DEFAULT-IDLE", "SR-SESSION-CHK-DSC-EXTENDED-EXPIRY", "SR-SESSION-CHK-DSC-SWITCH-SUCCESS", "SR-SESSION-CHK-DSC-SWITCH-REJECT", "SR-SESSION-CHK-DSC-SAME-SESSION", "SR-SESSION-CHK-DSC-TRANSITION-TO-EXT", "SR-SESSION-CHK-DSC-TRANSITION-REENTER", "SR-SESSION-CHK-DSC-TRANSITION-DEFAULT", "SR-SESSION-CHK-PERMISSION-31-DEFAULT", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-LOCKED", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-UNLOCKED", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SID", "SR-UDS-COMMON-CHK-UDS-NEGATIVE-SID", "SR-UDS-COMMON-CHK-UDS-UNKNOWN-SID", "SR-UDS-COMMON-CHK-UDS-SID-SESSION", "SR-UDS-COMMON-CHK-UDS-SUB-LENGTH", "SR-UDS-COMMON-CHK-UDS-SUB-UNSUPPORTED", "SR-UDS-COMMON-CHK-UDS-SUB-SESSION", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SENT", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SUPPRESSED", "SR-UDS-COMMON-CHK-UDS-NEGATIVE-NOT-SUPPRESSED", "SR-UDS-COMMON-CHK-SYS-UDS-FUNCTIONAL-CONDITIONAL", "SR-UDS-COMMON-CHK-UDS-PENDING-CURRENT-PROFILE"]

### VO-C-ROUTINE-RESULTS · Per-RID Routine Result Store — unit verification obligation

Pending verification plan for the exact unit candidate; a trace link is not a test result.

Kind: `verification_obligation` · Owner: `seif`

- **acceptance:** The configured independent checker must exercise every named criterion on the frozen candidate and report exact outputs/state. Until that receipt exists, this obligation is open. Compile/link success alone is insufficient.
- **future stage:** swe4
- **method:** SWE.4 unit tests with boundary, malformed-input, state-transition and error-path cases; peer-visible obligations continue to SWE.6.
- **verifies checks:** ["SR-ROUTINE-CHK-RC-MINIMUM", "SR-ROUTINE-CHK-RC-UNSUPPORTED-RID", "SR-ROUTINE-CHK-RC-LOCKED", "SR-ROUTINE-CHK-RC-UNSUPPORTED-CONTROL", "SR-ROUTINE-CHK-RC-OPTION-LENGTH", "SR-ROUTINE-CHK-RC-OPTION-RANGE", "SR-ROUTINE-CHK-RC-CONDITION", "SR-ROUTINE-CHK-RC-SEQUENCE", "SR-ROUTINE-CHK-SYS-RC-REQUEST", "SR-ROUTINE-CHK-RC-FAN-RESPONSE", "SR-ROUTINE-CHK-RC-STOP-INACTIVE", "SR-ROUTINE-CHK-RC-RESULT-UNAVAILABLE", "SR-ROUTINE-CHK-RC-RESTART-ACTIVE", "SR-ROUTINE-CHK-RC-START-WINDOW", "SR-ROUTINE-CHK-RC-STOP-WINDOW", "SR-ROUTINE-CHK-ALLOC-FALSE-ACCESS-EVIDENCE", "SR-ROUTINE-CHK-ALLOC-MODEL-REAL-CONFUSION", "SR-ROUTINE-CHK-RC-SUM-START-RESPONSE", "SR-ROUTINE-CHK-RC-SUM-RESULT-RESPONSE", "SR-SESSION-CHK-DSC-UNSUPPORTED-SESSION", "SR-SESSION-CHK-DSC-LENGTH", "SR-SESSION-CHK-DSC-CONDITIONS", "SR-SESSION-CHK-SYS-DSC-REQUEST", "SR-SESSION-CHK-SYS-DSC-RESPONSE", "SR-SESSION-CHK-PERMISSION-10", "SR-SESSION-CHK-PERMISSION-F190", "SR-SESSION-CHK-PERMISSION-F1A0-DEFAULT", "SR-SESSION-CHK-PERMISSION-F1A0-LOCKED", "SR-SESSION-CHK-PERMISSION-F1A0-UNLOCKED", "SR-SESSION-CHK-PERMISSION-27", "SR-SESSION-CHK-DSC-STARTUP", "SR-SESSION-CHK-DSC-DEFAULT-IDLE", "SR-SESSION-CHK-DSC-EXTENDED-EXPIRY", "SR-SESSION-CHK-DSC-SWITCH-SUCCESS", "SR-SESSION-CHK-DSC-SWITCH-REJECT", "SR-SESSION-CHK-DSC-SAME-SESSION", "SR-SESSION-CHK-DSC-TRANSITION-TO-EXT", "SR-SESSION-CHK-DSC-TRANSITION-REENTER", "SR-SESSION-CHK-DSC-TRANSITION-DEFAULT", "SR-SESSION-CHK-PERMISSION-31-DEFAULT", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-LOCKED", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-UNLOCKED"]

### VO-C-SECURITY · Demonstration Security Manager — unit verification obligation

Pending verification plan for the exact unit candidate; a trace link is not a test result.

Kind: `verification_obligation` · Owner: `seif`

- **acceptance:** The configured independent checker must exercise every named criterion on the frozen candidate and report exact outputs/state. Until that receipt exists, this obligation is open. Compile/link success alone is insufficient.
- **future stage:** swe4
- **method:** SWE.4 unit tests with boundary, malformed-input, state-transition and error-path cases; peer-visible obligations continue to SWE.6.
- **verifies checks:** ["SR-SECURITY-CHK-SA-LOCKED-SECURED", "SR-SECURITY-CHK-SA-LOCKED-UNSECURED", "SR-SECURITY-CHK-SYS-SA-DELAY-RESET", "SR-SECURITY-CHK-SA-PENDING-WRONG-TYPE", "SR-SECURITY-CHK-SA-MALFORMED-KEY", "SR-SECURITY-CHK-SA-SEED-CONDITION", "SR-SECURITY-CHK-SA-SEED-DURING-LOCKOUT", "SR-SECURITY-CHK-SA-WRONG-KEY-BELOW-THRESHOLD", "SR-SECURITY-CHK-SA-WRONG-KEY-THRESHOLD", "SR-SECURITY-CHK-SA-SEED-RESPONSE", "SR-SECURITY-CHK-SA-SEED-UNLOCKED", "SR-SECURITY-CHK-SA-KEY-WITHOUT-SEED", "SR-SECURITY-CHK-SA-VALID-KEY", "SR-SECURITY-CHK-SA-FAILED-OTHER-LEVEL", "SR-SECURITY-CHK-SA-SEED-EXTRA-DATA", "SR-SECURITY-CHK-SA-UNSUPPORTED-TYPE", "SR-SESSION-CHK-DSC-UNSUPPORTED-SESSION", "SR-SESSION-CHK-DSC-LENGTH", "SR-SESSION-CHK-DSC-CONDITIONS", "SR-SESSION-CHK-SYS-DSC-REQUEST", "SR-SESSION-CHK-SYS-DSC-RESPONSE", "SR-SESSION-CHK-PERMISSION-10", "SR-SESSION-CHK-PERMISSION-F190", "SR-SESSION-CHK-PERMISSION-F1A0-DEFAULT", "SR-SESSION-CHK-PERMISSION-F1A0-LOCKED", "SR-SESSION-CHK-PERMISSION-F1A0-UNLOCKED", "SR-SESSION-CHK-PERMISSION-27", "SR-SESSION-CHK-DSC-STARTUP", "SR-SESSION-CHK-DSC-DEFAULT-IDLE", "SR-SESSION-CHK-DSC-EXTENDED-EXPIRY", "SR-SESSION-CHK-DSC-SWITCH-SUCCESS", "SR-SESSION-CHK-DSC-SWITCH-REJECT", "SR-SESSION-CHK-DSC-SAME-SESSION", "SR-SESSION-CHK-DSC-TRANSITION-TO-EXT", "SR-SESSION-CHK-DSC-TRANSITION-REENTER", "SR-SESSION-CHK-DSC-TRANSITION-DEFAULT", "SR-SESSION-CHK-PERMISSION-31-DEFAULT", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-LOCKED", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-UNLOCKED"]

### VO-C-SESSION · Session Manager — unit verification obligation

Pending verification plan for the exact unit candidate; a trace link is not a test result.

Kind: `verification_obligation` · Owner: `seif`

- **acceptance:** The configured independent checker must exercise every named criterion on the frozen candidate and report exact outputs/state. Until that receipt exists, this obligation is open. Compile/link success alone is insufficient.
- **future stage:** swe4
- **method:** SWE.4 unit tests with boundary, malformed-input, state-transition and error-path cases; peer-visible obligations continue to SWE.6.
- **verifies checks:** ["SR-SESSION-CHK-DSC-UNSUPPORTED-SESSION", "SR-SESSION-CHK-DSC-LENGTH", "SR-SESSION-CHK-DSC-CONDITIONS", "SR-SESSION-CHK-SYS-DSC-REQUEST", "SR-SESSION-CHK-SYS-DSC-RESPONSE", "SR-SESSION-CHK-PERMISSION-10", "SR-SESSION-CHK-PERMISSION-F190", "SR-SESSION-CHK-PERMISSION-F1A0-DEFAULT", "SR-SESSION-CHK-PERMISSION-F1A0-LOCKED", "SR-SESSION-CHK-PERMISSION-F1A0-UNLOCKED", "SR-SESSION-CHK-PERMISSION-27", "SR-SESSION-CHK-DSC-STARTUP", "SR-SESSION-CHK-DSC-DEFAULT-IDLE", "SR-SESSION-CHK-DSC-EXTENDED-EXPIRY", "SR-SESSION-CHK-DSC-SWITCH-SUCCESS", "SR-SESSION-CHK-DSC-SWITCH-REJECT", "SR-SESSION-CHK-DSC-SAME-SESSION", "SR-SESSION-CHK-DSC-TRANSITION-TO-EXT", "SR-SESSION-CHK-DSC-TRANSITION-REENTER", "SR-SESSION-CHK-DSC-TRANSITION-DEFAULT", "SR-SESSION-CHK-PERMISSION-31-DEFAULT", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-LOCKED", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-UNLOCKED"]

### VO-C-TRANSPORT-FLOW · Iso-Tp Flow-Control Engine — unit verification obligation

Pending verification plan for the exact unit candidate; a trace link is not a test result.

Kind: `verification_obligation` · Owner: `seif`

- **acceptance:** The configured SWE.4 unit suite verifies the exact sender and receiver FC behaviors, including requirements-derived receiver WAIT count/exhaustion, valid/reserved STmin outcomes, timers, and state transitions on the frozen candidate. Target timing and external peer-visible behavior remain pending for SWE.6.
- **future stage:** swe4
- **method:** SWE.4 unit tests with boundary, malformed-input, state-transition and error-path cases; peer-visible obligations continue to SWE.6.
- **verifies checks:** ["SR-TRANSPORT-FLOW-CHK-FC-SENDER-CTS", "SR-TRANSPORT-FLOW-CHK-FC-RECEIVER-CTS", "SR-TRANSPORT-FLOW-CHK-FC-SENDER-OVERFLOW", "SR-TRANSPORT-FLOW-CHK-FC-RECEIVER-OVERFLOW", "SR-TRANSPORT-FLOW-CHK-SYS-TP-FC-PARAMETER-POLICY", "SR-TRANSPORT-FLOW-CHK-SYS-TP-FC-WAIT", "SR-TRANSPORT-FLOW-CHK-SYS-TP-FS-ERROR", "SR-TRANSPORT-FLOW-CHK-SYS-TP-STMIN", "SR-TRANSPORT-FLOW-CHK-SYS-TP-STMIN-RESERVED", "SR-TRANSPORT-FLOW-CHK-SYS-TP-NWFTMAX", "SR-TRANSPORT-FLOW-CHK-SYS-TP-WAIT-OVERRUN", "SR-TRANSPORT-FLOW-CHK-SYS-TP-UNEXPECTED-IDLE", "SR-TRANSPORT-FLOW-CHK-SYS-TP-UNEXPECTED-RX", "SR-TRANSPORT-FLOW-CHK-SYS-TP-UNEXPECTED-TX", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SID", "SR-UDS-COMMON-CHK-UDS-NEGATIVE-SID", "SR-UDS-COMMON-CHK-UDS-UNKNOWN-SID", "SR-UDS-COMMON-CHK-UDS-SID-SESSION", "SR-UDS-COMMON-CHK-UDS-SUB-LENGTH", "SR-UDS-COMMON-CHK-UDS-SUB-UNSUPPORTED", "SR-UDS-COMMON-CHK-UDS-SUB-SESSION", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SENT", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SUPPRESSED", "SR-UDS-COMMON-CHK-UDS-NEGATIVE-NOT-SUPPRESSED", "SR-UDS-COMMON-CHK-SYS-UDS-FUNCTIONAL-CONDITIONAL", "SR-UDS-COMMON-CHK-UDS-PENDING-CURRENT-PROFILE"]

### VO-C-TRANSPORT-MESSAGE · Iso-Tp Message Engine — unit verification obligation

Pending verification plan for the exact unit candidate; a trace link is not a test result.

Kind: `verification_obligation` · Owner: `seif`

- **acceptance:** The configured independent checker must exercise every named criterion on the frozen candidate and report exact outputs/state. Until that receipt exists, this obligation is open. Compile/link success alone is insufficient.
- **future stage:** swe4
- **method:** SWE.4 unit tests with boundary, malformed-input, state-transition and error-path cases; peer-visible obligations continue to SWE.6.
- **verifies checks:** ["SR-TRANSPORT-MESSAGE-CHK-SYS-TP-MESSAGE", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-PCI", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-SF", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-SF-ERROR", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-FF-ENCODING", "SR-TRANSPORT-MESSAGE-CHK-FF-INVALID-LENGTH", "SR-TRANSPORT-MESSAGE-CHK-FF-OVERSIZE", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-RXDL", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-CF", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-SN-ERROR", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SID", "SR-UDS-COMMON-CHK-UDS-NEGATIVE-SID", "SR-UDS-COMMON-CHK-UDS-UNKNOWN-SID", "SR-UDS-COMMON-CHK-UDS-SID-SESSION", "SR-UDS-COMMON-CHK-UDS-SUB-LENGTH", "SR-UDS-COMMON-CHK-UDS-SUB-UNSUPPORTED", "SR-UDS-COMMON-CHK-UDS-SUB-SESSION", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SENT", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SUPPRESSED", "SR-UDS-COMMON-CHK-UDS-NEGATIVE-NOT-SUPPRESSED", "SR-UDS-COMMON-CHK-SYS-UDS-FUNCTIONAL-CONDITIONAL", "SR-UDS-COMMON-CHK-UDS-PENDING-CURRENT-PROFILE"]

### VO-C-TRANSPORT-TIMERS · Monotonic Timer Service — unit verification obligation

Pending verification plan for the exact unit candidate; a trace link is not a test result.

Kind: `verification_obligation` · Owner: `seif`

- **acceptance:** The configured independent checker must exercise every named criterion on the frozen candidate and report exact outputs/state. Until that receipt exists, this obligation is open. Compile/link success alone is insufficient.
- **future stage:** swe4
- **method:** SWE.4 unit tests with boundary, malformed-input, state-transition and error-path cases; peer-visible obligations continue to SWE.6.
- **verifies checks:** ["SR-TRANSPORT-TIMERS-CHK-NBR-NAR-PERFORMANCE", "SR-TRANSPORT-TIMERS-CHK-NCS-NAS-PERFORMANCE", "SR-TRANSPORT-TIMERS-CHK-N-AS", "SR-TRANSPORT-TIMERS-CHK-N-AR", "SR-TRANSPORT-TIMERS-CHK-N-BS", "SR-TRANSPORT-TIMERS-CHK-N-CR", "SR-TRANSPORT-TIMERS-CHK-RESULT-PRIORITY-REACHABILITY"]

### VO-C-UDS-COMMON · Uds Common Dispatcher — unit verification obligation

Pending verification plan for the exact unit candidate; a trace link is not a test result.

Kind: `verification_obligation` · Owner: `seif`

- **acceptance:** The configured independent checker must exercise every named criterion on the frozen candidate and report exact outputs/state. Until that receipt exists, this obligation is open. Compile/link success alone is insufficient.
- **future stage:** swe4
- **method:** SWE.4 unit tests with boundary, malformed-input, state-transition and error-path cases; peer-visible obligations continue to SWE.6.
- **verifies checks:** ["SR-BOUNDARY-CHK-SYS-PROJECT-EXERCISE-BASIS", "SR-BOUNDARY-CHK-SYS-PROJECT-EVIDENCE", "SR-BOUNDARY-CHK-SYS-PROJECT-PROFILE-REVIEW", "SR-BOUNDARY-CHK-SYS-PROJECT-SERVICES", "SR-BOUNDARY-CHK-ALLOC-MODEL-REAL-CONFUSION", "SR-BOUNDARY-CHK-ALLOC-FALSE-COOLING-EVIDENCE", "SR-BOUNDARY-CHK-ALLOC-FALSE-ACCESS-EVIDENCE", "SR-BOUNDARY-CHK-FSR-MODEL-REAL-CONFUSION", "SR-BOUNDARY-CHK-FSR-FALSE-COOLING-EVIDENCE", "SR-BOUNDARY-CHK-FSR-FALSE-ACCESS-EVIDENCE", "SR-CLOCK-CHK-ALLOC-FALSE-COOLING-EVIDENCE", "SR-CLOCK-CHK-FSR-FALSE-COOLING-EVIDENCE", "SR-DID-CHK-RDBI-LOCKED", "SR-DID-CHK-RDBI-OVERSIZE", "SR-DID-CHK-RDBI-MIXED-SUPPORTED", "SR-DID-CHK-RDBI-NONE-SUPPORTED", "SR-DID-CHK-SYS-RDBI-REPEATED", "SR-DID-CHK-RDBI-GRAMMAR", "SR-DID-CHK-RDBI-COUNT", "SR-DID-CHK-SYS-RDBI-RESPONSE", "SR-DID-CHK-ALLOC-FALSE-ACCESS-EVIDENCE", "SR-DID-CHK-F1A0-NO-SAMPLE", "SR-DID-CHK-F1A0-VALID-SAMPLE", "SR-DID-CHK-F1A0-INVALID-INCOMPLETE", "SR-DID-CHK-F1A0-INVALID-RANGE", "SR-DID-CHK-RDBI-VALID-REQUEST", "SR-PLATFORM-CHK-SYS-PROJECT-C11", "SR-PLATFORM-CHK-SYS-PROJECT-CAN", "SR-PLATFORM-CHK-SYS-TP-NORMAL-MAPPING", "SR-PLATFORM-CHK-SYS-TP-PATH-IDENTITY", "SR-PLATFORM-CHK-PADDING-TX", "SR-PLATFORM-CHK-PADDING-RX", "SR-ROUTINE-CHK-RC-MINIMUM", "SR-ROUTINE-CHK-RC-UNSUPPORTED-RID", "SR-ROUTINE-CHK-RC-LOCKED", "SR-ROUTINE-CHK-RC-UNSUPPORTED-CONTROL", "SR-ROUTINE-CHK-RC-OPTION-LENGTH", "SR-ROUTINE-CHK-RC-OPTION-RANGE", "SR-ROUTINE-CHK-RC-CONDITION", "SR-ROUTINE-CHK-RC-SEQUENCE", "SR-ROUTINE-CHK-SYS-RC-REQUEST", "SR-ROUTINE-CHK-RC-FAN-RESPONSE", "SR-ROUTINE-CHK-RC-STOP-INACTIVE", "SR-ROUTINE-CHK-RC-RESULT-UNAVAILABLE", "SR-ROUTINE-CHK-RC-RESTART-ACTIVE", "SR-ROUTINE-CHK-RC-START-WINDOW", "SR-ROUTINE-CHK-RC-STOP-WINDOW", "SR-ROUTINE-CHK-ALLOC-FALSE-ACCESS-EVIDENCE", "SR-ROUTINE-CHK-ALLOC-MODEL-REAL-CONFUSION", "SR-ROUTINE-CHK-RC-SUM-START-RESPONSE", "SR-ROUTINE-CHK-RC-SUM-RESULT-RESPONSE", "SR-SECURITY-CHK-SA-LOCKED-SECURED", "SR-SECURITY-CHK-SA-LOCKED-UNSECURED", "SR-SECURITY-CHK-SYS-SA-DELAY-RESET", "SR-SECURITY-CHK-SA-PENDING-WRONG-TYPE", "SR-SECURITY-CHK-SA-MALFORMED-KEY", "SR-SECURITY-CHK-SA-SEED-CONDITION", "SR-SECURITY-CHK-SA-SEED-DURING-LOCKOUT", "SR-SECURITY-CHK-SA-WRONG-KEY-BELOW-THRESHOLD", "SR-SECURITY-CHK-SA-WRONG-KEY-THRESHOLD", "SR-SECURITY-CHK-SA-SEED-RESPONSE", "SR-SECURITY-CHK-SA-SEED-UNLOCKED", "SR-SECURITY-CHK-SA-KEY-WITHOUT-SEED", "SR-SECURITY-CHK-SA-VALID-KEY", "SR-SECURITY-CHK-SA-FAILED-OTHER-LEVEL", "SR-SECURITY-CHK-SA-SEED-EXTRA-DATA", "SR-SECURITY-CHK-SA-UNSUPPORTED-TYPE", "SR-SESSION-CHK-DSC-UNSUPPORTED-SESSION", "SR-SESSION-CHK-DSC-LENGTH", "SR-SESSION-CHK-DSC-CONDITIONS", "SR-SESSION-CHK-SYS-DSC-REQUEST", "SR-SESSION-CHK-SYS-DSC-RESPONSE", "SR-SESSION-CHK-PERMISSION-10", "SR-SESSION-CHK-PERMISSION-F190", "SR-SESSION-CHK-PERMISSION-F1A0-DEFAULT", "SR-SESSION-CHK-PERMISSION-F1A0-LOCKED", "SR-SESSION-CHK-PERMISSION-F1A0-UNLOCKED", "SR-SESSION-CHK-PERMISSION-27", "SR-SESSION-CHK-DSC-STARTUP", "SR-SESSION-CHK-DSC-DEFAULT-IDLE", "SR-SESSION-CHK-DSC-EXTENDED-EXPIRY", "SR-SESSION-CHK-DSC-SWITCH-SUCCESS", "SR-SESSION-CHK-DSC-SWITCH-REJECT", "SR-SESSION-CHK-DSC-SAME-SESSION", "SR-SESSION-CHK-DSC-TRANSITION-TO-EXT", "SR-SESSION-CHK-DSC-TRANSITION-REENTER", "SR-SESSION-CHK-DSC-TRANSITION-DEFAULT", "SR-SESSION-CHK-PERMISSION-31-DEFAULT", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-LOCKED", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-UNLOCKED", "SR-TRANSPORT-FLOW-CHK-FC-SENDER-CTS", "SR-TRANSPORT-FLOW-CHK-FC-RECEIVER-CTS", "SR-TRANSPORT-FLOW-CHK-FC-SENDER-OVERFLOW", "SR-TRANSPORT-FLOW-CHK-FC-RECEIVER-OVERFLOW", "SR-TRANSPORT-FLOW-CHK-SYS-TP-FC-PARAMETER-POLICY", "SR-TRANSPORT-FLOW-CHK-SYS-TP-FC-WAIT", "SR-TRANSPORT-FLOW-CHK-SYS-TP-FS-ERROR", "SR-TRANSPORT-FLOW-CHK-SYS-TP-STMIN", "SR-TRANSPORT-FLOW-CHK-SYS-TP-STMIN-RESERVED", "SR-TRANSPORT-FLOW-CHK-SYS-TP-NWFTMAX", "SR-TRANSPORT-FLOW-CHK-SYS-TP-WAIT-OVERRUN", "SR-TRANSPORT-FLOW-CHK-SYS-TP-UNEXPECTED-IDLE", "SR-TRANSPORT-FLOW-CHK-SYS-TP-UNEXPECTED-RX", "SR-TRANSPORT-FLOW-CHK-SYS-TP-UNEXPECTED-TX", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-MESSAGE", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-PCI", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-SF", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-SF-ERROR", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-FF-ENCODING", "SR-TRANSPORT-MESSAGE-CHK-FF-INVALID-LENGTH", "SR-TRANSPORT-MESSAGE-CHK-FF-OVERSIZE", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-RXDL", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-CF", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-SN-ERROR", "SR-TRANSPORT-TIMERS-CHK-NBR-NAR-PERFORMANCE", "SR-TRANSPORT-TIMERS-CHK-NCS-NAS-PERFORMANCE", "SR-TRANSPORT-TIMERS-CHK-N-AS", "SR-TRANSPORT-TIMERS-CHK-N-AR", "SR-TRANSPORT-TIMERS-CHK-N-BS", "SR-TRANSPORT-TIMERS-CHK-N-CR", "SR-TRANSPORT-TIMERS-CHK-RESULT-PRIORITY-REACHABILITY", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SID", "SR-UDS-COMMON-CHK-UDS-NEGATIVE-SID", "SR-UDS-COMMON-CHK-UDS-UNKNOWN-SID", "SR-UDS-COMMON-CHK-UDS-SID-SESSION", "SR-UDS-COMMON-CHK-UDS-SUB-LENGTH", "SR-UDS-COMMON-CHK-UDS-SUB-UNSUPPORTED", "SR-UDS-COMMON-CHK-UDS-SUB-SESSION", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SENT", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SUPPRESSED", "SR-UDS-COMMON-CHK-UDS-NEGATIVE-NOT-SUPPRESSED", "SR-UDS-COMMON-CHK-SYS-UDS-FUNCTIONAL-CONDITIONAL", "SR-UDS-COMMON-CHK-UDS-PENDING-CURRENT-PROFILE"]

### VO-CLIENT-ACCEPTANCE · Independent Python peer acceptance — SWE.6 obligation

The separate Python peer executes the ten named acceptance cases on a frozen candidate; the peer and every result stay external and pending until actual engineer-supplied evidence is reviewed.

Kind: `verification_obligation` · Owner: `seif`

- **acceptance:** Run ACC-UDS-POSITIVE, ACC-UDS-NEGATIVE, ACC-SESSION, ACC-SECURITY-KEY, ACC-SECURITY-DELAY, ACC-ISOTP-MULTIFRAME, ACC-ISOTP-FC, ACC-ISOTP-SEQUENCE, ACC-ISOTP-MALFORMED, and ACC-ISOTP-TIMEOUT. Record candidate/executable/configuration identities, raw request/response bytes, fixture/test hashes, versions, case IDs, observed times and uncertainty. All remain pending; no PASS until actual engineer-supplied evidence is separately reviewed.
- **future stage:** swe6
- **method:** Independent, separately pinned Python peer with raw-CAN capture/injection and reviewed frozen fixtures at SWE.6.

### VO-IF-SYNTHETIC-OBSERVATION · Synthetic observation input — acceptance obligation

Verify the sole approved interface input and its observable F1A0 behavior on the exact candidate.

Kind: `verification_obligation` · Owner: `seif`

- **acceptance:** For usable input, return a 14-byte response containing the valid 11-byte record and keep bits 2/3 clear with age FFFF. For absent input return exactly '62 F1 A0 01 80 00 00 00 00 00 00 00 FF FF'. For present incomplete/reserved/out-of-range input discard all values and return exactly '62 F1 A0 01 81 00 00 00 00 00 00 00 FF FF'. Any acceptance result requires a configured independent checker naming this obligation.
- **future stage:** swe6
- **interface input:** {"input": "synthetic_observation", "requirement": "SR-CLOCK"}
- **method:** Independent SWE.6 peer cases plus unit boundary tests; inspect response bytes and candidate identity.
- **verifies checks:** ["SR-CLOCK-CHK-ALLOC-FALSE-COOLING-EVIDENCE", "SR-CLOCK-CHK-FSR-FALSE-COOLING-EVIDENCE"]

### VO-PEER-ACCEPTANCE · Independent Python peer acceptance obligation

All peer acceptance cases remain pending until an independent candidate-bound receipt is supplied.

Kind: `verification_obligation` · Owner: `seif`

- **acceptance:** Each named ACC case must pass against the exact frozen candidate and profile. A compile/link checkpoint or author probe is not independent acceptance. All environmental, target timing and fixture limitations remain assigned and visible.
- **acceptance conditions:** ["ACC-UDS-POSITIVE", "ACC-UDS-NEGATIVE", "ACC-SESSION", "ACC-SECURITY-KEY", "ACC-SECURITY-DELAY", "ACC-ISOTP-MULTIFRAME", "ACC-ISOTP-FC", "ACC-ISOTP-SEQUENCE", "ACC-ISOTP-MALFORMED", "ACC-ISOTP-TIMEOUT"]
- **future stage:** swe6
- **method:** Independent Python acceptance peer on the configured raw-CAN bench; compare raw bytes, state and timing with uncertainty and exact candidate identity.

## Traceability

| Record | Relation | Target | Source evidence IDs |
|---|---|---|---|
| SWU-C-BOUNDARY | implements | C-BOUNDARY |  |
| SWU-C-BOUNDARY | implements | IF-BOUNDARY |  |
| SWU-C-BOUNDARY | implements | B-BOUNDARY |  |
| SWU-C-BOUNDARY | implements | SR-BOUNDARY |  |
| SWU-C-BOUNDARY | constrained_by | ALLOC-FALSE-ACCESS-EVIDENCE |  |
| SWU-C-BOUNDARY | constrained_by | ALLOC-FALSE-COOLING-EVIDENCE |  |
| SWU-C-BOUNDARY | constrained_by | ALLOC-MODEL-REAL-CONFUSION |  |
| SWU-C-BOUNDARY | constrained_by | ALLOC-COOL-ROAD |  |
| SWU-C-BOUNDARY | constrained_by | ALLOC-COOL-THERMAL |  |
| SWU-C-BOUNDARY | constrained_by | ALLOC-UNINTENDED-MOTION |  |
| SWU-C-BOUNDARY | implements | TASK-BASE |  |
| SWU-C-BOUNDARY | implements | TASK-DATA |  |
| SWU-C-CLIENT | implements | C-CLIENT |  |
| SWU-C-CLIENT | implements | IF-CLIENT |  |
| SWU-C-CLIENT | implements | B-CLIENT |  |
| SWU-C-CLIENT | implements | TASK-BASE |  |
| SWU-C-CLOCK | implements | C-CLOCK |  |
| SWU-C-CLOCK | implements | IF-CLOCK |  |
| SWU-C-CLOCK | implements | IF-SYNTHETIC-OBSERVATION |  |
| SWU-C-CLOCK | implements | B-CLOCK |  |
| SWU-C-CLOCK | implements | SR-CLOCK |  |
| SWU-C-CLOCK | constrained_by | ALLOC-FALSE-ACCESS-EVIDENCE |  |
| SWU-C-CLOCK | constrained_by | ALLOC-FALSE-COOLING-EVIDENCE |  |
| SWU-C-CLOCK | constrained_by | ALLOC-MODEL-REAL-CONFUSION |  |
| SWU-C-CLOCK | implements | TASK-DATA |  |
| SWU-C-DID | implements | C-DID |  |
| SWU-C-DID | implements | IF-DID |  |
| SWU-C-DID | implements | B-DID |  |
| SWU-C-DID | implements | SR-DID |  |
| SWU-C-DID | constrained_by | ALLOC-FALSE-ACCESS-EVIDENCE |  |
| SWU-C-DID | constrained_by | ALLOC-FALSE-COOLING-EVIDENCE |  |
| SWU-C-DID | constrained_by | ALLOC-MODEL-REAL-CONFUSION |  |
| SWU-C-DID | implements | BUD-TRANSPORT-MESSAGE |  |
| SWU-C-DID | implements | TASK-DATA |  |
| SWU-C-PLATFORM | implements | C-PLATFORM |  |
| SWU-C-PLATFORM | implements | IF-PLATFORM |  |
| SWU-C-PLATFORM | implements | B-CLIENT |  |
| SWU-C-PLATFORM | implements | B-PLATFORM |  |
| SWU-C-PLATFORM | implements | B-UDS-COMMON |  |
| SWU-C-PLATFORM | implements | SR-PLATFORM |  |
| SWU-C-PLATFORM | implements | BUD-PLATFORM |  |
| SWU-C-PLATFORM | implements | TASK-BASE |  |
| SWU-C-ROUTINE | implements | C-ROUTINE |  |
| SWU-C-ROUTINE | implements | IF-ROUTINE |  |
| SWU-C-ROUTINE | implements | IF-ROUTINE-RESULTS |  |
| SWU-C-ROUTINE | implements | B-ROUTINE |  |
| SWU-C-ROUTINE | implements | B-ROUTINE-RESULTS |  |
| SWU-C-ROUTINE | implements | B-SESSION |  |
| SWU-C-ROUTINE | implements | B-UDS-COMMON |  |
| SWU-C-ROUTINE | implements | SR-ROUTINE |  |
| SWU-C-ROUTINE | constrained_by | ALLOC-FALSE-ACCESS-EVIDENCE |  |
| SWU-C-ROUTINE | constrained_by | ALLOC-FALSE-COOLING-EVIDENCE |  |
| SWU-C-ROUTINE | constrained_by | ALLOC-MODEL-REAL-CONFUSION |  |
| SWU-C-ROUTINE | implements | TASK-DATA |  |
| SWU-C-ROUTINE-RESULTS | implements | C-ROUTINE-RESULTS |  |
| SWU-C-ROUTINE-RESULTS | implements | IF-ROUTINE |  |
| SWU-C-ROUTINE-RESULTS | implements | IF-ROUTINE-RESULTS |  |
| SWU-C-ROUTINE-RESULTS | implements | IF-SESSION |  |
| SWU-C-ROUTINE-RESULTS | implements | B-ROUTINE |  |
| SWU-C-ROUTINE-RESULTS | implements | B-ROUTINE-RESULTS |  |
| SWU-C-ROUTINE-RESULTS | implements | B-SESSION |  |
| SWU-C-ROUTINE-RESULTS | implements | SR-ROUTINE |  |
| SWU-C-ROUTINE-RESULTS | implements | TASK-DATA |  |
| SWU-C-SECURITY | implements | C-SECURITY |  |
| SWU-C-SECURITY | implements | IF-SECURITY |  |
| SWU-C-SECURITY | implements | B-SECURITY |  |
| SWU-C-SECURITY | implements | B-SESSION |  |
| SWU-C-SECURITY | implements | SR-SECURITY |  |
| SWU-C-SECURITY | implements | BUD-SECURITY |  |
| SWU-C-SECURITY | implements | TASK-UDS |  |
| SWU-C-SESSION | implements | C-SESSION |  |
| SWU-C-SESSION | implements | IF-SESSION |  |
| SWU-C-SESSION | implements | B-SESSION |  |
| SWU-C-SESSION | implements | SR-SESSION |  |
| SWU-C-SESSION | implements | BUD-SESSION |  |
| SWU-C-SESSION | implements | TASK-UDS |  |
| SWU-C-SYNTHETIC-SOURCE | implements | C-SYNTHETIC-SOURCE |  |
| SWU-C-SYNTHETIC-SOURCE | implements | IF-SYNTHETIC-OBSERVATION |  |
| SWU-C-SYNTHETIC-SOURCE | implements | SR-CLOCK |  |
| SWU-C-SYNTHETIC-SOURCE | constrained_by | ALLOC-FALSE-COOLING-EVIDENCE |  |
| SWU-C-SYNTHETIC-SOURCE | constrained_by | ALLOC-MODEL-REAL-CONFUSION |  |
| SWU-C-SYNTHETIC-SOURCE | implements | TASK-DATA |  |
| SWU-C-TRANSPORT-FLOW | implements | C-TRANSPORT-FLOW |  |
| SWU-C-TRANSPORT-FLOW | implements | IF-TRANSPORT-FLOW |  |
| SWU-C-TRANSPORT-FLOW | implements | B-TRANSPORT-FLOW |  |
| SWU-C-TRANSPORT-FLOW | implements | B-UDS-COMMON |  |
| SWU-C-TRANSPORT-FLOW | implements | SR-TRANSPORT-FLOW |  |
| SWU-C-TRANSPORT-FLOW | implements | BUD-TRANSPORT-FLOW |  |
| SWU-C-TRANSPORT-FLOW | implements | TASK-TP |  |
| SWU-C-TRANSPORT-MESSAGE | implements | C-TRANSPORT-MESSAGE |  |
| SWU-C-TRANSPORT-MESSAGE | implements | IF-TRANSPORT-MESSAGE |  |
| SWU-C-TRANSPORT-MESSAGE | implements | B-TRANSPORT-MESSAGE |  |
| SWU-C-TRANSPORT-MESSAGE | implements | B-UDS-COMMON |  |
| SWU-C-TRANSPORT-MESSAGE | implements | SR-TRANSPORT-MESSAGE |  |
| SWU-C-TRANSPORT-MESSAGE | implements | BUD-TRANSPORT-MESSAGE |  |
| SWU-C-TRANSPORT-MESSAGE | implements | TASK-TP |  |
| SWU-C-TRANSPORT-TIMERS | implements | C-TRANSPORT-TIMERS |  |
| SWU-C-TRANSPORT-TIMERS | implements | IF-TRANSPORT-TIMERS |  |
| SWU-C-TRANSPORT-TIMERS | implements | B-TRANSPORT-TIMERS |  |
| SWU-C-TRANSPORT-TIMERS | implements | SR-TRANSPORT-TIMERS |  |
| SWU-C-TRANSPORT-TIMERS | implements | BUD-TRANSPORT-TIMERS |  |
| SWU-C-TRANSPORT-TIMERS | implements | TASK-TP |  |
| SWU-C-UDS-COMMON | implements | C-UDS-COMMON |  |
| SWU-C-UDS-COMMON | implements | IF-UDS-COMMON |  |
| SWU-C-UDS-COMMON | implements | B-BOUNDARY |  |
| SWU-C-UDS-COMMON | implements | B-CLIENT |  |
| SWU-C-UDS-COMMON | implements | B-CLOCK |  |
| SWU-C-UDS-COMMON | implements | B-DID |  |
| SWU-C-UDS-COMMON | implements | B-PLATFORM |  |
| SWU-C-UDS-COMMON | implements | B-ROUTINE |  |
| SWU-C-UDS-COMMON | implements | B-SECURITY |  |
| SWU-C-UDS-COMMON | implements | B-SESSION |  |
| SWU-C-UDS-COMMON | implements | B-TRANSPORT-FLOW |  |
| SWU-C-UDS-COMMON | implements | B-TRANSPORT-MESSAGE |  |
| SWU-C-UDS-COMMON | implements | B-TRANSPORT-TIMERS |  |
| SWU-C-UDS-COMMON | implements | B-UDS-COMMON |  |
| SWU-C-UDS-COMMON | implements | SR-UDS-COMMON |  |
| SWU-C-UDS-COMMON | implements | BUD-UDS-COMMON |  |
| SWU-C-UDS-COMMON | implements | TASK-UDS |  |
| VO-C-BOUNDARY | verifies | SWU-C-BOUNDARY |  |
| VO-C-BOUNDARY | verifies | SR-BOUNDARY |  |
| VO-C-BOUNDARY | verifies | B-BOUNDARY |  |
| VO-C-BOUNDARY | verifies | C-BOUNDARY |  |
| VO-C-BOUNDARY | verifies | IF-BOUNDARY |  |
| VO-C-BOUNDARY | verifies | ALLOC-FALSE-ACCESS-EVIDENCE |  |
| VO-C-BOUNDARY | verifies | ALLOC-FALSE-COOLING-EVIDENCE |  |
| VO-C-BOUNDARY | verifies | ALLOC-MODEL-REAL-CONFUSION |  |
| VO-C-BOUNDARY | verifies | C-UDS-COMMON |  |
| VO-C-BOUNDARY | verifies | SWU-C-UDS-COMMON |  |
| VO-C-BOUNDARY | verifies | ALLOC-COOL-ROAD |  |
| VO-C-BOUNDARY | verifies | ALLOC-COOL-THERMAL |  |
| VO-C-BOUNDARY | verifies | ALLOC-UNINTENDED-MOTION |  |
| VO-C-CLIENT | verifies | SWU-C-CLIENT |  |
| VO-C-CLIENT | verifies | SR-CLIENT |  |
| VO-C-CLIENT | verifies | B-CLIENT |  |
| VO-C-CLIENT | verifies | C-CLIENT |  |
| VO-C-CLIENT | verifies | IF-CLIENT |  |
| VO-C-CLOCK | verifies | SWU-C-CLOCK |  |
| VO-C-CLOCK | verifies | SR-CLOCK |  |
| VO-C-CLOCK | verifies | B-CLOCK |  |
| VO-C-CLOCK | verifies | C-CLOCK |  |
| VO-C-CLOCK | verifies | IF-CLOCK |  |
| VO-C-CLOCK | verifies | IF-SYNTHETIC-OBSERVATION |  |
| VO-C-CLOCK | verifies | ALLOC-FALSE-ACCESS-EVIDENCE |  |
| VO-C-CLOCK | verifies | ALLOC-FALSE-COOLING-EVIDENCE |  |
| VO-C-CLOCK | verifies | ALLOC-MODEL-REAL-CONFUSION |  |
| VO-C-CLOCK | verifies | C-UDS-COMMON |  |
| VO-C-CLOCK | verifies | SWU-C-UDS-COMMON |  |
| VO-C-DID | verifies | SWU-C-DID |  |
| VO-C-DID | verifies | SR-DID |  |
| VO-C-DID | verifies | B-DID |  |
| VO-C-DID | verifies | C-DID |  |
| VO-C-DID | verifies | IF-DID |  |
| VO-C-DID | verifies | ALLOC-FALSE-ACCESS-EVIDENCE |  |
| VO-C-DID | verifies | ALLOC-FALSE-COOLING-EVIDENCE |  |
| VO-C-DID | verifies | ALLOC-MODEL-REAL-CONFUSION |  |
| VO-C-DID | verifies | BUD-TRANSPORT-MESSAGE |  |
| VO-C-DID | verifies | C-UDS-COMMON |  |
| VO-C-DID | verifies | SWU-C-UDS-COMMON |  |
| VO-C-PLATFORM | verifies | SWU-C-PLATFORM |  |
| VO-C-PLATFORM | verifies | SR-PLATFORM |  |
| VO-C-PLATFORM | verifies | B-PLATFORM |  |
| VO-C-PLATFORM | verifies | B-UDS-COMMON |  |
| VO-C-PLATFORM | verifies | C-PLATFORM |  |
| VO-C-PLATFORM | verifies | IF-PLATFORM |  |
| VO-C-PLATFORM | verifies | BUD-PLATFORM |  |
| VO-C-PLATFORM | verifies | C-UDS-COMMON |  |
| VO-C-PLATFORM | verifies | SWU-C-UDS-COMMON |  |
| VO-C-PLATFORM | verifies | SR-UDS-COMMON |  |
| VO-C-PLATFORM | verifies | C-ROUTINE |  |
| VO-C-PLATFORM | verifies | SWU-C-ROUTINE |  |
| VO-C-PLATFORM | verifies | C-TRANSPORT-FLOW |  |
| VO-C-PLATFORM | verifies | SWU-C-TRANSPORT-FLOW |  |
| VO-C-PLATFORM | verifies | C-TRANSPORT-MESSAGE |  |
| VO-C-PLATFORM | verifies | SWU-C-TRANSPORT-MESSAGE |  |
| VO-C-ROUTINE | verifies | SWU-C-ROUTINE |  |
| VO-C-ROUTINE | verifies | SR-ROUTINE |  |
| VO-C-ROUTINE | verifies | B-ROUTINE |  |
| VO-C-ROUTINE | verifies | B-ROUTINE-RESULTS |  |
| VO-C-ROUTINE | verifies | B-SESSION |  |
| VO-C-ROUTINE | verifies | B-UDS-COMMON |  |
| VO-C-ROUTINE | verifies | C-ROUTINE |  |
| VO-C-ROUTINE | verifies | IF-ROUTINE |  |
| VO-C-ROUTINE | verifies | IF-ROUTINE-RESULTS |  |
| VO-C-ROUTINE | verifies | ALLOC-FALSE-ACCESS-EVIDENCE |  |
| VO-C-ROUTINE | verifies | ALLOC-FALSE-COOLING-EVIDENCE |  |
| VO-C-ROUTINE | verifies | ALLOC-MODEL-REAL-CONFUSION |  |
| VO-C-ROUTINE | verifies | C-ROUTINE-RESULTS |  |
| VO-C-ROUTINE | verifies | SWU-C-ROUTINE-RESULTS |  |
| VO-C-ROUTINE | verifies | C-UDS-COMMON |  |
| VO-C-ROUTINE | verifies | SWU-C-UDS-COMMON |  |
| VO-C-ROUTINE | verifies | SR-SESSION |  |
| VO-C-ROUTINE | verifies | C-SECURITY |  |
| VO-C-ROUTINE | verifies | SWU-C-SECURITY |  |
| VO-C-ROUTINE | verifies | C-SESSION |  |
| VO-C-ROUTINE | verifies | SWU-C-SESSION |  |
| VO-C-ROUTINE | verifies | SR-UDS-COMMON |  |
| VO-C-ROUTINE | verifies | C-CLIENT |  |
| VO-C-ROUTINE | verifies | C-PLATFORM |  |
| VO-C-ROUTINE | verifies | SWU-C-PLATFORM |  |
| VO-C-ROUTINE | verifies | C-TRANSPORT-FLOW |  |
| VO-C-ROUTINE | verifies | SWU-C-TRANSPORT-FLOW |  |
| VO-C-ROUTINE | verifies | C-TRANSPORT-MESSAGE |  |
| VO-C-ROUTINE | verifies | SWU-C-TRANSPORT-MESSAGE |  |
| VO-C-ROUTINE-RESULTS | verifies | SWU-C-ROUTINE-RESULTS |  |
| VO-C-ROUTINE-RESULTS | verifies | SR-ROUTINE |  |
| VO-C-ROUTINE-RESULTS | verifies | B-ROUTINE |  |
| VO-C-ROUTINE-RESULTS | verifies | B-ROUTINE-RESULTS |  |
| VO-C-ROUTINE-RESULTS | verifies | B-SESSION |  |
| VO-C-ROUTINE-RESULTS | verifies | C-ROUTINE-RESULTS |  |
| VO-C-ROUTINE-RESULTS | verifies | IF-ROUTINE |  |
| VO-C-ROUTINE-RESULTS | verifies | IF-ROUTINE-RESULTS |  |
| VO-C-ROUTINE-RESULTS | verifies | IF-SESSION |  |
| VO-C-ROUTINE-RESULTS | verifies | C-ROUTINE |  |
| VO-C-ROUTINE-RESULTS | verifies | SWU-C-ROUTINE |  |
| VO-C-ROUTINE-RESULTS | verifies | C-UDS-COMMON |  |
| VO-C-ROUTINE-RESULTS | verifies | SWU-C-UDS-COMMON |  |
| VO-C-ROUTINE-RESULTS | verifies | SR-SESSION |  |
| VO-C-ROUTINE-RESULTS | verifies | C-SECURITY |  |
| VO-C-ROUTINE-RESULTS | verifies | SWU-C-SECURITY |  |
| VO-C-ROUTINE-RESULTS | verifies | C-SESSION |  |
| VO-C-ROUTINE-RESULTS | verifies | SWU-C-SESSION |  |
| VO-C-SECURITY | verifies | SWU-C-SECURITY |  |
| VO-C-SECURITY | verifies | SR-SECURITY |  |
| VO-C-SECURITY | verifies | B-SECURITY |  |
| VO-C-SECURITY | verifies | B-SESSION |  |
| VO-C-SECURITY | verifies | C-SECURITY |  |
| VO-C-SECURITY | verifies | IF-SECURITY |  |
| VO-C-SECURITY | verifies | BUD-SECURITY |  |
| VO-C-SECURITY | verifies | C-UDS-COMMON |  |
| VO-C-SECURITY | verifies | SWU-C-UDS-COMMON |  |
| VO-C-SECURITY | verifies | SR-SESSION |  |
| VO-C-SECURITY | verifies | C-ROUTINE |  |
| VO-C-SECURITY | verifies | SWU-C-ROUTINE |  |
| VO-C-SECURITY | verifies | C-ROUTINE-RESULTS |  |
| VO-C-SECURITY | verifies | SWU-C-ROUTINE-RESULTS |  |
| VO-C-SECURITY | verifies | C-SESSION |  |
| VO-C-SECURITY | verifies | SWU-C-SESSION |  |
| VO-C-SESSION | verifies | SWU-C-SESSION |  |
| VO-C-SESSION | verifies | SR-SESSION |  |
| VO-C-SESSION | verifies | B-SESSION |  |
| VO-C-SESSION | verifies | C-SESSION |  |
| VO-C-SESSION | verifies | IF-SESSION |  |
| VO-C-SESSION | verifies | BUD-SESSION |  |
| VO-C-SESSION | verifies | C-ROUTINE |  |
| VO-C-SESSION | verifies | SWU-C-ROUTINE |  |
| VO-C-SESSION | verifies | C-ROUTINE-RESULTS |  |
| VO-C-SESSION | verifies | SWU-C-ROUTINE-RESULTS |  |
| VO-C-SESSION | verifies | C-SECURITY |  |
| VO-C-SESSION | verifies | SWU-C-SECURITY |  |
| VO-C-SESSION | verifies | C-UDS-COMMON |  |
| VO-C-SESSION | verifies | SWU-C-UDS-COMMON |  |
| VO-C-TRANSPORT-FLOW | verifies | SWU-C-TRANSPORT-FLOW |  |
| VO-C-TRANSPORT-FLOW | verifies | SR-TRANSPORT-FLOW |  |
| VO-C-TRANSPORT-FLOW | verifies | B-TRANSPORT-FLOW |  |
| VO-C-TRANSPORT-FLOW | verifies | B-UDS-COMMON |  |
| VO-C-TRANSPORT-FLOW | verifies | C-TRANSPORT-FLOW |  |
| VO-C-TRANSPORT-FLOW | verifies | IF-TRANSPORT-FLOW |  |
| VO-C-TRANSPORT-FLOW | verifies | BUD-TRANSPORT-FLOW |  |
| VO-C-TRANSPORT-FLOW | verifies | C-UDS-COMMON |  |
| VO-C-TRANSPORT-FLOW | verifies | SWU-C-UDS-COMMON |  |
| VO-C-TRANSPORT-FLOW | verifies | SR-UDS-COMMON |  |
| VO-C-TRANSPORT-FLOW | verifies | C-CLIENT |  |
| VO-C-TRANSPORT-FLOW | verifies | C-PLATFORM |  |
| VO-C-TRANSPORT-FLOW | verifies | SWU-C-PLATFORM |  |
| VO-C-TRANSPORT-FLOW | verifies | C-ROUTINE |  |
| VO-C-TRANSPORT-FLOW | verifies | SWU-C-ROUTINE |  |
| VO-C-TRANSPORT-FLOW | verifies | C-TRANSPORT-MESSAGE |  |
| VO-C-TRANSPORT-FLOW | verifies | SWU-C-TRANSPORT-MESSAGE |  |
| VO-C-TRANSPORT-MESSAGE | verifies | SWU-C-TRANSPORT-MESSAGE |  |
| VO-C-TRANSPORT-MESSAGE | verifies | SR-TRANSPORT-MESSAGE |  |
| VO-C-TRANSPORT-MESSAGE | verifies | B-TRANSPORT-MESSAGE |  |
| VO-C-TRANSPORT-MESSAGE | verifies | B-UDS-COMMON |  |
| VO-C-TRANSPORT-MESSAGE | verifies | C-TRANSPORT-MESSAGE |  |
| VO-C-TRANSPORT-MESSAGE | verifies | IF-TRANSPORT-MESSAGE |  |
| VO-C-TRANSPORT-MESSAGE | verifies | BUD-TRANSPORT-MESSAGE |  |
| VO-C-TRANSPORT-MESSAGE | verifies | C-UDS-COMMON |  |
| VO-C-TRANSPORT-MESSAGE | verifies | SWU-C-UDS-COMMON |  |
| VO-C-TRANSPORT-MESSAGE | verifies | SR-UDS-COMMON |  |
| VO-C-TRANSPORT-MESSAGE | verifies | C-CLIENT |  |
| VO-C-TRANSPORT-MESSAGE | verifies | C-PLATFORM |  |
| VO-C-TRANSPORT-MESSAGE | verifies | SWU-C-PLATFORM |  |
| VO-C-TRANSPORT-MESSAGE | verifies | C-ROUTINE |  |
| VO-C-TRANSPORT-MESSAGE | verifies | SWU-C-ROUTINE |  |
| VO-C-TRANSPORT-MESSAGE | verifies | C-TRANSPORT-FLOW |  |
| VO-C-TRANSPORT-MESSAGE | verifies | SWU-C-TRANSPORT-FLOW |  |
| VO-C-TRANSPORT-TIMERS | verifies | SWU-C-TRANSPORT-TIMERS |  |
| VO-C-TRANSPORT-TIMERS | verifies | SR-TRANSPORT-TIMERS |  |
| VO-C-TRANSPORT-TIMERS | verifies | B-TRANSPORT-TIMERS |  |
| VO-C-TRANSPORT-TIMERS | verifies | C-TRANSPORT-TIMERS |  |
| VO-C-TRANSPORT-TIMERS | verifies | IF-TRANSPORT-TIMERS |  |
| VO-C-TRANSPORT-TIMERS | verifies | BUD-TRANSPORT-TIMERS |  |
| VO-C-TRANSPORT-TIMERS | verifies | C-UDS-COMMON |  |
| VO-C-TRANSPORT-TIMERS | verifies | SWU-C-UDS-COMMON |  |
| VO-C-UDS-COMMON | verifies | SWU-C-UDS-COMMON |  |
| VO-C-UDS-COMMON | verifies | SR-UDS-COMMON |  |
| VO-C-UDS-COMMON | verifies | B-BOUNDARY |  |
| VO-C-UDS-COMMON | verifies | B-CLOCK |  |
| VO-C-UDS-COMMON | verifies | B-DID |  |
| VO-C-UDS-COMMON | verifies | B-PLATFORM |  |
| VO-C-UDS-COMMON | verifies | B-ROUTINE |  |
| VO-C-UDS-COMMON | verifies | B-SECURITY |  |
| VO-C-UDS-COMMON | verifies | B-SESSION |  |
| VO-C-UDS-COMMON | verifies | B-TRANSPORT-FLOW |  |
| VO-C-UDS-COMMON | verifies | B-TRANSPORT-MESSAGE |  |
| VO-C-UDS-COMMON | verifies | B-TRANSPORT-TIMERS |  |
| VO-C-UDS-COMMON | verifies | B-UDS-COMMON |  |
| VO-C-UDS-COMMON | verifies | C-UDS-COMMON |  |
| VO-C-UDS-COMMON | verifies | IF-UDS-COMMON |  |
| VO-C-UDS-COMMON | verifies | BUD-UDS-COMMON |  |
| VO-C-UDS-COMMON | verifies | SR-BOUNDARY |  |
| VO-C-UDS-COMMON | verifies | C-BOUNDARY |  |
| VO-C-UDS-COMMON | verifies | SWU-C-BOUNDARY |  |
| VO-C-UDS-COMMON | verifies | C-PLATFORM |  |
| VO-C-UDS-COMMON | verifies | SWU-C-PLATFORM |  |
| VO-C-UDS-COMMON | verifies | SR-CLOCK |  |
| VO-C-UDS-COMMON | verifies | C-CLOCK |  |
| VO-C-UDS-COMMON | verifies | SWU-C-CLOCK |  |
| VO-C-UDS-COMMON | verifies | SR-DID |  |
| VO-C-UDS-COMMON | verifies | C-DID |  |
| VO-C-UDS-COMMON | verifies | SWU-C-DID |  |
| VO-C-UDS-COMMON | verifies | SR-PLATFORM |  |
| VO-C-UDS-COMMON | verifies | SR-ROUTINE |  |
| VO-C-UDS-COMMON | verifies | C-ROUTINE |  |
| VO-C-UDS-COMMON | verifies | SWU-C-ROUTINE |  |
| VO-C-UDS-COMMON | verifies | C-ROUTINE-RESULTS |  |
| VO-C-UDS-COMMON | verifies | SWU-C-ROUTINE-RESULTS |  |
| VO-C-UDS-COMMON | verifies | SR-SECURITY |  |
| VO-C-UDS-COMMON | verifies | C-SECURITY |  |
| VO-C-UDS-COMMON | verifies | SWU-C-SECURITY |  |
| VO-C-UDS-COMMON | verifies | SR-SESSION |  |
| VO-C-UDS-COMMON | verifies | C-SESSION |  |
| VO-C-UDS-COMMON | verifies | SWU-C-SESSION |  |
| VO-C-UDS-COMMON | verifies | SR-TRANSPORT-FLOW |  |
| VO-C-UDS-COMMON | verifies | C-TRANSPORT-FLOW |  |
| VO-C-UDS-COMMON | verifies | SWU-C-TRANSPORT-FLOW |  |
| VO-C-UDS-COMMON | verifies | SR-TRANSPORT-MESSAGE |  |
| VO-C-UDS-COMMON | verifies | C-TRANSPORT-MESSAGE |  |
| VO-C-UDS-COMMON | verifies | SWU-C-TRANSPORT-MESSAGE |  |
| VO-C-UDS-COMMON | verifies | SR-TRANSPORT-TIMERS |  |
| VO-C-UDS-COMMON | verifies | C-TRANSPORT-TIMERS |  |
| VO-C-UDS-COMMON | verifies | SWU-C-TRANSPORT-TIMERS |  |
| VO-CLIENT-ACCEPTANCE | verifies | SR-CLIENT |  |
| VO-CLIENT-ACCEPTANCE | verifies | C-CLIENT |  |
| VO-CLIENT-ACCEPTANCE | verifies | IF-CLIENT |  |
| VO-CLIENT-ACCEPTANCE | verifies | B-CLIENT |  |
| VO-IF-SYNTHETIC-OBSERVATION | verifies | SR-CLOCK |  |
| VO-IF-SYNTHETIC-OBSERVATION | verifies | C-CLOCK |  |
| VO-IF-SYNTHETIC-OBSERVATION | verifies | C-SYNTHETIC-SOURCE |  |
| VO-IF-SYNTHETIC-OBSERVATION | verifies | IF-SYNTHETIC-OBSERVATION |  |
| VO-IF-SYNTHETIC-OBSERVATION | verifies | SWU-C-CLOCK |  |
| VO-IF-SYNTHETIC-OBSERVATION | verifies | SWU-C-SYNTHETIC-SOURCE |  |
| VO-IF-SYNTHETIC-OBSERVATION | verifies | B-CLOCK |  |
| VO-IF-SYNTHETIC-OBSERVATION | verifies | C-UDS-COMMON |  |
| VO-IF-SYNTHETIC-OBSERVATION | verifies | SWU-C-UDS-COMMON |  |
| VO-PEER-ACCEPTANCE | verifies | SWU-C-BOUNDARY |  |
| VO-PEER-ACCEPTANCE | verifies | SWU-C-CLOCK |  |
| VO-PEER-ACCEPTANCE | verifies | SWU-C-DID |  |
| VO-PEER-ACCEPTANCE | verifies | SWU-C-PLATFORM |  |
| VO-PEER-ACCEPTANCE | verifies | SWU-C-ROUTINE |  |
| VO-PEER-ACCEPTANCE | verifies | SWU-C-ROUTINE-RESULTS |  |
| VO-PEER-ACCEPTANCE | verifies | SWU-C-SECURITY |  |
| VO-PEER-ACCEPTANCE | verifies | SWU-C-SESSION |  |
| VO-PEER-ACCEPTANCE | verifies | SWU-C-SYNTHETIC-SOURCE |  |
| VO-PEER-ACCEPTANCE | verifies | SWU-C-TRANSPORT-FLOW |  |
| VO-PEER-ACCEPTANCE | verifies | SWU-C-TRANSPORT-MESSAGE |  |
| VO-PEER-ACCEPTANCE | verifies | SWU-C-TRANSPORT-TIMERS |  |
| VO-PEER-ACCEPTANCE | verifies | SWU-C-UDS-COMMON |  |
| VO-PEER-ACCEPTANCE | verifies | SR-BOUNDARY |  |
| VO-PEER-ACCEPTANCE | verifies | SR-CLIENT |  |
| VO-PEER-ACCEPTANCE | verifies | SR-CLOCK |  |
| VO-PEER-ACCEPTANCE | verifies | SR-DID |  |
| VO-PEER-ACCEPTANCE | verifies | SR-PLATFORM |  |
| VO-PEER-ACCEPTANCE | verifies | SR-ROUTINE |  |
| VO-PEER-ACCEPTANCE | verifies | SR-SECURITY |  |
| VO-PEER-ACCEPTANCE | verifies | SR-SESSION |  |
| VO-PEER-ACCEPTANCE | verifies | SR-TRANSPORT-FLOW |  |
| VO-PEER-ACCEPTANCE | verifies | SR-TRANSPORT-MESSAGE |  |
| VO-PEER-ACCEPTANCE | verifies | SR-TRANSPORT-TIMERS |  |
| VO-PEER-ACCEPTANCE | verifies | SR-UDS-COMMON |  |
| VO-PEER-ACCEPTANCE | verifies | C-CLIENT |  |
| VO-PEER-ACCEPTANCE | verifies | IF-CLIENT |  |
| VO-PEER-ACCEPTANCE | verifies | B-BOUNDARY |  |
| VO-PEER-ACCEPTANCE | verifies | B-CLIENT |  |
| VO-PEER-ACCEPTANCE | verifies | B-CLOCK |  |
| VO-PEER-ACCEPTANCE | verifies | B-DID |  |
| VO-PEER-ACCEPTANCE | verifies | B-PLATFORM |  |
| VO-PEER-ACCEPTANCE | verifies | B-ROUTINE |  |
| VO-PEER-ACCEPTANCE | verifies | B-ROUTINE-RESULTS |  |
| VO-PEER-ACCEPTANCE | verifies | B-SECURITY |  |
| VO-PEER-ACCEPTANCE | verifies | B-SESSION |  |
| VO-PEER-ACCEPTANCE | verifies | B-TRANSPORT-FLOW |  |
| VO-PEER-ACCEPTANCE | verifies | B-TRANSPORT-MESSAGE |  |
| VO-PEER-ACCEPTANCE | verifies | B-TRANSPORT-TIMERS |  |
| VO-PEER-ACCEPTANCE | verifies | B-UDS-COMMON |  |
| VO-PEER-ACCEPTANCE | verifies | BUD-PLATFORM |  |
| VO-PEER-ACCEPTANCE | verifies | BUD-SECURITY |  |
| VO-PEER-ACCEPTANCE | verifies | BUD-SESSION |  |
| VO-PEER-ACCEPTANCE | verifies | BUD-TRANSPORT-FLOW |  |
| VO-PEER-ACCEPTANCE | verifies | BUD-TRANSPORT-MESSAGE |  |
| VO-PEER-ACCEPTANCE | verifies | BUD-TRANSPORT-TIMERS |  |
| VO-PEER-ACCEPTANCE | verifies | BUD-UDS-COMMON |  |
| VO-PEER-ACCEPTANCE | verifies | C-BOUNDARY |  |
| VO-PEER-ACCEPTANCE | verifies | C-CLOCK |  |
| VO-PEER-ACCEPTANCE | verifies | C-DID |  |
| VO-PEER-ACCEPTANCE | verifies | C-PLATFORM |  |
| VO-PEER-ACCEPTANCE | verifies | C-ROUTINE |  |
| VO-PEER-ACCEPTANCE | verifies | C-ROUTINE-RESULTS |  |
| VO-PEER-ACCEPTANCE | verifies | C-SECURITY |  |
| VO-PEER-ACCEPTANCE | verifies | C-SESSION |  |
| VO-PEER-ACCEPTANCE | verifies | C-SYNTHETIC-SOURCE |  |
| VO-PEER-ACCEPTANCE | verifies | C-TRANSPORT-FLOW |  |
| VO-PEER-ACCEPTANCE | verifies | C-TRANSPORT-MESSAGE |  |
| VO-PEER-ACCEPTANCE | verifies | C-TRANSPORT-TIMERS |  |
| VO-PEER-ACCEPTANCE | verifies | C-UDS-COMMON |  |
| VO-PEER-ACCEPTANCE | verifies | IF-BOUNDARY |  |
| VO-PEER-ACCEPTANCE | verifies | IF-CLOCK |  |
| VO-PEER-ACCEPTANCE | verifies | IF-DID |  |
| VO-PEER-ACCEPTANCE | verifies | IF-PLATFORM |  |
| VO-PEER-ACCEPTANCE | verifies | IF-ROUTINE |  |
| VO-PEER-ACCEPTANCE | verifies | IF-ROUTINE-RESULTS |  |
| VO-PEER-ACCEPTANCE | verifies | IF-SECURITY |  |
| VO-PEER-ACCEPTANCE | verifies | IF-SESSION |  |
| VO-PEER-ACCEPTANCE | verifies | IF-SYNTHETIC-OBSERVATION |  |
| VO-PEER-ACCEPTANCE | verifies | IF-TRANSPORT-FLOW |  |
| VO-PEER-ACCEPTANCE | verifies | IF-TRANSPORT-MESSAGE |  |
| VO-PEER-ACCEPTANCE | verifies | IF-TRANSPORT-TIMERS |  |
| VO-PEER-ACCEPTANCE | verifies | IF-UDS-COMMON |  |

## Verification evidence

| Evidence | Recorded result |
|---|---|
| build | {"candidate_sha256": "ca5ec28714916b8cf93eba4e1a5d95a8bf139ba9d471be5998efdcb76805550c", "details": "factory results RUN-9a46f1af60d6479bb0b33ac6246500ae build", "runtime_link": "not-configured", "status": {"host": "pass", "target": "not-run"}} |
| documentation_quality | {"advisories": [], "errors": [], "records": 30, "status": "pass"} |
| semantic_evaluation | {"findings": 1, "status": "completed"} |

### Author-side construction checks

| Check | Reported status | Observed PASS markers | Description |
|---|---|---|---|
| LOCAL-SWE3-AUDIT-BLOCK-WAIT-01 | pass | 0 | Reran the exact provided reviewer reproducer against the corrected candidate. Resource loss at the later BS=8 boundary emits WAIT (0x31), sets the resource-wait state and begins transmitted WAIT count at one. |
| LOCAL-SWE3-AUDIT-REPRO-01 | pass | 0 | Reran the frozen review reproducer against the corrected candidate. It confirms a valid long transfer remains active beyond one timer interval and reserved STmin stays 127 ms after a later lower-STmin CTS. This is author-side evidence only. |
| LOCAL-SWE3-HOST-EXEC-01 | pass | 59 | Reran all 59 assertions against the corrected candidate with strict C11, ASan/UBSan and link checking. This includes exact UDS vectors, reserved STmin across subsequent CTS blocks, and the valid 1.8 s transfer timer-restart regression. |
| LOCAL-SWE3-HOST-SERVER-EXEC-01 | pass | 0 | Recompiled and linked the standalone C11 server against the corrected candidate with no unresolved symbols, then ran --help successfully. The SocketCAN runtime was not started. |
| LOCAL-SWE3-PENDING-KEY | pass | 10 | Ten host assertions passed with exit 0. A pending seed followed by a different sendKey returns 7F 27 24 without unlocking or incrementing the failed-key counter. Unsupported types without this sequence still return NRC 12 and malformed matching key returns NRC 13. |
| LOCAL-SWE3-RX-WAIT-01 | pass | 0 | Reran the exact requirements-derived receiver wait/recovery harness against the checkpointed C candidate. Verified three FC.WAIT frames maximum, no fourth frame and N_WFT_OVRN, and readiness recovery to CTS before accepting the complete CF/PDU. |
| LOCAL-SWE3-RX-WAIT-BLOCK-01 | pass | 9 | Reran a nine-assertion strict C11 ASan/UBSan harness against the corrected candidate. It covers later-boundary WAIT, the second and third WAIT, N_WFT_OVRN with no fourth frame, readiness recovery to CTS, ignoring CF before CTS confirmation, and accepting it after confirmation. |

Measured coverage follows its actual source scope. Mapped checks and missing fixtures are not executed passes.

## Open items and decisions

- {"blocking": false, "description": "Verify the software response for VO-IF-SYNTHETIC-OBSERVATION.", "future_stage": "swe6", "id": "GAP-83618623d6a437a44eaa", "target": "SR-CLOCK/synthetic_observation"}
- {"blocking": false, "description": "Independent peer evidence is pending: The response SID, echoed parameters and data exactly match the reviewed reference-traced response vectors for that state; compare raw bytes, not only library success.", "future_stage": "swe6", "id": "GAP-d3dee3efc325abd9213c", "target": "ACC-UDS-POSITIVE"}
- {"blocking": false, "description": "Independent peer evidence is pending: The exact negative response and applicable NRC precedence match the reviewed matrix; no unintended state change or side effect occurs.", "future_stage": "swe6", "id": "GAP-03f7e671329a7681ff34", "target": "ACC-UDS-NEGATIVE"}
- {"blocking": false, "description": "Independent peer evidence is pending: Allowed requests succeed; restricted requests return the reviewed service-specific NRC, and expiry/reset transitions match the reviewed session policy.", "future_stage": "swe6", "id": "GAP-dd661c65c16082a6e0fa", "target": "ACC-SESSION"}
- {"blocking": false, "description": "Independent peer evidence is pending: Exact positive/negative bytes, lock/unlock state and attempt-counter behavior match reviewed vectors; demo success establishes no production security claim.", "future_stage": "swe6", "id": "GAP-d28c972f486de9a9eb7e", "target": "ACC-SECURITY-KEY"}
- {"blocking": false, "description": "Independent peer evidence is pending: Attempt counting, NRCs, delay and reset/persistence policy match the reviewed matrix; captured event/timing evidence demonstrates the agreed host behavior.", "future_stage": "swe6", "id": "GAP-f7be4f753b86c6ed466f", "target": "ACC-SECURITY-DELAY"}
- {"blocking": false, "description": "Independent peer evidence is pending: Reassembled bytes equal the original payload; SF/FF/CF lengths, sequence numbers, limits, overflow handling and recovery match the reviewed ISO-TP checks.", "future_stage": "swe6", "id": "GAP-fcaa212c29e72104448b", "target": "ACC-ISOTP-MULTIFRAME"}
- {"blocking": false, "description": "Independent peer evidence is pending: Observed frame count, FC boundaries, minimum separation and WAIT/overflow/timeout response match the reviewed transport checks, with host timestamp uncertainty reported.", "future_stage": "swe6", "id": "GAP-f4173f9b3d75cd632401", "target": "ACC-ISOTP-FC"}
- {"blocking": false, "description": "Independent peer evidence is pending: No corrupted request reaches UDS; the transfer abort/discard and subsequent recovery match reviewed transport rules and raw captures.", "future_stage": "swe6", "id": "GAP-c161dd6e7591fc73ee70", "target": "ACC-ISOTP-SEQUENCE"}
- {"blocking": false, "description": "Independent peer evidence is pending: The server exhibits the reviewed discard/abort/error behavior, emits no unintended UDS response or routine effect, and accepts a later valid request as specified.", "future_stage": "swe6", "id": "GAP-3047f6cb9cd13ec8175d", "target": "ACC-ISOTP-MALFORMED"}
- {"blocking": false, "description": "Independent peer evidence is pending: The applicable transfer times out at the reviewed event boundary/budget; partial payload is not dispatched and fresh traffic recovers as specified.", "future_stage": "swe6", "id": "GAP-56a60fb420474403673c", "target": "ACC-ISOTP-TIMEOUT"}
- {"blocking": false, "description": "Requirement-level behavior evidence is pending.", "future_stage": "swe6", "id": "GAP-8c5292db765cd86a039d", "target": null}
- {"blocking": true, "description": "FINDING-2a1e1ec75d25926f5c3de1615f8d7d2c · SWU-C-SECURITY · After runtime baseline refresh the seven author checks still identify f1a780fcc8b7 while the current build and checkpoint identify ca5ec2871491. Source bytes agree but the handoff needs exact candidate identity."}
