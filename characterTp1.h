#ifndef SENECA_CHARACTERTP1_H
#define SENECA_CHARACTERTP1_H
#include "character.h"
namespace seneca {
	template <typename T>
	class CharacterTp1 : public Character {
		T m_health;
		int m_healthMax;
	public:
		CharacterTp1(const char* name, int maxHealth);
		void takeDamage(int dmg) override;
		int getHealth() const override;
		int getHealthMax() const override;
		void setHealth(int health) override;
		void setHealthMax(int health) override;
	}; 
}


#endif // !SENECA_CHARACTERTP1_H

