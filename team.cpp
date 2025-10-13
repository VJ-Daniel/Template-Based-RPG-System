/*
Citation and Sources...
Assignment 1
Module: Team
Filename: team.cpp
Author: VJ Daniel Uy
Date: 10/12/2025
-----------------------------------------------------------
I declare that this submission is the result of my
own work and I only copied the code that my professor provided to complete my assignments.
This submitted piece of work has not been shared with any other student or 3rd party content provider.
-----------------------------------------------------------
*/
#include <string>
#include "team.h"
#include "character.h"
using namespace std;
using namespace seneca;

Team::Team() : m_teamName{}, m_members(nullptr), m_teamCount(0u) {
	m_members = new Character * [MAX_TEAM_MEMBER] {};
}

Team::Team(const char* c): m_teamName(c), m_members(nullptr), m_teamCount(0u){
	m_members = new Character * [MAX_TEAM_MEMBER] {};
}

Team::Team(const Team& src) {
	m_teamCount = src.m_teamCount;
	m_teamName = src.m_teamName;
	
	if (src.m_members != nullptr) {
		m_members = new Character*[m_teamCount];

		for (unsigned int i = 0; i < m_teamCount; i++) {
			m_members[i] = src.m_members[i]->clone();
		}
	}
	else {
		m_members = nullptr;
	}
}

Team& Team::operator=(const Team& src) {
	if (this != &src) {
		for (unsigned int i = 0; i < m_teamCount; ++i)
			delete m_members[i];
		delete[] m_members;
		m_members = nullptr;

		m_teamCount = src.m_teamCount;
		m_teamName = src.m_teamName;

		if (src.m_members != nullptr) {
			m_members = new Character*[m_teamCount];

			for (unsigned int i = 0; i < m_teamCount; i++) {
				m_members[i] = src.m_members[i]->clone();
			}
		}
		else {
			m_members = nullptr;
		}
	}

	return *this;
}

Team::Team(Team&& src) noexcept
	: m_teamName(src.m_teamName), 
	m_members(src.m_members),  
	m_teamCount(src.m_teamCount)
{
	src.m_teamName.clear();
	src.m_members = nullptr;
	src.m_teamCount = 0;
}

Team& Team::operator=(Team&& src) noexcept{
	if (this != &src) {
		for (unsigned int i = 0; i < m_teamCount; ++i)
			delete m_members[i];
		delete[] m_members;

		m_teamName = src.m_teamName;
		m_teamCount = src.m_teamCount;
		m_members = src.m_members;

		src.m_teamCount = 0u;
		src.m_teamName.clear();
		src.m_members = nullptr;
	}
	return *this;
}

Team::~Team() {
	for (unsigned int i = 0; i < m_teamCount; ++i)
		delete m_members[i];
	delete[] m_members;
}

void Team::addMember(const Character* c) {
	bool alreadyExists = false;
	for (unsigned int i = 0; i < m_teamCount; i++) {
		if (m_members[i]->getName() == c->getName()) {
			alreadyExists = true;
			break;
		}
	}

	if (!alreadyExists) {
		Character** temp = new Character * [m_teamCount + 1];
		for (unsigned int i = 0; i < m_teamCount; i++) {
			temp[i] = m_members[i];
		}
		temp[m_teamCount] = c->clone(); 
		delete[] m_members; 
		m_members = temp;
		++m_teamCount;
	}
}

void Team::removeMember(const std::string& c) {
	bool found = false;
	unsigned int whoIndex;

	for (unsigned int i = 0; i < m_teamCount; i++) {
		if (m_members[i]->getName() == c) {
			found = true;
			whoIndex = i;
			break;
		}
	}

	if (found) {
		Character** temp = new Character * [m_teamCount - 1];
		unsigned int j = 0;
		for (unsigned int i = 0; i < m_teamCount; i++) {
			if (i != whoIndex) {
				temp[j++] = m_members[i]; 
			}
			else {
				delete m_members[i]; 
			}
		}

		delete[] m_members; 
		m_members = temp;
		--m_teamCount;
	}
}
Character* Team::operator[](size_t idx) {
	return m_teamCount > 0u && idx < m_teamCount ? m_members[idx] : NULL;
}

void Team::showMembers() const {

	if (!m_teamName.empty() || m_members != nullptr || m_teamCount > 0) {
		cout << "[Team] " << m_teamName << endl;
		for (unsigned int i = 0; i < m_teamCount; i++) {
			cout << "    "
				<< i + 1 << ": "
				<< *m_members[i]
				<< endl;
		}
	}
	else {
		cout << "No team." << endl;
	}
}