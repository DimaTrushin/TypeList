# compiler /opt/homebrew/bin/g++-16, header baseline 0.083s

## At (one index, middle)

| variant | n=200 | n=1000 | n=3000 |
|---|---:|---:|---:|
| library At | 0.001 | 0.009 | 0.044 |
| __type_pack_element | 0.000 | 0.001 | 0.003 |
| Ts...[I] | 0.001 | 0.001 | 0.003 |
| void* skip | 0.000 | 0.003 | 0.008 |
| Indexed bases | 0.002 | 0.012 | 0.053 |

## At (every index)

| variant | n=100 | n=300 | n=600 |
|---|---:|---:|---:|
| library At | 0.008 | 0.030 | 0.094 |
| __type_pack_element | 0.002 | 0.011 | 0.041 |
| Ts...[I] | 0.003 | 0.011 | 0.040 |
| void* skip | 0.017 | 0.136 | 0.574 |
| Indexed bases | 0.004 | 0.024 | 0.084 |
| memoized Indexer, Ts...[I] | 0.001 | 0.011 | 0.026 |
| memoized Indexer, __type_pack_element | 0.005 | 0.013 | 0.026 |

## Reverse

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library | 0.011 | 0.033 | 0.255 |
| __type_pack_element | 0.005 | 0.005 | 0.008 |
| Ts...[I] | 0.005 | 0.006 | 0.009 |
| halves + void* Tail | 0.015 | 0.049 | 0.109 |

## Head (half)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library | 0.008 | 0.021 | 0.128 |
| __type_pack_element | 0.005 | 0.004 | 0.006 |
| Ts...[I] | 0.004 | 0.004 | 0.006 |

## Tail (half)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library | 0.009 | 0.020 | 0.131 |
| __type_pack_element | 0.003 | 0.004 | 0.006 |
| void* deduction | 0.005 | 0.005 | 0.006 |

## PopBack1

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library | 0.017 | 0.065 | 0.506 |
| __type_pack_element | 0.005 | 0.005 | 0.008 |

## FoldR0

| variant | n=100 | n=300 | n=600 |
|---|---:|---:|---:|
| library | 0.023 | 0.086 | 0.261 |
| PopBack1/Back by index | 0.009 | 0.026 | 0.061 |

## Filter (half kept)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library (Merge of singletons) | 0.010 | 0.030 | 0.145 |
| mask + index array | 0.008 | 0.016 | 0.110 |
| Cat by 4 | 0.006 | 0.012 | 0.048 |

## Join (n lists of 10)

| variant | n=30 | n=100 | n=300 |
|---|---:|---:|---:|
| library (FoldL Merge2) | 0.008 | 0.021 | 0.111 |
| index arrays | 0.011 | 0.032 | 0.133 |
| Cat by 4 | 0.006 | 0.011 | 0.039 |

## Contains (n queries on n)

| variant | n=100 | n=300 | n=600 |
|---|---:|---:|---:|
| library (areSame2, || fold) | 0.083 | 0.803 | 3.336 |
| std::is_same_v, || fold | 0.021 | 0.149 | 0.717 |
| __is_same, || fold | 0.008 | 0.032 | 0.100 |
| __is_same, + fold | 0.011 | 0.048 | 0.174 |
| __is_same, array + loop | 0.032 | 0.238 | 1.172 |
| memoized bases + __is_base_of | 0.004 | 0.009 | 0.016 |

## IndexOfFirst (n queries on n)

| variant | n=50 | n=150 | n=300 |
|---|---:|---:|---:|
| library (Enum+Filter) | 0.082 | 0.833 | 4.279 |
| bool array + loop | 0.011 | 0.035 | 0.138 |

## hasNoDuplicates

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library (Count per element) | 0.090 | 0.883 | 10.227 |
| __is_same fold | 0.008 | 0.055 | 0.588 |
| ambiguous base | 0.003 | 0.009 | 0.062 |

## NoDuplicates (each twice)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library (FoldL Contains) | 0.028 | 0.191 | 2.447 |
| __is_same matrix + mask | 0.021 | 0.231 | 4.866 |
| FoldL is_base_of | 0.007 | 0.034 | 0.364 |

## Cut (every 2nd index)

| variant | n=100 | n=300 | n=1000 |
|---|---:|---:|---:|
| library (Contains per index) | 0.015 | 0.078 | 0.697 |
| bool mask | 0.003 | 0.005 | 0.024 |

## Diff (n minus n/2)

| variant | n=50 | n=150 | n=400 |
|---|---:|---:|---:|
| library (IndicesOf per element) | 0.075 | 0.621 | 6.028 |
| __is_same counts + mask | 0.009 | 0.069 | 0.615 |

## Sort (reversed input)

| variant | n=30 | n=100 | n=200 |
|---|---:|---:|---:|
| library (rank, At per pair) | 0.017 | 0.142 | 0.564 |
| rank on packs + index array | 0.015 | 0.265 | 1.833 |
| merge sort, binary search | 0.025 | 0.115 | 0.312 |

