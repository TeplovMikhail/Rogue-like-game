import java.io.Console;
import java.lang.foreign.Arena;
import java.lang.foreign.FunctionDescriptor;
import java.lang.foreign.Linker;
import java.lang.foreign.MemorySegment;
import java.lang.foreign.SymbolLookup;
import java.lang.foreign.ValueLayout;
import java.lang.invoke.MethodHandle;
import java.nio.charset.Charset;
import java.nio.charset.StandardCharsets;
import java.util.Locale;

public final class ConsoleStyle {
    private static final int STD_OUTPUT_HANDLE = -11;
    private static final int ENABLE_VIRTUAL_TERMINAL_PROCESSING = 0x0004;

    private static boolean colorEnabled;
    private static Charset outputCharset = StandardCharsets.UTF_8;
    private static boolean virtualTerminalReady;

    private ConsoleStyle() {
    }

    public static void initialize() {
        colorEnabled = false;
        outputCharset = StandardCharsets.UTF_8;
        virtualTerminalReady = false;

        boolean windows = isWindows();
        Console console = System.console();
        boolean terminal = console != null && console.isTerminal();

        if (windows && terminal) {
            configureWindowsConsole(console);
        }

        String noColor = System.getenv("NO_COLOR");
        if (noColor != null && !noColor.isEmpty()) {
            return;
        }

        String forceColor = System.getenv("ROGUELIKE_COLOR");
        if (forceColor != null && !forceColor.isEmpty() && forceColor.charAt(0) != '0') {
            colorEnabled = true;
            return;
        }

        if (!terminal) {
            return;
        }

        if (!windows) {
            colorEnabled = true;
            return;
        }

        if (virtualTerminalReady) {
            colorEnabled = true;
            return;
        }

        String wtSession = System.getenv("WT_SESSION");
        String termProgram = System.getenv("TERM_PROGRAM");
        if ((wtSession != null && !wtSession.isEmpty())
                || (termProgram != null && !termProgram.isEmpty())) {
            colorEnabled = true;
        }
    }

    public static Charset outputCharset() {
        return outputCharset;
    }

    private static boolean isWindows() {
        return System.getProperty("os.name", "").toLowerCase(Locale.ROOT).contains("win");
    }

    private static void configureWindowsConsole(Console console) {
        boolean codePageSet = false;
        try (Arena arena = Arena.ofConfined()) {
            Linker linker = Linker.nativeLinker();
            SymbolLookup kernel32 = SymbolLookup.libraryLookup("kernel32", arena);

            MethodHandle setOutputCodePage = linker.downcallHandle(
                    kernel32.find("SetConsoleOutputCP").orElseThrow(),
                    FunctionDescriptor.of(ValueLayout.JAVA_INT, ValueLayout.JAVA_INT));
            MethodHandle setInputCodePage = linker.downcallHandle(
                    kernel32.find("SetConsoleCP").orElseThrow(),
                    FunctionDescriptor.of(ValueLayout.JAVA_INT, ValueLayout.JAVA_INT));
            codePageSet = (int) setOutputCodePage.invoke(65001) != 0;
            if (codePageSet) {
                setInputCodePage.invoke(65001);
            } else {
                outputCharset = console.charset();
            }

            MethodHandle getStdHandle = linker.downcallHandle(
                    kernel32.find("GetStdHandle").orElseThrow(),
                    FunctionDescriptor.of(ValueLayout.ADDRESS, ValueLayout.JAVA_INT));
            MethodHandle getConsoleMode = linker.downcallHandle(
                    kernel32.find("GetConsoleMode").orElseThrow(),
                    FunctionDescriptor.of(ValueLayout.JAVA_INT, ValueLayout.ADDRESS, ValueLayout.ADDRESS));
            MethodHandle setConsoleMode = linker.downcallHandle(
                    kernel32.find("SetConsoleMode").orElseThrow(),
                    FunctionDescriptor.of(ValueLayout.JAVA_INT, ValueLayout.ADDRESS, ValueLayout.JAVA_INT));

            MemorySegment handle = (MemorySegment) getStdHandle.invoke(STD_OUTPUT_HANDLE);
            if (handle.address() == 0L || handle.address() == -1L) {
                return;
            }
            MemorySegment modePointer = arena.allocate(ValueLayout.JAVA_INT);
            if ((int) getConsoleMode.invoke(handle, modePointer) == 0) {
                return;
            }
            int mode = modePointer.get(ValueLayout.JAVA_INT, 0L);
            virtualTerminalReady = (int) setConsoleMode.invoke(handle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0;
        } catch (Throwable error) {
            if (!codePageSet && console != null) {
                outputCharset = console.charset();
            }
            virtualTerminalReady = false;
        }
    }

    public static boolean enabled() {
        return colorEnabled;
    }

    public static String reset() {
        return colorEnabled ? "\u001b[0m" : "";
    }

    public static String bold() {
        return colorEnabled ? "\u001b[1m" : "";
    }

    public static String dim() {
        return colorEnabled ? "\u001b[2m" : "";
    }

    public static String gray() {
        return colorEnabled ? "\u001b[90m" : "";
    }

    public static String red() {
        return colorEnabled ? "\u001b[91m" : "";
    }

    public static String green() {
        return colorEnabled ? "\u001b[92m" : "";
    }

    public static String yellow() {
        return colorEnabled ? "\u001b[93m" : "";
    }

    public static String blue() {
        return colorEnabled ? "\u001b[94m" : "";
    }

    public static String magenta() {
        return colorEnabled ? "\u001b[95m" : "";
    }

    public static String cyan() {
        return colorEnabled ? "\u001b[96m" : "";
    }

    public static String white() {
        return colorEnabled ? "\u001b[97m" : "";
    }

    public static String border() {
        return colorEnabled ? "\u001b[36m" : "";
    }

    public static String paint(String text, String color) {
        return paint(text, color, false);
    }

    public static String paint(String text, String color, boolean boldText) {
        if (!colorEnabled) {
            return text;
        }
        StringBuilder out = new StringBuilder(text.length() + 16);
        if (boldText) {
            out.append("\u001b[1m");
        }
        out.append(color).append(text).append("\u001b[0m");
        return out.toString();
    }
}
