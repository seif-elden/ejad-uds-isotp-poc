# swe4 — engineering work product

Document format: `ejad-stage-v1`

## Review identity

Status: **awaiting_evaluation**

Run: `RUN-6d381fd325fc48d1aaa0ce6817150f95`

Exact submitted revision: `bd4425e24bca87a8d07969ca3f180644b0853fc3bfaaab2723850bef8e637043`

An approval applies to the recorded revision. Working-file edits and Git commits do not establish approval.

## Scope and inputs

Current workflow status: **awaiting_evaluation** · earlier baseline affected: **False**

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
| swe3 | RUN-9a46f1af60d6479bb0b33ac6246500ae |

## Changes

75 engineering records. Exact revision and verification status are shown above.

## Engineering records

### MEASURE-BUILD · Build unit checks

Review the pinned four C source/header inputs, generated contracts and actual compilation and link commands alongside the external declaration. No Python object or kernel ISO-TP. No external execution credit.

Kind: `unit_verification_measure` · Owner: `seif`

- **acceptance:** Review the pinned four C source/header inputs, generated contracts and actual compilation and link commands alongside the external declaration. No Python object or kernel ISO-TP. No external execution credit.
- **entry:** Build frozen SWE.3 candidate ca5ec28714916b8cf93eba4e1a5d95a8bf139ba9d471be5998efdcb76805550c with the registered C cases.
- **environment:** Linux x86_64 host, GCC C11 and factory unit runner with isolated processes and simulated protocol times.
- **exit:** Record all case verdicts, shared file coverage, sampled mutations and analyzer findings. Resolve failures before approval.
- **regression:** Repeat the full BUILD group on affected changes and rerun the suite on a revised candidate.
- **technique:** requirement-based

### MEASURE-CAN · Can unit checks

Use physical CAN frames and inspect exact PCI, addressing, padding, sequence and errors. No partial dispatch or functional-addressing claim.

Kind: `unit_verification_measure` · Owner: `seif`

- **acceptance:** Use physical CAN frames and inspect exact PCI, addressing, padding, sequence and errors. No partial dispatch or functional-addressing claim.
- **entry:** Build frozen SWE.3 candidate ca5ec28714916b8cf93eba4e1a5d95a8bf139ba9d471be5998efdcb76805550c with the registered C cases.
- **environment:** Linux x86_64 host, GCC C11 and factory unit runner with isolated processes and simulated protocol times.
- **exit:** Record all case verdicts, shared file coverage, sampled mutations and analyzer findings. Resolve failures before approval.
- **regression:** Repeat the full CAN group on affected changes and rerun the suite on a revised candidate.
- **technique:** state-transition

### MEASURE-FLOW · Flow unit checks

Separate received WAIT from receiver WAIT exhaustion. Check confirmation order, pacing, expiry and recovery. Injected times demonstrate logical sequencing only. Physical timing and peer observations require later evidence.

Kind: `unit_verification_measure` · Owner: `seif`

- **acceptance:** Separate received WAIT from receiver WAIT exhaustion. Check confirmation order, pacing, expiry and recovery. Injected times demonstrate logical sequencing only. Physical timing and peer observations require later evidence.
- **entry:** Build frozen SWE.3 candidate ca5ec28714916b8cf93eba4e1a5d95a8bf139ba9d471be5998efdcb76805550c with the registered C cases.
- **environment:** Linux x86_64 host, GCC C11 and factory unit runner with isolated processes and simulated protocol times.
- **exit:** Record all case verdicts, shared file coverage, sampled mutations and analyzer findings. Resolve failures before approval.
- **regression:** Repeat the full FLOW group on affected changes and rerun the suite on a revised candidate.
- **technique:** state-transition

### MEASURE-INSPECTION · Frozen build and scope inspection

Inspected the runtime unit inventory against the checkout by SHA-256. ejad_approved_contracts.h 74c06bb0a48bf8d15109c813941182fc9ebfa11ebf535951fe45097cc0a0f990, src/client_peer_boundary.h 0c833399f4c33db19968958e49260896a8c6c04e966050cbb956070ba4d64200, src/ejad_main.c 4151769691d788a688e2d0b468b01cccb55abc38969ac910a704ba0516a83ca7, src/ejad_server.c 817d90cdacd50081fca2dfe4afaddca2fdb37ec86b3a18a2f97d7f9a568b4bd7, src/ejad_server.h 740a8228217d99a85c79ab190e2ecf948741d7670f26687d112eaeeac03e60be

Kind: `unit_verification_measure` · Owner: `seif`

- **acceptance:** Check both build and declaration. Inspect SR-BOUNDARY and factory status. SWE.1 95cc0c8ffc80, SWE.2 d96942d23dd9, plan 5776fd1d9507 and SWE.3 b8bc349ba685 are the reviewed baselines. RH-01 under AB-01 remains synthetic and unrated. The profile supplies no vehicle precondition for NRC 22 and no separate supported subfunction restriction for 7E. Default-session SecurityAccess fails at SID eligibility first. Those conditions are not dynamically exercised.
- **entry:** Frozen candidate ca5ec28714916b8cf93eba4e1a5d95a8bf139ba9d471be5998efdcb76805550c. GCC 13.3.0 from the pinned unit root with -std=c11 -Wall -Wextra -Werror -pedantic-errors -fdiagnostics-color=never -I. -Isrc -DEJAD_SERVER_STANDALONE src/ejad_server.c src/ejad_main.c -Wl,--no-undefined.
- **environment:** ELF SHA-256 22f877e762bfc7e8d317225e34e6c5df670564cb9868ef32a1e954ec5631acf2. readelf -d showed only libc.so.6. nm -u showed no Python symbols or loader. Reviewed raw CAN socket, SIOCGIFINDEX and frame write in ejad_server.c. Only C11 application code handles ISO-TP. No physical actuator, flash or reset command in the four service paths.
- **exit:** OPEN-CONTEXT, OPEN-QUALIFICATION, OPEN-REFERENCES and OPEN-ACCEPTANCE remain deferred. The virtual interface is now up, but no external case or target timing passes from this evidence. Review the frozen captures separately from runner verdicts.
- **regression:** Repeat the inspection and refresh both captured fixtures after any change of candidate, build flags, dependencies, profile or ledger.
- **technique:** static-analysis

### MEASURE-OBS · Obs unit checks

Inspect the RH-01 hypothetical AB-01 scope, current review ledger and synthetic-only data paths alongside the vectors. No physical effects, real safety classification or acceptance claim. Check original sample identity, byte order and unavailable freshness.

Kind: `unit_verification_measure` · Owner: `seif`

- **acceptance:** Inspect the RH-01 hypothetical AB-01 scope, current review ledger and synthetic-only data paths alongside the vectors. No physical effects, real safety classification or acceptance claim. Check original sample identity, byte order and unavailable freshness.
- **entry:** Build frozen SWE.3 candidate ca5ec28714916b8cf93eba4e1a5d95a8bf139ba9d471be5998efdcb76805550c with the registered C cases.
- **environment:** Linux x86_64 host, GCC C11 and factory unit runner with isolated processes and simulated protocol times.
- **exit:** Record all case verdicts, shared file coverage, sampled mutations and analyzer findings. Resolve failures before approval.
- **regression:** Repeat the full OBS group on affected changes and rerun the suite on a revised candidate.
- **technique:** requirement-based

### MEASURE-SERVICES · Services unit checks

Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.

Kind: `unit_verification_measure` · Owner: `seif`

- **acceptance:** Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.
- **entry:** Build frozen SWE.3 candidate ca5ec28714916b8cf93eba4e1a5d95a8bf139ba9d471be5998efdcb76805550c with the registered C cases.
- **environment:** Linux x86_64 host, GCC C11 and factory unit runner with isolated processes and simulated protocol times.
- **exit:** Record all case verdicts, shared file coverage, sampled mutations and analyzer findings. Resolve failures before approval.
- **regression:** Repeat the full SERVICES group on affected changes and rerun the suite on a revised candidate.
- **technique:** state-transition

### UT-BOUNDARY-IS-SYNTHETIC-ONLY · Boundary is synthetic only

Boundary is synthetic only. Return 10 bytes with positive SID 71, demand 50 and synthetic flag 80. The in-memory fan becomes active.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["ALLOC-MODEL-REAL-CONFUSION", "SR-ROUTINE-CHK-ALLOC-MODEL-REAL-CONFUSION", "VO-C-BOUNDARY"]
- **expected:** Return 10 bytes with positive SID 71, demand 50 and synthetic flag 80. The in-memory fan becomes active.
- **file:** test_ejad_units.c
- **inputs:** Start synthetic RID 0202 with demand 50 and no observation.
- **test function:** test_boundary_is_synthetic_only

### UT-BUILD-INSPECTION-SNAPSHOT · Build inspection snapshot

Build inspection snapshot. Only the C sources and headers enter the build. libc is the sole dynamic dependency. No Python imports or dynamic loader. Snapshot consistency only, with current source and linker inspection required.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-CLIENT-CHK-SYS-PROJECT-C-BOUNDARY", "SR-PLATFORM-CHK-SYS-PROJECT-C11", "VO-C-CLIENT"]
- **expected:** Only the C sources and headers enter the build. libc is the sole dynamic dependency. No Python imports or dynamic loader. Snapshot consistency only, with current source and linker inspection required.
- **file:** test_ejad_units.c
- **inputs:** Inspect pinned compile inputs, ELF dependencies and undefined symbol list recorded by the structural measure.
- **test function:** test_build_inspection_snapshot

### UT-CF-LAST-PAYLOAD-BYTE · Cf last payload byte

Cf last payload byte. No sum before complete reception. Return 71 01 02 01 and store five after completion.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-ROUTINE-CHK-RC-START-WINDOW", "SR-ROUTINE-CHK-RC-SUM-START-RESPONSE", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-MESSAGE", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-SF"]
- **expected:** No sum before complete reception. Return 71 01 02 01 and store five after completion.
- **file:** test_ejad_units.c
- **inputs:** Offer the eight-byte sum start via FF then final CF with remaining operands.
- **test function:** test_cf_last_payload_byte

### UT-CF-NONZERO-PADDING-BLOCKS-DISPATCH · Cf nonzero padding blocks dispatch

Cf nonzero padding blocks dispatch. Do not reply or commit a result.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-PLATFORM-CHK-PADDING-RX", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-MESSAGE"]
- **expected:** Do not reply or commit a result.
- **file:** test_ejad_units.c
- **inputs:** Set the first pad byte of the final CF to FF on segmented sum start.
- **test function:** test_cf_nonzero_padding_blocks_dispatch

### UT-COMPLETE-PAYLOAD-SERVICE-ALLOWLIST · Complete payload service allowlist

Complete payload service allowlist. SID 10, 27 and 22 respond positively, locked 31 returns NRC 33, all other SIDs return NRC 11. Only modeled state and CAN replies are in scope. Structural inspection covers side effects.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-BOUNDARY-CHK-ALLOC-MODEL-REAL-CONFUSION", "SR-BOUNDARY-CHK-FSR-MODEL-REAL-CONFUSION", "SR-BOUNDARY-CHK-SYS-PROJECT-SERVICES", "SR-UDS-COMMON-CHK-UDS-UNKNOWN-SID"]
- **expected:** SID 10, 27 and 22 respond positively, locked 31 returns NRC 33, all other SIDs return NRC 11. Only modeled state and CAN replies are in scope. Structural inspection covers side effects.
- **file:** test_ejad_units.c
- **inputs:** At the physical RX ID, issue complete SF requests for selected services and every other SID. Inspect C dispatch, state writes and external calls.
- **test function:** test_complete_payload_service_allowlist

