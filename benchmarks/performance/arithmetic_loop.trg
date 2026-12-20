// Shared arithmetic-loop workload for TRG interpreter and TRGVM.
num i = 0
num total = 0
while i < 1000000 (
    total = total + i
    i = i + 1
)
say total
