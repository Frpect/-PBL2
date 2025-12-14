#ifndef STORAGE_TABLEREPO_H
#define STORAGE_TABLEREPO_H

#include <string>

class TableService;

namespace Repo {
	class TableRepo {
	public:
		explicit TableRepo(TableService& table, const std::string& dataDir = "data");
		bool load();
		bool save() const;
	private:
		TableService& table_;
		std::string dir_;
	};
}

#endif

