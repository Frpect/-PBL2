#include "OrderRepo.h"
#include "FileStorage.h"
#include "OrderService.h"
#include "MenuService.h"
#include <iostream>
#include <sstream>
#include <chrono>
#include <iomanip>
#include <ctime>

using namespace Storage;

namespace Repo {
	static inline std::string pathJoin(const std::string& a, const std::string& b) {
		if (a.empty()) return b;
		if (a.back() == '/' || a.back() == '\\') return a + b;
		return a + "/" + b;
	}

	OrderRepo::OrderRepo(OrderService& order, MenuService* menuService, const std::string& dataDir)
		: order_(order), menuService_(menuService), dir_(dataDir) {}

	bool OrderRepo::load() {
		ensureDirectory(dir_);
		std::vector<std::string> lines;
		if (!readAllLines(pathJoin(dir_, "orders.txt"), lines)) return false;
		order_.clear();
		// Format:
		// id|trangthai|ngaythanhtoan|n (ngaythanhtoan có thể rỗng hoặc epoch time)
		// item: ten|gia|sl
		// Note: Bỏ qua field khách hàng (tạm thời không dùng)
		size_t i = 0;
		while (i < lines.size()) {
			const std::string& header = lines[i++];
			if (header.empty()) continue;
			std::istringstream hs(header);
			std::string idStr, trangThai, ngayThanhToanStr, nStr;
			if (!std::getline(hs, idStr, '|')) continue;
			// Backward compatibility: nếu có field khách hàng (old format), bỏ qua nó
			std::string temp;
			if (std::getline(hs, temp, '|')) {
				// Kiểm tra xem temp có phải là trạng thái không (nếu là số thì có thể là old format với khách hàng)
				// Nếu không phải là trạng thái hợp lệ, thì temp là khách hàng, lấy tiếp field sau
				bool isStatus = (temp == "Cho xu ly" || temp == "Cho thanh toan" || temp == "Dang chuan bi" || 
				                temp == "Cho giao don" || temp == "Chờ giao đơn" ||
				                temp == "Da hoan thanh" || temp == "Da huy" || temp == "Đã hoàn thành");
				if (isStatus) {
					trangThai = temp;
				} else {
					// temp là khách hàng (old format), lấy field tiếp theo là trạng thái
					if (!std::getline(hs, trangThai, '|')) continue;
				}
			} else {
				continue;
			}
			// Try to read ngayThanhToan (backward compatible: có thể không có)
			if (!std::getline(hs, ngayThanhToanStr, '|')) {
				// Old format: không có ngayThanhToan, nStr là field tiếp theo
				ngayThanhToanStr = "";
				nStr = "";
				// Try to read nStr from current position
				std::string remaining;
				if (std::getline(hs, remaining)) {
					nStr = remaining;
				}
			} else {
				// New format: có ngayThanhToan
				if (!std::getline(hs, nStr, '|')) continue;
			}
			int n = 0;
			try { n = std::stoi(nStr); } catch (...) { n = 0; }
			// Tạo đơn hàng với tên khách hàng rỗng (tạm thời bỏ qua)
			int id = order_.taoDonHang("");
			for (int k = 0; k < n && i < lines.size(); ++k, ++i) {
				std::istringstream is(lines[i]);
				std::string ten, giaStr, slStr;
				if (!std::getline(is, ten, '|')) continue;
				if (!std::getline(is, giaStr, '|')) continue;
				if (!std::getline(is, slStr, '|')) continue;
				int sl = 0; double gia = 0;
				try { gia = std::stod(giaStr); } catch (...) {}
				try { sl = std::stoi(slStr); } catch (...) {}
				
				// Try to find Mon from MenuService by name
				if (menuService_ && sl > 0) {
					Mon* foundMon = menuService_->layMonTheoTen(ten);
					if (foundMon) {
						// Use ID-based method to avoid dangling pointer issues
						order_.themMonVaoDonById(id, foundMon->id, sl);
					} else {
						// If not found in menu, skip this item
						std::cout << "[OrderRepo] Warning: Menu item '" << ten << "' not found in MenuService" << std::endl;
					}
				}
			}
			order_.capNhatTrangThai(id, trangThai);
			
			// Load ngayThanhToan nếu có
			if (!ngayThanhToanStr.empty()) {
				try {
					// Try to parse as epoch time (seconds since 1970)
					long long epochSeconds = std::stoll(ngayThanhToanStr);
					auto timePoint = std::chrono::system_clock::from_time_t(epochSeconds);
					order_.setNgayThanhToan(id, timePoint);
				} catch (...) {
					// If parsing fails, try ISO format: "YYYY-MM-DD HH:MM:SS"
					try {
						std::tm tm = {};
						std::istringstream ss(ngayThanhToanStr);
						ss >> std::get_time(&tm, "%Y-%m-%d %H:%M:%S");
						if (!ss.fail()) {
							auto timePoint = std::chrono::system_clock::from_time_t(std::mktime(&tm));
							order_.setNgayThanhToan(id, timePoint);
						}
					} catch (...) {
						// Ignore if parsing fails
					}
				}
			}
		}
		return true;
	}

	bool OrderRepo::save() const {
		ensureDirectory(dir_);
		auto ds = order_.getDanhSachDonHang();
		std::vector<std::string> lines;
		for (const auto& d : ds) {
			const auto& items = d.getDanhSachMon();
			std::ostringstream h;
			// Format: id|trangthai|ngaythanhtoan|n (bỏ qua field khách hàng)
			h << d.getMaDonHang() << "|" << d.getTrangThai() << "|";
			
			// Save ngayThanhToan_ nếu có (chỉ cho đơn đã hoàn thành)
			std::string ngayThanhToanStr = "";
			try {
				auto ngayThanhToan = d.getNgayThanhToan();
				auto defaultTime = std::chrono::system_clock::time_point{};
				// Only save if ngayThanhToan_ has been set (not default)
				if (ngayThanhToan != defaultTime) {
					auto timeSinceEpoch = std::chrono::system_clock::to_time_t(ngayThanhToan);
					ngayThanhToanStr = std::to_string(timeSinceEpoch);
				}
			} catch (...) {
				// Ignore if getter doesn't exist or fails
			}
			
			h << ngayThanhToanStr << "|" << items.size();
			lines.push_back(h.str());
			for (const auto& it : items) {
				std::ostringstream is;
				is << it.tenMon << "|" << it.gia << "|" << it.soLuong;
				lines.push_back(is.str());
			}
		}
		return writeAllLines(pathJoin(dir_, "orders.txt"), lines);
	}
}


