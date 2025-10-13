/*
Citation and Sources...
Assignment 2
Module: Team
Filename: Team.cpp
Author: VJ Daniel Uy
Date: 10/12/2025
-----------------------------------------------------------
I declare that this submission is the result of my
own work and I only copied the code that my professor provided to complete my assignments.
This submitted piece of work has not been shared with any other student or 3rd party content provider.
-----------------------------------------------------------
*/
#ifndef SENECA_TEAM_H
#define SENECA_TEAM_H
#include "character.h"

static int const MAX_TEAM_MEMBER = 5;

namespace seneca {
	class Team {
		std::string m_teamName;
		Character** m_members{};
		unsigned int m_teamCount;

	public:
		Team();
		Team(const char* name);

		//Rule of Five
		Team(const Team& src);
		Team& operator=(const Team& src);
		Team(Team&& src) noexcept;
		Team& operator=(Team&& src) noexcept;
		~Team();

		void addMember(const Character* c);
		void removeMember(const std::string& c);
		Character* operator[](size_t idx);
		void showMembers() const;

	};
}
#endif // !SENECA_TEAM_H
