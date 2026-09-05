import java.math.BigInteger;
import java.util.Scanner;

public class Main {

    private CryptoLib crypto;
    private Scanner scanner;

    public Main() {
        this.crypto = new CryptoLib();
        this.scanner = new Scanner(System.in);
    }

    public void run() {
        boolean running = true;

        while (running) {
            printMenu();
            int choice = getIntInput();

            switch (choice) {
                case 1:
                    powerModOperation();
                    break;
                case 2:
                    fermatTestOperation();
                    break;
                case 3:
                    extendedGCDOperation();
                    break;
                case 4:
                    generatePrimeOperation();
                    break;
                case 5:
                    runDemo();
                    break;
                case 0:
                    running = false;
                    break;
                default:
                    System.out.println("Неверный выбор. Попробуйте снова.");
            }
        }

        scanner.close();
    }

    private void printMenu() {
        System.out.println("1. Быстрое возведение в степень по модулю");
        System.out.println("2. Тест простоты Ферма");
        System.out.println("3. Расширенный алгоритм Евклида");
        System.out.println("4. Генерация простого числа");
        System.out.println("5. Запуск");
        System.out.println("0. Выход");
        System.out.print("Ваш выбор: ");
    }

    private void powerModOperation() {
        System.out.println("\nБыстрое возведение в степень по модулю: y = a^x mod p");

        System.out.println("Выберите режим ввода:");
        System.out.println("1. Ввести значения с клавиатуры");
        System.out.println("2. Сгенерировать случайные значения");
        System.out.print("Ваш выбор: ");

        int mode = getIntInput();

        BigInteger a, x, p;

        if (mode == 1) {
            System.out.print("Введите основание a: ");
            a = getBigIntInput();
            System.out.print("Введите степень x: ");
            x = getBigIntInput();
            System.out.print("Введите модуль p: ");
            p = getBigIntInput();
        } else {
            a = crypto.generateRandom(32);
            x = crypto.generateRandom(16);
            p = crypto.generateRandomPrime(32);

            System.out.println("Сгенерированные значения:");
            System.out.println("a = " + a);
            System.out.println("x = " + x);
            System.out.println("p = " + p);
        }

        BigInteger result = crypto.powerMod(a, x, p);
        System.out.println("\nРезультат: " + a + "^" + x + " mod " + p + " = " + result);
    }

    private void fermatTestOperation() {
        System.out.println("\nТест простоты Ферма");

        System.out.println("Выберите режим ввода:");
        System.out.println("1. Ввести число с клавиатуры");
        System.out.println("2. Сгенерировать случайное число");
        System.out.print("Ваш выбор: ");

        int mode = getIntInput();

        BigInteger n;

        if (mode == 1) {
            System.out.print("Введите число для проверки: ");
            n = getBigIntInput();
        } else {
            n = crypto.generateRandom(64);
            System.out.println("Сгенерировано число: " + n);
        }

        System.out.print("Количество итераций: ");
        String iterStr = scanner.nextLine().trim();
        int iterations = 10;

        if (!iterStr.isEmpty()) {
            try {
                iterations = Integer.parseInt(iterStr);
            } catch (NumberFormatException e) {
                System.out.println("Некорректный ввод, используется 10 итераций");
            }
        }
        boolean isPrime = crypto.fermatTest(n, iterations);
        System.out.println("\nРезультат: число " + n + " - " +
                (isPrime ? "простое с большой вероятностью" : "составное"));
    }

    private void extendedGCDOperation() {
        System.out.println("\nРасширенный алгоритм Евклида");
        System.out.println("Решает уравнение: ax + by = НОД(a, b)");

        System.out.println("Выберите режим ввода:");
        System.out.println("1. Ввести значения с клавиатуры");
        System.out.println("2. Сгенерировать случайные значения");
        System.out.print("Ваш выбор: ");

        int mode = getIntInput();

        BigInteger a, b;

        if (mode == 1) {
            System.out.print("Введите a: ");
            a = getBigIntInput();
            System.out.print("Введите b: ");
            b = getBigIntInput();
        } else {
            a = crypto.generateRandom(32);
            b = crypto.generateRandom(32);

            System.out.println("Сгенерированные значения:");
            System.out.println("a = " + a);
            System.out.println("b = " + b);
        }

        CryptoLib.ExtendedGCDResult result = crypto.extendedGCD(a, b);

        System.out.println("\nРезультат:");
        System.out.println("НОД(" + a + ", " + b + ") = " + result.gcd);
        System.out.println("Коэффициенты: x = " + result.x + ", y = " + result.y);

        BigInteger verification = a.multiply(result.x).add(b.multiply(result.y));
        System.out.println("Проверка: " + a + " * " + result.x + " + " +
                b + " * " + result.y + " = " + verification);
    }

