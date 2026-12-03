package combat;

/** Реализация 1: обычная атака, урон равен атаке бойца. */
public class NormalAttack implements AttackStyle {
    @Override
    public int damage(Fighter attacker) {
        return attacker.getAttack();
    }

    @Override
    public String name() {
        return "normal";
    }
}
