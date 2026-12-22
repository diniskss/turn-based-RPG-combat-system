package combat;

import java.util.ArrayList;
import java.util.List;

/**
 * Боец: участник боя (союзник или противник) с характеристиками и состоянием.
 * Сам следит за своими ресурсами и не даёт нарушить правила:
 *   1) поверженный боец (здоровье = 0) не действует и не получает очков действия;
 *   2) здоровье и мана не отрицательны и не выше максимума;
 *   6) за раунд тратится не больше очков действия, чем начислено.
 */
public class Fighter {
    private final int id;
    private int health;
    private final int maxHealth;
    private int mana;
    private final int maxMana;
    private int actionPoints;
    private int attack;
    private int defense;

    // Композиция: заклинание принадлежит бойцу и живёт ровно столько же.
    private final Spell spell;

    // Объект поведения: стиль атаки. Боец не знает, какая реализация подставлена,
    // — поведение меняется подменой объекта (конфигурирование).
    private AttackStyle attackStyle = new NormalAttack();

    // Эффекты, наложенные на бойца (заклинаниями).
    private final List<Effect> effects = new ArrayList<>();

    // Слоты экипировки (правило 3: в слоте ровно один предмет).
    // Предмет остаётся в инвентаре свиты, боец хранит на него только ссылку.
    private BaseItem weapon;
    private BaseItem armor;

    public Fighter(int id, int health, int mana, int attack, int defense,
                   String spellName, int spellCost, int spellDamage) {
        this(id, health, mana, attack, defense, spellName, spellCost, spellDamage, null);
    }

    public Fighter(int id, int health, int mana, int attack, int defense,
                   String spellName, int spellCost, int spellDamage, Effect spellEffect) {
        // Проверки данных бойца: боец с нулевым здоровьем не может вступить в бой.
        if (health <= 0 || mana < 0 || attack < 0 || defense < 0) {
            throw new IllegalArgumentException("fighter " + id + ": invalid characteristics");
        }
        this.id = id;
        this.health = health;
        this.maxHealth = health;
        this.mana = mana;
        this.maxMana = mana;
        this.attack = attack;
        this.defense = defense;
        this.actionPoints = 0;                  // очки действия начисляются в начале раунда
        this.spell = new Spell(spellName, spellCost, spellDamage, spellEffect);
    }

    public int getId() {
        return id;
    }

    public int getHealth() {
        return health;
    }

    public int getMaxHealth() {
        return maxHealth;
    }

    public int getMana() {
        return mana;
    }

    public int getMaxMana() {
        return maxMana;
    }

    public int getActionPoints() {
        return actionPoints;
    }

    // Атака с учётом наложенных эффектов: базовая атака плюс модификаторы эффектов,
    // но не меньше нуля. Stream: mapToInt берёт у каждого эффекта модификатор, sum складывает.
    public int getAttack() {
        int modifier = effects.stream().mapToInt(Effect::getAttackModifier).sum();
        return Math.max(0, attack + modifier);
    }

    public int getDefense() {
        return defense;
    }

    public Spell getSpell() {
        return spell;
    }

    public List<Effect> getEffects() {
        return List.copyOf(effects);
    }

    // Правило 1: боец повержен, когда здоровье равно нулю.
    public boolean isDefeated() {
        return health <= 0;
    }

    /** Динамическое конфигурирование: подмена объекта поведения во время работы. */
    public void setAttackStyle(AttackStyle newStyle) {
        if (newStyle == null) {
            // Ошибка программирования, а не правил предметной области.
            throw new IllegalArgumentException("attack style must not be null");
        }
        System.out.println("  fighter " + id + " changes attack style: '" + attackStyle.name()
                + "' -> '" + newStyle.name() + "'");
        attackStyle = newStyle;
    }

    // Начало раунда: длительность эффектов уменьшается на один раунд,
    // закончившиеся эффекты снимаются.
    public void beginRound() {
        effects.forEach(effect -> effect.setDuration(effect.getDuration() - 1));

        // Названия закончившихся эффектов — до удаления (filter отбирает их потоком).
        effects.stream()
                .filter(effect -> effect.getDuration() == 0)
                .map(Effect::getName)
                .forEach(name -> System.out.println("  effect '" + name + "' on fighter " + id + " has expired"));
        effects.removeIf(effect -> effect.getDuration() == 0);
    }

    // Начисление очков действия на раунд. Поверженному бойцу очки не начисляются.
    // Возвращает, начислено ли очко (false — боец повержен).
    public boolean grantActionPoints(int amount) {
        if (amount <= 0) {
            throw new InvalidAmountException(amount);
        }
        // Правило 1: поверженный боец не получает очков действия.
        if (isDefeated()) {
            return false;
        }
        actionPoints += amount;
        return true;
    }

    // Включаемый шаг любого действия: списать одно очко действия.
    // Правило 6: если очков нет — NoActionPointsException, действие отклоняется.
    public void spendActionPoint() {
        if (actionPoints <= 0) {
            throw new NoActionPointsException(id);
        }
        actionPoints--;
    }

    // Базовая атака: урон считает объект поведения, защита цели уменьшает урон до минимума в 1.
    public void attack(Fighter target) {
        int rawDamage = attackStyle.damage(this);
        int damage = Math.max(1, rawDamage - target.getDefense());

        System.out.println("  fighter " + id + " attacks fighter " + target.getId()
                + " with '" + attackStyle.name() + "' style: " + rawDamage + " - "
                + target.getDefense() + " defense = " + damage + " damage");
        target.takeDamage(damage);
    }

