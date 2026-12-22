<div align="center">

# AVR USART Driver

**A register-level USART driver for the ATmega2560, written in C++.**

[![MCU](https://img.shields.io/badge/MCU-ATmega2560-0A7A5A?style=flat-square)](https://www.microchip.com/en-us/product/ATmega2560)
[![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=flat-square&logo=c%2B%2B)](https://isocpp.org/)
[![Board](https://img.shields.io/badge/Board-Arduino%20Mega-00979D?style=flat-square&logo=arduino)](https://www.arduino.cc/)
[![Simulation](https://img.shields.io/badge/Simulation-Wokwi-7B3FE4?style=flat-square)](https://wokwi.com/)

[**Open the Wokwi simulation ↗**](https://wokwi.com/projects/480187210014824449)

*Learning and controlling microcontroller peripherals through direct register access.*

</div>

---

## Project status

> **Experimental / learning project**
>
> The USART0 transmit example has been tested in the Wokwi Arduino Mega 2560 simulation. The message `Hello UNO Mega 2560 !` was observed successfully. This verifies that example only; it does not establish that every configuration, USART instance, or receive path has been tested.

## Overview

This project implements a basic USART driver for the **ATmega2560** using direct memory-mapped register access. It provides configuration declarations and polling-based transmit and receive functions without using the Arduino `Serial` API.

The goal is to understand how the USART peripheral is configured and operated at register level.

### Features

- Direct access to USART peripheral registers.
- Register-block definitions for USART0, USART1, USART2, and USART3.
- Configuration options for data bits, parity, and stop bits.
- Polling-based byte transmission.
- Polling-based byte reception.
- No dependency on Arduino's `Serial` API.

**Not currently implemented:** interrupt-driven communication, ring buffers, non-blocking reception, and public error reporting.

## Hardware and software

| Item | Details |
|---|---|
| Microcontroller | ATmega2560 |
| Example board | Arduino Mega 2560 |
| Peripheral | Hardware USART |
| USART instances represented | USART0–USART3 |
| Language | C++ |
| Simulation | Wokwi |

> The register addresses defined in `USART.h` are specific to the ATmega2560. Do not reuse them unchanged on another AVR device, such as the ATmega328P.

## Repository structure

```text
UsartDriver/
├── USART.h           # Register definitions, configuration types and API declarations
├── USART.cpp         # USART driver implementation
├── sketch.ino        # Arduino Mega 2560 example
├── diagram.json      # Wokwi circuit configuration
└── wokwi-project.txt # Wokwi project reference
```

## USART register map

The `USART_reg` structure represents the peripheral registers in this order:

| Structure member | Hardware register |
|---|---|
| `UCSRxA` | USART Control and Status Register A |
| `UCSRxB` | USART Control and Status Register B |
| `UCSRxC` | USART Control and Status Register C |
| `RESERVED0` | Reserved address |
| `UBRRxL` | USART Baud Rate Register Low |
| `UBRRxH` | USART Baud Rate Register High |
| `UDRx` | USART I/O Data Register |
| `RESERVED1` | Reserved address |

The register members are declared `volatile` because they refer to memory-mapped hardware. This tells the compiler that accesses to these locations are observable operations and must not be optimized away as ordinary memory accesses.

## API reference

Include the driver header:

```cpp
#include "USART.h"
```

### USART instances

| Macro | Description |
|---|---|
| `USART0` | Pointer to the USART0 register block |
| `USART1` | Pointer to the USART1 register block |
| `USART2` | Pointer to the USART2 register block |
| `USART3` | Pointer to the USART3 register block |

These macros use the ATmega2560 register addresses.

### Configuration structure

```cpp
typedef struct {
    USART_DataBits databit;
    USART_ParityBits paritybit;
    USART_StopBits stopbit;
    int BAURD_RATE;
} USART_config;
```

The structure groups the frame settings passed to `USART_init()`.

The baud-rate field is currently an `int`. The implementation contains hard-coded register values for 9600 and 115200 baud; those values depend on the CPU clock and USART speed mode.

### `USART_init()`

```cpp
void USART_init(USART_reg *usart, USART_config *config);
```

Initializes the selected USART using the supplied configuration.

| Parameter | Description |
|---|---|
| `usart` | Pointer to the USART register block, for example `USART0` |
| `config` | Pointer to the configuration structure |

The implementation handles only the baud-rate values explicitly provided in its source. See [Known limitations](#known-limitations).

### `USART_Tx()`

```cpp
void USART_Tx(USART_reg *usart, uint8_t *data);
```

Transmits a null-terminated byte sequence using polling.

The function checks the Data Register Empty (`UDRE`) flag before writing each byte to `UDRx`. It continues until it reaches the null terminator (`'\0'`).

| Parameter | Description |
|---|---|
| `usart` | Pointer to the selected USART register block |
| `data` | Pointer to a null-terminated byte sequence |

**API note:** The current pointer is not `const`-qualified. The example therefore casts the string literal to `uint8_t *`. A future API revision should accept read-only data, for example `const uint8_t *`, rather than casting away constness.

### `USART_Rx()`

```cpp
uint8_t USART_Rx(USART_reg *usart);
```

Receives one byte using polling.

The function enables the receiver, waits for the Receive Complete (`RXC`) flag, reads `UDRx`, and returns the received byte.

| Parameter | Description |
|---|---|
| `usart` | Pointer to the selected USART register block |

**Return value:** The received byte.

This function is blocking. It waits until a byte arrives and currently has no timeout or non-blocking mode.

## Configuration options

### Data bits

```cpp
typedef enum {
    usart_DataBits_5  = 5,
    usart_DataBits_6  = 6,
    usart_DataBits_7  = 7,
    usart_DataBits_8  = 8,
    usart_DataBits_9  = 9
} USART_DataBits;
```

The header declares 5-, 6-, 7-, 8-, and 9-bit options. The current implementation handles 5 through 8 data bits; 9-bit mode is not implemented.

### Parity

```cpp
typedef enum {
    usart_EvenParity,
    usart_OddParity,
    usart_NoneParity
} USART_ParityBits;
```

Available declarations:

- Even parity
- Odd parity
- No parity

### Stop bits

```cpp
typedef enum {
    usart_StopBit_1,
    usart_StopBit_2
} USART_StopBits;
```

Available declarations:

- 1 stop bit
- 2 stop bits

## Usage example

The following example shows the configuration used by the supplied Arduino Mega 2560 sketch. The USART0 transmit example has been tested in Wokwi.

```cpp
#include "USART.h"

void setup()
{
    USART_config uart = {
        .databit = usart_DataBits_8,
        .paritybit = usart_NoneParity,
        .stopbit = usart_StopBit_1,
        .BAURD_RATE = 9600
    };

    USART_init(USART0, &uart);

    USART_Tx(USART0, (uint8_t *)"Hello UNO Mega 2560 !");
}

void loop()
{
}
```

### Example configuration

| Setting | Value |
|---|---|
| USART instance | USART0 |
| Baud rate | 9600 |
| Data bits | 8 |
| Parity | None |
| Stop bits | 1 |
| Frame format | **9600, 8-N-1** |

The example demonstrates this specific transmit configuration. It should not be interpreted as verification of every driver feature.

## How it works

### Transmit flow

For each character, the transmit routine:

1. Checks the `UDRE` flag in `UCSRxA`.
2. Waits until the data register is empty.
3. Writes the byte to `UDRx`.
4. Advances the data pointer.
5. Repeats until the null terminator is reached.

This is polling-based transmission. The CPU remains occupied while waiting for the data register to become available.

### Receive flow

The receive routine:

1. Enables the receiver through `UCSRxB`.
2. Checks the `RXC` flag in `UCSRxA`.
3. Waits until a byte has been received.
4. Reads the byte from `UDRx`.
5. Returns the received byte.

This is also polling-based and blocking.

## Simulation and verification

The project includes a Wokwi simulation for the Arduino Mega 2560.

**[Open the Wokwi project](https://wokwi.com/projects/480187210014824449)**

### Verification record

| Test item | Result |
|---|---|
| Environment | Wokwi – Arduino Mega 2560 |
| USART instance | USART0 |
| Configuration | 9600 baud, 8 data bits, no parity, 1 stop bit |
| Transmitted message | `Hello UNO Mega 2560 !` |
| Result | Successful transmission, as confirmed by the project author |

The supplied `diagram.json` includes an Arduino Mega 2560 and a logic analyzer. The diagram connects the analyzer ground to board ground, but does not define a signal connection from the analyzer to a USART TX or RX pin. The reported test therefore confirms the example's message transmission, not a logic-analyzer waveform measurement or complete verification of all USART functions.

## Known limitations

| Area | Current limitation | Possible improvement |
|---|---|---|
| Baud-rate programming | Hard-coded register values for 9600 and 115200 baud; values depend on CPU clock and USART speed mode. | Calculate the register value from the clock and selected mode, or document and validate clock assumptions. |
| Data-bit selection | 5–8 data bits are handled; 9-bit mode is not implemented. | Implement 9-bit operation, including ninth-bit handling. |
| Register configuration | Configuration fields are set with bitwise OR without first clearing relevant fields. Reinitialization may retain old settings. | Clear the relevant bit fields before applying new values. |
| TX/RX enable | TX is enabled inside `USART_Tx()` and RX inside `USART_Rx()`, rather than both being configured by `USART_init()`. | Define a consistent initialization and enable policy. |
| Transmit API | `uint8_t *` is not const-correct; the example casts a string literal. | Accept a read-only pointer such as `const uint8_t *`. |
| Receive behaviour | Blocking, with no timeout or non-blocking mode. | Add timeout or non-blocking alternatives. |
| Error handling | Framing, parity, and data-overrun errors are not reported through the public API. | Add status and error reporting. |
| Concurrency | Interrupt-driven and buffered communication are not implemented. | Consider interrupt-driven RX/TX and ring buffers. |

These limitations are listed to distinguish the current implementation from planned improvements.

## Future improvements

- Calculate and validate baud-rate settings for supported clock frequencies and USART modes.
- Correct and validate all frame-format configuration fields.
- Implement 9-bit data transmission and reception.
- Add configurable transmitter and receiver enable behaviour.
- Add USART status and error reporting.
- Add timeout or non-blocking receive support.
- Add interrupt-driven transmission and reception.
- Add ring-buffer support.
- Test multiple USART instances and frame configurations.

## Author

**Gangai Gowsic P**

This project is part of a register-level embedded systems learning journey, focused on understanding and controlling microcontroller peripherals through their hardware registers.

---

<div align="center">

**Understand the hardware. Control the bits. Build the driver.**

If you find an issue or have a suggestion, feel free to open an issue.

</div>
