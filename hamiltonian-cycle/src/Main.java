import java.io.IOException;
import java.io.PrintWriter;
import java.util.function.Consumer;
import java.math.BigInteger;
import java.nio.charset.StandardCharsets;
import java.nio.file.Path;
import java.security.SecureRandom;
import java.util.ArrayList;
import java.util.List;
import java.util.Scanner;
import java.util.StringJoiner;

public final class Main {
    static final String TITLE = "Гамильтонов цикл";
    static final String PARAMETER = "Раунды t";
    static final int DEFAULT_PARAMETER = 20;

    record Input(GraphFiles.Graph graph, int[] witness) {}

    private record Commitment(Rsa.PublicKey key, BigInteger[][] f) {}
    private record Round(Commitment commitment, int[] permutation, BigInteger c) {}
    private record OpenEdge(int u, int v, BigInteger code) {}
    private record Isomorphism(int[] permutation, BigInteger[][] codes) {}

    public static void main(String[] args) {
        if (args.length == 0) {
            if (java.awt.GraphicsEnvironment.isHeadless()) {
                System.err.println("Для Swing нужен графический сеанс. Справка CLI: Main --help");
                System.exit(2);
            }
            LabWindow.launch();
            return;
        }
        try {
            System.exit(run(args));
        } catch (IllegalArgumentException | IOException e) {
            System.err.println("Ошибка: " + e.getMessage());
            System.exit(2);
        }
    }

    private static int run(String[] args) throws IOException {
        if (args.length == 1 && args[0].equals("--help")) {
            System.out.println("java -cp out Main prove ГРАФ [--solution РЕШЕНИЕ] [--rounds 20] [--public]");
            System.out.println("java -cp out Main generate ГРАФ n m [ФАЙЛ_РЕШЕНИЯ]");
            return 0;
        }
        SecureRandom random = new SecureRandom();
        if (args[0].equals("generate") && (args.length == 4 || args.length == 5)) {
            Path file = Path.of(args[1]);
            generate(file, GraphFiles.number(args[2]), GraphFiles.number(args[3]),
                    args.length == 5 ? Path.of(args[4]) : null, random);
            System.out.printf("Создан граф %s.%n", file);
            return 0;
        }
        if (!args[0].equals("prove") || args.length < 2) {
            throw new IllegalArgumentException("Для списка команд используйте --help");
        }
        int rounds = DEFAULT_PARAMETER;
        boolean local = true;
        Path solution = null;
        for (int i = 2; i < args.length; i++) {
            switch (args[i]) {
                case "--rounds" -> rounds = GraphFiles.positive(optionValue(args, ++i));
                case "--solution" -> solution = Path.of(optionValue(args, ++i));
                case "--public" -> local = false;
                default -> throw new IllegalArgumentException("Неизвестный параметр " + args[i]);
            }
        }
        try (Scanner input = new Scanner(Path.of(args[1]), StandardCharsets.UTF_8)) {
            return prove(read(input, solution), rounds, local, random,
                    new PrintWriter(System.out, true), null, () -> {}) ? 0 : 1;
        }
    }

    static Input read(Scanner input, Path solution) throws IOException {
        GraphFiles.Graph graph = GraphFiles.readGraph(input);
        requireCycleSize(graph.n());
        int[] witness = readCycle(GraphFiles.readSolution(input, solution), graph.n());
        return new Input(graph, witness);
    }

    private static String optionValue(String[] args, int i) {
        if (i == args.length) {
            throw new IllegalArgumentException("Нет значения после " + args[i - 1]);
        }
        return args[i];
    }

    private static void requireCycleSize(int n) {
        if (n < 3) {
            throw new IllegalArgumentException("Для цикла в простом неориентированном графе требуется n ≥ 3");
        }
    }

    private static int[] readCycle(List<String> values, int n) {
        if (values.size() != n && values.size() != n + 1) {
            throw new IllegalArgumentException("Требуется " + n + " номеров вершин с необязательным замыканием");
        }
        int[] cycle = new int[n];
        for (int i = 0; i < n; i++) {
            cycle[i] = GraphFiles.vertex(GraphFiles.number(values.get(i)), n);
        }
        if (values.size() == n + 1 && GraphFiles.number(values.get(n)) != cycle[0] + 1) {
            throw new IllegalArgumentException("Последний номер должен совпадать с первым");
        }
        return cycle;
    }

