// CSC 134
// M7BONUS - From Struct to Class
// Student: Hugh

#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

class Hero
{
private:
    string name;
    int hp;
    int maxHp;

public:
    // Constructor
    Hero(string heroName, int maximumHP)
    {
        if (heroName.empty())
        {
            throw invalid_argument("Hero name cannot be empty.");
        }

        if (maximumHP <= 0)
        {
            throw invalid_argument("Maximum HP must be greater than zero.");
        }

        name = heroName;
        maxHp = maximumHP;
        hp = maxHp;
    }

    // Getters
    string getName() const
    {
        return name;
    }

    int getHp() const
    {
        return hp;
    }

    int getMaxHp() const
    {
        return maxHp;
    }

    // Take damage without going below zero
    void takeDamage(int damage)
    {
        if (damage <= 0)
        {
            return;
        }

        if (damage >= hp)
        {
            hp = 0;
        }
        else
        {
            hp -= damage;
        }
    }

    // Heal without going above maximum HP
    void heal(int amount)
    {
        if (amount <= 0)
        {
            return;
        }

        if (amount >= maxHp - hp)
        {
            hp = maxHp;
        }
        else
        {
            hp += amount;
        }
    }
};

int main()
{
    // Create two heroes
    Hero ayla("Ayla", 100);
    Hero borin("Borin", 80);

    cout << "===== HERO CLASS TESTS =====\n\n";

    // Test 1: Damage past zero
    cout << "Test 1: Damage past zero\n";
    ayla.takeDamage(150);

    cout << ayla.getName() << " HP: "
         << ayla.getHp() << "/"
         << ayla.getMaxHp() << "\n\n";

    // Test 2: Healing past maximum
    cout << "Test 2: Healing past maximum\n";
    borin.heal(50);

    cout << borin.getName() << " HP: "
         << borin.getHp() << "/"
         << borin.getMaxHp() << "\n\n";

    // Test 3: Normal change
    cout << "Test 3: Normal HP change\n";
    ayla.heal(30);

    cout << ayla.getName() << " HP: "
         << ayla.getHp() << "/"
         << ayla.getMaxHp() << "\n";

    return 0;
}