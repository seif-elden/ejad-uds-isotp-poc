# plan-implementation — engineering work product

Document format: `ejad-stage-v1`

## Review identity

Status: **awaiting_evaluation**

Run: `RUN-7fe4e30be913426089c79ca3aa693758`

Exact submitted revision: `a4ac13cde3bb684a0df25db8cb305ca397ebe6014b86be39d46d9276364c43e4`

An approval applies to the recorded revision. Working-file edits and Git commits do not establish approval.

## Scope and inputs

Current workflow status: **awaiting_evaluation** · earlier baseline affected: **False**

Prerequisite reviews/work: none.

| Upstream stage | Approved run |
|---|---|
| analyze-safety | RUN-b44718a7cc364e1e8b2a4e7e82405702 |
| extract-reqs | RUN-212515d17acd4990a27bf10b67033e81 |
| prepare-safety-concept | RUN-11703cc3fc6a412296d1d1e51003fdd9 |
| scout-project | RUN-396598188ad34c37add847f9e9cf7b96 |
| swe1 | RUN-43490d88bfb74a179c561da0b5a325f7 |
| swe2 | RUN-b6f175d8f9554541809a7320229e1180 |

## Changes

8 engineering records. Exact revision and verification status are shown above.

## Engineering records

### TASK-ACCEPT · Assess external evidence and outstanding release checks

Keep external acceptance pending until seif separately executes and reviews the ten cases on an authorized bench. Reconcile all 134 planned checks with actual evidence and flag missing fixtures.

Kind: `implementation_task` · Owner: `seif`

- **acceptance:** Require reviewed raw request and response comparisons, expected silence or error outcomes, state and timing with mapped clock uncertainty. Preserve unresolved target timing and safety evidence holds. No release claim from host results.
- **depends on:** ["TASK-PEER"]
- **files:** ["tests/software/peer.py", "tests/software/cases.json", "tests/software/compare.py"]
- **priority:** P0
- **target stage:** swe6
- **verification:** Bind each verdict to case and check IDs, server candidate, executable, configuration, test and fixture hashes, versions, raw capture, timestamps and reviewer evidence. Keep missing evidence pending and rerun affected cases after corrections.

### TASK-BASE · Recheck the C build and external peer boundary

Preserve the approved C candidate 6911b78600d80fcd9debc0faaf454cc72836f7cdbe760204bb97b1832e55e1a2. Rebind the existing units to this plan. Change source only for a reproduced defect with a recorded correction and retest.

Kind: `implementation_task` · Owner: `seif`

- **acceptance:** Build and link C11 with /usr/bin/gcc. Use raw Classical CAN with physical RX 0x7E0 and TX 0x7E8, without kernel ISO-TP or a linked Python peer. Keep RH-01 synthetic and unrated under AB-01 with no physical actuation or safety confirmation.
- **depends on:** []
- **files:** ["src/ejad_server.c", "src/ejad_server.h", "Makefile", "src/ejad_main.c", "src/client_peer_boundary.h", "ejad_approved_contracts.h"]
- **priority:** P0
- **target stage:** swe3
- **verification:** Compare candidate and build inputs, retain compiler and linker logs and inspect the external declaration. Trace SWU-C-CLIENT to VO-C-CLIENT for the C boundary only.

### TASK-DATA · Recheck synthetic observations and routine stores

Trace F190 and F1A0 access and ordered reads, synthetic sample validation and independent RID 0201 and 0202 storage.

Kind: `implementation_task` · Owner: `seif`

- **acceptance:** Skip unsupported DIDs in mixed readable requests. Distinguish absent and invalid samples. Keep health and freshness bits clear and age FFFF. Retain demand zero after fan stop without changing the sum. Reject unavailable results with NRC 24.
- **depends on:** ["TASK-UDS"]
- **files:** ["src/ejad_server.c", "src/ejad_server.h"]
- **priority:** P1
- **target stage:** swe3
- **verification:** Compare exact vectors and both slots before and after start, stop, results, rejection and session exit. Check that every observation remains synthetic.

### TASK-JOIN · Verify the integrated request and response path

Drive the C adapter, transport, dispatcher and service interfaces together using controlled frames and time. Keep the peer outside the build.

Kind: `implementation_task` · Owner: `seif`

- **acceptance:** Only complete PDUs dispatch. Verify segmented replies, later-block resource loss and recovery, stale CF rejection, timeout cleanup and the next valid request. Confirm session relock and RID isolation across requests.
- **depends on:** ["TASK-UNIT"]
- **files:** ["tests/integration/test_ejad_integration.c"]
- **priority:** P0
- **target stage:** swe5
- **verification:** Retain ordered frames, confirmations, timer events, service state and expected versus observed bytes per scenario tied to the reviewed executable. Label simulated timings separately from bench measurements.

