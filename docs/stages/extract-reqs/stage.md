# extract-reqs — engineering work product

Document format: `ejad-stage-v1`

## Review identity

Status: **approved**

Run: `RUN-212515d17acd4990a27bf10b67033e81`

Exact submitted revision: `cc8a340b1636fbf4c3dbf645da0e725b5252aeaaa33d4991b338d2daad0d72be`

An approval applies to the recorded revision. Working-file edits and Git commits do not establish approval.

## Scope and inputs

Current workflow status: **approved** · earlier baseline affected: **False**

Prerequisite reviews/work: none.

| Upstream stage | Approved run |
|---|---|
| scout-project | RUN-396598188ad34c37add847f9e9cf7b96 |

## Changes

73 engineering records. Exact revision and verification status are shown above.

## Engineering records

### IF-CAN-BENCH · Bench CAN frame boundary

Exchange Classical CAN frames on the initial diagnostic CAN path.

Kind: `system_interface` · Owner: `seif`

- **boundary:** Linux CAN link ↔ C11 transport
- **contract:** Carry identifier, frame format, DLC/data and receive event. Initial 11-bit RX 0x7E0, TX 0x7E8, vcan0. Validate configured address/type before interpreting PCI. Raw CAN access is the link boundary; server ISO-TP processing remains in C11. Actual vcan provisioning awaits separate authorization.
- **direction:** bidirectional

### IF-CAN-TIME-EVIDENCE · Link events needed for transport timing evidence

Expose the data-link request, confirmation/status and indication events needed for defined transport timers and CF separation measurements.

Kind: `system_interface` · Owner: `seif`

- **boundary:** CAN link and host time observation ↔ transport verification
- **contract:** Carry the identity/status and timestamp of L_Data.request, L_Data.confirm and L_Data.indication in a declared clock domain. A successful application send call is not by itself proven wire completion/acknowledgement. Bench mapping, clock resolution and uncertainty require downstream verification; missing physical CAN text/evidence cannot be claimed covered.
- **direction:** bidirectional

### IF-TEST-PEER · Separate Python peer and acceptance evidence

Use a separate Python UDS/ISO-TP client and raw-CAN fault-injection/capture path for the approved acceptance campaign.

Kind: `system_interface` · Owner: `seif`

- **boundary:** seif-run client/capture campaign ↔ frozen server candidate
- **contract:** Client sends RX-ID 0x7E0 requests and observes 0x7E8 responses with selected-edition settings, reviewed byte vectors, state/reset preconditions and timing budgets. Report exact candidate/executable/configuration identities, case/check outcomes, captures and uncertainty. Chat-supplied results remain pending; same-account trial isolation and unappointed safety review roles remain limitations.
- **direction:** bidirectional

### IF-TRANSPORT-UDS · Complete-payload and transport-result boundary

Transfer complete application messages and explicit transport outcomes across the ISO-TP/diagnostic boundary.

Kind: `system_interface` · Owner: `seif`

- **boundary:** C11 transport ↔ diagnostic application
- **contract:** A send request identifies N_AI, application length and bytes. Successful receive delivers exactly the complete reassembled length; failures distinguish timeout A/Bs/Cr, wrong SN, invalid FS, unexpected-PDU interruption and buffer overflow. Partial/ignored frames are not UDS requests. This specifies observable semantics without selecting C APIs or internal components. Include receiver N_WFT_OVRN when the WAIT limit is reached and CTS cannot meet its deadline, and N_ERROR only when no specific result applies. If errors are simultaneous, choose the first applicable result in the supplied N_Result error order: N_TIMEOUT_A, N_TIMEOUT_Bs, N_TIMEOUT_Cr, N_WRONG_SN, N_INVALID_FS, N_UNEXP_PDU, N_WFT_OVRN, N_BUFFER_OVFLW, N_ERROR. N_OK denotes success, never a competing error.
- **direction:** bidirectional

### SYS-DSC-NRC · [NORMATIVE] DiagnosticSessionControl negative responses

Subject to common validation and suppression rules, reject an unsupported session subfunction with 0x12, a wrong request length with 0x13 and unsatisfied configured transition criteria with 0x22. A known subfunction unavailable in the active session is handled by the common 0x7E rule. Actual vehicle interlocks and transition criteria are not supplied and must not be invented as confirmed observations.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §9.2.4, Table 30; §7.5.3.1

### SYS-DSC-REQUEST · [NORMATIVE] DiagnosticSessionControl wire request

Decode DiagnosticSessionControl as SID 0x10 followed by one diagnosticSessionType byte with suppression in bit 7 and session type in bits 6–0; it has no request data parameters. Recognize the standard meanings of 0x01 defaultSession and 0x03 extendedDiagnosticSession if selected; session support beyond default and the session permissions require profile review. Reserved values shall not be assigned manufacturer-specific meanings.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §§9.2.2.1–9.2.2.3, Tables 24–25

### SYS-DSC-RESPONSE · [NORMATIVE] DiagnosticSessionControl response fields

A sent positive response shall contain 0x50, echoed request session bits 6–0, then the four-byte sessionParameterRecord. Encode P2Server_max as high byte then low byte with 1 ms resolution and P2*Server_max as high byte then low byte with 10 ms resolution; each is an unsigned two-byte value. Report the activated session values. These field rules do not select numerical project timings or establish missing ISO 14229-2 timing semantics.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §§9.2.3.1–9.2.3.2, Tables 26–29

