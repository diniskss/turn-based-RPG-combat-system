package combat;

import java.lang.ref.Cleaner;
import java.util.ArrayList;
import java.util.List;

public class Fighter{
    private static final Cleaner CLEANER = Cleaner.create();

    // Параметры бойца по умолчанию, если оружие и броня не заданы.
    private static final int DEFAULT_ATTACK = 10;
    private static final int DEFAULT_DEFENSE = 5;

    // Объект поведения: стиль атаки. Боец не знает, какая реализация подставлена,
    // — поведение меняется подменой объекта (конфигурирование).
    private AttackStyle attackStyle = new NormalAttack();   // статическое конфигурирование по умолчанию

    private final int id;
    private int health;
    private int maxHealth;
    private int mana;
    private int maxMana;
    private int actionPoints;
    private int attack;
    private int defense;
    private final List<Spell> spells = new ArrayList<>();

    public Fighter(int id, int health, int mana, int actionPoints){
        this(id, health, mana, actionPoints, DEFAULT_ATTACK, DEFAULT_DEFENSE);   // this(...) — другой конструктор этого же класса
    }

    public Fighter(int id, int health, int mana, int actionPoints, int attack, int defense){
        this.id = id;
        this.health = health;
        this.maxHealth = health;
        this.mana = mana;
        this.maxMana = mana;
        this.actionPoints = actionPoints;
        this.attack = attack;
        this.defense = defense;
        System.out.println("[Fighter] Created fighter ID: " + id);
        CLEANER.register(this, new CleanupAction(id));
    }

    private static class CleanupAction implements Runnable {
        private final int id;
        CleanupAction(int id) { this.id = id; }
        @Override
        public void run() {
            System.out.println("[GC] Fighter ID: " + id + " collected by garbage collector");
        }
    }

    public int getId() { return id; }
    public int getHealth() { return health; }
    public int getMana() { return mana; }
    public int getActionPoints() { return actionPoints; }
    public int getSpellCount() { return spells.size(); }
    public int getAttack() { return attack; }
    public int getDefense() { return defense; }

    /** Динамическое конфигурирование: подмена объекта поведения во время работы. */
    public void setAttackStyle(AttackStyle newStyle) {
        if (newStyle == null) {
            // Ошибка программирования, а не правил предметной области.
            throw new IllegalArgumentException("attack style must not be null");
        }
        System.out.println("[Fighter] ID: " + id + " attack style: '" + attackStyle.name()
                + "' -> '" + newStyle.name() + "'");
        attackStyle = newStyle;
    }

    public String getAttackStyleName() { return attackStyle.name(); }

    /** Атака другого бойца: урон считает объект поведения. */
    public void attack(Fighter target) {
        int damage = attackStyle.damage(this);
        System.out.println("[Fighter] ID: " + id + " attacks fighter " + target.getId()
                + " with '" + attackStyle.name() + "' style: " + damage + " damage");
        target.takeDamage(damage);
    }
    public void setMaxHealth(int newMax) {
    if (newMax <= 0) {
        System.out.println("[Fighter Error] ID: " + id + " max HP must be positive");
        return;
    }
    maxHealth = newMax;
    health = Math.min(health, maxHealth);   // текущее HP не выше нового максимума
}

    public void takeDamage(int amount) {
        // Правило: величина урона должна быть положительной.
        if (amount <= 0) {
            throw new InvalidAmountException(amount);
        }
        int old = health;
        health = Math.max(0, health - amount);   // правило: HP не ниже 0
        System.out.println("[Fighter] ID: " + id + " took " + amount + " damage. HP: " + old + " -> " + health);
    }

    public void restoreHealth(int amount) {
        // Правило: количество не бывает отрицательным, иначе «лечение» наносило бы урон.
        if (amount < 0) {
            throw new InvalidAmountException(amount);
        }
        int old = health;
        if((health + amount) > maxHealth){
            health = maxHealth;
        }
        else{
            health += amount;
        }
        System.out.println("[Fighter] ID: " + id + " took " + amount + " health. HP: " + old + " -> " + health);
    }

    public void restoreMana(int amount){
        // Правило: количество не бывает отрицательным.
        if (amount < 0) {
            throw new InvalidAmountException(amount);
        }
        int old = mana;
        if((mana + amount) > maxMana){
            mana = maxMana;
        }
        else{
            mana += amount;
        }
        System.out.println("[Fighter] ID: " + id + " took " + amount + " mana. Mana: " + old + " -> " + mana);
    }

    /** Применение к бойцу оружия и брони. Правила: предмет повышает параметр, а не снижает. */
    public void increaseAttack(int bonus){
        if (bonus <= 0) {
            throw new InvalidAmountException(bonus);
        }
        int old = attack;
        attack += bonus;
        System.out.println("[Fighter] ID: " + id + " attack: " + old + " -> " + attack);
    }

    public void increaseDefense(int bonus){
        if (bonus <= 0) {
            throw new InvalidAmountException(bonus);
        }
        int old = defense;
        defense += bonus;
        System.out.println("[Fighter] ID: " + id + " defense: " + old + " -> " + defense);
    }

    public void learnSpell(String name, int cost) {
        spells.add(new Spell(name, cost));
    }

    public void castSpell(int index) {
        if (index < 0 || index >= spells.size()) {
            System.out.println("[Fighter Error] ID: " + id + " has no spell #" + index);
            return;
        }
        Spell spell = spells.get(index);
        int cost = spell.getManaCost();
        // Правило: стоимость заклинания не может превышать текущий запас маны.
        // Раньше метод возвращал false, теперь сообщает об ошибке исключением.
        if (mana < cost) {
            throw new NotEnoughManaException(cost, mana);
        }
        mana -= cost;
        spell.use();
        System.out.println("[Fighter] ID: " + id + " successfully cast spell. Remaining mana: " + mana);
    }
    @Override
    public String toString() {
        return "Fighter{id=" + id + ", hp=" + health + "/" + maxHealth + ", mana=" + mana + "/" + maxMana + ", spells=" + spells + "}";
    }
}