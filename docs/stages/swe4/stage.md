# swe4 — engineering work product

Document format: `ejad-stage-v1`

## Review identity

Status: **drafting**

Run: `RUN-6d381fd325fc48d1aaa0ce6817150f95`

Exact submitted revision: `3970ba0b8a87e2d27d8881acae62ffaa3b942c54abd1bc34cc4fe9e771a8c6ad`

An approval applies to the recorded revision. Working-file edits and Git commits do not establish approval.

## Scope and inputs

Current workflow status: **drafting** · earlier baseline affected: **False**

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

72 engineering records. Exact revision and verification status are shown above.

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

- **covers:** ["ALLOC-MODEL-REAL-CONFUSION", "SR-BOUNDARY-CHK-FSR-MODEL-REAL-CONFUSION", "SR-ROUTINE-CHK-ALLOC-FALSE-ACCESS-EVIDENCE", "SR-ROUTINE-CHK-ALLOC-MODEL-REAL-CONFUSION", "VO-C-BOUNDARY"]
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

Cf last payload byte. Use physical CAN frames and inspect exact PCI, addressing, padding, sequence and errors. No partial dispatch or functional-addressing claim.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-ROUTINE-CHK-RC-START-WINDOW", "SR-ROUTINE-CHK-RC-SUM-START-RESPONSE", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-MESSAGE"]
- **expected:** Start modeled routine after full request reception and by completion of first response indicating started/in-progress; no numeric deadline is claimed. Return exactly four bytes '71 01 02 01'; no routineStatusRecord or other bytes follow. Only complete, error-free payload bytes reach UDS; failed/partial transfers produce the contracted result and no UDS request.
- **file:** test_ejad_units.c
- **inputs:** Start RID 0201/0202 and observe request reception completion and first response. Start RID 0201 with operand bytes 00 02 00 03. Exercise valid SF and segmented transfers and inject a mid-transfer failure.
- **test function:** test_cf_last_payload_byte

### UT-CF-NONZERO-PADDING-BLOCKS-DISPATCH · Cf nonzero padding blocks dispatch

Cf nonzero padding blocks dispatch. Use physical CAN frames and inspect exact PCI, addressing, padding, sequence and errors. No partial dispatch or functional-addressing claim.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-PLATFORM-CHK-PADDING-RX", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-MESSAGE"]
- **expected:** Accept only configured DLC=8 frames with 0x00 unused bytes under this proposed profile; reject invalid pad before UDS dispatch. Only complete, error-free payload bytes reach UDS; failed/partial transfers produce the contracted result and no UDS request.
- **file:** test_ejad_units.c
- **inputs:** Receive padded frames with correct DLC/pad and with short DLC or nonzero pad. Exercise valid SF and segmented transfers and inject a mid-transfer failure.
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

Complete routine grammar. Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-ROUTINE-CHK-RC-OPTION-LENGTH", "SR-ROUTINE-CHK-SYS-RC-REQUEST"]
- **expected:** Return NRC 13. Decode SID/control/RID order; preserve suppression bit; accept only exact selected per-RID option grammar and reject reserved/unsupported controls.
- **file:** test_ejad_units.c
- **inputs:** Send supported start control with wrong option-record length. Exercise each supported RID/control with missing, exact, and extra option bytes; include control suppression bit.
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

Did grammar order and mixed support. Inspect the RH-01 hypothetical AB-01 scope, current review ledger and synthetic-only data paths alongside the vectors. No physical effects, real safety classification or acceptance claim. Check original sample identity, byte order and unavailable freshness.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-DID-CHK-RDBI-GRAMMAR", "SR-DID-CHK-RDBI-MIXED-SUPPORTED", "SR-DID-CHK-RDBI-NONE-SUPPORTED", "SR-DID-CHK-RDBI-VALID-REQUEST", "SR-DID-CHK-SYS-RDBI-REPEATED", "SR-DID-CHK-SYS-RDBI-RESPONSE", "SR-SESSION-CHK-PERMISSION-F190", "VO-C-DID"]
- **expected:** Return NRC 13 for either malformed request; require at least one complete two-byte DID after SID and do not interpret a subfunction byte. Return F190 in its original position and skip only the unsupported DID when no applicable error prevents reading. Return NRC 31; do not send a positive response containing no supported record. Decode one or more big-endian two-byte DIDs after SID 22 in request order; do not interpret a subfunction byte. Response contains two F190 records in request order; no deduplication. Response begins 0x62 and repeats DID echo plus exact record bytes/length; no generic length byte is added. Read unsecured F190 in both sessions.
- **file:** test_ejad_units.c
- **inputs:** Send SID 22 with no DID and with an odd DID-byte count. Request supported F190 plus one unsupported DID. Request only DIDs unavailable in the active session. Send valid one-DID and multi-DID ReadDataByIdentifier requests. Request F190 twice in one request. Read each supported DID and inspect raw response. Read F190 in default and extended sessions.
- **test function:** test_did_grammar_order_and_mixed_support

### UT-F190-EXACT-CAPACITY · F190 exact capacity

F190 exact capacity. Inspect the RH-01 hypothetical AB-01 scope, current review ledger and synthetic-only data paths alongside the vectors. No physical effects, real safety classification or acceptance claim. Check original sample identity, byte order and unavailable freshness.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-DID-CHK-RDBI-VALID-REQUEST", "SR-DID-CHK-SYS-RDBI-RESPONSE"]
- **expected:** Decode one or more big-endian two-byte DIDs after SID 22 in request order; do not interpret a subfunction byte. Response begins 0x62 and repeats DID echo plus exact record bytes/length; no generic length byte is added.
- **file:** test_ejad_units.c
- **inputs:** Send valid one-DID and multi-DID ReadDataByIdentifier requests. Read each supported DID and inspect raw response.
- **test function:** test_f190_exact_capacity

### UT-F1A0-ABSENT-EXACT-VECTOR · F1a0 absent exact vector

F1a0 absent exact vector. Inspect the RH-01 hypothetical AB-01 scope, current review ledger and synthetic-only data paths alongside the vectors. No physical effects, real safety classification or acceptance claim. Check original sample identity, byte order and unavailable freshness.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-CLOCK/synthetic_observation:unavailable", "SR-DID-CHK-F1A0-NO-SAMPLE", "VO-C-CLOCK"]
- **expected:** Return exactly 14 UDS response bytes '62 F1 A0 01 80 00 00 00 00 00 00 00 FF FF' (11-byte F1A0 record): SID 62, DID F1 A0, version 01, flags 80, zero demand/RPM/temperature/sequence, age FFFF.
- **file:** test_ejad_units.c
- **inputs:** Read F1A0 when no sample is supplied.
- **test function:** test_f1a0_absent_exact_vector

### UT-F1A0-CLOCK-UNAVAILABLE-AGE-BOUNDARIES · F1a0 clock unavailable age boundaries

F1a0 clock unavailable age boundaries. Inspect the RH-01 hypothetical AB-01 scope, current review ledger and synthetic-only data paths alongside the vectors. No physical effects, real safety classification or acceptance claim. Check original sample identity, byte order and unavailable freshness.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["ALLOC-FALSE-COOLING-EVIDENCE", "SR-BOUNDARY-CHK-ALLOC-FALSE-COOLING-EVIDENCE", "SR-BOUNDARY-CHK-FSR-FALSE-COOLING-EVIDENCE", "SR-CLOCK-CHK-ALLOC-FALSE-COOLING-EVIDENCE", "SR-CLOCK-CHK-FSR-FALSE-COOLING-EVIDENCE", "VO-C-CLOCK"]
- **expected:** Synthetic values are distinguishable; unavailable/untrusted input cannot yield a confirmed-normal status. No confirmed-normal synthetic status is possible for absent/invalid/out-of-range/future/stale/clock-health-unavailable observations. At 0/200 ms only a later approved health contract could set freshness confirmed; with current missing health bit3=0, bit2=0, age=0xFFFF and not-confirmed result. At >200, negative, future, missing, invalid or out-of-range, not-confirmed. No synthetic observation is declared fresh/confirmed-normal; no same-clock agreement or transport event upgrades its validity.
- **file:** test_ejad_units.c
- **inputs:** Inspect valid/missing/stale/source-quality status report and its user-facing labels. Review F1A0 status under invalid/unavailable-clock outcomes. Exercise age=0, 200, 201 ms, negative/future time, missing/invalid/out-of-range observations, and unavailable health. Request synthetic status when sensor fields appear plausible but clock health is absent or untrusted.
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

### UT-FC-WAIT-RESTARTS-BS-AND-UNRELATED-FRAMES-FILTER · Fc wait restarts bs and unrelated frames filter

Fc wait restarts bs and unrelated frames filter. Separate received WAIT from receiver WAIT exhaustion. Check confirmation order, pacing, expiry and recovery. Injected times demonstrate logical sequencing only. Physical timing and peer observations require later evidence.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-PLATFORM-CHK-SYS-TP-PATH-IDENTITY", "SR-TRANSPORT-TIMERS-CHK-N-BS"]
- **expected:** Every PDU retains the same configured N_AI; no payload, state, or timer is shared with an unconfigured path. Abort the applicable transfer and report N_TIMEOUT_Bs; do not deliver partial application data. The proposed timeout is 1000 ms and expiry is no later than 1500 ms from the stated start.
- **file:** test_ejad_units.c
- **inputs:** Transfer each supported message across all constituent frames. Withhold required FC L_Data.indication after FF/last block-CF L_Data.confirm or received WAIT until the N-BS timer expires.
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

