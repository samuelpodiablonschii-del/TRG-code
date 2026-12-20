public final class ArithmeticLoop {
    public static void main(String[] args) {
        long total = 0;
        for (long i = 0; i < 1_000_000; ++i) total += i;
        System.out.println(total);
        if (total != 499999500000L) System.exit(1);
    }
}
