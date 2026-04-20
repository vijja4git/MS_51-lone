#include "ms51_registers.h"
#include "namur_config.h"
#include "platform_ms51.h"

static uint16_t adc_read_once_counts(uint8_t channel)
{
    uint16_t result;

    ADCON0 &= (uint8_t)~0x0Fu;
    ADCON0 |= (channel & 0x0Fu);
    ADCON0 |= 0x40u; /* Set ADCS bit to start conversion. */

    while ((ADCON0 & 0x10u) == 0u) {
        /* Wait for ADC completion flag. */
    }

    ADCON0 &= (uint8_t)~0x10u; /* Clear completion flag. */

    result = (uint16_t)ADCRH;
    result = (uint16_t)((result << 4u) | (uint16_t)(ADCRL & 0x0Fu));

    return result;
}

void ms51_adc_init(void)
{
    /* Enable ADC and keep default right alignment in this curated model. */
    ADCON1 = (ADCON1 & (uint8_t)~0x01u) | 0x01u;
}

uint16_t ms51_adc_read_average_counts(uint8_t channel_index)
{
    uint8_t i;
    uint32_t sum = 0u;

    for (i = 0u; i < NAMUR_ADC_SAMPLE_COUNT; i++) {
        sum += (uint32_t)adc_read_once_counts(channel_index);
    }

    return (uint16_t)(sum / NAMUR_ADC_SAMPLE_COUNT);
}

uint16_t ms51_adc_read_channel_current_ua(uint8_t channel_index)
{
    uint16_t averaged_counts;
    uint32_t numerator;

    averaged_counts = ms51_adc_read_average_counts(channel_index);
    numerator = (uint32_t)averaged_counts * (uint32_t)NAMUR_ADC_VREF_MV * 1000u;

    return (uint16_t)(numerator /
                      ((uint32_t)NAMUR_ADC_RESOLUTION_COUNTS *
                       (uint32_t)NAMUR_SHUNT_RESISTOR_OHMS));
}