### SYS-DSC-SERVICE-ELIGIBILITY · [NORMATIVE] Session eligibility constraints on profile choices

For the selected service families, SecurityAccess is not applicable in defaultSession. A secured DID requires SecurityAccess and hence a non-default session. A secured routine likewise requires a non-default session, as does any routine requiring an active client stop. Unsecured readable DIDs and harmless routines not needing an active client stop may be allowed in defaultSession under their reviewed definitions. Every non-default session is tied to a diagnostic session timer kept active by the client. Table entries denote allowed service/session combinations, not a requirement to implement every listed service. Keep the missing ISO 14229-2 timer semantics/numerical profile choices pending rather than assume a particular keepalive implementation or approve an unsupplied service.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §9.2.1, Table 23 and notes b/e

### SYS-DSC-STATE · [NORMATIVE] Single active session and startup

Exactly one diagnostic session shall be active. At startup enter defaultSession and keep it active for as long as powered unless another session is started. DefaultSession shall not require TesterPresent or an application session timeout to remain active. Supported non-programming non-default sessions shall preserve the default-session functionality. The exact permitted service set per session is a reviewed project definition. The later service/session matrix is constrained by the eligibility rules in the supplied service table; it cannot enable SecurityAccess or secured functionality in defaultSession.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §9.2.1; Table 25

### SYS-DSC-SWITCH · [NORMATIVE] Session switch timing and rejection

When a positive response is to be transmitted under the common suppression rules, send it using the old protocol timings before the new session timings become active; where entry must precede the response, retain old timings for transmitting that response. If the requested session cannot be started, send the applicable negative response and continue the current session. A request for the already active session still has a positive-response path and the specified reinitialization semantics.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §9.2.1

### SYS-DSC-TRANSITIONS · [NORMATIVE] Session reinitialization and security-dependent state

On default-to-default, reinitialize session settings/controls without undoing long-term nonvolatile changes. On default-to-non-default, stop any events configured through ResponseOnEvent in defaultSession. On non-default-to-non-default, including re-entry to the same session, stop configured ResponseOnEvent events, relock security and reset functionality dependent on unlocking while preserving other active functions supported in the destination session. On return to default, stop configured events, relock security, terminate functionality not supported there and reset session settings without undoing long-term nonvolatile changes; reset CommunicationControl/ControlDTCSetting states where those functions exist. Conditional event/control handling does not add those unselected services to this bench scope.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §9.2.1 Figure 7 and key; Annex I transition 6

### SYS-PROJECT-C11 · [PROJECT] C11 server and transport ownership

The Linux bench server and ISO-TP implementation shall be developed in C11 using /usr/bin/gcc; the server shall implement transport processing itself rather than use kernel ISO-TP.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** project-direction-2026-12-12.md lines 21–22

### SYS-PROJECT-CAN · [PROJECT] Initial bench link and identifiers

The initial bench shall use vcan0, Classical CAN and 11-bit request/response identifiers 0x7E0/0x7E8. Concrete addressing and padding policies beyond those facts remain downstream profile choices; additional functional IDs are not supplied.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** project-direction-2026-12-12.md lines 23–24

### SYS-PROJECT-CLIENT · [PROJECT] Separate Python acceptance client

A separate Python client shall use udsoncan, can-isotp and python-can with edition compatibility checked for the selected references. Acceptance cases shall cover exact positive/negative bytes, sessions, invalid keys and delays, multi-frame transfers, FC, sequence errors, malformed frames and timeouts. Pinning/import checks alone shall not be reported as acceptance results.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** shared
- **origin:** explicit
- **original id:** project-direction-2026-12-12.md lines 33–37

### SYS-PROJECT-EVIDENCE · [PROJECT] Separate acceptance and open safety responsibilities

seif shall run/review acceptance separately and supply results tied to the frozen candidate, executable and exact test configuration through the approved initial chat channel. Until supplied, results remain pending. Actual vehicle context, qualified appointments, real assessment objective/authority and real context-dependent safety conclusions remain open. The active RH-01 exercise uses the separately approved AB-01 simulator-only basis; its synthetic analysis/results shall not close real assessment, physical-effect, target-timing, qualification or certification obligations. No ASIL or certification conclusion follows from bench testing.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** system
- **origin:** explicit
- **original id:** project-direction-2026-12-12.md lines 14–19,39–41; approved PROJECT-UDS-ISOTP and recorded intake decision; PROJECT-UDS-ISOTP AB-01 intake revision 309b9f7a3deb06ba6f77a4141fc9f4ec07dc852e45834dc9acc7475d20c42c91

### SYS-PROJECT-EXERCISE-BASIS · [PROJECT] Keep AB-01 hypothetical exercise and real evidence separate

The active factory exercise shall use RH-01 only as invented reference context under AB-01 simulator-only assessment_basis. Any later exercise safety chain shall remain consistently unrated with null severity/exposure/controllability and no ASIL/QM assignment. EX-01–EX-06 synthetic ranges/update/freshness assumptions are exercise inputs, not actual vehicle evidence or new production signal requirements; for the proposed synthetic clock policy exactly 200 ms age is fresh and age greater than 200 ms is stale. The product boundary shall remain the C11 diagnostic server and its own C11 ISO-TP stack; the fictional fan item shall add no real actuator-control function. Actual isolation shall be verified before execution. Real assessment/certification preparation shall remain pending its recorded context, qualified-governance, applicable-source and actual-result evidence holds. Each subsequent engineering revision retains its required human review; this requirement is not a HARA, rating or approval of future outputs.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** shared
- **origin:** derived
- **original id:** PROJECT-UDS-ISOTP AB-01 / RH-01 and EX-01–EX-06, approved intake revision 309b9f7a3deb06ba6f77a4141fc9f4ec07dc852e45834dc9acc7475d20c42c91; scenario decision QUESTION-0723553525064f9ab2378dfb296c2989 and actual unknowns QUESTION-bb0a194c3a5d49a79e7f79f867cd21ab

