import java.io.IOException;
import java.io.PrintWriter;
import java.util.function.Consumer;
import java.math.BigInteger;
import java.nio.charset.StandardCharsets;
import java.nio.file.Path;
import java.security.SecureRandom;
import java.util.ArrayList;
import java.util.List;
import java.util.Locale;
import java.util.Scanner;
import java.util.StringJoiner;

public final class Main {
    static final String TITLE = "Раскраска графа";
    static final String PARAMETER = "Коэффициент a";
    static final int DEFAULT_PARAMETER = 5;

    record Input(GraphFiles.Graph graph, int[] witness) {}

    private static final String[] COLORS = {"R", "B", "Y"};
    private static final String[] BITS = {"00", "01", "10", "11"};
    private static final BigInteger MASK = BigInteger.valueOf(3);

    private record Commitment(Rsa.PublicKey key, BigInteger z) {}
    private record Round(Commitment[] commitments, BigInteger[] secrets) {}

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
            System.out.println("java -cp out Main prove ГРАФ [--solution РЕШЕНИЕ] [--a 5] [--public]");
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
        int a = DEFAULT_PARAMETER;
        boolean local = true;
        Path solution = null;
        for (int i = 2; i < args.length; i++) {
            switch (args[i]) {
                case "--a" -> a = GraphFiles.positive(optionValue(args, ++i));
                case "--solution" -> solution = Path.of(optionValue(args, ++i));
                case "--public" -> local = false;
                default -> throw new IllegalArgumentException("Неизвестный параметр " + args[i]);
            }
        }
        try (Scanner input = new Scanner(Path.of(args[1]), StandardCharsets.UTF_8)) {
            return prove(read(input, solution), a, local, random,
                    new PrintWriter(System.out, true), null, () -> {}) ? 0 : 1;
        }
    }

    static Input read(Scanner input, Path solution) throws IOException {
        GraphFiles.Graph graph = GraphFiles.readGraph(input);
        int[] witness = readColors(GraphFiles.readSolution(input, solution), graph.n());
        return new Input(graph, witness);
    }

    private static String optionValue(String[] args, int i) {
        if (i == args.length) {
            throw new IllegalArgumentException("Нет значения после " + args[i - 1]);
        }
        return args[i];
    }

    private static int[] readColors(List<String> values, int n) {
        if (values.size() != n) {
            throw new IllegalArgumentException("Требуется ровно " + n + " цветов по порядку вершин");
        }
        int[] colors = new int[n];
        for (int i = 0; i < n; i++) {
            colors[i] = switch (values.get(i).toUpperCase(Locale.ROOT)) {
                case "R", "0", "00" -> 0;
                case "B", "1", "01" -> 1;
                case "Y", "2", "10" -> 2;
                default -> throw new IllegalArgumentException("Недопустимый цвет вершины " + (i + 1));
            };
        }
        return colors;
    }

    static void generate(Path file, int n, int m, Path solution, SecureRandom random)
            throws IOException {
        GraphFiles.checkSize(n, m);
        int[] order = GraphFiles.permutation(n, random);
        int[] colors = new int[n];
        for (int i = 0; i < n; i++) {
            colors[order[i]] = i % COLORS.length;
        }
        List<GraphFiles.Edge> available = new ArrayList<>();
        for (int u = 0; u < n; u++) {
            for (int v = u + 1; v < n; v++) {
                if (colors[u] != colors[v]) {
                    available.add(new GraphFiles.Edge(u, v));
                }
            }
        }
        List<GraphFiles.Edge> edges = new ArrayList<>();
        GraphFiles.addRandomEdges(edges, available, m, random);
        StringJoiner witness = new StringJoiner(" ");
        for (int color : colors) {
            witness.add(COLORS[color]);
        }
        GraphFiles.write(file, solution, n, edges, witness.toString());
    }

    static GraphView.Model initialView(Input input, boolean local) {
        GraphFiles.Graph graph = input.graph();
        return new GraphView.Model(graph.n(), graph.edges(), List.of(), local ? input.witness() : null,
                local ? "Исходная раскраска · R красный, B синий, Y жёлтый" : "Открытый граф G", true);
    }

    static boolean prove(Input input, int a, boolean local, SecureRandom random,
                         PrintWriter log, Consumer<GraphView.Model> display, Runnable checkpoint) {
        GraphFiles.Graph graph = input.graph();
        int[] colors = input.witness();
        int m = graph.edges().size();
        long rounds = (long) a * m;
        log.printf("3-раскраска: n=%d, |E|=%d, a=%d, a·|E|=%d.%n", graph.n(), m, a, rounds);
        if (m == 0) {
            log.println("ПРИНЯТО. Рёбер нет, любая допустимая раскраска правильна.");
            return true;
        }
        for (long number = 1; number <= rounds; number++) {
            checkpoint.run();
            log.printf("%n=== Раунд %d из %d ===%n", number, rounds);
            Round round = commit(colors, local, random, log, checkpoint);
            int edgeIndex = random.nextInt(m);
            GraphFiles.Edge edge = graph.edges().get(edgeIndex);
            int u = edge.u(), v = edge.v();
            log.printf("Шаг 5. Боб → Алиса: ребро №%d (%d, %d).%n", edgeIndex + 1, u + 1, v + 1);
            int left = openColor(u, round.commitments()[u], round.secrets()[u], log);
            int right = openColor(v, round.commitments()[v], round.secrets()[v], log);
            boolean accepted = left < 3 && right < 3 && left != right;
            log.printf("[Боб] Коды %s и %s: %s.%n", BITS[left], BITS[right],
                    accepted ? "различны, раунд принят" : "совпадают или недопустимы, раунд отклонён");
            if (display != null) {
                int[] revealed = new int[graph.n()];
                java.util.Arrays.fill(revealed, -1);
                revealed[u] = left;
                revealed[v] = right;
                display.accept(new GraphView.Model(graph.n(), graph.edges(), List.of(edge), revealed,
                        "Раунд " + number + " · ребро " + (u + 1) + " — " + (v + 1)
                                + (accepted ? " · цвета различны" : " · проверка отклонена"), accepted));
            }
            if (!accepted) {
                log.printf("ОТКЛОНЕНО на раунде %d.%n", number);
                return false;
            }
        }
        double bound = Math.pow(1.0 - 1.0 / m, rounds);
        log.printf(Locale.ROOT,
                "%nПРИНЯТО. Пройдено %d раундов. Оценка из лекции: (1−1/%d)^%d = %.6g ≤ e^(−%d).%n",
                rounds, m, rounds, bound, a);
        return true;
    }

    private static Round commit(int[] colors, boolean local, SecureRandom random,
                                PrintWriter log, Runnable checkpoint) {
        int[] permutation = GraphFiles.permutation(COLORS.length, random);
        if (local) {
            log.printf("Шаг 1. [Алиса, локально] π: R→%s, B→%s, Y→%s.%n",
                    COLORS[permutation[0]], COLORS[permutation[1]], COLORS[permutation[2]]);
            log.println("Шаги 2–3. [Алиса, локально] Кодирование цветов и отдельный RSA для каждой вершины.");
        }
        Commitment[] commitments = new Commitment[colors.length];
        BigInteger[] secrets = new BigInteger[colors.length];
        for (int i = 0; i < colors.length; i++) {
            checkpoint.run();
            int color = permutation[colors[i]];
            Rsa.Keys keys = Rsa.generate(random);
            BigInteger r = Rsa.encode(color, 2, keys.open().n(), random);
            BigInteger z = Rsa.pow(r, keys.open().d(), keys.open().n());
            commitments[i] = new Commitment(keys.open(), z);
            secrets[i] = keys.c();
            if (local) {
                Rsa.printKeys(log, keys, "вершина " + (i + 1));
                log.printf("  %s → %s (%s); r = 4·%s + %d = %s%n",
                        COLORS[colors[i]], COLORS[color], BITS[color], r.shiftRight(2), color, r);
                log.printf("  Z = %s^%s mod %s = %s%n", r, keys.open().d(), keys.open().n(), z);
            }
        }
        log.println("Шаг 4. Алиса → Боб: открытые параметры и фиксаторы (N, d, Z).");
        for (int i = 0; i < commitments.length; i++) {
            Commitment item = commitments[i];
            log.printf("  v=%d: N=%s, d=%s, Z=%s%n",
                    i + 1, item.key().n(), item.key().d(), item.z());
        }
        return new Round(commitments, secrets);
    }

    private static int openColor(int vertex, Commitment item, BigInteger secret, PrintWriter log) {
        log.printf("  Алиса → Боб: c[%d]=%s.%n", vertex + 1, secret);
        BigInteger decoded = Rsa.pow(item.z(), secret, item.key().n());
        int code = decoded.and(MASK).intValue();
        log.printf("  [Боб] Z[%d]^c[%d] mod N[%d] = %s^%s mod %s = %s; r mod 4 = %d (%s).%n",
                vertex + 1, vertex + 1, vertex + 1, item.z(), secret, item.key().n(), decoded, code, BITS[code]);
        return code;
    }
}
