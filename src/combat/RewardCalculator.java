package combat;

import java.util.function.Function;

/**
 * Правило награды за победу: одна функция «побеждённый боец → золото».
 * В ЛР 5 поведение задавалось объектом — наследником интерфейса {@link AttackStyle}.
 * Если поведение — одна функция, её хранят в поле типа Function и задают лямбдой.
 */
public class RewardCalculator {
    /** Хранит всё, что можно вызвать с Fighter и получить Gold: лямбду, ссылку на метод, объект. */
    private Function<Fighter, Gold> rule;

    /** Правило задаётся лямбдой при создании. */
    public RewardCalculator(Function<Fighter, Gold> rule) {
        if (rule == null) {
            // Пустое правило — ошибка программирования, как пустой стиль атаки у бойца.
            throw new IllegalArgumentException("reward rule must not be null");
        }
        this.rule = rule;
    }

    /** Динамическое конфигурирование: замена правила другой лямбдой во время работы. */
    public void setRule(Function<Fighter, Gold> rule) {
        if (rule == null) {
            throw new IllegalArgumentException("reward rule must not be null");
        }
        this.rule = rule;
    }

    /** Считает награду за победу над бойцом defeated по текущему правилу. */
    public Gold rewardFor(Fighter defeated) {
        // Вызов хранимой функции: какая лямбда внутри — класс не знает.
        return rule.apply(defeated);
    }
}
