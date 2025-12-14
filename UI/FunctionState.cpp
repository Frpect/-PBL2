#include "FunctionState.h"
#include "Common.h"
#include "MenuService.h"
#include "OrderService.h"
#include "AuthService.h"
#include "UserRepo.h"
#include "MenuRepo.h"
#include "ReportService.h"
#include "TableService.h"
#include "BaseObject.h"
#include "KhachHang.h"
#include "ThuNgan.h"
#include "PhucVu.h"
#include "NhanVienBep.h"
#include "QuanLy.h"
#include <sstream>
#include <iomanip>

FunctionState::FunctionState(MenuService* menuService, OrderService* orderService, AuthService* authService, roleStaff initialRole, Repo::UserRepo* userRepo, Repo::MenuRepo* menuRepo, ReportService* reportService, TableService* tableService)
    : menuService_(menuService), orderService_(orderService), authService_(authService), userRepo_(userRepo), menuRepo_(menuRepo), reportService_(reportService), tableService_(tableService), identity_(initialRole), shouldReturnToLogin_(false)
{
    // Add home tab based on role
    if(initialRole == Guest) {
        tabs_.push_back(std::make_unique<guestHomeTab>());
    } else if(initialRole == Cashier) {
        tabs_.push_back(std::make_unique<cashierHomeTab>());
    } else if(initialRole == Waitress) {
        tabs_.push_back(std::make_unique<waitressHomeTab>());
    } else if(initialRole == Chef) {
        tabs_.push_back(std::make_unique<chefHomeTab>());
    } else if(initialRole == Maneger) {
        tabs_.push_back(std::make_unique<managerHomeTab>());
    }
    
    // Always add menuTab and orderTab
    tabs_.push_back(std::make_unique<menuTab>(menuService_, orderService_, authService_));
    tabs_.push_back(std::make_unique<orderTab>(orderService_, menuService_, tableService_));
    
    // Add waitressOrderTab for Waitress role
    if(initialRole == Waitress) {
        tabs_.push_back(std::make_unique<waitressOrderTab>(orderService_, menuService_));
    }
    
    // Add tableManagementTab for Waitress role (after waitressOrderTab, index 4)
    if(initialRole == Waitress && tableService_) {
        tabs_.push_back(std::make_unique<tableManagementTab>(tableService_));
    }
    
    // Add kitchenTab for Chef role
    if(initialRole == Chef) {
        tabs_.push_back(std::make_unique<kitchenTab>(orderService_, menuService_));
    }
    
    // Add accountManagementTab for Manager role
    if(initialRole == Maneger && authService_) {
        tabs_.push_back(std::make_unique<accountManagementTab>(authService_, userRepo_));
    }
    
    // Add menuManagementTab for Manager role (after accountManagementTab)
    if(initialRole == Maneger && menuService_) {
        tabs_.push_back(std::make_unique<menuManagementTab>(menuService_, menuRepo_));
    }
    
    // Add revenueReportTab for Manager role (after menuManagementTab, index 5)
    if(initialRole == Maneger && orderService_ && menuService_ && reportService_) {
        tabs_.push_back(std::make_unique<revenueReportTab>(orderService_, menuService_, reportService_));
    }
    
    // Set initial tab - all roles start with home tab (index 0)
    currentTab_ = 0;
    
    std::cout << "[FunctionState] Created with role " << initialRole << ", " << tabs_.size() << " tabs, starting at tab " << currentTab_ << std::endl;
    if (menuService_) {
        auto allMon = menuService_->getDanhSachMon();
        std::cout << "[FunctionState] MenuService has " << allMon.size() << " items" << std::endl;
    } else {
        std::cerr << "[FunctionState] WARNING: menuService_ is nullptr!" << std::endl;
    }
    if (!orderService_) {
        std::cerr << "[FunctionState] WARNING: orderService_ is nullptr!" << std::endl;
    }
}

FunctionState::~FunctionState() = default;

void FunctionState::handleEvent(SDL_Event& e)
{
    if (currentTab_ >= 0 && currentTab_ < (int)tabs_.size()) {
        tabs_[currentTab_]->handleEvent(e);
        if (tabs_[currentTab_]->status_ == DONE) {
            int oldTab = currentTab_;
            // Check if target tab index is specified
            if (tabs_[currentTab_]->targetTabIndex_ >= 0 && 
                tabs_[currentTab_]->targetTabIndex_ < (int)tabs_.size()) {
                currentTab_ = tabs_[currentTab_]->targetTabIndex_;
                tabs_[oldTab]->targetTabIndex_ = -1; // Reset
            } else {
                currentTab_++; // Default: go to next tab
            }
            // Reset status of old tab and new tab to DOING
            tabs_[oldTab]->status_ = DOING;
            if (currentTab_ >= 0 && currentTab_ < (int)tabs_.size()) {
                tabs_[currentTab_]->status_ = DOING;
            }
        } else if (tabs_[currentTab_]->status_ == BACK) {
            tabs_[currentTab_]->status_ = DOING;
            currentTab_--;
            // If trying to go back from the first tab (home tab), return to LoginState
            if (currentTab_ < 0) {
                shouldReturnToLogin_ = true;
                currentTab_ = 0; // Keep at first tab to avoid out of bounds
            } else if (currentTab_ >= 0 && currentTab_ < (int)tabs_.size()) {
                tabs_[currentTab_]->status_ = DOING;
            }
        }
    }
}

