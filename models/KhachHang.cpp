#include "KhachHang.h"
#include <sstream>
#include <iostream>
#include <algorithm>
#include <chrono>
#include <cmath>

void KhachHang::datMon(const DonHang& don) {
    lichSuDon_.push_back(don);
    std::cout << "Khach hang " << hoTen_ << " da dat don hang: " << don.getMaDonHang() << "\n";
}

void KhachHang::thanhToan(DonHang& don) {
    double tong = don.tinhTongTien();
    std::cout << "Thanh toan don hang " << don.getMaDonHang() << " tong: " << tong << " VND\n";
    diemTieuDung_ += static_cast<int>(tong / 100000); // cứ 100k = 1 điểm
}

std::string KhachHang::xemThongTin() const {
    std::ostringstream os;
    os << User::xemThongTin() << "\n"
       << "Ma KH: " << maKhachHang_ << "\n"
       << "Diem tich luy: " << diemTieuDung_ << "\n"
       << "Hang thanh vien: " << hangThanhVien_;
    return os.str();
}
std::string KhachHang::getMaKhachHang() const {
    return maKhachHang_;
}
int KhachHang::idCounter_ = 0;
KhachHang::KhachHang(std::string ten, std::string sdt, std::string gt)
    : User(ten, sdt, gt), diemTieuDung_(0), hangThanhVien_("Thuong")
{
    idCounter_++;
    maKhachHang_ = "KH" + std::to_string(idCounter_);
}

KhachHang::KhachHang(std::string username, std::string password, std::string hoTen, std::string sdt, std::string gt)
    : User(username, password, hoTen, sdt, gt, Role::KHACH_HANG),
      diemTieuDung_(0), hangThanhVien_("Thuong")
{
    idCounter_++;
    maKhachHang_ = "KH" + std::to_string(idCounter_);
}

const std::vector<DonHang>& KhachHang::getLichSuDon() const
{
    return lichSuDon_;
}

// Tier threshold constants (in VND)
static const double TIER_SILVER_THRESHOLD = 500000.0;    // 500k
static const double TIER_GOLD_THRESHOLD = 1500000.0;     // 1.5M
static const double TIER_PLATINUM_THRESHOLD = 3000000.0; // 3M
static const double TIER_DIAMOND_THRESHOLD = 6000000.0;  // 6M

double KhachHang::getSpentLast12Months() const {
    auto now = std::chrono::system_clock::now();
    // Calculate 12 months ago more accurately
    auto nowTime = std::chrono::system_clock::to_time_t(now);
    std::tm* nowTm = std::localtime(&nowTime);
    
    // Subtract 12 months
    int year = nowTm->tm_year;
    int month = nowTm->tm_mon;
    month -= 11; // Subtract 11 months (to get 12 months total)
    if (month < 0) {
        month += 12;
        year--;
    }
    nowTm->tm_year = year;
    nowTm->tm_mon = month;
    
    auto twelveMonthsAgo = std::chrono::system_clock::from_time_t(std::mktime(nowTm));
    
    double total = 0.0;
    
    for (const auto& don : lichSuDon_) {
        // Check if order has been paid (has payment date)
        auto ngayThanhToan = don.getNgayThanhToan();
        auto defaultTime = std::chrono::system_clock::time_point{};
        
        // Only count orders that have been paid and are within last 12 months
        if (ngayThanhToan != defaultTime && ngayThanhToan >= twelveMonthsAgo) {
            // Check if order status indicates it was completed/paid
            std::string trangThai = don.getTrangThai();
            if (trangThai == "Da thanh toan" || trangThai == "Đã hoàn thành" || trangThai == "Da hoan thanh") {
                total += don.tinhTongTien();
            }
        }
    }
    
    return total;
}

CustomerTier KhachHang::getCurrentTier() const {
    double spent = getSpentLast12Months();
    
    if (spent >= TIER_DIAMOND_THRESHOLD) {
        return CustomerTier::DIAMOND;
    } else if (spent >= TIER_PLATINUM_THRESHOLD) {
        return CustomerTier::PLATINUM;
    } else if (spent >= TIER_GOLD_THRESHOLD) {
        return CustomerTier::GOLD;
    } else if (spent >= TIER_SILVER_THRESHOLD) {
        return CustomerTier::SILVER;
    } else {
        return CustomerTier::NONE;
    }
}

CustomerTier KhachHang::getNextTier() const {
    CustomerTier current = getCurrentTier();
    
    switch (current) {
        case CustomerTier::NONE:
            return CustomerTier::SILVER;
        case CustomerTier::SILVER:
            return CustomerTier::GOLD;
        case CustomerTier::GOLD:
            return CustomerTier::PLATINUM;
        case CustomerTier::PLATINUM:
            return CustomerTier::DIAMOND;
        case CustomerTier::DIAMOND:
            return CustomerTier::DIAMOND; // Already at max tier
        default:
            return CustomerTier::SILVER;
    }
}

int KhachHang::getDiscountByTier() const {
    CustomerTier tier = getCurrentTier();
    
    switch (tier) {
        case CustomerTier::SILVER:
            return 3;
        case CustomerTier::GOLD:
            return 5;
        case CustomerTier::PLATINUM:
            return 7;
        case CustomerTier::DIAMOND:
            return 10;
        default:
            return 0; // No discount for NONE tier
    }
}

double KhachHang::getAmountToNextTier() const {
    CustomerTier current = getCurrentTier();
    CustomerTier next = getNextTier();
    
    // If already at Diamond (max tier), return 0 (cannot go higher)
    if (current == CustomerTier::DIAMOND && next == CustomerTier::DIAMOND) {
        return 0.0;
    }
    
    double spent = getSpentLast12Months();
    double nextThreshold = 0.0;
    
    switch (next) {
        case CustomerTier::SILVER:
            nextThreshold = TIER_SILVER_THRESHOLD;
            break;
        case CustomerTier::GOLD:
            nextThreshold = TIER_GOLD_THRESHOLD;
            break;
        case CustomerTier::PLATINUM:
            nextThreshold = TIER_PLATINUM_THRESHOLD;
            break;
        case CustomerTier::DIAMOND:
            nextThreshold = TIER_DIAMOND_THRESHOLD;
            break;
        default:
            return 0.0;
    }
    
    double needed = nextThreshold - spent;
    return std::max(0.0, needed); // Don't return negative values
}

std::string KhachHang::getTierName() const {
    CustomerTier tier = getCurrentTier();
    
    switch (tier) {
        case CustomerTier::SILVER:
            return "Silver";
        case CustomerTier::GOLD:
            return "Gold";
        case CustomerTier::PLATINUM:
            return "Platinum";
        case CustomerTier::DIAMOND:
            return "Diamond";
        default:
            return "None";
    }
}
