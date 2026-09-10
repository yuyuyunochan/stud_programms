import java.util.Random;
import java.util.Scanner;

public class Main {
    private static final long LIMIT = 1_000_000_000L;
    private static final Scanner IN = new Scanner(System.in);
    private static final Random RANDOM = new Random();

    public static void main(String[] args) {
        System.out.println("Лабораторные работы №1–2 по криптографии (СибГУТИ)");
        while (true) {
            System.out.println("\n1 — fastPowerMod; 2 — fermatTest; 3 — extendedGCD");
            System.out.println("4 — babyStepGiantStep; 0 — выход");
            int choice = (int) readLong("Выберите пункт: ", 0, 5);
            switch (choice) {
                case 0: System.out.println("Работа завершена"); return;
                case 1: runPower(); break;
                case 2: runFermat(); break;
                case 3: runExtendedGcd(); break;
                case 4: runBsgs(); break;
                default: throw new AssertionError();
            }
        }
    }

    private static void runPower() {
        long a = readLong("a (0..10^9): ", 0, LIMIT);
        long x = readLong("x (0..10^9): ", 0, LIMIT);
        long p = readLong("p (1..10^9): ", 1, LIMIT);
        Lab1.fastPowerMod(a, x, p);
    }

    private static void runFermat() {
        long p = readLong("Проверяемое p (1..10^9): ", 1, LIMIT);
        int k = (int) readLong("Число раундов k (1..100): ", 1, 100);
        boolean result = Lab1.fermatTest(p, k);
        System.out.println(result ? "Итог: вероятно простое" : "Итог: составное");
    }

    private static void runExtendedGcd() {
        long a = readLong("a (-10^9..10^9): ", -LIMIT, LIMIT);
        long b = readLong("b (-10^9..10^9): ", -LIMIT, LIMIT);
        Lab1.extendedGCD(a, b);
    }

    private static void runBsgs() {
        long a = readLong("a (1..10^9): ", 1, LIMIT);
        long y = readLong("y (0..10^9): ", 0, LIMIT);
        long p = readLong("Простое p (2..10^9): ", 2, LIMIT);
        int k = (int) readLong("Раундов теста Ферма для p (1..100): ", 1, 100);
        if (!Lab1.fermatTest(p, k)) {
            System.out.println("p не прошло тест Ферма; алгоритм из методички требует простого модуля");
            return;
        }
        long x = Lab2.babyStepGiantStep(a, y, p);
        System.out.println(x >= 0 ? "Найден x=" + x : "Решение не найдено");
    }

    private static long generateProbablePrime(int k) {
        return generateProbablePrime(k, LIMIT);
    }

    private static long generateProbablePrime(int k, long max) {
        while (true) {
            long candidate = 3 + Lab1.nextLong(RANDOM, max - 2);
            if (candidate % 2 == 0) candidate++;
            if (candidate > max) candidate -= 2;
            System.out.printf("\nПроверяем случайный кандидат %d%n", candidate);
            if (Lab1.fermatTest(candidate, k, RANDOM)) return candidate;
        }
    }

    private static long readLong(String prompt, long min, long max) {
        while (true) {
            System.out.print(prompt);
            if (!IN.hasNextLong()) {
                System.out.printf("Нужно ввести целое число от %d до %d%n", min, max);
                IN.next();
                continue;
            }
            long value = IN.nextLong();
            if (value >= min && value <= max) return value;
            System.out.printf("Число должно быть от %d до %d%n", min, max);
        }
    }
}
