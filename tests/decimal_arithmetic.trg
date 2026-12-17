// Decimal arithmetic regression checks for the interpreter and bytecode VM.
// Expected: 0.3, 0.8, 0.3, 0.1, 5.25, 0.333333333, 0.01, 35.04, 35.06

say 0.1 + 0.2
say 0.7 + 0.1
say 0.1 * 3
say 0.3 - 0.2
say 35 + 0.045 p0.01
say 35 + 0.055 p0.01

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
