#include "spi.h"
#include "gpio.h"
#include "samd21g18a.h"

void spi_init(void)
{

    gpio_spi_init();

    // Enable the SERCOM1 APBC peripheral clock
    PM_REGS->PM_APBCMASK |= PM_APBCMASK_SERCOM1_Msk;

    // Wait for GLCK synchronization
    while ((GCLK_REGS->GCLK_STATUS & 
        GCLK_STATUS_SYNCBUSY_Msk) != 0u) {}



     //Route GCLK generator 0 to SERCOM1 and enable it
    GCLK_REGS->GCLK_CLKCTRL =
        GCLK_CLKCTRL_ID_SERCOM1_CORE |
        GCLK_CLKCTRL_GEN_GCLK0 |
        GCLK_CLKCTRL_CLKEN(1u);

    // Wait for GCLK synchronization
    while ((GCLK_REGS->GCLK_STATUS & 
        GCLK_STATUS_SYNCBUSY_Msk) != 0u) {}

    /*
     * Software reset SERCOM1
     * SPIM is the SPI master register view in this header.
     */
    SERCOM1_REGS->SPIM.SERCOM_CTRLA =
        SERCOM_SPIM_CTRLA_SWRST(1u);

    // Wait for synchronization of the software reset
    while ((SERCOM1_REGS->SPIM.SERCOM_SYNCBUSY &
            SERCOM_SPIM_SYNCBUSY_SWRST_Msk) != 0u) {}

    /*
     * SPI Master, mode 0, MSB first
     * DOPO = PAD0 MOSI, PAD1 SCK
     * DIPO = PAD3 MISO (no need for now)
     */
    SERCOM1_REGS->SPIM.SERCOM_CTRLA =
        SERCOM_SPIM_CTRLA_MODE_SPI_MASTER |
        SERCOM_SPIM_CTRLA_DOPO_PAD0; 
        // | SERCOM_SPIM_CTRLA_DIPO_PAD3;

    /*
     * Set the character size to 8 bits.
     * RXEN not set for now, since nokia doesnt return anything
     */
    SERCOM1_REGS->SPIM.SERCOM_CTRLB =
        SERCOM_SPIM_CTRLB_CHSIZE_8_BIT; 
        // | SERCOM_SPIM_CTRLB_RXEN(1u);

    /*
     * SPI clock, 500kHz for now?
     * BAUD = 47 gives 48 MHz / (2 * (47 + 1)) = 500 kHz.
     */
    SERCOM1_REGS->SPIM.SERCOM_BAUD =
        SERCOM_SPIM_BAUD_BAUD(47u);

    // Enable SPI
    SERCOM1_REGS->SPIM.SERCOM_CTRLA |=
        SERCOM_SPIM_CTRLA_ENABLE(1u);

    // Wait for synchronization of the enable
    while ((SERCOM1_REGS->SPIM.SERCOM_SYNCBUSY & 
        SERCOM_SPIM_SYNCBUSY_ENABLE_Msk) != 0u) {}
}

void spi_write(uint8_t data)
{
    //Wait until transmit DATA register is empty
    while ((SERCOM1_REGS->SPIM.SERCOM_INTFLAG & 
        SERCOM_SPIM_INTFLAG_DRE_Msk) == 0u) {}

    SERCOM1_REGS->SPIM.SERCOM_DATA = data;

    // Wait until the byte has completely left the SPI
    while ((SERCOM1_REGS->SPIM.SERCOM_INTFLAG & 
        SERCOM_SPIM_INTFLAG_TXC_Msk) == 0u) {}
}