### SYS-PROJECT-PROFILE-REVIEW · [PROJECT] Review manufacturer-specific profile choices

The grouped manufacturer/profile planning choices in the AB-01 intake shall be refined into exact reference-traced session/service permissions, DID/routine byte formats, state/reset/delay/NRC matrices, timing events and acceptance cases for downstream review before design/implementation. Demonstration security shall remain distinct from production security. Historical intake appendices and approved planning values shall not override extracted conditional obligations or count as complete acceptance oracles. Harmless synthetic routines shall introduce no real actuator control, hardware output, reset or flash write.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** shared
- **origin:** explicit
- **original id:** project-direction-2026-12-12.md lines 29–31; PROJECT-UDS-ISOTP AB-01 grouped planning proposals, intake revision 309b9f7a3deb06ba6f77a4141fc9f4ec07dc852e45834dc9acc7475d20c42c91

### SYS-PROJECT-SERVICES · [PROJECT] Selected UDS and transport functions

The server shall provide UDS DiagnosticSessionControl 0x10, SecurityAccess 0x27, ReadDataByIdentifier 0x22 and RoutineControl 0x31 over C11 ISO-TP segmentation/reassembly, flow control, block size, STmin and transport timeouts.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** project-direction-2026-12-12.md lines 26–28

### SYS-RC-NRC-ORDER · [NORMATIVE] Routine-specific validation order

After the common service checks, require at least four request bytes (0x13); test RID support in the active session (0x31); apply its security check (0x33); test whether the requested control type is supported for that RID (0x12); check exact request length (0x13) and option-record validity (0x31); then apply configured condition checks (0x22), sequence checks (0x24) and any justified manufacturer-specific checks. Do not reject an unsupported RID as a generic subfunction/session error before this RID-specific path.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §13.2.4 Figure 25

### SYS-RC-REQUEST · [NORMATIVE] Routine request fields and option record

Decode 0x31, routineControlType with bit-7 suppression, then a big-endian two-byte routineIdentifier. startRoutine is 0x01; stopRoutine 0x02 and requestRoutineResults 0x03 are optional supported operations. The routineControlOptionRecord has profile-defined content/length and is optional for start/stop as specified; reserved control values cannot be assigned arbitrary meanings. Define supported RID-specific subfunctions rather than infer all three for every routine.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §13.2.2, Tables 378–380

### SYS-RC-RESPONSE · [NORMATIVE] Routine positive response and conditional fields

A sent positive RoutineControl response shall contain 0x71, echoed control-type bits 6–0 and echoed big-endian RID. Include routineStatusRecord bytes only as defined for that RID. routineInfo is mandatory when the routineStatusRecord is ISO/SAE-defined, even if its defined size is zero; for an entirely manufacturer-defined status record it is optional. Do not discard that conditional grammar merely because the initial harmless routine is manufacturer-defined.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §13.2.3, Tables 381–382

### SYS-RC-SEQUENCE · [NORMATIVE] Routine sequence failures and memory errors

Return 0x24 when an active routine cannot be restarted under its reviewed restart policy, when stop is requested for an inactive routine, or when results are requested but unavailable/never generated. If a routine accessing server internal memory encounters the applicable memory/programming failure, return 0x72. This conditional NRC does not add flash programming or actuator control to the harmless bench routine scope.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §13.2.4 Table 383

### SYS-RC-START-STOP · [NORMATIVE] Routine execution/termination window

For an accepted start operation, start the routine in server memory after completion of StartRoutine request reception and by completion of the first response indicating execution has occurred or is in progress. For a supported stop operation, stop the routine after completion of StopRoutine request reception and by completion of the first response indicating stopping has occurred or is in progress; retain any previously programmed/initialized autonomous termination behavior. A supported results request returns generated results for the identified routine. Routine-specific execution, side effects and option/result records require explicit reviewed definitions; no numerical routine deadline is selected here.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §§13.2.1.2–13.2.1.4

### SYS-RDBI-NRC · [NORMATIVE] DID error checks and response size

For the applicable RDBI error scenario, use 0x13 for invalid request length/count, 0x33 when at least one supported requested secured DID is locked, 0x22 for unsatisfied required operating conditions, 0x31 when no requested DID is supported/currently available or a requested dynamic DID lacks an assignment, and 0x14 when the resulting response exceeds the available transport limit. Evaluate per-DID support before its security/condition checks, then no-supported-DID and total-response-length checks as shown; dynamic-DID behavior is conditional on that feature being selected.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §10.2.4 Table 146 and Figure 15

### SYS-RDBI-PARTIAL · [NORMATIVE] Mixed supported/unsupported DID requests

After request length/count checks, inspect every requested DID for support in the active session; unsupported DIDs are skipped while eligible DIDs proceed through their applicable security/condition checks. If at least one DID is supported in the active session and no applicable error prevents reading, return a positive response containing the supported DIDs in request order. Return 0x31 only when none is supported in the active session (or another specified out-of-range condition applies); do not reject all mixed requests solely because one DID is unknown.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §7.5.4.2; §10.2.4 Figure 15