N bs n cr boundaries and priority. Separate received WAIT from receiver WAIT exhaustion. Check confirmation order, pacing, expiry and recovery. Injected times demonstrate logical sequencing only. Physical timing and peer observations require later evidence.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-TIMERS-CHK-N-BS", "SR-TRANSPORT-TIMERS-CHK-N-CR", "SR-TRANSPORT-TIMERS-CHK-RESULT-PRIORITY-REACHABILITY"]
- **expected:** Abort the applicable transfer and report N_TIMEOUT_Bs; do not deliver partial application data. The proposed timeout is 1000 ms and expiry is no later than 1500 ms from the stated start. Abort the applicable transfer and report N_TIMEOUT_Cr; do not deliver partial application data. The proposed timeout is 1000 ms and expiry is no later than 1500 ms from the stated start. Preserve the source N_Result order when multiple errors are genuinely detected simultaneously. Document which timeout/input races are reachable in the selected state model; do not inject pairwise faults requiring mutually exclusive states or concurrent transfers. If no such pair is reachable, no pairwise priority test is specified.
- **file:** test_ejad_units.c
- **inputs:** Withhold required FC L_Data.indication after FF/last block-CF L_Data.confirm or received WAIT until the N-BS timer expires. Withhold next required CF L_Data.indication after FC L_Data.confirm or preceding CF L_Data.indication until the N-CR timer expires. Review the architecture state model and event scheduling for concurrent N_Result candidates within one active transfer.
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

Physical padding. Use physical CAN frames and inspect exact PCI, addressing, padding, sequence and errors. No partial dispatch or functional-addressing claim.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-PLATFORM-CHK-PADDING-TX", "SR-UDS-COMMON-CHK-SYS-UDS-FUNCTIONAL-CONDITIONAL"]
- **expected:** Use DLC=8 and 0x00 for every unused TX byte. No functional-address response behavior or functional ID is claimed; if later enabled, specified negative suppression exceptions are exercised.
- **file:** test_ejad_units.c
- **inputs:** Transmit SF, FC and final CF with unused bytes. Confirm only physical 0x7E0 path is configured.
- **test function:** test_physical_padding

### UT-PLATFORM-IDS-AND-PADDING · Platform ids and padding

Platform ids and padding. Use physical CAN frames and inspect exact PCI, addressing, padding, sequence and errors. No partial dispatch or functional-addressing claim.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-PLATFORM-CHK-SYS-PROJECT-CAN", "SR-PLATFORM-CHK-SYS-TP-NORMAL-MAPPING", "VO-C-PLATFORM"]
- **expected:** Only the proposed vcan0, Classical CAN 11-bit physical path uses RX 0x7E0 and TX 0x7E8. Each PDU maps the configured N_AI to 0x7E0/0x7E8 and begins data with N_PCI; no address prefix is added.
- **file:** test_ejad_units.c
- **inputs:** Observe the configured bench link and CAN frame IDs. Exchange a request and response on the configured normal-addressed path.
- **test function:** test_platform_ids_and_padding

### UT-RESERVED-PCI · Reserved pci

Reserved pci. Use physical CAN frames and inspect exact PCI, addressing, padding, sequence and errors. No partial dispatch or functional-addressing claim.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-MESSAGE-CHK-SYS-TP-PCI"]
- **expected:** SF/FF/CF/FC are distinguished by PCI type; reserved types are ignored as unknown PDUs; DLC is not treated as UDS length.
- **file:** test_ejad_units.c
- **inputs:** Inject all PCI high-nibble values and compare payload length against DLC.
- **test function:** test_reserved_pci

### UT-RESTART-DELAY-DIAGNOSTICS · Restart delay diagnostics

Restart delay diagnostics. Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-SECURITY-CHK-SA-LOCKED-SECURED", "SR-SECURITY-CHK-SA-LOCKED-UNSECURED", "SR-SECURITY-CHK-SA-SEED-DURING-LOCKOUT", "SR-SECURITY-CHK-SYS-SA-DELAY-RESET", "SR-SESSION-CHK-PERMISSION-F190"]
- **expected:** Reject secured service with its applicable security-denied NRC; remain locked. Other diagnostic communication remains available; security delay does not block unrelated diagnostics. Return NRC 37; remain locked until delay is known to have expired. Delay activates at selected threshold; restart with prior failure or indeterminate history conservatively enforces delay; success clears restart-delay indication; no early unlock. Read unsecured F190 in both sessions.
- **file:** test_ejad_units.c
- **inputs:** During active lockout, request F1A0 or a protected routine. During active lockout, read unsecured F190 and use other permitted diagnostic communication. Request seed while 10000 ms delay remains active. Reach failed-key threshold, restart in locked state, then test delay boundary. Read F190 in default and extended sessions.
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

Routine 0202 start stop results. Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["ALLOC-FALSE-ACCESS-EVIDENCE", "SR-ROUTINE-CHK-ALLOC-FALSE-ACCESS-EVIDENCE", "SR-ROUTINE-CHK-ALLOC-MODEL-REAL-CONFUSION", "SR-ROUTINE-CHK-RC-FAN-RESPONSE", "SR-ROUTINE-CHK-RC-RESTART-ACTIVE", "SR-ROUTINE-CHK-RC-SEQUENCE", "SR-ROUTINE-CHK-RC-START-WINDOW", "SR-ROUTINE-CHK-RC-STOP-INACTIVE", "SR-ROUTINE-CHK-RC-STOP-WINDOW", "SR-ROUTINE-CHK-SYS-RC-REQUEST", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-UNLOCKED", "SR-UDS-COMMON-CHK-UDS-PENDING-CURRENT-PROFILE", "VO-C-ROUTINE", "VO-C-ROUTINE-RESULTS"]
- **expected:** Acceptance, modeled action and observed model state remain distinct; no routine result authorizes physical access or confirms isolation/temperature safety. Only approved memory/synthetic-state effects occur; no hardware, actuator, flash or reset side effect, including after demo unlock. Start response is exactly '71 01 02 02 32 00 00 00 00 80'; stop response is exactly '71 02 02 02 00 00 00 00 00 80'; results response is exactly '71 03 02 02 00 00 00 00 00 80'. No physical action is represented. Return NRC 24 under the proposed no-restart-while-active policy. Return NRC 24 and do not change modeled routine state. Start modeled routine after full request reception and by completion of first response indicating started/in-progress; no numeric deadline is claimed. Return NRC 24. Stop modeled routine after full request reception and by completion of first response indicating stopped/in-progress. Decode SID/control/RID order; preserve suppression bit; accept only exact selected per-RID option grammar and reject reserved/unsupported controls. Permit the selected RID operation subject to its per-RID control, exact option grammar, and current routine sequence; return its specified positive response only when those checks pass. The current profile completes these operations synchronously and emits no 0x78; if an asynchronous action is later selected, its 0x78/final-response path requires a reviewed change and separate check.
- **file:** test_ejad_units.c
- **inputs:** Exercise start accepted/pending, result availability, stop and invalidation paths; try to infer safe access. Invoke routine in each protocol/security/error branch and inspect effects. Start 0202 with demand 50 and no valid model observation, then stop and request results. Start RID 0202 while its model execution is already active. Exercise a start/stop/results operation that violates its current routine sequence. Start RID 0201/0202 and observe request reception completion and first response. Stop RID 0202 before it has been started. Stop active RID 0202 and observe request reception completion and first response. Exercise each supported RID/control with missing, exact, and extra option bytes; include control suppression bit. Request RID 0201 and RID 0202 while in extendedSession 0x03 after successful demo level 0x01 unlock. Exercise each currently selected synchronous service/routine operation.
- **test function:** test_routine_0202_start_stop_results

### UT-ROUTINE-0202-VALID-FEEDBACK-AND-CONTEXT-INVALIDATION · Routine 0202 valid feedback and context invalidation

Routine 0202 valid feedback and context invalidation. Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["ALLOC-FALSE-ACCESS-EVIDENCE", "SR-BOUNDARY-CHK-ALLOC-FALSE-ACCESS-EVIDENCE", "SR-BOUNDARY-CHK-FSR-FALSE-ACCESS-EVIDENCE", "SR-DID-CHK-ALLOC-FALSE-ACCESS-EVIDENCE", "SR-ROUTINE-CHK-ALLOC-FALSE-ACCESS-EVIDENCE", "SR-ROUTINE-CHK-ALLOC-MODEL-REAL-CONFUSION", "VO-C-ROUTINE-RESULTS"]
- **expected:** No physical service access or safe-state conclusion is encoded; stale/invalid context cannot leave an apparently current result. Synthetic state is not an access permit or actual thermal/isolation confirmation; old result is invalidated when relevant context changes. Record never asserts physical stop/access/thermal safety; no retained record survives invalidated context as current evidence. Acceptance, modeled action and observed model state remain distinct; no routine result authorizes physical access or confirms isolation/temperature safety. Only approved memory/synthetic-state effects occur; no hardware, actuator, flash or reset side effect, including after demo unlock.
- **file:** test_ejad_units.c
- **inputs:** Inspect routine/status wording and retained-result lifecycle. Review status and routine result for external achieved-state meaning. Read synthetic state around routine acceptance/completion and result invalidation. Exercise start accepted/pending, result availability, stop and invalidation paths; try to infer safe access. Invoke routine in each protocol/security/error branch and inspect effects.
- **test function:** test_routine_0202_valid_feedback_and_context_invalidation

### UT-ROUTINE-PERMISSIONS · Routine permissions

Routine permissions. Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-ROUTINE-CHK-RC-LOCKED", "SR-SESSION-CHK-PERMISSION-31-DEFAULT", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-LOCKED", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-UNLOCKED"]
- **expected:** Return NRC 33 before control-type validation. For each selected RID, return NRC 0x31 and do not change routine state; the routine is unavailable outside extendedSession. For each selected RID, return NRC 0x33 and do not change routine state; the security gate applies before routine control. Permit the selected RID operation subject to its per-RID control, exact option grammar, and current routine sequence; return its specified positive response only when those checks pass.
- **file:** test_ejad_units.c
- **inputs:** Request a supported secured RID in extended session while level 01 is locked. Request RID 0201 and RID 0202 while in defaultSession 0x01. Request RID 0201 and RID 0202 while in extendedSession 0x03 with demo level 0x01 locked. Request RID 0201 and RID 0202 while in extendedSession 0x03 after successful demo level 0x01 unlock.
- **test function:** test_routine_permissions

### UT-ROUTINE-SUM-START-RESULTS-AND-UNAVAILABLE · Routine sum start results and unavailable

Routine sum start results and unavailable. Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-ROUTINE-CHK-RC-CONDITION", "SR-ROUTINE-CHK-RC-RESULT-UNAVAILABLE", "SR-ROUTINE-CHK-RC-START-WINDOW", "SR-ROUTINE-CHK-RC-SUM-RESULT-RESPONSE", "SR-ROUTINE-CHK-RC-SUM-START-RESPONSE", "SR-ROUTINE-CHK-RC-UNSUPPORTED-CONTROL", "SR-ROUTINE-CHK-SYS-RC-REQUEST", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-UNLOCKED", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SID", "VO-C-ROUTINE", "VO-C-ROUTINE-RESULTS"]
- **expected:** Do not invent an NRC 22 condition; if a condition is later approved, check it after option validation. Return NRC 24 and no stale result record. Start modeled routine after full request reception and by completion of first response indicating started/in-progress; no numeric deadline is claimed. Return exactly eight bytes '71 03 02 01 00 00 00 05'; the final four bytes are the u32 BE sum. Return exactly four bytes '71 01 02 01'; no routineStatusRecord or other bytes follow. Return NRC 12 after RID security check. Decode SID/control/RID order; preserve suppression bit; accept only exact selected per-RID option grammar and reject reserved/unsupported controls. Permit the selected RID operation subject to its per-RID control, exact option grammar, and current routine sequence; return its specified positive response only when those checks pass. Use response SIDs 50, 67, 62 and 71 for 10, 27, 22 and 31 respectively.
- **file:** test_ejad_units.c
- **inputs:** No operating-condition input is configured for selected routines. Request results for RID 0201 before any sum has been generated. Start RID 0201/0202 and observe request reception completion and first response. After the specified RID 0201 start, request results. Start RID 0201 with operand bytes 00 02 00 03. Request unsupported control type for supported unlocked RID. Exercise each supported RID/control with missing, exact, and extra option bytes; include control suppression bit. Request RID 0201 and RID 0202 while in extendedSession 0x03 after successful demo level 0x01 unlock. Send one supported positive request for each selected service.
- **test function:** test_routine_sum_start_results_and_unavailable

### UT-ROUTINE-SUPPRESSED-POSITIVE-NEGATIVE-RETAINED · Routine suppressed positive negative retained

Routine suppressed positive negative retained. Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-UDS-COMMON-CHK-UDS-NEGATIVE-NOT-SUPPRESSED", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SUPPRESSED"]
- **expected:** Transmit the applicable negative response; suppression affects only a positive response. Do not transmit the positive response.
- **file:** test_ejad_units.c
- **inputs:** Send a malformed or unsupported subfunction request with suppression bit 1. Send an otherwise-successful physical subfunction request with suppression bit 1.
- **test function:** test_routine_suppressed_positive_negative_retained

