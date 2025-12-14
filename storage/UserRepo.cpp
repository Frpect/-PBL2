#include "UserRepo.h"
#include "FileStorage.h"
#include "AuthService.h"
#include "KhachHang.h"
#include "ThuNgan.h"
#include "PhucVu.h"
#include "NhanVienBep.h"
#include "QuanLy.h"
#include <sstream>

using namespace Storage;

namespace Repo {
	static inline std::string pathJoin(const std::string& a, const std::string& b) {
		if (a.empty()) return b;
		if (a.back() == '/' || a.back() == '\\') return a + b;
		return a + "/" + b;
	}

	UserRepo::UserRepo(AuthService& auth, const std::string& dataDir)
		: auth_(auth), dir_(dataDir) {}

	bool UserRepo::load() {
		ensureDirectory(dir_);
		std::vector<std::string> lines;
		if (!readAllLines(pathJoin(dir_, "users.txt"), lines)) return false;
		for (const auto& line : lines) {
			if (line.empty()) continue;
			// username|password|role|hoten|sdt|gioitinh
			std::istringstream iss(line);
			std::string username, password, roleStr, hoten, sdt, gt;
			if (!std::getline(iss, username, '|')) continue;
			if (!std::getline(iss, password, '|')) continue;
			if (!std::getline(iss, roleStr, '|')) continue;
			if (!std::getline(iss, hoten, '|')) continue;
			if (!std::getline(iss, sdt, '|')) continue;
			if (!std::getline(iss, gt, '|')) gt = "";
			int roleVal = 0;
			try { roleVal = std::stoi(roleStr); } catch (...) { continue; }
			// Role mapping: 0=Guest (not stored), 1=Cashier (ThuNgan), 2=Waitress (PhucVu), 3=Chef, 4=Manager
			if (roleVal == 1) {
				auth_.registerUser(std::make_unique<ThuNgan>(username, password, hoten, sdt, gt, "Ca mac dinh", 7000000));
			} else if (roleVal == 2) {
				auth_.registerUser(std::make_unique<PhucVu>(username, password, hoten, sdt, gt, "Ca mac dinh", 7000000));
			} else if (roleVal == 3) {
				auth_.registerUser(std::make_unique<NhanVienBep>(username, password, hoten, sdt, gt, "Bep Chinh", 9000000));
			} else if (roleVal == 4) {
				auth_.registerUser(std::make_unique<QuanLy>(username, password, hoten, sdt, gt, "Ca mac dinh", 12000000));
			}
			// roleVal == 0 (Guest) không cần lưu vì Guest không đăng nhập
		}
		return true;
	}

	bool UserRepo::save() const {
		ensureDirectory(dir_);
		std::vector<std::string> lines;
		auto all = auth_.getAllUsers();
		lines.reserve(all.size());
		for (auto* u : all) {
			int roleVal = 0;
			// Map User type to role number: 1=Cashier (ThuNgan), 2=Waitress (PhucVu), 3=Chef, 4=Manager
			// Use const_cast since we only need to identify the type, not modify the object
			const ThuNgan* thuNgan = dynamic_cast<const ThuNgan*>(u);
			const PhucVu* phucVu = dynamic_cast<const PhucVu*>(u);
			const NhanVienBep* nhanVienBep = dynamic_cast<const NhanVienBep*>(u);
			const QuanLy* quanLy = dynamic_cast<const QuanLy*>(u);
			
			if (thuNgan) {
				roleVal = 1; // Cashier (ThuNgan)
			} else if (phucVu) {
				roleVal = 2; // Waitress (PhucVu)
			} else if (nhanVienBep) {
				roleVal = 3; // Chef
			} else if (quanLy) {
				roleVal = 4; // Manager
			}
			// roleVal == 0 (Guest) không lưu vì Guest không đăng nhập
			
			if (roleVal > 0) { // Chỉ lưu các role cần đăng nhập
				std::ostringstream oss;
				oss << u->getUsername() << "|" << u->getPassword() << "|" << roleVal
				    << "|" << u->getHoTen() << "|" << u->getSDT() << "|" << u->getGioiTinh();
				lines.push_back(oss.str());
			}
		}
		return writeAllLines(pathJoin(dir_, "users.txt"), lines);
	}
}


