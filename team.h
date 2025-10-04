#ifndef SENECA_TEAM_H
#define SENECA_TEAM_H

static int const MAX_TEAM_MEMBER = 4;

namespace seneca {
	class Team {
		Character* m_members{};
		unsigned int teamCount;

	public:
		Team();
		Team(const char* name);

		//Rule of Five
		Team(const Team& src);
		Team& operator=(Team& src);
		Team(const Team&& src);
		Team& operator=(Team&& src);
		~Team();

		void addMember(const Character* c);
		void removeMember(const std::string& c);
		Character* operator[](size_t idx);
		void showMember() const;
	};
}
#endif // !SENECA_TEAM_H
