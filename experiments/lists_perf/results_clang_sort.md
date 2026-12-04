# compiler clang++, header baseline 0.081s

## Sort (reversed input)

| variant | n=300 | n=500 |
|---|---:|---:|
| library (rank, At per pair) | 2.118 | 5.984 |
| rank on packs + index array | 0.791 | 2.330 |
| merge sort, binary search | 1.013 | 2.355 |

