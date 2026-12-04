# compiler clang++, header baseline 0.083s

## At (one index, middle)

| variant | n=200 | n=1000 | n=3000 |
|---|---:|---:|---:|
| library At | 0.000 | 0.002 | 0.015 |
| __type_pack_element | 0.000 | 0.000 | 0.002 |
| Ts...[I] | 0.000 | 0.000 | 0.002 |
| void* skip | 0.000 | 0.003 | 0.007 |
| Indexed bases | 0.000 | 0.005 | 0.013 |

## At (every index)

| variant | n=100 | n=300 | n=600 |
|---|---:|---:|---:|
| library At | 0.004 | 0.020 | 0.065 |
| __type_pack_element | 0.002 | 0.025 | 0.115 |
| Ts...[I] | 0.002 | 0.023 | 0.114 |
| void* skip | 0.018 | 0.170 | 0.810 |
| Indexed bases | 0.013 | 0.117 | 0.409 |

## Reverse

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library | 0.004 | 0.023 | 0.173 |
| __type_pack_element | 0.001 | 0.007 | 0.093 |

## Tail (half)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library | 0.003 | 0.013 | 0.099 |
| __type_pack_element | 0.001 | 0.000 | 0.039 |

## PopBack1

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library | 0.011 | 0.043 | 0.350 |
| __type_pack_element | 0.001 | 0.005 | 0.079 |

## FoldR0

| variant | n=100 | n=300 | n=600 |
|---|---:|---:|---:|
| library | 0.009 | 0.056 | 0.178 |
| PopBack1/Back by index | 0.000 | 0.018 | 0.066 |

## Filter (half kept)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library (Merge of singletons) | 0.002 | 0.017 | 0.161 |
| mask + index array | 0.000 | 0.002 | 0.038 |
| Cat by 4 | 0.000 | 0.009 | 0.136 |

## Join (n lists of 10)

| variant | n=30 | n=100 | n=300 |
|---|---:|---:|---:|
| library (FoldL Merge2) | 0.001 | 0.020 | 0.276 |
| index arrays | 0.004 | 0.025 | 0.135 |
| Cat by 4 | 0.000 | 0.010 | 0.162 |

## Contains (n queries on n)

| variant | n=100 | n=300 | n=600 |
|---|---:|---:|---:|
| library (areSame2) | 0.085 | 1.490 | 9.942 |
| std::is_same_v | 0.046 | 1.064 | 8.037 |
| __is_same | 0.025 | 0.489 | 3.848 |

## IndexOfFirst (n queries on n)

| variant | n=50 | n=150 | n=300 |
|---|---:|---:|---:|
| library (Enum+Filter) | 0.062 | 0.575 | 2.501 |
| bool array + loop | 0.000 | 0.016 | 0.062 |

## hasNoDuplicates

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library (Count per element) | 0.055 | 0.630 | 8.036 |
| __is_same fold | 0.001 | 0.039 | 0.463 |
| ambiguous base | 0.000 | 0.012 | 0.155 |

## NoDuplicates (each twice)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library (FoldL Contains) | 0.021 | 0.315 | 7.462 |
| __is_same matrix + mask | 0.043 | 1.058 | 37.385 |
| FoldL is_base_of | 0.004 | 0.032 | 0.417 |

## Cut (every 2nd index)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library (Contains per index) | 0.021 | 0.267 | 7.654 |
| bool mask | 0.001 | 0.004 | 0.038 |

## Diff (n minus n/2)

| variant | n=50 | n=150 | n=400 |
|---|---:|---:|---:|
| library (IndicesOf per element) | 0.068 | 0.521 | 4.124 |
| __is_same counts + mask | 0.003 | 0.030 | 0.205 |

## Sort (reversed input)

| variant | n=30 | n=100 | n=200 |
|---|---:|---:|---:|
| library (rank, At per pair) | 0.017 | 0.209 | 0.849 |
| rank on packs + index array | 0.006 | 0.075 | 0.332 |
| merge sort, binary search | 0.022 | 0.141 | 0.451 |

