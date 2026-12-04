# compiler clang++-21, header baseline 0.192s

## At (one index, middle)

| variant | n=200 | n=1000 | n=3000 |
|---|---:|---:|---:|
| library At | 0.003 | 0.020 | 0.050 |
| __type_pack_element | 0.000 | 0.003 | 0.012 |
| Ts...[I] | 0.003 | 0.002 | 0.008 |
| void* skip | 0.001 | 0.006 | 0.024 |
| Indexed bases | 0.001 | 0.016 | 0.051 |

## At (every index)

| variant | n=100 | n=300 | n=600 |
|---|---:|---:|---:|
| library At | 0.016 | 0.067 | 0.201 |
| __type_pack_element | 0.010 | 0.079 | 0.328 |
| Ts...[I] | 0.010 | 0.073 | 0.325 |
| void* skip | 0.063 | 0.540 | 2.302 |
| Indexed bases | 0.041 | 0.328 | 1.267 |
| memoized Indexer, Ts...[I] | 0.000 | 0.005 | 0.013 |
| memoized Indexer, __type_pack_element | 0.001 | 0.018 | 0.068 |

## Reverse

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library | 0.018 | 0.076 | 0.498 |
| __type_pack_element | 0.004 | 0.028 | 0.248 |
| Ts...[I] | 0.000 | 0.015 | 0.149 |
| halves + void* Tail | 0.041 | 0.143 | 0.679 |

## Head (half)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library | 0.008 | 0.036 | 0.219 |
| __type_pack_element | 0.001 | 0.010 | 0.114 |
| Ts...[I] | 0.000 | 0.006 | 0.070 |

## Tail (half)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library | 0.009 | 0.040 | 0.280 |
| __type_pack_element | 0.000 | 0.008 | 0.122 |
| void* deduction | 0.003 | 0.000 | 0.009 |

## PopBack1

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library | 0.035 | 0.143 | 0.967 |
| __type_pack_element | 0.004 | 0.022 | 0.227 |

## FoldR0

| variant | n=100 | n=300 | n=600 |
|---|---:|---:|---:|
| library | 0.050 | 0.207 | 0.582 |
| PopBack1/Back by index | 0.018 | 0.083 | 0.249 |

## Filter (half kept)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library (Merge of singletons) | 0.019 | 0.078 | 0.497 |
| mask + index array | 0.005 | 0.021 | 0.147 |
| Cat by 4 | 0.006 | 0.040 | 0.394 |

## Join (n lists of 10)

| variant | n=30 | n=100 | n=300 |
|---|---:|---:|---:|
| library (FoldL Merge2) | 0.016 | 0.076 | 0.677 |
| index arrays | 0.028 | 0.103 | 0.474 |
| Cat by 4 | 0.004 | 0.041 | 0.437 |

## Contains (n queries on n)

| variant | n=100 | n=300 | n=600 |
|---|---:|---:|---:|
| library (areSame2, || fold) | 0.306 | 4.711 | 30.540 |
| std::is_same_v, || fold | 0.168 | 3.353 | 24.868 |
| __is_same, || fold | 0.054 | 1.173 | 8.912 |
| __is_same, + fold | 0.020 | 0.191 | 0.803 |
| __is_same, array + loop | 0.041 | 0.291 | 1.110 |
| memoized bases + __is_base_of | 0.003 | 0.027 | 0.084 |

## IndexOfFirst (n queries on n)

| variant | n=50 | n=150 | n=300 |
|---|---:|---:|---:|
| library (Enum+Filter) | 0.227 | 1.748 | 6.820 |
| bool array + loop | 0.012 | 0.063 | 0.225 |

## hasNoDuplicates

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library (Count per element) | 0.222 | 2.073 | 24.432 |
| __is_same fold | 0.014 | 0.142 | 1.572 |
| ambiguous base | 0.003 | 0.044 | 0.452 |

## NoDuplicates (each twice)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library (FoldL Contains) | 0.093 | 1.035 | 22.562 |
| __is_same matrix + mask | 0.109 | 2.448 | 85.375 |
| FoldL is_base_of | 0.020 | 0.123 | 1.147 |

## Cut (every 2nd index)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library (Contains per index) | 0.071 | 0.734 | 18.403 |
| bool mask | 0.007 | 0.016 | 0.147 |

## Diff (n minus n/2)

| variant | n=50 | n=150 | n=400 |
|---|---:|---:|---:|
| library (IndicesOf per element) | 0.244 | 1.535 | 10.683 |
| __is_same counts + mask | 0.008 | 0.090 | 0.642 |

## Sort (reversed input)

| variant | n=30 | n=100 | n=200 |
|---|---:|---:|---:|
| library (rank, At per pair) | 0.060 | 0.697 | 2.828 |
| rank on packs + index array | 0.027 | 0.288 | 1.189 |
| merge sort, binary search | 0.084 | 0.470 | 1.392 |

