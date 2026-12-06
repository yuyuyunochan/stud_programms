import java.io.BufferedWriter;
import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.security.SecureRandom;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Scanner;

final class GraphFiles {
    record Edge(int u, int v) {}
    record Graph(int n, List<Edge> edges, boolean[][] adjacency) {}

    static Graph readGraph(Scanner input) {
        if (!input.hasNextLine()) {
            throw new IllegalArgumentException("Файл графа пуст");
        }
        int[] header = parseLine(input.nextLine(), 2, "первая строка (n m)");
        int n = header[0], m = header[1];
        checkSize(n, m);
        List<Edge> edges = new ArrayList<>(m);
        boolean[][] adjacency = new boolean[n][n];
        for (int i = 0; i < m; i++) {
            String label = "ребро №" + (i + 1);
            if (!input.hasNextLine()) {
                throw new IllegalArgumentException("Отсутствует " + label);
            }
            int[] pair = parseLine(input.nextLine(), 2, label);
            int u = vertex(pair[0], n), v = vertex(pair[1], n);
            if (u == v || adjacency[u][v]) {
                throw new IllegalArgumentException(label + ": петля или повтор ребра");
            }
            adjacency[u][v] = adjacency[v][u] = true;
            edges.add(new Edge(u, v));
        }
        return new Graph(n, List.copyOf(edges), adjacency);
    }

    private static int[] parseLine(String line, int count, String label) {
        String[] parts = line.replaceFirst("^\ufeff", "").strip().split("\\s+");
        if (parts.length != count) {
            throw new IllegalArgumentException(label + ": требуется два целых числа");
        }
        return new int[] {number(parts[0]), number(parts[1])};
    }

    static int number(String value) {
        try {
            return Integer.parseInt(value);
        } catch (NumberFormatException e) {
            throw new IllegalArgumentException("Ожидалось целое число, получено «" + value + "»");
        }
    }

    static int positive(String value) {
        int n = number(value);
        if (n < 1) {
            throw new IllegalArgumentException("Параметр числа раундов должен быть положительным");
        }
        return n;
    }

    static void checkSize(int n, int m) {
        if (n < 1 || n > 1000 || m < 0 || m > n * n) {
            throw new IllegalArgumentException("Требуется 1 ≤ n ≤ 1000 и 0 ≤ m ≤ n²");
        }
        if (m > n * (n - 1) / 2) {
            throw new IllegalArgumentException("Слишком много рёбер для простого неориентированного графа");
        }
    }

    static int vertex(int value, int n) {
        if (value < 1 || value > n) {
            throw new IllegalArgumentException("Номер вершины должен быть от 1 до " + n + ": " + value);
        }
        return value - 1;
    }

    static int[] permutation(int n, SecureRandom random) {
        int[] order = new int[n];
        for (int i = 0; i < n; i++) {
            order[i] = i;
        }
        for (int i = n - 1; i > 0; i--) {
            int j = random.nextInt(i + 1);
            int saved = order[i];
            order[i] = order[j];
            order[j] = saved;
        }
        return order;
    }

    static List<String> tokens(Scanner input) {
        List<String> result = new ArrayList<>();
        while (input.hasNext()) {
            result.add(input.next().replaceFirst("^\ufeff", ""));
        }
        return result;
    }

    static List<String> readSolution(Scanner graph, Path solution) throws IOException {
        List<String> inline = tokens(graph);
        if (solution == null) {
            return inline;
        }
        if (!inline.isEmpty()) {
            throw new IllegalArgumentException("Решение уже присутствует после рёбер в файле графа");
        }
        try (Scanner separate = new Scanner(solution, java.nio.charset.StandardCharsets.UTF_8)) {
            return tokens(separate);
        }
    }

    static void write(Path file, Path solution, int n, List<Edge> edges, String witness)
            throws IOException {
        if (solution != null && (file.toAbsolutePath().normalize().equals(solution.toAbsolutePath().normalize())
                || (Files.exists(file) && Files.exists(solution) && Files.isSameFile(file, solution)))) {
            throw new IllegalArgumentException("Файлы графа и решения должны различаться");
        }
        try (BufferedWriter output = Files.newBufferedWriter(file)) {
            output.write(n + " " + edges.size());
            output.newLine();
            for (Edge edge : edges) {
                output.write((edge.u() + 1) + " " + (edge.v() + 1));
                output.newLine();
            }
            if (solution == null) {
                output.write(witness);
                output.newLine();
            }
        }
        if (solution != null) {
            Files.writeString(solution, witness + System.lineSeparator());
        }
    }

    static void addRandomEdges(List<Edge> edges, List<Edge> available, int m, SecureRandom random) {
        int needed = m - edges.size();
        if (needed < 0 || needed > available.size()) {
            throw new IllegalArgumentException("Генератор допускает от " + edges.size() + " до "
                    + (edges.size() + available.size()) + " рёбер при данном n");
        }
        Collections.shuffle(available, random);
        edges.addAll(available.subList(0, needed));
    }
}