### UT-COMPLETE-ROUTINE-GRAMMAR · Complete routine grammar

Complete routine grammar. NRC 13 for length errors. Exact requests echo control and RID with positive 71. Both stores remain available independently.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-ROUTINE-CHK-RC-OPTION-LENGTH", "SR-ROUTINE-CHK-SYS-RC-REQUEST"]
- **expected:** NRC 13 for length errors. Exact requests echo control and RID with positive 71. Both stores remain available independently.
- **file:** test_ejad_units.c
- **inputs:** For each supported sum and fan control, try one byte short, one extra and exact request length.
- **test function:** test_complete_routine_grammar

### UT-DID-COUNT-AND-RESPONSE-SIZE-BOUNDARIES · Did count and response size boundaries

Did count and response size boundaries. Inspect the RH-01 hypothetical AB-01 scope, current review ledger and synthetic-only data paths alongside the vectors. No physical effects, real safety classification or acceptance claim. Check original sample identity, byte order and unavailable freshness.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-DID-CHK-RDBI-COUNT", "SR-DID-CHK-RDBI-OVERSIZE"]
- **expected:** Accept count up to 256 subject to complete request; return NRC 13 for count above 256. Return NRC 14 because response length 1 + 216×19 = 4105 exceeds the 4095-byte application message limit; do not send a truncated positive response.
- **file:** test_ejad_units.c
- **inputs:** Send 256 DIDs then 257 DIDs. Request F190 216 times in one valid request; each encoded record is 2-byte DID plus 17 data bytes.
- **test function:** test_did_count_and_response_size_boundaries

### UT-DID-GRAMMAR-ORDER-AND-MIXED-SUPPORT · Did grammar order and mixed support

Did grammar order and mixed support. Reject bad grammar with 13, skip unsupported DID in mixed response, keep both F190 echoes, return 31 when none supported.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-DID-CHK-RDBI-GRAMMAR", "SR-DID-CHK-RDBI-MIXED-SUPPORTED", "SR-DID-CHK-RDBI-NONE-SUPPORTED", "SR-DID-CHK-RDBI-VALID-REQUEST", "SR-DID-CHK-SYS-RDBI-REPEATED", "VO-C-DID"]
- **expected:** Reject bad grammar with 13, skip unsupported DID in mixed response, keep both F190 echoes, return 31 when none supported.
- **file:** test_ejad_units.c
- **inputs:** Read no DID, a partial DID, mixed F190 and 1234, repeated F190, then only 1234.
- **test function:** test_did_grammar_order_and_mixed_support

### UT-EXACT-SESSION-CAPACITY · Exact session capacity

Exact session capacity. No transition on insufficient capacity. Exactly six bytes return 50 03 00 32 01 F4.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-SESSION-CHK-SYS-DSC-RESPONSE"]
- **expected:** No transition on insufficient capacity. Exactly six bytes return 50 03 00 32 01 F4.
- **file:** test_ejad_units.c
- **inputs:** Request extended session with five and six response bytes available.
- **test function:** test_exact_session_capacity

### UT-F190-EXACT-CAPACITY · F190 exact capacity

F190 exact capacity. Return 62 F1 90 and exactly EJADBENCH00000001, then NRC 14 without truncation.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-DID-CHK-RDBI-VALID-REQUEST", "SR-DID-CHK-SYS-RDBI-RESPONSE"]
- **expected:** Return 62 F1 90 and exactly EJADBENCH00000001, then NRC 14 without truncation.
- **file:** test_ejad_units.c
- **inputs:** Read F190 with capacities 20 and 19.
- **test function:** test_f190_exact_capacity

### UT-F1A0-ABSENT-EXACT-VECTOR · F1a0 absent exact vector

F1a0 absent exact vector. Inspect the RH-01 hypothetical AB-01 scope, current review ledger and synthetic-only data paths alongside the vectors. No physical effects, real safety classification or acceptance claim. Check original sample identity, byte order and unavailable freshness.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-CLOCK/synthetic_observation:unavailable", "SR-DID-CHK-F1A0-NO-SAMPLE", "SR-DID-CHK-SYS-RDBI-RESPONSE", "VO-C-CLOCK"]
- **expected:** Return exactly 14 UDS response bytes '62 F1 A0 01 80 00 00 00 00 00 00 00 FF FF' (11-byte F1A0 record): SID 62, DID F1 A0, version 01, flags 80, zero demand/RPM/temperature/sequence, age FFFF.
- **file:** test_ejad_units.c
- **inputs:** Read F1A0 when no sample is supplied.
- **test function:** test_f1a0_absent_exact_vector

### UT-F1A0-CLOCK-UNAVAILABLE-AGE-BOUNDARIES · F1a0 clock unavailable age boundaries

F1a0 clock unavailable age boundaries. All four reads retain the 14-byte synthetic vector with health and freshness clear and age FFFF. No fan activity.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["ALLOC-FALSE-COOLING-EVIDENCE", "SR-BOUNDARY-CHK-ALLOC-FALSE-COOLING-EVIDENCE", "SR-BOUNDARY-CHK-FSR-FALSE-COOLING-EVIDENCE", "SR-CLOCK-CHK-ALLOC-FALSE-COOLING-EVIDENCE", "SR-CLOCK-CHK-FSR-FALSE-COOLING-EVIDENCE", "VO-C-CLOCK"]
- **expected:** All four reads retain the 14-byte synthetic vector with health and freshness clear and age FFFF. No fan activity.
- **file:** test_ejad_units.c
- **inputs:** Inject complete synthetic samples at ages 0, 200, 201 ms and one ns in the future.
- **test function:** test_f1a0_clock_unavailable_age_boundaries

### UT-F1A0-PRESENT-INVALID-VECTORS · F1a0 present invalid vectors

F1a0 present invalid vectors. Inspect the RH-01 hypothetical AB-01 scope, current review ledger and synthetic-only data paths alongside the vectors. No physical effects, real safety classification or acceptance claim. Check original sample identity, byte order and unavailable freshness.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-CLOCK/synthetic_observation:unavailable", "SR-DID-CHK-F1A0-INVALID-INCOMPLETE", "SR-DID-CHK-F1A0-INVALID-RANGE"]
- **expected:** Discard the whole present sample and return exactly 14 UDS response bytes '62 F1 A0 01 81 00 00 00 00 00 00 00 FF FF' (11-byte record): sample-present=1, source-valid=0, demand/RPM/temperature/sequence=0, age=FFFF. Discard the whole present sample and return exactly 14 UDS response bytes '62 F1 A0 01 81 00 00 00 00 00 00 00 FF FF' (11-byte record): sample-present=1, source-valid=0, demand/RPM/temperature/sequence=0, age=FFFF.
- **file:** test_ejad_units.c
- **inputs:** Read F1A0 with a present sample missing any required field or malformed field structure. Read F1A0 with any present sample value outside demand 0–100%, rpm 0–5000, or temperature −400..1500 deci°C.
- **test function:** test_f1a0_present_invalid_vectors

### UT-F1A0-SESSION-AND-SECURITY-GATES · F1a0 session and security gates

F1a0 session and security gates. Inspect the RH-01 hypothetical AB-01 scope, current review ledger and synthetic-only data paths alongside the vectors. No physical effects, real safety classification or acceptance claim. Check original sample identity, byte order and unavailable freshness.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-DID-CHK-RDBI-LOCKED", "SR-SESSION-CHK-PERMISSION-F1A0-DEFAULT", "SR-SESSION-CHK-PERMISSION-F1A0-LOCKED", "SR-SESSION-CHK-PERMISSION-F1A0-UNLOCKED"]
- **expected:** Return NRC 33; do not return F1A0 record bytes. Treat F1A0 as unavailable in this session and return NRC 31 because no requested DID is supported in the active session. Return NRC 33 and no record bytes. Return exactly the 11-byte synthetic status record, with clock-health unavailable fields as specified.
- **file:** test_ejad_units.c
- **inputs:** Request supported secured F1A0 in extended session while level 01 is locked. Request only F1A0 in defaultSession. Request F1A0 in extended session while level 01 is locked. Request F1A0 in extended session after demo level 01 unlock.
- **test function:** test_f1a0_session_and_security_gates

### UT-F1A0-VALID-BOUNDARIES-AND-VECTOR · F1a0 valid boundaries and vector

F1a0 valid boundaries and vector. Inspect the RH-01 hypothetical AB-01 scope, current review ledger and synthetic-only data paths alongside the vectors. No physical effects, real safety classification or acceptance claim. Check original sample identity, byte order and unavailable freshness.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-CLOCK/synthetic_observation:valid", "SR-DID-CHK-F1A0-VALID-SAMPLE", "SR-SESSION-CHK-PERMISSION-F1A0-UNLOCKED"]
- **expected:** Return exactly 14 UDS response bytes '62 F1 A0 01 83 32 01 F4 FF 9C 00 2A FF FF' (11-byte F1A0 record); bits2–3 remain zero and age FFFF because clock health is unavailable. Return exactly the 11-byte synthetic status record, with clock-health unavailable fields as specified.
- **file:** test_ejad_units.c
- **inputs:** Read F1A0 with complete valid sample demand=50, rpm=500, temperature=−100 deci°C, sequence=42. Request F1A0 in extended session after demo level 01 unlock.
- **test function:** test_f1a0_valid_boundaries_and_vector

### UT-FC-PADDING-REJECTED · Fc padding rejected

Fc padding rejected. Reject malformed FC, emit no CF and terminate active transmission.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-PLATFORM-CHK-PADDING-RX", "SR-TRANSPORT-FLOW-CHK-SYS-TP-UNEXPECTED-TX"]
- **expected:** Reject malformed FC, emit no CF and terminate active transmission.
- **file:** test_ejad_units.c
- **inputs:** In active sender FC wait, place a nonzero byte at each unused offset 3 through 7 of CTS.
- **test function:** test_fc_padding_rejected

### UT-FC-WAIT-RESTARTS-BS-AND-UNRELATED-FRAMES-FILTER · Fc wait restarts bs and unrelated frames filter

Fc wait restarts bs and unrelated frames filter. The active sender remains waiting until the restarted N_Bs expires at 1900 ms.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-PLATFORM-CHK-SYS-TP-PATH-IDENTITY", "SR-TRANSPORT-TIMERS-CHK-N-BS"]
- **expected:** The active sender remains waiting until the restarted N_Bs expires at 1900 ms.
- **file:** test_ejad_units.c
- **inputs:** Ignore a foreign-path CTS and inject WAIT on the active path at 900 ms.
- **test function:** test_fc_wait_restarts_bs_and_unrelated_frames_filter

### UT-FC-WAIT-THEN-CTS-RELEASES-SENDER · Fc wait then cts releases sender

Fc wait then cts releases sender. Separate received WAIT from receiver WAIT exhaustion. Check confirmation order, pacing, expiry and recovery. Injected times demonstrate logical sequencing only. Physical timing and peer observations require later evidence.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-SYS-TP-FC-WAIT"]
- **expected:** Continue waiting, ignore WAIT BS/STmin, restart N_Bs, and send no CF until CTS.
- **file:** test_ejad_units.c
- **inputs:** Inject FC.WAIT with nonzero BS/STmin and then CTS.
- **test function:** test_fc_wait_then_cts_releases_sender

