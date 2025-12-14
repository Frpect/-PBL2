#include "OrderService.h"
#include "MenuService.h" // định nghĩa struct Mon
#include "OrderRepo.h" // Include OrderRepo for auto-save
#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>

OrderService::OrderService() : nextId(1), menuService_(nullptr), orderRepo_(nullptr) {}

// Helper functions để chuyển đổi giữa enum và string
std::string OrderService::trangThaiToString(TrangThaiDonHang trangThai) {
    switch (trangThai) {
        case TrangThaiDonHang::ChoXuLy:
            return "Chờ xử lý";
        case TrangThaiDonHang::ChoThanhToan:
            return "Chờ thanh toán";
        case TrangThaiDonHang::DangChuanBi:
            return "Đang chuẩn bị";
        case TrangThaiDonHang::ChoGiaoDon:
            return "Chờ giao đơn";
        case TrangThaiDonHang::DaHoanThanh:
            return "Đã hoàn thành";
        case TrangThaiDonHang::DaHuy:
            return "Đã hủy";
        default:
            return "Chờ xử lý";
    }
}

TrangThaiDonHang OrderService::stringToTrangThai(const std::string& trangThaiStr) {
    // Normalize string for comparison (lowercase, no spaces)
    std::string normalized = trangThaiStr;
    for (char& c : normalized) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    
    // Remove spaces
    std::string noSpaces;
    noSpaces.reserve(normalized.size());
    for (char c : normalized) {
        if (c != ' ') {
            noSpaces += c;
        }
    }
    
    if (trangThaiStr == "Chờ xử lý" || normalized == "cho xu ly" || noSpaces == "choxuly" || noSpaces == "dangxuly")
        return TrangThaiDonHang::ChoXuLy;
    else if (trangThaiStr == "Chờ thanh toán" || normalized == "cho thanh toan" || noSpaces == "chothanhtoan")
        return TrangThaiDonHang::ChoThanhToan;
    else if (trangThaiStr == "Đang chuẩn bị" || normalized == "dang chuan bi" || noSpaces == "dangchuanbi")
        return TrangThaiDonHang::DangChuanBi;
    else if (trangThaiStr == "Chờ giao đơn" || normalized == "cho giao don" || noSpaces == "chogiaodon" ||
             normalized == "dang giao" || noSpaces == "danggiao")
        return TrangThaiDonHang::ChoGiaoDon;
    else if (trangThaiStr == "Đã hoàn thành" || normalized == "da hoan thanh" || noSpaces == "dahoanthanh" || 
             normalized == "hoan tat" || noSpaces == "hoantat" || normalized == "da thanh toan" || noSpaces == "dathanhtoan" ||
             noSpaces == "hoanthanh")
        return TrangThaiDonHang::DaHoanThanh;
    else if (trangThaiStr == "Đã hủy" || normalized == "da huy" || noSpaces == "dahuy")
        return TrangThaiDonHang::DaHuy;
    else
        return TrangThaiDonHang::ChoXuLy; // Mặc định
}

int OrderService::taoDonHang(const std::string& tenKhachHang, const std::string& customerPhone) {
    DonHang donHang;
    donHang.id = nextId++;
    donHang.tenKhachHang = tenKhachHang;
    donHang.customerPhone = customerPhone;
    donHang.maBan = "";  // Chưa có bàn
    donHang.tongTien = 0.0;
    donHang.trangThai = TrangThaiDonHang::ChoXuLy;
    donHang.phuongThucThanhToan = "Chua thanh toan";
    donHang.ngayThanhToan_ = std::chrono::system_clock::time_point{};  // Default time_point (chưa thanh toán)
    danhSachDonHang.push_back(donHang);
    
    // Auto-save after creating order
    if (orderRepo_) {
        orderRepo_->save();
    }
    
    return donHang.id;
}

bool OrderService::themMonVaoDon(int idDonHang, Mon* mon, int soLuong) {
    if (!mon) return false;
    return themMonVaoDonById(idDonHang, mon->id, soLuong);
}

