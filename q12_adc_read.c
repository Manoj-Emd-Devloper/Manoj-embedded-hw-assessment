#include <stdint.h>

#define ADC_DR   (*((volatile uint32_t *)0x4001244C))
#define ADC_VREF_MV   3300U
#define ADC_RESOLUTION 4096U   /* 2^12 */
#define NUM_SAMPLES    8U

uint16_t adc_read_average_mv(void)
{
    uint32_t sum = 0;
    uint32_t average = 0;
    uint16_t voltage_mv = 0;

    /* Read NUM_SAMPLES samples */
    for(uint8_t i = 0; i < NUM_SAMPLES; i++)
    {
        sum += ADC_DR;
    }

    /* Compute average */
    average = sum / NUM_SAMPLES;

    /* Convert ADC value to millivolts */
    voltage_mv = (average * ADC_VREF_MV) / ADC_RESOLUTION;

    return voltage_mv;
}

int main()
{
    uint16_t adc_voltage = adc_read_average_mv();

    return 0;
}