#ifndef SENECA_CHARACTERTP1_H
#define SENECA_CHARACTERTP1_H
#include "character.h"

namespace seneca {
	template <class T>
	class CharacterTp1 : public Character {
		T m_health{};
		int m_healthMax{};
	public:
		CharacterTp1(const char* name, int maxHealth);
		void takeDamage(int dmg) override;
		int getHealth() const override;
		int getHealthMax() const override;
		void setHealth(int health) override;
		void setHealthMax(int health) override;
	};

	template <class T>
	CharacterTp1<T>::CharacterTp1(const char* name, int maxHealth)
		: Character(name)
	{
		if constexpr (std::is_arithmetic_v<T>) {
			m_health = static_cast<T>(maxHealth);
			m_healthMax = static_cast<T>(maxHealth);
		}
		else {
			m_health = T{};
			m_healthMax = T{};
		}
	}

	template <class T>
	void CharacterTp1<T>::takeDamage(int dmg) {
		std::string currentName = getName();
		if (this->isAlive()) {
			m_health -= dmg;

			if (!this->isAlive()) {
				std::cout << currentName << "has been defeated!" << std::endl;
			}
			else {
				std::cout << currentName << "took" << dmg << ", " << m_health << "health remaining" << std::endl;
			}
		}
	}

	template <class T>
	int CharacterTp1<T>::getHealth() const {
		return static_cast<int>(m_health);
	}

	template <class T>
	int CharacterTp1<T>::getHealthMax() const {
		return m_healthMax;
	}

	template <class T>
	void CharacterTp1<T>::setHealth(int health) {
		m_health = health;
	}

	template <class T>
	void CharacterTp1<T>::setHealthMax(int health) {
		m_health = health;
		m_healthMax = health;
	}
}

#endif // !SENECA_CHARACTERTP1_H

