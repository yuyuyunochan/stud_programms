import java.util.Random;

public final class Lab1 {
    private Lab1() { }
    public static long fastPowerMod(long a, long x, long p) {
        if (p <= 0) throw new IllegalArgumentException("Модуль p должен быть положительным");
        if (x < 0) throw new IllegalArgumentException("Показатель x не должен быть отрицательным");

        long y = 1 % p;
        long s = Math.floorMod(a, p);
        long remaining = x;
        int step = 0;

        System.out.printf("Вычисляем %d^%d mod %d справа налево%n", a, x, p);
        System.out.printf("Начало: y=%d, s=%d, x=%d (двоично %s)%n",
                y, s, remaining, Long.toBinaryString(remaining));
        while (remaining > 0) {
            long bit = remaining & 1L;
            System.out.printf("Шаг %d: x=%d, младший бит=%d, y=%d, s=%d%n",
                    ++step, remaining, bit, y, s);
            if (bit == 1) {
                long oldY = y;
                y = multiplyMod(y, s, p);
                System.out.printf("  Бит 1: y=(%d*%d) mod %d=%d%n", oldY, s, p, y);
            } else {
                System.out.println("  Бит 0: множитель s в произведение не включаем");
            }
            long oldS = s;
            s = multiplyMod(s, s, p);
            System.out.printf("  Следующий член ряда: s=(%d*%d) mod %d=%d%n", oldS, oldS, p, s);
            remaining >>= 1;
        }
        System.out.printf("Результат: %d^%d mod %d = %d%n", a, x, p, y);
        return y;
    }

    public static boolean fermatTest(long p, int k) {
        return fermatTest(p, k, new Random());
    }

    static boolean fermatTest(long p, int k, Random random) {
        if (k <= 0) throw new IllegalArgumentException("Число раундов k должно быть положительным");
        System.out.printf("Тест Ферма: p=%d, раундов=%d%n", p, k);
        if (p == 2) {
            System.out.println("p=2 — простое число");
            return true;
        }
        if (p < 2 || p % 2 == 0) {
            System.out.println("p<2 либо p чётно и p!=2 — число составное");
            return false;
        }

        for (int round = 1; round <= k; round++) {
            long base = 1 + nextLong(random, p - 1); // 1 <= base <= p-1
            System.out.printf("Раунд %d: случайное a=%d%n", round, base);
            long gcd = gcdWithTrace(base, p);
            if (gcd != 1) {
                System.out.printf("НОД(%d,%d)=%d>1: p составное%n", base, p, gcd);
                return false;
            }
            long residue = fastPowerMod(base, p - 1, p);
            if (residue != 1) {
                System.out.printf("%d^(%d-1) mod %d=%d!=1: p составное%n", base, p, p, residue);
                return false;
            }
            System.out.println("Условие Ферма выполнено");
        }
        System.out.println("Все раунды пройдены: p вероятно простое (возможны числа Кармайкла)");
        return true;
    }

    public static long[] extendedGCD(long a, long b) {
        long signA = a < 0 ? -1 : 1;
        long signB = b < 0 ? -1 : 1;
        long[] u = {Math.abs(a), 1, 0};
        long[] v = {Math.abs(b), 0, 1};
        System.out.printf("U=(%d,%d,%d), V=(%d,%d,%d)%n", u[0], u[1], u[2], v[0], v[1], v[2]);
        int step = 0;
        while (v[0] != 0) {
            long q = u[0] / v[0];
            long[] t = {u[0] % v[0], u[1] - q * v[1], u[2] - q * v[2]};
            System.out.printf("Шаг %d: q=%d div %d=%d, T=(%d,%d,%d)%n",
                    ++step, u[0], v[0], q, t[0], t[1], t[2]);
            u = v;
            v = t;
            System.out.printf("  U=(%d,%d,%d), V=(%d,%d,%d)%n", u[0], u[1], u[2], v[0], v[1], v[2]);
        }
        u[1] *= signA;
        u[2] *= signB;
        System.out.printf("Ответ: gcd=%d, x=%d, y=%d; проверка: %d*%d + %d*%d = %d%n",
                u[0], u[1], u[2], a, u[1], b, u[2], a * u[1] + b * u[2]);
        return u;
    }

    static long gcdWithTrace(long a, long b) {
        a = Math.abs(a);
        b = Math.abs(b);
        System.out.printf("Алгоритм Евклида для НОД(%d,%d)%n", a, b);
        while (b != 0) {
            long r = a % b;
            System.out.printf("  %d mod %d = %d%n", a, b, r);
            a = b;
            b = r;
        }
        System.out.printf("  НОД=%d%n", a);
        return a;
    }

    static long powModQuiet(long a, long x, long p) {
        long y = 1 % p;
        long s = Math.floorMod(a, p);
        while (x > 0) {
            if ((x & 1L) == 1) y = multiplyMod(y, s, p);
            s = multiplyMod(s, s, p);
            x >>= 1;
        }
        return y;
    }

    private static long multiplyMod(long a, long b, long p) {
        return (a * b) % p;
    }

    static long nextLong(Random random, long bound) {
        if (bound <= 0) throw new IllegalArgumentException("Граница должна быть положительной");
        return Math.floorMod(random.nextLong(), bound);
    }
}