### SYS-RDBI-REPEATED · [NORMATIVE] Repeated DID requests

Treat every requested DID occurrence as a separate parameter. When a supported DID appears more than once, return its data for every occurrence in request order rather than deduplicate it. Access the selected record values and return the supported records together in one response.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §10.2.1

### SYS-RDBI-REQUEST · [NORMATIVE] DID request grammar and length

Decode 0x22 as one or more big-endian two-byte DIDs after the SID; there is no subfunction byte. Require at least three bytes and an even number of DID bytes after the SID. If the request exceeds the agreed maximum number of DIDs, return 0x13. The profile must declare that limit; it is not fixed by this extraction.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §10.2.2, Tables 142–143; Figure 15

### SYS-RDBI-RESPONSE · [NORMATIVE] DID response fields

A positive ReadDataByIdentifier response shall begin with 0x62 and contain the big-endian DID echo followed by its associated dataRecord for each returned DID. Record content/length is defined by the reviewed manufacturer/supplier profile, not by a generic fixed-length assumption or an invented length byte.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §10.2.3, Tables 144–145

### SYS-SA-COMMUNICATION · [NORMATIVE] Security attempt isolation

SecurityAccess attempts shall not prevent other diagnostic communication or normal communications. Requests for a secured service/data while locked shall be rejected through the applicable security-denied rule; any required DiagnosticSessionControl → SecurityAccess → secured service sequence shall be respected for the selected service policy. Real-vehicle communications/interlocks remain unsupplied external context.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §9.4.1 continuation

### SYS-SA-DELAY-RESET · [NORMATIVE] Conditional security delay and reset handling

If the selected security strategy supports a delay, activate it after the specified failed-attempt threshold. When restarting locked, activate the delay if a preceding security attempt failed; if prior failure cannot be determined, activate it conservatively. Clear the internal restart-delay indication after successful sendKey. A separate unconditional startup delay is a manufacturer choice. Do not infer that restarting a bench process clears a required security delay or failed-attempt history.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §9.4.1; Annex I transition 1 and parameters

### SYS-SA-ERROR-PATHS · [NORMATIVE] Security state-dependent rejection

Apply the exact-length check after decoding the access type. With a pending seed, an unexpected sendKey access type gives 0x24 and malformed matching sendKey gives 0x13; retain the conditional counter/persistence actions of the applicable locked/unlocked state transition. For a seed request failing configured preconditions give 0x22; for an otherwise valid seed request during an active delay give 0x37. Select only one applicable transition/action and emit one resulting response per evaluation.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 Annex I transitions 4,9,10 and length/sequence notes

### SYS-SA-GRAMMAR · [NORMATIVE] Seed/key message grammar

SecurityAccess requests shall use SID 0x27 and a securityAccessType byte. requestSeed uses an odd supported type; its paired sendKey type is requestSeed+1. A seed request may carry a profile-defined optional securityAccessDataRecord; sendKey carries the profile-defined key. Support/reservation ranges shall follow the securityAccessType definitions. Seed/key length and optional-record policy are reviewed project choices, not fixed standard demo values.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §§9.4.1–9.4.2, Tables 40–43

### SYS-SA-INVALID-KEY · [NORMATIVE] Invalid key and fresh sequence

A correctly formatted key that is wrong is a false access attempt. Return 0x35 below a configured failed-attempt threshold; if a supported attempt counter reaches its limit, increment it, start the supported delay timer and return 0x36. Discard the active seed after a validly formatted key and require a fresh requestSeed sequence for another key attempt. Preserve an existing unlocked other level on failed attempts to unlock a new level until a valid new unlock or specified relock event occurs.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §9.4.1; Annex I transitions 9–10 and notes f–j

### SYS-SA-NRC · [NORMATIVE] SecurityAccess service NRC conditions

Implement 0x12 for unsupported subfunction; 0x13 for wrong length; 0x22 for unmet configured conditions; 0x24 for key without the required seed/sequence; 0x31 for an invalid supported optional securityAccessDataRecord; 0x35 for an expected but incorrect key; 0x36 for exceeding the allowed attempts with delay activation; and 0x37 for an unexpired required delay. Retain common validation order and the Annex I state/threshold distinctions rather than return every code for every fault combination.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §9.4.4 Table 46; Annex I

### SYS-SA-PARAMETERS · [NORMATIVE] Conditional seed and attempt-counter options

If failed-attempt counting is selected, maintain a counter per security level. Apply the selected static-seed reuse or fresh-random-seed policy to repeated requests; if neither delay nor attempt counting is supported, a fresh random seed is required for each new seed request. Static_Seed, delay support, attempt support/limit, persistence and algorithm remain explicitly reviewed project decisions; a fixed demo seed is not a normative default.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 Annex I parameter definitions and transitions 2,5

### SYS-SA-RESPONSE · [NORMATIVE] Seed/key positive responses

A positive response shall contain 0x67 and the echo of securityAccessType bits 6–0. Include the seed data only for requestSeed; seed data is mandatory in that response. Do not append seed data to a sendKey success response.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §9.4.3, Tables 44–45

### SYS-SA-SEED-STATE · [NORMATIVE] Locked and unlocked seed indication

