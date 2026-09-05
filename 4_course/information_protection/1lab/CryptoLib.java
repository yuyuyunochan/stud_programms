import java.math.BigInteger;
import java.util.Random;

public class CryptoLib {

    private Random random;

    public CryptoLib() {
        this.random = new Random();
    }

    public BigInteger powerMod(BigInteger base, BigInteger exp, BigInteger mod) {
        if (mod.equals(BigInteger.ONE)) {
            return BigInteger.ZERO;
        }

        BigInteger result = BigInteger.ONE;
        base = base.mod(mod);

        while (exp.compareTo(BigInteger.ZERO) > 0) {
            if (exp.testBit(0)) {
                result = result.multiply(base).mod(mod);
            }
            exp = exp.shiftRight(1);
            base = base.multiply(base).mod(mod);
        }

        return result;
    }

    public boolean fermatTest(BigInteger n, int iterations) {
        if (n.compareTo(BigInteger.TWO) < 0) {
            return false;
        }
        if (n.equals(BigInteger.TWO) || n.equals(BigInteger.valueOf(3))) {
            return true;
        }
        if (n.mod(BigInteger.TWO).equals(BigInteger.ZERO)) {
            return false;
        }

        BigInteger nMinusOne = n.subtract(BigInteger.ONE);
        BigInteger nMinusTwo = n.subtract(BigInteger.TWO);

        for (int i = 0; i < iterations; i++) {
            BigInteger a;

            if (n.compareTo(BigInteger.valueOf(100000)) < 0) {
                int range = nMinusTwo.intValue();
                if (range > 0) {
                    a = BigInteger.valueOf(2 + random.nextInt(range));
                } else {
                    a = BigInteger.TWO;
                }
            } else {
                a = generateRandomInRange(BigInteger.TWO, nMinusOne);
            }

            if (!powerMod(a, nMinusOne, n).equals(BigInteger.ONE)) {
                return false;
            }
        }

        return true;
    }

    public ExtendedGCDResult extendedGCD(BigInteger a, BigInteger b) {
        if (a.equals(BigInteger.ZERO)) {
            return new ExtendedGCDResult(b, BigInteger.ZERO, BigInteger.ONE);
        }

        ExtendedGCDResult result = extendedGCD(b.mod(a), a);

        BigInteger x = result.y.subtract(b.divide(a).multiply(result.x));
        BigInteger y = result.x;

        return new ExtendedGCDResult(result.gcd, x, y);
    }

    public BigInteger gcd(BigInteger a, BigInteger b) {
        while (!b.equals(BigInteger.ZERO)) {
            BigInteger temp = b;
            b = a.mod(b);
            a = temp;
        }
        return a;
    }

    public BigInteger generatePrime(int bits, int maxAttempts) {
        for (int i = 0; i < maxAttempts; i++) {
            BigInteger candidate = new BigInteger(bits, random);
            candidate = candidate.setBit(bits - 1);
            candidate = candidate.setBit(0);

            if (fermatTest(candidate, 10)) {
                return candidate;
            }
        }
        return null;
    }

    public BigInteger generateRandom(int bits) {
        return new BigInteger(bits, random);
    }

    public BigInteger generateRandomPrime(int bits) {
        return generatePrime(bits, 1000);
    }

    private BigInteger generateRandomInRange(BigInteger min, BigInteger max) {
        BigInteger range = max.subtract(min);
        int length = max.bitLength();
        BigInteger result;

        do {
            result = new BigInteger(length, random);
        } while (result.compareTo(range) >= 0);

        return result.add(min);
    }

    public static class ExtendedGCDResult {
        public BigInteger gcd;
        public BigInteger x;
        public BigInteger y;

        public ExtendedGCDResult(BigInteger gcd, BigInteger x, BigInteger y) {
            this.gcd = gcd;
            this.x = x;
            this.y = y;
        }
    }
}