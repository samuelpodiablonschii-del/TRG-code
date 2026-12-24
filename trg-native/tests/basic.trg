// Basic direct-machine-code compiler smoke test.
num first = 12
num second = 30
num total = first + second
word label = "TRG native ELF works"
say label
say total
say (first * 2) + second
say 35 + 0.045 p0.01
say 35 + 0.045 r0.01
say 35.04 p0.01
say 2 ^ 3 ^ 2
say sqrt(81)
word escaped = "first line\nsecond line\t\"quoted\"\\path"
say escaped
word quote = 'it\'s valid'
quote = 'it\'s updated'
say quote
