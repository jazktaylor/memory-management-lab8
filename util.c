#define _GNU_SOURCE
#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<errno.h>

#include "util.h"
#include "list.h"

/**
 * Returns an array of process that are parsed from
 * the input file descriptor passed as argument
 * CAUTION: You need to free up the space that is allocated
 * by this function
 */
void parse_file(FILE * f, int input[][2], int *n, int *PARTITION_SIZE)
{
  
  // Read the initial partition size
  if (fscanf(f, "%d", PARTITION_SIZE) != 1) {
    fprintf(stderr, "Error: Invalid partition size\n");
    exit(1);
  }

  printf("PARTITION_SIZE = %d\n", *PARTITION_SIZE);

  // Read process operations, stoppig at the end of the file
  // or when the input array reaches its capacity
  while (*n < 200 && fscanf (f, "%d %d", &input[*n][0], &input[*n][1]) == 2) {
    (*n)++;
  }
}