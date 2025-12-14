#include "ThuNgan.h"
#include "OrderService.h"
#include "TableService.h"
#include "Ban.h"
#include <sstream>
#include "ReportService.h"
#include <iostream>
#include <algorithm>

ThuNgan::ThuNgan(std::string username, std::string password, std::string hoTen, std::string sdt, std::string gt, std::string ca, double luong)
    : NhanSu(username, // Dùng username làm mã nhân viên
             hoTen,
             sdt,
             gt, username, password, luong, ca)
{
}

void ThuNgan::taoDonHang(const DonHang& dh) {
    danhSachDon_.push_back(dh);
}

void ThuNgan::guiOrderXuongBep(const std::string& maDon, OrderService* orderService) {
    // Nếu có OrderService, sử dụng service để cập nhật trạng thái
    if (orderService) {
        // Tìm ID đơn hàng từ mã đơn (format: "DH123" -> 123)
        std::string idStr = maDon;
        if (maDon.length() > 2 && maDon.substr(0, 2) == "DH") {
            idStr = maDon.substr(2);
        }
        try {
            int id = std::stoi(idStr);
            orderService->capNhatTrangThai(id, "Đang chuẩn bị");
        } catch (...) {
            // Nếu không parse được, fallback về cách cũ
        }
    }
    // Vẫn cập nhật trong danh sách local (backward compatibility)
    for (auto& d : danhSachDon_) {
        if (d.getMaDonHang() == maDon)
            d.capNhatTrangThai("Đang chuẩn bị");
    }
}

void ThuNgan::hienThiSoDoBan(TableService* tableService) const {
    if (tableService) {
        tableService->hienThiSoDoBan();
    }
}

void ThuNgan::capNhatTrangThaiBan(const std::string& maBan, const std::string& trangThaiMoi, TableService* tableService) {
    if (tableService) {
        // Convert string to TrangThaiBan enum
        TrangThaiBan trangThai;
        if (trangThaiMoi == "Trống" || trangThaiMoi == "Trong" || trangThaiMoi == "empty") {
            trangThai = TrangThaiBan::Empty;
        } else {
            trangThai = TrangThaiBan::Taken;
        }
        tableService->capNhatTrangThaiBan(maBan, trangThai);
    }
}

void ThuNgan::xemLichSuGiaoDich(ReportService* reportService, OrderService* orderService) const {
    if (reportService && orderService) {
        auto danhSachDon = orderService->getDanhSachDonHang();
        std::string baoCao = reportService->taoBaoCaoTongHop(danhSachDon);
        std::cout << baoCao;
    }
}

void ThuNgan::xuLyThanhToan(int idDon, const std::string& phuongThuc, OrderService* orderService) {
    if (orderService) {
        if (orderService->capNhatTrangThai(idDon, "Da thanh toan")) {
            orderService->capNhatPhuongThucThanhToan(idDon, phuongThuc);
            std::cout << "Da xu ly thanh toan cho don hang #" << idDon << ".\n";
        } else {
            std::cout << "Xu ly thanh toan that bai. Don hang khong ton tai hoac trang thai khong hop le.\n";
        }
    }
}

std::string ThuNgan::xemThongTin() const {
    std::ostringstream os;
    os << NhanSu::xemThongTin() << "\nChuc vu: Thu ngan\nSo don dang phu trach: " << danhSachDon_.size();
    return os.str();
}

std::string ThuNgan::inHoaDon(const std::string& maDon) const {
    for (const auto& d : danhSachDon_) {
        if (d.getMaDonHang() == maDon) {
            std::ostringstream os;
            os << "===== HOA DON =====\n";
            os << d.xemChiTiet();
            os << "Tong tien: " << d.tinhTongTien() << " VND\n";
            os << "===================\n";
            return os.str();
        }
    }
    return "Khong tim thay don hang.\n";
}

