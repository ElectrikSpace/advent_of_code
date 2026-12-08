// CUDA vector add: C[i] = A[i] + B[i] for N elements.
//
// Run ./setup.sh once first: it unpacks the CUDA toolkit (nvcc) into
// ./toolchain without touching the system.
#include <cstdio>
#include <cstdlib>
#include <stdint.h>
#include <cuda_runtime.h>

#include "input.h"

#define CUDA_CHECK(call)                                                  \
	do {                                                                  \
		cudaError_t err = (call);                                         \
		if (err != cudaSuccess) {                                         \
			fprintf(stderr, "CUDA error at %s:%d: %s\n",                  \
					__FILE__, __LINE__, cudaGetErrorString(err));        \
			exit(1);                                                      \
		}                                                                 \
	} while (0)

#define MAX_ITERATIONS 64

__global__ void step1_execute(const instruction *instructions, bool *numbers, int n) {
	int id = blockIdx.x * blockDim.x + threadIdx.x;
	if (id < n) {
      int ins[3];
      int rem = id;
      int nb_instructions = 1;
      if (rem < INPUT_LEN)
        ;
      else if (rem < (INPUT_LEN*INPUT_LEN+INPUT_LEN)) {
        rem = rem - INPUT_LEN;
        nb_instructions = 2;
      }
      else {
        rem = rem - INPUT_LEN - INPUT_LEN*INPUT_LEN;
        nb_instructions = 3;
      }

      ins[0] = id % INPUT_LEN;
      rem = rem / INPUT_LEN;
      ins[1] = rem % INPUT_LEN;
      rem = rem / INPUT_LEN;
      ins[2] = rem % INPUT_LEN;
      
      uint32_t number = 0;
      for (int i = 0; i < nb_instructions; i++) {
        opcode_t opcode = instructions[ins[i]].opcode;
        int arg0 = instructions[ins[i]].arg0;
        int arg1 = instructions[ins[i]].arg1;
        uint32_t t0, t1, t2;
        switch (opcode) {
          case OP_IMM:
            number = number*10 + arg0;
            break;
          case OP_MUL:
            number = number * arg0;
            break;
          case OP_DIV:
            number = number / arg0;
            break;
          case OP_OCT:
            t0 = number;
            number = 0;
            t2 = 1;
            while (t0) {
              t1 = t0 % 8;
              number += t2*t1;
              t2 *= 10;
              t0 = t0 / 8;
            }
            break;
          case OP_BKSP:
            number = number / 10;
            break;
          case OP_REPLACE:
            t0 = number;
            number = 0;
            t2 = 1;
            do {
              t1 = t0 % 10;
              if (t1 == arg0)
                number += arg1*t2;
              else
                number += t1*t2;
              t2 *= 10;
              t0 = t0 / 10;
            } while (t0);
            break;
          default:
            break;
        }
      }
      numbers[number] = true;
    }
}

__global__ void step1_count(const bool *numbers, const int max_numbers, int* total) {
	int id = blockIdx.x * blockDim.x + threadIdx.x;
    if (id < max_numbers) {
      if (numbers[id])
        atomicAdd(total, id);
    }
}

__global__ void step2_execute(const instruction *instructions, const bool *numbers, bool* numbers2, const int max_numbers) {
	int64_t id = blockIdx.x * blockDim.x + threadIdx.x;
	if ((id < max_numbers) && (numbers[id])) {
      int ins[INPUT_LEN];
      for (int i = 0; i < INPUT_LEN; i++)
        ins[i] = i;
      for (int i = 0; i < INPUT_LEN; i++) {
        uint32_t number = id;
        opcode_t opcode = instructions[ins[i]].opcode;
        int arg0 = instructions[ins[i]].arg0;
        int arg1 = instructions[ins[i]].arg1;
        uint32_t t0, t1, t2;
        switch (opcode) {
          case OP_IMM:
            number = number*10 + arg0;
            break;
          case OP_MUL:
            number = number * arg0;
            break;
          case OP_DIV:
            number = number / arg0;
            break;
          case OP_OCT:
            t0 = number;
            number = 0;
            t2 = 1;
            while (t0) {
              t1 = t0 % 8;
              number += t2*t1;
              t2 *= 10;
              t0 = t0 / 8;
            }
            break;
          case OP_BKSP:
            number = number / 10;
            break;
          case OP_REPLACE:
            t0 = number;
            number = 0;
            t2 = 1;
            do {
              t1 = t0 % 10;
              if (t1 == arg0)
                number += arg1*t2;
              else
                number += t1*t2;
              t2 *= 10;
              t0 = t0 / 10;
            } while (t0);
            break;
          default:
            break;
        }
        if (number <= 9999)
          numbers2[number] = true;
      }
    }
}

