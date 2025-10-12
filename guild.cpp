#include <string>
#include "character.h"
#include "guild.h"

using namespace std;
using namespace seneca;

Guild::Guild() : m_gName(nullptr), m_gMembers(nullptr), m_gCount(0u){
}

Guild::Guild(const char* name) : m_gName(name){
}

Guild::Guild(Guild& src) {
	m_gCount = src.m_gCount;
	m_gName = src.m_gName;

	if (src.m_gMembers != nullptr) {
		m_gMembers = new Character*[m_gCount];

		for (int i = 0; i < m_gCount; i++) {
			m_gMembers[i] = src.m_gMembers[i];
		}
	}
	else {
		m_gMembers = nullptr;
	}
}

Guild& Guild::operator=(const Guild& src) {
	if (this != &src) {
		delete[] m_gMembers;

		m_gCount = src.m_gCount;
		m_gName = src.m_gName;

		if (src.m_gMembers != nullptr) {
			m_gMembers = new Character * [m_gCount];
			for (int i = 0; i < m_gCount; i++) {
				m_gMembers[i] = src.m_gMembers[i];
			}
		}
		else {
			m_gMembers = nullptr;
		}
	}

	return *this;
}

Guild::Guild(Guild&& src) {
	*this = move(src);
}

Guild& Guild::operator=(Guild&& src) {
	if (this != &src) {
		delete[] m_gMembers;

		m_gCount = src.m_gCount;
		m_gName = src.m_gName;
		m_gMembers = src.m_gMembers;

		src.m_gName = '\0';
		src.m_gCount = 0;
		src.m_gMembers = nullptr;

		return *this;
	}
}

Guild::~Guild() {
	delete[] m_gMembers;
}

void Guild::addMember(Character* c) {
	bool noMember = false;
	for (int i = 0; i < m_gCount; i++) {
		if (m_gMembers[i]->getName() != c->getName()) {
			noMember = true;
		}
	}

	if (noMember) {
		Character** temp = new Character* [m_gCount + 1];

		for (int i = 0; i < m_gCount; i++) {
			temp[i] = m_gMembers[i];
		}

		temp[m_gCount] = c;
		delete[] m_gMembers;
		m_gMembers = temp;
		m_gCount++;
	}
}

void Guild::removeMember(const std::string& name) {
	int index = -1;
	for (unsigned int i = 0; i < m_gCount; ++i) {
		if (m_gMembers[i]->getName() == name) {
			index = i;
			break;
		}
	}

	if (index == -1) return;

	Character** temp = new Character * [m_gCount - 1];
	for (unsigned int i = 0, j = 0; i < m_gCount; ++i) {
		if (i != index) {
			temp[j++] = m_gMembers[i];
		}
	}

	delete[] m_gMembers;
	m_gMembers = temp;
	--m_gCount;
}

//void Guild::removeMember(const std::string& name) {
//	int whoIndex = -1;
//	for (int i = 0; i < m_gCount; i++) {
//		if (m_gMembers[i]->getName() == name) {
//			whoIndex = i;
//			break;
//		}
//	}
//
//	if (whoIndex == -1) return; // not found
//
//	Character** temp = new Character * [m_gCount - 1];
//	int j = 0;
//	for (int i = 0; i < m_gCount; i++) {
//		if (i != whoIndex) {
//			temp[j++] = m_gMembers[i]; // just copy the pointer
//		}
//	}
//
//	Character** old = m_gMembers;
//	m_gMembers = temp;
//	delete[] old; // only delete the array, not the Characters
//	m_gCount--;
//}

Character* Guild::operator[](size_t idx) const {
	return m_gCount > 0u && idx < m_gCount ? m_gMembers[idx] : NULL;
}

void Guild::showMembers() const {
	cout << "[Guild] " << m_gName << endl;
	for (int i = 0; i < m_gCount; i++) {
		cout << m_gMembers[i]->getName() << endl;
	}
}
