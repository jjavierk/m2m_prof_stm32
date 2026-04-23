/*
 * dma_mem_tests.c
 *
 *  Created on: Apr 18, 2026
 *      Author: javie
 */
#include <string.h>
#include "main.h"
#include "dma_mem_tests.h"
#include "profiler.h"

//#define PROF_COUNTS_INIT

uint8_t data_ramA[MAX_SIZE_COPY];
uint8_t data_ramB[MAX_SIZE_COPY];
const uint8_t data_flashA[MAX_SIZE_COPY];

void mem_test_memset(int value)
{
	memset(data_ramA, 0xAA, MAX_SIZE_COPY);
	memset(data_ramB, 0xAA, MAX_SIZE_COPY);
	memset(data_flashA, 0xAA, MAX_SIZE_COPY);
}

int f2r_no_dma_test(int transfer_size)
{
	if(transfer_size>=MAX_SIZE_COPY)
		return 0;

	profiler_init();
	profiler_start();

	for(int inx_mem = 0; inx_mem<transfer_size; inx_mem++)
	{
		data_ramA[inx_mem] = data_flashA[inx_mem];
	}

	return profiler_stop();

}

int f2r_with_dma_test(int transfer_size)
{
	profiler_init();
#ifdef PROF_COUNTS_INIT
	profiler_start(); // we start the profiler just before configuring the DMA.

	LL_DMA_SetM2MSrcAddress(DMA2, LL_DMA_STREAM_0, (uint32_t) data_flashA);
	LL_DMA_SetM2MDstAddress(DMA2, LL_DMA_STREAM_0, (uint32_t) data_ramA);
	LL_DMA_SetDataLength(DMA2, LL_DMA_STREAM_0, (uint32_t) transfer_size);

	LL_DMA_EnableIT_TC(DMA2, 0);
	LL_DMA_EnableStream(DMA2, 0);

#else

	LL_DMA_SetM2MSrcAddress(DMA2, LL_DMA_STREAM_0, (uint32_t) data_flashA);
	LL_DMA_SetM2MDstAddress(DMA2, LL_DMA_STREAM_0, (uint32_t) data_ramA);
	LL_DMA_SetDataLength(DMA2, LL_DMA_STREAM_0, (uint32_t) transfer_size);

	LL_DMA_EnableIT_TC(DMA2, 0);
	profiler_start(); // we start the profiler as close as the start of the DMA transfer.
	LL_DMA_EnableStream(DMA2, 0);

#endif

	/* We put the MCU into sleep mode while the DMA finished the copy */
	while(!get_dma_cpy_done());


	return profiler_stop();
}

int r2r_no_dma_test(int transfer_size)
{

	if(transfer_size>=MAX_SIZE_COPY)
		return 0;

	profiler_init();
	profiler_start();

	for(int inx_mem = 0; inx_mem<transfer_size; inx_mem++)
	{
		data_ramA[inx_mem] = data_ramB[inx_mem];
	}

	return profiler_stop();
}

int r2r_with_dma_test(int transfer_size)
{
	profiler_init();
#ifdef PROF_COUNTS_INIT
	profiler_start(); // we start the profiler just before configuring the DMA.

	LL_DMA_SetM2MSrcAddress(DMA2, LL_DMA_STREAM_0, (uint32_t) data_ramA);
	LL_DMA_SetM2MDstAddress(DMA2, LL_DMA_STREAM_0, (uint32_t) data_ramB);
	LL_DMA_SetDataLength(DMA2, LL_DMA_STREAM_0, (uint32_t) transfer_size);

	LL_DMA_EnableIT_TC(DMA2, 0);
	LL_DMA_EnableStream(DMA2, 0);

#else

	LL_DMA_SetM2MSrcAddress(DMA2, LL_DMA_STREAM_0, (uint32_t) data_ramA);
	LL_DMA_SetM2MDstAddress(DMA2, LL_DMA_STREAM_0, (uint32_t) data_ramB);
	LL_DMA_SetDataLength(DMA2, LL_DMA_STREAM_0, (uint32_t) transfer_size);

	LL_DMA_EnableIT_TC(DMA2, 0);
	profiler_start(); // we start the profiler as close as the start of the DMA transfer.
	LL_DMA_EnableStream(DMA2, 0);

#endif

	/* We put the MCU into sleep mode while the DMA finished the copy */
	while(!get_dma_cpy_done());


	return profiler_stop();
}

