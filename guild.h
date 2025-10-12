#ifndef SENECA_GUILD_H
#define SENECA_GUILD_H

static int const MAX_GUILD_MEMBER = 5;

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
