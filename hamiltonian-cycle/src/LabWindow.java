import java.awt.BorderLayout;
import java.awt.Color;
import java.awt.Dimension;
import java.awt.FlowLayout;
import java.awt.Font;
import java.awt.GridLayout;
import java.io.IOException;
import java.io.InputStream;
import java.io.PrintWriter;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.StandardCopyOption;
import java.security.SecureRandom;
import java.util.Scanner;
import java.util.concurrent.CancellationException;
import java.util.concurrent.ExecutionException;
import java.util.concurrent.atomic.AtomicBoolean;
import java.util.concurrent.atomic.AtomicReference;
import javax.swing.BorderFactory;
import javax.swing.JButton;
import javax.swing.JCheckBox;
import javax.swing.JComboBox;
import javax.swing.JFileChooser;
import javax.swing.JFrame;
import javax.swing.JLabel;
import javax.swing.JOptionPane;
import javax.swing.JPanel;
import javax.swing.JScrollPane;
import javax.swing.JSpinner;
import javax.swing.JSplitPane;
import javax.swing.JTextArea;
import javax.swing.JTextField;
import javax.swing.SpinnerNumberModel;
import javax.swing.SwingUtilities;
import javax.swing.SwingWorker;
import javax.swing.Timer;
import javax.swing.UIManager;
import javax.swing.filechooser.FileNameExtensionFilter;

final class LabWindow {
    private static final Color SURFACE = new Color(0xf1f5fb);
    private static final Color INK = new Color(0x243650);
    private static final Color MUTED = new Color(0x4d637d);

    private final JFrame window = new JFrame(Main.TITLE);
    private final GraphView graph = new GraphView();
    private final JLabel source = new JLabel("Граф не загружен");
    private final JLabel caption = new JLabel("Граф");
    private final JLabel status = new JLabel(" ");
    private final JTextArea journal = new JTextArea();
    private final JScrollPane logScroll = new JScrollPane(journal);
    private final JLabel logNote = new JLabel(" ");
    private final JComboBox<String> view = new JComboBox<>(new String[]{"Исходный граф", "Последний раунд"});
    private final JCheckBox alice = new JCheckBox("Данные Алисы", true);
    private final JSpinner parameter = new JSpinner(
            new SpinnerNumberModel(Main.DEFAULT_PARAMETER, 1, Integer.MAX_VALUE, 1));
    private final JButton open = new JButton("Открыть граф…");
    private final JButton openSeparate = new JButton("Граф и решение…");
    private final JButton example = new JButton("Пример");
    private final JButton generate = new JButton("Генератор…");
    private final JButton run = new JButton("Начать проверку");
    private final JButton stop = new JButton("Остановить");
    private final JButton save = new JButton("Сохранить журнал…");
    private final JFileChooser files = new JFileChooser();
    private final AtomicBoolean stopRequested = new AtomicBoolean();
    private final AtomicReference<GraphView.Model> pendingRound = new AtomicReference<>();
    private final Timer refresh = new Timer(120, event -> updateRunView());

    private Main.Input input;
    private GraphView.Model lastRound;
    private ProtocolLog log;
    private boolean running;
    private boolean truncated;

    static void launch() {
        SwingUtilities.invokeLater(() -> {
            try {
                UIManager.setLookAndFeel("javax.swing.plaf.nimbus.NimbusLookAndFeel");
            } catch (ReflectiveOperationException | javax.swing.UnsupportedLookAndFeelException ignored) {
                // На этой платформе сохраняется стандартный вид Swing.
            }
            LabWindow app = new LabWindow();
            app.loadExample();
            app.window.setVisible(true);
        });
    }