    static void generate(Path file, int n, int m, Path solution, SecureRandom random)
            throws IOException {
        GraphFiles.checkSize(n, m);
        requireCycleSize(n);
        int[] cycle = GraphFiles.permutation(n, random);
        List<GraphFiles.Edge> edges = new ArrayList<>();
        boolean[][] reserved = new boolean[n][n];
        for (int i = 0; i < n; i++) {
            int u = cycle[i], v = cycle[(i + 1) % n];
            reserved[u][v] = reserved[v][u] = true;
            edges.add(new GraphFiles.Edge(u, v));
        }
        List<GraphFiles.Edge> available = new ArrayList<>();
        for (int u = 0; u < n; u++) {
            for (int v = u + 1; v < n; v++) {
                if (!reserved[u][v]) {
                    available.add(new GraphFiles.Edge(u, v));
                }
            }
        }
        GraphFiles.addRandomEdges(edges, available, m, random);
        java.util.Collections.shuffle(edges, random);
        StringJoiner witness = new StringJoiner(" ");
        for (int vertex : cycle) {
            witness.add(Integer.toString(vertex + 1));
        }
        GraphFiles.write(file, solution, n, edges, witness.toString());
    }

    static GraphView.Model initialView(Input input, boolean local) {
        GraphFiles.Graph graph = input.graph();
        if (!local) {
            return new GraphView.Model(graph.n(), graph.edges(), List.of(), null, "Открытый граф G", true);
        }
        int[] cycle = input.witness();
        List<GraphFiles.Edge> route = new ArrayList<>();
        boolean validEdges = true;
        for (int i = 0; i < cycle.length; i++) {
            int u = cycle[i], v = cycle[(i + 1) % cycle.length];
            route.add(new GraphFiles.Edge(u, v));
            validEdges &= graph.adjacency()[u][v];
        }
        boolean allDistinct = java.util.Arrays.stream(cycle).distinct().count() == graph.n();
        boolean valid = validEdges && allDistinct;
        return new GraphView.Model(graph.n(), graph.edges(), route, null,
                valid ? "Исходный цикл · выделен полный маршрут" : "Исходный маршрут · есть ошибки", valid);
    }

    static boolean prove(Input input, int rounds, boolean local, SecureRandom random,
                         PrintWriter log, Consumer<GraphView.Model> display, Runnable checkpoint) {
        GraphFiles.Graph graph = input.graph();
        int[] cycle = input.witness();
        log.printf("Гамильтонов цикл: n=%d, m=%d, t=%d.%n", graph.n(), graph.edges().size(), rounds);
        if (local) {
            printPermutation(log, "[Алиса, локально] Исходный цикл в G", cycle);
        }
        for (int i = 0; i < rounds; i++) {
            checkpoint.run();
            log.printf("%n=== Раунд %d из %d ===%n", i + 1, rounds);
            Round round = commit(graph, local, random, log, checkpoint);
            int question = random.nextInt(2) + 1;
            boolean accepted;
            if (question == 1) {
                log.println("Шаг 2. Боб → Алиса: вопрос №1, показать гамильтонов цикл в H.");
                OpenEdge[] answer = openCycle(round, cycle, local, log, checkpoint);
                accepted = verifyCycle(round.commitment(), answer, log, checkpoint);
                if (display != null) {
                    List<GraphFiles.Edge> edges = new ArrayList<>();
                    for (OpenEdge edge : answer) {
                        edges.add(new GraphFiles.Edge(edge.u(), edge.v()));
                    }
                    display.accept(new GraphView.Model(graph.n(), List.of(), edges, null,
                            "Раунд " + (i + 1) + " · вопрос №1 · маршрут в H"
                                    + (accepted ? " принят" : " отклонён"), accepted));
                }
            } else {
                log.println("Шаг 2. Боб → Алиса: вопрос №2, доказать изоморфизм G и H.");
                Isomorphism answer = openIsomorphism(round, local, log, checkpoint);
                accepted = verifyIsomorphism(graph, round.commitment(), answer, log, checkpoint);
                if (display != null) {
                    List<GraphFiles.Edge> edges = new ArrayList<>();
                    for (int u = 0; u < graph.n(); u++) {
                        checkpoint.run();
                        for (int v = u + 1; v < graph.n(); v++) {
                            if (answer.codes()[u][v].testBit(0)) {
                                edges.add(new GraphFiles.Edge(u, v));
                            }
                        }
                    }
                    display.accept(new GraphView.Model(graph.n(), edges, List.of(), null,
                            "Раунд " + (i + 1) + " · вопрос №2 · раскрытый граф H", accepted));
                }
            }
            if (!accepted) {
                log.printf("ОТКЛОНЕНО на раунде %d.%n", i + 1);
                return false;
            }
            log.println("[Боб] Раунд принят.");
        }
        log.printf("%nПРИНЯТО. Пройдено %d раундов. Оценка из лекции: (1/2)^%d = 2^(−%d).%n",
                rounds, rounds, rounds);
        return true;
    }

