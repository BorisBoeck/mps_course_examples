# mps11_stm32_ds18b20_1wire

Minimal reference for NUCLEO-F303K8 + externally powered DS18B20.

Connections:
- D3 / PB0 -> DQ
- 3.3 V -> VDD
- GND -> GND
- 4.7 kOhm external pull-up from DQ to 3.3 V

CubeMX:
- PB0 as GPIO Output, Open Drain, No Pull, initial HIGH.
- User label: ONEWIRE_DQ.

The example assumes normal external power, not parasite power.
The 1-Wire driver uses the Cortex-M4 DWT cycle counter for microsecond timing.
The application waits non-blockingly for the maximum 12-bit conversion time.

Observe in Live Expressions:
- example_temperature_tenths
- example_temperature_valid

Example: 247 means 24.7 degrees C.
