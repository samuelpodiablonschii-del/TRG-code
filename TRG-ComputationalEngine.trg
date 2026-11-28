add (all)

num Counter = 0
num Number = 0
num Limit = 200

num Divisor = 0
num Remainder = 0
num IsPrime = 0

num PrimeCount = 0
num PrimeSum = 0
num PreviousPrime = 0
num Difference = 0
num TwinPrimeCount = 0

num A = 0
num B = 0
num NextValue = 0
num FibonacciCount = 0

num DivisorSum = 0
num PerfectCount = 0
num PerfectLimit = 500
num PerfectNumber = 0

num PiValue = 0
num PiDenominator = 1
num PiFraction = 0
num PiSign = 1
num PiTerms = 5000

num Guess = 1
num Quotient = 0
num Temporary = 0
num SquareRootIterations = 12

num HarmonicSum = 0
num HarmonicTerm = 0
num HarmonicLimit = 500

say "===================================="
say "       TRG COMPUTATIONAL ENGINE"
say "              VERSION 1.0"
say "===================================="

say ""
say "[1] PRIME NUMBER ANALYSIS"

2 = Number

loop Number <= Limit
(
    1 = IsPrime
    2 = Divisor

    loop Divisor < Number
    (
        if IsPrime = 1
        (
            Number = Remainder

            loop Remainder >= Divisor
            (
                Remainder - Divisor = Remainder
            )

            if Remainder = 0
            (
                0 = IsPrime
            )
        )

        Divisor + 1 = Divisor
    )

    if IsPrime = 1
    (
        PrimeCount + 1 = PrimeCount
        PrimeSum + Number = PrimeSum

        say "Prime found:"
        say Number

        if PreviousPrime > 0
        (
            Number - PreviousPrime = Difference

            if Difference = 2
            (
                TwinPrimeCount + 1 = TwinPrimeCount
            )
        )

        Number = PreviousPrime
    )

    Number + 1 = Number
)

say ""
say "PRIME ANALYSIS COMPLETE"
say "Total primes:"
say PrimeCount

say "Sum of all primes:"
say PrimeSum

say "Twin prime pairs:"
say TwinPrimeCount


say ""
say "[2] PERFECT NUMBER ANALYSIS"

2 = PerfectNumber

loop PerfectNumber <= PerfectLimit
(
    0 = DivisorSum
    1 = Divisor

    loop Divisor < PerfectNumber
    (
        PerfectNumber = Remainder

        loop Remainder >= Divisor
        (
            Remainder - Divisor = Remainder
        )

        if Remainder = 0
        (
            DivisorSum + Divisor = DivisorSum
        )

        Divisor + 1 = Divisor
    )

    if DivisorSum = PerfectNumber
    (
        PerfectCount + 1 = PerfectCount

        say "Perfect number found:"
        say PerfectNumber
    )

    PerfectNumber + 1 = PerfectNumber
)

say "Perfect number count:"
say PerfectCount


say ""
say "[3] FIBONACCI SEQUENCE"

0 = A
1 = B
1 = FibonacciCount

loop FibonacciCount <= 30
(
    say A

    A + B = NextValue
    B = A
    NextValue = B

    FibonacciCount + 1 = FibonacciCount
)


say ""
say "[4] PI APPROXIMATION"
say "Using the Leibniz series"

0 = PiValue
1 = PiDenominator
1 = PiSign
1 = Counter

loop Counter <= PiTerms
(
    4 / PiDenominator = PiFraction

    if PiSign = 1
    (
        PiValue + PiFraction = PiValue
        0 = PiSign
    )
    else
    (
        PiValue - PiFraction = PiValue
        1 = PiSign
    )

    PiDenominator + 2 = PiDenominator
    Counter + 1 = Counter
)

say "PI approximation:"
say PiValue


say ""
say "[5] NEWTON SQUARE ROOT ALGORITHM"

2 = Number
1 = Guess
1 = Counter

loop Counter <= SquareRootIterations
(
    Number / Guess = Quotient
    Guess + Quotient = Temporary
    Temporary / 2 = Guess

    Counter + 1 = Counter
)

say "Square root of 2:"
say Guess


say ""
say "[6] HARMONIC SERIES"

0 = HarmonicSum
1 = Counter

loop Counter <= HarmonicLimit
(
    1 / Counter = HarmonicTerm
    HarmonicSum + HarmonicTerm = HarmonicSum

    Counter + 1 = Counter
)

say "Harmonic series result:"
say HarmonicSum


say ""
say "===================================="
say "      COMPUTATION COMPLETED"
say "===================================="

say "Prime numbers:"
say PrimeCount

say "Prime sum:"
say PrimeSum

say "Perfect numbers:"
say PerfectCount

say "Twin prime pairs:"
say TwinPrimeCount

say "Pi:"
say PiValue

say "Square root of 2:"
say Guess

say "Harmonic sum:"
say HarmonicSum

say ""
say "TRG COMPUTATIONAL ENGINE STOPPED."