    private void generatePrimeOperation() {
        System.out.println("\nГенерация простого числа");

        System.out.println("Выберите режим:");
        System.out.println("1. Указать количество бит");
        System.out.println("2. Сгенерировать с параметрами по умолчанию (64 бит)");
        System.out.print("Ваш выбор: ");

        int mode = getIntInput();
        int bits = 64;

        if (mode == 1) {
            System.out.print("Введите количество бит (рекомендуется 16-512): ");
            bits = getIntInput();
        }

        BigInteger prime = crypto.generatePrime(bits, 1000);

        if (prime != null) {
            System.out.println("\nСгенерировано простое число: " + prime);
            System.out.println("Количество бит: " + prime.bitLength());
            System.out.println("Проверка теста Ферма: " + crypto.fermatTest(prime, 20));
        } else {
            System.out.println("Не удалось сгенерировать простое число");
        }
    }

    private void runDemo() {
        System.out.println("\n1. Быстрое возведение в степень по модулю");
        BigInteger a1 = BigInteger.valueOf(5);
        BigInteger x1 = BigInteger.valueOf(13);
        BigInteger p1 = BigInteger.valueOf(7);
        BigInteger result1 = crypto.powerMod(a1, x1, p1);
        System.out.println("Вычисляем: 5^13 mod 7 = " + result1);

        BigInteger a2 = new BigInteger("123456789");
        BigInteger x2 = new BigInteger("987654321");
        BigInteger p2 = new BigInteger("1000000007");
        BigInteger result2 = crypto.powerMod(a2, x2, p2);
        System.out.println("Большие числа: " + a2 + "^" + x2 + " mod " + p2 + " = " + result2);

        System.out.println("\n2. Тест простоты Ферма");
        int[] testNumbers = {17, 18, 97, 100, 561, 1009};
        for (int num : testNumbers) {
            boolean isPrime = crypto.fermatTest(BigInteger.valueOf(num), 10);
            System.out.printf("Число %4d: %s%n", num, isPrime ? "простое" : "составное");
        }

        System.out.println("\nГенерация простого числа (128 бит):");
        BigInteger prime = crypto.generatePrime(128, 1000);
        System.out.println("Сгенерировано: " + prime);

        System.out.println("\n3. Расширенный алгоритм Евклида");
        int[][] pairs = {{30, 18}, {35, 15}, {17, 13}};
        for (int[] pair : pairs) {
            BigInteger a = BigInteger.valueOf(pair[0]);
            BigInteger b = BigInteger.valueOf(pair[1]);
            CryptoLib.ExtendedGCDResult result = crypto.extendedGCD(a, b);

            System.out.println("\nНОД(" + a + ", " + b + ") = " + result.gcd);
            System.out.println("Коэффициенты: x = " + result.x + ", y = " + result.y);
            BigInteger check = a.multiply(result.x).add(b.multiply(result.y));
            System.out.println("Проверка: " + a + "*" + result.x + " + " + b + "*" + result.y + " = " + check);
        }

        System.out.println("\n4. Генерация двух простых чисел для криптографии");
        BigInteger p = crypto.generatePrime(256, 1000);
        BigInteger q = crypto.generatePrime(256, 1000);
        System.out.println("p = " + p);
        System.out.println("q = " + q);
        System.out.println("n = p * q = " + p.multiply(q));
        System.out.println("Битовая длина n: " + p.multiply(q).bitLength());
    }

    private int getIntInput() {
        while (true) {
            try {
                return Integer.parseInt(scanner.nextLine().trim());
            } catch (NumberFormatException e) {
                System.out.print("Ошибка ввода. Введите целое число: ");
            }
        }
    }

    private BigInteger getBigIntInput() {
        while (true) {
            try {
                String input = scanner.nextLine().trim();
                return new BigInteger(input);
            } catch (NumberFormatException e) {
                System.out.print("Ошибка ввода. Введите целое число: ");
            }
        }
    }

    public static void main(String[] args) {
        Main app = new Main();
        app.run();
    }
}