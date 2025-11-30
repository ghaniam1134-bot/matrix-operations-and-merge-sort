#!/bin/bash

echo "--------------------------------------------"
echo "Generating arrays if not already generated..."
echo "--------------------------------------------"

python3 generate_random_array.py
echo ""

echo "--------------------------------------------"
echo "Compiling programs..."
echo "--------------------------------------------"
make
echo ""

echo "--------------------------------------------"
echo "Running tests..."
echo "--------------------------------------------"

for size in 10 1000 5000 20000 50000
do
    echo "========== Array Size: $size =========="
    
    echo -n "Sequential: "
    /usr/bin/time -f "%E" ./bin/merge_sort_seq data/$size.txt 2>&1
    
    echo -n "Pthread: "
    /usr/bin/time -f "%E" ./bin/merge_sort_thread data/$size.txt 2>&1
    
    echo -n "OpenMP: "
    /usr/bin/time -f "%E" ./bin/merge_sort_omp data/$size.txt 2>&1
    
    echo -n "MPI (1 process): "
    mpirun -np 1 ./bin/merge_sort_mpi data/$size.txt
    echo ""
done

