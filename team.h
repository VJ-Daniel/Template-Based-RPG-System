#ifndef SENECA_TEAM_H
#define SENECA_TEAM_H
#include "character.h"

static int const MAX_TEAM_MEMBER = 4;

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
