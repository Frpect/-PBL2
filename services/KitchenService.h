#ifndef KITCHENSERVICE_H
#define KITCHENSERVICE_H
#

#include "OrderService.h"
#include <vector>
#include<iostream>

// Forward declaration
class PhucVu;

class KitchenService {
private:
    OrderService* orderService_; // KitchenService phụ thuộc vào OrderService
    PhucVu* phucVu_;  // PhucVu để nhận thông tin đơn hàng đã hoàn thành

public:
    // Constructor nhận vào một OrderService
    explicit KitchenService(OrderService* orderService);

    // Set PhucVu để nhận thông báo khi đơn hàng hoàn thành
    void setPhucVu(PhucVu* phucVu) { phucVu_ = phucVu; }

    // Lấy danh sách các đơn hàng đang chờ bếp xử lý (theo thứ tự ưu tiên FIFO)
    std::vector<::DonHang> getDonHangCanChuanBi() const;

    // Lấy lịch sử các đơn hàng đã hoàn thành
    std::vector<::DonHang> getLichSuDonHoanThanh() const;

    // Đánh dấu một đơn hàng là "Đã hoàn thành" và đẩy thông tin cho PhucVu
    bool hoanThanhDon(int idDon);
};

#endif // KITCHENSERVICE_H