bool OrderService::themMonVaoDonById(int idDonHang, int monId, int soLuong) {
    auto it = std::find_if(danhSachDonHang.begin(), danhSachDonHang.end(),
                           [idDonHang](const DonHang& d) { return d.id == idDonHang; });
    if (it == danhSachDonHang.end() || soLuong <= 0)
        return false;

    // Check if item already exists
    for (auto& mg : it->danhSachMon) {
        if (mg.monId == monId) {
            mg.soLuong += soLuong;
            it->tongTien = tinhTongTien(*it);
            
            // Auto-save after updating quantity
            if (orderRepo_) {
                orderRepo_->save();
            }
            
            return true;
        }
    }

    // Add new item
    it->danhSachMon.push_back({monId, soLuong});
    it->tongTien = tinhTongTien(*it);
    
    // Auto-save after adding item
    if (orderRepo_) {
        orderRepo_->save();
    }
    
    return true;
}

bool OrderService::xoaMonKhoiDon(int idDonHang, int idMon) {
    auto it = std::find_if(danhSachDonHang.begin(), danhSachDonHang.end(),
                           [idDonHang](const DonHang& d) { return d.id == idDonHang; });
    if (it == danhSachDonHang.end())
        return false;

    auto& dsMon = it->danhSachMon;
    auto sizeTruoc = dsMon.size();
    dsMon.erase(std::remove_if(dsMon.begin(), dsMon.end(),
                               [idMon](const OrderItem& mg) { return mg.monId == idMon; }),
                dsMon.end());
    if (sizeTruoc != dsMon.size()) {
        it->tongTien = tinhTongTien(*it);
        
        // Auto-save after removing item
        if (orderRepo_) {
            orderRepo_->save();
        }
        
        return true;
    }
    return false;
}

bool OrderService::capNhatSoLuong(int idDonHang, int idMon, int soLuongMoi) {
    auto it = std::find_if(danhSachDonHang.begin(), danhSachDonHang.end(),
                           [idDonHang](const DonHang& d) { return d.id == idDonHang; });
    if (it == danhSachDonHang.end())
        return false;

    for (auto& mg : it->danhSachMon) {
        if (mg.monId == idMon) {
            if (soLuongMoi <= 0) {
                // Remove item if quantity becomes 0
                auto& dsMon = it->danhSachMon;
                dsMon.erase(std::remove_if(dsMon.begin(), dsMon.end(),
                                           [idMon](const OrderItem& item) { return item.monId == idMon; }),
                            dsMon.end());
            } else {
                mg.soLuong = soLuongMoi;
            }
            it->tongTien = tinhTongTien(*it);
            
            // Auto-save after updating quantity
            if (orderRepo_) {
                orderRepo_->save();
            }
            
            return true;
        }
    }
    return false;
}

bool OrderService::capNhatTrangThai(int idDonHang, const std::string& trangThaiMoi) {
    TrangThaiDonHang trangThaiEnum = stringToTrangThai(trangThaiMoi);
    return capNhatTrangThai(idDonHang, trangThaiEnum);
}

bool OrderService::capNhatTrangThai(int idDonHang, TrangThaiDonHang trangThaiMoi) {
    auto it = std::find_if(danhSachDonHang.begin(), danhSachDonHang.end(),
                           [idDonHang](const DonHang& d) { return d.id == idDonHang; });
    if (it == danhSachDonHang.end())
        return false;
        
    // Nếu trạng thái mới giống trạng thái hiện tại, không cần cập nhật
    if (it->trangThai == trangThaiMoi)
        return true;

    it->trangThai = trangThaiMoi;
    
    // Tự động set thời gian thanh toán khi chuyển sang "Đã hoàn thành"
    if (trangThaiMoi == TrangThaiDonHang::DaHoanThanh) {
        it->ngayThanhToan_ = std::chrono::system_clock::now();
    }
    
    // Auto-save after update
    if (orderRepo_) {
        orderRepo_->save();
    }
    
    return true;
}

