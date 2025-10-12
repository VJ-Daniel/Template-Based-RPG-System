#ifndef SENECA_BARBARIAN_H
#define SENECA_BARBARIAN_H
#include "characterTp1.h"	
static const int MAXNUMWEAPON = 2;

namespace seneca {
	template<typename T, typename Ability_t, typename Weapon_t>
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
}

#include "barbarian.tpp"
#endif