#ifndef EJAD_CLIENT_PEER_BOUNDARY_H
#define EJAD_CLIENT_PEER_BOUNDARY_H
/*
 * Acceptance peer is the separately pinned Python client environment.
 * This C header marks the boundary only; no peer code is linked into server.
 * Candidate transport peer settings: physical request ID 0x7E0, response 0x7E8.
 * Acceptance cases and raw-byte comparisons remain assigned to SWE.6.
 */
#define EJAD_ACCEPTANCE_PEER_EXTERNAL 1
#endif