bool OrderService::capNhatMaBan(int idDonHang, const std::string& maBan) {
    auto it = std::find_if(danhSachDonHang.begin(), danhSachDonHang.end(),
                           [idDonHang](const DonHang& d) { return d.id == idDonHang; });
    if (it == danhSachDonHang.end())
        return false;
    
    it->maBan = maBan;
    
    // Auto-save after updating table
    if (orderRepo_) {
        orderRepo_->save();
    }
    
    return true;
}

bool OrderService::capNhatPhuongThucThanhToan(int idDonHang, const std::string& phuongThuc) {
    auto it = std::find_if(danhSachDonHang.begin(), danhSachDonHang.end(),
                           [idDonHang](const DonHang& d) { return d.id == idDonHang; });
    if (it == danhSachDonHang.end())
        return false;
    
    it->phuongThucThanhToan = phuongThuc;
    
    // Auto-save after updating payment method
    if (orderRepo_) {
        orderRepo_->save();
    }
    
    return true;
}

void OrderService::setNgayThanhToan(int idDonHang, const std::chrono::system_clock::time_point& time) {
    auto it = std::find_if(danhSachDonHang.begin(), danhSachDonHang.end(),
                           [idDonHang](const DonHang& d) { return d.id == idDonHang; });
    if (it != danhSachDonHang.end()) {
        it->ngayThanhToan_ = time;
        
        // Auto-save after setting payment date
        if (orderRepo_) {
            orderRepo_->save();
        }
    }
}

std::vector<std::string> OrderService::getDanhSachThongTinDonHang() const {
    std::vector<std::string> dsThongTin;
    for (const auto& d : danhSachDonHang) {
        std::ostringstream oss;
        oss << "Đơn #" << d.id << " - Khách: " << d.tenKhachHang
            << " | Tổng: " << d.tongTien
            << " | Trạng thái: " << trangThaiToString(d.trangThai);
        dsThongTin.push_back(oss.str());
    }
    return dsThongTin;
}

std::optional<int> OrderService::timDonHangTheoId(const std::string& tenKhach) const {
    for (const auto& d : danhSachDonHang)
        if (d.tenKhachHang == tenKhach)
            return d.id;
    return std::nullopt;
}

bool OrderService::xoaDonHang(int idDonHang) {
    auto it = std::find_if(danhSachDonHang.begin(), danhSachDonHang.end(),
                           [idDonHang](const DonHang& d) { return d.id == idDonHang; });
    if (it != danhSachDonHang.end()) {
        danhSachDonHang.erase(it);
        
        // Auto-save after deleting order
        if (orderRepo_) {
            orderRepo_->save();
        }
        
        return true;
    }
    return false;
}

void OrderService::clear() {
    danhSachDonHang.clear();
    nextId = 1;
}

