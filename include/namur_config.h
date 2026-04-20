#ifndef NAMUR_CONFIG_H
#define NAMUR_CONFIG_H

#include <stdint.h>

#define NAMUR_CHANNEL_COUNT                 2u

#define NAMUR_FAULT_LEAD_BREAK_UA           150u
#define NAMUR_FAULT_SHORT_CIRCUIT_UA        6000u
#define NAMUR_SWITCH_ON_THRESHOLD_UA        2100u
#define NAMUR_SWITCH_OFF_THRESHOLD_UA       1200u

#define NAMUR_MAIN_LOOP_PERIOD_MS           20u

#define NAMUR_ADC_RESOLUTION_COUNTS         4095u
#define NAMUR_ADC_SAMPLE_COUNT              8u
#define NAMUR_ADC_VREF_MV                   5000u
#define NAMUR_SHUNT_RESISTOR_OHMS           500u

#endif /* NAMUR_CONFIG_H */
