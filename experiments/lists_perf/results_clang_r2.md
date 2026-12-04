# compiler clang++, header baseline 0.083s

## At (every index)

| variant | n=100 | n=300 | n=600 |
|---|---:|---:|---:|
| library At | 0.005 | 0.021 | 0.066 |
| __type_pack_element | 0.003 | 0.025 | 0.120 |
| Ts...[I] | 0.000 | 0.024 | 0.117 |
| void* skip | 0.016 | 0.173 | 0.834 |
| Indexed bases | 0.012 | 0.098 | 0.411 |
| memoized Indexer, Ts...[I] | 0.000 | 0.001 | 0.003 |
| memoized Indexer, __type_pack_element | 0.000 | 0.005 | 0.018 |

## Reverse

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library | 0.003 | 0.021 | 0.168 |
| __type_pack_element | 0.000 | 0.005 | 0.090 |
| Ts...[I] | 0.000 | 0.002 | 0.071 |
| halves + void* Tail | 0.008 | 0.043 | 0.190 |

## Head (half)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library | 0.001 | 0.010 | 0.078 |
| __type_pack_element | 0.000 | 0.002 | 0.042 |
| Ts...[I] | 0.000 | 0.001 | 0.033 |

## Tail (half)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library | 0.008 | 0.017 | 0.104 |
| __type_pack_element | 0.003 | 0.005 | 0.046 |
| void* deduction | 0.003 | 0.004 | 0.006 |

## Contains (n queries on n)

| variant | n=100 | n=300 | n=600 |
|---|---:|---:|---:|
| library (areSame2, || fold) | 0.101 | 1.558 | 10.191 |
| std::is_same_v, || fold | 0.050 | 1.064 | 8.104 |
| __is_same, || fold | 0.024 | 0.501 | 3.902 |
| __is_same, + fold | 0.006 | 0.061 | 0.280 |
| __is_same, array + loop | 0.011 | 0.095 | 0.387 |
| memoized bases + __is_base_of | 0.001 | 0.008 | 0.026 |

## Sort (reversed input)

| variant | n=30 | n=100 | n=200 |
|---|---:|---:|---:|
| library (rank, At per pair) | 0.016 | 0.204 | 0.859 |
| rank on packs + index array | 0.005 | 0.075 | 0.329 |
| merge sort, binary search | 0.023 | 0.137 | 0.443 |

