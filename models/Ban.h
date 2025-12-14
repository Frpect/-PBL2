#ifndef BAN_H
#define BAN_H

#include <string>

enum class TrangThaiBan {
    Empty,  // Trống
    Taken   // Đã có khách
};

class Ban {
private:
    std::string maBan;
    TrangThaiBan trangThai;

public:
    // Constructor để khởi tạo một bàn mới
    Ban(const std::string& maBan, TrangThaiBan trangThai = TrangThaiBan::Empty);

    // Lấy mã bàn
    const std::string& getMaBan() const;

    // Lấy trạng thái hiện tại của bàn
    TrangThaiBan getTrangThai() const;

    // Cập nhật trạng thái mới cho bàn
    void capNhatTrangThai(TrangThaiBan trangThaiMoi);
    
    // Kiểm tra bàn có trống không
    bool isEmpty() const;
    
    // Kiểm tra bàn có đang được sử dụng không
    bool isTaken() const;
};

#endif // BAN_H