    // Получение урона. Здоровье не становится меньше нуля;
    // при нуле боец повержен и теряет очки действия.
    public void takeDamage(int amount) {
        if (amount <= 0) {
            throw new InvalidAmountException(amount);
        }
        int old = health;
        health = Math.max(0, health - amount);   // правило 2: HP не ниже 0
        System.out.println("  fighter " + id + " takes " + amount + " damage: HP " + old + " -> " + health);

        // Правило 1: поверженный боец теряет право действовать.
        if (isDefeated()) {
            actionPoints = 0;
            System.out.println("  fighter " + id + " is defeated and loses all action points");
        }
    }

    // Заклинание на цель: проверка маны, расход маны, урон, эффект.
    public void castSpell(Fighter target) {
        // Порядок важен: сначала все проверки, и только потом расход ресурсов.
        if (isDefeated()) {
            throw new DefeatedFighterException(id);
        }
        if (target.isDefeated()) {
            throw new DefeatedFighterException(target.getId());
        }
        // Правило 4: стоимость заклинания не может превышать текущий запас маны.
        if (mana < spell.getManaCost()) {
            throw new NotEnoughManaException(spell.getManaCost(), mana);
        }

        int oldMana = mana;
        mana -= spell.getManaCost();
        System.out.println("  fighter " + id + " casts '" + spell.getName() + "' on fighter "
                + target.getId() + ": mana " + oldMana + " -> " + mana);
        spell.use();

        // Урон заклинания: той же операцией takeDamage, что и базовая атака.
        target.takeDamage(spell.getDamage());

        // Эффект необязателен: если его нет, он и не накладывается.
        if (spell.hasEffect()) {
            target.applyEffect(spell.getEffect());
        }
    }

    // Наложить на бойца копию эффекта (на срок его длительности).
    public void applyEffect(Effect effect) {
        if (effect.getDuration() <= 0) {
            return;
        }
        effects.add(new Effect(effect));
        System.out.println("  effect '" + effect.getName() + "' is applied to fighter " + id
                + " for " + effect.getDuration() + " rounds");
    }

    // Восстановление ресурсов предметами: не выше максимума.
    public void restoreHealth(int amount) {
        if (amount < 0) {
            throw new InvalidAmountException(amount);
        }
        int old = health;
        health = Math.min(health + amount, maxHealth);   // правило 2: HP не выше максимума
        System.out.println("  fighter " + id + " restores " + amount + " health: HP " + old + " -> " + health);
    }

    public void restoreMana(int amount) {
        if (amount < 0) {
            throw new InvalidAmountException(amount);
        }
        int old = mana;
        mana = Math.min(mana + amount, maxMana);         // правило 2: мана не выше максимума
        System.out.println("  fighter " + id + " restores " + amount + " mana: mana " + old + " -> " + mana);
    }

    // Применение к бойцу оружия и брони: предмет повышает параметр, а не снижает.
    public void increaseAttack(int bonus) {
        if (bonus <= 0) {
            throw new InvalidAmountException(bonus);
        }
        int old = attack;
        attack += bonus;
        System.out.println("  fighter " + id + ": attack " + old + " -> " + getAttack());
    }

    public void increaseDefense(int bonus) {
        if (bonus <= 0) {
            throw new InvalidAmountException(bonus);
        }
        int old = defense;
        defense += bonus;
        System.out.println("  fighter " + id + ": defense " + old + " -> " + defense);
    }

    // Надеть предмет из инвентаря в слот оружия или брони.
    // Правило 3: слот уже занят — SlotOccupiedException; предмет не надевается — IllegalArgumentException.
    public void equip(BaseItem item) {
        // Контракт «предмет можно надеть»: расходник надеть нельзя (pattern matching для интерфейса).
        if (!(item instanceof Equipable equipable)) {
            throw new IllegalArgumentException("item '" + item.getName() + "' cannot be equipped");
        }

        // Слот зависит от вида предмета: оружие или броня.
        boolean isWeapon = item instanceof Weapon;
        BaseItem slot = isWeapon ? weapon : armor;

        // Правило 3: в одном слоте ровно один предмет.
        if (slot != null) {
            throw new SlotOccupiedException(id, isWeapon ? "weapon" : "armor");
        }

        // Сначала бонус (может отклонить предмет с неверным бонусом), потом запись в слот.
        equipable.equip(this);
        if (isWeapon) {
            weapon = item;
        } else {
            armor = item;
        }
        System.out.println("  fighter " + id + " equips '" + item.getName() + "'");
    }

    // Состояние бойца одной строкой.
    public String describe() {
        StringBuilder text = new StringBuilder("Fighter " + id
                + ": HP " + health + "/" + maxHealth
                + ", mana " + mana + "/" + maxMana
                + ", AP " + actionPoints
                + ", attack " + getAttack() + " (base " + attack + ")"
                + ", defense " + defense);
        if (!effects.isEmpty()) {
            // Описания эффектов собираются через запятую.
            text.append(", effects: ").append(String.join(", ",
                    effects.stream().map(Effect::describe).toList()));
        }
        if (isDefeated()) {
            text.append(" [defeated]");
        }
        return text.toString();
    }
}
