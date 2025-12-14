#ifndef ORDERSERVICE_H
#define ORDERSERVICE_H

#include <string>
#include <vector>
#include <optional>
#include <unordered_map>
#include <chrono>
#include "DonHang.h"  // Thêm include để chuyển đổi

// Forward declare Mon (được định nghĩa trong MenuService.h)
struct Mon;
class MenuService;

namespace Repo {
    class OrderRepo;
}

// Enum cho trạng thái đơn hàng
enum class TrangThaiDonHang {
    ChoXuLy,        // Chờ xử lý
    ChoThanhToan,   // Chờ thanh toán
    DangChuanBi,    // Đang chuẩn bị
    ChoGiaoDon,     // Chờ giao đơn (mới từ bếp, chờ phục vụ)
    DaHoanThanh,    // Đã hoàn thành
    DaHuy           // Đã hủy
};

class OrderService {
private:
    // Local order item stores menu item ID for reference
    struct OrderItem {
        int monId; // ID of menu item (looked up via MenuService)
        int soLuong;
    };

    // Local DonHang for OrderService (distinct from models::DonHang)
    struct DonHang {
        int id;
        std::string tenKhachHang;
        std::string customerPhone;  // Số điện thoại khách hàng
        std::string maBan;  // Mã bàn (có thể là "B1", "B2", "TA", hoặc "B1,B2" nếu gộp bàn)
        std::vector<OrderItem> danhSachMon;
        double tongTien;
        TrangThaiDonHang trangThai;
        std::string phuongThucThanhToan;
        std::chrono::system_clock::time_point ngayThanhToan_;  // Thời gian thanh toán (chỉ set khi đã hoàn thành)
    };

    std::vector<DonHang> danhSachDonHang;
    int nextId;
    MenuService* menuService_; // Pointer to MenuService for looking up menu items
    Repo::OrderRepo* orderRepo_;  // Pointer to repo for auto-save

    double tinhTongTien(const DonHang& donHang) const;
    
    // Helper để chuyển đổi sang models::DonHang
    ::DonHang chuyenDoi(const DonHang& don) const;
    
    // Helper functions để chuyển đổi giữa enum và string
    static std::string trangThaiToString(TrangThaiDonHang trangThai);
    static TrangThaiDonHang stringToTrangThai(const std::string& trangThaiStr);

public:
    OrderService();
    void setMenuService(MenuService* menuService) { menuService_ = menuService; }
    void setOrderRepo(Repo::OrderRepo* repo) { orderRepo_ = repo; }

    int taoDonHang(const std::string& tenKhachHang, const std::string& customerPhone = "");
    bool themMonVaoDon(int idDonHang, Mon* mon, int soLuong); // Keep for backward compatibility
    bool themMonVaoDonById(int idDonHang, int monId, int soLuong); // New method using ID
    bool xoaMonKhoiDon(int idDonHang, int idMon);
    bool capNhatSoLuong(int idDonHang, int idMon, int soLuongMoi);
    bool capNhatTrangThai(int idDonHang, const std::string& trangThaiMoi);
    bool capNhatTrangThai(int idDonHang, TrangThaiDonHang trangThaiMoi);
    bool capNhatMaBan(int idDonHang, const std::string& maBan);
    bool capNhatPhuongThucThanhToan(int idDonHang, const std::string& phuongThuc);
    void setNgayThanhToan(int idDonHang, const std::chrono::system_clock::time_point& time);
    std::vector<std::string> getDanhSachThongTinDonHang() const;
    std::optional<int> timDonHangTheoId(const std::string& tenKhach) const;
    bool xoaDonHang(int idDonHang);
    ::DonHang layDonHang(int id) const;
    std::string layTenKhachHang(int idDon) const;  // Lấy tên khách hàng từ ID đơn
    void clear();

    // Hooks for persistence (export only; limited import in OrderRepo)
    std::vector<::DonHang> exportAll() const { return getDanhSachDonHang(); }

    // Thêm getter trả về vector của models::DonHang
    std::vector<::DonHang> getDanhSachDonHang() const;
};

#endif // ORDERSERVICE_H