### UT-INJECTED-RECEIVER-BR-AR-BUDGET · Injected receiver br ar budget

Injected receiver br ar budget. Receiver stays active, confirmation gate clears and simulated N_Br plus N_Ar stays below 900 ms. No measured target latency.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-TIMERS-CHK-NBR-NAR-PERFORMANCE"]
- **expected:** Receiver stays active, confirmation gate clears and simulated N_Br plus N_Ar stays below 900 ms. No measured target latency.
- **file:** test_ejad_units.c
- **inputs:** Inject FF indication and FC request and confirmation at +100 and +200 ms.
- **test function:** test_injected_receiver_br_ar_budget

### UT-INJECTED-SENDER-CS-AS-BUDGET · Injected sender cs as budget

Injected sender cs as budget. First CF is 21, pending confirmation clears and simulated N_Cs plus N_As stays below 900 ms. No measured target latency.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-TIMERS-CHK-NCS-NAS-PERFORMANCE"]
- **expected:** First CF is 21, pending confirmation clears and simulated N_Cs plus N_As stays below 900 ms. No measured target latency.
- **file:** test_ejad_units.c
- **inputs:** Inject CTS with zero gap, then confirm the emitted CF after 100 ms.
- **test function:** test_injected_sender_cs_as_budget

### UT-MALFORMED-PENDING-KEY · Malformed pending key

Malformed pending key. Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-SECURITY-CHK-SA-MALFORMED-KEY"]
- **expected:** Return NRC 13; apply only the state action required for this malformed branch.
- **file:** test_ejad_units.c
- **inputs:** With matching pending seed, send sendKey with wrong length.
- **test function:** test_malformed_pending_key

### UT-N-AS-CONFIRMATION-FAILURE-AND-STATE-CLEANUP · N as confirmation failure and state cleanup

N as confirmation failure and state cleanup. Separate received WAIT from receiver WAIT exhaustion. Check confirmation order, pacing, expiry and recovery. Injected times demonstrate logical sequencing only. Physical timing and peer observations require later evidence.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-TIMERS-CHK-N-AR", "SR-TRANSPORT-TIMERS-CHK-N-AS", "VO-C-TRANSPORT-TIMERS"]
- **expected:** Abort the applicable transfer and report N_TIMEOUT_A; do not deliver partial application data. The proposed timeout is 1000 ms and expiry is no later than 1500 ms from the stated start. Abort the applicable transfer and report N_TIMEOUT_A; do not deliver partial application data. The proposed timeout is 1000 ms and expiry is no later than 1500 ms from the stated start.
- **file:** test_ejad_units.c
- **inputs:** Withhold matching L_Data.confirm for the receiver-generated N_PDU after Receiver L_Data.request until the N-AR timer expires. Withhold matching L_Data.confirm for that transmitted N_PDU after Sender L_Data.request until the N-AS timer expires.
- **test function:** test_n_as_confirmation_failure_and_state_cleanup

### UT-N-BS-N-CR-BOUNDARIES-AND-PRIORITY · N bs n cr boundaries and priority

N bs n cr boundaries and priority. Timeout wins in both reachable races. TX and RX faults from mutually exclusive states are not combined.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-TIMERS-CHK-N-BS", "SR-TRANSPORT-TIMERS-CHK-N-CR", "SR-TRANSPORT-TIMERS-CHK-RESULT-PRIORITY-REACHABILITY"]
- **expected:** Timeout wins in both reachable races. TX and RX faults from mutually exclusive states are not combined.
- **file:** test_ejad_units.c
- **inputs:** Receive invalid FS exactly at N_Bs expiry and wrong SN at N_Cr expiry in separate transfers.
- **test function:** test_n_bs_n_cr_boundaries_and_priority

### UT-PEER-IS-EXTERNAL · Peer is external

Peer is external. C11, external peer marker and RX/TX identifiers match. Only a declaration check. The separate build inspection is also required.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["VO-C-CLIENT"]
- **expected:** C11, external peer marker and RX/TX identifiers match. Only a declaration check. The separate build inspection is also required.
- **file:** test_ejad_units.c
- **inputs:** Compile the declaration alongside candidate headers and registered tests.
- **test function:** test_peer_is_external

### UT-PENDING-SEED-DIFFERENT-SEND-KEY · Pending seed different send key

Pending seed different send key. Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-SECURITY-CHK-SA-PENDING-WRONG-TYPE"]
- **expected:** Return NRC 24 and do not perform key comparison.
- **file:** test_ejad_units.c
- **inputs:** With an active pending seed, send a different sendKey type.
- **test function:** test_pending_seed_different_send_key

### UT-PHYSICAL-PADDING · Physical padding

Physical padding. Ignore 7DF and send 03 7F 99 11 00 00 00 00 with DLC 8 on the physical path.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-PLATFORM-CHK-PADDING-TX", "SR-UDS-COMMON-CHK-SYS-UDS-FUNCTIONAL-CONDITIONAL"]
- **expected:** Ignore 7DF and send 03 7F 99 11 00 00 00 00 with DLC 8 on the physical path.
- **file:** test_ejad_units.c
- **inputs:** Send unsupported SID 99 on functional 7DF and physical 7E0.
- **test function:** test_physical_padding

### UT-PLATFORM-IDS-AND-PADDING · Platform ids and padding

Platform ids and padding. Ignore nonstandard frames. Respond on 7E8 with DLC 8 and normal first-frame PCI 10 0E. Host frames only.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-PLATFORM-CHK-SYS-PROJECT-CAN", "SR-PLATFORM-CHK-SYS-TP-NORMAL-MAPPING", "VO-C-PLATFORM"]
- **expected:** Ignore nonstandard frames. Respond on 7E8 with DLC 8 and normal first-frame PCI 10 0E. Host frames only.
- **file:** test_ejad_units.c
- **inputs:** Present extended and remote ID variants, then standard 7E0 carrying 22 F1 A0.
- **test function:** test_platform_ids_and_padding

### UT-RESERVED-FLOW-STATUS · Reserved flow status

Reserved flow status. Separate received WAIT from receiver WAIT exhaustion. Check confirmation order, pacing, expiry and recovery. Injected times demonstrate logical sequencing only. Physical timing and peer observations require later evidence.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-SYS-TP-FS-ERROR"]
- **expected:** Abort and report N_INVALID_FS; do not treat as CTS, WAIT, or overflow.
- **file:** test_ejad_units.c
- **inputs:** Inject reserved FC FlowStatus 3–15 during active transmission.
- **test function:** test_reserved_flow_status

### UT-RESERVED-PCI · Reserved pci

Reserved pci. No reply or active transfer for any reserved PCI.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-MESSAGE-CHK-SYS-TP-PCI"]
- **expected:** No reply or active transfer for any reserved PCI.
- **file:** test_ejad_units.c
- **inputs:** Offer PCI high nibbles 4 through F while idle.
- **test function:** test_reserved_pci

### UT-RESTART-DELAY-DIAGNOSTICS · Restart delay diagnostics

Restart delay diagnostics. Delay NRC 37, readable F190, denied F1A0 with 33, then 37 until the seed becomes available at expiry.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-SECURITY-CHK-SA-LOCKED-SECURED", "SR-SECURITY-CHK-SA-LOCKED-UNSECURED", "SR-SECURITY-CHK-SA-SEED-DURING-LOCKOUT", "SR-SECURITY-CHK-SYS-SA-DELAY-RESET", "SR-SESSION-CHK-PERMISSION-F190"]
- **expected:** Delay NRC 37, readable F190, denied F1A0 with 33, then 37 until the seed becomes available at expiry.
- **file:** test_ejad_units.c
- **inputs:** Initialize conservatively locked and try seed, F190, F1A0, then seed just before and at expiry.
- **test function:** test_restart_delay_diagnostics

### UT-REVIEW-LEDGER-SNAPSHOT · Review ledger snapshot

Review ledger snapshot. RH-01 remains hypothetical and unrated. The approved service profile precedes this recheck. External acceptance, qualification, references and actual context stay open. No live ledger or qualification claim.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-BOUNDARY-CHK-SYS-PROJECT-EVIDENCE", "SR-BOUNDARY-CHK-SYS-PROJECT-EXERCISE-BASIS", "SR-BOUNDARY-CHK-SYS-PROJECT-PROFILE-REVIEW"]
- **expected:** RH-01 remains hypothetical and unrated. The approved service profile precedes this recheck. External acceptance, qualification, references and actual context stay open. No live ledger or qualification claim.
- **file:** test_ejad_units.c
- **inputs:** Inspect SR-BOUNDARY, stage approvals and open evidence gaps captured before this run.
- **test function:** test_review_ledger_snapshot

### UT-ROUTINE-0202-START-STOP-RESULTS · Routine 0202 start stop results

Routine 0202 start stop results. Reject out-of-sequence controls with 24. Exact ten-byte 71 replies retain flag 80 and demand zero after stop. No 78 or physical confirmation.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["ALLOC-FALSE-ACCESS-EVIDENCE", "SR-ROUTINE-CHK-ALLOC-FALSE-ACCESS-EVIDENCE", "SR-ROUTINE-CHK-ALLOC-MODEL-REAL-CONFUSION", "SR-ROUTINE-CHK-RC-FAN-RESPONSE", "SR-ROUTINE-CHK-RC-RESTART-ACTIVE", "SR-ROUTINE-CHK-RC-SEQUENCE", "SR-ROUTINE-CHK-RC-START-WINDOW", "SR-ROUTINE-CHK-RC-STOP-INACTIVE", "SR-ROUTINE-CHK-RC-STOP-WINDOW", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-UNLOCKED", "SR-UDS-COMMON-CHK-UDS-PENDING-CURRENT-PROFILE", "VO-C-ROUTINE", "VO-C-ROUTINE-RESULTS"]
- **expected:** Reject out-of-sequence controls with 24. Exact ten-byte 71 replies retain flag 80 and demand zero after stop. No 78 or physical confirmation.
- **file:** test_ejad_units.c
- **inputs:** Request inactive fan stop, start with demand 50, repeat, stop and read results.
- **test function:** test_routine_0202_start_stop_results

### UT-ROUTINE-0202-VALID-FEEDBACK-AND-CONTEXT-INVALIDATION · Routine 0202 valid feedback and context invalidation

Routine 0202 valid feedback and context invalidation. Flag 81, 600 rpm and zero stopped demand remain modeled. After replacement refuse old results with 24.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["ALLOC-FALSE-ACCESS-EVIDENCE", "SR-BOUNDARY-CHK-ALLOC-FALSE-ACCESS-EVIDENCE", "SR-BOUNDARY-CHK-FSR-FALSE-ACCESS-EVIDENCE", "SR-DID-CHK-ALLOC-FALSE-ACCESS-EVIDENCE", "SR-ROUTINE-CHK-ALLOC-FALSE-ACCESS-EVIDENCE", "SR-ROUTINE-CHK-ALLOC-MODEL-REAL-CONFUSION", "VO-C-ROUTINE-RESULTS"]
- **expected:** Flag 81, 600 rpm and zero stopped demand remain modeled. After replacement refuse old results with 24.
- **file:** test_ejad_units.c
- **inputs:** Start and stop fan with 600 rpm synthetic feedback, read, replace context, then reread.
- **test function:** test_routine_0202_valid_feedback_and_context_invalidation

### UT-ROUTINE-PERMISSIONS · Routine permissions

Routine permissions. Both return 31, 33 and 24 respectively with no result made available.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-ROUTINE-CHK-RC-LOCKED", "SR-SESSION-CHK-PERMISSION-31-DEFAULT", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-LOCKED", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-UNLOCKED"]
- **expected:** Both return 31, 33 and 24 respectively with no result made available.
- **file:** test_ejad_units.c
- **inputs:** Read both RIDs in default, extended locked and extended unlocked without stored results.
- **test function:** test_routine_permissions

### UT-ROUTINE-SUM-START-RESULTS-AND-UNAVAILABLE · Routine sum start results and unavailable

Routine sum start results and unavailable. NRC 24, exact 71 01 02 01, retained u32 sum five and unsupported stop NRC 12. No operating precondition applies.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-ROUTINE-CHK-RC-CONDITION", "SR-ROUTINE-CHK-RC-RESULT-UNAVAILABLE", "SR-ROUTINE-CHK-RC-START-WINDOW", "SR-ROUTINE-CHK-RC-SUM-RESULT-RESPONSE", "SR-ROUTINE-CHK-RC-SUM-START-RESPONSE", "SR-ROUTINE-CHK-RC-UNSUPPORTED-CONTROL", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-UNLOCKED", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SID", "VO-C-ROUTINE", "VO-C-ROUTINE-RESULTS"]
- **expected:** NRC 24, exact 71 01 02 01, retained u32 sum five and unsupported stop NRC 12. No operating precondition applies.
- **file:** test_ejad_units.c
- **inputs:** RID 0201 results before start, start with 2 and 3, request results, then stop.
- **test function:** test_routine_sum_start_results_and_unavailable

### UT-ROUTINE-SUPPRESSED-POSITIVE-NEGATIVE-RETAINED · Routine suppressed positive negative retained

Routine suppressed positive negative retained. No positive bytes for successful sum start. Keep the sum available and return unsuppressed NRC 24 for inactive stop.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-UDS-COMMON-CHK-UDS-NEGATIVE-NOT-SUPPRESSED", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SUPPRESSED"]
- **expected:** No positive bytes for successful sum start. Keep the sum available and return unsuppressed NRC 24 for inactive stop.
- **file:** test_ejad_units.c
- **inputs:** Suppress sum start and inactive fan stop.
- **test function:** test_routine_suppressed_positive_negative_retained

