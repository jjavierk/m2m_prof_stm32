# LAB5-M2M-DMA

Profiling memory copy performance on an `STM32F407VGT6` using two execution paths:

- CPU copy with a regular byte loop
- DMA memory-to-memory copy using `DMA2_Stream0`

The goal of this lab is to compare the cycle cost of copying data with the CPU versus DMA for different transfer sizes and for two source/destination combinations:

- Flash -> RAM
- RAM -> RAM

This project does not stream results over UART or semihosting. The benchmark writes the measurements into global arrays, stops in an infinite loop, and the results are then copied manually from the debugger. The Python file is only used to turn those copied values into plots.

## Project Summary

The firmware runs four benchmark functions for transfer sizes up to about `5 KB`:

- `f2r_no_dma_test()`: Flash -> RAM with CPU
- `f2r_with_dma_test()`: Flash -> RAM with DMA
- `r2r_no_dma_test()`: RAM -> RAM with CPU
- `r2r_with_dma_test()`: RAM -> RAM with DMA

Cycle measurements are taken with the Cortex-M `DWT_CYCCNT` hardware cycle counter in [Core/Src/profiler.c](Core/Src/profiler.c).

DMA is configured in memory-to-memory mode in [Core/Src/main.c](Core/Src/main.c) with:

- `DMA2_Stream0`
- byte transfers
- increment enabled on source and destination
- FIFO enabled
- transfer-complete interrupt enabled

When the benchmark finishes, `main()` stays in `while(1);`, which lets you inspect:

- `results_f2r_no_dma`
- `results_f2r_with_dma`
- `results_r2r_no_dma`
- `results_r2r_with_dma`

in the debugger and copy them into [main.py](main.py).

## How The Measurement Works

### CPU path

The CPU versions perform a simple byte-by-byte loop:

```c
for (int inx_mem = 0; inx_mem < transfer_size; inx_mem++) {
    data_ramA[inx_mem] = data_flashA[inx_mem];
}
```

or, for RAM-to-RAM:

```c
for (int inx_mem = 0; inx_mem < transfer_size; inx_mem++) {
    data_ramA[inx_mem] = data_ramB[inx_mem];
}
```

### DMA path

The DMA versions program source address, destination address, and transfer length, enable the transfer-complete interrupt, start profiling, and then enable the DMA stream. Completion is detected through `DMA2_Stream0_IRQHandler()` in [Core/Src/stm32f4xx_it.c](Core/Src/stm32f4xx_it.c), which sets a flag read by `get_dma_cpy_done()`.

Although the source code comment mentions sleep mode, the current implementation actually busy-waits until the DMA completion flag is set.

### Profiling details

[Core/Src/profiler.c](Core/Src/profiler.c) enables the DWT cycle counter directly through:

- `SCB_DEMCR`
- `DWT_CONTROL`
- `DWT_CYCCNT`

Each test:

1. Resets/enables the cycle counter
2. Captures the start count
3. Executes the copy
4. Captures the stop count
5. Stores elapsed cycles in a results array

There is also an optional `PROF_COUNTS_INIT` macro in [Core/Src/dma_mem_tests.c](Core/Src/dma_mem_tests.c). If enabled, the DMA timing includes more of the DMA setup cost. In the current code it is commented out, so the measured DMA interval starts as close as possible to `LL_DMA_EnableStream(...)`.

## Benchmark Sweep

The main loop in [Core/Src/main.c](Core/Src/main.c) runs the tests across 100 transfer sizes using:

- maximum copy size: `5000` bytes
- resolution: `50` bytes

These values come from [Core/Inc/dma_mem_tests.h](Core/Inc/dma_mem_tests.h):

```c
#define MAX_SIZE_COPY 5000
#define COPY_CHUNK_RESOLUTION 50
```

The benchmark is executed once, results are stored, and then execution stops in an infinite loop for debugger inspection.

## How To Reproduce

### Firmware side

1. Open the project in STM32CubeIDE.
2. Build and flash the target.
3. Start a debug session.
4. Let the program run until it reaches the final infinite loop in `main()`.
5. Inspect the four global `results_*` arrays in the debugger.
6. Copy those values into [main.py](main.py).

### Plotting side

[main.py](main.py) uses:

- `matplotlib`
- `numpy`

to generate:

- `flash.png`
- `ram.png`

Run it with:

```bash
python main.py
```

## Current Recorded Results

The current repository already includes one captured dataset in [main.py](main.py) and the generated figures:

![Flash to RAM](flash.png)

![RAM to RAM](ram.png)

From the arrays currently stored in the repo, the approximate crossover points are:

- Flash -> RAM: DMA becomes faster at about `77 bytes`
- RAM -> RAM: DMA becomes faster at about `153 bytes`

These crossover values come from the current copied measurements in the plotting script, not from live parsing of the target.

## File Guide

- [Core/Src/main.c](Core/Src/main.c): application entry point and DMA initialization
- [Core/Src/dma_mem_tests.c](Core/Src/dma_mem_tests.c): benchmark implementations
- [Core/Src/profiler.c](Core/Src/profiler.c): DWT-based cycle counter profiler
- [Core/Src/stm32f4xx_it.c](Core/Src/stm32f4xx_it.c): DMA interrupt handler and completion flag
- [Core/Inc/dma_mem_tests.h](Core/Inc/dma_mem_tests.h): benchmark limits and function declarations
- [main.py](main.py): offline plotting of copied debugger results
- [LAB5-M2M-DMA.ioc](LAB5-M2M-DMA.ioc): STM32CubeMX configuration

## Notes

- Target MCU configured in the project: `STM32F407VGT6`
- System clock is currently configured from `HSI` at `16 MHz`
- Results are measured in CPU cycles, not time in seconds
- The Python script is not part of the embedded benchmark; it is only for visualization after data capture
