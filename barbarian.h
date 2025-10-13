/*
Citation and Sources...
Assignment 2
Module: Barbarian
Filename: barbarian.h
Author: VJ Daniel Uy
Date: 10/12/2025
-----------------------------------------------------------
I declare that this submission is the result of my
own work and I only copied the code that my professor provided to complete my assignments.
This submitted piece of work has not been shared with any other student or 3rd party content provider.
-----------------------------------------------------------
*/
#ifndef SENECA_BARBARIAN_H
#define SENECA_BARBARIAN_H

#include "characterTpl.h"	
#include "character.h"
#include "abilities.h"
#include <iostream>

static const int MAXNUMWEAPON = 2;

namespace seneca {

	template<class T, class Ability_t, class Weapon_t>
	class Barbarian : public CharacterTpl<T> {
		int m_baseAttack;
		int m_baseDefense;
		Ability_t m_ability;
		Weapon_t m_weapon[MAXNUMWEAPON];

	public:
		Barbarian(const char* name, int healthMax, int baseAttack, int baseDefense, Weapon_t primaryWeapon, Weapon_t secondaryWeapon);
		int getAttackAmnt() const override;
		int getDefenseAmnt() const override;
		Character* clone() const override;
		void attack(Character* enemy) override;
		void takeDamage(int dmg) override;
	};

	template <class T, class Ability_t, class Weapon_t>
	Barbarian<T, Ability_t, Weapon_t>::Barbarian(
		const char* name, int healthMax, int baseAttack, int baseDefense,
		Weapon_t primaryWeapon, Weapon_t secondaryWeapon)
		: CharacterTpl<T>(name, healthMax),
		m_baseAttack(baseAttack),
		m_baseDefense(baseDefense)
	{
		m_weapon[0] = primaryWeapon;
		m_weapon[1] = secondaryWeapon;
	}

	template <class T, class Ability_t, class Weapon_t>
	int Barbarian<T, Ability_t, Weapon_t>::getAttackAmnt() const {
		double weaponDmg1 = m_weapon[0].m_damage / 2;
		double weaponDmg2 = m_weapon[1].m_damage / 2;
		return m_baseAttack + weaponDmg1 + weaponDmg2;
	}

	template <class T, class Ability_t, class Weapon_t>
	int Barbarian<T, Ability_t, Weapon_t>::getDefenseAmnt() const {
		return m_baseDefense;
	}

	template <class T, class Ability_t, class Weapon_t>
	Character* Barbarian<T, Ability_t, Weapon_t>::clone() const {
		return new Barbarian<T, Ability_t, Weapon_t>(*this);
	}

	template <class T, class Ability_t, class Weapon_t>
	void Barbarian<T, Ability_t, Weapon_t>::attack(Character* enemy) {
		std::string name = Character::getName();
		std::cout << name << " is attacking " << enemy->getName() << "." << std::endl;

		m_ability.useAbility(this);
		int dmg = getAttackAmnt();

		int finalDmg = 0;
		m_ability.transformDamageDealt(dmg);
		finalDmg = dmg;

		std::cout << "    Barbarian deals " << finalDmg << " melee damage!" << std::endl;
		enemy->takeDamage(dmg);
	}

	template <class T, class Ability_t, class Weapon_t>
	void Barbarian<T, Ability_t, Weapon_t>::takeDamage(int dmg) {
		std::string name = Character::getName();
		int def = getDefenseAmnt();

		int blockedDmg = dmg - def;
		if (blockedDmg < 0) blockedDmg = 0;

		std::cout << name << " is attacked for " << dmg << " damage." << std::endl;
		std::cout << "    Barbarian has a defense of " << def
			<< ". Reducing damage received." << std::endl;

		m_ability.transformDamageReceived(blockedDmg);

		CharacterTpl<T>::takeDamage(blockedDmg);
	}
} 

#endif
