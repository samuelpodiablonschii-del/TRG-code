add (memory)
alloc 32 -> block
write block u64 18446744073709551615
read block u64 -> unsigned_value
say unsigned_value
write block i64 -9223372036854775808
read block i64 -> signed_min
say signed_min
write block i64 9223372036854775807
read block i64 -> signed_max
say signed_max
memory_size block -> remaining
say remaining
write block u128 340282366920938463463374607431768211455
read block u128 -> unsigned_128
say unsigned_128
write block i128 -170141183460469231731687303715884105728
read block i128 -> signed_128_min
say signed_128_min
write block u256 115792089237316195423570985008687907853269984665640564039457584007913129639935
read block u256 -> unsigned_256
say unsigned_256
write block i1 -1
read block i1 -> signed_1
say signed_1
free block
