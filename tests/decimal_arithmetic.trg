// Decimal arithmetic regression checks for the interpreter and bytecode VM.
// Expected: 0.3, 0.8, 0.3, 0.1, 35.04 (truncate), 35.05 (round), 35.06 (round)

say 0.1 + 0.2
say 0.7 + 0.1
say 0.1 * 3
say 0.3 - 0.2
say 35 + 0.045 p0.01
say 35 + 0.045 r0.01
say 35 + 0.055 r0.01

num half = 10.5 / 2
num third = 1 / 3
num square = 0.1 ^ 2
say half
say third
say square

num root = sqrt(6)
say root

num first = 0.1
num second = 0.2
num total = first + second
say total
// Binary64 values must survive conversion to text without losing precision.
say 0.12345678901234566
say "TRG_DOUBLE_PRECISION_PASSED"