__global__ void step2_changed(const bool *numbers, const bool *numbers2, const int max_numbers, int* has_new) {
	int id = blockIdx.x * blockDim.x + threadIdx.x;
    if (id < max_numbers) {
      if (numbers[id] != numbers2[id])
        atomicOr(has_new, 1);
    }
}

int main(void) {
    // Init
	const int threads = 256;
    const size_t max_number = 10000;
	instruction *d_instructions;
	CUDA_CHECK(cudaMalloc(&d_instructions, sizeof(instruction)*INPUT_LEN));
	CUDA_CHECK(cudaMemcpy(d_instructions, input, sizeof(instruction)*INPUT_LEN, cudaMemcpyHostToDevice));

    bool* d_numbers;
	CUDA_CHECK(cudaMalloc(&d_numbers, sizeof(bool)*max_number));

    int total = 0;
    int* d_total;
    CUDA_CHECK(cudaMalloc(&d_total, sizeof(int)));

    // STEP1
    int n = 0;
    for (int i = 0; i < 3; i++)
      n += n*INPUT_LEN + INPUT_LEN;

	CUDA_CHECK(cudaMemset(d_numbers, 0, sizeof(bool)*max_number));

	const int blocks_execute = (n + threads - 1) / threads;
	step1_execute<<<blocks_execute, threads>>>(d_instructions, d_numbers, n);
	CUDA_CHECK(cudaGetLastError());
	CUDA_CHECK(cudaDeviceSynchronize());

	const int blocks_count = (max_number + threads - 1) / threads;
    CUDA_CHECK(cudaMemcpy(d_total, &total, sizeof(int), cudaMemcpyHostToDevice));

	step1_count<<<blocks_count, threads>>>(d_numbers, max_number, d_total);
	CUDA_CHECK(cudaGetLastError());
	CUDA_CHECK(cudaDeviceSynchronize());

	CUDA_CHECK(cudaMemcpy(&total, d_total, sizeof(int), cudaMemcpyDeviceToHost));
	printf("Step1 total: %u\n", total);

    // STEP2
    const int max_iterations = MAX_ITERATIONS;
    bool* d_numbers2;
    int changed = 0;
	CUDA_CHECK(cudaMalloc(&d_numbers2, sizeof(bool)*max_number));
    CUDA_CHECK(cudaMemcpy(d_numbers2, d_numbers, sizeof(bool)*max_number, cudaMemcpyDeviceToDevice));
    int* d_changed;
    CUDA_CHECK(cudaMalloc(&d_changed, sizeof(int)));
    int iteration = 1;
    do {
	  step2_execute<<<blocks_count, threads>>>(d_instructions, d_numbers, d_numbers2, max_number);
	  CUDA_CHECK(cudaGetLastError());
	  CUDA_CHECK(cudaDeviceSynchronize());

      changed = 0;
      CUDA_CHECK(cudaMemcpy(d_changed, &changed, sizeof(int), cudaMemcpyHostToDevice));
	  step2_changed<<<blocks_count, threads>>>(d_numbers, d_numbers2, max_number, d_changed);
	  CUDA_CHECK(cudaGetLastError());
	  CUDA_CHECK(cudaDeviceSynchronize());
	  CUDA_CHECK(cudaMemcpy(&changed, d_changed, sizeof(int), cudaMemcpyDeviceToHost));
      if (changed)
        CUDA_CHECK(cudaMemcpy(d_numbers, d_numbers2, sizeof(bool)*max_number, cudaMemcpyDeviceToDevice));

      iteration++;
    } while (changed && (iteration <= max_iterations));

    if (iteration > max_iterations)
      printf("Max iterations hit!\n");
    total = 0;
    CUDA_CHECK(cudaMemcpy(d_total, &total, sizeof(int), cudaMemcpyHostToDevice));
	step1_count<<<blocks_count, threads>>>(d_numbers, max_number, d_total);
	CUDA_CHECK(cudaGetLastError());
	CUDA_CHECK(cudaDeviceSynchronize());
    CUDA_CHECK(cudaMemcpy(&total, d_total, sizeof(int), cudaMemcpyDeviceToHost));
    printf("Step2 total: %u (%u iterations)\n", total, iteration-1);

    // Deinit
	CUDA_CHECK(cudaFree(d_instructions));
	CUDA_CHECK(cudaFree(d_numbers));
	CUDA_CHECK(cudaFree(d_numbers2));
	CUDA_CHECK(cudaFree(d_total));
	CUDA_CHECK(cudaFree(d_changed));
	return 0;
}
