import java.awt.BasicStroke;
import java.awt.Color;
import java.awt.Dimension;
import java.awt.Font;
import java.awt.Graphics;
import java.awt.Graphics2D;
import java.awt.RenderingHints;
import java.awt.event.MouseEvent;
import java.awt.geom.Ellipse2D;
import java.awt.geom.Line2D;
import java.util.List;
import javax.swing.JPanel;
import javax.swing.ToolTipManager;

final class GraphView extends JPanel {
    private static final long serialVersionUID = 1L;
    private static final Color[] PALETTE = {
            new Color(0xfdb6bf), new Color(0xb4d4fd), new Color(0xffe399)
    };
    private static final String[] NAMES = {"красный (R)", "синий (B)", "жёлтый (Y)"};
    private static final Color INK = new Color(0x243650);
    private static final Color EDGE = new Color(0xa6b7cd);
    private static final Color HIGHLIGHT = new Color(0x087f75);
    private static final Color ERROR = new Color(0xb2384b);

    record Model(int n, List<GraphFiles.Edge> edges, List<GraphFiles.Edge> highlighted,
                 int[] colors, String description, boolean accepted) {}

    private record Layout(double centerX, double centerY, double radius, double node, int count) {
        double angle(int i) {
            return -Math.PI / 2 + i * (2 * Math.PI / count);
        }

        double x(int index) {
            return centerX + radius * Math.cos(angle(index));
        }

        double y(int index) {
            return centerY + radius * Math.sin(angle(index));
        }
    }

    private transient Model model;

    GraphView() {
        setBackground(new Color(0xf8fbff));
        setPreferredSize(new Dimension(485, 490));
        ToolTipManager.sharedInstance().registerComponent(this);
    }

    void showGraph(Model model) {
        this.model = model;
        repaint();
    }

    private Layout layoutGraph() {
        int n = model.n();
        double diameter = Math.min(getWidth(), getHeight());
        double radius = n == 1 ? 0 : Math.max(0, diameter / 2 - 36);
        double spacing = n < 2 ? diameter : 2 * radius * Math.sin(Math.PI / n);
        double node = Math.max(2, Math.min(20, spacing * 0.39));
        return new Layout(getWidth() / 2.0, getHeight() / 2.0, radius, node, n);
    }

    @Override
    public String getToolTipText(MouseEvent event) {
        if (model == null) {
            return null;
        }
        Layout layout = layoutGraph();
        for (int i = 0; i < model.n(); i++) {
            double distance = Math.hypot(event.getX() - layout.x(i), event.getY() - layout.y(i));
            if (distance <= layout.node()) {
                int color = colorAt(i);
                return "Вершина " + (i + 1) + (hasColor(color) ? " · " + NAMES[color] : "");
            }
        }
        return null;
    }

    @Override
    protected void paintComponent(Graphics graphics) {
        super.paintComponent(graphics);
        Graphics2D g = (Graphics2D) graphics.create();
        try {
            g.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_ON);
            if (model == null) {
                g.setColor(INK);
                String prompt = "Откройте граф или загрузите пример";
                int width = g.getFontMetrics().stringWidth(prompt);
                g.drawString(prompt, (getWidth() - width) / 2, getHeight() / 2);
                return;
            }
            Layout layout = layoutGraph();
            float stroke = model.edges().size() > 2000 ? 0.5f : 1.4f;
            drawEdges(g, layout, model.edges(), EDGE, stroke);
            drawEdges(g, layout, model.highlighted(), model.accepted() ? HIGHLIGHT : ERROR, 3.3f);
            g.setFont(new Font(Font.SANS_SERIF, Font.BOLD, layout.node() < 13 ? 10 : 14));
            g.setStroke(new BasicStroke(layout.node() < 6 ? 0.7f : 1.5f));
            for (int i = 0; i < model.n(); i++) {
                drawVertex(g, layout, i);
            }
        } finally {
            g.dispose();
        }
    }

    private static void drawEdges(Graphics2D g, Layout layout, List<GraphFiles.Edge> edges,
                                  Color color, float width) {
        g.setColor(color);
        g.setStroke(new BasicStroke(width, BasicStroke.CAP_ROUND, BasicStroke.JOIN_ROUND));
        Line2D.Double line = new Line2D.Double();
        for (GraphFiles.Edge edge : edges) {
            line.setLine(layout.x(edge.u()), layout.y(edge.u()), layout.x(edge.v()), layout.y(edge.v()));
            g.draw(line);
        }
    }

    private void drawVertex(Graphics2D g, Layout layout, int index) {
        double x = layout.x(index), y = layout.y(index), node = layout.node();
        Ellipse2D circle = new Ellipse2D.Double(x - node, y - node, 2 * node, 2 * node);
        int color = colorAt(index);
        g.setColor(hasColor(color) ? PALETTE[color] : Color.WHITE);
        g.fill(circle);
        g.setColor(INK);
        g.draw(circle);
        if (node >= 8) {
            String label = Integer.toString(index + 1);
            int width = g.getFontMetrics().stringWidth(label);
            int baseline = g.getFontMetrics().getAscent() - g.getFontMetrics().getDescent();
            g.drawString(label, (float) x - width / 2f, (float) y + baseline / 2f);
        }
    }

    private int colorAt(int index) {
        return model.colors() == null ? -1 : model.colors()[index];
    }

    private static boolean hasColor(int code) {
        return code >= 0 && code < PALETTE.length;
    }
}
