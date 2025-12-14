#include "TableService.h"
#include "TableRepo.h" // Include TableRepo for auto-save
#include <iostream>
#include <algorithm>
#include <iomanip>

TableService::TableService() : tableRepo_(nullptr) {
    // Khởi tạo sẵn 25 bàn (B1-B25) + 1 takeaway (TA)
    for (int i = 1; i <= 25; ++i) {
        themBan("B" + std::to_string(i), TrangThaiBan::Empty);
    }
    // Thêm takeaway
    themBan("TA", TrangThaiBan::Empty);
}

void TableService::themBan(const std::string& maBan, TrangThaiBan trangThai) {
    // Kiểm tra xem bàn đã tồn tại chưa để tránh trùng lặp
    auto it = std::find_if(danhSachBan.begin(), danhSachBan.end(), [&](const Ban& ban) {
        return ban.getMaBan() == maBan;
    });

    if (it == danhSachBan.end()) {
        danhSachBan.emplace_back(maBan, trangThai);
    }
}

const std::vector<Ban>& TableService::getDanhSachBan() const {
    return danhSachBan;
}

Ban* TableService::timBanTheoMa(const std::string& maBan) {
    auto it = std::find_if(danhSachBan.begin(), danhSachBan.end(), [&](Ban& ban) {
        return ban.getMaBan() == maBan;
    });

    if (it != danhSachBan.end()) {
        return &(*it);
    }
    return nullptr;
}

bool TableService::capNhatTrangThaiBan(const std::string& maBan, TrangThaiBan trangThaiMoi) {
    auto it = std::find_if(danhSachBan.begin(), danhSachBan.end(), [&](Ban& ban) {
        return ban.getMaBan() == maBan;
    });

    if (it != danhSachBan.end()) {
        it->capNhatTrangThai(trangThaiMoi);
        // Auto-save after update
        if (tableRepo_) {
            tableRepo_->save();
        }
        return true;
    }
    return false; // Không tìm thấy bàn
}

void TableService::hienThiSoDoBan() const {
    std::cout << "\n===== SO DO BAN AN =====\n";
    for (const auto& ban : danhSachBan) {
        std::string trangThaiStr = (ban.getTrangThai() == TrangThaiBan::Empty) ? "Trống" : "Có khách";
        std::cout << "Ban " << std::left << std::setw(5) << ban.getMaBan()
                  << "| Trang thai: " << trangThaiStr << "\n";
    }
    std::cout << "========================\n";
}