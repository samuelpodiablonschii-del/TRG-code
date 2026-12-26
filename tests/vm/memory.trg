add (memory)
alloc 16 -> block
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
free block
