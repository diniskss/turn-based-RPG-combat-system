package combat;

import java.util.ArrayList;
import java.util.List;

/**
 * Арсенал: стойка предметов ровно одного типа T.
 *
 * В отличие от Inventory (он хранит BaseItem и узнаёт тип предмета только во время работы),
 * арсенал знает тип точно: weapons.get(0) — это Weapon, и методы оружия доступны сразу.
 *
 * Ограничение на тип: T — наследник интерфейса Equipable («предмет можно экипировать»),
 * поэтому Arsenal&lt;Consumable&gt; не скомпилируется.
 *
 * Обычные методы (add, equipAll) пользуются типом T, заданным при создании арсенала.
 * Обобщённый метод takeAllFrom имеет свой параметр U, помимо параметра класса T.
 */
public class Arsenal<T extends Equipable> {
    /**
     * Поле без модификатора доступа: оно видно всем классам пакета combat и никому снаружи.
     * В C++ чтобы открыть доступ одной функции, её объявляют другом класса.
     * Друзей в Java нет, ближайший аналог — доступ в пределах пакета:
     * его читает метод takeAllFrom другого арсенала и любой класс этого пакета.
     */
    final List<T> items = new ArrayList<>();

    private final String name;

    public Arsenal(String name) {
        this.name = name;
        System.out.println("[Arsenal] Created arsenal '" + name + "'");
    }

    public String getName() {
        return name;
    }

    /** Принимает предмет во владение. */
    public void add(T item) {
        if (item == null) {
            // Ошибка программирования, а не правил предметной области.
            throw new IllegalArgumentException("cannot add null to '" + name + "'");
        }
        items.add(item);
        System.out.println("[Arsenal] item added to '" + name + "', now " + items.size());
    }

    public int getSize() {
        return items.size();
    }

    /** Доступ по индексу: возвращается ровно тот тип, с которым создан арсенал. */
    public T get(int index) {
        return items.get(index);
    }

    /** Надевает все предметы стойки на бойца: работает контракт Equipable. */
    public void equipAll(Fighter bearer) {
        // Ручной цикл заменён forEach: каждый предмет надевается сам.
        items.forEach(item -> item.equip(bearer));
    }

    /**
     * Обобщённый метод: у него свой параметр U, помимо параметра класса T.
     * Забирает все предметы из арсенала более узкого типа (U — наследник T):
     * общий арсенал Equipable может принять стойку оружия, а стойка оружия
     * общий арсенал не может: в нём может лежать броня.
     */
    public <U extends T> void takeAllFrom(Arsenal<U> other) {
        // Читаем чужое поле items без модификатора: оба класса в одном пакете combat.
        items.addAll(other.items);
        int taken = other.items.size();
        other.items.clear();
        System.out.println("[Arsenal] '" + name + "' took from '" + other.getName() + "': " + taken);
    }
}