    private LabWindow() {
        window.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        window.setMinimumSize(new Dimension(825, 530));
        files.setFileFilter(new FileNameExtensionFilter("Текстовые файлы (*.txt)", "txt"));

        JPanel content = new JPanel(new BorderLayout(0, 12));
        content.setBackground(SURFACE);
        content.setBorder(BorderFactory.createEmptyBorder(15, 17, 12, 17));

        JPanel header = new JPanel(new BorderLayout(0, 8));
        header.setOpaque(false);
        JLabel title = new JLabel(Main.TITLE);
        title.setForeground(INK);
        title.setFont(title.getFont().deriveFont(Font.BOLD, 26f));
        header.add(title, BorderLayout.NORTH);
        header.add(buildControls(), BorderLayout.CENTER);
        source.setForeground(MUTED);
        header.add(source, BorderLayout.SOUTH);
        content.add(header, BorderLayout.NORTH);

        JPanel canvas = new JPanel(new BorderLayout(0, 6));
        canvas.setBackground(Color.WHITE);
        canvas.setBorder(BorderFactory.createEmptyBorder(7, 9, 8, 9));
        JPanel options = new JPanel(new FlowLayout(FlowLayout.LEADING, 5, 0));
        options.setOpaque(false);
        options.add(view);
        canvas.add(options, BorderLayout.NORTH);
        canvas.add(graph, BorderLayout.CENTER);
        caption.setForeground(INK);
        canvas.add(caption, BorderLayout.SOUTH);

        JPanel logPanel = new JPanel(new BorderLayout(0, 6));
        logPanel.setBackground(Color.WHITE);
        logPanel.setBorder(BorderFactory.createEmptyBorder(7, 9, 8, 9));
        JPanel logHeader = new JPanel(new BorderLayout(8, 0));
        logHeader.setOpaque(false);
        JLabel heading = new JLabel("Вычисления протокола");
        heading.setForeground(INK);
        heading.setFont(heading.getFont().deriveFont(Font.BOLD, 15f));
        logHeader.add(heading, BorderLayout.WEST);
        logHeader.add(save, BorderLayout.EAST);
        logPanel.add(logHeader, BorderLayout.NORTH);
        journal.setEditable(false);
        journal.setFont(new Font(Font.MONOSPACED, Font.PLAIN, 13));
        journal.setForeground(INK);
        journal.setBackground(new Color(0xf8fbff));
        journal.setLineWrap(true);
        journal.setWrapStyleWord(true);
        journal.setMargin(new java.awt.Insets(8, 10, 8, 10));
        logPanel.add(logScroll, BorderLayout.CENTER);
        logNote.setForeground(MUTED);
        logPanel.add(logNote, BorderLayout.SOUTH);

        JSplitPane split = new JSplitPane(JSplitPane.HORIZONTAL_SPLIT, canvas, logPanel);
        split.setResizeWeight(0.43);
        split.setContinuousLayout(false);
        split.setBorder(null);
        content.add(split, BorderLayout.CENTER);
        status.setForeground(INK);
        content.add(status, BorderLayout.SOUTH);
        window.setContentPane(content);
        window.setSize(1220, 755);
        window.setLocationRelativeTo(null);
        SwingUtilities.invokeLater(() -> split.setDividerLocation(0.43));

        open.addActionListener(event -> openGraph(false));
        openSeparate.addActionListener(event -> openGraph(true));
        example.addActionListener(event -> loadExample());
        generate.addActionListener(event -> generateGraph());
        view.addActionListener(event -> showSelected());
        alice.addActionListener(event -> {
            clearRun();
            showSelected();
        });
        run.addActionListener(event -> start());
        stop.addActionListener(event -> {
            stopRequested.set(true);
            stop.setEnabled(false);
            status.setText("Остановка проверки…");
        });
        save.addActionListener(event -> saveLog());
        setRunning(false);
    }

    private JPanel buildControls() {
        JPanel controls = new JPanel(new GridLayout(2, 1, 0, 3));
        controls.setOpaque(false);
        JPanel inputs = new JPanel(new FlowLayout(FlowLayout.LEADING, 6, 0));
        inputs.setOpaque(false);
        inputs.add(open);
        inputs.add(openSeparate);
        inputs.add(example);
        inputs.add(generate);
        controls.add(inputs);

        JPanel actions = new JPanel(new FlowLayout(FlowLayout.LEADING, 6, 0));
        actions.setOpaque(false);
        JLabel number = new JLabel(Main.PARAMETER);
        number.setLabelFor(parameter);
        actions.add(number);
        parameter.setPreferredSize(new Dimension(90, 29));
        actions.add(parameter);
        alice.setOpaque(false);
        alice.setToolTipText("Показать исходное решение и закрытые вычисления в учебном журнале");
        actions.add(alice);
        actions.add(run);
        actions.add(stop);
        controls.add(actions);
        return controls;
    }

