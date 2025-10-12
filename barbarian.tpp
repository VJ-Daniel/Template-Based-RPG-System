#include "barbarian.h"
#include "characterTp1.h"
#include "character.h"
#include "abilities.h"
#include <iostream>

using namespace seneca;

template <typename T, typename Ability_t, typename Weapon_t>
Barbarian<T, Ability_t, Weapon_t>::Barbarian(
    const char* name, int healthMax, int baseAttack, int baseDefense,
    Weapon_t primaryWeapon, Weapon_t secondaryWeapon)
    : CharacterTp1<T>(name, healthMax),
    m_baseAttack(baseAttack),
    m_baseDefense(baseDefense)
{
    m_weapon[0] = primaryWeapon;
    m_weapon[1] = secondaryWeapon;
}

template <typename T, typename Ability_t, typename Weapon_t>
int Barbarian<T, Ability_t, Weapon_t>::getAttackAmnt() const {
    double weaponDmg = m_weapon[0].m_damage + m_weapon[1].m_damage;
    return m_baseAttack + weaponDmg;
}

template <typename T, typename Ability_t, typename Weapon_t>
int Barbarian<T, Ability_t, Weapon_t>::getDefenseAmnt() const {
    return m_baseDefense;
}

template <typename T, typename Ability_t, typename Weapon_t>
Character* Barbarian<T, Ability_t, Weapon_t>::clone() const {
    return new Barbarian<T, Ability_t, Weapon_t>(*this);
}

template <typename T, typename Ability_t, typename Weapon_t>
void Barbarian<T, Ability_t, Weapon_t>::attack(Character* enemy) {
    std::string name = Character::getName();
    std::cout << name << "is attacking" << enemy->getName() << "." << std::endl;

    m_ability.useAbility(this);
    T dmg = getAttackAmnt();
    int temp = static_cast<int>(dmg);

    m_ability.transformDamageDealt(temp);

    std::cout << "Barbarian deals" << dmg << "melee damage!" << std::endl;
    enemy->takeDamage(dmg);
}

template <typename T, typename Ability_t, typename Weapon_t>
void Barbarian<T, Ability_t, Weapon_t>::takeDamage(int dmg) {
    std::string name = Character::getName();
    T def = getDefenseAmnt();
    T block = dmg - def;
    int temp = static_cast<int>(block);
    
    if (block != 0) {
        T final = m_ability.transformDamageReceived(temp);

        std::cout << name << "is attacked for" << dmg << "damage!" << std::endl;
        std::cout << '\t' << "Barbarian has a defense of" << final << std::endl;

        int finalInt = static_cast<int>(final);
        Character::takeDamage(finalInt);
    }


}