double OrderService::tinhTongTien(const DonHang& donHang) const {
    double tong = 0.0;
    if (!menuService_) return tong; // Can't calculate without MenuService
    
    for (const auto& mg : donHang.danhSachMon) {
        auto monOpt = menuService_->timMonTheoId(mg.monId);
        if (monOpt.has_value()) {
            tong += monOpt->gia * mg.soLuong;
        }
    }
    return tong;
}
::DonHang OrderService::chuyenDoi(const DonHang& don) const {
    try {
        // Tạo mới đơn hàng (không dùng cache để tránh memory leak)
        std::ostringstream oss;
        oss << "DH" << don.id;
        std::string maDonStr;
        std::string idStr;
        
        try {
            maDonStr = oss.str();
            idStr = std::to_string(don.id);
        } catch (const std::exception& e) {
            std::cerr << "[OrderService] Error creating strings for order " << don.id << ": " << e.what() << std::endl;
            throw;
        }
        
        ::DonHang ketQua(maDonStr, don.maBan.empty() ? idStr : don.maBan, "");
        
        std::string trangThaiStr = trangThaiToString(don.trangThai);
        ketQua.capNhatTrangThai(trangThaiStr);
        
        // Set maBan nếu có
        if (!don.maBan.empty()) {
            ketQua.setMaBan(don.maBan);
        }
        
        std::string phuongThucStr = don.phuongThucThanhToan;
        if (!phuongThucStr.empty()) {
            ketQua.setPhuongThucThanhToan(phuongThucStr);
        }
        
        // Set customer phone number if available
        if (!don.customerPhone.empty()) {
            ketQua.setCustomerPhone(don.customerPhone);
        }
        
        // Set ngayThanhToan_ nếu có (chỉ khi đơn đã hoàn thành)
        // Kiểm tra nếu ngayThanhToan_ đã được set (không phải default time_point)
        auto defaultTime = std::chrono::system_clock::time_point{};
        if (don.ngayThanhToan_ != defaultTime) {
            ketQua.setNgayThanhToan(don.ngayThanhToan_);
        }
        
        // Add items one by one with error handling
        if (!menuService_) {
            std::cerr << "[OrderService] Warning: MenuService not set, cannot convert order items" << std::endl;
        } else {
            for (const auto& item : don.danhSachMon) {
                if (item.soLuong <= 0) {
                    continue;
                }
                
                try {
                    // Look up menu item by ID
                    auto monOpt = menuService_->timMonTheoId(item.monId);
                    if (!monOpt.has_value()) {
                        std::cerr << "[OrderService] Warning: Menu item with ID " << item.monId << " not found for order " << don.id << std::endl;
                        continue;
                    }
                    
                    const Mon& mon = monOpt.value();
                    if (mon.tenMon.empty()) {
                        std::cerr << "[OrderService] Warning: Empty menu item name for order " << don.id << std::endl;
                        continue;
                    }
                    
                    MonGoi mg;
                    mg.tenMon = mon.tenMon; // Safe copy
                    mg.gia = mon.gia;
                    mg.soLuong = item.soLuong;
                    ketQua.themMon(mg);
                } catch (const std::bad_alloc& e) {
                    std::cerr << "[OrderService] bad_alloc adding item to order " << don.id << ": " << e.what() << std::endl;
                    // Continue with next item
                } catch (const std::exception& e) {
                    std::cerr << "[OrderService] Error adding item to order " << don.id << ": " << e.what() << std::endl;
                    // Continue with next item
                }
            }
        }
        
        return ketQua;
    } catch (const std::bad_alloc& e) {
        std::cerr << "[OrderService] bad_alloc in chuyenDoi for order " << don.id << ": " << e.what() << std::endl;
        // Return empty order as fallback
        std::ostringstream oss;
        oss << "DH" << don.id;
        ::DonHang fallback(oss.str(), std::to_string(don.id), "");
        fallback.capNhatTrangThai("Loi");
        return fallback;
    } catch (const std::exception& e) {
        std::cerr << "[OrderService] Exception in chuyenDoi for order " << don.id << ": " << e.what() << std::endl;
        // Return empty order as fallback
        std::ostringstream oss;
        oss << "DH" << don.id;
        ::DonHang fallback(oss.str(), std::to_string(don.id), "");
        fallback.capNhatTrangThai("Loi");
        return fallback;
    }
}

std::vector<::DonHang> OrderService::getDanhSachDonHang() const {
    std::vector<::DonHang> ketQua;
    ketQua.reserve(danhSachDonHang.size()); // Reserve space to avoid reallocation
    for (const auto& don : danhSachDonHang) {
        try {
            ketQua.push_back(chuyenDoi(don));
        } catch (const std::exception& e) {
            std::cerr << "[OrderService] Error converting order " << don.id << ": " << e.what() << std::endl;
            // Skip this order and continue
        }
    }
    return ketQua;
}
std::string OrderService::layTenKhachHang(int idDon) const {
    auto it = std::find_if(danhSachDonHang.begin(), danhSachDonHang.end(),
                          [idDon](const DonHang& d) { return d.id == idDon; });
    if (it != danhSachDonHang.end()) {
        return it->tenKhachHang;
    }
    return "Khách vãng lai";
}

::DonHang OrderService::layDonHang(int id) const {
    auto it = std::find_if(danhSachDonHang.begin(), danhSachDonHang.end(),
                           [id](const DonHang& d) { return d.id == id; });
    if (it == danhSachDonHang.end()) {
        throw std::runtime_error("Khong tim thay don hang voi ID = " + std::to_string(id));
    }
    return chuyenDoi(*it);
}