    private void showSelected() {
        GraphView.Model model = view.getSelectedIndex() == 1 && lastRound != null
                ? lastRound : input == null ? null : Main.initialView(input, alice.isSelected());
        graph.showGraph(model);
        caption.setText(model == null ? "Граф" : model.description());
    }

    private void showInput(Main.Input next, String name) {
        clearRun();
        input = next;
        source.setText(name + "   ·   " + input.graph().n() + " вершин, " + input.graph().edges().size() + " рёбер");
        source.setToolTipText(source.getText());
        status.setText("Граф готов к проверке.");
        showSelected();
        setRunning(false);
    }

    private void clearRun() {
        lastRound = null;
        pendingRound.set(null);
        view.setSelectedIndex(0);
        journal.setText("");
        truncated = false;
        logNote.setText(" ");
        if (log != null) {
            try {
                Files.deleteIfExists(log.file());
            } catch (IOException ignored) {
                // Временный файл также удаляется при штатном завершении JVM.
            }
        }
        log = null;
        save.setEnabled(false);
        if (input != null) {
            status.setText("Граф готов к проверке.");
        }
    }

    private void loadExample() {
        try (InputStream resource = Main.class.getResourceAsStream("/examples/graph.txt")) {
            if (resource != null) {
                try (Scanner scanner = new Scanner(resource, StandardCharsets.UTF_8)) {
                    showInput(Main.read(scanner, null), "Пример из лекции");
                }
            } else {
                loadFile(Path.of("examples/graph.txt"), null);
            }
        } catch (IOException | IllegalArgumentException e) {
            showError(e.getMessage());
        }
    }

    private void openGraph(boolean separate) {
        Path path = chooseOpen("Выберите файл графа");
        if (path == null) {
            return;
        }
        Path solution = separate ? chooseOpen("Выберите файл с решением") : null;
        if (separate && solution == null) {
            return;
        }
        try {
            loadFile(path, solution);
        } catch (IOException | IllegalArgumentException e) {
            showError(e.getMessage());
        }
    }

    private Path chooseOpen(String title) {
        files.setDialogTitle(title);
        return files.showOpenDialog(window) == JFileChooser.APPROVE_OPTION
                ? files.getSelectedFile().toPath() : null;
    }

    private Path chooseSave(String title, String name) {
        files.setDialogTitle(title);
        files.setSelectedFile(files.getCurrentDirectory().toPath().resolve(name).toFile());
        if (files.showSaveDialog(window) != JFileChooser.APPROVE_OPTION) {
            return null;
        }
        Path path = files.getSelectedFile().toPath();
        if (Files.exists(path) && JOptionPane.showConfirmDialog(window,
                "Заменить файл «" + path.getFileName() + "»?", title, JOptionPane.YES_NO_OPTION)
                != JOptionPane.YES_OPTION) {
            return null;
        }
        return path;
    }

    private void loadFile(Path path, Path solution) throws IOException {
        try (Scanner scanner = new Scanner(path, StandardCharsets.UTF_8)) {
            String name = path.getFileName().toString();
            if (solution != null) {
                name += " + " + solution.getFileName();
            }
            showInput(Main.read(scanner, solution), name);
        }
    }

    private void generateGraph() {
        JTextField vertices = new JTextField("8");
        JTextField edges = new JTextField("12");
        JPanel fields = new JPanel(new GridLayout(0, 2, 8, 8));
        fields.add(new JLabel("Вершины n"));
        fields.add(vertices);
        fields.add(new JLabel("Рёбра m"));
        fields.add(edges);
        if (JOptionPane.showConfirmDialog(window, fields, "Генератор графов",
                JOptionPane.OK_CANCEL_OPTION, JOptionPane.PLAIN_MESSAGE) != JOptionPane.OK_OPTION) {
            return;
        }
        try {
            int n = GraphFiles.number(vertices.getText().strip());
            int m = GraphFiles.number(edges.getText().strip());
            GraphFiles.checkSize(n, m);
            Path path = chooseSave("Сохранить граф с решением", "graph.txt");
            if (path != null) {
                Main.generate(path, n, m, null, new SecureRandom());
                loadFile(path, null);
                status.setText("Сгенерирован граф с готовым решением.");
            }
        } catch (IOException | IllegalArgumentException e) {
            showError(e.getMessage());
        }
    }

