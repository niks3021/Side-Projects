#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <algorithm>
#include <print>
#include <random>

class Entity;

class Attack
{
protected:
    std::string name;
    int value;

public:
    Attack(std::string n, int val) : name(std::move(n)), value(val) {}
    virtual ~Attack() = default;

    const std::string &getName() const { return name; }
    int getValue() const { return value; }

    virtual int rollInitiative(std::mt19937 &gen) const
    {
        return std::uniform_int_distribution<int>(1, 6)(gen);
    }

    virtual void execute(Entity &self, Entity &target) = 0;
};

class OffenseAttack : public Attack
{
public:
    using Attack::Attack;
    void execute(Entity &self, Entity &target) override;
};

class DefenseAttack : public Attack
{
private:
    int duration;

public:
    DefenseAttack(std::string n, int val, int dur = 2)
        : Attack(std::move(n), val), duration(dur) {}

    int rollInitiative(std::mt19937 &gen) const override
    {
        return std::uniform_int_distribution<int>(3, 8)(gen);
    }

    void execute(Entity &self, Entity &target) override;
};

class HealAttack : public Attack
{
public:
    using Attack::Attack;

    int rollInitiative(std::mt19937 &gen) const override
    {
        return std::uniform_int_distribution<int>(3, 8)(gen);
    }

    void execute(Entity &self, Entity &target) override;
};

class Entity
{
protected:
    std::string name;
    int hp, max_hp;
    int def, base_def;
    int def_timer = 0;
    std::vector<std::unique_ptr<Attack>> moves;

public:
    Entity(std::string n, int maxHp, int baseDef)
        : name(std::move(n)), hp(maxHp), max_hp(maxHp), def(baseDef), base_def(baseDef) {}

    virtual ~Entity() = default;
    virtual int chooseEnemyMove(std::mt19937 &gen) const = 0;

    void addMove(std::unique_ptr<Attack> move)
    {
        moves.push_back(std::move(move));
    }

    const Attack &getMove(size_t index) const
    {
        return *moves[index];
    }

    void useMove(size_t index, Entity &target)
    {
        if (index < moves.size())
        {
            moves[index]->execute(*this, target);
        }
    }

    void takeDamage(int raw)
    {
        int actual = std::max(1, raw - def);
        hp = std::max(0, hp - actual);
        std::println("  -> {} took {} damage! ({}/{} HP)", name, actual, hp, max_hp);
    }

    void heal(int amount)
    {
        hp = std::min(max_hp, hp + amount);
        std::println("  -> {} healed {} HP! ({}/{} HP)", name, amount, hp, max_hp);
    }

    void buffDefense(int amount, int duration = 2)
    {
        def = base_def + amount;
        def_timer = duration;
        std::println("  -> {}'s defense rose to {} for {} turns!", name, def, duration);
    }

    void endTurn()
    {
        if (def_timer > 0)
        {
            def_timer--;
            if (def_timer == 0)
            {
                def = base_def;
                std::println("  -> {}'s defense buff wore off! (Def: {})", name, def);
            }
        }
    }

    void printMoves() const
    {
        for (size_t i = 0; i < moves.size(); ++i)
        {
            std::println("  [{}] {} (Power: {})", i + 1, moves[i]->getName(), moves[i]->getValue());
        }
    }

    void fullRestore()
    {
        hp = max_hp;
        def = base_def;
        def_timer = 0;
    }

    bool isAlive() const { return hp > 0; }
    const std::string &getName() const { return name; }
    int getHp() const { return hp; }
    int getMaxHp() const { return max_hp; }
    int getDef() const { return def; }
};

void OffenseAttack::execute(Entity &self, Entity &target)
{
    std::println("{} uses {}!", self.getName(), name);
    target.takeDamage(value);
}

void DefenseAttack::execute(Entity &self, Entity &target)
{
    std::println("{} uses {}!", self.getName(), name);
    self.buffDefense(value, duration);
}

void HealAttack::execute(Entity &self, Entity &target)
{
    std::println("{} uses {}!", self.getName(), name);
    self.heal(value);
}

class Healer : public Entity
{
public:
    Healer(std::string n = "Cleric Healer") : Entity(std::move(n), 31, 1)
    {
        addMove(std::make_unique<OffenseAttack>("Staff Whack", 7));
        addMove(std::make_unique<DefenseAttack>("Mana Barrier", 3));
        addMove(std::make_unique<HealAttack>("Vitality Spell", 6));
    }

    int chooseEnemyMove(std::mt19937 &gen) const override
    {
        if (hp < max_hp)
        {
            std::discrete_distribution<int> dist({20, 20, 60});
            return dist(gen);
        }
        std::discrete_distribution<int> dist({60, 40, 0});
        return dist(gen);
    }
};

class Brawler : public Entity
{
public:
    Brawler(std::string n = "Pit Brawler") : Entity(std::move(n), 28, 0)
    {
        addMove(std::make_unique<OffenseAttack>("High Punch", 10));
        addMove(std::make_unique<DefenseAttack>("Guard", 2));
        addMove(std::make_unique<HealAttack>("Booze Drink", 4));
    }