### UT-ROUTINE-VALIDATION-AND-ISOLATION · Routine validation and isolation

Routine validation and isolation. Return NRC 13, 31, 12, 13, 31, 31 and 33 respectively.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-ROUTINE-CHK-RC-LOCKED", "SR-ROUTINE-CHK-RC-MINIMUM", "SR-ROUTINE-CHK-RC-OPTION-LENGTH", "SR-ROUTINE-CHK-RC-OPTION-RANGE", "SR-ROUTINE-CHK-RC-UNSUPPORTED-CONTROL", "SR-ROUTINE-CHK-RC-UNSUPPORTED-RID", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-LOCKED"]
- **expected:** Return NRC 13, 31, 12, 13, 31, 31 and 33 respectively.
- **file:** test_ejad_units.c
- **inputs:** Short, unknown RID, unsupported control, missing demand and demand 101. Repeat invalid control while default and locked.
- **test function:** test_routine_validation_and_isolation

### UT-RX-FIRST-FRAME-LENGTHS-AND-OVERFLOW · Rx first frame lengths and overflow

Rx first frame lengths and overflow. Ignore invalid lengths. CTS for valid in-range lengths and OVFLW for the valid over-limit declaration.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-FC-RECEIVER-CTS", "SR-TRANSPORT-FLOW-CHK-FC-RECEIVER-OVERFLOW", "SR-TRANSPORT-MESSAGE-CHK-FF-INVALID-LENGTH", "SR-TRANSPORT-MESSAGE-CHK-FF-OVERSIZE", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-FF-ENCODING", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-RXDL", "VO-C-TRANSPORT-MESSAGE"]
- **expected:** Ignore invalid lengths. CTS for valid in-range lengths and OVFLW for the valid over-limit declaration.
- **file:** test_ejad_units.c
- **inputs:** Offer FF lengths 7, 8 and 4095, then escaped 4095 and 4096.
- **test function:** test_rx_first_frame_lengths_and_overflow

### UT-RX-LATER-BLOCK-RESOURCE-LOSS-SENDS-WAIT · Rx later block resource loss sends wait

Rx later block resource loss sends wait. Initial CTS uses 30 08 05 followed by five zero bytes. Emit first WAIT at the later boundary and retain active reception.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-PLATFORM-CHK-PADDING-TX", "SR-TRANSPORT-FLOW-CHK-SYS-TP-NWFTMAX"]
- **expected:** Initial CTS uses 30 08 05 followed by five zero bytes. Emit first WAIT at the later boundary and retain active reception.
- **file:** test_ejad_units.c
- **inputs:** Confirm initial CTS and remove receiver resources at the eighth CF.
- **test function:** test_rx_later_block_resource_loss_sends_wait

### UT-RX-LATER-BLOCK-WAIT-EXHAUSTION-NO-FOURTH · Rx later block wait exhaustion no fourth

Rx later block wait exhaustion no fourth. Separate received WAIT from receiver WAIT exhaustion. Check confirmation order, pacing, expiry and recovery. Injected times demonstrate logical sequencing only. Physical timing and peer observations require later evidence.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-SYS-TP-NWFTMAX", "SR-TRANSPORT-FLOW-CHK-SYS-TP-WAIT-OVERRUN", "VO-C-TRANSPORT-FLOW"]
- **expected:** No more than three WAIT FCs are sent consecutively; N_WFTmax governs transmitted WAIT count. Abort reception with N_WFT_OVRN; do not send a fourth WAIT; peer observes no further FC and times out N_Bs. Only receiver outputs are observed here. Peer timeout remains external.
- **file:** test_ejad_units.c
- **inputs:** Cause receiver resource delay during segmented reception. After three transmitted WAITs, prevent CTS meeting the performance deadline.
- **test function:** test_rx_later_block_wait_exhaustion_no_fourth

### UT-RX-LATER-BLOCK-WAIT-RECOVERY-REQUIRES-CTS-CONFIRMATION · Rx later block wait recovery requires cts confirmation

Rx later block wait recovery requires cts confirmation. Resume with CTS. Ignore CF before confirmation and advance from 62 to 69 bytes only afterward.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-SYS-TP-NWFTMAX"]
- **expected:** Resume with CTS. Ignore CF before confirmation and advance from 62 to 69 bytes only afterward.
- **file:** test_ejad_units.c
- **inputs:** Restore resources after later-block WAIT and offer CF before and after CTS confirmation.
- **test function:** test_rx_later_block_wait_recovery_requires_cts_confirmation

### UT-RX-MALFORMED-SINGLE-FRAMES-ARE-IGNORED · Rx malformed single frames are ignored

Rx malformed single frames are ignored. Ignore all three without dispatch.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-PLATFORM-CHK-PADDING-RX", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-SF-ERROR"]
- **expected:** Ignore all three without dispatch.
- **file:** test_ejad_units.c
- **inputs:** Supply zero and oversize SF length and a nonzero pad after F1A0.
- **test function:** test_rx_malformed_single_frames_are_ignored

### UT-RX-MULTIBLOCK-SEQUENCE-WRAP-AND-REASSEMBLY · Rx multiblock sequence wrap and reassembly

Rx multiblock sequence wrap and reassembly. CTS at both boundaries with BS=8 and STmin 5. Dispatch complete SID 99 only at the end.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-FC-RECEIVER-CTS", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-CF", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-MESSAGE", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-RXDL", "VO-C-TRANSPORT-MESSAGE"]
- **expected:** CTS at both boundaries with BS=8 and STmin 5. Dispatch complete SID 99 only at the end.
- **file:** test_ejad_units.c
- **inputs:** Reassemble 130 bytes through SN wrap and two BS=8 boundaries.
- **test function:** test_rx_multiblock_sequence_wrap_and_reassembly

### UT-RX-REASSEMBLY-SEQUENCE-AND-RECOVERY · Rx reassembly sequence and recovery

Rx reassembly sequence and recovery. N_WRONG_SN and cleared reassembly. A subsequent result request gives NRC 24.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-MESSAGE-CHK-SYS-TP-SN-ERROR", "VO-C-TRANSPORT-MESSAGE"]
- **expected:** N_WRONG_SN and cleared reassembly. A subsequent result request gives NRC 24.
- **file:** test_ejad_units.c
- **inputs:** Inject CF SN 2 when 1 is due on segmented sum start. Then query results.
- **test function:** test_rx_reassembly_sequence_and_recovery

### UT-RX-REPLACE-AND-SHORT-CF · Rx replace and short cf

Rx replace and short cf. Ignore short frames. The valid SF replaces the incomplete request with N_UNEXP_PDU and receives the expected NRC 11.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-SYS-TP-UNEXPECTED-RX", "SR-TRANSPORT-MESSAGE-CHK-FF-INVALID-LENGTH", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-RXDL"]
- **expected:** Ignore short frames. The valid SF replaces the incomplete request with N_UNEXP_PDU and receives the expected NRC 11.
- **file:** test_ejad_units.c
- **inputs:** Offer short FF, full FF, short nonfinal CF and a valid replacement SF.
- **test function:** test_rx_replace_and_short_cf

### UT-RX-SINGLE-FRAME-LOWER-AND-UPPER-PAYLOAD-SIZES · Rx single frame lower and upper payload sizes

Rx single frame lower and upper payload sizes. Both reach service rejection as complete SF payloads. Length eight is exercised separately by FF and CF.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-MESSAGE-CHK-SYS-TP-SF", "SR-UDS-COMMON-CHK-UDS-UNKNOWN-SID"]
- **expected:** Both reach service rejection as complete SF payloads. Length eight is exercised separately by FF and CF.
- **file:** test_ejad_units.c
- **inputs:** Offer SF length 1 and 7 on physical RX with unsupported SIDs.
- **test function:** test_rx_single_frame_lower_and_upper_payload_sizes

### UT-SECURITY-ERRORS-AND-LOCKOUT-BOUNDARIES · Security errors and lockout boundaries

Security errors and lockout boundaries. NRC 13, 12, 24, 13. Wrong keys give 35, 35, 36 and a ten-second delay. Enforce 37 before expiry, accept seed at expiry and clear count on success.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-SECURITY-CHK-SA-FAILED-OTHER-LEVEL", "SR-SECURITY-CHK-SA-KEY-WITHOUT-SEED", "SR-SECURITY-CHK-SA-SEED-DURING-LOCKOUT", "SR-SECURITY-CHK-SA-SEED-EXTRA-DATA", "SR-SECURITY-CHK-SA-UNSUPPORTED-TYPE", "SR-SECURITY-CHK-SA-WRONG-KEY-BELOW-THRESHOLD", "SR-SECURITY-CHK-SA-WRONG-KEY-THRESHOLD", "SR-SECURITY-CHK-SYS-SA-DELAY-RESET"]
- **expected:** NRC 13, 12, 24, 13. Wrong keys give 35, 35, 36 and a ten-second delay. Enforce 37 before expiry, accept seed at expiry and clear count on success.
- **file:** test_ejad_units.c
- **inputs:** Send short SID 27, unsupported type, key before seed, malformed seed and three fresh wrong-key attempts. Restart, check one ns before delay expiry and at expiry, then submit a valid key.
- **test function:** test_security_errors_and_lockout_boundaries

