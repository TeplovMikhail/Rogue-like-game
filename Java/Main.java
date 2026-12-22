import java.io.FileDescriptor;
import java.io.FileOutputStream;
import java.io.PrintStream;

public final class Main {
    private Main() {
    }

    private static long parseSeed(String text) {
        if (text == null || text.isEmpty()) {
            return 0L;
        }
        long value = 0L;
        for (int i = 0; i < text.length(); ++i) {
            char c = text.charAt(i);
            if (c < '0' || c > '9') {
                return 0L;
            }
            value = value * 10L + (c - '0');
            if (value > 0xFFFFFFFFL) {
                return 0L;
            }
        }
        return value;
    }

    public static void main(String[] args) {
        ConsoleStyle.initialize();
        System.setOut(new PrintStream(new FileOutputStream(FileDescriptor.out), true, ConsoleStyle.outputCharset()));

        long seed = 0L;
        for (int i = 0; i < args.length; ++i) {
            if (args[i].equals("--seed") && i + 1 < args.length) {
                seed = parseSeed(args[++i]);
            }
        }

        Game game = new Game(seed);
        game.run();
    }
}