For a request for an already unlocked supported level, return an all-zero seed of its defined length. Never return an all-zero seed for a currently locked level. With no pending active seed, reject sendKey as out of sequence; a valid key must be associated with the matching previously issued seed/type.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §9.4.1; Annex I transitions 4,7

### SYS-SA-UNLOCK · [NORMATIVE] Key comparison and active level

Compare a correctly sequenced key with the key computed/stored for that seed. On equality, unlock the requested level and return the sendKey positive response; where a different level was unlocked, relock it so only one level is active. Requesting a seed for another level does not itself revoke the already unlocked level. Successful valid-key handling resets the applicable failed-attempt counter and clears the active stored static seed.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §9.4.1; Annex I transitions 3,8,10 and notes

### SYS-TP-CF · [NORMATIVE] ConsecutiveFrame order and last payload

Treat the FF as conceptual sequence zero, encode the first CF with SN=1, increment modulo 16 through 15→0, and do not reset numbering on an FC boundary. Reassemble only the declared payload length, excluding final padding, and transmit the final CF with only the required data bytes plus padding where selected.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §§9.6.4.1–9.6.4.3, Tables 16–17

### SYS-TP-FC-CTS · [NORMATIVE] CTS and block boundaries

As sender, support FC status CTS=0 and resume CF transmission according to BS/STmin. BS=0 means send all remaining CFs without waiting for another FC; BS=1–255 bounds the CF count before waiting for the next authorization, except that the final block can contain fewer frames. As receiver, send the required CTS after an acceptable FF and at required nonzero-BS block boundaries.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §§9.3,9.6.5.1,9.6.5.3, Tables 18–19

### SYS-TP-FC-OVERFLOW · [NORMATIVE] Overflow reception and transmission

As sender, support FC.OVFLW=2 by aborting the segmented transfer and reporting N_BUFFER_OVFLW; ignore its BS/STmin. As receiver, send OVFLW only as the FC following an FF whose declared message length exceeds the receiving buffer, not as a generic mid-transfer error response.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §§9.6.3.2,9.6.5.1 Table 18

### SYS-TP-FC-PARAMETER-POLICY · [NORMATIVE] Server/client flow-control distinctions

When receiving a segmented request, the server may send fixed or varying BS/STmin across its FCs under a reviewed policy; a sending client must adapt to each CTS. An in-vehicle diagnostic client receiving a segmented server response is required to keep its advertised BS/STmin fixed for that message. Retain sender obedience to peer FC and document any gateway-dependent static/dynamic policy rather than assume local TX configuration establishes peer RX behavior.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §§9.3,9.6.5.6

### SYS-TP-FC-WAIT · [NORMATIVE] WAIT reception

As sender, support FC.WAIT=1 by continuing to wait for FC and restarting N_Bs. Ignore BS and STmin fields in a WAIT frame; do not treat them as CTS permission or send CFs because those bytes happen to be nonzero. Sender peer-WAIT limits beyond the supplied normative timeout rules require a separately reviewed policy.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §9.6.5.1 Table 18

### SYS-TP-FF-ENCODING · [NORMATIVE] FirstFrame lengths including 2016 escape

Use FF only when the message does not fit an SF. For Classical CAN normal addressing, FF_DLmin is 8. Encode lengths 8–4095 in the twelve-bit FF_DL field; only lengths above 4095 use the zero first-two-PCI-byte escape followed by a big-endian 32-bit length in bytes 3–6. Receive and inspect that grammar even if the approved receive buffer will reject the resulting length.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §9.6.3.1, Tables 9,14–15

### SYS-TP-FF-ERROR · [NORMATIVE] Invalid FF and buffer overflow

Ignore an FF with CAN_DL<8, FF_DL below the addressing-specific minimum, or escape encoding whose decoded length is <=4095; do not send FC for those invalid-length cases. For a valid FF length exceeding the available receive buffer, abort reception and send FC.OVFLW instead of truncating, allocating from an unchecked length or silently treating it as a short FF. Distinguish malformed escape encodings from valid but unsupported resource sizes.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §9.6.3.2

### SYS-TP-FS-ERROR · [NORMATIVE] Reserved flow status

An FC carrying a reserved FlowStatus 3–15 shall cause the active transmission to abort with N_INVALID_FS. It must not be processed as CTS, WAIT or overflow.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §9.6.5.2

### SYS-TP-MESSAGE · [NORMATIVE] Transfer completeness and outcome reporting

The transport shall segment/reassemble messages exceeding a SingleFrame and report success or failure of transmission/reception to its user. Concatenate CF data in sequence and deliver a segmented payload to the upper layer only after the last required frame has arrived without error. Recognize the 2016 protocol length representation up to 2^32−1; a reviewed finite buffer limit does not justify misparsing an escape-encoded FF or claiming unlimited successful reception.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §§9.1–9.4, Tables 8–9

### SYS-TP-NORMAL-MAPPING · [NORMATIVE] Conditional normal addressing frame layout

If normal addressing is selected for the initial 11-bit path, encode the address information in the CAN identifier and place N_PCI followed by N_Data in the CAN data field without an extra address-prefix byte. Map each configured N_SA/N_TA/N_TAtype combination consistently to its configured identifier in both directions. Normal, extended and mixed addressing choices are not interchangeable solely because all can use an 11-bit CAN identifier; choosing another supported format requires its separate mapping/length clauses to be extracted before its use.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §10.3.2 normal addressing

