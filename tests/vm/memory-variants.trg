add (memory)
alloc 128 -> slot
variant_write slot word "Hello TRG"
variant_type slot -> kind
say kind
variant_read slot -> result
say result
variant_write slot num 42.125
variant_type slot -> kind
say kind
variant_read slot -> result
say result
variant_write slot toggle true
variant_read slot -> enabled
say enabled
variant_write slot u256 115792089237316195423570985008687907853269984665640564039457584007913129639935
variant_type slot -> kind
say kind
variant_read slot -> result
say result
variant_write slot i128 -170141183460469231731687303715884105728
variant_read slot -> result
say result
free slot
