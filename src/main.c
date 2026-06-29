#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/adc.h>


//ADC
#define ADC_RESOLUTION      12
#define ADC_CHANNEL_ID      0  //Canal do ADC, veja a pinagem
#define ADC_VREF_MV         3300

void adc_init();
int my_adc_read();
void led_init();

void main(void)
{
    led_init();
    adc_init();
    while (1) 
    {
        int sample = my_adc_read();
        double mv = (double)(sample * ADC_VREF_MV) / (1 << ADC_RESOLUTION);
        printk("ADC: %d (raw), %f mV\n", sample, mv);

        if (mv > (ADC_VREF_MV / 2)) 
        {
            PTD->PCOR = (1 << 1);  // PCOR (Port Clear Output Register) envia 0 -> Liga Azul
            PTB->PSOR = (1 << 19); // PSOR (Port Set Output Register) envia 1 -> Desliga Verde
        } 
        else 
        {
            PTB->PCOR = (1 << 19); // Liga Verde
            PTD->PSOR = (1 << 1);  // Desliga Azul
        }

        k_sleep(K_SECONDS(5));
    }
}

void led_init(void)
{
    SIM->SCGC5 |= SIM_SCGC5_PORTB_MASK | SIM_SCGC5_PORTD_MASK;

    PORTB->PCR[19] = PORT_PCR_MUX(1); 
    PORTD->PCR[1]  = PORT_PCR_MUX(1);

    PTB->PDDR |= (1 << 19);
    PTD->PDDR |= (1 << 1);

    PTB->PSOR = (1 << 19);
    PTD->PSOR = (1 << 1);
}

void adc_init()
{
    SIM->SCGC5 |= SIM_SCGC5_PORTE_MASK; // Ativando o clock da gpio

    PORTE->PCR[20] &= ~PORT_PCR_MUX_MASK;    

    SIM->SCGC6 |= SIM_SCGC6_ADC0_MASK;

    ADC0->SC2 &= ~ADC_SC2_ADTRG_MASK;
    ADC0->CFG1 = ADC_CFG1_MODE(1) | ADC_CFG1_ADICLK(0) | ADC_CFG1_ADIV(0);
}

int my_adc_read() 
{
    ADC0->SC1[0] = ADC_SC1_ADCH(0);

    while (!(ADC0->SC1[0] & ADC_SC1_COCO_MASK)) 
    {
    }
    return ADC0->R[0];
}