### UT-SECURITY-SEED-AND-KEY · Security seed and key

Security seed and key. Return 67 01 01 02 03 04 and 67 02, unlock, reset the counter and issue a zero seed. No vehicle precondition is configured for NRC 22.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-SECURITY-CHK-SA-SEED-CONDITION", "SR-SECURITY-CHK-SA-SEED-RESPONSE", "SR-SECURITY-CHK-SA-SEED-UNLOCKED", "SR-SECURITY-CHK-SA-VALID-KEY", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SID", "VO-C-SECURITY"]
- **expected:** Return 67 01 01 02 03 04 and 67 02, unlock, reset the counter and issue a zero seed. No vehicle precondition is configured for NRC 22.
- **file:** test_ejad_units.c
- **inputs:** Request seed, send matching demo key, then request seed again.
- **test function:** test_security_seed_and_key

### UT-SESSION-EXPIRY-TRANSITION · Session expiry transition

Session expiry transition. Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-SESSION-CHK-DSC-EXTENDED-EXPIRY"]
- **expected:** Return to defaultSession and clear/relock the profile state required on that transition.
- **file:** test_ejad_units.c
- **inputs:** Enter extended session then allow 5000 ms proposed inactivity interval to expire without requests.
- **test function:** test_session_expiry_transition

### UT-SESSION-REENTRY-RETAINS-MODEL-CONTEXT · Session reentry retains model context

Session reentry retains model context. Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-SESSION-CHK-DSC-SAME-SESSION", "SR-SESSION-CHK-DSC-TRANSITION-REENTER"]
- **expected:** Follow positive-response and session reinitialization semantics for that session. Apply same-session reinitialization: stop configured events (none selected), relock security and reset dependent state while preserving supported destination functions.
- **file:** test_ejad_units.c
- **inputs:** Request the already active session. Request extended session while already in extended session.
- **test function:** test_session_reentry_retains_model_context

### UT-SESSION-REJECTED-REQUESTS · Session rejected requests

Session rejected requests. NRC 13 then 12, retaining extended session.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-SESSION-CHK-DSC-LENGTH", "SR-SESSION-CHK-DSC-SWITCH-REJECT", "SR-SESSION-CHK-DSC-UNSUPPORTED-SESSION", "SR-UDS-COMMON-CHK-UDS-SUB-UNSUPPORTED"]
- **expected:** NRC 13 then 12, retaining extended session.
- **file:** test_ejad_units.c
- **inputs:** Send 10 alone and 10 02 while extended.
- **test function:** test_session_rejected_requests

### UT-SESSION-SERVICE-ELIGIBILITY · Session service eligibility

Session service eligibility. Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-SESSION-CHK-DSC-DEFAULT-IDLE", "SR-SESSION-CHK-PERMISSION-27", "SR-SESSION-CHK-PERMISSION-F190", "SR-SESSION-CHK-SYS-DSC-REQUEST", "SR-UDS-COMMON-CHK-UDS-SID-SESSION", "SR-UDS-COMMON-CHK-UDS-SUB-SESSION"]
- **expected:** Default service denial 7F 27 7F, extended seed, default idle retained, extra byte rejected. NRC 7E remains conditional because SID 27 is denied at service level and no distinct subfunction restriction is configured.
- **file:** test_ejad_units.c
- **inputs:** Default and extended 27 01, idle F190 and malformed session request. Review whether any supported subfunction alone is session-restricted.
- **test function:** test_session_service_eligibility

### UT-SESSION-START-CONFIRMATION-AND-SUPPRESSION · Session start confirmation and suppression

Session start confirmation and suppression. Return 50 03 00 32 01 F4 before activating extended. Suppressed 10 81 returns no bytes, relocks and clears both slots. The profile has no interlock for dynamic NRC 22 testing.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-SESSION-CHK-DSC-CONDITIONS", "SR-SESSION-CHK-DSC-STARTUP", "SR-SESSION-CHK-DSC-SWITCH-SUCCESS", "SR-SESSION-CHK-DSC-TRANSITION-DEFAULT", "SR-SESSION-CHK-DSC-TRANSITION-TO-EXT", "SR-SESSION-CHK-PERMISSION-10", "SR-SESSION-CHK-SYS-DSC-REQUEST", "SR-SESSION-CHK-SYS-DSC-RESPONSE", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SENT", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SID", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SUPPRESSED", "VO-C-SESSION"]
- **expected:** Return 50 03 00 32 01 F4 before activating extended. Suppressed 10 81 returns no bytes, relocks and clears both slots. The profile has no interlock for dynamic NRC 22 testing.
- **file:** test_ejad_units.c
- **inputs:** Start in default. Send 10 03, confirm the response, then request suppressed default with security unlocked and both result slots available.
- **test function:** test_session_start_confirmation_and_suppression

### UT-STARTUP-DELAY-CLOCK-UNITS · Startup delay clock units

Startup delay clock units. Startup delay deadline is bracketed by both readings plus ten seconds. Remain locked.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-SECURITY-CHK-SYS-SA-DELAY-RESET"]
- **expected:** Startup delay deadline is bracketed by both readings plus ten seconds. Remain locked.
- **file:** test_ejad_units.c
- **inputs:** Read CLOCK_MONOTONIC immediately before and after initialization.
- **test function:** test_startup_delay_clock_units

### UT-SYNTHETIC-SOURCE-ABSENT-AND-CLEAR · Synthetic source absent and clear

Synthetic source absent and clear. Unavailable, with no previous values exposed. Null output is rejected.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-CLOCK/synthetic_observation:unavailable"]
- **expected:** Unavailable, with no previous values exposed. Null output is rejected.
- **file:** test_ejad_units.c
- **inputs:** Clear the snapshot and read into nonzero fields, then pass a null pointer.
- **test function:** test_synthetic_source_absent_and_clear

### UT-SYNTHETIC-SOURCE-ATOMIC-VALUES · Synthetic source atomic values

Synthetic source atomic values. Read mask 1F, 100%, 5000 rpm, 1500 deci C, sequence 65535 and unchanged timestamp.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-CLOCK/synthetic_observation:valid"]
- **expected:** Read mask 1F, 100%, 5000 rpm, 1500 deci C, sequence 65535 and unchanged timestamp.
- **file:** test_ejad_units.c
- **inputs:** Set a complete maximum-value sample at NOW.
- **test function:** test_synthetic_source_atomic_values

### UT-TRANSPORT-TIMEOUT-AND-RECOVERY · Transport timeout and recovery

Transport timeout and recovery. Use physical CAN frames and inspect exact PCI, addressing, padding, sequence and errors. No partial dispatch or functional-addressing claim.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-TIMERS-CHK-N-CR", "VO-C-TRANSPORT-TIMERS"]
- **expected:** Abort the applicable transfer and report N_TIMEOUT_Cr; do not deliver partial application data. The proposed timeout is 1000 ms and expiry is no later than 1500 ms from the stated start.
- **file:** test_ejad_units.c
- **inputs:** Withhold next required CF L_Data.indication after FC L_Data.confirm or preceding CF L_Data.indication until the N-CR timer expires.
- **test function:** test_transport_timeout_and_recovery

### UT-TX-ADAPTS-CHANGED-CTS-POLICY · Tx adapts changed cts policy

Tx adapts changed cts policy. Wait after the first CF, then apply the changed block size and new gap before resuming.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-SYS-TP-FC-PARAMETER-POLICY"]
- **expected:** Wait after the first CF, then apply the changed block size and new gap before resuming.
- **file:** test_ejad_units.c
- **inputs:** Change sender CTS from BS=1 and zero STmin to BS=0 and one ms.
- **test function:** test_tx_adapts_changed_cts_policy

### UT-TX-ALL-VALID-MICROSECOND-STMIN-ENCODINGS · Tx all valid microsecond stmin encodings

Tx all valid microsecond stmin encodings. No second CF request before the decoded 100–900 microsecond gap from first confirmation.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-SYS-TP-STMIN"]
- **expected:** No second CF request before the decoded 100–900 microsecond gap from first confirmation.
- **file:** test_ejad_units.c
- **inputs:** Exercise each STmin byte from F1 through F9 on the sender.
- **test function:** test_tx_all_valid_microsecond_stmin_encodings

### UT-TX-ALL-VALID-MILLISECOND-STMIN-ENCODINGS · Tx all valid millisecond stmin encodings

Tx all valid millisecond stmin encodings. No second CF request before the decoded 0–127 ms gap from first confirmation. Zero permits immediate emission.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-SYS-TP-STMIN"]
- **expected:** No second CF request before the decoded 0–127 ms gap from first confirmation. Zero permits immediate emission.
- **file:** test_ejad_units.c
- **inputs:** Exercise each STmin byte from 00 through 7F on the sender.
- **test function:** test_tx_all_valid_millisecond_stmin_encodings

### UT-TX-BLOCK-SIZE-EIGHT-FINISHES-SHORT-FINAL-BLOCK · Tx block size eight finishes short final block

Tx block size eight finishes short final block. Five numbered CFs finish without another CTS. Final CF has five payload bytes and two zero pads.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-PLATFORM-CHK-PADDING-TX", "SR-TRANSPORT-FLOW-CHK-FC-SENDER-CTS"]
- **expected:** Five numbered CFs finish without another CTS. Final CF has five payload bytes and two zero pads.
- **file:** test_ejad_units.c
- **inputs:** Use BS=8 for a 39-byte F190 duplicate response.
- **test function:** test_tx_block_size_eight_finishes_short_final_block

### UT-TX-FLOW-CONTROL-BLOCK-SIZE-AND-RESERVED-STMIN · Tx flow control block size and reserved stmin

Tx flow control block size and reserved stmin. Select 127 ms for the transfer. Withhold the next CF before the retained deadline, then emit SN 2.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-FC-SENDER-CTS", "SR-TRANSPORT-FLOW-CHK-SYS-TP-STMIN-RESERVED", "VO-C-TRANSPORT-FLOW"]
- **expected:** Select 127 ms for the transfer. Withhold the next CF before the retained deadline, then emit SN 2.
- **file:** test_ejad_units.c
- **inputs:** For each reserved STmin 80–F0 and FA–FF send CTS with BS=1, then a zero-gap CTS.
- **test function:** test_tx_flow_control_block_size_and_reserved_stmin

### UT-TX-TIMER-RESTARTS-FOR-LONG-VALID-TRANSFER · Tx timer restarts for long valid transfer

Tx timer restarts for long valid transfer. All CFs complete with N_OK despite total duration beyond one timeout.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-FC-SENDER-CTS", "VO-C-TRANSPORT-TIMERS"]
- **expected:** All CFs complete with N_OK despite total duration beyond one timeout.
- **file:** test_ejad_units.c
- **inputs:** Use BS=0 for 39 bytes and confirm CFs at successive 600 ms intervals.
- **test function:** test_tx_timer_restarts_for_long_valid_transfer

### UT-TX-WAIT-INVALID-FS-AND-OVERFLOW · Tx wait invalid fs and overflow

Tx wait invalid fs and overflow. Restart N_Bs, abort with N_INVALID_FS then N_BUFFER_OVFLW on the respective transfers.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-FC-SENDER-OVERFLOW", "SR-TRANSPORT-FLOW-CHK-SYS-TP-FS-ERROR"]
- **expected:** Restart N_Bs, abort with N_INVALID_FS then N_BUFFER_OVFLW on the respective transfers.
- **file:** test_ejad_units.c
- **inputs:** Receive WAIT then invalid FS 3, restart and receive OVFLW.
- **test function:** test_tx_wait_invalid_fs_and_overflow

