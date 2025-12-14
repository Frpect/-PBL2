#include "TableRepo.h"
#include "FileStorage.h"
#include "TableService.h"
#include "Ban.h"
#include <sstream>

using namespace Storage;

namespace Repo {
	static inline std::string pathJoin(const std::string& a, const std::string& b) {
		if (a.empty()) return b;
		if (a.back() == '/' || a.back() == '\\') return a + b;
		return a + "/" + b;
	}

	TableRepo::TableRepo(TableService& table, const std::string& dataDir)
		: table_(table), dir_(dataDir) {}

	bool TableRepo::load() {
		ensureDirectory(dir_);
		std::vector<std::string> lines;
		if (!readAllLines(pathJoin(dir_, "tables.txt"), lines)) {
			// File doesn't exist, use default (all empty)
			return true;
		}
		
		for (const auto& line : lines) {
			if (line.empty()) continue;
			// Format: maBan|trangThai|maDonHang
			// trangThai: 0=Empty, 1=Taken
			std::istringstream iss(line);
			std::string maBan, trangThaiStr, maDonHang;
			if (!std::getline(iss, maBan, '|')) continue;
			if (!std::getline(iss, trangThaiStr, '|')) continue;
			if (!std::getline(iss, maDonHang, '|')) maDonHang = "";
			
			int trangThaiVal = 0;
			try { trangThaiVal = std::stoi(trangThaiStr); } catch (...) { continue; }
			
			TrangThaiBan trangThai = (trangThaiVal == 1) ? TrangThaiBan::Taken : TrangThaiBan::Empty;
			
			// Update table status
			table_.capNhatTrangThaiBan(maBan, trangThai);
		}
		return true;
	}

	bool TableRepo::save() const {
		ensureDirectory(dir_);
		auto ds = table_.getDanhSachBan();
		std::vector<std::string> lines;
		lines.reserve(ds.size());
		for (const auto& ban : ds) {
			std::ostringstream oss;
			// Format: maBan|trangThai|maDonHang
			// trangThai: 0=Empty, 1=Taken
			int trangThaiVal = (ban.getTrangThai() == TrangThaiBan::Taken) ? 1 : 0;
			oss << ban.getMaBan() << "|" << trangThaiVal << "|";
			// Note: maDonHang is not stored in Ban model yet, so leave empty for now
			oss << "";
			lines.push_back(oss.str());
		}
		return writeAllLines(pathJoin(dir_, "tables.txt"), lines);
	}
}

