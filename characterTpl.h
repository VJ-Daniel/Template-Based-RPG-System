#ifndef SENECA_CHARACTERTP1_H
#define SENECA_CHARACTERTP1_H
#include "character.h"

namespace seneca {
	template <class T>
	class CharacterTpl : public Character {
		T m_health;
		int m_healthMax;
	public:
		CharacterTpl(const char* name, int maxHealth);
		void takeDamage(int dmg) override;
		int getHealth() const override;
		int getHealthMax() const override;
		void setHealth(int health) override;
		void setHealthMax(int health) override;
	};

	template <class T>
	CharacterTpl<T>::CharacterTpl(const char* name, int maxHealth)
		: Character(name), m_healthMax(maxHealth)
	{
		m_health = maxHealth;
	}

	template <class T>
	void CharacterTpl<T>::takeDamage(int dmg) {
		std::string currentName = getName();
		if (this->isAlive()) {
			m_health -= dmg;

			if (m_health < 0)
				m_health = 0;

			if (!this->isAlive()) {
				std::cout << "    " << currentName << " has been defeated!" << std::endl;
			}
			else {
				std::cout << "    " << currentName
					<< " took " << dmg
					<< " damage, " << m_health
					<< " health remaining." << std::endl;
			}
		}
	}

	template <class T>
	int CharacterTpl<T>::getHealth() const {
		return static_cast<int>(m_health);
	}

	template <class T>
	int CharacterTpl<T>::getHealthMax() const {
		return m_healthMax;
	}

	template <class T>
	void CharacterTpl<T>::setHealth(int health) {
		m_health = health;
	}

	template <class T>
	void CharacterTpl<T>::setHealthMax(int health) {
		m_health = health;
		m_healthMax = health;
	}
}

#endif // !SENECA_CHARACTERTP1_H