### SYS-TP-NWFTMAX · [NORMATIVE] Receiver WAIT transmission limit

Define a local system-generation-time N_WFTmax for how many WAIT FCs a receiving entity may transmit consecutively; it is not transmitted in FC. If zero, that receiver shall not send WAIT and relies on CTS. This is a receiver-transmission limit, not a normative count of WAIT frames a sender may receive. Numerical selection remains a project decision.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §9.7

### SYS-TP-PADDING · [NORMATIVE] Conditional Classical CAN padding and optimization

If frame padding is selected for TX_DL=8, send DLC=8 and pad unused SF/FC/final-CF bytes; the supplied recommendation is 0xCC unless otherwise specified, not an unconditional requirement that a project must use 0xCC. If optimization is selected, shorten only SF/FC/final CF to the required size. In either case derive payload length from PCI, not DLC, and never deliver padding as application data. Actual bench padding choice remains unapproved.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §10.4.1–10.4.2.2

### SYS-TP-PATH-IDENTITY · [NORMATIVE] Consistent identity and configured parallel paths

During segmentation, repeat the same N_AI on every transmitted PDU of that message. When multiple distinct N_AI paths are configured, support parallel transfers without mixing their data, state or timer sets, so each peer can reassemble the corresponding message. Do not interpret different-identity traffic as a same-path interruption. This conditional rule does not require accepting an unconfigured CAN ID or establish a multi-client vehicle topology for the current single bench path.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §§9.4.6.2,9.9

### SYS-TP-PCI · [NORMATIVE] PCI frame types

Use high nibble 0 for SF, 1 for FF, 2 for CF and 3 for FC. Encode CF sequence or FC status in the low nibble; FC byte 2 is BS and byte 3 STmin. Types 4–15 are reserved and follow the unknown-PDU handling rather than being dispatched as UDS payload. Do not use CAN DLC as the service-message length.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §9.6.1, Tables 8–9; §10.4

### SYS-TP-PERFORMANCE · [NORMATIVE] Receiver/sender performance deadlines

For the configured transport timeouts, meet N_Br+N_Ar <0.9×N_Bs_timeout and N_Cs+N_As <0.9×N_Cr_timeout, using the applicable data-link indication/confirmation/request start/end points. STmin additionally constrains successive CFs. Do not replace these conditions with a generic test-case wall timeout.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §9.8.1 Table 21

### SYS-TP-RESULT-PRIORITY · [NORMATIVE] Transport result meanings and simultaneous errors

Report N_OK only for successful service execution. If multiple errors are discovered simultaneously, select the first applicable error in the supplied N_Result order: N_TIMEOUT_A, N_TIMEOUT_Bs, N_TIMEOUT_Cr, N_WRONG_SN, N_INVALID_FS, N_UNEXP_PDU, N_WFT_OVRN, N_BUFFER_OVFLW, then N_ERROR. Use N_WFT_OVRN on the receiving side when its WAIT allowance is exhausted and CTS cannot meet its performance deadline; use N_ERROR only when no more specific result describes a detected network-layer error. Preserve the sender/receiver applicability of each result and do not convert an ignored PDU into an upper-layer error indication.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §8.3.7 N_Result

### SYS-TP-RXDL · [NORMATIVE] Receive length from the peer FF

Validate the configured frame/addressing type and determine RX_DL from the received FF, independently of the receiver local TX_DL. For Classical CAN an FF CAN_DL of 8 establishes RX_DL=8; a smaller FF is invalid. Subsequent non-final CFs must match that RX_DL; the final CF may be shorter only as allowed by the selected padding/optimization rules. Wrong frame-type/addressing combinations are ignored.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §§9.5.3–9.5.4,9.6.4.1

### SYS-TP-SF · [NORMATIVE] Classical CAN SingleFrame

For TX_DL=8 and normal addressing, send a message of 1–7 payload bytes as one SF, with SF_DL equal to the payload count in the first PCI byte low nibble. The CAN-FD SingleFrame escape form is not valid merely because an initial byte has a zero low nibble on a Classical CAN frame.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §§9.2.1,9.6.2.1, Tables 9–10

### SYS-TP-SF-ERROR · [NORMATIVE] Invalid SingleFrame length and policy

For a received Classical CAN SF, ignore SF_DL=0 or a length greater than the available bytes after its PCI (CAN_DL−1 for normal addressing). Under the padded-frame policy require CAN_DL=8; under optimized-DLC policy require the SF_DL/CAN_DL relationship prescribed for that addressing format. Ignore invalid SFs without delivering a payload. Padding versus optimization remains a reviewed profile selection, not an unconditional rejection of all short CAN frames.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §9.6.2.2, Tables 10–12

### SYS-TP-SN-ERROR · [NORMATIVE] Unexpected CF sequence number

If an awaited CF has an unexpected SN, abort that reception and report N_WRONG_SN to the upper layer. Do not deliver the partial or misordered payload as a diagnostic request. Distinguish a wrong awaited CF from a CF ignored while no reception is active.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §9.6.4.4; Table 23

### SYS-TP-STMIN · [NORMATIVE] STmin value and event boundary

Decode STmin 0x00–0x7F as 0–127 ms and 0xF1–0xF9 as 100–900 microseconds. Measure the required gap from completion of a CF transmission to the request to transmit the next CF; merely measuring time between application write calls is not equivalent evidence. The receiver is not required to monitor STmin compliance.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §9.6.5.4 Table 20 and §9.6.5.5