void FunctionState::update()
{
    if (currentTab_ >= 0 && currentTab_ < (int)tabs_.size()) {
        tabs_[currentTab_]->update();
    }
}

void FunctionState::render(SDL_Renderer* des_, const SDL_Rect* clip)
{
    if (currentTab_ >= 0 && currentTab_ < (int)tabs_.size()) {
        tabs_[currentTab_]->render(des_, clip);
    }
    
    // Render personal info on top of everything
    // Temporarily disabled
    // renderPersonalInfo(des_);
}

void FunctionState::renderPersonalInfo(SDL_Renderer* des_)
{
    if (!des_ || !font || !authService_) return;
    
    User* currentUser = authService_->getCurrentUser();
    if (!currentUser) return;
    
    // Determine which template to use and load it
    std::string templatePath;
    bool isGuest = (identity_ == Guest);
    
    if (isGuest) {
        templatePath = "assets/img/InfoG.png";
    } else {
        templatePath = "assets/img/InfoS.png";
    }
    
    // Load template image (position at left column)
    if (!infoTemplate_.loadImg(templatePath, des_)) {
        std::cerr << "[FunctionState] Failed to load info template: " << templatePath << std::endl;
        return;
    }
    
    // Position template at left column (fixed position)
    SDL_Rect templateRect = infoTemplate_.getRect();
    int templateX = 20; // 20px margin from left
    int templateY = 20; // 20px margin from top
    infoTemplate_.setRect(templateX, templateY, templateRect.w, templateRect.h);
    infoTemplate_.render(des_);
    
    // Render text information on top of template
    // All information on one horizontal line, except "Chi tiêu thêm..." below discount
    int textStartX = templateX + 10; // Offset from left edge of template
    int textStartY = templateY + 80; // Offset from top
    
    if (isGuest) {
        // Guest info display - horizontal layout
        KhachHang* khachHang = dynamic_cast<KhachHang*>(currentUser);
        if (khachHang) {
            int currentX = textStartX;
            int spacing = 15; // Space between items
            int lineHeight = 25; // Height for same line items
            
            // SĐT
            std::string sdt = currentUser->getSDT();
            std::string sdtLabel = "SĐT: " + sdt;
            SDL_Surface* sdtSurf = TTF_RenderUTF8_Blended(font, sdtLabel.c_str(), SDL_Color{0, 0, 0, 255});
            if (sdtSurf) {
                SDL_Texture* sdtTex = SDL_CreateTextureFromSurface(des_, sdtSurf);
                if (sdtTex) {
                    int w, h;
                    SDL_QueryTexture(sdtTex, nullptr, nullptr, &w, &h);
                    SDL_Rect dstRect = {currentX, textStartY, w, h};
                    SDL_RenderCopy(des_, sdtTex, nullptr, &dstRect);
                    SDL_DestroyTexture(sdtTex);
                    currentX += w + spacing;
                }
                SDL_FreeSurface(sdtSurf);
            }
            
            // Hạng khách hàng - on same line
            std::string tierName = khachHang->getTierName();
            std::string tierLabel = "Hạng: " + tierName;
            SDL_Surface* tierSurf = TTF_RenderUTF8_Blended(font, tierLabel.c_str(), SDL_Color{0, 0, 0, 255});
            if (tierSurf) {
                SDL_Texture* tierTex = SDL_CreateTextureFromSurface(des_, tierSurf);
                if (tierTex) {
                    int w, h;
                    SDL_QueryTexture(tierTex, nullptr, nullptr, &w, &h);
                    SDL_Rect dstRect = {currentX, textStartY, w, h};
                    SDL_RenderCopy(des_, tierTex, nullptr, &dstRect);
                    SDL_DestroyTexture(tierTex);
                    currentX += w + spacing;
                }
                SDL_FreeSurface(tierSurf);
            }
            
            // Discount % - on same line
            int discount = khachHang->getDiscountByTier();
            std::ostringstream discountStream;
            discountStream << "Discount: " << discount << "%";
            SDL_Surface* discountSurf = TTF_RenderUTF8_Blended(font, discountStream.str().c_str(), SDL_Color{0, 0, 0, 255});
            if (discountSurf) {
                SDL_Texture* discountTex = SDL_CreateTextureFromSurface(des_, discountSurf);
                if (discountTex) {
                    int w, h;
                    SDL_QueryTexture(discountTex, nullptr, nullptr, &w, &h);
                    SDL_Rect dstRect = {currentX, textStartY, w, h};
                    SDL_RenderCopy(des_, discountTex, nullptr, &dstRect);
                    SDL_DestroyTexture(discountTex);
                }
                SDL_FreeSurface(discountSurf);
            }
            
            // "Chi tiêu thêm..." - below discount on new line
            CustomerTier currentTier = khachHang->getCurrentTier();
            CustomerTier nextTier = khachHang->getNextTier();
            
            std::ostringstream amountStream;
            if (currentTier == CustomerTier::DIAMOND && nextTier == CustomerTier::DIAMOND) {
                amountStream << "Bạn đang ở hạng cao nhất";
            } else {
                double amountToNext = khachHang->getAmountToNextTier();
                std::string nextTierName;
                switch (nextTier) {
                    case CustomerTier::SILVER: nextTierName = "Silver"; break;
                    case CustomerTier::GOLD: nextTierName = "Gold"; break;
                    case CustomerTier::PLATINUM: nextTierName = "Platinum"; break;
                    case CustomerTier::DIAMOND: nextTierName = "Diamond"; break;
                    default: nextTierName = ""; break;
                }
                amountStream << "Chi tiêu thêm " << std::fixed << std::setprecision(0) << amountToNext << "đ để lên hạng " << nextTierName;
            }
            
            SDL_Surface* amountSurf = TTF_RenderUTF8_Blended(font, amountStream.str().c_str(), SDL_Color{0, 0, 0, 255});
            if (amountSurf) {
                SDL_Texture* amountTex = SDL_CreateTextureFromSurface(des_, amountSurf);
                if (amountTex) {
                    int w, h;
                    SDL_QueryTexture(amountTex, nullptr, nullptr, &w, &h);
                    SDL_Rect dstRect = {textStartX, textStartY + lineHeight + 5, w, h};  // Below discount line
                    SDL_RenderCopy(des_, amountTex, nullptr, &dstRect);
                    SDL_DestroyTexture(amountTex);
                }
                SDL_FreeSurface(amountSurf);
            }
        }
    } else {
        // Staff info display - all horizontal on one line
        int currentX = textStartX;
        int spacing = 15;
        int lineHeight = 25;
        
        // SĐT
        std::string sdt = currentUser->getSDT();
        std::string sdtLabel = "SĐT: " + sdt;
        SDL_Surface* sdtSurf = TTF_RenderUTF8_Blended(font, sdtLabel.c_str(), SDL_Color{0, 0, 0, 255});
        if (sdtSurf) {
            SDL_Texture* sdtTex = SDL_CreateTextureFromSurface(des_, sdtSurf);
            if (sdtTex) {
                int w, h;
                SDL_QueryTexture(sdtTex, nullptr, nullptr, &w, &h);
                SDL_Rect dstRect = {currentX, textStartY, w, h};
                SDL_RenderCopy(des_, sdtTex, nullptr, &dstRect);
                SDL_DestroyTexture(sdtTex);
                currentX += w + spacing;
            }
            SDL_FreeSurface(sdtSurf);
        }
        
        // Họ tên - on same line
        std::string hoTen = currentUser->getHoTen();
        std::string hoTenLabel = "Họ tên: " + hoTen;
        SDL_Surface* hoTenSurf = TTF_RenderUTF8_Blended(font, hoTenLabel.c_str(), SDL_Color{0, 0, 0, 255});
        if (hoTenSurf) {
            SDL_Texture* hoTenTex = SDL_CreateTextureFromSurface(des_, hoTenSurf);
            if (hoTenTex) {
                int w, h;
                SDL_QueryTexture(hoTenTex, nullptr, nullptr, &w, &h);
                SDL_Rect dstRect = {currentX, textStartY, w, h};
                SDL_RenderCopy(des_, hoTenTex, nullptr, &dstRect);
                SDL_DestroyTexture(hoTenTex);
                currentX += w + spacing;
            }
            SDL_FreeSurface(hoTenSurf);
        }
        
        // Role - on same line
        std::string roleStr;
        if (dynamic_cast<ThuNgan*>(currentUser)) {
            roleStr = "Thu ngân";
        } else if (dynamic_cast<PhucVu*>(currentUser)) {
            roleStr = "Phục vụ";
        } else if (dynamic_cast<NhanVienBep*>(currentUser)) {
            roleStr = "Nhân viên bếp";
        } else if (dynamic_cast<QuanLy*>(currentUser)) {
            roleStr = "Quản lý";
        } else {
            roleStr = "Nhân viên";
        }
        std::string roleLabel = "Role: " + roleStr;
        SDL_Surface* roleSurf = TTF_RenderUTF8_Blended(font, roleLabel.c_str(), SDL_Color{0, 0, 0, 255});
        if (roleSurf) {
            SDL_Texture* roleTex = SDL_CreateTextureFromSurface(des_, roleSurf);
            if (roleTex) {
                int w, h;
                SDL_QueryTexture(roleTex, nullptr, nullptr, &w, &h);
                SDL_Rect dstRect = {currentX, textStartY, w, h};
                SDL_RenderCopy(des_, roleTex, nullptr, &dstRect);
                SDL_DestroyTexture(roleTex);
            }
            SDL_FreeSurface(roleSurf);
        }
    }
}

