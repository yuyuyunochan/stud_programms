import java.io.BufferedWriter;
import java.io.IOException;
import java.io.UncheckedIOException;
import java.io.Writer;
import java.nio.file.Files;
import java.nio.file.Path;

final class ProtocolLog extends Writer {
    static final int WINDOW_LIMIT = 180_000;

    private final Path file;
    private final BufferedWriter fullLog;
    private final StringBuilder pending = new StringBuilder();

    ProtocolLog() throws IOException {
        file = Files.createTempFile("graph-protocol-", ".txt");
        file.toFile().deleteOnExit();
        fullLog = Files.newBufferedWriter(file);
    }

    Path file() {
        return file;
    }

    synchronized String takePending() {
        String text = pending.toString();
        pending.setLength(0);
        return text;
    }

    @Override
    public void write(char[] chars, int offset, int length) {
        try {
            fullLog.write(chars, offset, length);
        } catch (IOException e) {
            throw new UncheckedIOException(e);
        }
        synchronized (this) {
            int from = Math.max(0, length - WINDOW_LIMIT);
            pending.append(chars, offset + from, length - from);
            if (pending.length() > WINDOW_LIMIT) {
                pending.delete(0, pending.length() - WINDOW_LIMIT);
            }
        }
    }

    @Override
    public void flush() {
        try {
            fullLog.flush();
        } catch (IOException e) {
            throw new UncheckedIOException(e);
        }
    }

    @Override
    public void close() {
        try {
            fullLog.close();
        } catch (IOException e) {
            throw new UncheckedIOException(e);
        }
    }
}
