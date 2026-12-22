package combat;

/**
 * Эффект (бафф/дебафф): временное состояние, модифицирующее параметры бойца.
 * В BaseItem хранится как ссылка: это вложенный объект, на котором видна разница
 * между поверхностной и глубокой копией предмета.
 */
public class Effect {
    private final String name;
    private int duration;

    // Изменение атаки бойца на время действия: меньше нуля — дебафф, больше — бафф.
    private final int attackModifier;

    public Effect(String name, int duration) {
        this(name, duration, 0);                // this(...) — другой конструктор этого же класса
    }

    public Effect(String name, int duration, int attackModifier) {
        this.name = name;
        this.duration = Math.max(0, duration);   // правило: длительность эффекта не бывает отрицательной
        this.attackModifier = attackModifier;
    }

    /** Конструктор копирования: создаёт независимый экземпляр эффекта. */
    public Effect(Effect other) {
        this(other.name, other.duration, other.attackModifier);
    }

    public String getName() {
        return name;
    }

    public int getDuration() {
        return duration;
    }

    public int getAttackModifier() {
        return attackModifier;
    }

    // Правило: длительность эффекта не бывает отрицательной
    public void setDuration(int duration) {
        this.duration = Math.max(0, duration);
    }

    /** Описание эффекта одной строкой. */
    public String describe() {
        String text = name + " (" + duration + " rounds";
        if (attackModifier != 0) {
            text += ", attack " + attackModifier;
        }
        return text + ")";
    }

    // Сравнение по содержимому: равные объекты обязаны иметь одинаковый хеш
    @Override
    public boolean equals(Object o) {
        if (this == o) {
            return true;
        }
        if (o == null || getClass() != o.getClass()) {
            return false;
        }
        Effect effect = (Effect) o;
        return duration == effect.duration && attackModifier == effect.attackModifier && name.equals(effect.name);
    }

    @Override
    public int hashCode() {
        return java.util.Objects.hash(name, duration, attackModifier);
    }
}