### SYS-TP-STMIN-RESERVED · [NORMATIVE] Reserved STmin fallback

If an active sender receives reserved STmin 0x80–0xF0 or 0xFA–0xFF, substitute 0x7F (127 ms) for the remainder of that segmented transfer. Do not silently use zero delay or classify the reserved timing byte as a reserved FlowStatus error.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §9.6.5.5

### SYS-TP-TIMEOUT-ERROR · [NORMATIVE] Transport timeout actions

On N_As expiry abort transmission and report N_TIMEOUT_A through confirmation; on N_Ar expiry abort reception and report N_TIMEOUT_A through indication; on N_Bs expiry abort transmission and report N_TIMEOUT_Bs; on N_Cr expiry abort reception and report N_TIMEOUT_Cr. Do not dispatch an incomplete transfer to UDS on these failures.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §9.8.2 Table 22

### SYS-TP-TIMER-EVENTS · [NORMATIVE] Transport timer start/end events

N_As/N_Ar measure L_Data.request→L_Data.confirm on the transmitting/receiving protocol side. N_Bs waits from FF/last-block-CF confirmation or received WAIT to FC indication. N_Cr waits from FC confirmation or the preceding CF indication to the next CF indication. Preserve those events across block boundaries and WAIT restarts; define the bench observation mapping before claiming actual timing conformance.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §9.8.1 Table 21; Figures 10–11

### SYS-TP-TIMER-PATH · [NORMATIVE] Timing configuration and allowed expiry

Assign one static network-layer timing set per N_AI communication path; selecting another use-case timing requires a different path identity. For the supplied transport timeout values, treat the stated timeout as the lower expiry bound and expire no later than 150% of it. Table 21 gives N_As, N_Ar, N_Bs and N_Cr timeout values of 1000 ms; host scheduling is not evidence that these bounds have been met.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §9.8.1 Table 21

### SYS-TP-UNEXPECTED-IDLE · [NORMATIVE] Unexpected traffic while idle

For the same N_AI while transport is idle, process an otherwise valid SF or physically addressed FF as a new reception; ignore unexpected CF, FC and unknown PDUs without notifying the upper layer. Functionally addressed FFs are ignored. With different N_AI, an ongoing transfer continues rather than being destroyed by unrelated traffic.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §9.8.3 Table 23

### SYS-TP-UNEXPECTED-RX · [NORMATIVE] Unexpected traffic during reception

During segmented reception on the same N_AI, a new valid SF or physically addressed FF terminates the current reception with N_UNEXP_PDU and starts a new reception. Process an awaited CF with its required checks; ignore an unawaited CF or unknown PDU. In half-duplex ignore an unexpected FC; in full-duplex route it to an active sender if applicable. Preserve the footnoted distinction between protocol idle and upper-layer readiness.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §9.8.3 Table 23

### SYS-TP-UNEXPECTED-TX · [NORMATIVE] Duplex-dependent unexpected traffic

While a segmented transmission is active on the same N_AI, half-duplex ignores incoming SF/FF/CF as specified, whereas full-duplex processes incoming SF/FF as a new reception (or applies the active-reception rule) and CF according to the active reception. Handle FC parameter errors through their specific rules. The duplex selection is a downstream project choice, not an exclusion of both sets of conditional requirements.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §9.8.3 Table 23

### SYS-TP-WAIT-OVERRUN · [NORMATIVE] Receiver exhaustion of WAIT allowance

If the receiving entity has transmitted N_WFTmax WAIT FCs consecutively and then cannot meet the performance requirement for transmitting CTS, abort reception and issue N_USData.indication with N_WFT_OVRN to the upper layer. Do not send another WAIT beyond that allowance. The remote sender observes the aborted reception through its N_Bs timeout and N_USData.confirm with N_TIMEOUT_Bs because no further FC arrives. The guard concerns transmitted receiver WAIT frames and inability to send CTS on time, not merely receiving a selected count of peer WAIT frames.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 15765-2:2016 §§8.3.7,9.7,9.8.4

### SYS-UDS-COMMON-SID · [NORMATIVE] Request/response identifiers

UDS requests shall identify the service in the first application byte. Positive responses to the selected services shall use 0x50, 0x67, 0x62 and 0x71 respectively. A negative response shall encode three application bytes: 0x7F, the original request SID, and the applicable NRC. A negative response service identifier is distinct from the NRC value 0x7F.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §§7.3–7.4; selected service response definitions

### SYS-UDS-FUNCTIONAL-CONDITIONAL · [NORMATIVE] Functional addressing conditional behavior

The server supported-service list shall not depend on physical versus functional addressing. If a functional addressing path is later configured, suppress negative responses 0x11, 0x7F, 0x12, 0x7E and 0x31 as required by the functional response schemes, except for the mandatory final response following NRC 0x78. The initial bench IDs establish only the physical path; this conditional rule does not invent a functional CAN ID or claim functional conformance.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §7.5.1, physical/functional response schemes, Annex A.1

### SYS-UDS-GENERAL-ORDER · [NORMATIVE] General validation and session support

For each received diagnostic request, apply the mandatory general validation path: unsupported SID gives NRC 0x11; a known SID unsupported in the active session gives NRC 0x7F. Apply any selected optional busy/security/manufacturer checks at their specified positions; do not turn an optional branch into an unconditional NRC priority. Route RoutineControl to its service-specific checks rather than the generic subfunction path.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §7.5.2, Figure 5

