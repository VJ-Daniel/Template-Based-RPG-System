#ifndef SENECA_ROUGE_H
#define SENECA_ROUGE_H

namespace seneca {
	template<typename T, typename FirstAbility_t, typename SecondAbility_t>
	class Rouge : public CharacterTp1<T> {
		float m_baseDefense;
		float m_baseAttack;
		FirstAbility_t m_firstAbility;
		SecondAbility_t m_secondAbility;
		seneca::Dagger m_weapon;

	public:
		Rouge(const char*, int healthMax, int baseAttack, int baseDefense);
		int getAttackAmnt() const override;
		int getDefenseAmnt() const override;
		Character* clone() const override;
		void attack(Character* enemy) override;
		void takeDamage(int dmg) override;
	};
}
#endif // !SENECA_ROUGE_H

