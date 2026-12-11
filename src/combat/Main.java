package combat;

public class Main {
    public static void main(String[] args) {
        // Без аргументов запускается демонстрация ЛР 6, с аргументом lab5 — демонстрация ЛР 5.
        if (args.length > 0 && "lab5".equals(args[0])) {
            PolymorphismDemo.run();
        } else {
            StaticPolymorphismDemo.run();
        }
    }
}
