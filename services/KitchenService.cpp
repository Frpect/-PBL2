#include "KitchenService.h"
#include "PhucVu.h"
#include <algorithm>

KitchenService::KitchenService(OrderService* orderService) : orderService_(orderService), phucVu_(nullptr) {}

std::vector<::DonHang> KitchenService::getDonHangCanChuanBi() const {
    if (!orderService_) return {};

    auto allOrders = orderService_->getDanhSachDonHang();
    std::vector<::DonHang> kitchenOrders;

    // Lọc các đơn hàng có trạng thái "Đang chuẩn bị"
    for (const auto& don : allOrders) {
        if (don.getTrangThai() == "Đang chuẩn bị") {
            kitchenOrders.push_back(don);
        }
    }
    return kitchenOrders;
}

std::vector<::DonHang> KitchenService::getLichSuDonHoanThanh() const {
    if (!orderService_) return {};

    auto allOrders = orderService_->getDanhSachDonHang();
    std::vector<::DonHang> completedOrders;

    for (const auto& don : allOrders) {
        if (don.getTrangThai() == "Đã hoàn thành") {
            completedOrders.push_back(don);
        }
    }
    return completedOrders;
}

bool KitchenService::hoanThanhDon(int idDon) {
    if (!orderService_) return false;
    
    // Cập nhật trạng thái đơn hàng thành "Chờ giao đơn" (chờ phục vụ giao)
    bool success = orderService_->capNhatTrangThai(idDon, "Chờ giao đơn");
    std::cout << "[KitchenService] Đã cập nhật đơn #" << idDon << " thành trạng thái 'Chờ giao đơn'. Success: " << (success ? "true" : "false") << std::endl;
    
    if (success && phucVu_) {
        // Lấy thông tin đơn hàng để đẩy cho PhucVu
        try {
            ::DonHang don = orderService_->layDonHang(idDon);
            std::string maBan = don.getMaBan();
            if (maBan.empty()) {
                // Nếu chưa có bàn, dùng ID đơn làm mã bàn tạm thời
                maBan = "DH" + std::to_string(idDon);
            }
            
            // Lấy tên khách hàng từ OrderService
            std::string tenKhachHang = orderService_->layTenKhachHang(idDon);
            double tongTien = don.tinhTongTien();
            
            // Đẩy thông tin đơn hàng cho PhucVu
            phucVu_->nhanDonTuBep(idDon, maBan, tenKhachHang, tongTien);
        } catch (const std::exception& e) {
            std::cerr << "[KitchenService] Error getting order info for PhucVu: " << e.what() << std::endl;
        }
    }
    
    return success;
}