#include "character.h"
#include "characterTp1.h"

using namespace std;
using namespace seneca;

template <typename T>
CharacterTp1<T>::CharacterTp1(const char* name, int maxHealth) {
	setHealthMax(maxHealth);
	Character(name);
}
template <typename T>
void CharacterTp1<T>::takeDamage(int dmg) {
	string currentName = getName();
	if (m_health > 0) {
		m_health -= dmg;

		if (m_health <= 0) {
			cout << currentName << "has been defeated!" << endl;
		}
		else {
			cout << currentName << "took" << dmg << ", " << m_health << "health remaining" << endl;
		}
	}
}

template <typename T> 
int CharacterTp1<T>::getHealth() const {
	return static_cast<int>(m_health);
}

template <typename T>
int CharacterTp1<T>::getHealthMax() const {
	return m_healthMax;
}

template <typename T>
void CharacterTp1<T>::setHealth(int health) {
	m_health + health;
}

template <typename T>
void CharacterTp1<T>::setHealthMax(int health) {
	m_health = health;
	m_healthMax = health;
}