    private static Round commit(GraphFiles.Graph graph, boolean local, SecureRandom random,
                                PrintWriter log, Runnable checkpoint) {
        int n = graph.n();
        int[] permutation = GraphFiles.permutation(n, random);
        // permutation[old] = new. При заполнении F обходим строки в новом порядке.
        int[] inverse = new int[n];
        for (int old = 0; old < n; old++) {
            inverse[permutation[old]] = old;
        }
        Rsa.Keys keys = Rsa.generate(random);
        if (local) {
            log.println("Шаг 1. [Алиса, локально] Строим H, кодируем и шифруем каждую ячейку.");
            printPermutation(log, "  π (старый номер → новый)", permutation);
            Rsa.printKeys(log, keys, "RSA текущего раунда");
        }
        BigInteger[][] f = new BigInteger[n][n];
        for (int i = 0; i < n; i++) {
            checkpoint.run();
            for (int j = 0; j < n; j++) {
                int bit = graph.adjacency()[inverse[i]][inverse[j]] ? 1 : 0;
                BigInteger code = Rsa.encode(bit, 1, keys.open().n(), random);
                f[i][j] = Rsa.pow(code, keys.open().d(), keys.open().n());
                if (local) {
                    log.printf("  H[%d,%d]=G[%d,%d]=%d; H̃ = 2·%s + %d = %s; F = %s^%s mod %s = %s%n",
                            i + 1, j + 1, inverse[i] + 1, inverse[j] + 1, bit,
                            code.shiftRight(1), bit, code, code, keys.open().d(), keys.open().n(), f[i][j]);
                }
            }
        }
        log.printf("Шаг 1. Алиса → Боб: N=%s, d=%s и матрица F (строки 1…%d).%n",
                keys.open().n(), keys.open().d(), n);
        for (BigInteger[] row : f) {
            checkpoint.run();
            log.println(java.util.Arrays.toString(row));
        }
        return new Round(new Commitment(keys.open(), f), permutation, keys.c());
    }

    private static OpenEdge[] openCycle(Round round, int[] cycle, boolean local, PrintWriter log,
                                        Runnable checkpoint) {
        OpenEdge[] answer = new OpenEdge[cycle.length];
        log.println("Шаг 3. Алиса → Боб: закодированные рёбра цикла в H, включая замыкающее.");
        for (int i = 0; i < cycle.length; i++) {
            checkpoint.run();
            int u = round.permutation()[cycle[i]];
            int v = round.permutation()[cycle[(i + 1) % cycle.length]];
            BigInteger code = decrypt(round, u, v, local, log);
            answer[i] = new OpenEdge(u, v, code);
            log.printf("  (%d, %d, %s)%n", u + 1, v + 1, code);
        }
        return answer;
    }

    private static Isomorphism openIsomorphism(Round round, boolean local, PrintWriter log,
                                               Runnable checkpoint) {
        int n = round.permutation().length;
        BigInteger[][] codes = new BigInteger[n][n];
        log.println("Шаг 3. Алиса → Боб: перестановка π и полная закодированная матрица H̃.");
        printPermutation(log, "  π (старый номер → новый)", round.permutation());
        for (int i = 0; i < n; i++) {
            checkpoint.run();
            for (int j = 0; j < n; j++) {
                codes[i][j] = decrypt(round, i, j, local, log);
            }
            log.println(java.util.Arrays.toString(codes[i]));
        }
        return new Isomorphism(round.permutation().clone(), codes);
    }