### TASK-PEER · Prepare independent acceptance fixtures

Prepare the separate Python peer and raw CAN fault injection and capture fixtures for all ten reviewed cases. Keep vcan0 provisioning outside this work.

Kind: `implementation_task` · Owner: `seif`

- **acceptance:** Check API compatibility for udsoncan 1.26.1 with standard_version=2013, can-isotp 2.0.7 and python-can 4.6.1. Map reviewed stimuli, bytes, states, timing and faults to ACC-UDS-POSITIVE, ACC-UDS-NEGATIVE, ACC-SESSION, ACC-SECURITY-KEY, ACC-SECURITY-DELAY, ACC-ISOTP-MULTIFRAME, ACC-ISOTP-FC, ACC-ISOTP-SEQUENCE, ACC-ISOTP-MALFORMED, ACC-ISOTP-TIMEOUT.
- **depends on:** ["TASK-JOIN"]
- **files:** ["tests/software/peer.py", "tests/software/cases.json"]
- **priority:** P1
- **target stage:** swe6
- **verification:** Retain environment versions, API checks, fixture hashes and expected vectors for independent review. Imports and fixture preparation confer no acceptance credit.

### TASK-TP · Recheck framing, flow control and timers

Trace the existing ISO-TP units from raw frames through confirmation to complete payload delivery. Reproduce the later-block WAIT regression on the pinned build.

Kind: `implementation_task` · Owner: `seif`

- **acceptance:** Enforce DLC 8, zero padding, sequence, 4095-byte limit, block size 8 and receiver STmin 5 ms. At resource loss allow three WAITs and no fourth. Recovery admits CF only after CTS confirmation. Preserve WAIT timer restarts and specified abort results.
- **depends on:** ["TASK-BASE"]
- **files:** ["src/ejad_server.c", "src/ejad_server.h", "tests/construction/LOCAL-SWE3-RX-WAIT-BLOCK-01/later_block_wait.c"]
- **priority:** P0
- **target stage:** swe3
- **verification:** Retain frozen harness, command, build identity, nine individual outcomes and exit status. The saved run has nine passes and zero failures. Compare fresh traces including N_As, N_Ar, N_Bs and N_Cr start, restart and expiry against the 1000–1500 ms window using simulated time.

### TASK-UDS · Recheck dispatch, session and demo security

Review complete-PDU dispatch and response handling against the permission matrix and demo security state machine.

Kind: `implementation_task` · Owner: `seif`

- **acceptance:** Preserve NRC order and positive-only suppression. Activate session changes after transmission. Restart S3 on complete physical messages and relock on 5000 ms inactivity. Preserve the 10000 ms demo delay across reset under the approved time rules.
- **depends on:** ["TASK-BASE"]
- **files:** ["src/ejad_server.c", "src/ejad_server.h"]
- **priority:** P0
- **target stage:** swe3
- **verification:** Record response bytes and before/after states for default, extended locked and extended unlocked requests, invalid keys, delay expiry and session reentry.

### TASK-UNIT · Verify the frozen C units

Resume the existing unit draft against the reviewed SWE.3 candidate. Map each applicable check to its unit and verification obligation.

Kind: `implementation_task` · Owner: `seif`

- **acceptance:** Exercise positive, boundary, malformed, timeout and recovery cases. For VO-C-CLIENT inspect compile and link inputs plus the declaration against SR-CLIENT-CHK-SYS-PROJECT-C-BOUNDARY. The macro alone cannot pass this check. No ACC execution credit is available here.
- **depends on:** ["TASK-TP", "TASK-DATA"]
- **files:** ["tests/unit/test_ejad_units.c", "src/client_peer_boundary.h", "Makefile"]
- **priority:** P0
- **target stage:** swe4
- **verification:** Retain per-check assertions, hashes, build inputs, unit logs and runtime verdicts including later-block WAIT recovery. Correct evidenced failures and rerun affected checks before integration.

## Prioritized implementation tasks