### SYS-UDS-RESPONSE-PENDING · [NORMATIVE] NRC 0x78 and final response

Use NRC 0x78 only for a correctly received valid request whose action is incomplete while the server cannot receive further requests from that client. It may be repeated until completion. After completion send a final positive or non-0x78 negative response, regardless of positive-response suppression or the functional-addressing suppression of unsupported-service/subfunction/session/range NRCs. Numerical session-layer timing beyond the supplied definitions remains dependent on missing references.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 Annex A.1, NRC 0x78

### SYS-UDS-SUBFUNCTION-ORDER · [NORMATIVE] Generic subfunction validation

For selected subfunction services other than RoutineControl, after applicable general checks, require at least SID plus subfunction (otherwise NRC 0x13), test whether the subfunction is supported at all (0x12), then whether it is supported in the active session (0x7E). Apply selected security/sequence checks at the positions shown; perform exact service-specific length checks after the subfunction determines its format.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §7.5.3.1, Figure 6

### SYS-UDS-SUPPRESSION · [NORMATIVE] Subfunction response suppression

For a service using the subfunction suppression bit, interpret bit 7 as suppressPosRspMsgIndicationBit and bits 6–0 as the subfunction. For an otherwise successful physically addressed request, send the positive response when bit 7 is zero and suppress it when bit 7 is one. Applicable negative responses are still sent. ResponsePending handling has the separate mandatory final-response exception. Do not treat the first DID byte of 0x22 as a suppression/subfunction byte.

Kind: `system_requirement` · Owner: `seif`

- **applicability:** software
- **origin:** explicit
- **original id:** ISO 14229-1:2013 §7.5.3.2 physical response scheme; §10.2.2.2; Annex A.1

## Traceability

| Record | Relation | Target | Source evidence IDs |
|---|---|---|---|

## Verification evidence

| Evidence | Recorded result |
|---|---|
| semantic_evaluation | {"findings": 0, "status": "completed"} |

Measured coverage follows its actual source scope. Mapped checks and missing fixtures are not executed passes.

## Open items and decisions

- {"description": "INHERITED-OPEN-INPUTS: Preserve GAP-a776c39e35150d445bde (actual vehicle context), GAP-63ceea0dc50194ca8ce2 (qualified arrangements/objective), GAP-036ea6dac76e61094c64 (applicable missing references), GAP-30740d52b84a2796cd82 (bench/isolation/vcan fixtures) and GAP-92566f8730dead177cad (actual separate acceptance). AB-01 permits a distinctly hypothetical unrated exercise, not closure of real evidence holds; the recorded deferrals and actual unknowns remain effective. No real classification, qualification, date or result is invented.", "severity": "note"}
- {"description": "INHERITED-ADVISORIES: FINDING-1e984afd72ffff4688f80e0095122c2c (input sufficiency and exact acceptance case/configuration identity) and FINDING-4b9a2e850308e309e5efd1416749ecaf (manual clause/table applicability and visual fidelity) remain open. Extraction adds source traces and visual checks, but does not close the intake advisories or approve the remaining campaign/profile choices.", "severity": "note"}
- {"description": "CATEGORY-BOUNDARY: Unchanged [NORMATIVE] records preserve the supplied clause/table actor/guard/outcome. [PROJECT] records carry engineer constraints and the approved intake basis. AB-01/EX and grouped profile values are planning choices, not ISO-prescribed values or completed derived response matrices. The 50/5000 ms UDS timings, seed/key, example DIDs/RIDs, resource limit, padding/duplex and reset/persistence proposals still need exact downstream review against the normative records. Normative transport Table 21 timing/expiry windows remain distinct.", "severity": "note"}
- {"description": "SOURCE-LIMITS: ISO 14229-2/-3 text and their selected editions remain missing, so session-layer/CAN-profile timing and conformance details not reproduced in the supplied text are not claimed. ISO 11898-1/ISO/IEC 7498-1 and applicable safety/process reference gaps retain individual applicability review. Functional addressing has no additional configured bench identifier, and no full functional or physical-CAN conformance is claimed. No new standard text is invented from a textbook, cached project proposal or library behavior.", "severity": "note"}
- {"description": "PROPOSAL-CORRECTION: The unapproved intake response-vector appendix incorrectly listed clause 12.2 for RoutineControl. The supplied 2013 edition places 0x31 in clause 13.2 with Tables 378–383 and Figure 25. This extraction uses the correct trace. The historical intake appendix remains unchanged and requires its own downstream revision/review before use as an oracle.", "severity": "note"}
- {"description": "STOP-POINT: This is the required affected system-input recheck after AB-01 intake approval. No normative protocol obligation or CAN/UDS product interface is changed. After this revision is approved, align affected item-definition and safety-plan ledgers/entry conditions with AB-01 and EX-01–EX-06 before exercise analysis. No HARA, safety rating, architecture, code, CAN administration or tests are performed in extraction.", "severity": "note"}
- {"description": "AB-01 IMPACT: Updated SYS-PROJECT-EVIDENCE and SYS-PROJECT-PROFILE-REVIEW; added SYS-PROJECT-EXERCISE-BASIS from approved PROJECT-UDS-ISOTP. All 70 other existing records (including normative transport/UDS obligations and four product interfaces), their exact citations/resolutions and original source coverage are retained. RH conceptual sources are not actual new product interfaces. No unchanged decision needs asking again.", "severity": "note"}
