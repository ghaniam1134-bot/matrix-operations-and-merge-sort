#!/usr/bin/env python3
import random, os

def generate_array(n, filename):
    arr = [random.randint(0, 100000) for _ in range(n)]
    with open(filename, "w") as f:
        f.write(" ".join(map(str, arr)))

if not os.path.exists("data"):
    os.mkdir("data")

sizes = [10, 1000, 5000, 20000, 50000]

for s in sizes:
    generate_array(s, f"data/{s}.txt")
    print(f"Generated array of size {s}")