### UT-UDS-COMMON-NEGATIVE-AND-SUPPRESSION · Uds common negative and suppression

Uds common negative and suppression. Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-UDS-COMMON-CHK-UDS-NEGATIVE-NOT-SUPPRESSED", "SR-UDS-COMMON-CHK-UDS-NEGATIVE-SID", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SUPPRESSED", "SR-UDS-COMMON-CHK-UDS-SUB-LENGTH", "SR-UDS-COMMON-CHK-UDS-SUB-UNSUPPORTED", "SR-UDS-COMMON-CHK-UDS-UNKNOWN-SID", "VO-C-UDS-COMMON"]
- **expected:** Transmit the applicable negative response; suppression affects only a positive response. Encode exactly 7F, original request SID, applicable NRC. Do not transmit the positive response. Return NRC 13 before support/session checks. Return NRC 12 after common checks and before active-session eligibility. Return negative response 7F, original SID, NRC 11.
- **file:** test_ejad_units.c
- **inputs:** Send a malformed or unsupported subfunction request with suppression bit 1. Send a request that must be rejected for each selected service. Send an otherwise-successful physical subfunction request with suppression bit 1. Send a selected subfunction service with fewer than SID plus subfunction bytes. Send a well-formed unsupported subfunction. Send an unsupported SID in a complete physical request.
- **test function:** test_uds_common_negative_and_suppression

### UT-UNEXPECTED-CF-AND-FC-ARE-IGNORED-WHILE-IDLE · Unexpected cf and fc are ignored while idle

Unexpected cf and fc are ignored while idle. No reply or active transfer. Maintain N_OK.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-SYS-TP-UNEXPECTED-IDLE"]
- **expected:** No reply or active transfer. Maintain N_OK.
- **file:** test_ejad_units.c
- **inputs:** Offer unsolicited CF and FC in idle.
- **test function:** test_unexpected_cf_and_fc_are_ignored_while_idle

### UT-UNEXPECTED-FC-IGNORED-DURING-RECEIVE · Unexpected fc ignored during receive

Unexpected fc ignored during receive. Preserve RX and N_OK without a reply.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-SYS-TP-UNEXPECTED-RX"]
- **expected:** Preserve RX and N_OK without a reply.
- **file:** test_ejad_units.c
- **inputs:** Offer unexpected FC while receiving a segmented request.
- **test function:** test_unexpected_fc_ignored_during_receive

### UT-UNEXPECTED-SF-IGNORED-DURING-TRANSMIT · Unexpected sf ignored during transmit

Unexpected sf ignored during transmit. Ignore the SF without disturbing the active sender.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-SYS-TP-UNEXPECTED-TX"]
- **expected:** Ignore the SF without disturbing the active sender.
- **file:** test_ejad_units.c
- **inputs:** Offer a new SF while waiting for response FC.
- **test function:** test_unexpected_sf_ignored_during_transmit

### UT-WRONG-KEY-TYPES-AND-RESERVED · Wrong key types and reserved

Wrong key types and reserved. Different defined sendKey types give NRC 24 while pending. Unsupported or reserved requests give NRC 12. No unlock or counter change.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-SECURITY-CHK-SA-PENDING-WRONG-TYPE", "SR-SECURITY-CHK-SA-UNSUPPORTED-TYPE"]
- **expected:** Different defined sendKey types give NRC 24 while pending. Unsupported or reserved requests give NRC 12. No unlock or counter change.
- **file:** test_ejad_units.c
- **inputs:** Seed pending with 04, 84, 42, 60 and unsupported 00, 03, 44. Repeat 04 without seed.
- **test function:** test_wrong_key_types_and_reserved

## Traceability