### UT-ROUTINE-VALIDATION-AND-ISOLATION · Routine validation and isolation

Routine validation and isolation. Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-ROUTINE-CHK-RC-LOCKED", "SR-ROUTINE-CHK-RC-MINIMUM", "SR-ROUTINE-CHK-RC-OPTION-LENGTH", "SR-ROUTINE-CHK-RC-OPTION-RANGE", "SR-ROUTINE-CHK-RC-UNSUPPORTED-CONTROL", "SR-ROUTINE-CHK-RC-UNSUPPORTED-RID", "SR-SESSION-CHK-PERMISSION-31-EXTENDED-LOCKED"]
- **expected:** Return NRC 33 before control-type validation. Return NRC 13 after common checks. Return NRC 13. Return NRC 31 for invalid profile option value. Return NRC 12 after RID security check. Return NRC 31 at the RID/session-support step. For each selected RID, return NRC 0x33 and do not change routine state; the security gate applies before routine control.
- **file:** test_ejad_units.c
- **inputs:** Request a supported secured RID in extended session while level 01 is locked. Send RoutineControl with fewer than SID, control type and two-byte RID. Send supported start control with wrong option-record length. Send RID 0202 start with demand value 101. Request unsupported control type for supported unlocked RID. Send unsupported RID 0xFFFF. Request RID 0201 and RID 0202 while in extendedSession 0x03 with demo level 0x01 locked.
- **test function:** test_routine_validation_and_isolation

### UT-RX-FIRST-FRAME-LENGTHS-AND-OVERFLOW · Rx first frame lengths and overflow

Rx first frame lengths and overflow. Use physical CAN frames and inspect exact PCI, addressing, padding, sequence and errors. No partial dispatch or functional-addressing claim.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-FC-RECEIVER-CTS", "SR-TRANSPORT-FLOW-CHK-FC-RECEIVER-OVERFLOW", "SR-TRANSPORT-MESSAGE-CHK-FF-INVALID-LENGTH", "SR-TRANSPORT-MESSAGE-CHK-FF-OVERSIZE", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-FF-ENCODING", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-RXDL", "VO-C-TRANSPORT-MESSAGE"]
- **expected:** Send CTS after each acceptable FF and at the required nonzero-BS block boundary, using the selected receive BS=8/STmin=5 ms. Send FC.OVFLW only as the response to that FF; abort without truncation or UDS dispatch. Ignore invalid FF without sending FC and without upper-layer delivery. Send FC.OVFLW, abort without allocating unchecked length, truncating, or dispatching a partial message. Lengths 8–4095 use 12-bit FF_DL; >4095 uses zero FF_DL prefix and 32-bit big-endian length, parsed before buffer decision. An 8-byte Classical CAN FF establishes RX_DL=8; non-final CFs obey that length and only permitted final shortening/padding is accepted.
- **file:** test_ejad_units.c
- **inputs:** Receive segmented UDS requests requiring initial and nonzero-BS continuation CTS. Receive a valid FF whose declared length exceeds the 4095-byte receive limit. Inject FF with CAN_DL<8, FF_DL below minimum, or invalid escape length <=4095. Inject valid FF declaring a message longer than 4095 bytes, including valid escape encoding. Exercise FF lengths 8, 4095, 4096, and the 2016 escape form above 4095. Vary FF CAN_DL and subsequent CF CAN_DL.
- **test function:** test_rx_first_frame_lengths_and_overflow

### UT-RX-LATER-BLOCK-RESOURCE-LOSS-SENDS-WAIT · Rx later block resource loss sends wait

Rx later block resource loss sends wait. Emit WAIT with count one and retain reassembly state.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-SYS-TP-NWFTMAX"]
- **expected:** Emit WAIT with count one and retain reassembly state.
- **file:** test_ejad_units.c
- **inputs:** Remove receiver resources at the eighth CF following a confirmed CTS.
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

Rx malformed single frames are ignored. Use physical CAN frames and inspect exact PCI, addressing, padding, sequence and errors. No partial dispatch or functional-addressing claim.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-PLATFORM-CHK-PADDING-RX", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-SF-ERROR"]
- **expected:** Accept only configured DLC=8 frames with 0x00 unused bytes under this proposed profile; reject invalid pad before UDS dispatch. Invalid SF or padding is ignored and never dispatched; valid SF is accepted only under the selected DLC=8/0x00 receive policy.
- **file:** test_ejad_units.c
- **inputs:** Receive padded frames with correct DLC/pad and with short DLC or nonzero pad. Inject SF_DL=0, SF_DL larger than data, short padded DLC, and bad pad bytes.
- **test function:** test_rx_malformed_single_frames_are_ignored

### UT-RX-MULTIBLOCK-SEQUENCE-WRAP-AND-REASSEMBLY · Rx multiblock sequence wrap and reassembly

Rx multiblock sequence wrap and reassembly. Use physical CAN frames and inspect exact PCI, addressing, padding, sequence and errors. No partial dispatch or functional-addressing claim.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-FC-RECEIVER-CTS", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-CF", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-MESSAGE", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-RXDL", "VO-C-TRANSPORT-MESSAGE"]
- **expected:** Send CTS after each acceptable FF and at the required nonzero-BS block boundary, using the selected receive BS=8/STmin=5 ms. First CF uses SN=1; SN increments modulo 16 without reset at FC; final padding is excluded and only declared bytes are delivered. Only complete, error-free payload bytes reach UDS; failed/partial transfers produce the contracted result and no UDS request. An 8-byte Classical CAN FF establishes RX_DL=8; non-final CFs obey that length and only permitted final shortening/padding is accepted.
- **file:** test_ejad_units.c
- **inputs:** Receive segmented UDS requests requiring initial and nonzero-BS continuation CTS. Reassemble payload across CF SN 15→0 and a block boundary. Exercise valid SF and segmented transfers and inject a mid-transfer failure. Vary FF CAN_DL and subsequent CF CAN_DL.
- **test function:** test_rx_multiblock_sequence_wrap_and_reassembly

