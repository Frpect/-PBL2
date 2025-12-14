#ifndef DONHANG_H
#define DONHANG_H

#include <chrono>
#include <string>
#include <vector>
#include <sstream>

struct MonGoi {
    std::string tenMon;
    double gia;
    int soLuong;
    std::string trangThai;
};

class DonHang {
private:
    std::string maDon_;
    std::string maBan_;
    std::string maNhanVien_;
    std::string customerPhone_;  // Số điện thoại khách hàng
    std::string trangThai_;
    std::string phuongThucThanhToan_;
    std::chrono::system_clock::time_point ngayTao_;
    std::chrono::system_clock::time_point ngayThanhToan_;
    std::vector<MonGoi> danhSachMon_;

public:
    DonHang() = default;
    DonHang(std::string maDon, std::string maBan, std::string maNV);

    void themMon(const MonGoi& mon);
    double tinhTongTien() const;
    void capNhatTrangThai(const std::string& tt);
    const std::string& getTrangThai() const;
    std::string xemChiTiet() const;
    std::string danhSachDonHang() const;
    const std::string& getMaDonHang() const;
    const std::string& getMaBan() const;
    void setMaBan(const std::string& maBan);
    const std::chrono::system_clock::time_point& getNgayTao() const;
    const std::chrono::system_clock::time_point& getNgayThanhToan() const;
    void setPhuongThucThanhToan(const std::string& phuongThuc);
    void setNgayThanhToan(const std::chrono::system_clock::time_point& time);
    void setCustomerPhone(const std::string& phone);
    const std::string& getCustomerPhone() const;
    const std::vector<MonGoi>& getDanhSachMon() const;
};

#endif