| Record | Relation | Target | Source evidence IDs |
|---|---|---|---|
| MEASURE-BUILD | verifies | SWU-C-BOUNDARY |  |
| MEASURE-BUILD | verifies | SWU-C-CLIENT |  |
| MEASURE-BUILD | verifies | SWU-C-PLATFORM |  |
| MEASURE-BUILD | verifies | SWU-C-UDS-COMMON |  |
| MEASURE-BUILD | verifies | VO-C-CLIENT |  |
| MEASURE-CAN | verifies | SWU-C-BOUNDARY |  |
| MEASURE-CAN | verifies | SWU-C-PLATFORM |  |
| MEASURE-CAN | verifies | SWU-C-ROUTINE |  |
| MEASURE-CAN | verifies | SWU-C-ROUTINE-RESULTS |  |
| MEASURE-CAN | verifies | SWU-C-TRANSPORT-FLOW |  |
| MEASURE-CAN | verifies | SWU-C-TRANSPORT-MESSAGE |  |
| MEASURE-CAN | verifies | SWU-C-TRANSPORT-TIMERS |  |
| MEASURE-CAN | verifies | SWU-C-UDS-COMMON |  |
| MEASURE-CAN | verifies | VO-C-PLATFORM |  |
| MEASURE-CAN | verifies | VO-C-TRANSPORT-MESSAGE |  |
| MEASURE-CAN | verifies | VO-C-TRANSPORT-TIMERS |  |
| MEASURE-FLOW | verifies | SWU-C-PLATFORM |  |
| MEASURE-FLOW | verifies | SWU-C-ROUTINE |  |
| MEASURE-FLOW | verifies | SWU-C-TRANSPORT-FLOW |  |
| MEASURE-FLOW | verifies | SWU-C-TRANSPORT-MESSAGE |  |
| MEASURE-FLOW | verifies | SWU-C-TRANSPORT-TIMERS |  |
| MEASURE-FLOW | verifies | SWU-C-UDS-COMMON |  |
| MEASURE-FLOW | verifies | VO-C-TRANSPORT-FLOW |  |
| MEASURE-FLOW | verifies | VO-C-TRANSPORT-TIMERS |  |
| MEASURE-INSPECTION | verifies | SWU-C-CLIENT |  |
| MEASURE-INSPECTION | verifies | SWU-C-PLATFORM |  |
| MEASURE-INSPECTION | verifies | SWU-C-BOUNDARY |  |
| MEASURE-INSPECTION | verifies | VO-C-CLIENT |  |
| MEASURE-INSPECTION | verifies | VO-C-PLATFORM |  |
| MEASURE-INSPECTION | verifies | VO-C-BOUNDARY |  |
| MEASURE-OBS | verifies | SWU-C-BOUNDARY |  |
| MEASURE-OBS | verifies | SWU-C-CLOCK |  |
| MEASURE-OBS | verifies | SWU-C-DID |  |
| MEASURE-OBS | verifies | SWU-C-ROUTINE |  |
| MEASURE-OBS | verifies | SWU-C-ROUTINE-RESULTS |  |
| MEASURE-OBS | verifies | SWU-C-SECURITY |  |
| MEASURE-OBS | verifies | SWU-C-SESSION |  |
| MEASURE-OBS | verifies | SWU-C-SYNTHETIC-SOURCE |  |
| MEASURE-OBS | verifies | SWU-C-UDS-COMMON |  |
| MEASURE-OBS | verifies | VO-C-BOUNDARY |  |
| MEASURE-OBS | verifies | VO-C-CLOCK |  |
| MEASURE-OBS | verifies | VO-C-DID |  |
| MEASURE-SERVICES | verifies | SWU-C-BOUNDARY |  |
| MEASURE-SERVICES | verifies | SWU-C-CLOCK |  |
| MEASURE-SERVICES | verifies | SWU-C-DID |  |
| MEASURE-SERVICES | verifies | SWU-C-PLATFORM |  |
| MEASURE-SERVICES | verifies | SWU-C-ROUTINE |  |
| MEASURE-SERVICES | verifies | SWU-C-ROUTINE-RESULTS |  |
| MEASURE-SERVICES | verifies | SWU-C-SECURITY |  |
| MEASURE-SERVICES | verifies | SWU-C-SESSION |  |
| MEASURE-SERVICES | verifies | SWU-C-TRANSPORT-FLOW |  |
| MEASURE-SERVICES | verifies | SWU-C-TRANSPORT-MESSAGE |  |
| MEASURE-SERVICES | verifies | SWU-C-TRANSPORT-TIMERS |  |
| MEASURE-SERVICES | verifies | SWU-C-UDS-COMMON |  |
| MEASURE-SERVICES | verifies | VO-C-ROUTINE |  |
| MEASURE-SERVICES | verifies | VO-C-ROUTINE-RESULTS |  |
| MEASURE-SERVICES | verifies | VO-C-SECURITY |  |
| MEASURE-SERVICES | verifies | VO-C-SESSION |  |
| MEASURE-SERVICES | verifies | VO-C-UDS-COMMON |  |
| UT-BOUNDARY-IS-SYNTHETIC-ONLY | realizes | MEASURE-OBS |  |
| UT-BOUNDARY-IS-SYNTHETIC-ONLY | derives_from | ALLOC-MODEL-REAL-CONFUSION |  |
| UT-BOUNDARY-IS-SYNTHETIC-ONLY | derives_from | SR-ROUTINE |  |
| UT-BOUNDARY-IS-SYNTHETIC-ONLY | derives_from | VO-C-BOUNDARY |  |
| UT-BUILD-INSPECTION-SNAPSHOT | realizes | MEASURE-BUILD |  |
| UT-BUILD-INSPECTION-SNAPSHOT | derives_from | SR-CLIENT |  |
| UT-BUILD-INSPECTION-SNAPSHOT | derives_from | SR-PLATFORM |  |
| UT-BUILD-INSPECTION-SNAPSHOT | derives_from | VO-C-CLIENT |  |
| UT-CF-LAST-PAYLOAD-BYTE | realizes | MEASURE-CAN |  |
| UT-CF-LAST-PAYLOAD-BYTE | derives_from | SR-ROUTINE |  |
| UT-CF-LAST-PAYLOAD-BYTE | derives_from | SR-TRANSPORT-MESSAGE |  |
| UT-CF-NONZERO-PADDING-BLOCKS-DISPATCH | realizes | MEASURE-CAN |  |
| UT-CF-NONZERO-PADDING-BLOCKS-DISPATCH | derives_from | SR-PLATFORM |  |
| UT-CF-NONZERO-PADDING-BLOCKS-DISPATCH | derives_from | SR-TRANSPORT-MESSAGE |  |
| UT-COMPLETE-PAYLOAD-SERVICE-ALLOWLIST | realizes | MEASURE-CAN |  |
| UT-COMPLETE-PAYLOAD-SERVICE-ALLOWLIST | derives_from | SR-BOUNDARY |  |
| UT-COMPLETE-PAYLOAD-SERVICE-ALLOWLIST | derives_from | SR-UDS-COMMON |  |
| UT-COMPLETE-ROUTINE-GRAMMAR | realizes | MEASURE-SERVICES |  |
| UT-COMPLETE-ROUTINE-GRAMMAR | derives_from | SR-ROUTINE |  |
| UT-DID-COUNT-AND-RESPONSE-SIZE-BOUNDARIES | realizes | MEASURE-OBS |  |
| UT-DID-COUNT-AND-RESPONSE-SIZE-BOUNDARIES | derives_from | SR-DID |  |
| UT-DID-GRAMMAR-ORDER-AND-MIXED-SUPPORT | realizes | MEASURE-OBS |  |
| UT-DID-GRAMMAR-ORDER-AND-MIXED-SUPPORT | derives_from | SR-DID |  |
| UT-DID-GRAMMAR-ORDER-AND-MIXED-SUPPORT | derives_from | VO-C-DID |  |
| UT-EXACT-SESSION-CAPACITY | realizes | MEASURE-SERVICES |  |
| UT-EXACT-SESSION-CAPACITY | derives_from | SR-SESSION |  |
| UT-F190-EXACT-CAPACITY | realizes | MEASURE-OBS |  |
| UT-F190-EXACT-CAPACITY | derives_from | SR-DID |  |
| UT-F1A0-ABSENT-EXACT-VECTOR | realizes | MEASURE-OBS |  |
| UT-F1A0-ABSENT-EXACT-VECTOR | derives_from | SR-CLOCK |  |
| UT-F1A0-ABSENT-EXACT-VECTOR | derives_from | SR-DID |  |
| UT-F1A0-ABSENT-EXACT-VECTOR | derives_from | VO-C-CLOCK |  |
| UT-F1A0-CLOCK-UNAVAILABLE-AGE-BOUNDARIES | realizes | MEASURE-OBS |  |
| UT-F1A0-CLOCK-UNAVAILABLE-AGE-BOUNDARIES | derives_from | ALLOC-FALSE-COOLING-EVIDENCE |  |
| UT-F1A0-CLOCK-UNAVAILABLE-AGE-BOUNDARIES | derives_from | SR-BOUNDARY |  |
| UT-F1A0-CLOCK-UNAVAILABLE-AGE-BOUNDARIES | derives_from | SR-CLOCK |  |
| UT-F1A0-CLOCK-UNAVAILABLE-AGE-BOUNDARIES | derives_from | VO-C-CLOCK |  |
| UT-F1A0-PRESENT-INVALID-VECTORS | realizes | MEASURE-OBS |  |
| UT-F1A0-PRESENT-INVALID-VECTORS | derives_from | SR-CLOCK |  |
| UT-F1A0-PRESENT-INVALID-VECTORS | derives_from | SR-DID |  |
| UT-F1A0-SESSION-AND-SECURITY-GATES | realizes | MEASURE-OBS |  |
| UT-F1A0-SESSION-AND-SECURITY-GATES | derives_from | SR-DID |  |
| UT-F1A0-SESSION-AND-SECURITY-GATES | derives_from | SR-SESSION |  |
| UT-F1A0-VALID-BOUNDARIES-AND-VECTOR | realizes | MEASURE-OBS |  |
| UT-F1A0-VALID-BOUNDARIES-AND-VECTOR | derives_from | SR-CLOCK |  |
| UT-F1A0-VALID-BOUNDARIES-AND-VECTOR | derives_from | SR-DID |  |
| UT-F1A0-VALID-BOUNDARIES-AND-VECTOR | derives_from | SR-SESSION |  |
| UT-FC-PADDING-REJECTED | realizes | MEASURE-FLOW |  |
| UT-FC-PADDING-REJECTED | derives_from | SR-PLATFORM |  |
| UT-FC-PADDING-REJECTED | derives_from | SR-TRANSPORT-FLOW |  |
| UT-FC-WAIT-RESTARTS-BS-AND-UNRELATED-FRAMES-FILTER | realizes | MEASURE-FLOW |  |
| UT-FC-WAIT-RESTARTS-BS-AND-UNRELATED-FRAMES-FILTER | derives_from | SR-PLATFORM |  |
| UT-FC-WAIT-RESTARTS-BS-AND-UNRELATED-FRAMES-FILTER | derives_from | SR-TRANSPORT-TIMERS |  |
| UT-FC-WAIT-THEN-CTS-RELEASES-SENDER | realizes | MEASURE-FLOW |  |
| UT-FC-WAIT-THEN-CTS-RELEASES-SENDER | derives_from | SR-TRANSPORT-FLOW |  |
| UT-INJECTED-RECEIVER-BR-AR-BUDGET | realizes | MEASURE-FLOW |  |
| UT-INJECTED-RECEIVER-BR-AR-BUDGET | derives_from | SR-TRANSPORT-TIMERS |  |
| UT-INJECTED-SENDER-CS-AS-BUDGET | realizes | MEASURE-FLOW |  |
| UT-INJECTED-SENDER-CS-AS-BUDGET | derives_from | SR-TRANSPORT-TIMERS |  |
| UT-MALFORMED-PENDING-KEY | realizes | MEASURE-SERVICES |  |
| UT-MALFORMED-PENDING-KEY | derives_from | SR-SECURITY |  |
| UT-N-AS-CONFIRMATION-FAILURE-AND-STATE-CLEANUP | realizes | MEASURE-FLOW |  |
| UT-N-AS-CONFIRMATION-FAILURE-AND-STATE-CLEANUP | derives_from | SR-TRANSPORT-TIMERS |  |
| UT-N-AS-CONFIRMATION-FAILURE-AND-STATE-CLEANUP | derives_from | VO-C-TRANSPORT-TIMERS |  |
| UT-N-BS-N-CR-BOUNDARIES-AND-PRIORITY | realizes | MEASURE-FLOW |  |
| UT-N-BS-N-CR-BOUNDARIES-AND-PRIORITY | derives_from | SR-TRANSPORT-TIMERS |  |
| UT-PEER-IS-EXTERNAL | realizes | MEASURE-BUILD |  |
| UT-PEER-IS-EXTERNAL | derives_from | VO-C-CLIENT |  |
| UT-PENDING-SEED-DIFFERENT-SEND-KEY | realizes | MEASURE-SERVICES |  |
| UT-PENDING-SEED-DIFFERENT-SEND-KEY | derives_from | SR-SECURITY |  |
| UT-PHYSICAL-PADDING | realizes | MEASURE-CAN |  |
| UT-PHYSICAL-PADDING | derives_from | SR-PLATFORM |  |
| UT-PHYSICAL-PADDING | derives_from | SR-UDS-COMMON |  |
| UT-PLATFORM-IDS-AND-PADDING | realizes | MEASURE-CAN |  |
| UT-PLATFORM-IDS-AND-PADDING | derives_from | SR-PLATFORM |  |
| UT-PLATFORM-IDS-AND-PADDING | derives_from | VO-C-PLATFORM |  |
| UT-RESERVED-FLOW-STATUS | realizes | MEASURE-FLOW |  |
| UT-RESERVED-FLOW-STATUS | derives_from | SR-TRANSPORT-FLOW |  |
| UT-RESERVED-PCI | realizes | MEASURE-CAN |  |
| UT-RESERVED-PCI | derives_from | SR-TRANSPORT-MESSAGE |  |
| UT-RESTART-DELAY-DIAGNOSTICS | realizes | MEASURE-SERVICES |  |
| UT-RESTART-DELAY-DIAGNOSTICS | derives_from | SR-SECURITY |  |
| UT-RESTART-DELAY-DIAGNOSTICS | derives_from | SR-SESSION |  |
| UT-REVIEW-LEDGER-SNAPSHOT | realizes | MEASURE-BUILD |  |
| UT-REVIEW-LEDGER-SNAPSHOT | derives_from | SR-BOUNDARY |  |
| UT-ROUTINE-0202-START-STOP-RESULTS | realizes | MEASURE-SERVICES |  |
| UT-ROUTINE-0202-START-STOP-RESULTS | derives_from | ALLOC-FALSE-ACCESS-EVIDENCE |  |
| UT-ROUTINE-0202-START-STOP-RESULTS | derives_from | SR-ROUTINE |  |
| UT-ROUTINE-0202-START-STOP-RESULTS | derives_from | SR-SESSION |  |
| UT-ROUTINE-0202-START-STOP-RESULTS | derives_from | SR-UDS-COMMON |  |
| UT-ROUTINE-0202-START-STOP-RESULTS | derives_from | VO-C-ROUTINE |  |
| UT-ROUTINE-0202-START-STOP-RESULTS | derives_from | VO-C-ROUTINE-RESULTS |  |
| UT-ROUTINE-0202-VALID-FEEDBACK-AND-CONTEXT-INVALIDATION | realizes | MEASURE-SERVICES |  |
| UT-ROUTINE-0202-VALID-FEEDBACK-AND-CONTEXT-INVALIDATION | derives_from | ALLOC-FALSE-ACCESS-EVIDENCE |  |
| UT-ROUTINE-0202-VALID-FEEDBACK-AND-CONTEXT-INVALIDATION | derives_from | SR-BOUNDARY |  |
| UT-ROUTINE-0202-VALID-FEEDBACK-AND-CONTEXT-INVALIDATION | derives_from | SR-DID |  |
| UT-ROUTINE-0202-VALID-FEEDBACK-AND-CONTEXT-INVALIDATION | derives_from | SR-ROUTINE |  |
| UT-ROUTINE-0202-VALID-FEEDBACK-AND-CONTEXT-INVALIDATION | derives_from | VO-C-ROUTINE-RESULTS |  |
| UT-ROUTINE-PERMISSIONS | realizes | MEASURE-SERVICES |  |
| UT-ROUTINE-PERMISSIONS | derives_from | SR-ROUTINE |  |
| UT-ROUTINE-PERMISSIONS | derives_from | SR-SESSION |  |
| UT-ROUTINE-SUM-START-RESULTS-AND-UNAVAILABLE | realizes | MEASURE-SERVICES |  |
| UT-ROUTINE-SUM-START-RESULTS-AND-UNAVAILABLE | derives_from | SR-ROUTINE |  |
| UT-ROUTINE-SUM-START-RESULTS-AND-UNAVAILABLE | derives_from | SR-SESSION |  |
| UT-ROUTINE-SUM-START-RESULTS-AND-UNAVAILABLE | derives_from | SR-UDS-COMMON |  |
| UT-ROUTINE-SUM-START-RESULTS-AND-UNAVAILABLE | derives_from | VO-C-ROUTINE |  |
| UT-ROUTINE-SUM-START-RESULTS-AND-UNAVAILABLE | derives_from | VO-C-ROUTINE-RESULTS |  |
| UT-ROUTINE-SUPPRESSED-POSITIVE-NEGATIVE-RETAINED | realizes | MEASURE-SERVICES |  |
| UT-ROUTINE-SUPPRESSED-POSITIVE-NEGATIVE-RETAINED | derives_from | SR-UDS-COMMON |  |
| UT-ROUTINE-VALIDATION-AND-ISOLATION | realizes | MEASURE-SERVICES |  |
| UT-ROUTINE-VALIDATION-AND-ISOLATION | derives_from | SR-ROUTINE |  |
| UT-ROUTINE-VALIDATION-AND-ISOLATION | derives_from | SR-SESSION |  |
| UT-RX-FIRST-FRAME-LENGTHS-AND-OVERFLOW | realizes | MEASURE-CAN |  |
| UT-RX-FIRST-FRAME-LENGTHS-AND-OVERFLOW | derives_from | SR-TRANSPORT-FLOW |  |
| UT-RX-FIRST-FRAME-LENGTHS-AND-OVERFLOW | derives_from | SR-TRANSPORT-MESSAGE |  |
| UT-RX-FIRST-FRAME-LENGTHS-AND-OVERFLOW | derives_from | VO-C-TRANSPORT-MESSAGE |  |
| UT-RX-LATER-BLOCK-RESOURCE-LOSS-SENDS-WAIT | realizes | MEASURE-FLOW |  |
| UT-RX-LATER-BLOCK-RESOURCE-LOSS-SENDS-WAIT | derives_from | SR-PLATFORM |  |
| UT-RX-LATER-BLOCK-RESOURCE-LOSS-SENDS-WAIT | derives_from | SR-TRANSPORT-FLOW |  |
| UT-RX-LATER-BLOCK-WAIT-EXHAUSTION-NO-FOURTH | realizes | MEASURE-FLOW |  |
| UT-RX-LATER-BLOCK-WAIT-EXHAUSTION-NO-FOURTH | derives_from | SR-TRANSPORT-FLOW |  |
| UT-RX-LATER-BLOCK-WAIT-EXHAUSTION-NO-FOURTH | derives_from | VO-C-TRANSPORT-FLOW |  |
| UT-RX-LATER-BLOCK-WAIT-RECOVERY-REQUIRES-CTS-CONFIRMATION | realizes | MEASURE-FLOW |  |
| UT-RX-LATER-BLOCK-WAIT-RECOVERY-REQUIRES-CTS-CONFIRMATION | derives_from | SR-TRANSPORT-FLOW |  |
| UT-RX-MALFORMED-SINGLE-FRAMES-ARE-IGNORED | realizes | MEASURE-CAN |  |
| UT-RX-MALFORMED-SINGLE-FRAMES-ARE-IGNORED | derives_from | SR-PLATFORM |  |
| UT-RX-MALFORMED-SINGLE-FRAMES-ARE-IGNORED | derives_from | SR-TRANSPORT-MESSAGE |  |
| UT-RX-MULTIBLOCK-SEQUENCE-WRAP-AND-REASSEMBLY | realizes | MEASURE-CAN |  |
| UT-RX-MULTIBLOCK-SEQUENCE-WRAP-AND-REASSEMBLY | derives_from | SR-TRANSPORT-FLOW |  |
| UT-RX-MULTIBLOCK-SEQUENCE-WRAP-AND-REASSEMBLY | derives_from | SR-TRANSPORT-MESSAGE |  |
| UT-RX-MULTIBLOCK-SEQUENCE-WRAP-AND-REASSEMBLY | derives_from | VO-C-TRANSPORT-MESSAGE |  |
| UT-RX-REASSEMBLY-SEQUENCE-AND-RECOVERY | realizes | MEASURE-CAN |  |
| UT-RX-REASSEMBLY-SEQUENCE-AND-RECOVERY | derives_from | SR-TRANSPORT-MESSAGE |  |
| UT-RX-REASSEMBLY-SEQUENCE-AND-RECOVERY | derives_from | VO-C-TRANSPORT-MESSAGE |  |
| UT-RX-REPLACE-AND-SHORT-CF | realizes | MEASURE-CAN |  |
| UT-RX-REPLACE-AND-SHORT-CF | derives_from | SR-TRANSPORT-FLOW |  |
| UT-RX-REPLACE-AND-SHORT-CF | derives_from | SR-TRANSPORT-MESSAGE |  |
| UT-RX-SINGLE-FRAME-LOWER-AND-UPPER-PAYLOAD-SIZES | realizes | MEASURE-CAN |  |
| UT-RX-SINGLE-FRAME-LOWER-AND-UPPER-PAYLOAD-SIZES | derives_from | SR-TRANSPORT-MESSAGE |  |
| UT-RX-SINGLE-FRAME-LOWER-AND-UPPER-PAYLOAD-SIZES | derives_from | SR-UDS-COMMON |  |
| UT-SECURITY-ERRORS-AND-LOCKOUT-BOUNDARIES | realizes | MEASURE-SERVICES |  |
| UT-SECURITY-ERRORS-AND-LOCKOUT-BOUNDARIES | derives_from | SR-SECURITY |  |
| UT-SECURITY-SEED-AND-KEY | realizes | MEASURE-SERVICES |  |
| UT-SECURITY-SEED-AND-KEY | derives_from | SR-SECURITY |  |
| UT-SECURITY-SEED-AND-KEY | derives_from | SR-UDS-COMMON |  |
| UT-SECURITY-SEED-AND-KEY | derives_from | VO-C-SECURITY |  |
| UT-SESSION-EXPIRY-TRANSITION | realizes | MEASURE-SERVICES |  |
| UT-SESSION-EXPIRY-TRANSITION | derives_from | SR-SESSION |  |
| UT-SESSION-REENTRY-RETAINS-MODEL-CONTEXT | realizes | MEASURE-SERVICES |  |
| UT-SESSION-REENTRY-RETAINS-MODEL-CONTEXT | derives_from | SR-SESSION |  |
| UT-SESSION-REJECTED-REQUESTS | realizes | MEASURE-SERVICES |  |
| UT-SESSION-REJECTED-REQUESTS | derives_from | SR-SESSION |  |
| UT-SESSION-REJECTED-REQUESTS | derives_from | SR-UDS-COMMON |  |
| UT-SESSION-SERVICE-ELIGIBILITY | realizes | MEASURE-SERVICES |  |
| UT-SESSION-SERVICE-ELIGIBILITY | derives_from | SR-SESSION |  |
| UT-SESSION-SERVICE-ELIGIBILITY | derives_from | SR-UDS-COMMON |  |
| UT-SESSION-START-CONFIRMATION-AND-SUPPRESSION | realizes | MEASURE-SERVICES |  |
| UT-SESSION-START-CONFIRMATION-AND-SUPPRESSION | derives_from | SR-SESSION |  |
| UT-SESSION-START-CONFIRMATION-AND-SUPPRESSION | derives_from | SR-UDS-COMMON |  |
| UT-SESSION-START-CONFIRMATION-AND-SUPPRESSION | derives_from | VO-C-SESSION |  |
| UT-STARTUP-DELAY-CLOCK-UNITS | realizes | MEASURE-SERVICES |  |
| UT-STARTUP-DELAY-CLOCK-UNITS | derives_from | SR-SECURITY |  |
| UT-SYNTHETIC-SOURCE-ABSENT-AND-CLEAR | realizes | MEASURE-OBS |  |
| UT-SYNTHETIC-SOURCE-ABSENT-AND-CLEAR | derives_from | SR-CLOCK |  |
| UT-SYNTHETIC-SOURCE-ATOMIC-VALUES | realizes | MEASURE-OBS |  |
| UT-SYNTHETIC-SOURCE-ATOMIC-VALUES | derives_from | SR-CLOCK |  |
| UT-TRANSPORT-TIMEOUT-AND-RECOVERY | realizes | MEASURE-CAN |  |
| UT-TRANSPORT-TIMEOUT-AND-RECOVERY | derives_from | SR-TRANSPORT-TIMERS |  |
| UT-TRANSPORT-TIMEOUT-AND-RECOVERY | derives_from | VO-C-TRANSPORT-TIMERS |  |
| UT-TX-ADAPTS-CHANGED-CTS-POLICY | realizes | MEASURE-FLOW |  |
| UT-TX-ADAPTS-CHANGED-CTS-POLICY | derives_from | SR-TRANSPORT-FLOW |  |
| UT-TX-ALL-VALID-MICROSECOND-STMIN-ENCODINGS | realizes | MEASURE-FLOW |  |
| UT-TX-ALL-VALID-MICROSECOND-STMIN-ENCODINGS | derives_from | SR-TRANSPORT-FLOW |  |
| UT-TX-ALL-VALID-MILLISECOND-STMIN-ENCODINGS | realizes | MEASURE-FLOW |  |
| UT-TX-ALL-VALID-MILLISECOND-STMIN-ENCODINGS | derives_from | SR-TRANSPORT-FLOW |  |
| UT-TX-BLOCK-SIZE-EIGHT-FINISHES-SHORT-FINAL-BLOCK | realizes | MEASURE-FLOW |  |
| UT-TX-BLOCK-SIZE-EIGHT-FINISHES-SHORT-FINAL-BLOCK | derives_from | SR-PLATFORM |  |
| UT-TX-BLOCK-SIZE-EIGHT-FINISHES-SHORT-FINAL-BLOCK | derives_from | SR-TRANSPORT-FLOW |  |
| UT-TX-FLOW-CONTROL-BLOCK-SIZE-AND-RESERVED-STMIN | realizes | MEASURE-FLOW |  |
| UT-TX-FLOW-CONTROL-BLOCK-SIZE-AND-RESERVED-STMIN | derives_from | SR-TRANSPORT-FLOW |  |
| UT-TX-FLOW-CONTROL-BLOCK-SIZE-AND-RESERVED-STMIN | derives_from | VO-C-TRANSPORT-FLOW |  |
| UT-TX-TIMER-RESTARTS-FOR-LONG-VALID-TRANSFER | realizes | MEASURE-FLOW |  |
| UT-TX-TIMER-RESTARTS-FOR-LONG-VALID-TRANSFER | derives_from | SR-TRANSPORT-FLOW |  |
| UT-TX-TIMER-RESTARTS-FOR-LONG-VALID-TRANSFER | derives_from | VO-C-TRANSPORT-TIMERS |  |
| UT-TX-WAIT-INVALID-FS-AND-OVERFLOW | realizes | MEASURE-FLOW |  |
| UT-TX-WAIT-INVALID-FS-AND-OVERFLOW | derives_from | SR-TRANSPORT-FLOW |  |
| UT-UDS-COMMON-NEGATIVE-AND-SUPPRESSION | realizes | MEASURE-SERVICES |  |
| UT-UDS-COMMON-NEGATIVE-AND-SUPPRESSION | derives_from | SR-UDS-COMMON |  |
| UT-UDS-COMMON-NEGATIVE-AND-SUPPRESSION | derives_from | VO-C-UDS-COMMON |  |
| UT-UNEXPECTED-CF-AND-FC-ARE-IGNORED-WHILE-IDLE | realizes | MEASURE-CAN |  |
| UT-UNEXPECTED-CF-AND-FC-ARE-IGNORED-WHILE-IDLE | derives_from | SR-TRANSPORT-FLOW |  |
| UT-UNEXPECTED-FC-IGNORED-DURING-RECEIVE | realizes | MEASURE-CAN |  |
| UT-UNEXPECTED-FC-IGNORED-DURING-RECEIVE | derives_from | SR-TRANSPORT-FLOW |  |
| UT-UNEXPECTED-SF-IGNORED-DURING-TRANSMIT | realizes | MEASURE-CAN |  |
| UT-UNEXPECTED-SF-IGNORED-DURING-TRANSMIT | derives_from | SR-TRANSPORT-FLOW |  |
| UT-WRONG-KEY-TYPES-AND-RESERVED | realizes | MEASURE-SERVICES |  |
| UT-WRONG-KEY-TYPES-AND-RESERVED | derives_from | SR-SECURITY |  |

## Verification evidence

| Evidence | Recorded result |
|---|---|
| documentation_quality | {"advisories": [], "errors": [], "records": 75, "status": "pass"} |
| semantic_evaluation | {"findings": 0, "status": "pending"} |
| unit_verification | {"case_results": {"pass": 69}, "details": "factory results RUN-6d381fd325fc48d1aaa0ce6817150f95 unit_verification", "environment": "host", "mutation": {"invalid": 0, "killed": 28, "not-run": 0, "score": 0.933333, "selected": 30, "survived": 2}, "snapshot_id": "cda44250255e60d6a61785f4e544ded92a4d30a689df1d67724fe5ea782e7206", "static_analysis": "pass", "status": "pass"} |

Measured coverage follows its actual source scope. Mapped checks and missing fixtures are not executed passes.

## Open items and decisions

No new item recorded in this document; inherited holds remain governed by the runtime.
