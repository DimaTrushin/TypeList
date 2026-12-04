# compiler g++-14, header baseline 0.139s

## At (one index, middle)

| variant | n=200 | n=1000 | n=3000 |
|---|---:|---:|---:|
| library At | 0.001 | 0.019 | 0.089 |
| __type_pack_element | 0.000 | 0.000 | 0.007 |
| Ts...[I] | error | error | error |
| void* skip | 0.000 | 0.005 | 0.019 |
| Indexed bases | 0.004 | 0.028 | 0.115 |

## At (every index)

| variant | n=100 | n=300 | n=600 |
|---|---:|---:|---:|
| library At | 0.011 | 0.063 | 0.206 |
| __type_pack_element | 0.002 | 0.023 | 0.096 |
| Ts...[I] | error | error | error |
| void* skip | 0.027 | 0.236 | 1.064 |
| Indexed bases | 0.005 | 0.057 | 0.198 |
| memoized Indexer, Ts...[I] | error | error | error |
| memoized Indexer, __type_pack_element | 0.001 | 0.008 | 0.044 |

## Reverse

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library | 0.015 | 0.060 | 0.473 |
| __type_pack_element | 0.000 | 0.001 | 0.004 |
| Ts...[I] | error | error | error |
| halves + void* Tail | 0.015 | 0.062 | 0.199 |

## Head (half)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library | 0.004 | 0.029 | 0.229 |
| __type_pack_element | 0.000 | 0.000 | 0.001 |
| Ts...[I] | error | error | error |

## Tail (half)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library | 0.009 | 0.032 | 0.240 |
| __type_pack_element | 0.000 | 0.000 | 0.002 |
| void* deduction | 0.000 | 0.002 | 0.006 |

## PopBack1

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library | 0.025 | 0.126 | 1.055 |
| __type_pack_element | 0.000 | 0.000 | 0.003 |

## FoldR0

| variant | n=100 | n=300 | n=600 |
|---|---:|---:|---:|
| library | 0.034 | 0.175 | 0.573 |
| PopBack1/Back by index | 0.008 | 0.040 | 0.130 |

## Filter (half kept)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library (Merge of singletons) | 0.014 | 0.056 | 0.296 |
| mask + index array | 0.004 | 0.019 | 0.191 |
| Cat by 4 | 0.002 | 0.014 | 0.087 |

## Join (n lists of 10)

| variant | n=30 | n=100 | n=300 |
|---|---:|---:|---:|
| library (FoldL Merge2) | 0.004 | 0.035 | 0.231 |
| index arrays | 0.011 | 0.054 | 0.237 |
| Cat by 4 | 0.000 | 0.009 | 0.061 |

## Contains (n queries on n)

| variant | n=100 | n=300 | n=600 |
|---|---:|---:|---:|
| library (areSame2, || fold) | 0.147 | 1.692 | 7.028 |
| std::is_same_v, || fold | 0.033 | 0.295 | 1.383 |
| __is_same, || fold | 0.006 | 0.052 | 0.209 |
| __is_same, + fold | 0.009 | 0.086 | 0.342 |
| __is_same, array + loop | 0.048 | 0.491 | 2.579 |
| memoized bases + __is_base_of | 0.003 | 0.018 | 0.057 |

## IndexOfFirst (n queries on n)

| variant | n=50 | n=150 | n=300 |
|---|---:|---:|---:|
| library (Enum+Filter) | 0.170 | 1.862 | 8.945 |
| bool array + loop | 0.011 | 0.057 | 0.239 |

## hasNoDuplicates

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library (Count per element) | 0.247 | 4.176 | 117.111 |
| __is_same fold | 0.044 | 1.047 | 36.792 |
| ambiguous base | 0.001 | 0.018 | 0.162 |

## NoDuplicates (each twice)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library (FoldL Contains) | 0.051 | 0.411 | 5.433 |
| __is_same matrix + mask | 0.078 | 1.689 | 57.424 |
| FoldL is_base_of | 0.011 | 0.068 | 0.702 |

## Cut (every 2nd index)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library (Contains per index) | 0.029 | 0.147 | 1.263 |
| bool mask | 0.001 | 0.006 | 0.033 |

## Diff (n minus n/2)

| variant | n=50 | n=150 | n=400 |
|---|---:|---:|---:|
| library (IndicesOf per element) | 0.166 | 1.373 | 12.708 |
| __is_same counts + mask | 0.023 | 0.440 | 7.257 |

## Sort (reversed input)

| variant | n=30 | n=100 | n=200 |
|---|---:|---:|---:|
| library (rank, At per pair) | 0.029 | 0.381 | 1.984 |
| rank on packs + index array | 0.020 | 0.517 | 3.590 |
| merge sort, binary search | 0.047 | 0.242 | 0.647 |

