/*
Citation and Sources...
Assignment 2
Module: Rogue
Filename: rogue.h
Author: VJ Daniel Uy
Date: 10/12/2025
-----------------------------------------------------------
I declare that this submission is the result of my
own work and I only copied the code that my professor provided to complete my assignments.
This submitted piece of work has not been shared with any other student or 3rd party content provider.
-----------------------------------------------------------
*/
#ifndef SENECA_ROGUE_H
#define SENECA_ROGUE_H
#include <iostream>
#include "weapons.h"
#include "characterTpl.h"

namespace seneca {
	template<class T, class FirstAbility_t, class SecondAbility_t>
	class Rogue : public CharacterTpl<T> {
		float m_baseAttack;
		float m_baseDefense;
		FirstAbility_t m_firstAbility;
		SecondAbility_t m_secondAbility;
		seneca::Dagger m_weapon;

	public:
		Rogue(const char* name, int healthMax, int baseAttack, int baseDefense);
		int getAttackAmnt() const override;
		int getDefenseAmnt() const override;
		Character* clone() const override;
		void attack(Character* enemy) override;
		void takeDamage(int dmg) override;
	};

	template<class T, class FirstAbility_t, class SecondAbility_t>
	Rogue<T, FirstAbility_t, SecondAbility_t>::Rogue(const char* name, int healthMax, int baseAttack, int baseDefense) :
		CharacterTpl<T>(name, healthMax),
		m_baseAttack(baseAttack),
		m_baseDefense(baseDefense)
	{
	}

	template<class T, class FirstAbility_t, class SecondAbility_t>
	int Rogue<T, FirstAbility_t, SecondAbility_t>::getAttackAmnt() const {
		double weaponDmg = m_weapon * 2;
		return m_baseAttack + weaponDmg;
	}

	template<class T, class FirstAbility_t, class SecondAbility_t>
	int Rogue<T, FirstAbility_t, SecondAbility_t>::getDefenseAmnt() const {
		return m_baseDefense;
	}

	template<class T, class FirstAbility_t, class SecondAbility_t>
	Character* Rogue<T, FirstAbility_t, SecondAbility_t>::clone() const {
		return new Rogue<T, FirstAbility_t, SecondAbility_t>(*this);
	}

	template<class T, class FirstAbility_t, class SecondAbility_t>
	void Rogue<T, FirstAbility_t, SecondAbility_t>::attack(Character* enemy) {
		std::string name = Character::getName();
		std::cout << name << " is attacking " << enemy->getName() << "." << std::endl;

		m_firstAbility.useAbility(this);
		m_secondAbility.useAbility(this);

		int dmg = getAttackAmnt();

		int finalDmg = 0;
		m_firstAbility.transformDamageDealt(dmg);
		m_secondAbility.transformDamageDealt(dmg);

		finalDmg = dmg;

		std::cout << "    Rogue deals " << finalDmg << " melee damage!" << std::endl;

		enemy->takeDamage(dmg);
	}

	template<class T, class FirstAbility_t, class SecondAbility_t>
	void Rogue<T, FirstAbility_t, SecondAbility_t>::takeDamage(int dmg) {
		std::string name = Character::getName();
		int def = getDefenseAmnt();

		int blockedDmg = dmg - def;
		if (blockedDmg < 0) blockedDmg = 0;

		std::cout << name << " is attacked for " << dmg << " damage." << std::endl;
		std::cout << "    Rogue has a defense of " << def << ". Reducing damage received." << std::endl;

		m_firstAbility.transformDamageReceived(blockedDmg);
		m_secondAbility.transformDamageReceived(blockedDmg);

		CharacterTpl<T>::takeDamage(blockedDmg);
	}

}


#endif // !SENECA_ROUGE_H

