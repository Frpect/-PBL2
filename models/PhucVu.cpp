#include "PhucVu.h"
#include "OrderService.h"
#include <sstream>
#include <iostream>
#include <algorithm>

PhucVu::PhucVu(std::string username, std::string password, std::string hoTen, std::string sdt, std::string gt, std::string ca, double luong)
    : NhanSu(username, // Dùng username làm mã nhân viên
             hoTen,
             sdt,
             gt, username, password, luong, ca)
{
}

void PhucVu::nhanDonTuBep(int idDon, const std::string& maBan, const std::string& tenKhachHang, double tongTien) {
    // Kiểm tra xem đơn đã có trong danh sách chưa
    auto it = std::find_if(danhSachDonCanPhucVu_.begin(), danhSachDonCanPhucVu_.end(),
                          [idDon](const DonHangCanPhucVu& don) { return don.idDon == idDon; });
    
    if (it == danhSachDonCanPhucVu_.end()) {
        // Thêm đơn mới vào danh sách
        DonHangCanPhucVu don;
        don.idDon = idDon;
        don.maBan = maBan;
        don.tenKhachHang = tenKhachHang;
        don.tongTien = tongTien;
        danhSachDonCanPhucVu_.push_back(don);
        std::cout << "[PhucVu] Nhan don hang #" << idDon << " tu bep - Ban: " << maBan << std::endl;
    }
}

bool PhucVu::xacNhanDaPhucVu(int idDon, OrderService* orderService) {
    // Tìm đơn hàng trong danh sách
    auto it = std::find_if(danhSachDonCanPhucVu_.begin(), danhSachDonCanPhucVu_.end(),
                          [idDon](const DonHangCanPhucVu& don) { return don.idDon == idDon; });
    
    if (it != danhSachDonCanPhucVu_.end()) {
        // Xóa đơn khỏi danh sách cần phục vụ
        danhSachDonCanPhucVu_.erase(it);
        
        // Cập nhật trạng thái đơn hàng thành "Đã hoàn thành" nếu có OrderService
        if (orderService) {
            orderService->capNhatTrangThai(idDon, "Đã hoàn thành");
        }
        
        std::cout << "[PhucVu] Da phuc vu don hang #" << idDon << std::endl;
        return true;
    }
    
    std::cout << "[PhucVu] Khong tim thay don hang #" << idDon << " trong danh sach can phuc vu" << std::endl;
    return false;
}

const std::vector<DonHangCanPhucVu>& PhucVu::getDanhSachDonCanPhucVu() const {
    return danhSachDonCanPhucVu_;
}

std::string PhucVu::xemThongTin() const {
    std::ostringstream os;
    os << NhanSu::xemThongTin() << "\nChuc vu: Phuc vu\nSo don can phuc vu: " << danhSachDonCanPhucVu_.size();
    return os.str();
}

void PhucVu::hienThiDanhSachDonCanPhucVu() const {
    if (danhSachDonCanPhucVu_.empty()) {
        std::cout << "Khong co don hang nao can phuc vu.\n";
        return;
    }
    
    std::cout << "\n===== DANH SACH DON HANG CAN PHUC VU =====\n";
    for (const auto& don : danhSachDonCanPhucVu_) {
        std::cout << "Don hang #" << don.idDon 
                  << " | Ban: " << don.maBan
                  << " | Khach hang: " << don.tenKhachHang
                  << " | Tong tien: " << don.tongTien << " VND\n";
    }
    std::cout << "==========================================\n";
}

