CC = gcc
MPICC = mpicc

CFLAGS = -O2 -fopenmp

src = src
bin = bin

all: seq thread omp mpi

seq:
	$(CC) $(src)/merge_sort_seq.c -o $(bin)/merge_sort_seq

thread:
	$(CC) $(src)/merge_sort_thread.c -o $(bin)/merge_sort_thread -lpthread

omp:
	$(CC) $(CFLAGS) $(src)/merge_sort_omp.c -o $(bin)/merge_sort_omp

mpi:
	$(MPICC) $(src)/merge_sort_mpi.c -o $(bin)/merge_sort_mpi

clean:
	rm -f $(bin)/*
