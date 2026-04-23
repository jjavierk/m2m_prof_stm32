/*
 * profiler.c
 *
 *  Created on: Apr 18, 2026
 *      Author: javie
 */


#include "profiler.h"

unsigned int cycle_count_start = 0;
unsigned int cycle_count_stop = 0;
volatile unsigned int * DWT_CYCCNT  = (volatile unsigned int *) 0xE0001004; // cycle count register
volatile unsigned int * DWT_CONTROL = (volatile unsigned int *) 0xE0001000; // control register
volatile unsigned int * SCB_DEMCR   = (volatile unsigned int *) 0xE000EDFC; // debug exception and monitor control register

void profiler_init()
{
	*SCB_DEMCR = *SCB_DEMCR | 0x01000000;
	*DWT_CYCCNT = 0; // reset the counter
	*DWT_CONTROL = *DWT_CONTROL | 1 ; // enable the counter
}

void profiler_start()
{
	cycle_count_start = *DWT_CYCCNT;
}

int profiler_stop()
{
	cycle_count_stop = *DWT_CYCCNT;
	return (cycle_count_stop - cycle_count_start);
}
