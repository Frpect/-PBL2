#ifndef STORAGE_ORDERREPO_H
#define STORAGE_ORDERREPO_H

#include <string>

class OrderService;
class MenuService;

namespace Repo {
	class OrderRepo {
	public:
		explicit OrderRepo(OrderService& order, MenuService* menuService = nullptr, const std::string& dataDir = "data");
		bool load();
		bool save() const;
	private:
		OrderService& order_;
		MenuService* menuService_;
		std::string dir_;
	};
}

#endif

