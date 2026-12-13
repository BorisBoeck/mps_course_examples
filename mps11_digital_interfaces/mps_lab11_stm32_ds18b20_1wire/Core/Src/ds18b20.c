#include "ds18b20.h"
#include "onewire.h"

#define CMD_SKIP_ROM         0xCCU
#define CMD_CONVERT_T        0x44U
#define CMD_READ_SCRATCHPAD  0xBEU

static uint8_t crc8(const uint8_t *data, uint8_t length)
{
    uint8_t crc = 0U;
    for (uint8_t i = 0U; i < length; i++)
    {
        uint8_t in = data[i];
        for (uint8_t bit = 0U; bit < 8U; bit++)
        {
            uint8_t mix = (uint8_t)((crc ^ in) & 0x01U);
            crc >>= 1U;
            if (mix != 0U) crc ^= 0x8CU;
            in >>= 1U;
        }
    }
    return crc;
}

bool ds18b20_is_present(void)
{
    return onewire_reset();
}

bool ds18b20_start_conversion(void)
{
    if (!onewire_reset()) return false;
    onewire_write_byte(CMD_SKIP_ROM);
    onewire_write_byte(CMD_CONVERT_T);
    return true;
}

bool ds18b20_read_temperature_tenths(int16_t *temperature_tenths)
{
    uint8_t scratchpad[9];
    if (temperature_tenths == 0) return false;
    if (!onewire_reset()) return false;
    onewire_write_byte(CMD_SKIP_ROM);
    onewire_write_byte(CMD_READ_SCRATCHPAD);
    for (uint8_t i = 0U; i < 9U; i++) scratchpad[i] = onewire_read_byte();
    if (crc8(scratchpad, 8U) != scratchpad[8]) return false;
    int16_t raw = (int16_t)(((uint16_t)scratchpad[1] << 8U) | scratchpad[0]);
    *temperature_tenths = (int16_t)(((int32_t)raw * 10) / 16);
    return true;
}