    private void start() {
        try {
            parameter.commitEdit();
            clearRun();
            log = new ProtocolLog();
        } catch (IOException | java.text.ParseException e) {
            showError(e.getMessage());
            return;
        }
        Main.Input selected = input;
        boolean local = alice.isSelected();
        int value = ((Number) parameter.getValue()).intValue();
        ProtocolLog selectedLog = log;
        stopRequested.set(false);
        view.setSelectedIndex(1);
        setRunning(true);
        status.setText("Выполняется проверка…");
        refresh.start();

        new SwingWorker<Boolean, Void>() {
            @Override
            protected Boolean doInBackground() {
                try (PrintWriter output = new PrintWriter(selectedLog)) {
                    try {
                        return Main.prove(selected, value, local, new SecureRandom(),
                                output, pendingRound::set, LabWindow.this::checkStop);
                    } catch (CancellationException e) {
                        output.println("Выполнение остановлено пользователем.");
                        return null;
                    }
                }
            }

            @Override
            protected void done() {
                refresh.stop();
                updateRunView();
                setRunning(false);
                try {
                    Boolean accepted = get();
                    status.setText(accepted == null ? "Проверка остановлена."
                            : accepted ? "Доказательство принято." : "Доказательство отклонено.");
                } catch (ExecutionException e) {
                    status.setText("Ошибка при выполнении проверки.");
                    showError(e.getCause().getMessage());
                } catch (InterruptedException e) {
                    Thread.currentThread().interrupt();
                    status.setText("Проверка прервана.");
                }
            }
        }.execute();
    }

    private void checkStop() {
        if (stopRequested.get()) {
            throw new CancellationException();
        }
    }

    private void updateRunView() {
        String text = log.takePending();
        if (!text.isEmpty()) {
            var bar = logScroll.getVerticalScrollBar();
            boolean follow = bar.getValue() + bar.getVisibleAmount() >= bar.getMaximum() - 3;
            journal.append(text);
            int excess = journal.getDocument().getLength() - ProtocolLog.WINDOW_LIMIT;
            if (excess > 0) {
                journal.replaceRange("", 0, excess);
                truncated = true;
            }
            if (follow) {
                journal.setCaretPosition(journal.getDocument().getLength());
            }
            if (truncated || text.length() >= ProtocolLog.WINDOW_LIMIT) {
                logNote.setText("В окне конец журнала. Полный текст можно сохранить в файл.");
            }
        }
        GraphView.Model next = pendingRound.getAndSet(null);
        if (next != null) {
            lastRound = next;
            if (view.getSelectedIndex() == 1) {
                showSelected();
            }
        }
    }

    private void setRunning(boolean busy) {
        running = busy;
        open.setEnabled(!busy);
        openSeparate.setEnabled(!busy);
        example.setEnabled(!busy);
        generate.setEnabled(!busy);
        alice.setEnabled(!busy);
        parameter.setEnabled(!busy);
        run.setEnabled(input != null && !busy);
        stop.setEnabled(busy);
        save.setEnabled(log != null && !busy);
    }

    private void saveLog() {
        if (running || log == null) {
            return;
        }
        Path path = chooseSave("Сохранить полный журнал", "protocol.txt");
        if (path != null) {
            try {
                Files.copy(log.file(), path, StandardCopyOption.REPLACE_EXISTING);
                status.setText("Журнал сохранён в «" + path.getFileName() + "».");
            } catch (IOException e) {
                showError(e.getMessage());
            }
        }
    }

    private void showError(String message) {
        JOptionPane.showMessageDialog(window, message, "Ошибка", JOptionPane.ERROR_MESSAGE);
    }
}
