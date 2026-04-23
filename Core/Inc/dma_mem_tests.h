/*
 * dma_mem_tests.h
 *
 *  Created on: Apr 18, 2026
 *      Author: javie
 */

#ifndef INC_DMA_MEM_TESTS_H_
#define INC_DMA_MEM_TESTS_H_

int f2r_no_dma_test(int transfer_size);
int f2r_with_dma_test(int transfer_size);

int r2r_no_dma_test(int transfer_size);
int r2r_with_dma_test(int transfer_size);

#define MAX_SIZE_COPY	5000
#define COPY_CHUNK_RESOLUTION 50

#endif /* INC_DMA_MEM_TESTS_H_ */
