#include "Ban.h"
#include <utility>

Ban::Ban(const std::string& maBan, TrangThaiBan trangThai) 
    : maBan(maBan), trangThai(trangThai) {}

const std::string& Ban::getMaBan() const { 
    return maBan; 
}

TrangThaiBan Ban::getTrangThai() const { 
    return trangThai; 
}

void Ban::capNhatTrangThai(TrangThaiBan trangThaiMoi) {
    this->trangThai = trangThaiMoi;
}

bool Ban::isEmpty() const {
    return trangThai == TrangThaiBan::Empty;
}

bool Ban::isTaken() const {
    return trangThai == TrangThaiBan::Taken;
}
