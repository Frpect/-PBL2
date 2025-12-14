#ifndef KHACHHANG_H
#define KHACHHANG_H

#include "User.h"
#include "DonHang.h"
#include <vector>
#include <string>
#include <chrono>

// Customer tier enum
enum class CustomerTier {
    NONE,     // No tier (< 500k)
    SILVER,   // ≥500k, 3% discount
    GOLD,     // ≥1.5M, 5% discount
    PLATINUM, // ≥3M, 7% discount
    DIAMOND   // ≥6M, 10% discount
};

class KhachHang : public User {
private:
    std::string maKhachHang_;
    int diemTieuDung_;
    std::string hangThanhVien_;
    std::vector<DonHang> lichSuDon_;

    static int idCounter_; // biến static để sinh mã tự động

public:
    KhachHang() = default;

    // Constructor 3 tham số (mới) - tự động sinh mã khách hàng
    KhachHang(std::string ten, std::string sdt, std::string gt);

    // Constructor 4 tham số cho việc đăng ký
    KhachHang(std::string username, std::string password, std::string hoTen, std::string sdt, std::string gt);

    void datMon(const DonHang& don);
    void thanhToan(DonHang& don);
    virtual std::string xemThongTin() const override;

    // Getter
    std::string getMaKhachHang() const;
    const std::vector<DonHang>& getLichSuDon() const;
    
    // Customer tier methods
    double getSpentLast12Months() const;  // Calculate total spending from last 12 months (rolling window)
    CustomerTier getCurrentTier() const;  // Get current tier based on spending
    CustomerTier getNextTier() const;     // Get next tier (or DIAMOND if already at max)
    int getDiscountByTier() const;        // Get discount percentage for current tier (0-10)
    double getAmountToNextTier() const;   // Calculate amount needed to reach next tier
    std::string getTierName() const;      // Get tier name as string (Silver, Gold, etc.)
};

#endif
