#ifndef TABLESERVICE_H
#define TABLESERVICE_H

#include <vector>
#include <string>
#include <optional>
#include "Ban.h" // Đảm bảo đã có model Ban.h

namespace Repo {
    class TableRepo;
}

class TableService {
private:
    std::vector<Ban> danhSachBan;
    Repo::TableRepo* tableRepo_;  // Pointer to repo for auto-save

public:
    // Khởi tạo dịch vụ, tạo sẵn 25 bàn + 1 takeaway
    TableService();

    // Set TableRepo for auto-save
    void setTableRepo(Repo::TableRepo* repo) { tableRepo_ = repo; }

    // Thêm một bàn mới vào danh sách
    void themBan(const std::string& maBan, TrangThaiBan trangThai = TrangThaiBan::Empty);

    // Lấy danh sách tất cả các bàn
    const std::vector<Ban>& getDanhSachBan() const;

    // Lấy bàn theo mã
    Ban* timBanTheoMa(const std::string& maBan);

    // Cập nhật trạng thái của một bàn theo mã (auto-save after update)
    bool capNhatTrangThaiBan(const std::string& maBan, TrangThaiBan trangThaiMoi);

    // Hiển thị sơ đồ trạng thái tất cả các bàn ra console
    void hienThiSoDoBan() const;
};

#endif // TABLESERVICE_H