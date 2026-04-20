#ifndef NAMUR_TYPES_H
#define NAMUR_TYPES_H

#include <stdint.h>
#include "namur_config.h"

typedef enum {
    NAMUR_FAULT_NONE = 0,
    NAMUR_FAULT_LEAD_BREAK,
    NAMUR_FAULT_SHORT_CIRCUIT
} namur_fault_t;

typedef struct {
    uint8_t latch_on;
} namur_channel_state_t;

typedef struct {
    uint16_t current_ua;
    uint8_t dip_nc_mode;
} namur_channel_input_t;

typedef struct {
    uint8_t logical_on;
    uint8_t led_on;
    namur_fault_t fault;
} namur_channel_output_t;

typedef struct {
    namur_channel_input_t channels[NAMUR_CHANNEL_COUNT];
} namur_inputs_t;

typedef struct {
    namur_channel_output_t channels[NAMUR_CHANNEL_COUNT];
    uint8_t global_fault_led_on;
} namur_outputs_t;

typedef struct {
    namur_channel_state_t channels[NAMUR_CHANNEL_COUNT];
} namur_state_t;

#endif /* NAMUR_TYPES_H */
