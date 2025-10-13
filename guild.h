/*
Citation and Sources...
Assignment 2
Module: Guild
Filename: guild.h
Author: VJ Daniel Uy
Date: 10/12/2025
-----------------------------------------------------------
I declare that this submission is the result of my
own work and I only copied the code that my professor provided to complete my assignments.
This submitted piece of work has not been shared with any other student or 3rd party content provider.
-----------------------------------------------------------
*/
#ifndef SENECA_GUILD_H
#define SENECA_GUILD_H
#include <string>
#include <iostream> 

static int const MAX_GUILD_MEMBER = 5;
class Character;
namespace seneca {
	class Guild {
		std::string m_gName;
		Character** m_gMembers;
		unsigned int m_gCount;

	public:
		Guild();
		Guild(const char* name);
		//RUle of Five
		Guild(Guild& src);
		Guild& operator=(const Guild& src);

		Guild(Guild&& src) noexcept;
		Guild& operator=(Guild&& src) noexcept;
		~Guild();

		void addMember(Character* c);
		void removeMember(const std::string& c);
		Character* operator[](size_t idx) const;
		void showMembers() const;
	};
}
#endif // !SENECA_GUILD_H
