/*
Citation and Sources...
Assignment 2
Module: Archer
Filename: archer.h
Author: VJ Daniel Uy
Date: 10/12/2025
-----------------------------------------------------------
I declare that this submission is the result of my
own work and I only copied the code that my professor provided to complete my assignments.
This submitted piece of work has not been shared with any other student or 3rd party content provider.
-----------------------------------------------------------
*/
#ifndef SENECA_ARCHER_H
#define SENECA_ARCHER_H
#include <iostream>

#include "character.h"
#include "weapons.h"
#include "health.h"

#include "characterTpl.h"

namespace seneca {
	template <class Weapon_t>
	class Archer : public CharacterTpl<seneca::SuperHealth> {
		float m_baseAttack;
		float m_baseDefense;
		Weapon_t m_weapon;

	public:
		Archer(const char* name, int healthMax, int baseAttack, int baseDefense, Weapon_t weapon);
		int getAttackAmnt() const override;
		int getDefenseAmnt() const override;
		Character* clone() const override;
		void attack(Character* enemy) override;
		void takeDamage(int dmg);

	}; 

	template<class Weapon_t>
	Archer<Weapon_t>::Archer(const char* name, int healthMax, int baseAttack, int baseDefense, Weapon_t weapon) :
		CharacterTpl<seneca::SuperHealth>(name, healthMax),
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

		int dmg = getAttackAmnt();

		std::cout << "    Archer deals " << dmg << " ranged damage!" << std::endl;
		enemy->takeDamage(dmg);
	}

	template <class Weapon_t>
	void Archer<Weapon_t>::takeDamage(int dmg) {
		std::string name = Character::getName();
		int def = getDefenseAmnt();

		int blockedDmg = dmg - def;
		if (blockedDmg < 0) blockedDmg = 0;

		std::cout << name << " is attacked for " << dmg << " damage." << std::endl;
		std::cout << "    Archer has a defense of " << def
			<< ". Reducing damage received." << std::endl;

		CharacterTpl<seneca::SuperHealth>::takeDamage(static_cast<int>(blockedDmg));
	}
}


#endif // !SENECA_ARCHER_H
