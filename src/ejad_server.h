#ifndef EJAD_SERVER_H
#define EJAD_SERVER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define EJAD_MAX_PDU 4095U
#define EJAD_CAN_RX_ID 0x7E0U
#define EJAD_CAN_TX_ID 0x7E8U

enum { EJAD_N_OK=0, EJAD_N_TIMEOUT_A=1, EJAD_N_TIMEOUT_BS=2, EJAD_N_TIMEOUT_CR=3, EJAD_N_TIMEOUT_CS=4, EJAD_N_WRONG_SN=5, EJAD_N_BUFFER_OVFLW=6, EJAD_N_INVALID_FS=7, EJAD_N_WFT_OVRN=8, EJAD_N_UNEXP_PDU=9 };

typedef struct {
    uint32_t can_id;
    uint8_t dlc;
    uint8_t data[8];
} EjadCanFrame;

typedef struct {
    uint8_t session;
    bool unlocked;
    bool seed_pending;
    uint32_t seed;
    uint8_t failed_keys;
    uint64_t lockout_until_ns;
    uint64_t s3_deadline_ns;
    bool sum_active;
    bool fan_active;
    bool sum_available;
    bool fan_available;
    uint32_t sum_result;
    uint8_t fan_result[6];
    uint64_t fan_generation;
    uint8_t rx_data[EJAD_MAX_PDU];
    size_t rx_length;
    size_t rx_used;
    uint8_t rx_next_sn;
    uint8_t rx_block_count;
    uint8_t rx_wait_count;
    bool rx_resource_available;
    bool rx_waiting_resource;
    bool rx_active;
    uint64_t rx_deadline_ns;
    uint8_t tx_data[EJAD_MAX_PDU];
    size_t tx_length;
    size_t tx_sent;
    uint8_t tx_next_sn;
    uint8_t tx_block_size;
    uint8_t tx_block_sent;
    uint8_t tx_wait_count;
    uint64_t tx_due_ns;
    uint64_t tx_bs_deadline_ns;
    uint64_t tx_cs_deadline_ns;
    uint64_t tx_stmin_ns;
    bool tx_stmin_reserved;
    bool tx_active;
    bool tx_wait_fc;
    bool tx_confirmation_pending;
    uint64_t tx_confirmation_deadline_ns;
    bool rx_fc_confirmation_pending;
    bool session_transition_pending;
    uint8_t pending_session;
    uint8_t last_transport_result;
} EjadServer;

void ejad_server_init(EjadServer *server);
void ejad_synthetic_clear(void);
void ejad_synthetic_set(uint8_t mask, uint8_t demand, uint16_t rpm,
                       int16_t temperature_deci_c, uint16_t sequence,
                       uint64_t acquisition_monotonic_ns);
bool ejad_encode_f1a0_record(bool present, uint8_t mask, uint8_t demand,
                             uint16_t rpm, int16_t temperature_deci_c,
                             uint16_t sequence, uint8_t record[11]);
bool ejad_handle_uds(EjadServer *server, const uint8_t *request,
                     size_t request_length, uint64_t now_ns,
                     uint8_t *response, size_t capacity,
                     size_t *response_length, bool *suppress_positive);
bool ejad_server_receive(EjadServer *server, const EjadCanFrame *incoming,
                         uint64_t now_ns, EjadCanFrame *outgoing,
                         bool *has_outgoing);
void ejad_server_set_rx_resource_available(EjadServer *server, bool available);
void ejad_server_tx_submitted(EjadServer *server, uint64_t request_ns);
void ejad_server_tx_confirm(EjadServer *server, uint64_t confirmation_ns);
void ejad_server_tx_failed(EjadServer *server);
bool ejad_server_poll(EjadServer *server, uint64_t now_ns,
                      EjadCanFrame *outgoing, bool *has_outgoing);
int ejad_server_run(const char *interface_name);

#endif
