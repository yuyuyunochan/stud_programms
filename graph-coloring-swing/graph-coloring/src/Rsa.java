import java.io.PrintWriter;
import java.math.BigInteger;
import java.security.SecureRandom;

import static java.math.BigInteger.ONE;
import static java.math.BigInteger.ZERO;

final class Rsa {
    private static final BigInteger PUBLIC_D = BigInteger.valueOf(65537);
    private static final int PRIME_BITS = 128;

    record PublicKey(BigInteger n, BigInteger d) {}
    record Keys(PublicKey open, BigInteger p, BigInteger q, BigInteger phi, BigInteger c) {}

    static Keys generate(SecureRandom random) {
        BigInteger p, q, phi;
        do {
            p = BigInteger.probablePrime(PRIME_BITS, random);
            do {
                q = BigInteger.probablePrime(PRIME_BITS, random);
            } while (p.equals(q));
            phi = p.subtract(ONE).multiply(q.subtract(ONE));
        } while (!PUBLIC_D.gcd(phi).equals(ONE));

        BigInteger c = inverse(PUBLIC_D, phi);
        return new Keys(new PublicKey(p.multiply(q), PUBLIC_D), p, q, phi, c);
    }

    // Расширенный алгоритм Евклида. Храним коэффициенты при d.
    private static BigInteger inverse(BigInteger d, BigInteger phi) {
        BigInteger oldR = phi;
        BigInteger r = d;
        BigInteger oldX = ZERO;
        BigInteger x = ONE;
        while (r.signum() != 0) {
            BigInteger[] division = oldR.divideAndRemainder(r);
            BigInteger nextX = oldX.subtract(division[0].multiply(x));
            oldR = r;
            r = division[1];
            oldX = x;
            x = nextX;
        }
        if (!oldR.equals(ONE)) {
            throw new ArithmeticException("Обратного элемента не существует");
        }
        return oldX.mod(phi);
    }

    // Двоичное возведение в степень справа налево из методички.
    static BigInteger pow(BigInteger base, BigInteger exponent, BigInteger modulus) {
        BigInteger result = ONE;
        BigInteger power = base.mod(modulus);
        int bits = exponent.bitLength();
        for (int bit = 0; bit < bits; bit++) {
            if (exponent.testBit(bit)) {
                result = result.multiply(power).mod(modulus);
            }
            if (bit + 1 < bits) {
                power = power.multiply(power).mod(modulus);
            }
        }
        return result;
    }

    static BigInteger encode(int code, int codeBits, BigInteger n, SecureRandom random) {
        BigInteger limit = n.shiftRight(codeBits);
        BigInteger prefix;
        BigInteger encoded;
        do {
            prefix = new BigInteger(limit.bitLength(), random);
            encoded = prefix.shiftLeft(codeBits).add(BigInteger.valueOf(code));
        } while (prefix.signum() == 0 || prefix.compareTo(limit) >= 0
                || !encoded.gcd(n).equals(ONE));
        return encoded;
    }

    static void printKeys(PrintWriter log, Keys key, String label) {
        log.printf("[Алиса, локально] %s: P=%s, Q=%s%n", label, key.p(), key.q());
        log.printf("  N = P·Q = %s; φ(N) = (P−1)(Q−1) = %s%n",
                key.open().n(), key.phi());
        log.printf("  d=%s; НОД(d,φ(N))=%s; c=%s; (c·d) mod φ(N)=%s%n",
                key.open().d(), key.open().d().gcd(key.phi()), key.c(),
                key.c().multiply(key.open().d()).mod(key.phi()));
    }
}
