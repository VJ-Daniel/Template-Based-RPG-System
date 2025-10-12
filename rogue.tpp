#include <iostream>
#include "weapons.h"
#include "characterTp1.h"
#include "Rogue.h"

using namespace seneca;


template<typename T, typename FirstAbility_t, typename SecondAbility_t>
Rogue<T, FirstAbility_t, SecondAbility_t>::Rogue(const char* name, int healthMax, int baseAttack, int baseDefense) :
	CharacterTp1<T>(name, healthMax),
	m_baseAttack(baseAttack),
	m_baseDefense(baseDefense)
	{}

template<typename T, typename FirstAbility_t, typename SecondAbility_t>
int Rogue<T, FirstAbility_t, SecondAbility_t>::getAttackAmnt() const{
	double weaponDmg = m_weapon * 2;
	return m_baseAttack + (weaponDmg);
}

template<typename T, typename FirstAbility_t, typename SecondAbility_t>
int Rogue<T, FirstAbility_t, SecondAbility_t>::getDefenseAmnt() const {
	return m_baseDefense;
}
template<typename T, typename FirstAbility_t,typename SecondAbility_t>
Character* Rogue<T, FirstAbility_t, SecondAbility_t>::clone() const {
	return new Rogue<T, FirstAbility_t, SecondAbility_t>(*this);
}

template<typename T, typename FirstAbility_t, typename SecondAbility_t>
void Rogue<T, FirstAbility_t, SecondAbility_t>::attack(Character* enemy) {
    std::string name = Character::getName();
    std::cout << name << " is attacking " << enemy->getName() << "." << std::endl;

    m_firstAbility.useAbility(this);
    m_secondAbility.useAbility(this);

    T dmg = getAttackAmnt();
    int dmgVal = static_cast<int>(dmg); 

    m_firstAbility.transformDamageDealt(dmgVal);
    m_secondAbility.transformDamageDealt(dmgVal);

    T finalDmg = static_cast<int>(dmgVal);

    std::cout << "Rogue deals " << finalDmg << " melee damage!" << std::endl;

    enemy->takeDamage(finalDmg);
}

template<typename T, typename FirstAbility_t, typename SecondAbility_t>
void Rogue<T, FirstAbility_t, SecondAbility_t>::takeDamage(int dmg) {
	std::string name = Character::getName();
	T initialDef = getDefenseAmnt();
	T block = dmg - initialDef;
	int temp = static_cast<int>(block);

	if (block != 0) {
		m_firstAbility.transformDamageReceived(temp);
		m_secondAbility.transformDamageReceived(temp);
		std::cout << name << " is attacked for " << dmg << "damage." << std::endl;
		std::cout << "\t" << "Rogue has a defense of " << temp << ". Reducing damage received." << std::endl;
			
		T final = static_cast<int>(temp);
		Character::takeDamage(final);
	}

}