### UT-RX-REASSEMBLY-SEQUENCE-AND-RECOVERY · Rx reassembly sequence and recovery

Rx reassembly sequence and recovery. Use physical CAN frames and inspect exact PCI, addressing, padding, sequence and errors. No partial dispatch or functional-addressing claim.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-MESSAGE-CHK-SYS-TP-SN-ERROR", "VO-C-TRANSPORT-MESSAGE"]
- **expected:** Abort with N_WRONG_SN, deliver no partial request, and recover for the next valid transfer.
- **file:** test_ejad_units.c
- **inputs:** Inject duplicate, skipped, or out-of-order awaited CF, then a fresh valid request.
- **test function:** test_rx_reassembly_sequence_and_recovery

### UT-RX-REPLACE-AND-SHORT-CF · Rx replace and short cf

Rx replace and short cf. Use physical CAN frames and inspect exact PCI, addressing, padding, sequence and errors. No partial dispatch or functional-addressing claim.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-SYS-TP-UNEXPECTED-RX", "SR-TRANSPORT-MESSAGE-CHK-FF-INVALID-LENGTH", "SR-TRANSPORT-MESSAGE-CHK-SYS-TP-RXDL"]
- **expected:** Same-path valid SF/physical FF terminates old reception with N_UNEXP_PDU then starts new; unawaited CF/unknown is ignored; half-duplex unexpected FC is ignored. Ignore invalid FF without sending FC and without upper-layer delivery. An 8-byte Classical CAN FF establishes RX_DL=8; non-final CFs obey that length and only permitted final shortening/padding is accepted.
- **file:** test_ejad_units.c
- **inputs:** Inject a new SF/FF, awaited/unawaited CF, unknown PDU, or FC during reception. Inject FF with CAN_DL<8, FF_DL below minimum, or invalid escape length <=4095. Vary FF CAN_DL and subsequent CF CAN_DL.
- **test function:** test_rx_replace_and_short_cf

### UT-RX-SINGLE-FRAME-LOWER-AND-UPPER-PAYLOAD-SIZES · Rx single frame lower and upper payload sizes

Rx single frame lower and upper payload sizes. Use physical CAN frames and inspect exact PCI, addressing, padding, sequence and errors. No partial dispatch or functional-addressing claim.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-MESSAGE-CHK-SYS-TP-SF", "SR-UDS-COMMON-CHK-UDS-UNKNOWN-SID"]
- **expected:** Lengths 1–7 use SF with exact SF_DL; length 8 uses FF. Return negative response 7F, original SID, NRC 11.
- **file:** test_ejad_units.c
- **inputs:** Send payload lengths 1, 7, and 8 bytes on Classical CAN. Send an unsupported SID in a complete physical request.
- **test function:** test_rx_single_frame_lower_and_upper_payload_sizes

### UT-SECURITY-ERRORS-AND-LOCKOUT-BOUNDARIES · Security errors and lockout boundaries

Security errors and lockout boundaries. Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-SECURITY-CHK-SA-FAILED-OTHER-LEVEL", "SR-SECURITY-CHK-SA-KEY-WITHOUT-SEED", "SR-SECURITY-CHK-SA-SEED-DURING-LOCKOUT", "SR-SECURITY-CHK-SA-SEED-EXTRA-DATA", "SR-SECURITY-CHK-SA-UNSUPPORTED-TYPE", "SR-SECURITY-CHK-SA-WRONG-KEY-BELOW-THRESHOLD", "SR-SECURITY-CHK-SA-WRONG-KEY-THRESHOLD", "SR-SECURITY-CHK-SYS-SA-DELAY-RESET"]
- **expected:** No second-level request is accepted; no other-level unlock behavior is claimed. Reject with NRC 24 and do not unlock. Return NRC 37; remain locked until delay is known to have expired. Return NRC 13; do not issue or retain a seed. Return NRC 12; do not compare a key or change unlock/failure state. Each attempt returns NRC 35 and consumes its seed; the active-level failure count advances to two and no lockout starts before the third failure. Return NRC 36, increment that level counter and start the 10000 ms delay. Delay activates at selected threshold; restart with prior failure or indeterminate history conservatively enforces delay; success clears restart-delay indication; no early unlock.
- **file:** test_ejad_units.c
- **inputs:** No second security level is configured in this profile. Send key without a current matching requestSeed. Request seed while 10000 ms delay remains active. Send requestSeed type 01 with one or more extra securityAccessDataRecord bytes. Send a well-formed SecurityAccess request with unsupported securityAccessType. Request a fresh seed and send a well-formed wrong key for attempts one and two, each in sequence. Send the third well-formed wrong key in the active level. Reach failed-key threshold, restart in locked state, then test delay boundary.
- **test function:** test_security_errors_and_lockout_boundaries

### UT-SECURITY-SEED-AND-KEY · Security seed and key

Security seed and key. Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-SECURITY-CHK-SA-SEED-CONDITION", "SR-SECURITY-CHK-SA-SEED-RESPONSE", "SR-SECURITY-CHK-SA-SEED-UNLOCKED", "SR-SECURITY-CHK-SA-VALID-KEY", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SID", "VO-C-SECURITY"]
- **expected:** Return NRC 22. No vehicle condition is configured for this exercise profile. Return exactly 67 01 01 02 03 04. Return all-zero four-byte seed. For seed '01 02 03 04', send key 'A4 A7 A6 A1'. Return exactly '67 02' (two bytes), unlock only level 01, reset its failed-attempt counter and clear its active seed/delay indication. Use response SIDs 50, 67, 62 and 71 for 10, 27, 22 and 31 respectively. Scope review only for unconfigured conditions and ledger assertions. No dynamic NRC 22 or subfunction-only NRC 7E path claimed.
- **file:** test_ejad_units.c
- **inputs:** Request seed when a configured seed precondition is unsatisfied. Request seed for locked level 01. Request seed for already unlocked level 01. Send key A4 A7 A6 A1 for seed 01 02 03 04. Send one supported positive request for each selected service.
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

Session rejected requests. Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-SESSION-CHK-DSC-LENGTH", "SR-SESSION-CHK-DSC-SWITCH-REJECT", "SR-SESSION-CHK-DSC-UNSUPPORTED-SESSION", "SR-UDS-COMMON-CHK-UDS-SUB-UNSUPPORTED"]
- **expected:** Return NRC 13. Transmit applicable negative response and retain the active session. Return NRC 12; reserved values have no manufacturer-specific assignment. Return NRC 12 after common checks and before active-session eligibility.
- **file:** test_ejad_units.c
- **inputs:** Send DiagnosticSessionControl with missing or extra request bytes. Request unsupported/reserved transition. Request reserved/unsupported session value with correct length. Send a well-formed unsupported subfunction.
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

Session start confirmation and suppression. Compare response bytes and state with the active service, session and permission matrix. Confirm NRC precedence and retained result isolation. Review conditional checks separately where no operating condition or subfunction-only restriction exists.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-SESSION-CHK-DSC-CONDITIONS", "SR-SESSION-CHK-DSC-STARTUP", "SR-SESSION-CHK-DSC-SWITCH-SUCCESS", "SR-SESSION-CHK-DSC-TRANSITION-DEFAULT", "SR-SESSION-CHK-DSC-TRANSITION-TO-EXT", "SR-SESSION-CHK-PERMISSION-10", "SR-SESSION-CHK-SYS-DSC-REQUEST", "SR-SESSION-CHK-SYS-DSC-RESPONSE", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SENT", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SID", "SR-UDS-COMMON-CHK-UDS-POSITIVE-SUPPRESSED", "VO-C-SESSION"]
- **expected:** Return NRC 22 and retain the current session. No vehicle interlock condition is configured by this profile. Exactly one session is active and it is defaultSession 01. Transmit the positive response with old protocol timings through completion, then activate new-session timings. Stop configured events (none selected), relock security, clear unsupported session-dependent behavior and reset session state; retain long-term data. Apply entry reinitialization and destination-session service set; no unsupported service state is enabled. Accept selected session requests in both sessions, subject to exact session type validation. Decode one session-type byte; bits 6–0 select 01/03 and bit 7 suppression; no data parameters; reserved values have no assigned manufacturer meaning. For sent positive response emit 0x50, echoed bits 6–0, P2=0x0032 and P2*=0x01F4 in big-endian; fields denote 50 ms and 5000 ms. Transmit the positive response. Use response SIDs 50, 67, 62 and 71 for 10, 27, 22 and 31 respectively. Do not transmit the positive response. Scope review only for unconfigured conditions and ledger assertions. No dynamic NRC 22 or subfunction-only NRC 7E path claimed.
- **file:** test_ejad_units.c
- **inputs:** Exercise a session transition only if a reviewed configured transition condition is unsatisfied. Start the server and observe its active session. Request transition from default to extended session. Switch extended session back to default. Switch default to extended session. Send SID 10 in default and extended sessions. Send SID 0x10 with suppression/session bits and extra or missing bytes. Request default and extended session and inspect raw response. Send an otherwise-successful physical subfunction request with suppression bit 0. Send one supported positive request for each selected service. Send an otherwise-successful physical subfunction request with suppression bit 1.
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

