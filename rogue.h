#ifndef SENECA_ROGUE_H
#define SENECA_ROGUE_H
#include <iostream>
#include "weapons.h"
#include "characterTp1.h"

namespace seneca {
	template<typename T, class FirstAbility_t, class SecondAbility_t>
	class Rogue : public CharacterTp1<T> {
		float m_baseDefense;
		float m_baseAttack;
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

	template<typename T, class FirstAbility_t, class SecondAbility_t>
	Rogue<T, FirstAbility_t, SecondAbility_t>::Rogue(const char* name, int healthMax, int baseAttack, int baseDefense) :
		CharacterTp1<T>(name, healthMax),
		m_baseAttack(baseAttack),
		m_baseDefense(baseDefense)
	{
	}

	template<typename T, class FirstAbility_t, class SecondAbility_t>
	int Rogue<T, FirstAbility_t, SecondAbility_t>::getAttackAmnt() const {
		double weaponDmg = m_weapon * 2;
		return m_baseAttack + (weaponDmg);
	}

	template<typename T, class FirstAbility_t, class SecondAbility_t>
	int Rogue<T, FirstAbility_t, SecondAbility_t>::getDefenseAmnt() const {
		return m_baseDefense;
	}
	template<typename T, class FirstAbility_t, class SecondAbility_t>
	Character* Rogue<T, FirstAbility_t, SecondAbility_t>::clone() const {
		return new Rogue<T, FirstAbility_t, SecondAbility_t>(*this);
	}

	template<typename T, class FirstAbility_t, class SecondAbility_t>
	void Rogue<T, FirstAbility_t, SecondAbility_t>::attack(Character* enemy) {
		std::string name = Character::getName();
		std::cout << name << " is attacking " << enemy->getName() << "." << std::endl;

		m_firstAbility.useAbility(this);
		m_secondAbility.useAbility(this);

		int dmg = getAttackAmnt();

		m_firstAbility.transformDamageDealt(dmg);
		m_secondAbility.transformDamageDealt(dmg);

		std::cout << "Rogue deals " << dmg << " melee damage!" << std::endl;

		enemy->takeDamage(dmg);
	}

	template<typename T, class FirstAbility_t, class SecondAbility_t>
	void Rogue<T, FirstAbility_t, SecondAbility_t>::takeDamage(int dmg) {
		std::string name = Character::getName();
		int initialDef = getDefenseAmnt();
		int block = dmg - initialDef;

		if (block != 0) {
			m_firstAbility.transformDamageReceived(block);
			m_secondAbility.transformDamageReceived(block);
			std::cout << name << " is attacked for " << dmg << "damage." << std::endl;
			std::cout << "\t" << "Rogue has a defense of " << block << ". Reducing damage received." << std::endl;

			this->takeDamage(block);
		}

	}

}


#endif // !SENECA_ROUGE_H

