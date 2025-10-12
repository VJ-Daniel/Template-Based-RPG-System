#include <iostream>

#include "character.h"
#include "weapons.h"
#include "health.h"

#include "archer.h"
#include "characterTp1.h"

using namespace seneca;

template<class Weapon_t>
Archer<Weapon_t>::Archer(const char* name, int healthMax, int baseAttack, int baseDefense, Weapon_t weapon) :
	CharacterTp1<seneca::SuperHealth>(name, healthMax),
	m_baseAttack(baseAttack),
	m_baseDefense(baseDefense),
	m_weapon(weapon) {
}
		
template<class Weapon_t>
int Archer<Weapon_t>::getAttackAmnt() const {
	return m_baseAttack * 1.3;
}

template<class Weapon_t>
int Archer<Weapon_t>::getDefenseAmnt() const {
	return m_baseDefense * 1.2;
}

template<class Weapon_t>
Character* Archer<Weapon_t>::clone() const {
	return new Archer<Weapon_t>(*this);
}

template <class Weapon_t>
void Archer<Weapon_t>::attack(Character* enemy) {
    std::string name = Character::getName();
    std::cout << name << " is attacking " << enemy->getName() << "." << std::endl;

	double dmg = getAttackAmnt();;

    std::cout << "Archer deals" << dmg << "melee damage!" << std::endl;
    enemy->takeDamage(dmg);
}

template <class Weapon_t>
void Archer<Weapon_t>::takeDamage(int dmg) {
	std::string name = Character::getName();
	double def = getDefenseAmnt();
	double block = dmg - def;
	if (block != 0) {
		std::cout << name << "is attacked for" << dmg << "damage!" << std::endl;
		std::cout << '\t' << "Archer has a defense of" << block << ". Reducing damage received." << std::endl;
		Character::takeDamage(block);
	}
}