    int chooseEnemyMove(std::mt19937 &gen) const override
    {
        std::discrete_distribution<int> dist({65, 15, 20});
        return dist(gen);
    }
};

class Tank : public Entity
{
public:
    Tank(std::string n = "Ironclad Tank") : Entity(std::move(n), 37, 3)
    {
        addMove(std::make_unique<OffenseAttack>("Shield Rush", 8));
        addMove(std::make_unique<DefenseAttack>("Steel Song", 3, 3));
        addMove(std::make_unique<HealAttack>("Mend Armour", 3));
    }

    int chooseEnemyMove(std::mt19937 &gen) const override
    {
        std::discrete_distribution<int> dist({37, 43, 20});
        return dist(gen);
    }
};

class Battle
{
private:
    Entity &player;
    Entity &enemy;
    std::mt19937 &gen;

    int getPlayerChoice()
    {
        std::println("\n{} ({}/{} HP | Def: {}) VS {} ({}/{} HP | Def: {})",
                     player.getName(), player.getHp(), player.getMaxHp(), player.getDef(),
                     enemy.getName(), enemy.getHp(), enemy.getMaxHp(), enemy.getDef());
        player.printMoves();

        int choice = 0;
        while (true)
        {
            std::print("Choose move (1-3): ");
            if (std::cin >> choice && choice >= 1 && choice <= 3)
            {
                return choice - 1;
            }
            std::println("Invalid input! Enter 1, 2, or 3.");
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }
    }

public:
    Battle(Entity &p, Entity &e, std::mt19937 &rng)
        : player(p), enemy(e), gen(rng) {}

    bool start()
    {
        std::println("\n===============================");
        std::println("  {} VS {}", player.getName(), enemy.getName());
        std::println("===============================");

        while (player.isAlive() && enemy.isAlive())
        {
            int pChoice = getPlayerChoice();
            int eChoice = enemy.chooseEnemyMove(gen);

            int pInit = player.getMove(pChoice).rollInitiative(gen);
            int eInit = enemy.getMove(eChoice).rollInitiative(gen);

            bool playerFirst = (pInit > eInit) || (pInit == eInit && std::uniform_int_distribution<int>(0, 1)(gen) == 0);

            std::println("");
            if (playerFirst)
            {
                player.useMove(pChoice, enemy);
                player.endTurn();
                if (enemy.isAlive())
                {
                    enemy.useMove(eChoice, player);
                    enemy.endTurn();
                }
            }
            else
            {
                enemy.useMove(eChoice, player);
                enemy.endTurn();
                if (player.isAlive())
                {
                    player.useMove(pChoice, enemy);
                    player.endTurn();
                }
            }
        }

        if (player.isAlive())
        {
            std::println("\n*** You defeated {}! ***", enemy.getName());
            return true;
        }
        else
        {
            std::println("\n*** You were defeated by {}... ***", enemy.getName());
            return false;
        }
    }
};

int main()
{
    std::mt19937 gen(std::random_device{}());

    std::println("=== CHOOSE YOUR CLASS ===");
    std::println("  [1] Healer  (31 HP | 1 Def | High Healing)");
    std::println("  [2] Brawler (28 HP | 0 Def | High Damage)");
    std::println("  [3] Tank    (37 HP | 3 Def | High Defense)");

    int choice = 0;
    while (true)
    {
        std::print("Enter choice (1-3): ");
        if (std::cin >> choice && choice >= 1 && choice <= 3)
        {
            break;
        }
        std::println("Invalid input! Enter 1, 2, or 3.");
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }

    std::unique_ptr<Entity> player;
    if (choice == 1)
        player = std::make_unique<Healer>("You (Healer)");
    else if (choice == 2)
        player = std::make_unique<Brawler>("You (Brawler)");
    else
        player = std::make_unique<Tank>("You (Tank)");

    std::vector<std::unique_ptr<Entity>> gauntlet;
    gauntlet.push_back(std::make_unique<Healer>("Enemy Cleric"));
    gauntlet.push_back(std::make_unique<Brawler>("Enemy Brawler"));
    gauntlet.push_back(std::make_unique<Tank>("Enemy Tank"));

    std::ranges::shuffle(gauntlet, gen);

    for (size_t round = 0; round < gauntlet.size(); ++round)
    {
        std::println("\n>>> ROUND {}/{} <<<", round + 1, gauntlet.size());

        Battle fight(*player, *gauntlet[round], gen);
        if (!fight.start())
        {
            std::println("\nGAME OVER! Made it to Round {}.", round + 1);
            return 0;
        }

        if (round + 1 < gauntlet.size())
        {
            player->fullRestore();
            std::println("You rest between rounds and fully restore your HP!");
        }
    }

    std::println("\n  VICTORY! You conquered the gauntlet!");
    return 0;
}
