import java.util.Map;
import java.util.TreeMap;

public final class Lab2 {
    private Lab2() { }

    public static long babyStepGiantStep(long a, long y, long p) {
        if (p < 2) throw new IllegalArgumentException("p должно быть не меньше 2");
        a = Math.floorMod(a, p);
        y = Math.floorMod(y, p);
        long m = (long) Math.ceil(Math.sqrt(p));
        long k = m;
        System.out.printf("m=k=ceil(sqrt(%d))=%d; m*k=%d>%d%n", p, m, m * k, p);
        System.out.println("Первый ряд: y, ay, a^2y, ..., a^(m-1)y (mod p)");

        Map<Long, Long> baby = new TreeMap<>();
        long value = y;
        for (long j = 0; j < m; j++) {
            baby.put(value, j);
            System.out.printf("  j=%d: a^%d*y mod p = %d%n", j, j, value);
            value = (value * a) % p;
        }

        System.out.println("Второй ряд: a^m, a^(2m), ..., a^(km) (mod p)");
        long aToM = Lab1.fastPowerMod(a, m, p);
        long giant = aToM;
        for (long i = 1; i <= k; i++) {
            System.out.printf("  i=%d: a^(%d*%d) mod p = %d%n", i, i, m, giant);
            Long j = baby.get(giant);
            if (j != null) {
                long candidate = i * m - j;
                System.out.printf("  Совпадение: a^(i*m)=a^j*y, i=%d, j=%d%n", i, j);
                System.out.printf("  x=i*m-j=%d*%d-%d=%d%n", i, m, j, candidate);
                if (candidate <= p - 1 && Lab1.powModQuiet(a, candidate, p) == y) {
                    System.out.printf("Проверка: %d^%d mod %d = %d%n", a, candidate, p, y);
                    return candidate;
                }
                System.out.println("  Кандидат вне диапазона 0..p-1 или не прошёл проверку; продолжаем");
            }
            giant = (giant * aToM) % p;
        }
        System.out.println("Совпадение, дающее решение в диапазоне 0..p-1, не найдено");
        return -1;
    }
}
