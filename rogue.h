#ifndef SENECA_ROGUE_H
#define SENECA_ROGUE_H
#include "weapons.h"
#include "characterTp1.h"

namespace seneca {
	template<typename T, typename FirstAbility_t, typename SecondAbility_t>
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
}

#include "rogue.tpp"
#endif // !SENECA_ROUGE_H

