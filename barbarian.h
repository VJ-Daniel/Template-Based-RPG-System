#ifndef SENECA_BARBARIAN_H
#define SENECA_BARBARIAN_H

#include "characterTp1.h"	
#include "character.h"
#include "abilities.h"
#include <iostream>

static const int MAXNUMWEAPON = 2;

namespace seneca {

	template<typename T, class Ability_t, class Weapon_t>
	class Barbarian : public CharacterTp1<T> {
		int m_baseDefense;
		int m_baseAttack;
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

	template <typename T, class Ability_t, class Weapon_t>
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

	template <typename T, class Ability_t, class Weapon_t>
	int Barbarian<T, Ability_t, Weapon_t>::getAttackAmnt() const {
		double weaponDmg = m_weapon[0].m_damage + m_weapon[1].m_damage;
		return m_baseAttack + weaponDmg;
	}

	template <typename T, class Ability_t, class Weapon_t>
	int Barbarian<T, Ability_t, Weapon_t>::getDefenseAmnt() const {
		return m_baseDefense;
	}

	template <typename T, class Ability_t, class Weapon_t>
	Character* Barbarian<T, Ability_t, Weapon_t>::clone() const {
		return new Barbarian<T, Ability_t, Weapon_t>(*this);
	}

	template <typename T, class Ability_t, class Weapon_t>
	void Barbarian<T, Ability_t, Weapon_t>::attack(Character* enemy) {
		std::string name = Character::getName();
		std::cout << name << "is attacking" << enemy->getName() << "." << std::endl;

		m_ability.useAbility(this);
		int dmg = getAttackAmnt();

		int finalDmg = 0;
		m_ability.transformDamageDealt(dmg);
		finalDmg = dmg;

		std::cout << "Barbarian deals" << dmg << "melee damage!" << std::endl;
		enemy->takeDamage(dmg);
	}

	template <typename T, class Ability_t, class Weapon_t>
	void Barbarian<T, Ability_t, Weapon_t>::takeDamage(int dmg) {
		std::string name = Character::getName();
		int def = getDefenseAmnt();
		int block = dmg - def;

		if (block != 0) {
			int finalDef = 0;
			m_ability.transformDamageReceived(block);
			finalDef = block;

			std::cout << name << "is attacked for" << dmg << "damage!" << std::endl;
			std::cout << '\t' << "Barbarian has a defense of" << block << std::endl;

			this->takeDamage(finalDef);
		}
	}
} 

#endif
