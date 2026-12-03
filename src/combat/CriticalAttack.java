package combat;

/** Реализация 2: критическая атака, двойной урон. */
public class CriticalAttack implements AttackStyle {
    @Override
    public int damage(Fighter attacker) {
        return attacker.getAttack() * 2;
    }

    @Override
    public String name() {
        return "critical";
    }
}
