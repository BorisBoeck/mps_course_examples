#include "onewire.h"
#include "main.h"

static void delay_us(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = (SystemCoreClock / 1000000U) * us;
    while ((uint32_t)(DWT->CYCCNT - start) < ticks) { }
}

static void bus_low(void)
{
    ONEWIRE_DQ_GPIO_Port->BSRR = ((uint32_t)ONEWIRE_DQ_Pin << 16U);
}

static void bus_release(void)
{
    ONEWIRE_DQ_GPIO_Port->BSRR = (uint32_t)ONEWIRE_DQ_Pin;
}

static bool bus_read(void)
{
    return (ONEWIRE_DQ_GPIO_Port->IDR & ONEWIRE_DQ_Pin) != 0U;
}

static uint32_t lock_interrupts(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}

static void restore_interrupts(uint32_t primask)
{
    if (primask == 0U) __enable_irq();
}

void onewire_init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0U;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
    bus_release();
}

bool onewire_reset(void)
{
    /*
     * A reset LOW pulse may be longer than the minimum, so interrupts
     * can remain enabled during this relatively long interval.
     */
    bus_low();
    delay_us(500U);

    /*
     * Protect only the timing-critical release/presence-sampling window.
     * This keeps the interrupt-blocked interval short.
     */
    uint32_t p = lock_interrupts();
    bus_release();
    delay_us(70U);
    bool presence = !bus_read();
    restore_interrupts(p);

    delay_us(430U);
    return presence;
}

void onewire_write_bit(bool value)
{
    uint32_t p = lock_interrupts();
    bus_low();
    if (value)
    {
        delay_us(6U);
        bus_release();
        delay_us(64U);
    }
    else
    {
        delay_us(60U);
        bus_release();
        delay_us(10U);
    }
    restore_interrupts(p);
}

bool onewire_read_bit(void)
{
    uint32_t p = lock_interrupts();
    bus_low();
    delay_us(3U);
    bus_release();
    delay_us(9U);
    bool value = bus_read();
    delay_us(55U);
    restore_interrupts(p);
    return value;
}

void onewire_write_byte(uint8_t value)
{
    for (uint8_t i = 0U; i < 8U; i++)
    {
        onewire_write_bit((value & 0x01U) != 0U);
        value >>= 1U;
    }
}

uint8_t onewire_read_byte(void)
{
    uint8_t value = 0U;
    for (uint8_t i = 0U; i < 8U; i++)
    {
        if (onewire_read_bit()) value |= (uint8_t)(1U << i);
    }
    return value;
}
