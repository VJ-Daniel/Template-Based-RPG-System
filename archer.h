#ifndef SENECA_ARCHER_H
#define SENECA_ARCHER_H

namespace seneca {
	template <typename Weapon_t>
	class Archer : public CharacterTp1<seneca::SuperHealth> {
		float m_baseDefense;
		float m_baseAttack;
		Weapon_t m_weapon;

	public:
		Archer(const char* name, int healthMax, int baseAttack, int baseDefense, Weapon_t weapon);
		int getAttackAmt() const override;
		int getDefenseAmt() const override;
		Character* clone() const override;
		void attack(Character* enemy) override;
		void takeDamage(int dmg);
	}; 
}

#endif // !SENECA_ARCHER_H