| Order | Task | Priority | Target stage | Dependencies | Files | Completion criterion | Verification |
|---|---|---|---|---|---|---|---|
| 1 | TASK-BASE | P0 | swe3 |  | src/ejad_server.c, src/ejad_server.h, Makefile, src/ejad_main.c, src/client_peer_boundary.h, ejad_approved_contracts.h | Build and link C11 with /usr/bin/gcc. Use raw Classical CAN with physical RX 0x7E0 and TX 0x7E8, without kernel ISO-TP or a linked Python peer. Keep RH-01 synthetic and unrated under AB-01 with no physical actuation or safety confirmation. | Compare candidate and build inputs, retain compiler and linker logs and inspect the external declaration. Trace SWU-C-CLIENT to VO-C-CLIENT for the C boundary only. |
| 2 | TASK-TP | P0 | swe3 | TASK-BASE | src/ejad_server.c, src/ejad_server.h, tests/construction/LOCAL-SWE3-RX-WAIT-BLOCK-01/later_block_wait.c | Enforce DLC 8, zero padding, sequence, 4095-byte limit, block size 8 and receiver STmin 5 ms. At resource loss allow three WAITs and no fourth. Recovery admits CF only after CTS confirmation. Preserve WAIT timer restarts and specified abort results. | Retain frozen harness, command, build identity, nine individual outcomes and exit status. The saved run has nine passes and zero failures. Compare fresh traces including N_As, N_Ar, N_Bs and N_Cr start, restart and expiry against the 1000–1500 ms window using simulated time. |
| 3 | TASK-UDS | P0 | swe3 | TASK-BASE | src/ejad_server.c, src/ejad_server.h | Preserve NRC order and positive-only suppression. Activate session changes after transmission. Restart S3 on complete physical messages and relock on 5000 ms inactivity. Preserve the 10000 ms demo delay across reset under the approved time rules. | Record response bytes and before/after states for default, extended locked and extended unlocked requests, invalid keys, delay expiry and session reentry. |
| 4 | TASK-DATA | P1 | swe3 | TASK-UDS | src/ejad_server.c, src/ejad_server.h | Skip unsupported DIDs in mixed readable requests. Distinguish absent and invalid samples. Keep health and freshness bits clear and age FFFF. Retain demand zero after fan stop without changing the sum. Reject unavailable results with NRC 24. | Compare exact vectors and both slots before and after start, stop, results, rejection and session exit. Check that every observation remains synthetic. |
| 5 | TASK-UNIT | P0 | swe4 | TASK-TP, TASK-DATA | tests/unit/test_ejad_units.c, src/client_peer_boundary.h, Makefile | Exercise positive, boundary, malformed, timeout and recovery cases. For VO-C-CLIENT inspect compile and link inputs plus the declaration against SR-CLIENT-CHK-SYS-PROJECT-C-BOUNDARY. The macro alone cannot pass this check. No ACC execution credit is available here. | Retain per-check assertions, hashes, build inputs, unit logs and runtime verdicts including later-block WAIT recovery. Correct evidenced failures and rerun affected checks before integration. |
| 6 | TASK-JOIN | P0 | swe5 | TASK-UNIT | tests/integration/test_ejad_integration.c | Only complete PDUs dispatch. Verify segmented replies, later-block resource loss and recovery, stale CF rejection, timeout cleanup and the next valid request. Confirm session relock and RID isolation across requests. | Retain ordered frames, confirmations, timer events, service state and expected versus observed bytes per scenario tied to the reviewed executable. Label simulated timings separately from bench measurements. |
| 7 | TASK-PEER | P1 | swe6 | TASK-JOIN | tests/software/peer.py, tests/software/cases.json | Check API compatibility for udsoncan 1.26.1 with standard_version=2013, can-isotp 2.0.7 and python-can 4.6.1. Map reviewed stimuli, bytes, states, timing and faults to ACC-UDS-POSITIVE, ACC-UDS-NEGATIVE, ACC-SESSION, ACC-SECURITY-KEY, ACC-SECURITY-DELAY, ACC-ISOTP-MULTIFRAME, ACC-ISOTP-FC, ACC-ISOTP-SEQUENCE, ACC-ISOTP-MALFORMED, ACC-ISOTP-TIMEOUT. | Retain environment versions, API checks, fixture hashes and expected vectors for independent review. Imports and fixture preparation confer no acceptance credit. |
| 8 | TASK-ACCEPT | P0 | swe6 | TASK-PEER | tests/software/peer.py, tests/software/cases.json, tests/software/compare.py | Require reviewed raw request and response comparisons, expected silence or error outcomes, state and timing with mapped clock uncertainty. Preserve unresolved target timing and safety evidence holds. No release claim from host results. | Bind each verdict to case and check IDs, server candidate, executable, configuration, test and fixture hashes, versions, raw capture, timestamps and reviewer evidence. Keep missing evidence pending and rerun affected cases after corrections. |

## Traceability