Synthetic source absent and clear. Inspect the RH-01 hypothetical AB-01 scope, current review ledger and synthetic-only data paths alongside the vectors. No physical effects, real safety classification or acceptance claim. Check original sample identity, byte order and unavailable freshness.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-CLOCK/synthetic_observation:unavailable"]
- **expected:** If no sample is supplied, encode the no-sample vector. If a sample is present but incomplete, malformed or out of range, discard all its values and encode the present-invalid vector. In all cases clock health remains unavailable: bit3=0, bit2=0, age=0xFFFF.
- **file:** test_ejad_units.c
- **inputs:** synthetic source absent and clear
- **test function:** test_synthetic_source_absent_and_clear

### UT-SYNTHETIC-SOURCE-ATOMIC-VALUES · Synthetic source atomic values

Synthetic source atomic values. Inspect the RH-01 hypothetical AB-01 scope, current review ledger and synthetic-only data paths alongside the vectors. No physical effects, real safety classification or acceptance claim. Check original sample identity, byte order and unavailable freshness.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-CLOCK/synthetic_observation:valid"]
- **expected:** All required sample fields are present, structurally complete and in range: demand 0–100%, rotation 0–5000 rpm, temperature −400..1500 deci°C; acquisition sequence is u16. Timestamp is retained in the synthetic CLOCK_MONOTONIC domain but is not used to assert age/freshness.
- **file:** test_ejad_units.c
- **inputs:** synthetic source atomic values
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

Tx adapts changed cts policy. Separate received WAIT from receiver WAIT exhaustion. Check confirmation order, pacing, expiry and recovery. Injected times demonstrate logical sequencing only. Physical timing and peer observations require later evidence.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-SYS-TP-FC-PARAMETER-POLICY"]
- **expected:** Sender adapts each CTS; server’s own BS/STmin remain the proposed fixed (8, 5 ms) policy across receive FCs.
- **file:** test_ejad_units.c
- **inputs:** Change peer BS/STmin between CTS frames during one response.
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

Tx block size eight finishes short final block. Separate received WAIT from receiver WAIT exhaustion. Check confirmation order, pacing, expiry and recovery. Injected times demonstrate logical sequencing only. Physical timing and peer observations require later evidence.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-FC-SENDER-CTS"]
- **expected:** Obey each received CTS: BS=0 sends all remaining CFs; BS=1–255 waits at the block boundary; final block may be shorter.
- **file:** test_ejad_units.c
- **inputs:** Transmit a segmented UDS response after peer CTS values BS=0, 1, 8 and a short final block.
- **test function:** test_tx_block_size_eight_finishes_short_final_block

### UT-TX-FLOW-CONTROL-BLOCK-SIZE-AND-RESERVED-STMIN · Tx flow control block size and reserved stmin

Tx flow control block size and reserved stmin. Separate received WAIT from receiver WAIT exhaustion. Check confirmation order, pacing, expiry and recovery. Injected times demonstrate logical sequencing only. Physical timing and peer observations require later evidence.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-FC-SENDER-CTS", "SR-TRANSPORT-FLOW-CHK-SYS-TP-STMIN-RESERVED", "VO-C-TRANSPORT-FLOW"]
- **expected:** Obey each received CTS: BS=0 sends all remaining CFs; BS=1–255 waits at the block boundary; final block may be shorter. Use 127 ms for the rest of the active transfer; do not set zero delay or misclassify as invalid FlowStatus.
- **file:** test_ejad_units.c
- **inputs:** Transmit a segmented UDS response after peer CTS values BS=0, 1, 8 and a short final block. Inject reserved STmin values 0x80–0xF0 and 0xFA–0xFF.
- **test function:** test_tx_flow_control_block_size_and_reserved_stmin

### UT-TX-TIMER-RESTARTS-FOR-LONG-VALID-TRANSFER · Tx timer restarts for long valid transfer

Tx timer restarts for long valid transfer. Separate received WAIT from receiver WAIT exhaustion. Check confirmation order, pacing, expiry and recovery. Injected times demonstrate logical sequencing only. Physical timing and peer observations require later evidence.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-FC-SENDER-CTS", "VO-C-TRANSPORT-TIMERS"]
- **expected:** Obey each received CTS: BS=0 sends all remaining CFs; BS=1–255 waits at the block boundary; final block may be shorter.
- **file:** test_ejad_units.c
- **inputs:** Transmit a segmented UDS response after peer CTS values BS=0, 1, 8 and a short final block.
- **test function:** test_tx_timer_restarts_for_long_valid_transfer

### UT-TX-WAIT-INVALID-FS-AND-OVERFLOW · Tx wait invalid fs and overflow

Tx wait invalid fs and overflow. Separate received WAIT from receiver WAIT exhaustion. Check confirmation order, pacing, expiry and recovery. Injected times demonstrate logical sequencing only. Physical timing and peer observations require later evidence.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-FC-SENDER-OVERFLOW", "SR-TRANSPORT-FLOW-CHK-SYS-TP-FS-ERROR"]
- **expected:** Abort transmission and report N_BUFFER_OVFLW; ignore BS/STmin fields. Abort and report N_INVALID_FS; do not treat as CTS, WAIT, or overflow.
- **file:** test_ejad_units.c
- **inputs:** Receive peer FC.OVFLW during an active segmented response. Inject reserved FC FlowStatus 3–15 during active transmission.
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

Unexpected cf and fc are ignored while idle. Use physical CAN frames and inspect exact PCI, addressing, padding, sequence and errors. No partial dispatch or functional-addressing claim.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-SYS-TP-UNEXPECTED-IDLE"]
- **expected:** Valid same-path SF/physical FF can start reception; unexpected CF/FC/unknown and functional FF are ignored; unrelated identity does not disturb state.
- **file:** test_ejad_units.c
- **inputs:** Inject valid SF/FF and unexpected CF/FC/unknown PDU while idle on same or unrelated N_AI.
- **test function:** test_unexpected_cf_and_fc_are_ignored_while_idle

### UT-UNEXPECTED-FC-IGNORED-DURING-RECEIVE · Unexpected fc ignored during receive

Unexpected fc ignored during receive. Use physical CAN frames and inspect exact PCI, addressing, padding, sequence and errors. No partial dispatch or functional-addressing claim.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-SYS-TP-UNEXPECTED-RX"]
- **expected:** Same-path valid SF/physical FF terminates old reception with N_UNEXP_PDU then starts new; unawaited CF/unknown is ignored; half-duplex unexpected FC is ignored.
- **file:** test_ejad_units.c
- **inputs:** Inject a new SF/FF, awaited/unawaited CF, unknown PDU, or FC during reception.
- **test function:** test_unexpected_fc_ignored_during_receive

### UT-UNEXPECTED-SF-IGNORED-DURING-TRANSMIT · Unexpected sf ignored during transmit

Unexpected sf ignored during transmit. Use physical CAN frames and inspect exact PCI, addressing, padding, sequence and errors. No partial dispatch or functional-addressing claim.

Kind: `unit_test_case` · Owner: `seif`

