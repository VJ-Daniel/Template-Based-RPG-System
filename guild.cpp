/*
Citation and Sources...
Assignment 2
Module: Guild
Filename: guild.cpp
Author: VJ Daniel Uy
Date: 10/12/2025
-----------------------------------------------------------
I declare that this submission is the result of my
own work and I only copied the code that my professor provided to complete my assignments.
This submitted piece of work has not been shared with any other student or 3rd party content provider.
-----------------------------------------------------------
*/
#include <string>
#include "character.h"
#include "guild.h"

using namespace std;
using namespace seneca;

Guild::Guild() : m_gName{}, m_gMembers(nullptr), m_gCount(0u) {
	m_gMembers = new Character * [MAX_GUILD_MEMBER] {};
}

Guild::Guild(const char* name) : m_gName(name), m_gMembers(nullptr), m_gCount(0u) {
	m_gMembers = new Character * [MAX_GUILD_MEMBER] {};
}

Guild::Guild(Guild& src) {
	m_gCount = src.m_gCount;
	m_gName = src.m_gName;

	if (src.m_gMembers != nullptr) {
		m_gMembers = new Character * [m_gCount];

		for (unsigned int i = 0; i < m_gCount; i++) {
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
			for (unsigned int i = 0; i < m_gCount; i++) {
				m_gMembers[i] = src.m_gMembers[i];
			}
		}
		else {
			m_gMembers = nullptr;
		}
	}

	return *this;
}

Guild::Guild(Guild&& src) noexcept
	: m_gName(src.m_gName),
	m_gMembers(src.m_gMembers),
	m_gCount(src.m_gCount)
{
	src.m_gName.clear();
	src.m_gMembers = nullptr;
	src.m_gCount = 0;
}

Guild& Guild::operator=(Guild&& src) noexcept {
	if (this != &src) {
		delete[] m_gMembers;

		m_gCount = src.m_gCount;
		m_gName = src.m_gName;
		m_gMembers = src.m_gMembers;

		src.m_gName.clear();
		src.m_gCount = 0;
		src.m_gMembers = nullptr;

	}
	return *this;
}

Guild::~Guild() {
	delete[] m_gMembers;
}

void Guild::addMember(Character* c) {
	bool alreadyExists = false;
	for (unsigned int i = 0; i < m_gCount; i++) {
		if (m_gMembers[i] == c) { 
			alreadyExists = true;
			break;
		}
	}

	if (!alreadyExists) {
		Character** temp = new Character * [m_gCount + 1];

		for (unsigned int i = 0; i < m_gCount; i++) {
			temp[i] = m_gMembers[i];
		}
		c->setHealthMax(c->getHealthMax() + 300);
		c->setHealth(c->getHealthMax());

		temp[m_gCount] = c;
		delete[] m_gMembers;
		m_gMembers = temp;
		++m_gCount;
	}
}


void Guild::removeMember(const std::string& name) {
	bool found = false;
	unsigned int whoIndex;

	for (unsigned int i = 0; i < m_gCount; ++i) {
		if (m_gMembers[i]->getName() == name) {
			found = true;
			whoIndex = i;
			break;
		}
	}

	if (found) {

		Character* original = m_gMembers[whoIndex];
		original->setHealthMax(original->getHealthMax() - 300);
		if (original->getHealth() > original->getHealthMax())
			original->setHealth(original->getHealthMax());

		Character** temp = new Character * [m_gCount - 1];
		for (unsigned int i = 0, j = 0; i < m_gCount; ++i) {
			if (i != whoIndex) {
				temp[j++] = m_gMembers[i];
			}
		}

		delete[] m_gMembers;
		m_gMembers = temp;
		--m_gCount;
	}
}


seneca::Character* Guild::operator[](size_t idx) const {
	return m_gCount > 0u && idx < m_gCount ? m_gMembers[idx] : NULL;
}

void Guild::showMembers() const {
	if (!m_gName.empty() || m_gMembers != nullptr || m_gCount > 0) {
		cout << "[Guild] " << m_gName << endl;
		for (unsigned i = 0; i < m_gCount; i++) {
			cout << "    "
				<< i + 1 << ": "
				<< *m_gMembers[i]
				<< endl;
		}
	}
	else {
		cout << "No guild." << endl;
	}

}