| Record | Relation | Target | Source evidence IDs |
|---|---|---|---|
| TASK-BASE | implements | C-PLATFORM |  |
| TASK-BASE | implements | SR-PLATFORM |  |
| TASK-BASE | implements | C-BOUNDARY |  |
| TASK-BASE | implements | SR-BOUNDARY |  |
| TASK-BASE | implements | C-CLIENT |  |
| TASK-BASE | implements | SR-CLIENT |  |
| TASK-TP | implements | C-TRANSPORT-MESSAGE |  |
| TASK-TP | implements | SR-TRANSPORT-MESSAGE |  |
| TASK-TP | implements | C-TRANSPORT-FLOW |  |
| TASK-TP | implements | SR-TRANSPORT-FLOW |  |
| TASK-TP | implements | C-TRANSPORT-TIMERS |  |
| TASK-TP | implements | SR-TRANSPORT-TIMERS |  |
| TASK-UDS | implements | C-UDS-COMMON |  |
| TASK-UDS | implements | SR-UDS-COMMON |  |
| TASK-UDS | implements | C-SESSION |  |
| TASK-UDS | implements | SR-SESSION |  |
| TASK-UDS | implements | C-SECURITY |  |
| TASK-UDS | implements | SR-SECURITY |  |
| TASK-DATA | implements | C-DID |  |
| TASK-DATA | implements | SR-DID |  |
| TASK-DATA | implements | C-CLOCK |  |
| TASK-DATA | implements | SR-CLOCK |  |
| TASK-DATA | implements | C-SYNTHETIC-SOURCE |  |
| TASK-DATA | implements | C-ROUTINE |  |
| TASK-DATA | implements | SR-ROUTINE |  |
| TASK-DATA | implements | C-ROUTINE-RESULTS |  |
| TASK-DATA | implements | C-BOUNDARY |  |
| TASK-DATA | implements | SR-BOUNDARY |  |
| TASK-UNIT | implements | C-PLATFORM |  |
| TASK-UNIT | implements | SR-PLATFORM |  |
| TASK-UNIT | implements | C-BOUNDARY |  |
| TASK-UNIT | implements | SR-BOUNDARY |  |
| TASK-UNIT | implements | C-CLIENT |  |
| TASK-UNIT | implements | SR-CLIENT |  |
| TASK-UNIT | implements | C-TRANSPORT-MESSAGE |  |
| TASK-UNIT | implements | SR-TRANSPORT-MESSAGE |  |
| TASK-UNIT | implements | C-TRANSPORT-FLOW |  |
| TASK-UNIT | implements | SR-TRANSPORT-FLOW |  |
| TASK-UNIT | implements | C-TRANSPORT-TIMERS |  |
| TASK-UNIT | implements | SR-TRANSPORT-TIMERS |  |
| TASK-UNIT | implements | C-UDS-COMMON |  |
| TASK-UNIT | implements | SR-UDS-COMMON |  |
| TASK-UNIT | implements | C-SESSION |  |
| TASK-UNIT | implements | SR-SESSION |  |
| TASK-UNIT | implements | C-SECURITY |  |
| TASK-UNIT | implements | SR-SECURITY |  |
| TASK-UNIT | implements | C-DID |  |
| TASK-UNIT | implements | SR-DID |  |
| TASK-UNIT | implements | C-CLOCK |  |
| TASK-UNIT | implements | SR-CLOCK |  |
| TASK-UNIT | implements | C-SYNTHETIC-SOURCE |  |
| TASK-UNIT | implements | C-ROUTINE |  |
| TASK-UNIT | implements | SR-ROUTINE |  |
| TASK-UNIT | implements | C-ROUTINE-RESULTS |  |
| TASK-JOIN | implements | C-PLATFORM |  |
| TASK-JOIN | implements | SR-PLATFORM |  |
| TASK-JOIN | implements | C-BOUNDARY |  |
| TASK-JOIN | implements | SR-BOUNDARY |  |
| TASK-JOIN | implements | C-CLIENT |  |
| TASK-JOIN | implements | SR-CLIENT |  |
| TASK-JOIN | implements | C-TRANSPORT-MESSAGE |  |
| TASK-JOIN | implements | SR-TRANSPORT-MESSAGE |  |
| TASK-JOIN | implements | C-TRANSPORT-FLOW |  |
| TASK-JOIN | implements | SR-TRANSPORT-FLOW |  |
| TASK-JOIN | implements | C-TRANSPORT-TIMERS |  |
| TASK-JOIN | implements | SR-TRANSPORT-TIMERS |  |
| TASK-JOIN | implements | C-UDS-COMMON |  |
| TASK-JOIN | implements | SR-UDS-COMMON |  |
| TASK-JOIN | implements | C-SESSION |  |
| TASK-JOIN | implements | SR-SESSION |  |
| TASK-JOIN | implements | C-SECURITY |  |
| TASK-JOIN | implements | SR-SECURITY |  |
| TASK-JOIN | implements | C-DID |  |
| TASK-JOIN | implements | SR-DID |  |
| TASK-JOIN | implements | C-CLOCK |  |
| TASK-JOIN | implements | SR-CLOCK |  |
| TASK-JOIN | implements | C-SYNTHETIC-SOURCE |  |
| TASK-JOIN | implements | C-ROUTINE |  |
| TASK-JOIN | implements | SR-ROUTINE |  |
| TASK-JOIN | implements | C-ROUTINE-RESULTS |  |
| TASK-PEER | implements | C-PLATFORM |  |
| TASK-PEER | implements | SR-PLATFORM |  |
| TASK-PEER | implements | C-BOUNDARY |  |
| TASK-PEER | implements | SR-BOUNDARY |  |
| TASK-PEER | implements | C-CLIENT |  |
| TASK-PEER | implements | SR-CLIENT |  |
| TASK-PEER | implements | C-TRANSPORT-MESSAGE |  |
| TASK-PEER | implements | SR-TRANSPORT-MESSAGE |  |
| TASK-PEER | implements | C-TRANSPORT-FLOW |  |
| TASK-PEER | implements | SR-TRANSPORT-FLOW |  |
| TASK-PEER | implements | C-TRANSPORT-TIMERS |  |
| TASK-PEER | implements | SR-TRANSPORT-TIMERS |  |
| TASK-PEER | implements | C-UDS-COMMON |  |
| TASK-PEER | implements | SR-UDS-COMMON |  |
| TASK-PEER | implements | C-SESSION |  |
| TASK-PEER | implements | SR-SESSION |  |
| TASK-PEER | implements | C-SECURITY |  |
| TASK-PEER | implements | SR-SECURITY |  |
| TASK-PEER | implements | C-DID |  |
| TASK-PEER | implements | SR-DID |  |
| TASK-PEER | implements | C-CLOCK |  |
| TASK-PEER | implements | SR-CLOCK |  |
| TASK-PEER | implements | C-SYNTHETIC-SOURCE |  |
| TASK-PEER | implements | C-ROUTINE |  |
| TASK-PEER | implements | SR-ROUTINE |  |
| TASK-PEER | implements | C-ROUTINE-RESULTS |  |
| TASK-ACCEPT | implements | C-PLATFORM |  |
| TASK-ACCEPT | implements | SR-PLATFORM |  |
| TASK-ACCEPT | implements | C-BOUNDARY |  |
| TASK-ACCEPT | implements | SR-BOUNDARY |  |
| TASK-ACCEPT | implements | C-CLIENT |  |
| TASK-ACCEPT | implements | SR-CLIENT |  |
| TASK-ACCEPT | implements | C-TRANSPORT-MESSAGE |  |
| TASK-ACCEPT | implements | SR-TRANSPORT-MESSAGE |  |
| TASK-ACCEPT | implements | C-TRANSPORT-FLOW |  |
| TASK-ACCEPT | implements | SR-TRANSPORT-FLOW |  |
| TASK-ACCEPT | implements | C-TRANSPORT-TIMERS |  |
| TASK-ACCEPT | implements | SR-TRANSPORT-TIMERS |  |
| TASK-ACCEPT | implements | C-UDS-COMMON |  |
| TASK-ACCEPT | implements | SR-UDS-COMMON |  |
| TASK-ACCEPT | implements | C-SESSION |  |
| TASK-ACCEPT | implements | SR-SESSION |  |
| TASK-ACCEPT | implements | C-SECURITY |  |
| TASK-ACCEPT | implements | SR-SECURITY |  |
| TASK-ACCEPT | implements | C-DID |  |
| TASK-ACCEPT | implements | SR-DID |  |
| TASK-ACCEPT | implements | C-CLOCK |  |
| TASK-ACCEPT | implements | SR-CLOCK |  |
| TASK-ACCEPT | implements | C-SYNTHETIC-SOURCE |  |
| TASK-ACCEPT | implements | C-ROUTINE |  |
| TASK-ACCEPT | implements | SR-ROUTINE |  |
| TASK-ACCEPT | implements | C-ROUTINE-RESULTS |  |

## Verification evidence

| Evidence | Recorded result |
|---|---|
| documentation_quality | {"advisories": [], "errors": [], "records": 8, "status": "pass"} |
| semantic_evaluation | {"findings": 0, "status": "pending"} |

Measured coverage follows its actual source scope. Mapped checks and missing fixtures are not executed passes.

## Open items and decisions

No new item recorded in this document; inherited holds remain governed by the runtime.