    private static BigInteger decrypt(Round round, int u, int v, boolean local, PrintWriter log) {
        BigInteger encrypted = round.commitment().f()[u][v];
        BigInteger n = round.commitment().key().n();
        BigInteger code = Rsa.pow(encrypted, round.c(), n);
        if (local) {
            log.printf("  [Алиса, локально] H̃[%d,%d] = %s^%s mod %s = %s%n",
                    u + 1, v + 1, encrypted, round.c(), n, code);
        }
        return code;
    }

    private static boolean verifyCycle(Commitment commitment, OpenEdge[] answer, PrintWriter log,
                                       Runnable checkpoint) {
        int n = commitment.f().length;
        log.println("Шаг 4. [Боб] Проверяем повторное шифрование, наличие рёбер и замыкание цикла.");
        if (answer.length != n) {
            return false;
        }
        boolean[] seen = new boolean[n];
        for (int i = 0; i < n; i++) {
            checkpoint.run();
            OpenEdge edge = answer[i];
            int u = edge.u(), v = edge.v();
            if (u < 0 || u >= n || v < 0 || v >= n || seen[u] || v != answer[(i + 1) % n].u()) {
                log.printf("  Нарушен порядок обхода или повторяется вершина на переходе №%d.%n", i + 1);
                return false;
            }
            seen[u] = true;
            if (!verifyCell(commitment, u, v, edge.code(), 1, log)) {
                return false;
            }
        }
        log.printf("  Проверено %d различных вершин и замыкающее ребро %d → %d.%n",
                n, answer[n - 1].u() + 1, answer[0].u() + 1);
        return true;
    }

    private static boolean verifyIsomorphism(GraphFiles.Graph graph, Commitment commitment,
                                             Isomorphism answer, PrintWriter log, Runnable checkpoint) {
        int[] permutation = answer.permutation();
        int n = graph.n();
        log.println("Шаг 4. [Боб] Проверяем перестановку и равенства H[π(i),π(j)] = G[i,j].");
        if (permutation.length != n) {
            return false;
        }
        boolean[] assigned = new boolean[n];
        for (int image : permutation) {
            if (image < 0 || image >= n || assigned[image]) {
                log.println("  Полученная нумерация не является перестановкой.");
                return false;
            }
            assigned[image] = true;
        }
        log.printf("  Все %d новых номеров различны.%n", n);
        for (int i = 0; i < n; i++) {
            checkpoint.run();
            for (int j = 0; j < n; j++) {
                int u = permutation[i], v = permutation[j];
                int expected = graph.adjacency()[i][j] ? 1 : 0;
                log.printf("  G[%d,%d]=%d → H[%d,%d]:%n", i + 1, j + 1, expected, u + 1, v + 1);
                if (!verifyCell(commitment, u, v, answer.codes()[u][v], expected, log)) {
                    return false;
                }
            }
        }
        return true;
    }

    private static boolean verifyCell(Commitment commitment, int u, int v,
                                      BigInteger code, int expectedBit, PrintWriter log) {
        Rsa.PublicKey key = commitment.key();
        if (code.signum() <= 0 || code.compareTo(key.n()) >= 0) {
            log.println("  Закодированное число вне диапазона (0, N).");
            return false;
        }
        BigInteger actual = Rsa.pow(code, key.d(), key.n());
        BigInteger expected = commitment.f()[u][v];
        int bit = code.testBit(0) ? 1 : 0;
        boolean matches = actual.equals(expected) && bit == expectedBit;
        log.printf("  [Боб] %s^%s mod %s = %s; F[%d,%d]=%s; H̃ mod 2=%d (ожидалось %d) → %s%n",
                code, key.d(), key.n(), actual, u + 1, v + 1, expected, bit, expectedBit,
                matches ? "OK" : "ошибка");
        return matches;
    }

    private static void printPermutation(PrintWriter log, String label, int[] permutation) {
        StringJoiner numbers = new StringJoiner(" ");
        for (int value : permutation) {
            numbers.add(Integer.toString(value + 1));
        }
        log.println(label + ": " + numbers);
    }
}
