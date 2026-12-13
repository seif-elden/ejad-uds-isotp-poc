#ifndef EJAD_APPROVED_CONTRACTS_H
#define EJAD_APPROVED_CONTRACTS_H

#include <stdint.h>

#include <stdbool.h>
#include <stddef.h>

/* Approved design decision: DEC-F1A0-CONSTANTS. */
#define F1A0_CLOCK_HEALTH_AVAILABLE_FLAG UINT32_C(8)
/* Approved design decision: DEC-F1A0-CONSTANTS. */
#define F1A0_FRESHNESS_CONFIRMED_FLAG UINT32_C(4)
/* Approved design decision: DEC-F1A0-CONSTANTS. */
#define F1A0_PRESENT_FLAG UINT32_C(1)
/* Approved design decision: DEC-F1A0-CONSTANTS. */
#define F1A0_RECORD_LENGTH UINT32_C(11)
/* Approved design decision: DEC-F1A0-CONSTANTS. */
#define F1A0_SYNTHETIC_FLAG UINT32_C(128)
/* Approved design decision: DEC-F1A0-CONSTANTS. */
#define F1A0_UDS_RESPONSE_LENGTH UINT32_C(14)
/* Approved design decision: DEC-F1A0-CONSTANTS. */
#define F1A0_UNAVAILABLE_AGE UINT32_C(65535)
/* Approved design decision: DEC-F1A0-CONSTANTS. */
#define F1A0_VALID_FLAG UINT32_C(2)
/* Approved design decision: DEC-F1A0-CONSTANTS. */
#define F1A0_VERSION UINT32_C(1)
/* Approved design decision: DEC-SYNTHETIC-OBSERVATION. */
#define OBS_PRESENT_DEMAND UINT32_C(1)
/* Approved design decision: DEC-SYNTHETIC-OBSERVATION. */
#define OBS_PRESENT_REQUIRED_MASK UINT32_C(31)
/* Approved design decision: DEC-SYNTHETIC-OBSERVATION. */
#define OBS_PRESENT_RPM UINT32_C(2)
/* Approved design decision: DEC-SYNTHETIC-OBSERVATION. */
#define OBS_PRESENT_SEQUENCE UINT32_C(8)
/* Approved design decision: DEC-SYNTHETIC-OBSERVATION. */
#define OBS_PRESENT_TEMPERATURE UINT32_C(4)
/* Approved design decision: DEC-SYNTHETIC-OBSERVATION. */
#define OBS_PRESENT_TIMESTAMP UINT32_C(16)
/* Approved interface: IF-SYNTHETIC-OBSERVATION. */
bool read_synthetic_observation(uint8_t * present_mask, uint8_t * demand_percent, uint16_t * rpm, int16_t * temperature_deci_c, uint16_t * sequence, uint64_t * acquisition_monotonic_ns);

#endif