- **covers:** ["SR-TRANSPORT-FLOW-CHK-SYS-TP-UNEXPECTED-TX"]
- **expected:** Apply the selected half-duplex rule: ignore incoming SF/FF/CF as specified and route valid FC to the active sender; malformed FC follows its specific error rule.
- **file:** test_ejad_units.c
- **inputs:** Inject SF/FF/CF/FC during active response transmission.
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
| UT-PEER-IS-EXTERNAL | realizes | MEASURE-BUILD |  |
| UT-PEER-IS-EXTERNAL | derives_from | VO-C-CLIENT |  |
| UT-BUILD-INSPECTION-SNAPSHOT | realizes | MEASURE-BUILD |  |
| UT-BUILD-INSPECTION-SNAPSHOT | derives_from | SR-CLIENT |  |
| UT-BUILD-INSPECTION-SNAPSHOT | derives_from | SR-PLATFORM |  |
| UT-BUILD-INSPECTION-SNAPSHOT | derives_from | VO-C-CLIENT |  |
| UT-REVIEW-LEDGER-SNAPSHOT | realizes | MEASURE-BUILD |  |
| UT-REVIEW-LEDGER-SNAPSHOT | derives_from | SR-BOUNDARY |  |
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
| UT-BOUNDARY-IS-SYNTHETIC-ONLY | realizes | MEASURE-OBS |  |
| UT-BOUNDARY-IS-SYNTHETIC-ONLY | derives_from | ALLOC-MODEL-REAL-CONFUSION |  |
| UT-BOUNDARY-IS-SYNTHETIC-ONLY | derives_from | SR-BOUNDARY |  |
| UT-BOUNDARY-IS-SYNTHETIC-ONLY | derives_from | SR-ROUTINE |  |
| UT-BOUNDARY-IS-SYNTHETIC-ONLY | derives_from | VO-C-BOUNDARY |  |
| UT-SYNTHETIC-SOURCE-ABSENT-AND-CLEAR | realizes | MEASURE-OBS |  |
| UT-SYNTHETIC-SOURCE-ABSENT-AND-CLEAR | derives_from | SR-CLOCK |  |
| UT-SYNTHETIC-SOURCE-ATOMIC-VALUES | realizes | MEASURE-OBS |  |
| UT-SYNTHETIC-SOURCE-ATOMIC-VALUES | derives_from | SR-CLOCK |  |
| UT-F1A0-ABSENT-EXACT-VECTOR | realizes | MEASURE-OBS |  |
| UT-F1A0-ABSENT-EXACT-VECTOR | derives_from | SR-CLOCK |  |
| UT-F1A0-ABSENT-EXACT-VECTOR | derives_from | SR-DID |  |
| UT-F1A0-ABSENT-EXACT-VECTOR | derives_from | VO-C-CLOCK |  |
| UT-F1A0-PRESENT-INVALID-VECTORS | realizes | MEASURE-OBS |  |
| UT-F1A0-PRESENT-INVALID-VECTORS | derives_from | SR-CLOCK |  |
| UT-F1A0-PRESENT-INVALID-VECTORS | derives_from | SR-DID |  |
| UT-F1A0-VALID-BOUNDARIES-AND-VECTOR | realizes | MEASURE-OBS |  |
| UT-F1A0-VALID-BOUNDARIES-AND-VECTOR | derives_from | SR-CLOCK |  |
| UT-F1A0-VALID-BOUNDARIES-AND-VECTOR | derives_from | SR-DID |  |
| UT-F1A0-VALID-BOUNDARIES-AND-VECTOR | derives_from | SR-SESSION |  |
| UT-F1A0-SESSION-AND-SECURITY-GATES | realizes | MEASURE-OBS |  |
| UT-F1A0-SESSION-AND-SECURITY-GATES | derives_from | SR-DID |  |
| UT-F1A0-SESSION-AND-SECURITY-GATES | derives_from | SR-SESSION |  |
| UT-DID-GRAMMAR-ORDER-AND-MIXED-SUPPORT | realizes | MEASURE-OBS |  |
| UT-DID-GRAMMAR-ORDER-AND-MIXED-SUPPORT | derives_from | SR-DID |  |
| UT-DID-GRAMMAR-ORDER-AND-MIXED-SUPPORT | derives_from | SR-SESSION |  |
| UT-DID-GRAMMAR-ORDER-AND-MIXED-SUPPORT | derives_from | VO-C-DID |  |
| UT-DID-COUNT-AND-RESPONSE-SIZE-BOUNDARIES | realizes | MEASURE-OBS |  |
| UT-DID-COUNT-AND-RESPONSE-SIZE-BOUNDARIES | derives_from | SR-DID |  |
| UT-F1A0-CLOCK-UNAVAILABLE-AGE-BOUNDARIES | realizes | MEASURE-OBS |  |
| UT-F1A0-CLOCK-UNAVAILABLE-AGE-BOUNDARIES | derives_from | ALLOC-FALSE-COOLING-EVIDENCE |  |
| UT-F1A0-CLOCK-UNAVAILABLE-AGE-BOUNDARIES | derives_from | SR-BOUNDARY |  |
| UT-F1A0-CLOCK-UNAVAILABLE-AGE-BOUNDARIES | derives_from | SR-CLOCK |  |
| UT-F1A0-CLOCK-UNAVAILABLE-AGE-BOUNDARIES | derives_from | VO-C-CLOCK |  |
| UT-F190-EXACT-CAPACITY | realizes | MEASURE-OBS |  |
| UT-F190-EXACT-CAPACITY | derives_from | SR-DID |  |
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
| UT-SESSION-START-CONFIRMATION-AND-SUPPRESSION | realizes | MEASURE-SERVICES |  |
| UT-SESSION-START-CONFIRMATION-AND-SUPPRESSION | derives_from | SR-SESSION |  |
| UT-SESSION-START-CONFIRMATION-AND-SUPPRESSION | derives_from | SR-UDS-COMMON |  |
| UT-SESSION-START-CONFIRMATION-AND-SUPPRESSION | derives_from | VO-C-SESSION |  |
| UT-SESSION-REJECTED-REQUESTS | realizes | MEASURE-SERVICES |  |
| UT-SESSION-REJECTED-REQUESTS | derives_from | SR-SESSION |  |
| UT-SESSION-REJECTED-REQUESTS | derives_from | SR-UDS-COMMON |  |
| UT-SESSION-EXPIRY-TRANSITION | realizes | MEASURE-SERVICES |  |
| UT-SESSION-EXPIRY-TRANSITION | derives_from | SR-SESSION |  |
| UT-SECURITY-SEED-AND-KEY | realizes | MEASURE-SERVICES |  |
| UT-SECURITY-SEED-AND-KEY | derives_from | SR-SECURITY |  |
| UT-SECURITY-SEED-AND-KEY | derives_from | SR-UDS-COMMON |  |
| UT-SECURITY-SEED-AND-KEY | derives_from | VO-C-SECURITY |  |
| UT-SECURITY-ERRORS-AND-LOCKOUT-BOUNDARIES | realizes | MEASURE-SERVICES |  |
| UT-SECURITY-ERRORS-AND-LOCKOUT-BOUNDARIES | derives_from | SR-SECURITY |  |
| UT-ROUTINE-SUM-START-RESULTS-AND-UNAVAILABLE | realizes | MEASURE-SERVICES |  |
| UT-ROUTINE-SUM-START-RESULTS-AND-UNAVAILABLE | derives_from | SR-ROUTINE |  |
| UT-ROUTINE-SUM-START-RESULTS-AND-UNAVAILABLE | derives_from | SR-SESSION |  |
| UT-ROUTINE-SUM-START-RESULTS-AND-UNAVAILABLE | derives_from | SR-UDS-COMMON |  |
| UT-ROUTINE-SUM-START-RESULTS-AND-UNAVAILABLE | derives_from | VO-C-ROUTINE |  |
| UT-ROUTINE-SUM-START-RESULTS-AND-UNAVAILABLE | derives_from | VO-C-ROUTINE-RESULTS |  |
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
| UT-ROUTINE-VALIDATION-AND-ISOLATION | realizes | MEASURE-SERVICES |  |
| UT-ROUTINE-VALIDATION-AND-ISOLATION | derives_from | SR-ROUTINE |  |
| UT-ROUTINE-VALIDATION-AND-ISOLATION | derives_from | SR-SESSION |  |
| UT-ROUTINE-SUPPRESSED-POSITIVE-NEGATIVE-RETAINED | realizes | MEASURE-SERVICES |  |
| UT-ROUTINE-SUPPRESSED-POSITIVE-NEGATIVE-RETAINED | derives_from | SR-UDS-COMMON |  |
| UT-UDS-COMMON-NEGATIVE-AND-SUPPRESSION | realizes | MEASURE-SERVICES |  |
| UT-UDS-COMMON-NEGATIVE-AND-SUPPRESSION | derives_from | SR-UDS-COMMON |  |
| UT-UDS-COMMON-NEGATIVE-AND-SUPPRESSION | derives_from | VO-C-UDS-COMMON |  |
| UT-PENDING-SEED-DIFFERENT-SEND-KEY | realizes | MEASURE-SERVICES |  |
| UT-PENDING-SEED-DIFFERENT-SEND-KEY | derives_from | SR-SECURITY |  |
| UT-MALFORMED-PENDING-KEY | realizes | MEASURE-SERVICES |  |
| UT-MALFORMED-PENDING-KEY | derives_from | SR-SECURITY |  |
| UT-RESTART-DELAY-DIAGNOSTICS | realizes | MEASURE-SERVICES |  |
| UT-RESTART-DELAY-DIAGNOSTICS | derives_from | SR-SECURITY |  |
| UT-RESTART-DELAY-DIAGNOSTICS | derives_from | SR-SESSION |  |
| UT-SESSION-SERVICE-ELIGIBILITY | realizes | MEASURE-SERVICES |  |
| UT-SESSION-SERVICE-ELIGIBILITY | derives_from | SR-SESSION |  |
| UT-SESSION-SERVICE-ELIGIBILITY | derives_from | SR-UDS-COMMON |  |
| UT-ROUTINE-PERMISSIONS | realizes | MEASURE-SERVICES |  |
| UT-ROUTINE-PERMISSIONS | derives_from | SR-ROUTINE |  |
| UT-ROUTINE-PERMISSIONS | derives_from | SR-SESSION |  |
| UT-SESSION-REENTRY-RETAINS-MODEL-CONTEXT | realizes | MEASURE-SERVICES |  |
| UT-SESSION-REENTRY-RETAINS-MODEL-CONTEXT | derives_from | SR-SESSION |  |
| UT-STARTUP-DELAY-CLOCK-UNITS | realizes | MEASURE-SERVICES |  |
| UT-STARTUP-DELAY-CLOCK-UNITS | derives_from | SR-SECURITY |  |
| UT-WRONG-KEY-TYPES-AND-RESERVED | realizes | MEASURE-SERVICES |  |
| UT-WRONG-KEY-TYPES-AND-RESERVED | derives_from | SR-SECURITY |  |
| UT-COMPLETE-ROUTINE-GRAMMAR | realizes | MEASURE-SERVICES |  |
| UT-COMPLETE-ROUTINE-GRAMMAR | derives_from | SR-ROUTINE |  |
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
| UT-PLATFORM-IDS-AND-PADDING | realizes | MEASURE-CAN |  |
| UT-PLATFORM-IDS-AND-PADDING | derives_from | SR-PLATFORM |  |
| UT-PLATFORM-IDS-AND-PADDING | derives_from | VO-C-PLATFORM |  |
| UT-RX-MALFORMED-SINGLE-FRAMES-ARE-IGNORED | realizes | MEASURE-CAN |  |
| UT-RX-MALFORMED-SINGLE-FRAMES-ARE-IGNORED | derives_from | SR-PLATFORM |  |
| UT-RX-MALFORMED-SINGLE-FRAMES-ARE-IGNORED | derives_from | SR-TRANSPORT-MESSAGE |  |
| UT-RX-SINGLE-FRAME-LOWER-AND-UPPER-PAYLOAD-SIZES | realizes | MEASURE-CAN |  |
| UT-RX-SINGLE-FRAME-LOWER-AND-UPPER-PAYLOAD-SIZES | derives_from | SR-TRANSPORT-MESSAGE |  |
| UT-RX-SINGLE-FRAME-LOWER-AND-UPPER-PAYLOAD-SIZES | derives_from | SR-UDS-COMMON |  |
| UT-RX-FIRST-FRAME-LENGTHS-AND-OVERFLOW | realizes | MEASURE-CAN |  |
| UT-RX-FIRST-FRAME-LENGTHS-AND-OVERFLOW | derives_from | SR-TRANSPORT-FLOW |  |
| UT-RX-FIRST-FRAME-LENGTHS-AND-OVERFLOW | derives_from | SR-TRANSPORT-MESSAGE |  |
| UT-RX-FIRST-FRAME-LENGTHS-AND-OVERFLOW | derives_from | VO-C-TRANSPORT-MESSAGE |  |
| UT-RX-REASSEMBLY-SEQUENCE-AND-RECOVERY | realizes | MEASURE-CAN |  |
| UT-RX-REASSEMBLY-SEQUENCE-AND-RECOVERY | derives_from | SR-TRANSPORT-MESSAGE |  |
| UT-RX-REASSEMBLY-SEQUENCE-AND-RECOVERY | derives_from | VO-C-TRANSPORT-MESSAGE |  |
| UT-RX-MULTIBLOCK-SEQUENCE-WRAP-AND-REASSEMBLY | realizes | MEASURE-CAN |  |
| UT-RX-MULTIBLOCK-SEQUENCE-WRAP-AND-REASSEMBLY | derives_from | SR-TRANSPORT-FLOW |  |
| UT-RX-MULTIBLOCK-SEQUENCE-WRAP-AND-REASSEMBLY | derives_from | SR-TRANSPORT-MESSAGE |  |
| UT-RX-MULTIBLOCK-SEQUENCE-WRAP-AND-REASSEMBLY | derives_from | VO-C-TRANSPORT-MESSAGE |  |
| UT-TRANSPORT-TIMEOUT-AND-RECOVERY | realizes | MEASURE-CAN |  |
| UT-TRANSPORT-TIMEOUT-AND-RECOVERY | derives_from | SR-TRANSPORT-TIMERS |  |
| UT-TRANSPORT-TIMEOUT-AND-RECOVERY | derives_from | VO-C-TRANSPORT-TIMERS |  |
| UT-UNEXPECTED-CF-AND-FC-ARE-IGNORED-WHILE-IDLE | realizes | MEASURE-CAN |  |
| UT-UNEXPECTED-CF-AND-FC-ARE-IGNORED-WHILE-IDLE | derives_from | SR-TRANSPORT-FLOW |  |
| UT-UNEXPECTED-FC-IGNORED-DURING-RECEIVE | realizes | MEASURE-CAN |  |
| UT-UNEXPECTED-FC-IGNORED-DURING-RECEIVE | derives_from | SR-TRANSPORT-FLOW |  |
| UT-UNEXPECTED-SF-IGNORED-DURING-TRANSMIT | realizes | MEASURE-CAN |  |
| UT-UNEXPECTED-SF-IGNORED-DURING-TRANSMIT | derives_from | SR-TRANSPORT-FLOW |  |
| UT-PHYSICAL-PADDING | realizes | MEASURE-CAN |  |
| UT-PHYSICAL-PADDING | derives_from | SR-PLATFORM |  |
| UT-PHYSICAL-PADDING | derives_from | SR-UDS-COMMON |  |
| UT-RX-REPLACE-AND-SHORT-CF | realizes | MEASURE-CAN |  |
| UT-RX-REPLACE-AND-SHORT-CF | derives_from | SR-TRANSPORT-FLOW |  |
| UT-RX-REPLACE-AND-SHORT-CF | derives_from | SR-TRANSPORT-MESSAGE |  |
| UT-RESERVED-PCI | realizes | MEASURE-CAN |  |
| UT-RESERVED-PCI | derives_from | SR-TRANSPORT-MESSAGE |  |
| UT-CF-LAST-PAYLOAD-BYTE | realizes | MEASURE-CAN |  |
| UT-CF-LAST-PAYLOAD-BYTE | derives_from | SR-ROUTINE |  |
| UT-CF-LAST-PAYLOAD-BYTE | derives_from | SR-TRANSPORT-MESSAGE |  |
| UT-CF-NONZERO-PADDING-BLOCKS-DISPATCH | realizes | MEASURE-CAN |  |
| UT-CF-NONZERO-PADDING-BLOCKS-DISPATCH | derives_from | SR-PLATFORM |  |
| UT-CF-NONZERO-PADDING-BLOCKS-DISPATCH | derives_from | SR-TRANSPORT-MESSAGE |  |
| UT-COMPLETE-PAYLOAD-SERVICE-ALLOWLIST | realizes | MEASURE-CAN |  |
| UT-COMPLETE-PAYLOAD-SERVICE-ALLOWLIST | derives_from | SR-BOUNDARY |  |
| UT-COMPLETE-PAYLOAD-SERVICE-ALLOWLIST | derives_from | SR-UDS-COMMON |  |
| MEASURE-FLOW | verifies | SWU-C-PLATFORM |  |
| MEASURE-FLOW | verifies | SWU-C-ROUTINE |  |
| MEASURE-FLOW | verifies | SWU-C-TRANSPORT-FLOW |  |
| MEASURE-FLOW | verifies | SWU-C-TRANSPORT-MESSAGE |  |
| MEASURE-FLOW | verifies | SWU-C-TRANSPORT-TIMERS |  |
| MEASURE-FLOW | verifies | SWU-C-UDS-COMMON |  |
| MEASURE-FLOW | verifies | VO-C-TRANSPORT-FLOW |  |
| MEASURE-FLOW | verifies | VO-C-TRANSPORT-TIMERS |  |
| UT-TX-FLOW-CONTROL-BLOCK-SIZE-AND-RESERVED-STMIN | realizes | MEASURE-FLOW |  |
| UT-TX-FLOW-CONTROL-BLOCK-SIZE-AND-RESERVED-STMIN | derives_from | SR-TRANSPORT-FLOW |  |
| UT-TX-FLOW-CONTROL-BLOCK-SIZE-AND-RESERVED-STMIN | derives_from | VO-C-TRANSPORT-FLOW |  |
| UT-TX-BLOCK-SIZE-EIGHT-FINISHES-SHORT-FINAL-BLOCK | realizes | MEASURE-FLOW |  |
| UT-TX-BLOCK-SIZE-EIGHT-FINISHES-SHORT-FINAL-BLOCK | derives_from | SR-TRANSPORT-FLOW |  |
| UT-TX-WAIT-INVALID-FS-AND-OVERFLOW | realizes | MEASURE-FLOW |  |
| UT-TX-WAIT-INVALID-FS-AND-OVERFLOW | derives_from | SR-TRANSPORT-FLOW |  |
| UT-N-AS-CONFIRMATION-FAILURE-AND-STATE-CLEANUP | realizes | MEASURE-FLOW |  |
| UT-N-AS-CONFIRMATION-FAILURE-AND-STATE-CLEANUP | derives_from | SR-TRANSPORT-TIMERS |  |
| UT-N-AS-CONFIRMATION-FAILURE-AND-STATE-CLEANUP | derives_from | VO-C-TRANSPORT-TIMERS |  |
| UT-N-BS-N-CR-BOUNDARIES-AND-PRIORITY | realizes | MEASURE-FLOW |  |
| UT-N-BS-N-CR-BOUNDARIES-AND-PRIORITY | derives_from | SR-TRANSPORT-TIMERS |  |
| UT-TX-TIMER-RESTARTS-FOR-LONG-VALID-TRANSFER | realizes | MEASURE-FLOW |  |
| UT-TX-TIMER-RESTARTS-FOR-LONG-VALID-TRANSFER | derives_from | SR-TRANSPORT-FLOW |  |
| UT-TX-TIMER-RESTARTS-FOR-LONG-VALID-TRANSFER | derives_from | VO-C-TRANSPORT-TIMERS |  |
| UT-FC-WAIT-RESTARTS-BS-AND-UNRELATED-FRAMES-FILTER | realizes | MEASURE-FLOW |  |
| UT-FC-WAIT-RESTARTS-BS-AND-UNRELATED-FRAMES-FILTER | derives_from | SR-PLATFORM |  |
| UT-FC-WAIT-RESTARTS-BS-AND-UNRELATED-FRAMES-FILTER | derives_from | SR-TRANSPORT-TIMERS |  |
| UT-RX-LATER-BLOCK-RESOURCE-LOSS-SENDS-WAIT | realizes | MEASURE-FLOW |  |
| UT-RX-LATER-BLOCK-RESOURCE-LOSS-SENDS-WAIT | derives_from | SR-TRANSPORT-FLOW |  |
| UT-RX-LATER-BLOCK-WAIT-EXHAUSTION-NO-FOURTH | realizes | MEASURE-FLOW |  |
| UT-RX-LATER-BLOCK-WAIT-EXHAUSTION-NO-FOURTH | derives_from | SR-TRANSPORT-FLOW |  |
| UT-RX-LATER-BLOCK-WAIT-EXHAUSTION-NO-FOURTH | derives_from | VO-C-TRANSPORT-FLOW |  |
| UT-RX-LATER-BLOCK-WAIT-RECOVERY-REQUIRES-CTS-CONFIRMATION | realizes | MEASURE-FLOW |  |
| UT-RX-LATER-BLOCK-WAIT-RECOVERY-REQUIRES-CTS-CONFIRMATION | derives_from | SR-TRANSPORT-FLOW |  |
| UT-TX-ALL-VALID-MILLISECOND-STMIN-ENCODINGS | realizes | MEASURE-FLOW |  |
| UT-TX-ALL-VALID-MILLISECOND-STMIN-ENCODINGS | derives_from | SR-TRANSPORT-FLOW |  |
| UT-TX-ALL-VALID-MICROSECOND-STMIN-ENCODINGS | realizes | MEASURE-FLOW |  |
| UT-TX-ALL-VALID-MICROSECOND-STMIN-ENCODINGS | derives_from | SR-TRANSPORT-FLOW |  |
| UT-FC-WAIT-THEN-CTS-RELEASES-SENDER | realizes | MEASURE-FLOW |  |
| UT-FC-WAIT-THEN-CTS-RELEASES-SENDER | derives_from | SR-TRANSPORT-FLOW |  |
| UT-TX-ADAPTS-CHANGED-CTS-POLICY | realizes | MEASURE-FLOW |  |
| UT-TX-ADAPTS-CHANGED-CTS-POLICY | derives_from | SR-TRANSPORT-FLOW |  |
| UT-INJECTED-RECEIVER-BR-AR-BUDGET | realizes | MEASURE-FLOW |  |
| UT-INJECTED-RECEIVER-BR-AR-BUDGET | derives_from | SR-TRANSPORT-TIMERS |  |
| UT-INJECTED-SENDER-CS-AS-BUDGET | realizes | MEASURE-FLOW |  |
| UT-INJECTED-SENDER-CS-AS-BUDGET | derives_from | SR-TRANSPORT-TIMERS |  |
| MEASURE-INSPECTION | verifies | SWU-C-CLIENT |  |
| MEASURE-INSPECTION | verifies | SWU-C-PLATFORM |  |
| MEASURE-INSPECTION | verifies | SWU-C-BOUNDARY |  |
| MEASURE-INSPECTION | verifies | VO-C-CLIENT |  |
| MEASURE-INSPECTION | verifies | VO-C-PLATFORM |  |
| MEASURE-INSPECTION | verifies | VO-C-BOUNDARY |  |

