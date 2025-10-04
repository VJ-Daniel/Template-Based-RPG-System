#ifndef SENECA_GUILD_H
#define SENECA_GUILD_H

namespace seneca {
	class Guild {
		Character* m_gMembers;

	public:
		Guild();

		//RUle of Five
		Guild(Guild& src);
		Guild& operator=(Guild&& src);
		Guild(Guild&& src);
		Guild& operator=(Guild&& src);
		~Guild();

		void addMember(Character* c);
		void removeMember(const std::string& c);
		Character* operator[](size_t idx) const;
		void showMembers() const;
	};
}
#endif // !SENECA_GUILD_H
