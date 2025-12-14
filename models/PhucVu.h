#ifndef PHUCVU_H
#define PHUCVU_H

#include "NhanSu.h"
#include "DonHang.h"
#include <vector>
#include <string>

// Forward declaration
class OrderService;
class TableService;

// Struct để lưu thông tin đơn hàng cần phục vụ
struct DonHangCanPhucVu {
    int idDon;
    std::string maBan;  // Mã bàn (có thể là "B1", "B2", "TA", hoặc "B1,B2" nếu gộp bàn)
    std::string tenKhachHang;
    double tongTien;
};

class PhucVu : public NhanSu {
private:
    std::vector<DonHangCanPhucVu> danhSachDonCanPhucVu_;  // Danh sách đơn hàng đã nấu xong, cần phục vụ

public:
    PhucVu() = default;
    // Constructor tiện lợi để tạo PhucVu từ thông tin đăng ký
    PhucVu(std::string username, std::string password, std::string hoTen, std::string sdt, std::string gt, std::string ca, double luong);

    // Nhận đơn hàng từ bếp (khi bếp đã hoàn thành)
    void nhanDonTuBep(int idDon, const std::string& maBan, const std::string& tenKhachHang, double tongTien);
    
    // Xác nhận đã phục vụ đơn hàng (đem món lên bàn)
    bool xacNhanDaPhucVu(int idDon, OrderService* orderService = nullptr);
    
    // Lấy danh sách đơn hàng cần phục vụ
    const std::vector<DonHangCanPhucVu>& getDanhSachDonCanPhucVu() const;
    
    // Xem thông tin phục vụ
    std::string xemThongTin() const override;
    
    // Hiển thị danh sách đơn hàng cần phục vụ
    void hienThiDanhSachDonCanPhucVu() const;
};

#endif