## Verification evidence

| Evidence | Recorded result |
|---|---|
| semantic_evaluation | {"findings": 0, "status": "not-run"} |
| unit_verification | {"case_results": {"pass": 66}, "details": "factory results RUN-6d381fd325fc48d1aaa0ce6817150f95 unit_verification", "environment": "host", "mutation": {"invalid": 0, "killed": 23, "not-run": 0, "score": 0.766667, "selected": 30, "survived": 7}, "snapshot_id": "127c88c1f2aaca0f2b3dfe349a34e5fcad738aa928ae5b9b95646b27dfef34d6", "static_analysis": "pass", "status": "pass"} |

Measured coverage follows its actual source scope. Mapped checks and missing fixtures are not executed passes.

## Open items and decisions

- {"blocking": true, "description": "UVF-d8f5fab3a721b391324f3284 · Mutant < → <= at src/ejad_server.c:268:13 survived UT-COMPLETE-PAYLOAD-SERVICE-ALLOWLIST, UT-SESSION-EXPIRY-TRANSITION, UT-SESSION-REENTRY-RETAINS-MODEL-CONTEXT, UT-SESSION-START-CONFIRMATION-AND-SUPPRESSION Next: justify it, add or correct a test, or route a fix to SWE.3."}
- {"blocking": true, "description": "UVF-a03a122c8a7d6300271dd408 · Mutant 0 → 1 at src/ejad_server.c:310:13 survived UT-SECURITY-SEED-AND-KEY Next: justify it, add or correct a test, or route a fix to SWE.3."}
- {"blocking": true, "description": "UVF-a472dd5788e70399cd1e7944 · Mutant == → != at src/ejad_server.c:407:25 survived UT-SESSION-SERVICE-ELIGIBILITY Next: justify it, add or correct a test, or route a fix to SWE.3."}
- {"blocking": true, "description": "UVF-37d7dbf4c32ee898e9952744 · Mutant < → <= at src/ejad_server.c:497:13 survived UT-COMPLETE-PAYLOAD-SERVICE-ALLOWLIST, UT-FC-WAIT-RESTARTS-BS-AND-UNRELATED-FRAMES-FILTER, UT-FC-WAIT-THEN-CTS-RELEASES-SENDER, UT-INJECTED-SENDER-CS-AS-BUDGET, UT-N-AS-CONFIRMATION-FAILURE-AND-STATE-CLEANUP, UT-N-BS-N-CR-BOUNDARIES-AND-PRIORITY, UT-PLATFORM-IDS-AND-PADDING, UT-TRANSPORT-TIMEOUT-AND-RECOVERY, UT-TX-ADAPTS-CHANGED-CTS-POLICY, UT-TX-ALL-VALID-MICROSECOND-STMIN-ENCODINGS, UT-TX-ALL-VALID-MILLISECOND-STMIN-ENCODINGS, UT-TX-BLOCK-SIZE-EIGHT-FINISHES-SHORT-FINAL-BLOCK, UT-TX-FLOW-CONTROL-BLOCK-SIZE-AND-RESERVED-STMIN, UT-TX-TIMER-RESTARTS-FOR-LONG-VALID-TRANSFER, UT-TX-WAIT-INVALID-FS-AND-OVERFLOW, UT-UNEXPECTED-SF-IGNORED-DURING-TRANSMIT Next: justify it, add or correct a test, or route a fix to SWE.3."}
- {"blocking": true, "description": "UVF-0d1eb45ffa9f4d9a1acb5c39 · Mutant 0U → 1U at src/ejad_server.c:525:26 survived UT-FC-WAIT-RESTARTS-BS-AND-UNRELATED-FRAMES-FILTER, UT-N-BS-N-CR-BOUNDARIES-AND-PRIORITY Next: justify it, add or correct a test, or route a fix to SWE.3."}
- {"blocking": true, "description": "UVF-f9774e2dfc4e7d4c7899c91a · Mutant 3U → 4U at src/ejad_server.c:583:33 survived UT-FC-WAIT-RESTARTS-BS-AND-UNRELATED-FRAMES-FILTER, UT-FC-WAIT-THEN-CTS-RELEASES-SENDER, UT-INJECTED-SENDER-CS-AS-BUDGET, UT-TX-ADAPTS-CHANGED-CTS-POLICY, UT-TX-ALL-VALID-MICROSECOND-STMIN-ENCODINGS, UT-TX-ALL-VALID-MILLISECOND-STMIN-ENCODINGS, UT-TX-BLOCK-SIZE-EIGHT-FINISHES-SHORT-FINAL-BLOCK, UT-TX-FLOW-CONTROL-BLOCK-SIZE-AND-RESERVED-STMIN, UT-TX-TIMER-RESTARTS-FOR-LONG-VALID-TRANSFER, UT-TX-WAIT-INVALID-FS-AND-OVERFLOW Next: justify it, add or correct a test, or route a fix to SWE.3."}
- {"blocking": true, "description": "UVF-3b424d0b841f7dfbcf7a590f · Mutant 0U → 1U at src/ejad_server.c:630:69 survived UT-CF-LAST-PAYLOAD-BYTE, UT-CF-NONZERO-PADDING-BLOCKS-DISPATCH, UT-FC-WAIT-RESTARTS-BS-AND-UNRELATED-FRAMES-FILTER, UT-FC-WAIT-THEN-CTS-RELEASES-SENDER, UT-INJECTED-RECEIVER-BR-AR-BUDGET, UT-INJECTED-SENDER-CS-AS-BUDGET, UT-N-BS-N-CR-BOUNDARIES-AND-PRIORITY, UT-RX-LATER-BLOCK-RESOURCE-LOSS-SENDS-WAIT, UT-RX-LATER-BLOCK-WAIT-EXHAUSTION-NO-FOURTH, UT-RX-LATER-BLOCK-WAIT-RECOVERY-REQUIRES-CTS-CONFIRMATION, UT-RX-MULTIBLOCK-SEQUENCE-WRAP-AND-REASSEMBLY, UT-RX-REASSEMBLY-SEQUENCE-AND-RECOVERY, UT-RX-REPLACE-AND-SHORT-CF, UT-SESSION-EXPIRY-TRANSITION, UT-SESSION-REENTRY-RETAINS-MODEL-CONTEXT, UT-SESSION-START-CONFIRMATION-AND-SUPPRESSION, UT-TRANSPORT-TIMEOUT-AND-RECOVERY, UT-TX-ADAPTS-CHANGED-CTS-POLICY, UT-TX-ALL-VALID-MICROSECOND-STMIN-ENCODINGS, UT-TX-ALL-VALID-MILLISECOND-STMIN-ENCODINGS, UT-TX-BLOCK-SIZE-EIGHT-FINISHES-SHORT-FINAL-BLOCK, UT-TX-FLOW-CONTROL-BLOCK-SIZE-AND-RESERVED-STMIN, UT-TX-TIMER-RESTARTS-FOR-LONG-VALID-TRANSFER, UT-TX-WAIT-INVALID-FS-AND-OVERFLOW, UT-UNEXPECTED-FC-IGNORED-DURING-RECEIVE, UT-UNEXPECTED-SF-IGNORED-DURING-TRANSMIT Next: justify it, add or correct a test, or route a fix to SWE.3."}
