#include "FunctionTabs.h"
#include "TextInput.h"
#include "BaseObject.h"
#include "Common.h"
#include "MenuService.h"
#include "OrderService.h"
#include "DonHang.h"  // For ::DonHang
#include "AuthService.h"
#include "User.h"
#include "KhachHang.h"
#include "ThuNgan.h"
#include "PhucVu.h"
#include "NhanVienBep.h"
#include "QuanLy.h"
#include "UserRepo.h"  // For UserRepo
#include "MenuRepo.h"  // For MenuRepo
#include "TableService.h"
#include "Ban.h"
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <map>
#include <chrono>
#include <ctime>


//HomeTab
cashierHomeTab::cashierHomeTab()//load cac image, bg vao truoc
{
    if (screen == nullptr) {
        std::cerr << "[cashierHomeTab] WARNING: screen (renderer) is nullptr!" << std::endl;
        return;
    }
    
    if (!bG_.loadImg("assets/img/HomeBG.png",screen)) {
        std::cerr << "[cashierHomeTab] Failed to load background: assets/img/HomeBG.png" << std::endl;
    }
    
    buttons_.push_back(std::make_unique<Button>(
        0,415,1280,120,
        SDL_Color{183, 28, 28,255},
        SDL_Color{154, 21, 21,255},
        "Thực đơn và gọi món",
        SDL_Color{(255), (255), (255), (255)},
        font,false));
    buttons_.push_back(std::make_unique<Button>(
        0,550,1280,120,
        SDL_Color{183, 28, 28,255},
        SDL_Color{154, 21, 21,255}, 
        "Quản lý đơn hàng",
        SDL_Color{(255), (255), (255), (255)},
        font,false));
    
    // Add ExitButton
    auto exitBtn = std::make_unique<Button2>(
        "assets/img/ExitButton.png",
        "assets/img/HExitButton.png",
        screen,
        1170, 625,
        "",
        SDL_Color{255, 255, 255, 255},
        font);
    buttons_.push_back(std::move(exitBtn));
    objects_.emplace_back();
    objects_.emplace_back();
    if (!objects_[0].loadImg("assets/img/Menu.png",screen)) {
        std::cerr << "[cashierHomeTab] Failed to load image: assets/img/Menu.png" << std::endl;
    } else {
        SDL_Rect r = objects_[0].getRect();
        objects_[0].setRect(1280/2 - r.w/2, 415, r.w, r.h);       
    }
    if (!objects_[1].loadImg("assets/img/Wallet.png",screen)) {
        std::cerr << "[cashierHomeTab] Failed to load image: assets/img/Wallet.png" << std::endl;
    } else {
        SDL_Rect r = objects_[1].getRect();
        objects_[1].setRect(1280/2 - r.w/2, 560, r.w, r.h);        
    }
}
cashierHomeTab::~cashierHomeTab()=default;
void cashierHomeTab::update()
{

}
void cashierHomeTab::handleEvent(SDL_Event& e) 
{
    for(int i=0;i<buttons_.size();i++)
    {
        buttons_[i]->handleEvent(e);
        if(buttons_[i]->isClicked(e))
        {
            // ExitButton is always the last button (index = buttons_.size() - 1)
            if (i == (int)buttons_.size() - 1) {
                status_ = BACK;  // Go back to previous state
            } else {
                // Button 0: Thực đơn và gọi món -> menuTab (index 1)
                // Button 1: Quản lý đơn hàng -> orderTab (index 2)
                if (i == 0) {
                    targetTabIndex_ = 1; // menuTab
                } else if (i == 1) {
                    targetTabIndex_ = 2; // orderTab
                }
                status_ = DONE;
            }
        }
    }
}
void cashierHomeTab::render(SDL_Renderer* des_, const SDL_Rect* clip) {    
    bG_.render(des_,clip);
    for(int i=0;i<texts_.size();i++)
    {
        texts_[i].render(des_,clip);
    }
    // Render buttons first
    for(int i=0;i<buttons_.size();i++)    
        buttons_[i]->render(des_,clip);
    // Then render objects (images) on top of buttons
    for(int i=0;i<objects_.size();i++)
    {
        if (!objects_[i].render(des_,clip)) {
            std::cerr << "[cashierHomeTab::render] Failed to render object[" << i << "]" << std::endl;
        }
    }
}
void cashierHomeTab::reset()
{
    status_ = DOING;
}

//waitressHomeTab
waitressHomeTab::waitressHomeTab()//load cac image, bg vao truoc
{
    if (screen == nullptr) {
        std::cerr << "[waitressHomeTab] WARNING: screen (renderer) is nullptr!" << std::endl;
        return;
    }
    
    if (!bG_.loadImg("assets/img/HomeBG.png",screen)) {
        std::cerr << "[waitressHomeTab] Failed to load background: assets/img/HomeBG.png" << std::endl;
    }
    
    buttons_.push_back(std::make_unique<Button>(
        0,415,1280,120,
        SDL_Color{183, 28, 28,255},
        SDL_Color{154, 21, 21,255},
        "Phục vụ đơn hàng",
        SDL_Color{(255), (255), (255), (255)},
        font,false));
    buttons_.push_back(std::make_unique<Button>(
        0,550,1280,120,
        SDL_Color{183, 28, 28,255},
        SDL_Color{154, 21, 21,255},
        "Quản lý bàn",
        SDL_Color{(255), (255), (255), (255)},
        font,false));   
    
    // Add ExitButton
    auto exitBtn = std::make_unique<Button2>(
        "assets/img/ExitButton.png",
        "assets/img/HExitButton.png",
        screen,
        1170, 625,
        "",
        SDL_Color{255, 255, 255, 255},
        font);
    buttons_.push_back(std::move(exitBtn));
    objects_.emplace_back();    
    objects_.emplace_back();    
    if (!objects_[0].loadImg("assets/img/Menu.png",screen)) {
        std::cerr << "[waitressHomeTab] Failed to load image: assets/img/Menu.png" << std::endl;
    } else {
        SDL_Rect r = objects_[0].getRect();
        objects_[0].setRect(1280/2 - r.w/2, 415, r.w, r.h);       
    }    
    if (!objects_[1].loadImg("assets/img/Table.png",screen)) {
        std::cerr << "[waitressHomeTab] Failed to load image: assets/img/Table.png" << std::endl;
    } else {
        SDL_Rect r = objects_[1].getRect();
        objects_[1].setRect(1280/2 - r.w/2, 550, r.w, r.h);        
    }
}
waitressHomeTab::~waitressHomeTab()=default;
void waitressHomeTab::update()
{

}
void waitressHomeTab::handleEvent(SDL_Event& e) 
{
    for(int i=0;i<buttons_.size();i++)
    {
        buttons_[i]->handleEvent(e);
        if(buttons_[i]->isClicked(e))
        {
            // ExitButton is always the last button (index = buttons_.size() - 1)
            if (i == (int)buttons_.size() - 1) {
                status_ = BACK;  // Go back to previous state
            } else {
                // Button 0: Phục vụ đơn hàng -> waitressOrderTab (index 3)
                // Button 1: Quản lý bàn -> tableManagementTab (index 4)
                if (i == 0) {
                    targetTabIndex_ = 3; // waitressOrderTab (index 3 for Waitress)
                } else if (i == 1) {
                    targetTabIndex_ = 4; // tableManagementTab (index 4 for Waitress)
                }
                status_ = DONE;
            }
        }
    }
}
void waitressHomeTab::render(SDL_Renderer* des_, const SDL_Rect* clip) {    
    bG_.render(des_,clip);
    for(int i=0;i<texts_.size();i++)
    {
        texts_[i].render(des_,clip);
    }
    // Render buttons first
    for(int i=0;i<buttons_.size();i++)    
        buttons_[i]->render(des_,clip);
    // Then render objects (images) on top of buttons
    for(int i=0;i<objects_.size();i++)
    {
        if (!objects_[i].render(des_,clip)) {
            std::cerr << "[waitressHomeTab::render] Failed to render object[" << i << "]" << std::endl;
        }
    }
}
void waitressHomeTab::reset()
{
    status_ = DOING;
}

//tableManagementTab
tableManagementTab::tableManagementTab(TableService* tableService)
    : tableService_(tableService)
{
    if (screen == nullptr) {
        std::cerr << "[tableManagementTab] WARNING: screen (renderer) is nullptr!" << std::endl;
        return;
    }
    
    if (!bG_.loadImg("assets/img/BG.png", screen)) {
        std::cerr << "[tableManagementTab] Failed to load background: assets/img/BG.png" << std::endl;
    }
    
    // Initialize back button (top-left, red with "<-" text)
    backButton_ = std::make_unique<Button>(
        20, 20, 80, 50,
        SDL_Color{183, 28, 28, 255},
        SDL_Color{154, 21, 21, 255},
        "<-",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize table display arrays (26 tables: 25 regular + 1 takeaway)
    tableImages_.resize(26);
    tableNumberTexts_.resize(26);
    tableStatusTexts_.resize(26);
    selectedTables_.resize(26, false);
    
    // Initialize EMPTY and TAKEN buttons (positioned at bottom center)
    emptyButton_ = std::make_unique<Button>(
        400, 600, 200, 60,
        SDL_Color{76, 175, 80, 255},  // Green
        SDL_Color{56, 142, 60, 255},
        "EMPTY",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    takenButton_ = std::make_unique<Button>(
        680, 600, 200, 60,
        SDL_Color{183, 28, 28, 255},  // Red
        SDL_Color{154, 21, 21, 255},
        "TAKEN",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize table display
    updateTableDisplay();
}

tableManagementTab::~tableManagementTab() = default;

void tableManagementTab::update()
{
    // Update logic if needed
}

void tableManagementTab::reset()
{
    status_ = DOING;
    std::fill(selectedTables_.begin(), selectedTables_.end(), false);
    updateTableDisplay();
}

void tableManagementTab::handleEvent(SDL_Event& e)
{
    // Handle back button
    if (backButton_ && backButton_->isClicked(e)) {
        targetTabIndex_ = 0; // Go to home tab
        status_ = DONE;
        return;
    }
    
    // Handle table clicks
    if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
        SDL_Point p{e.button.x, e.button.y};
        
        // Check if clicked on a table (only 25 regular tables, no takeaway)
        for (int i = 0; i < 25; ++i) {
            SDL_Rect tableRect = tableImages_[i].getRect();
            if (SDL_PointInRect(&p, &tableRect)) {
                // Toggle selection
                selectedTables_[i] = !selectedTables_[i];
                updateTableDisplay();
                break;
            }
        }
        
        // Handle EMPTY button
        if (emptyButton_ && emptyButton_->isClicked(e)) {
            if (tableService_) {
                for (int i = 0; i < 25; ++i) {
                    if (selectedTables_[i]) {
                        std::string tableId = "B" + std::to_string(i + 1);
                        tableService_->capNhatTrangThaiBan(tableId, TrangThaiBan::Empty);
                    }
                }
                std::fill(selectedTables_.begin(), selectedTables_.end(), false);
                updateTableDisplay();
            }
            return;
        }
        
        // Handle TAKEN button
        if (takenButton_ && takenButton_->isClicked(e)) {
            if (tableService_) {
                for (int i = 0; i < 25; ++i) {
                    if (selectedTables_[i]) {
                        std::string tableId = "B" + std::to_string(i + 1);
                        tableService_->capNhatTrangThaiBan(tableId, TrangThaiBan::Taken);
                    }
                }
                std::fill(selectedTables_.begin(), selectedTables_.end(), false);
                updateTableDisplay();
            }
            return;
        }
    }
    
    // Update button hover states
    if (backButton_) backButton_->handleEvent(e);
    if (emptyButton_) emptyButton_->handleEvent(e);
    if (takenButton_) takenButton_->handleEvent(e);
}

void tableManagementTab::render(SDL_Renderer* des_, const SDL_Rect* clip)
{
    if (!des_) return;
    
    // Render background
    bG_.render(des_, clip);
    
    // Render back button
    if (backButton_) {
        backButton_->render(des_, clip);
    }
    
    // Render title "QUẢN LÝ BÀN" at center top
    if (font) {
        SDL_Surface* titleSurf = TTF_RenderUTF8_Blended(font, "QUẢN LÝ BÀN", SDL_Color{0, 0, 0, 255});
        if (titleSurf) {
            SDL_Texture* titleTex = SDL_CreateTextureFromSurface(des_, titleSurf);
            if (titleTex) {
                int textW, textH;
                SDL_QueryTexture(titleTex, nullptr, nullptr, &textW, &textH);
                SDL_Rect titleRect = {SCREEN_WIDTH / 2 - textW / 2, 30, textW, textH};
                SDL_RenderCopy(des_, titleTex, nullptr, &titleRect);
                SDL_DestroyTexture(titleTex);
            }
            SDL_FreeSurface(titleSurf);
        }
    }
    
    // Render tables (only 25 regular tables, no takeaway)
    for (int i = 0; i < 25; ++i) {
        if (tableImages_[i].getObj()) {
            tableImages_[i].render(des_);
        }
        if (tableNumberTexts_[i].getObj()) {
            tableNumberTexts_[i].render(des_);
        }
    }
    
    // Render EMPTY and TAKEN buttons
    if (emptyButton_) {
        emptyButton_->render(des_, clip);
    }
    if (takenButton_) {
        takenButton_->render(des_, clip);
    }
}

void tableManagementTab::updateTableDisplay()
{
    if (!tableService_ || !screen) return;
    
    // Table grid: 5 rows x 5 columns = 25 regular tables (no takeaway)
    int startX = 435;  // Moved right 85px more to center table 3 (350 + 85)
    int startY = 80;   // Moved up 70px (150 - 70)
    int tableSize = 80;
    int gap = 15;
    
    // Only render 25 regular tables (no takeaway)
    for (int i = 0; i < 25; ++i) {
        int row = i / 5;
        int col = i % 5;
        
        // Regular table
        int x = startX + col * (tableSize + gap);
        int y = startY + row * (tableSize + gap);
        
        // Get table from service
        std::string tableId = "B" + std::to_string(i + 1);
        Ban* ban = tableService_->timBanTheoMa(tableId);
        
        if (ban) {
            // Load appropriate image based on state and selection
            std::string imagePath;
            if (selectedTables_[i]) {
                if (ban->isEmpty()) {
                    imagePath = "assets/img/ChoseTableEmpty.png";
                } else {
                    imagePath = "assets/img/ChoseTableTaken.png";
                }
            } else {
                if (ban->isEmpty()) {
                    imagePath = "assets/img/TableEmpty.png";
                } else {
                    imagePath = "assets/img/TableTaken.png";
                }
            }
            
            tableImages_[i].loadImg(imagePath, screen);
            tableImages_[i].setRect(x, y, tableSize, tableSize);
            
            // Create table number text at top-left
            std::string tableNum = std::to_string(i + 1);
            SDL_Surface* numSurf = TTF_RenderUTF8_Blended(font, tableNum.c_str(), SDL_Color{0, 0, 0, 255});
            if (numSurf) {
                SDL_Texture* numTex = SDL_CreateTextureFromSurface(screen, numSurf);
                if (numTex) {
                    tableNumberTexts_[i].setObj(numTex);
                    int textWidth, textHeight;
                    SDL_QueryTexture(numTex, nullptr, nullptr, &textWidth, &textHeight);
                    tableNumberTexts_[i].setRect(x + 5, y + 5, textWidth, textHeight);
                }
                SDL_FreeSurface(numSurf);
            }
            
            // Clear status text (don't render "EMPTY"/"TAKEN")
            tableStatusTexts_[i].free();
        }
    }
}

void tableManagementTab::renderColorfulBackground(SDL_Renderer* des_)
{
    // This method is not used but kept for consistency
}

//guestHomeTab
guestHomeTab::guestHomeTab()//load cac image, bg vao truoc
{
    if (screen == nullptr) {
        std::cerr << "[guestHomeTab] WARNING: screen (renderer) is nullptr!" << std::endl;
        return;
    }
    
    if (!bG_.loadImg("assets/img/HomeBG.png",screen)) {
        std::cerr << "[guestHomeTab] Failed to load background: assets/img/HomeBG.png" << std::endl;
    }
    
    buttons_.push_back(std::make_unique<Button>(
        0,415,1280,120,
        SDL_Color{183, 28, 28,255},
        SDL_Color{154, 21, 21,255},
        "Thực đơn và gọi món",
        SDL_Color{(255), (255), (255), (255)},
        font,false));
    buttons_.push_back(std::make_unique<Button>(
        0,550,1280,120,
        SDL_Color{183, 28, 28,255},
        SDL_Color{154, 21, 21,255},
        "Hạng khách hàng",
        SDL_Color{(255), (255), (255), (255)},
        font,false));     
    // Add ExitButton
    auto exitBtn = std::make_unique<Button2>(
        "assets/img/ExitButton.png",
        "assets/img/HExitButton.png",
        screen,
        1170, 625,
        "",
        SDL_Color{255, 255, 255, 255},
        font);
    buttons_.push_back(std::move(exitBtn));
    objects_.emplace_back(); 
    objects_.emplace_back();    
    if (!objects_[0].loadImg("assets/img/Menu.png",screen)) {
        std::cerr << "[guestHomeTab] Failed to load image: assets/img/Menu.png" << std::endl;
    } else {
        SDL_Rect r = objects_[0].getRect();
        objects_[0].setRect(1280/2 - r.w/2, 415, r.w, r.h);       
    } 
    if (!objects_[1].loadImg("assets/img/NhanSu2.png",screen)) {
        std::cerr << "[guestHomeTab] Failed to load image: assets/img/Nhansu.png" << std::endl;
    } else {
        SDL_Rect r = objects_[1].getRect();
        objects_[1].setRect(1280/2 - r.w/2, 550, r.w, r.h);        
    }  
}
guestHomeTab::~guestHomeTab()=default;
void guestHomeTab::update()
{

}
void guestHomeTab::handleEvent(SDL_Event& e) 
{
    for(int i=0;i<buttons_.size();i++)
    {
        buttons_[i]->handleEvent(e);
        if(buttons_[i]->isClicked(e))
        {
            // ExitButton is always the last button (index = buttons_.size() - 1)
            if (i == (int)buttons_.size() - 1) {
                status_ = BACK;  // Go back to previous state
            } else {
                // Button 0: Thực đơn và gọi món -> menuTab (index 1)
                // Button 1: Thanh toán -> orderTab (index 2)
                if (i == 0) {
                targetTabIndex_ = 1; // menuTab
                } else if (i == 1) {
                    targetTabIndex_ = 2; // orderTab
                }
                status_ = DONE;
            }
        }
    }
}
void guestHomeTab::render(SDL_Renderer* des_, const SDL_Rect* clip) {    
    bG_.render(des_,clip);
    for(int i=0;i<texts_.size();i++)
    {
        texts_[i].render(des_,clip);
    }
    // Render buttons first
    for(int i=0;i<buttons_.size();i++)    
        buttons_[i]->render(des_,clip);
    // Then render objects (images) on top of buttons
    for(int i=0;i<objects_.size();i++)
    {
        if (!objects_[i].render(des_,clip)) {
            std::cerr << "[guestHomeTab::render] Failed to render object[" << i << "]" << std::endl;
        }
    }
}
void guestHomeTab::reset()
{
    status_ = DOING;
}

//chefHomeTab
chefHomeTab::chefHomeTab()//load cac image, bg vao truoc
{
    if (screen == nullptr) {
        std::cerr << "[chefHomeTab] WARNING: screen (renderer) is nullptr!" << std::endl;
        return;
    }
    
    if (!bG_.loadImg("assets/img/HomeBG.png",screen)) {
        std::cerr << "[chefHomeTab] Failed to load background: assets/img/HomeBG.png" << std::endl;
    }
    
    buttons_.push_back(std::make_unique<Button>(
        0,415,1280,120,
        SDL_Color{183, 28, 28,255},
        SDL_Color{154, 21, 21,255},
        "Lên món",
        SDL_Color{(255), (255), (255), (255)},
        font,false));    
    // Add ExitButton
    auto exitBtn = std::make_unique<Button2>(
        "assets/img/ExitButton.png",
        "assets/img/HExitButton.png",
        screen,
        1170, 625,
        "",
        SDL_Color{255, 255, 255, 255},
        font);
    buttons_.push_back(std::move(exitBtn));
    objects_.emplace_back();    
    if (!objects_[0].loadImg("assets/img/Chef.png",screen)) {
        std::cerr << "[chefHomeTab] Failed to load image: assets/img/Menu.png" << std::endl;
    } else {
        SDL_Rect r = objects_[0].getRect();
        objects_[0].setRect(1280/2 - r.w/2, 415, r.w, r.h);
    }    
}
chefHomeTab::~chefHomeTab()=default;
void chefHomeTab::update()
{

}
void chefHomeTab::handleEvent(SDL_Event& e) 
{
    for(int i=0;i<buttons_.size();i++)
    {
        buttons_[i]->handleEvent(e);
        if(buttons_[i]->isClicked(e))
        {
            // ExitButton is always the last button (index = buttons_.size() - 1)
            if (i == (int)buttons_.size() - 1) {
                status_ = BACK;  // Go back to previous state
            } else {
                // Button 0: Lên món -> kitchenTab (index 3 for Chef role)
                // Tab order: 0=chefHomeTab, 1=menuTab, 2=orderTab, 3=kitchenTab
                if (i == 0) {
                    targetTabIndex_ = 3; // kitchenTab
                }
                status_ = DONE;
            }
        }
    }
}
void chefHomeTab::render(SDL_Renderer* des_, const SDL_Rect* clip) {    
    bG_.render(des_,clip);
    for(int i=0;i<texts_.size();i++)
    {
        texts_[i].render(des_,clip);
    }
    // Render buttons first
    for(int i=0;i<buttons_.size();i++)    
        buttons_[i]->render(des_,clip);
    // Then render objects (images) on top of buttons
    for(int i=0;i<objects_.size();i++)
    {
        if (!objects_[i].render(des_,clip)) {
            std::cerr << "[chefHomeTab::render] Failed to render object[" << i << "]" << std::endl;
        }
    }
}
void chefHomeTab::reset()
{
    status_ = DOING;
}

//managerHomeTab
managerHomeTab::managerHomeTab()//load cac image, bg vao truoc
{
    if (screen == nullptr) {
        std::cerr << "[managerHomeTab] WARNING: screen (renderer) is nullptr!" << std::endl;
        return;
    }
    
    if (!bG_.loadImg("assets/img/HomeBG.png",screen)) {
        std::cerr << "[managerHomeTab] Failed to load background: assets/img/HomeBG.png" << std::endl;
    }
    
    buttons_.push_back(std::make_unique<Button>(
        0,270,1280,120,
        SDL_Color{183, 28, 28,255},
        SDL_Color{154, 21, 21,255},
        "Quản lý nhân sự",
        SDL_Color{(255), (255), (255), (255)},
        font,false));
    buttons_.push_back(std::make_unique<Button>(
        0,415 ,1280,120,
        SDL_Color{183, 28, 28,255},
        SDL_Color{154, 21, 21,255}, 
        "Quản lý menu",
        SDL_Color{(255), (255), (255), (255)},
        font,false));
    buttons_.push_back(std::make_unique<Button>(
        0,560,1280,120,
        SDL_Color{183, 28, 28,255},
        SDL_Color{154, 21, 21,255}, 
        "Báo cáo doanh thu",
        SDL_Color{(255), (255), (255), (255)},
        font,false));
    // Add ExitButton
    auto exitBtn = std::make_unique<Button2>(
        "assets/img/ExitButton.png",
        "assets/img/HExitButton.png",
        screen,
        1170, 625,
        "",
        SDL_Color{255, 255, 255, 255},
        font);
    buttons_.push_back(std::move(exitBtn));
    objects_.emplace_back();
    objects_.emplace_back();
    objects_.emplace_back();
    if (!objects_[0].loadImg("assets/img/NhanSu2.png",screen)) {
        std::cerr << "[managerHomeTab] Failed to load image: assets/img/Menu.png" << std::endl;
    } else {
        SDL_Rect r = objects_[0].getRect();
        objects_[0].setRect(1280/2 - r.w/2, 270, r.w, r.h);        
    }
    if (!objects_[1].loadImg("assets/img/Menu.png",screen)) {
        std::cerr << "[managerHomeTab] Failed to load image: assets/img/Menu.png" << std::endl;
    } else {
        SDL_Rect r = objects_[1].getRect();
        objects_[1].setRect(1280/2 - r.w/2, 415, r.w, r.h);        
    }
    if (!objects_[2].loadImg("assets/img/Report.png",screen)) {
        std::cerr << "[managerHomeTab] Failed to load image: assets/img/Report.png" << std::endl;
    } else {
        SDL_Rect r = objects_[2].getRect();
        objects_[2].setRect(1280/2 - r.w/2, 560, r.w, r.h);        
    }
}
managerHomeTab::~managerHomeTab()=default;
void managerHomeTab::update()
{

}
void managerHomeTab::handleEvent(SDL_Event& e) 
{
    for(int i=0;i<buttons_.size();i++)
    {
        buttons_[i]->handleEvent(e);
        if(buttons_[i]->isClicked(e))
        {
            // ExitButton is always the last button (index = buttons_.size() - 1)
            if (i == (int)buttons_.size() - 1) {
                status_ = BACK;  // Go back to previous state
            } else {
                // Button 0: Quản lý nhân sự -> accountManagementTab (index 3)
                // Button 1: Quản lý menu -> menuManagementTab (index 4)
                // Button 2: Báo cáo doanh thu -> revenueReportTab (index 5)
                if (i == 0) {
                    targetTabIndex_ = 3; // accountManagementTab
                } else if (i == 1) {
                    targetTabIndex_ = 4; // menuManagementTab
                } else if (i == 2) {
                    targetTabIndex_ = 5; // revenueReportTab
                }
                status_ = DONE;
            }
        }
    }
}
void managerHomeTab::render(SDL_Renderer* des_, const SDL_Rect* clip) {    
    bG_.render(des_,clip);
    for(int i=0;i<texts_.size();i++)
    {
        texts_[i].render(des_,clip);
    }
    // Render buttons first
    for(int i=0;i<buttons_.size();i++)    
        buttons_[i]->render(des_,clip);
    // Then render objects (images) on top of buttons
    for(int i=0;i<objects_.size();i++)
    {
        if (!objects_[i].render(des_,clip)) {
            std::cerr << "[managerHomeTab::render] Failed to render object[" << i << "]" << std::endl;
        }
    }
}
void managerHomeTab::reset()
{
    status_ = DOING;
}

//menuTab implementation
menuTab::menuTab(MenuService* menuService, OrderService* orderService, AuthService* authService)
    : menuService_(menuService), orderService_(orderService), authService_(authService), currentPage_(0), itemsPerPage_(5), 
      lastSearchText_(""), showCartPopup_(false), showSuccessPopup_(false), currentOrderId_(-1)
{
    if (screen == nullptr) {
        std::cerr << "[menuTab] WARNING: screen (renderer) is nullptr!" << std::endl;
        return;
    }
    
    if (!bG_.loadImg("assets/img/BG.png", screen)) {
        std::cerr << "[menuTab] Failed to load background: assets/img/BG.png" << std::endl;
        // Try alternative name
        if (!bG_.loadImg("assets/img/BG.png", screen)) {
            std::cerr << "[menuTab] Failed to load background: assets/img/BG.png" << std::endl;
        }
    }
    
    // Initialize search input
    searchInput_ = std::make_unique<TextInput>(
        240, 100, 800, 50,
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Tìm kiếm món ăn...",
        false
    );
    
    // Initialize back button (top-left)
    backButton_ = std::make_unique<Button>(
        20, 20, 60, 60,
        SDL_Color{183, 28, 28, 255},
        SDL_Color{154, 21, 21, 255},
        "<-",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize pagination arrows
    leftArrow_ = std::make_unique<Button>(
        50, 140, 60, 60,
        SDL_Color{100, 100, 100, 255},
        SDL_Color{150, 150, 150, 255},
        "<",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    rightArrow_ = std::make_unique<Button>(
        1170, 140, 60, 60,
        SDL_Color{100, 100, 100, 255},
        SDL_Color{150, 150, 150, 255},
        ">",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize Cart button (top-right) using Button2
    cartButton_ = std::make_unique<Button2>(
        "assets/img/Cart.png",
        "assets/img/Cart2.png", // Can use same image for hover or load different one
        screen,
        1100, 20,
        "",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize cart popup
    showCartPopup_ = false;
    // Cart popup background (semi-transparent overlay + white box)
    cartPopupBG_.setRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    
    // Close button for cart popup
    closeCartButton_ = std::make_unique<Button>(
        1050, 50, 50, 50,
        SDL_Color{183, 28, 28, 255},
        SDL_Color{154, 21, 21, 255},
        "X",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Checkout button
    checkoutButton_ = std::make_unique<Button>(
        500, 600, 280, 60,
        SDL_Color{76, 175, 80, 255},
        SDL_Color{56, 142, 60, 255},
        "Thanh toán",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize cart item display arrays (max 10 items)
    cartItemNameTexts_.resize(10);
    cartItemPriceTexts_.resize(10);
    cartItemQuantityTexts_.resize(10);
    cartItemRemoveButtons_.resize(10);
    for (int i = 0; i < 10; i++) {
        cartItemRemoveButtons_[i] = std::make_unique<Button>(
            900, 150 + i * 40, 80, 35,
            SDL_Color{183, 28, 28, 255},
            SDL_Color{154, 21, 21, 255},
            "Xóa",
            SDL_Color{255, 255, 255, 255},
            font,
            true
        );
    }
    
    // Initialize arrays for 5 menu items
    menuItemImages_.resize(5);
    menuItemNameTexts_.resize(5);
    menuItemPriceTexts_.resize(5);
    quantityTexts_.resize(5);
    plusButtons_.resize(5);
    minusButtons_.resize(5);
    
    // Initialize buttons for each menu item slot
    for (int i = 0; i < 5; i++) {
        int yPos = 200 + i * 100;
        
        // Plus button (right side)
        plusButtons_[i] = std::make_unique<Button>(
            1100, yPos + 10, 40, 40,
            SDL_Color{0, 150, 0, 255},
            SDL_Color{0, 200, 0, 255},
            "+",
            SDL_Color{255, 255, 255, 255},
            font,
            true
        );
        
        // Minus button (left of plus)
        minusButtons_[i] = std::make_unique<Button>(
            950, yPos + 10, 40, 40,
            SDL_Color{150, 0, 0, 255},
            SDL_Color{200, 0, 0, 255},
            "-",
            SDL_Color{255, 255, 255, 255},
            font,
            true
        );
    }
    
    // Initialize success popup
    // Load QR code image
    if (!qrCodeImage_.loadImg("assets/img/QR.png", screen)) {
        std::cerr << "[menuTab] Failed to load QR code: assets/img/QR.png" << std::endl;
    }
    qrCodeImage_.setRect(500, 250, 280, 280);
    
    // Initialize close button for success popup
    closeSuccessButton_ = std::make_unique<Button>(
        850, 160, 30, 30,
        SDL_Color{183, 28, 28, 255},
        SDL_Color{154, 21, 21, 255},
        "X",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize payment confirmation button
    paymentSuccessButton_ = std::make_unique<Button>(
        500, 550, 280, 60,
        SDL_Color{76, 175, 80, 255},
        SDL_Color{56, 142, 60, 255},
        "Xác nhận",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize search results
    updateSearchResults();
    updatePageDisplay();
}

menuTab::~menuTab() = default;

void menuTab::update()
{
    if (!searchInput_) return;
    
    std::string currentText = searchInput_->getText();
    if (currentText != lastSearchText_) {
        lastSearchText_ = currentText;
        updateSearchResults();
        updatePageDisplay();
    }
}

void menuTab::handleEvent(SDL_Event& e)
{
    if (!searchInput_) return;
    
    // Handle back button - go back to home tab (index 0)
    if (backButton_ && backButton_->isClicked(e)) {
        targetTabIndex_ = 0; // Go to home tab
        status_ = DONE;
        return;
    }
    
    // Handle success popup events first (if popup is open)
    if (showSuccessPopup_) {
        // Handle payment success button click
        if (paymentSuccessButton_) {
            // Update hover state first
            paymentSuccessButton_->handleEvent(e);
            
            // Check if button is clicked (either via isClicked or direct click detection)
            bool buttonClicked = false;
            if (paymentSuccessButton_->isClicked(e)) {
                buttonClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                // Fallback: check if click is within button rect
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = paymentSuccessButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    buttonClicked = true;
                }
            }
            
            if (buttonClicked) {
                if (orderService_ && currentOrderId_ > 0) {
                    // Update payment method
                    orderService_->capNhatPhuongThucThanhToan(currentOrderId_, "QR Code");
                    // Update order status to "Cho thanh toan" (waiting for payment confirmation from cashier)
                    orderService_->capNhatTrangThai(currentOrderId_, TrangThaiDonHang::ChoThanhToan);
                    std::cout << "[menuTab] Order #" << currentOrderId_ << " confirmed. Waiting for cashier to mark as paid." << std::endl;
                }
                showSuccessPopup_ = false;
                // Return to previous tab
                status_ = BACK;
                return;
            }
        }
        
        // Close popup on close button click
        if (closeSuccessButton_) {
            // Update hover state first
            closeSuccessButton_->handleEvent(e);
            
            // Check if button is clicked (either via isClicked or direct click detection)
            bool buttonClicked = false;
            if (closeSuccessButton_->isClicked(e)) {
                buttonClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                // Fallback: check if click is within button rect
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = closeSuccessButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    buttonClicked = true;
                }
            }
            
            if (buttonClicked) {
                showSuccessPopup_ = false;
                return;
            }
        }
        
        // Close popup if clicking outside (on overlay)
        if (e.type == SDL_MOUSEBUTTONDOWN) {
            SDL_Point p{e.button.x, e.button.y};
            // Check if click is outside popup box (400, 150, 480, 500)
            SDL_Rect popupRect{400, 150, 480, 500};
            if (!SDL_PointInRect(&p, &popupRect)) {
                showSuccessPopup_ = false;
                return;
            }
        }
        
        // Don't process other events when popup is open
        return;
    }
    
    // Handle cart popup events (if popup is open)
    if (showCartPopup_) {
        // Close popup on close button click
        if (closeCartButton_) {
            // Update hover state first
            closeCartButton_->handleEvent(e);
            
            // Check if button is clicked (either via isClicked or direct click detection)
            bool buttonClicked = false;
            if (closeCartButton_->isClicked(e)) {
                buttonClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
                // Fallback: check if click is within button rect
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = closeCartButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    buttonClicked = true;
                }
            }
            
            if (buttonClicked) {
                showCartPopup_ = false;
                return;
            }
        }
        
        // Handle checkout button
        if (checkoutButton_) {
            // Update hover state first
            checkoutButton_->handleEvent(e);
            
            // Check if button is clicked (either via isClicked or direct click detection)
            bool buttonClicked = false;
            if (checkoutButton_->isClicked(e)) {
                buttonClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                // Fallback: check if click is within button rect
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = checkoutButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    buttonClicked = true;
                }
            }
            
            if (buttonClicked) {
                // Check if cart has any items with quantity > 0
                bool hasItems = false;
                for (const auto& pair : cart_) {
                    if (pair.second > 0) {
                        hasItems = true;
                        break;
                    }
                }
                
                // Process checkout
                if (!orderService_) {
                    std::cerr << "[menuTab] Cannot checkout: OrderService is null" << std::endl;
                    return;
                }
                if (!hasItems) {
                    std::cerr << "[menuTab] Cannot checkout: Cart is empty or all items have quantity 0" << std::endl;
                    return;
                }
            
                // Get customer phone number from current user (if logged in as Guest)
                std::string customerPhone = "";
                if (authService_) {
                    User* currentUser = authService_->getCurrentUser();
                    if (currentUser) {
                        customerPhone = currentUser->getSDT();
                    }
                }
                
                // Create order with customer phone number
                int orderId = orderService_->taoDonHang("Khach hang", customerPhone);
                currentOrderId_ = orderId;
                
                // Add items to order
                auto allMon = menuService_->getDanhSachMon();
                for (const auto& pair : cart_) {
                    int menuId = pair.first;
                    int quantity = pair.second;
                    
                    // Only add items with quantity > 0
                    if (quantity <= 0) continue;
                    
                    // Find Mon pointer
                    Mon* monPtr = nullptr;
                    for (auto& mon : allMon) {
                        if (mon.id == menuId) {
                            monPtr = &mon;
                            break;
                        }
                    }
                    
                    if (monPtr) {
                        orderService_->themMonVaoDon(orderId, monPtr, quantity);
                    }
                }
                
                // Don't update status to "Da thanh toan" yet - wait for payment confirmation
                // Status will be updated when user clicks "Thanh toán thành công"
                
                std::cout << "[menuTab] Checkout successful. Order ID: " << orderId << ". Waiting for payment confirmation." << std::endl;
                
                // Show success popup with QR code
                showCartPopup_ = false;
                showSuccessPopup_ = true;
                cart_.clear(); // Clear cart after checkout
                return;
            }
        }
        
        // Handle remove buttons for cart items - only items with quantity > 0
        std::vector<std::pair<int, int>> cartItems; // menuId, quantity
        for (const auto& pair : cart_) {
            if (pair.second > 0) {  // Only include items with quantity > 0
                cartItems.push_back(pair);
            }
        }
        
        // Process remove button clicks first
        for (size_t i = 0; i < cartItems.size() && i < cartItemRemoveButtons_.size(); i++) {
            if (cartItemRemoveButtons_[i]) {
                // Update hover state first
                cartItemRemoveButtons_[i]->handleEvent(e);
                
                // Check if button is clicked
                bool buttonClicked = false;
                if (cartItemRemoveButtons_[i]->isClicked(e)) {
                    buttonClicked = true;
                } else if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
                    // Fallback: check if click is within button rect
                    SDL_Point p{e.button.x, e.button.y};
                    SDL_Rect buttonRect = cartItemRemoveButtons_[i]->getRect();
                    if (SDL_PointInRect(&p, &buttonRect)) {
                        buttonClicked = true;
                    }
                }
                
                if (buttonClicked) {
                    int menuId = cartItems[i].first;
                    cart_.erase(menuId);  // Remove from cart
                    updateCartPopupDisplay(); // Update display after removal
                    std::cout << "[menuTab] Removed item " << menuId << " from cart" << std::endl;
                    return;
                }
            }
        }
        
        // Close popup if clicking outside (on overlay) - but only if not clicking on any button
        if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
            SDL_Point p{e.button.x, e.button.y};
            SDL_Rect popupRect{300, 100, 680, 580};
            
            // Check if click is on any button inside popup
            bool clickedOnButton = false;
            if (closeCartButton_) {
                SDL_Rect buttonRect = closeCartButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    clickedOnButton = true;
                }
            }
            if (checkoutButton_) {
                SDL_Rect buttonRect = checkoutButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    clickedOnButton = true;
                }
            }
            // Check remove buttons
            for (size_t i = 0; i < cartItems.size() && i < cartItemRemoveButtons_.size(); i++) {
                if (cartItemRemoveButtons_[i]) {
                    SDL_Rect buttonRect = cartItemRemoveButtons_[i]->getRect();
                    if (SDL_PointInRect(&p, &buttonRect)) {
                        clickedOnButton = true;
                        break;
                    }
                }
            }
            
            // Only close if clicking outside popup AND not on any button
            if (!SDL_PointInRect(&p, &popupRect) && !clickedOnButton) {
                showCartPopup_ = false;
                return;
            }
        }
        
        // Don't process other events when popup is open
        return;
    }
    
    // Handle search input
    std::string textBefore = searchInput_->getText();
    searchInput_->handleEvent(e);
    std::string textAfter = searchInput_->getText();
    
    // Update search results immediately if text changed
    if (textBefore != textAfter) {
        lastSearchText_ = textAfter;
        updateSearchResults();
        updatePageDisplay();
    }
    
    // Handle Cart button
    if (cartButton_ && cartButton_->isClicked(e)) {
        showCartPopup_ = true;
        updateCartPopupDisplay();
        std::cout << "[menuTab] Cart button clicked. Items in cart: " << cart_.size() << std::endl;
        return;
    }
    
    
    // Handle back button - go back to home tab (index 0)
    if (backButton_ && backButton_->isClicked(e)) {
        targetTabIndex_ = 0; // Go to home tab
        status_ = DONE;
        return;
    }
    
    // Handle pagination arrows
    int totalPages = getTotalPages();
    if (totalPages > 1) {
        if (leftArrow_ && leftArrow_->isClicked(e)) {
            if (currentPage_ > 0) {
                currentPage_--;
                updatePageDisplay();
            }
        }
        if (rightArrow_ && rightArrow_->isClicked(e)) {
            if (currentPage_ < totalPages - 1) {
                currentPage_++;
                updatePageDisplay();
            }
        }
    }
    
    // Handle +/- buttons for menu items
    int startIdx = currentPage_ * itemsPerPage_;
    for (int i = 0; i < 5; i++) {
        int itemIdx = startIdx + i;
        if (itemIdx >= (int)currentResults_.size()) break;
        
        const Mon& mon = currentResults_[itemIdx];
        int menuId = mon.id;
        
        if (plusButtons_[i] && plusButtons_[i]->isClicked(e)) {
            cart_[menuId]++;
            updateQuantityText(i);
        }
        if (minusButtons_[i] && minusButtons_[i]->isClicked(e)) {
            if (cart_[menuId] > 0) {
                cart_[menuId]--;
                updateQuantityText(i);
            }
        }
    }
    
    // Update button hover states
    if (backButton_) backButton_->handleEvent(e);
    if (cartButton_) cartButton_->handleEvent(e);
    if (leftArrow_) leftArrow_->handleEvent(e);
    if (rightArrow_) rightArrow_->handleEvent(e);
    for (int i = 0; i < 5; i++) {
        if (plusButtons_[i]) plusButtons_[i]->handleEvent(e);
        if (minusButtons_[i]) minusButtons_[i]->handleEvent(e);
    }
    
    // Update cart popup button hover states (always update hover, even if popup is not open)
    if (closeCartButton_) closeCartButton_->handleEvent(e);
    if (checkoutButton_) checkoutButton_->handleEvent(e);
    // Update hover states for all remove buttons (even if popup is not open)
    for (size_t i = 0; i < cartItemRemoveButtons_.size(); i++) {
        if (cartItemRemoveButtons_[i]) cartItemRemoveButtons_[i]->handleEvent(e);
    }
    
    // Update success popup button hover states
    if (showSuccessPopup_) {
        if (closeSuccessButton_) closeSuccessButton_->handleEvent(e);
        if (paymentSuccessButton_) paymentSuccessButton_->handleEvent(e);
    }
}

void menuTab::render(SDL_Renderer* des_, const SDL_Rect* clip)
{
    if (!des_) return;
    
    // Render background
    bG_.render(des_, clip);
    
    // Render back button
    if (backButton_) {
        backButton_->render(des_, clip);
    }
    
    // Render Cart button (Button2 handles image rendering)
    if (cartButton_) {
        cartButton_->render(des_, clip);
    }
    
    // Render search input with background
    if (searchInput_) {
        // Render background rectangle for search input
        SDL_Rect searchRect = {240, 100, 800, 50};
        SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
        SDL_RenderFillRect(des_, &searchRect);
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
        SDL_RenderDrawRect(des_, &searchRect);
        searchInput_->render(des_);
    }
    
    // Render pagination arrows (only if more than 1 page)
    int totalPages = getTotalPages();
    if (totalPages > 1) {
        if (leftArrow_) {
            // Disable visual if on first page
            if (currentPage_ == 0) {
                // Render with disabled color
                SDL_SetRenderDrawColor(des_, 50, 50, 50, 255);
                SDL_Rect disabledRect = leftArrow_->getRect();
                SDL_RenderFillRect(des_, &disabledRect);
            } else {
                leftArrow_->render(des_, clip);
            }
        }
        if (rightArrow_) {
            // Disable visual if on last page
            if (currentPage_ >= totalPages - 1) {
                SDL_SetRenderDrawColor(des_, 50, 50, 50, 255);
                SDL_Rect disabledRect = rightArrow_->getRect();
                SDL_RenderFillRect(des_, &disabledRect);
            } else {
                rightArrow_->render(des_, clip);
            }
        }
    }
    
    // Render menu items for current page
    int startIdx = currentPage_ * itemsPerPage_;
    for (int i = 0; i < 5; i++) {
        int itemIdx = startIdx + i;
        if (itemIdx >= (int)currentResults_.size()) break;
        
        const Mon& mon = currentResults_[itemIdx];
        int yPos = 200 + i * 100;
        renderMenuItem(i, mon, yPos, des_);
    }
    
    // Render cart popup if open
    if (showCartPopup_) {
        renderCartPopup(des_);
    }
    
    // Render success popup if open
    if (showSuccessPopup_) {
        renderSuccessPopup(des_);
    }
}

void menuTab::reset()
{
    status_ = DOING;
    currentPage_ = 0;
    lastSearchText_ = "";
    if (searchInput_) {
        searchInput_->setText("");
    }
    updateSearchResults();
    updatePageDisplay();
}

void menuTab::updateSearchResults()
{
    if (!menuService_) {
        std::cerr << "[menuTab::updateSearchResults] WARNING: menuService_ is nullptr!" << std::endl;
        currentResults_.clear();
        return;
    }
    
    std::string searchText = searchInput_ ? searchInput_->getText() : "";
    
    std::vector<Mon> allItems;
    if (searchText.empty()) {
        // Show all items
        allItems = menuService_->getDanhSachMon();
        std::cout << "[menuTab] Loaded " << allItems.size() << " menu items" << std::endl;
    } else {
        // Search by prefix
        allItems = menuService_->searchMonTheoPrefix(searchText, 100);
        std::cout << "[menuTab] Search '" << searchText << "' found " << allItems.size() << " items" << std::endl;
    }
    
    // Filter out "bánh mì kẹp thịt", "pepsi", and "pizza thập cẩm"
    currentResults_.clear();
    for (const auto& mon : allItems) {
        if (mon.tenMon != "bánh mì kẹp thịt" && mon.tenMon != "Bánh mì kẹp thịt" && 
            mon.tenMon != "pepsi" && mon.tenMon != "Pepsi" &&
            mon.tenMon != "Pepsi" && mon.tenMon != "PEPSI" &&
            mon.tenMon != "pizza thập cẩm" && mon.tenMon != "Pizza thập cẩm" &&
            mon.tenMon != "Pizza thập cẩm") {
            currentResults_.push_back(mon);
        }
    }
    
    // Reset to first page
    currentPage_ = 0;
}

void menuTab::updatePageDisplay()
{
    if (!screen) return;
    
    int startIdx = currentPage_ * itemsPerPage_;
    
    for (int i = 0; i < 5; i++) {
        int itemIdx = startIdx + i;
        int yPos = 200 + i * 100;
        
        if (itemIdx < (int)currentResults_.size()) {
            const Mon& mon = currentResults_[itemIdx];
            
            // Load image: 
            // - Items before "gà rán cay": use images 23-33 (index 0-10)
            // - "gà rán cay" (first gà item after pizza thập cẩm): use image 34 (pizza thập cẩm's image)
            // - Items after "gà rán cay": use images 35-39
            int imageNumber;
            if (mon.tenMon == "Gà rán cay" || mon.tenMon == "gà rán cay" || mon.tenMon == "Gà rán cay") {
                // Gà rán cay uses pizza thập cẩm's image (34)
                imageNumber = 34;
            } else {
                // Find index of "gà rán cay" in currentResults_
                int gaRanCayIndex = -1;
                for (size_t j = 0; j < currentResults_.size(); j++) {
                    if (currentResults_[j].tenMon == "Gà rán cay" || 
                        currentResults_[j].tenMon == "gà rán cay" || 
                        currentResults_[j].tenMon == "Gà rán cay") {
                        gaRanCayIndex = (int)j;
                        break;
                    }
                }
                
                if (gaRanCayIndex >= 0 && itemIdx < gaRanCayIndex) {
                    // Before gà rán cay: use images 23-33
                    imageNumber = 23 + itemIdx;
                } else if (gaRanCayIndex >= 0 && itemIdx > gaRanCayIndex) {
                    // After gà rán cay: use images 35-39
                    int offsetFromGaRanCay = itemIdx - gaRanCayIndex - 1;
                    imageNumber = 35 + offsetFromGaRanCay;
                    // Cap at 39
                    if (imageNumber > 39) imageNumber = 39;
                } else {
                    // Fallback: if gà rán cay not found, use sequential numbering
                    imageNumber = 23 + itemIdx;
                    if (imageNumber > 39) imageNumber = 39;
                }
            }
            
            std::ostringstream imagePathStream;
            imagePathStream << "assets/img/" << imageNumber << ".png";
            std::string imagePath = imagePathStream.str();
            if (!menuItemImages_[i].loadImg(imagePath, screen)) {
                std::cerr << "[menuTab] Failed to load image: " << imagePath << std::endl;
            } else {
                menuItemImages_[i].setRect(100, yPos, 80, 80);
            }
            
            // Create name text texture
            if (font) {
                SDL_Surface* nameSurf = TTF_RenderUTF8_Blended(font, mon.tenMon.c_str(), SDL_Color{0, 0, 0, 255});
                if (nameSurf) {
                    SDL_Texture* nameTex = SDL_CreateTextureFromSurface(screen, nameSurf);
                    if (nameTex) {
                        // Store in BaseObject (we'll need to manually manage this)
                        // For now, we'll render directly in renderMenuItem
                        SDL_FreeSurface(nameSurf);
                        // Note: We'll render text directly in renderMenuItem
                    }
                }
            }
            
            // Update quantity text
            updateQuantityText(i);
        } else {
            // Clear/hide this slot
            menuItemImages_[i].free();
        }
    }
}

void menuTab::renderMenuItem(int index, const Mon& mon, int yPos, SDL_Renderer* des_)
{
    if (!des_ || !font) return;
    
    // Render background rectangle for menu item
    SDL_Rect itemRect = {50, yPos, 1180, 90};
    SDL_SetRenderDrawColor(des_, 255, 90, 90, 255);  // #ff5a5a background (255, 90, 90)
    SDL_RenderFillRect(des_, &itemRect);
    SDL_SetRenderDrawColor(des_, 255, 90, 90, 255);  // #ff5a5a border (same color)
    SDL_RenderDrawRect(des_, &itemRect);
    
    // Render image
    if (menuItemImages_[index].getObj()) {
        menuItemImages_[index].render(des_);
    }
    
    // Render name
    SDL_Surface* nameSurf = TTF_RenderUTF8_Blended(font, mon.tenMon.c_str(), SDL_Color{0, 0, 0, 255});
    if (nameSurf) {
        SDL_Texture* nameTex = SDL_CreateTextureFromSurface(des_, nameSurf);
        if (nameTex) {
            int textW, textH;
            SDL_QueryTexture(nameTex, nullptr, nullptr, &textW, &textH);
            SDL_Rect nameRect = {200, yPos + 10, textW, textH};
            SDL_RenderCopy(des_, nameTex, nullptr, &nameRect);
            SDL_DestroyTexture(nameTex);
        }
        SDL_FreeSurface(nameSurf);
    }
    
    // Render price
    std::ostringstream priceStream;
    priceStream << std::fixed << std::setprecision(0) << "Giá: " << mon.gia << "k";
    std::string priceStr = priceStream.str();
    SDL_Surface* priceSurf = TTF_RenderUTF8_Blended(font, priceStr.c_str(), SDL_Color{0, 0, 0, 255});
    if (priceSurf) {
        SDL_Texture* priceTex = SDL_CreateTextureFromSurface(des_, priceSurf);
        if (priceTex) {
            int textW, textH;
            SDL_QueryTexture(priceTex, nullptr, nullptr, &textW, &textH);
            SDL_Rect priceRect = {200, yPos + 40, textW, textH};
            SDL_RenderCopy(des_, priceTex, nullptr, &priceRect);
            SDL_DestroyTexture(priceTex);
        }
        SDL_FreeSurface(priceSurf);
    }
    
    // Render quantity text (between - and + buttons)
    int quantity = cart_[mon.id];
    std::string qtyStr = std::to_string(quantity);
    SDL_Surface* qtySurf = TTF_RenderUTF8_Blended(font, qtyStr.c_str(), SDL_Color{0, 0, 0, 255});
    if (qtySurf) {
        SDL_Texture* qtyTex = SDL_CreateTextureFromSurface(des_, qtySurf);
        if (qtyTex) {
            int textW, textH;
            SDL_QueryTexture(qtyTex, nullptr, nullptr, &textW, &textH);
            SDL_Rect qtyRect = {1045, yPos + 20, textW, textH};
            SDL_RenderCopy(des_, qtyTex, nullptr, &qtyRect);
            SDL_DestroyTexture(qtyTex);
        }
        SDL_FreeSurface(qtySurf);
    }
    
    // Render buttons
    if (minusButtons_[index]) {
        minusButtons_[index]->render(des_);
    }
    if (plusButtons_[index]) {
        plusButtons_[index]->render(des_);
    }
}

int menuTab::getTotalPages() const
{
    if (currentResults_.empty()) return 1;
    return (currentResults_.size() + itemsPerPage_ - 1) / itemsPerPage_;
}

void menuTab::updateQuantityText(int index)
{
    int startIdx = currentPage_ * itemsPerPage_;
    int itemIdx = startIdx + index;
    if (itemIdx >= (int)currentResults_.size()) return;
    
    // Quantity text is rendered directly in renderMenuItem, so this is a no-op
    // But we keep it for potential future use
}

void menuTab::updateCartPopupDisplay()
{
    if (!screen || !menuService_) return;
    
    // Get cart items - only items with quantity > 0
    std::vector<std::pair<int, int>> cartItems; // menuId, quantity
    for (const auto& pair : cart_) {
        if (pair.second > 0) {  // Only include items with quantity > 0
            cartItems.push_back(pair);
        }
    }
    
    // Clear all text objects first
    for (size_t i = 0; i < 10; i++) {
        cartItemNameTexts_[i].free();
        cartItemPriceTexts_[i].free();
        cartItemQuantityTexts_[i].free();
    }
    
    // Update text for each cart item (max 10)
    for (size_t i = 0; i < cartItems.size() && i < 10; i++) {
        int menuId = cartItems[i].first;
        int quantity = cartItems[i].second;
        
        auto monOpt = menuService_->timMonTheoId(menuId);
        if (!monOpt.has_value()) continue;
        const Mon& mon = monOpt.value();
        
        // Update name text
        std::string nameText = mon.tenMon;
        SDL_Surface* nameSurf = TTF_RenderUTF8_Blended(font, nameText.c_str(), SDL_Color{0, 0, 0, 255});
        if (nameSurf) {
            cartItemNameTexts_[i].free();
            SDL_Texture* nameTex = SDL_CreateTextureFromSurface(screen, nameSurf);
            if (nameTex) {
                cartItemNameTexts_[i].setObj(nameTex);
                int textW, textH;
                SDL_QueryTexture(nameTex, nullptr, nullptr, &textW, &textH);
                cartItemNameTexts_[i].setRect(320, 150 + (int)i * 40, textW, textH);
            }
            SDL_FreeSurface(nameSurf);
        }
        
        // Update price text
        std::ostringstream priceStream;
        priceStream << std::fixed << std::setprecision(0) << mon.gia << "k";
        SDL_Surface* priceSurf = TTF_RenderUTF8_Blended(font, priceStream.str().c_str(), SDL_Color{0, 0, 0, 255});
        if (priceSurf) {
            cartItemPriceTexts_[i].free();
            SDL_Texture* priceTex = SDL_CreateTextureFromSurface(screen, priceSurf);
            if (priceTex) {
                cartItemPriceTexts_[i].setObj(priceTex);
                int textW, textH;
                SDL_QueryTexture(priceTex, nullptr, nullptr, &textW, &textH);
                cartItemPriceTexts_[i].setRect(600, 150 + (int)i * 40, textW, textH);
            }
            SDL_FreeSurface(priceSurf);
        }
        
        // Update quantity text
        std::ostringstream qtyStream;
        qtyStream << "x" << quantity;
        SDL_Surface* qtySurf = TTF_RenderUTF8_Blended(font, qtyStream.str().c_str(), SDL_Color{0, 0, 0, 255});
        if (qtySurf) {
            cartItemQuantityTexts_[i].free();
            SDL_Texture* qtyTex = SDL_CreateTextureFromSurface(screen, qtySurf);
            if (qtyTex) {
                cartItemQuantityTexts_[i].setObj(qtyTex);
                int textW, textH;
                SDL_QueryTexture(qtyTex, nullptr, nullptr, &textW, &textH);
                cartItemQuantityTexts_[i].setRect(750, 150 + (int)i * 40, textW, textH);
            }
            SDL_FreeSurface(qtySurf);
        }
        
        // Update remove button position for this item
        int yPos = 150 + (int)i * 40;
        if (i < cartItemRemoveButtons_.size()) {
            cartItemRemoveButtons_[i] = std::make_unique<Button>(
                900, yPos, 80, 35,
                SDL_Color{183, 28, 28, 255},
                SDL_Color{154, 21, 21, 255},
                "Xóa",
                SDL_Color{255, 255, 255, 255},
                font,
                true
            );
        }
    }
    
    // Update total text - only count items with quantity > 0
    long long total = 0;
    for (const auto& pair : cart_) {
        if (pair.second > 0) {  // Only count items with quantity > 0
            auto monOpt = menuService_->timMonTheoId(pair.first);
            if (monOpt.has_value()) {
                total += monOpt.value().gia * pair.second;
            }
        }
    }
    // Calculate discount based on customer tier (if logged in as Guest)
    double discountPercent = 0.0;
    double discountAmount = 0.0;
    if (authService_) {
        User* currentUser = authService_->getCurrentUser();
        KhachHang* khachHang = dynamic_cast<KhachHang*>(currentUser);
        if (khachHang) {
            discountPercent = khachHang->getDiscountByTier();
            discountAmount = (total * discountPercent) / 100.0;
        }
    }
    
    double finalAmount = total - discountAmount;
    
    // Update total text (moved to left alignment: x=320 instead of 500)
    std::ostringstream totalStream;
    totalStream << "Tổng tiền: " << std::fixed << std::setprecision(0) << total << "k";
    SDL_Surface* totalSurf = TTF_RenderUTF8_Blended(font, totalStream.str().c_str(), SDL_Color{0, 0, 0, 255});
    if (totalSurf) {
        cartTotalText_.free();
        SDL_Texture* totalTex = SDL_CreateTextureFromSurface(screen, totalSurf);
        if (totalTex) {
            cartTotalText_.setObj(totalTex);
            int textW, textH;
            SDL_QueryTexture(totalTex, nullptr, nullptr, &textW, &textH);
            cartTotalText_.setRect(320, 550, textW, textH);  // Moved left from 500 to 320
        }
        SDL_FreeSurface(totalSurf);
    }
    
    // Update discount text (below total)
    std::ostringstream discountStream;
    discountStream << "Discount: " << std::fixed << std::setprecision(0) << discountAmount << "k";
    SDL_Surface* discountSurf = TTF_RenderUTF8_Blended(font, discountStream.str().c_str(), SDL_Color{0, 0, 0, 255});
    if (discountSurf) {
        cartDiscountText_.free();
        SDL_Texture* discountTex = SDL_CreateTextureFromSurface(screen, discountSurf);
        if (discountTex) {
            cartDiscountText_.setObj(discountTex);
            int textW, textH;
            SDL_QueryTexture(discountTex, nullptr, nullptr, &textW, &textH);
            cartDiscountText_.setRect(320, 580, textW, textH);  // Below total (550 + 30 = 580)
        }
        SDL_FreeSurface(discountSurf);
    }
    
    // Update final amount text (below discount)
    std::ostringstream finalStream;
    finalStream << "Thành tiền: " << std::fixed << std::setprecision(0) << finalAmount << "k";
    SDL_Surface* finalSurf = TTF_RenderUTF8_Blended(font, finalStream.str().c_str(), SDL_Color{0, 0, 0, 255});
    if (finalSurf) {
        cartFinalAmountText_.free();
        SDL_Texture* finalTex = SDL_CreateTextureFromSurface(screen, finalSurf);
        if (finalTex) {
            cartFinalAmountText_.setObj(finalTex);
            int textW, textH;
            SDL_QueryTexture(finalTex, nullptr, nullptr, &textW, &textH);
            cartFinalAmountText_.setRect(320, 610, textW, textH);  // Below discount (580 + 30 = 610)
        }
        SDL_FreeSurface(finalSurf);
    }
}

void menuTab::renderCartPopup(SDL_Renderer* des_)
{
    if (!des_ || !font) return;
    
    // Update cart display before rendering
    updateCartPopupDisplay();
    
    // Render semi-transparent overlay
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 128);
    SDL_Rect overlay = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
    SDL_RenderFillRect(des_, &overlay);
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_NONE);
    
    // Render popup box (white background)
    SDL_Rect popupRect = {300, 100, 680, 580};
    SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
    SDL_RenderFillRect(des_, &popupRect);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
    SDL_RenderDrawRect(des_, &popupRect);
    
    // Render title
    SDL_Surface* titleSurf = TTF_RenderUTF8_Blended(font, "Giỏ hàng", SDL_Color{0, 0, 0, 255});
    if (titleSurf) {
        SDL_Texture* titleTex = SDL_CreateTextureFromSurface(des_, titleSurf);
        if (titleTex) {
            int textW, textH;
            SDL_QueryTexture(titleTex, nullptr, nullptr, &textW, &textH);
            SDL_Rect titleRect = {550, 110, textW, textH};
            SDL_RenderCopy(des_, titleTex, nullptr, &titleRect);
            SDL_DestroyTexture(titleTex);
        }
        SDL_FreeSurface(titleSurf);
    }
    
    // Render close button
    if (closeCartButton_) {
        closeCartButton_->render(des_);
    }
    
    // Render cart items - only items with quantity > 0
    std::vector<std::pair<int, int>> cartItems; // menuId, quantity
    for (const auto& pair : cart_) {
        if (pair.second > 0) {  // Only include items with quantity > 0
            cartItems.push_back(pair);
        }
    }
    
    for (size_t i = 0; i < cartItems.size() && i < 10; i++) {
        int yPos = 150 + (int)i * 40;
        
        // Render item name
        if (cartItemNameTexts_[i].getObj()) {
            cartItemNameTexts_[i].render(des_);
        }
        
        // Render item price
        if (cartItemPriceTexts_[i].getObj()) {
            cartItemPriceTexts_[i].render(des_);
        }
        
        // Render quantity
        if (cartItemQuantityTexts_[i].getObj()) {
            cartItemQuantityTexts_[i].render(des_);
        }
        
        // Render remove button (position is already set in constructor)
        if (cartItemRemoveButtons_[i]) {
            cartItemRemoveButtons_[i]->render(des_);
        }
    }
    
    // Render total
    if (cartTotalText_.getObj()) {
        cartTotalText_.render(des_);
    }
    
    // Render discount
    if (cartDiscountText_.getObj()) {
        cartDiscountText_.render(des_);
    }
    
    // Render final amount
    if (cartFinalAmountText_.getObj()) {
        cartFinalAmountText_.render(des_);
    }
    
    // Render checkout button
    if (checkoutButton_) {
        checkoutButton_->render(des_);
    }
}

void menuTab::renderSuccessPopup(SDL_Renderer* des_)
{
    if (!des_ || !font) return;
    
    // Render semi-transparent overlay
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 128);
    SDL_Rect overlay = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
    SDL_RenderFillRect(des_, &overlay);
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_NONE);
    
    // Render popup box (white background)
    SDL_Rect popupRect = {400, 150, 480, 500};
    SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
    SDL_RenderFillRect(des_, &popupRect);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
    SDL_RenderDrawRect(des_, &popupRect);
    
    // Render order ID (removed success message text as requested)
    if (currentOrderId_ > 0) {
        std::ostringstream orderStream;
        orderStream << "Ma don hang: #" << currentOrderId_;
        SDL_Surface* orderSurf = TTF_RenderUTF8_Blended(font, orderStream.str().c_str(), SDL_Color{0, 0, 0, 255});
        if (orderSurf) {
            SDL_Texture* orderTex = SDL_CreateTextureFromSurface(des_, orderSurf);
            if (orderTex) {
                int textW, textH;
                SDL_QueryTexture(orderTex, nullptr, nullptr, &textW, &textH);
                SDL_Rect orderRect = {640 - textW/2, 180, textW, textH};
                SDL_RenderCopy(des_, orderTex, nullptr, &orderRect);
                SDL_DestroyTexture(orderTex);
            }
            SDL_FreeSurface(orderSurf);
        }
    }
    
    // Render QR code image (or placeholder rectangle)
    if (qrCodeImage_.getObj()) {
        qrCodeImage_.render(des_);
    } else {
        // Render placeholder rectangle for QR code
        SDL_Rect qrRect = {500, 250, 280, 280};
        SDL_SetRenderDrawColor(des_, 240, 240, 240, 255);
        SDL_RenderFillRect(des_, &qrRect);
        SDL_SetRenderDrawColor(des_, 200, 200, 200, 255);
        SDL_RenderDrawRect(des_, &qrRect);
        
        // Render "QR Code" text
        SDL_Surface* qrTextSurf = TTF_RenderUTF8_Blended(font, "QR Code", SDL_Color{150, 150, 150, 255});
        if (qrTextSurf) {
            SDL_Texture* qrTextTex = SDL_CreateTextureFromSurface(des_, qrTextSurf);
            if (qrTextTex) {
                int textW, textH;
                SDL_QueryTexture(qrTextTex, nullptr, nullptr, &textW, &textH);
                SDL_Rect qrTextRect = {640 - textW/2, 380, textW, textH};
                SDL_RenderCopy(des_, qrTextTex, nullptr, &qrTextRect);
                SDL_DestroyTexture(qrTextTex);
            }
            SDL_FreeSurface(qrTextSurf);
        }
    }
    
    // Render payment success button (only if order ID is valid)
    if (paymentSuccessButton_ && currentOrderId_ > 0) {
        paymentSuccessButton_->render(des_);
    }
    
    // Render close button
    if (closeSuccessButton_) {
        closeSuccessButton_->render(des_);
    }
}

// orderTab implementation
orderTab::orderTab(OrderService* orderService, MenuService* menuService, TableService* tableService)
    : orderService_(orderService), menuService_(menuService), tableService_(tableService), currentFilter_(OrderFilter::ALL),
      currentPage_(0), itemsPerPage_(7), showOrderDetailPopup_(false), showTableSelectionPopup_(false),
      currentSelectedOrderId_(-1), lastSearchText_("")
{
    if (screen == nullptr) {
        std::cerr << "[orderTab] WARNING: screen (renderer) is nullptr!" << std::endl;
        return;
    }
    
    if (!bG_.loadImg("assets/img/BG.png", screen)) {
        std::cerr << "[orderTab] Failed to load background: assets/img/BG.png" << std::endl;
    }
    
    // Initialize back button
    backButton_ = std::make_unique<Button>(
        20, 20, 60, 60,
        SDL_Color{183, 28, 28, 255},
        SDL_Color{154, 21, 21, 255},
        "<-",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize search input
    searchInput_ = std::make_unique<TextInput>(
        240, 100, 800, 50,
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Tim kiem theo ID don hang...",
        false
    );
    
    // Initialize filter buttons
    // Filter buttons - 1 row, 4 buttons
    // Button width: 260px, gap: 30px, start x: 50
    filterChoThanhToan_ = std::make_unique<Button>(
        50, 170, 260, 50,
        SDL_Color{100, 100, 100, 255},
        SDL_Color{150, 150, 150, 255},
        "Đang thanh toán",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    filterDaThanhToan_ = std::make_unique<Button>(
        340, 170, 260, 50,
        SDL_Color{100, 100, 100, 255},
        SDL_Color{150, 150, 150, 255},
        "Đã thanh toán",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    filterDaHoanThanh_ = std::make_unique<Button>(
        630, 170, 260, 50,
        SDL_Color{100, 100, 100, 255},
        SDL_Color{150, 150, 150, 255},
        "Đã hoàn thành",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    filterDaHuy_ = std::make_unique<Button>(
        920, 170, 260, 50,
        SDL_Color{100, 100, 100, 255},
        SDL_Color{150, 150, 150, 255},
        "Đã hủy",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize pagination arrows
    leftArrow_ = std::make_unique<Button>(
        50, 140, 60, 60,
        SDL_Color{100, 100, 100, 255},
        SDL_Color{150, 150, 150, 255},
        "<",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    rightArrow_ = std::make_unique<Button>(
        1170, 140, 60, 60,
        SDL_Color{100, 100, 100, 255},
        SDL_Color{150, 150, 150, 255},
        ">",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize order display arrays (max 7 items per page)
    orderIdTexts_.resize(7);
    orderPriceTexts_.resize(7);
    orderStatusTexts_.resize(7);
    orderTimeTexts_.resize(7);
    orderCancelButtons_.resize(7);
    orderDetailButtons_.resize(7);
    
    // Initialize order detail popup components
    closeDetailButton_ = std::make_unique<Button>(
        1050, 50, 50, 50,
        SDL_Color{183, 28, 28, 255},
        SDL_Color{154, 21, 21, 255},
        "X",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    paymentButton_ = std::make_unique<Button>(
        500, 600, 280, 60,
        SDL_Color{76, 175, 80, 255},
        SDL_Color{56, 142, 60, 255},
        "Thanh toán",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    detailItemNameTexts_.resize(10);
    detailItemPriceTexts_.resize(10);
    detailItemQuantityTexts_.resize(10);
    
    // Initialize table selection popup
    tableImages_.resize(26);  // 25 tables + 1 takeaway
    tableNumberTexts_.resize(26);
    selectedTables_.resize(26, false);
    
    // Buttons will be positioned relative to centered popup
    // Popup width reduced by 280px (140px each side): 1080 -> 800
    int popupWidth = 800;
    int popupX = (SCREEN_WIDTH - popupWidth) / 2;
    int popupY = (SCREEN_HEIGHT - 620) / 2;
    
    completeTableSelectionButton_ = std::make_unique<Button>(
        popupX + 300, popupY + 550, 200, 50,  // Adjusted for smaller popup
        SDL_Color{76, 175, 80, 255},
        SDL_Color{56, 142, 60, 255},
        "Hoàn tất",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    closeTableSelectionButton_ = std::make_unique<Button>(
        popupX + 730, popupY + 20, 50, 50,  // Adjusted for smaller popup (800 - 50 - 20 = 730)
        SDL_Color{183, 28, 28, 255},
        SDL_Color{154, 21, 21, 255},
        "X",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize table selection display
    updateTableSelectionDisplay();
    
    // Initialize search results (only if orderService is valid)
    if (orderService_) {
        updateSearchResults();
        updatePageDisplay();
    }
}

orderTab::~orderTab() = default;

void orderTab::update()
{
    // Update logic if needed
}

void orderTab::reset()
{
    status_ = DOING;
    currentPage_ = 0;
    currentFilter_ = OrderFilter::ALL;
    showOrderDetailPopup_ = false;
    currentSelectedOrderId_ = -1;
    lastSearchText_ = "";
    if (searchInput_) {
        // Reset search input if possible
    }
    updateSearchResults();
    updatePageDisplay();
}

int orderTab::getTotalPages() const
{
    if (filteredOrders_.empty()) return 1;
    return (filteredOrders_.size() + itemsPerPage_ - 1) / itemsPerPage_;
}

void orderTab::updateSearchResults()
{
    if (!orderService_) {
        std::cerr << "[orderTab] OrderService is nullptr!" << std::endl;
        filteredOrders_.clear();
        return;
    }
    
    try {
        filteredOrders_.clear();
        
        // Get all orders
        auto allOrders = orderService_->getDanhSachDonHang();
        std::cout << "[orderTab] Found " << allOrders.size() << " total orders" << std::endl;
    
    // Get search text
    std::string searchText = "";
    if (searchInput_) {
        searchText = searchInput_->getText();
    }
    
    // Filter orders
    for (const auto& order : allOrders) {
        // Filter by search text (order ID)
        if (!searchText.empty()) {
            std::string orderIdStr = order.getMaDonHang();
            // Extract numeric ID from "DH1" format
            std::string numericId = "";
            for (char c : orderIdStr) {
                if (c >= '0' && c <= '9') {
                    numericId += c;
                }
            }
            if (numericId.find(searchText) == std::string::npos) {
                continue;
            }
        }
        
        // Filter by status
        std::string trangThai = order.getTrangThai();
        if (currentFilter_ == OrderFilter::CHO_THANH_TOAN) {
            if (trangThai != "Chờ thanh toán" && trangThai != "Cho thanh toan") {
                continue;
            }
        } else if (currentFilter_ == OrderFilter::DA_THANH_TOAN) {
            if (trangThai != "Đã thanh toán" && trangThai != "Da thanh toan") {
                continue;
            }
        } else if (currentFilter_ == OrderFilter::DA_HOAN_THANH) {
            if (trangThai != "Đã hoàn thành" && trangThai != "Da hoan thanh") {
                continue;
            }
        } else if (currentFilter_ == OrderFilter::DA_HUY) {
            if (trangThai != "Đã hủy" && trangThai != "Da huy") {
                continue;
            }
        }
        // ALL filter shows all orders
        
        filteredOrders_.push_back(order);
    }
    std::cout << "[orderTab] Filtered to " << filteredOrders_.size() << " orders" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "[orderTab] Error in updateSearchResults: " << e.what() << std::endl;
        filteredOrders_.clear();
    }
}

void orderTab::updatePageDisplay()
{
    if (!screen || !orderService_) return;
    
    // Clear all text objects first
    for (size_t i = 0; i < 7; i++) {
        orderIdTexts_[i].free();
        orderPriceTexts_[i].free();
        orderStatusTexts_[i].free();
    }
    
    // Calculate start index
    int startIdx = currentPage_ * itemsPerPage_;
    
    // Update text for each order (max 7)
    for (int i = 0; i < itemsPerPage_ && (startIdx + i) < (int)filteredOrders_.size(); i++) {
        int orderIdx = startIdx + i;
        const ::DonHang& order = filteredOrders_[orderIdx];
        int yPos = 250 + i * 70; // Increased spacing between orders (from 50 to 70)
        
        // Extract numeric ID from "DH1" format
        std::string orderIdStr = order.getMaDonHang();
        std::string numericId = "";
        for (char c : orderIdStr) {
            if (c >= '0' && c <= '9') {
                numericId += c;
            }
        }
        if (numericId.empty()) numericId = orderIdStr;
        
        // Update order ID text (moved down 10px to center vertically in box)
        std::string idText = "Don #" + numericId;
        SDL_Surface* idSurf = TTF_RenderUTF8_Blended(font, idText.c_str(), SDL_Color{0, 0, 0, 255});
        if (idSurf) {
            orderIdTexts_[i].free();
            SDL_Texture* idTex = SDL_CreateTextureFromSurface(screen, idSurf);
            if (idTex) {
                orderIdTexts_[i].setObj(idTex);
                int textW, textH;
                SDL_QueryTexture(idTex, nullptr, nullptr, &textW, &textH);
                orderIdTexts_[i].setRect(100, yPos + 10, textW, textH);
            }
            SDL_FreeSurface(idSurf);
        }
        
        // Update price text (moved down 10px to center vertically in box)
        double totalPrice = order.tinhTongTien();
        std::ostringstream priceStream;
        priceStream << std::fixed << std::setprecision(0) << totalPrice << "k";
        SDL_Surface* priceSurf = TTF_RenderUTF8_Blended(font, priceStream.str().c_str(), SDL_Color{0, 0, 0, 255});
        if (priceSurf) {
            orderPriceTexts_[i].free();
            SDL_Texture* priceTex = SDL_CreateTextureFromSurface(screen, priceSurf);
            if (priceTex) {
                orderPriceTexts_[i].setObj(priceTex);
                int textW, textH;
                SDL_QueryTexture(priceTex, nullptr, nullptr, &textW, &textH);
                orderPriceTexts_[i].setRect(300, yPos + 10, textW, textH);
            }
            SDL_FreeSurface(priceSurf);
        }
        
        // Update status text (moved down 10px to center vertically in box)
        std::string statusText = order.getTrangThai();
        SDL_Surface* statusSurf = TTF_RenderUTF8_Blended(font, statusText.c_str(), SDL_Color{0, 0, 0, 255});
        if (statusSurf) {
            orderStatusTexts_[i].free();
            SDL_Texture* statusTex = SDL_CreateTextureFromSurface(screen, statusSurf);
            if (statusTex) {
                orderStatusTexts_[i].setObj(statusTex);
                int textW, textH;
                SDL_QueryTexture(statusTex, nullptr, nullptr, &textW, &textH);
                orderStatusTexts_[i].setRect(500, yPos + 10, textW, textH);
            }
            SDL_FreeSurface(statusSurf);
        }
        
        // Update time text (hiển thị cho tất cả đơn)
        // Với đơn đã hoàn thành: hiển thị ngayThanhToan (thời gian thanh toán)
        // Với đơn chưa hoàn thành: hiển thị ngayTao (thời gian tạo)
        try {
            std::chrono::system_clock::time_point timeToDisplay;
            std::string trangThai = order.getTrangThai();
            bool isCompleted = (trangThai == "Đã hoàn thành" || trangThai == "Da hoan thanh");
            
            if (isCompleted) {
                // Đơn đã hoàn thành: hiển thị thời gian thanh toán
                auto ngayThanhToan = order.getNgayThanhToan();
                auto defaultTime = std::chrono::system_clock::time_point{};
                if (ngayThanhToan != defaultTime) {
                    timeToDisplay = ngayThanhToan;
                } else {
                    // Nếu chưa có thời gian thanh toán, dùng thời gian tạo
                    timeToDisplay = order.getNgayTao();
                }
            } else {
                // Đơn chưa hoàn thành: hiển thị thời gian tạo
                timeToDisplay = order.getNgayTao();
            }
            
            auto timeT = std::chrono::system_clock::to_time_t(timeToDisplay);
            std::tm* timeInfo = std::localtime(&timeT);
            if (timeInfo) {
                std::ostringstream timeStream;
                timeStream << std::setfill('0') << std::setw(2) << timeInfo->tm_mday << "/"
                           << std::setw(2) << (timeInfo->tm_mon + 1) << "/"
                           << (timeInfo->tm_year + 1900) << " "
                           << std::setw(2) << timeInfo->tm_hour << ":"
                           << std::setw(2) << timeInfo->tm_min;
                std::string timeText = timeStream.str();
                SDL_Surface* timeSurf = TTF_RenderUTF8_Blended(font, timeText.c_str(), SDL_Color{0, 0, 0, 255});
                if (timeSurf) {
                    orderTimeTexts_[i].free();
                    SDL_Texture* timeTex = SDL_CreateTextureFromSurface(screen, timeSurf);
                    if (timeTex) {
                        orderTimeTexts_[i].setObj(timeTex);
                        int textW, textH;
                        SDL_QueryTexture(timeTex, nullptr, nullptr, &textW, &textH);
                        orderTimeTexts_[i].setRect(750, yPos + 10, textW, textH);  // Moved down 10px to center vertically in box
                    }
                    SDL_FreeSurface(timeSurf);
                }
            }
        } catch (...) {
            // Ignore if getNgayThanhToan() or getNgayTao() fails or time conversion fails
        }
        
        // Update cancel button position (moved down 10px to center vertically in box)
        orderCancelButtons_[i] = std::make_unique<Button>(
            1100, yPos + 10, 50, 40,  // Moved down 10px to center vertically in box
            SDL_Color{183, 28, 28, 255},
            SDL_Color{154, 21, 21, 255},
            "X",
            SDL_Color{255, 255, 255, 255},
            font,
            true
        );
        
        // Update detail button position (moved down 10px to center vertically in box)
        orderDetailButtons_[i] = std::make_unique<Button>(
            1160, yPos + 10, 50, 40,  // Moved down 10px to center vertically in box
            SDL_Color{76, 175, 80, 255},
            SDL_Color{56, 142, 60, 255},
            "...",
            SDL_Color{255, 255, 255, 255},
            font,
            true
        );
    }
}

void orderTab::updateOrderDetailDisplay()
{
    if (!screen || !orderService_ || currentSelectedOrderId_ <= 0) return;
    
    // Get order details
    ::DonHang order;
    try {
        order = orderService_->layDonHang(currentSelectedOrderId_);
    } catch (const std::exception& e) {
        std::cerr << "[orderTab] Error getting order: " << e.what() << std::endl;
        return;
    }
    if (order.getMaDonHang().empty()) return;
    
    // Clear detail texts
    for (size_t i = 0; i < 10; i++) {
        detailItemNameTexts_[i].free();
        detailItemPriceTexts_[i].free();
        detailItemQuantityTexts_[i].free();
    }
    
    // Get order items
    const auto& items = order.getDanhSachMon();
    
    // Update detail texts for each item (max 10)
    for (size_t i = 0; i < items.size() && i < 10; i++) {
        const MonGoi& item = items[i];
        
        // Update name text
        std::string nameText = item.tenMon;
        SDL_Surface* nameSurf = TTF_RenderUTF8_Blended(font, nameText.c_str(), SDL_Color{0, 0, 0, 255});
        if (nameSurf) {
            detailItemNameTexts_[i].free();
            SDL_Texture* nameTex = SDL_CreateTextureFromSurface(screen, nameSurf);
            if (nameTex) {
                detailItemNameTexts_[i].setObj(nameTex);
                int textW, textH;
                SDL_QueryTexture(nameTex, nullptr, nullptr, &textW, &textH);
                detailItemNameTexts_[i].setRect(320, 200 + (int)i * 40, textW, textH);
            }
            SDL_FreeSurface(nameSurf);
        }
        
        // Update price text
        std::ostringstream priceStream;
        priceStream << std::fixed << std::setprecision(0) << item.gia << "k";
        SDL_Surface* priceSurf = TTF_RenderUTF8_Blended(font, priceStream.str().c_str(), SDL_Color{0, 0, 0, 255});
        if (priceSurf) {
            detailItemPriceTexts_[i].free();
            SDL_Texture* priceTex = SDL_CreateTextureFromSurface(screen, priceSurf);
            if (priceTex) {
                detailItemPriceTexts_[i].setObj(priceTex);
                int textW, textH;
                SDL_QueryTexture(priceTex, nullptr, nullptr, &textW, &textH);
                detailItemPriceTexts_[i].setRect(600, 200 + (int)i * 40, textW, textH);
            }
            SDL_FreeSurface(priceSurf);
        }
        
        // Update quantity text
        std::ostringstream qtyStream;
        qtyStream << "x" << item.soLuong;
        SDL_Surface* qtySurf = TTF_RenderUTF8_Blended(font, qtyStream.str().c_str(), SDL_Color{0, 0, 0, 255});
        if (qtySurf) {
            detailItemQuantityTexts_[i].free();
            SDL_Texture* qtyTex = SDL_CreateTextureFromSurface(screen, qtySurf);
            if (qtyTex) {
                detailItemQuantityTexts_[i].setObj(qtyTex);
                int textW, textH;
                SDL_QueryTexture(qtyTex, nullptr, nullptr, &textW, &textH);
                detailItemQuantityTexts_[i].setRect(750, 200 + (int)i * 40, textW, textH);
            }
            SDL_FreeSurface(qtySurf);
        }
    }
    
    // Update total text
    double total = order.tinhTongTien();
    std::ostringstream totalStream;
    totalStream << "Tổng tiền: " << std::fixed << std::setprecision(0) << total << "k";
    SDL_Surface* totalSurf = TTF_RenderUTF8_Blended(font, totalStream.str().c_str(), SDL_Color{0, 0, 0, 255});
    if (totalSurf) {
        detailTotalText_.free();
        SDL_Texture* totalTex = SDL_CreateTextureFromSurface(screen, totalSurf);
        if (totalTex) {
            detailTotalText_.setObj(totalTex);
            int textW, textH;
            SDL_QueryTexture(totalTex, nullptr, nullptr, &textW, &textH);
            detailTotalText_.setRect(500, 550, textW, textH);
        }
        SDL_FreeSurface(totalSurf);
    }
    
    // Update order ID text
    std::string orderIdStr = order.getMaDonHang();
    std::ostringstream orderIdStream;
    orderIdStream << "Ma don hang: " << orderIdStr;
    SDL_Surface* orderIdSurf = TTF_RenderUTF8_Blended(font, orderIdStream.str().c_str(), SDL_Color{0, 0, 0, 255});
    if (orderIdSurf) {
        detailOrderIdText_.free();
        SDL_Texture* orderIdTex = SDL_CreateTextureFromSurface(screen, orderIdSurf);
        if (orderIdTex) {
            detailOrderIdText_.setObj(orderIdTex);
            int textW, textH;
            SDL_QueryTexture(orderIdTex, nullptr, nullptr, &textW, &textH);
            detailOrderIdText_.setRect(500, 140, textW, textH);
        }
        SDL_FreeSurface(orderIdSurf);
    }
    
    // Update customer phone text (display below order ID)
    std::string phoneStr = order.getCustomerPhone();
    std::ostringstream phoneStream;
    phoneStream << "SDT khach hang: " << (phoneStr.empty() ? "N/A" : phoneStr);
    SDL_Surface* phoneSurf = TTF_RenderUTF8_Blended(font, phoneStream.str().c_str(), SDL_Color{0, 0, 0, 255});
    if (phoneSurf) {
        detailCustomerPhoneText_.free();
        SDL_Texture* phoneTex = SDL_CreateTextureFromSurface(screen, phoneSurf);
        if (phoneTex) {
            detailCustomerPhoneText_.setObj(phoneTex);
            int textW, textH;
            SDL_QueryTexture(phoneTex, nullptr, nullptr, &textW, &textH);
            detailCustomerPhoneText_.setRect(500, 170, textW, textH);  // Below order ID (140 + 30 = 170)
        }
        SDL_FreeSurface(phoneSurf);
    }
}

void orderTab::renderOrderDetailPopup(SDL_Renderer* des_)
{
    if (!des_ || !font) return;
    
    // Update detail display before rendering
    updateOrderDetailDisplay();
    
    // Render semi-transparent overlay
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 128);
    SDL_Rect overlay = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
    SDL_RenderFillRect(des_, &overlay);
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_NONE);
    
    // Render popup box (white background)
    SDL_Rect popupRect = {300, 100, 680, 580};
    SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
    SDL_RenderFillRect(des_, &popupRect);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
    SDL_RenderDrawRect(des_, &popupRect);
    
    // Render title
    SDL_Surface* titleSurf = TTF_RenderUTF8_Blended(font, "Chi tiết đơn hàng", SDL_Color{0, 0, 0, 255});
    if (titleSurf) {
        SDL_Texture* titleTex = SDL_CreateTextureFromSurface(des_, titleSurf);
        if (titleTex) {
            int textW, textH;
            SDL_QueryTexture(titleTex, nullptr, nullptr, &textW, &textH);
            SDL_Rect titleRect = {550, 110, textW, textH};
            SDL_RenderCopy(des_, titleTex, nullptr, &titleRect);
            SDL_DestroyTexture(titleTex);
        }
        SDL_FreeSurface(titleSurf);
    }
    
    // Render order ID
    if (detailOrderIdText_.getObj()) {
        detailOrderIdText_.render(des_);
    }
    
    // Render customer phone number (below order ID)
    if (detailCustomerPhoneText_.getObj()) {
        detailCustomerPhoneText_.render(des_);
    }
    
    // Render close button
    if (closeDetailButton_) {
        closeDetailButton_->render(des_);
    }
    
    // Render order items
    if (orderService_ && currentSelectedOrderId_ > 0) {
        ::DonHang order;
        try {
            order = orderService_->layDonHang(currentSelectedOrderId_);
        } catch (const std::exception& e) {
            std::cerr << "[orderTab] Error getting order for render: " << e.what() << std::endl;
            return;
        }
        const auto& items = order.getDanhSachMon();
        
        for (size_t i = 0; i < items.size() && i < 10; i++) {
            // Render item name
            if (detailItemNameTexts_[i].getObj()) {
                detailItemNameTexts_[i].render(des_);
            }
            
            // Render item price
            if (detailItemPriceTexts_[i].getObj()) {
                detailItemPriceTexts_[i].render(des_);
            }
            
            // Render item quantity
            if (detailItemQuantityTexts_[i].getObj()) {
                detailItemQuantityTexts_[i].render(des_);
            }
        }
    }
    
    // Render total
    if (detailTotalText_.getObj()) {
        detailTotalText_.render(des_);
    }
    
    // Render payment button (only if order status is ChoThanhToan)
    if (paymentButton_ && orderService_ && currentSelectedOrderId_ > 0) {
        ::DonHang order;
        try {
            order = orderService_->layDonHang(currentSelectedOrderId_);
        } catch (const std::exception& e) {
            return;
        }
        std::string trangThai = order.getTrangThai();
        if (trangThai == "Chờ thanh toán" || trangThai == "Cho thanh toan") {
            paymentButton_->render(des_);
        }
    }
}

void orderTab::updateTableSelectionDisplay()
{
    if (!tableService_ || !screen) return;
    
    // Table grid: 5x5, centered in popup
    // Popup width reduced by 280px (140px each side): 1080 -> 800
    // Popup is centered: x = (1280 - 800) / 2 = 240, y = (720 - 620) / 2 = 50
    // Table size: 60x60, gap: 10px
    // Takeaway at the end
    // Adjusted: move up 80px, move right 155px, then move left 150px
    int popupWidth = 800;
    int popupX = (SCREEN_WIDTH - popupWidth) / 2;
    int popupY = (SCREEN_HEIGHT - 620) / 2;
    int startX = popupX + 200 + 155 - 150;  // Move right 155px, then left 150px = +5px net
    int startY = popupY + 150 - 80;   // Move up 80px
    int tableSize = 60;
    int gap = 10;
    
    for (int i = 0; i < 26; ++i) {
        int row = i / 5;
        int col = i % 5;
        
        if (i < 25) {
            // Regular table
            int x = startX + col * (tableSize + gap);
            int y = startY + row * (tableSize + gap);
            
            // Get table from service
            std::string tableId = "B" + std::to_string(i + 1);
            Ban* ban = tableService_->timBanTheoMa(tableId);
            
            if (ban) {
                // Load appropriate image based on state and selection
                std::string imagePath;
                if (selectedTables_[i]) {
                    if (ban->isEmpty()) {
                        imagePath = "assets/img/ChoseTableEmpty.png";
                    } else {
                        imagePath = "assets/img/ChoseTableTaken.png";
                    }
                } else {
                    if (ban->isEmpty()) {
                        imagePath = "assets/img/TableEmpty.png";
                    } else {
                        imagePath = "assets/img/TableTaken.png";
                    }
                }
                
                tableImages_[i].loadImg(imagePath, screen);
                tableImages_[i].setRect(x, y, tableSize, tableSize);
                
                // Create table number text at (4, 8) relative to table image
                std::string tableNum = std::to_string(i + 1);
                SDL_Surface* textSurf = TTF_RenderUTF8_Blended(font, tableNum.c_str(), SDL_Color{0, 0, 0, 255});
                if (textSurf) {
                    SDL_Texture* textTex = SDL_CreateTextureFromSurface(screen, textSurf);
                    if (textTex) {
                        tableNumberTexts_[i].setObj(textTex);
                        // Use natural text size, but scale down 2-digit numbers to avoid overflow
                        int textWidth, textHeight;
                        SDL_QueryTexture(textTex, nullptr, nullptr, &textWidth, &textHeight);
                        // Scale down 2-digit numbers (10-25) to 70% of original size
                        if (i + 1 >= 10) {
                            textWidth = (textWidth * 70) / 100;
                            textHeight = (textHeight * 70) / 100;
                        }
                        tableNumberTexts_[i].setRect(x + 4, y + 8, textWidth, textHeight);
                    }
                    SDL_FreeSurface(textSurf);
                }
            }
        } else {
            // Takeaway - position at bottom right
            int x = startX + 4 * (tableSize + gap);
            int y = startY + 5 * (tableSize + gap);
            
            Ban* ban = tableService_->timBanTheoMa("TA");
            if (ban) {
                // Use ChoseTakeAway.png when selected, TakeAway.png otherwise
                std::string imagePath;
                if (selectedTables_[i]) {
                    imagePath = "assets/img/ChoseTakeAway.png";
                } else {
                    imagePath = "assets/img/TakeAway.png";
                }
                
                tableImages_[i].loadImg(imagePath, screen);
                tableImages_[i].setRect(x, y, tableSize, tableSize);
                
                // Don't render text for takeaway
                tableNumberTexts_[i].setObj(nullptr);
            }
        }
    }
}

void orderTab::renderTableSelectionPopup(SDL_Renderer* des_)
{
    if (!showTableSelectionPopup_) return;
    
    // Render semi-transparent overlay
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 128);
    SDL_Rect overlayRect = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
    SDL_RenderFillRect(des_, &overlayRect);
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_NONE);
    
    // Render popup background - centered on screen
    // Popup width reduced by 280px (140px each side): 1080 -> 800
    int popupWidth = 800;
    int popupHeight = 620;
    int popupX = (SCREEN_WIDTH - popupWidth) / 2;
    int popupY = (SCREEN_HEIGHT - popupHeight) / 2;
    SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
    SDL_Rect popupRect = {popupX, popupY, popupWidth, popupHeight};
    SDL_RenderFillRect(des_, &popupRect);
    SDL_SetRenderDrawColor(des_, 200, 200, 200, 255);
    SDL_RenderDrawRect(des_, &popupRect);
    
    // Render title
    SDL_Surface* titleSurf = TTF_RenderUTF8_Blended(font, "Chọn bàn", SDL_Color{0, 0, 0, 255});
    if (titleSurf) {
        SDL_Texture* titleTex = SDL_CreateTextureFromSurface(des_, titleSurf);
        if (titleTex) {
            int w, h;
            SDL_QueryTexture(titleTex, nullptr, nullptr, &w, &h);
            SDL_Rect titleRect = {SCREEN_WIDTH / 2 - w/2, popupY + 20, w, h};
            SDL_RenderCopy(des_, titleTex, nullptr, &titleRect);
            SDL_DestroyTexture(titleTex);
        }
        SDL_FreeSurface(titleSurf);
    }
    
    // Render tables
    for (int i = 0; i < 26; ++i) {
        if (tableImages_[i].getObj()) {
            tableImages_[i].render(des_);
        }
        if (tableNumberTexts_[i].getObj()) {
            tableNumberTexts_[i].render(des_);
        }
    }
    
    // Render buttons
    if (completeTableSelectionButton_) {
        completeTableSelectionButton_->render(des_);
    }
    if (closeTableSelectionButton_) {
        closeTableSelectionButton_->render(des_);
    }
}

void orderTab::handleEvent(SDL_Event& e)
{
    if (!searchInput_) return;
    
    // Handle table selection popup events first (if popup is open)
    if (showTableSelectionPopup_) {
        // Handle table clicks
        if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
            SDL_Point p{e.button.x, e.button.y};
            
            // Check if clicked on a table
            for (int i = 0; i < 26; ++i) {
                SDL_Rect tableRect = tableImages_[i].getRect();
                if (SDL_PointInRect(&p, &tableRect)) {
                    // Get table from service
                    std::string tableId = (i < 25) ? ("B" + std::to_string(i + 1)) : "TA";
                    Ban* ban = tableService_ ? tableService_->timBanTheoMa(tableId) : nullptr;
                    
                    if (i == 25) {
                        // Takeaway clicked - toggle takeaway and deselect all other tables
                        if (ban && ban->isEmpty()) {
                            selectedTables_[i] = !selectedTables_[i];
                            // Deselect all other tables
                            for (int j = 0; j < 25; ++j) {
                                selectedTables_[j] = false;
                            }
                            updateTableSelectionDisplay();
                        }
                    } else {
                        // Regular table clicked - only allow selecting empty tables
                        if (ban && ban->isEmpty()) {
                            selectedTables_[i] = !selectedTables_[i];
                            // If selecting a regular table, deselect takeaway
                            selectedTables_[25] = false;
                            updateTableSelectionDisplay();
                        }
                    }
                    break;
                }
            }
        }
        
        // Handle complete button
        if (completeTableSelectionButton_) {
            completeTableSelectionButton_->handleEvent(e);
            bool buttonClicked = false;
            if (completeTableSelectionButton_->isClicked(e)) {
                buttonClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = completeTableSelectionButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    buttonClicked = true;
                }
            }
            
            if (buttonClicked && orderService_ && currentSelectedOrderId_ > 0) {
                // Build table string from selected tables
                std::vector<std::string> selectedTableIds;
                for (int i = 0; i < 26; ++i) {
                    if (selectedTables_[i]) {
                        if (i < 25) {
                            selectedTableIds.push_back("B" + std::to_string(i + 1));
                        } else {
                            selectedTableIds.push_back("TA");
                        }
                    }
                }
                
                if (!selectedTableIds.empty()) {
                    // Join table IDs with comma
                    std::string maBan = selectedTableIds[0];
                    for (size_t j = 1; j < selectedTableIds.size(); ++j) {
                        maBan += "," + selectedTableIds[j];
                    }
                    
                    // Update order with table information
                    orderService_->capNhatMaBan(currentSelectedOrderId_, maBan);
                    
                    // Update table statuses to taken
                    if (tableService_) {
                        for (const auto& tableId : selectedTableIds) {
                            tableService_->capNhatTrangThaiBan(tableId, TrangThaiBan::Taken);
                        }
                    }
                    
                    // Update status to DaHoanThanh (Đã thanh toán)
                    orderService_->capNhatTrangThai(currentSelectedOrderId_, TrangThaiDonHang::DaHoanThanh);
                    // Then push to kitchen (DangChuanBi)
                    orderService_->capNhatTrangThai(currentSelectedOrderId_, TrangThaiDonHang::DangChuanBi);
                    
                    std::cout << "[orderTab] Order #" << currentSelectedOrderId_ << " assigned to tables: " << maBan << " and moved to kitchen" << std::endl;
                    
                    showTableSelectionPopup_ = false;
                    showOrderDetailPopup_ = false;
                    updateSearchResults();
                    updatePageDisplay();
                    return;
                }
            }
        }
        
        // Handle close button
        if (closeTableSelectionButton_) {
            closeTableSelectionButton_->handleEvent(e);
            bool buttonClicked = false;
            if (closeTableSelectionButton_->isClicked(e)) {
                buttonClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = closeTableSelectionButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    buttonClicked = true;
                }
            }
            
            if (buttonClicked) {
                showTableSelectionPopup_ = false;
                return;
            }
        }
        
        // Close popup if clicking outside (on overlay)
        if (e.type == SDL_MOUSEBUTTONDOWN) {
            SDL_Point p{e.button.x, e.button.y};
            int popupWidth = 800;
            int popupX = (SCREEN_WIDTH - popupWidth) / 2;
            int popupY = (SCREEN_HEIGHT - 620) / 2;
            SDL_Rect popupRect{popupX, popupY, popupWidth, 620};
            if (!SDL_PointInRect(&p, &popupRect)) {
                showTableSelectionPopup_ = false;
                return;
            }
        }
        
        // Don't process other events when popup is open
        return;
    }
    
    // Handle order detail popup events (if popup is open)
    if (showOrderDetailPopup_) {
        // Handle payment button click
        if (paymentButton_) {
            paymentButton_->handleEvent(e);
            bool buttonClicked = false;
            if (paymentButton_->isClicked(e)) {
                buttonClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = paymentButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    buttonClicked = true;
                }
            }
            
            if (buttonClicked && orderService_ && currentSelectedOrderId_ > 0) {
                // Close order detail popup first
                showOrderDetailPopup_ = false;
                // Show table selection popup instead of processing payment directly
                showTableSelectionPopup_ = true;
                // Reset selected tables
                std::fill(selectedTables_.begin(), selectedTables_.end(), false);
                updateTableSelectionDisplay();
                return;
            }
        }
        
        // Close popup on close button click
        if (closeDetailButton_) {
            closeDetailButton_->handleEvent(e);
            bool buttonClicked = false;
            if (closeDetailButton_->isClicked(e)) {
                buttonClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = closeDetailButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    buttonClicked = true;
                }
            }
            
            if (buttonClicked) {
                showOrderDetailPopup_ = false;
                return;
            }
        }
        
        // Close popup if clicking outside (on overlay)
        if (e.type == SDL_MOUSEBUTTONDOWN) {
            SDL_Point p{e.button.x, e.button.y};
            SDL_Rect popupRect{300, 100, 680, 580};
            if (!SDL_PointInRect(&p, &popupRect)) {
                showOrderDetailPopup_ = false;
                return;
            }
        }
        
        // Don't process other events when popup is open
        return;
    }
    
    // Handle search input
    std::string textBefore = searchInput_->getText();
    searchInput_->handleEvent(e);
    std::string textAfter = searchInput_->getText();
    
    // Update search results immediately if text changed
    if (textBefore != textAfter) {
        lastSearchText_ = textAfter;
        updateSearchResults();
        updatePageDisplay();
    }
    
    // Handle back button - go back to home tab (index 0)
    if (backButton_ && backButton_->isClicked(e)) {
        targetTabIndex_ = 0; // Go to home tab
        status_ = DONE;
        return;
    }
    
    // Handle search input
    if (searchInput_) {
        searchInput_->handleEvent(e);
    }
    
    // Handle filter buttons
    if (filterChoThanhToan_) {
        bool buttonClicked = false;
        if (filterChoThanhToan_->isClicked(e)) {
            buttonClicked = true;
        } else if (e.type == SDL_MOUSEBUTTONDOWN) {
            SDL_Point p{e.button.x, e.button.y};
            SDL_Rect buttonRect = filterChoThanhToan_->getRect();
            if (SDL_PointInRect(&p, &buttonRect)) {
                buttonClicked = true;
            }
        }
        if (buttonClicked) {
            // Toggle: if already selected, reset to ALL
            if (currentFilter_ == OrderFilter::CHO_THANH_TOAN) {
                currentFilter_ = OrderFilter::ALL;
            } else {
                currentFilter_ = OrderFilter::CHO_THANH_TOAN;
            }
            updateSearchResults();
            updatePageDisplay();
            currentPage_ = 0;
            return;
        }
    }
    
    if (filterDaThanhToan_) {
        bool buttonClicked = false;
        if (filterDaThanhToan_->isClicked(e)) {
            buttonClicked = true;
        } else if (e.type == SDL_MOUSEBUTTONDOWN) {
            SDL_Point p{e.button.x, e.button.y};
            SDL_Rect buttonRect = filterDaThanhToan_->getRect();
            if (SDL_PointInRect(&p, &buttonRect)) {
                buttonClicked = true;
            }
        }
        if (buttonClicked) {
            if (currentFilter_ == OrderFilter::DA_THANH_TOAN) {
                currentFilter_ = OrderFilter::ALL;
            } else {
                currentFilter_ = OrderFilter::DA_THANH_TOAN;
            }
            updateSearchResults();
            updatePageDisplay();
            currentPage_ = 0;
            return;
        }
    }
    
    if (filterDaHoanThanh_) {
        bool buttonClicked = false;
        if (filterDaHoanThanh_->isClicked(e)) {
            buttonClicked = true;
        } else if (e.type == SDL_MOUSEBUTTONDOWN) {
            SDL_Point p{e.button.x, e.button.y};
            SDL_Rect buttonRect = filterDaHoanThanh_->getRect();
            if (SDL_PointInRect(&p, &buttonRect)) {
                buttonClicked = true;
            }
        }
        if (buttonClicked) {
            if (currentFilter_ == OrderFilter::DA_HOAN_THANH) {
                currentFilter_ = OrderFilter::ALL;
            } else {
                currentFilter_ = OrderFilter::DA_HOAN_THANH;
            }
            updateSearchResults();
            updatePageDisplay();
            currentPage_ = 0;
            return;
        }
    }
    
    if (filterDaHuy_) {
        bool buttonClicked = false;
        if (filterDaHuy_->isClicked(e)) {
            buttonClicked = true;
        } else if (e.type == SDL_MOUSEBUTTONDOWN) {
            SDL_Point p{e.button.x, e.button.y};
            SDL_Rect buttonRect = filterDaHuy_->getRect();
            if (SDL_PointInRect(&p, &buttonRect)) {
                buttonClicked = true;
            }
        }
        if (buttonClicked) {
            if (currentFilter_ == OrderFilter::DA_HUY) {
                currentFilter_ = OrderFilter::ALL;
            } else {
                currentFilter_ = OrderFilter::DA_HUY;
            }
            updateSearchResults();
            updatePageDisplay();
            currentPage_ = 0;
            return;
        }
    }
    
    // Handle pagination arrows
    int totalPages = getTotalPages();
    if (totalPages > 1) {
        if (leftArrow_ && leftArrow_->isClicked(e)) {
            if (currentPage_ > 0) {
                currentPage_--;
                updatePageDisplay();
            }
        }
        if (rightArrow_ && rightArrow_->isClicked(e)) {
            if (currentPage_ < totalPages - 1) {
                currentPage_++;
                updatePageDisplay();
            }
        }
    }
    
    // Handle order action buttons
    int startIdx = currentPage_ * itemsPerPage_;
    for (int i = 0; i < itemsPerPage_ && (startIdx + i) < (int)filteredOrders_.size(); i++) {
        int orderIdx = startIdx + i;
        const ::DonHang& order = filteredOrders_[orderIdx];
        
        // Extract numeric ID from "DH1" format
        std::string orderIdStr = order.getMaDonHang();
        std::string numericId = "";
        for (char c : orderIdStr) {
            if (c >= '0' && c <= '9') {
                numericId += c;
            }
        }
        int orderId = 0;
        try {
            if (!numericId.empty()) {
                orderId = std::stoi(numericId);
            }
        } catch (...) {
            orderId = 0;
        }
        
        // Handle cancel button (X)
        if (orderCancelButtons_[i]) {
            bool buttonClicked = false;
            if (orderCancelButtons_[i]->isClicked(e)) {
                buttonClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = orderCancelButtons_[i]->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    buttonClicked = true;
                }
            }
            
            if (buttonClicked && orderService_ && orderId > 0) {
                orderService_->capNhatTrangThai(orderId, TrangThaiDonHang::DaHuy);
                std::cout << "[orderTab] Order #" << orderId << " cancelled" << std::endl;
                updateSearchResults();
                updatePageDisplay();
                return;
            }
        }
        
        // Handle detail button (...)
        if (orderDetailButtons_[i]) {
            bool buttonClicked = false;
            if (orderDetailButtons_[i]->isClicked(e)) {
                buttonClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = orderDetailButtons_[i]->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    buttonClicked = true;
                }
            }
            
            if (buttonClicked && orderId > 0) {
                currentSelectedOrderId_ = orderId;
                showOrderDetailPopup_ = true;
                updateOrderDetailDisplay();
                return;
            }
        }
    }
    
    // Update button hover states
    if (backButton_) backButton_->handleEvent(e);
    if (leftArrow_) leftArrow_->handleEvent(e);
    if (rightArrow_) rightArrow_->handleEvent(e);
    if (filterChoThanhToan_) filterChoThanhToan_->handleEvent(e);
    if (filterDaThanhToan_) filterDaThanhToan_->handleEvent(e);
    if (filterDaHoanThanh_) filterDaHoanThanh_->handleEvent(e);
    if (filterDaHuy_) filterDaHuy_->handleEvent(e);
    for (int i = 0; i < itemsPerPage_ && (startIdx + i) < (int)filteredOrders_.size(); i++) {
        if (orderCancelButtons_[i]) orderCancelButtons_[i]->handleEvent(e);
        if (orderDetailButtons_[i]) orderDetailButtons_[i]->handleEvent(e);
    }
}

void orderTab::render(SDL_Renderer* des_, const SDL_Rect* clip)
{
    if (!des_) return;
    
    // Render background
    bG_.render(des_, clip);
    
    // Render back button
    if (backButton_) {
        backButton_->render(des_, clip);
    }
    
    // Render search input with background
    if (searchInput_) {
        SDL_Rect searchRect = {240, 100, 800, 50};
        SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
        SDL_RenderFillRect(des_, &searchRect);
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
        SDL_RenderDrawRect(des_, &searchRect);
        searchInput_->render(des_);
    }
    
    // Render filter buttons (highlight active filter with background)
    if (filterChoThanhToan_) {
        if (currentFilter_ == OrderFilter::CHO_THANH_TOAN) {
            // Highlight active filter with colored background
            SDL_Rect highlightRect = filterChoThanhToan_->getRect();
            SDL_SetRenderDrawColor(des_, 76, 175, 80, 100);
            SDL_RenderFillRect(des_, &highlightRect);
        }
        filterChoThanhToan_->render(des_);
    }
    
    if (filterDaThanhToan_) {
        if (currentFilter_ == OrderFilter::DA_THANH_TOAN) {
            SDL_Rect highlightRect = filterDaThanhToan_->getRect();
            SDL_SetRenderDrawColor(des_, 76, 175, 80, 100);
            SDL_RenderFillRect(des_, &highlightRect);
        }
        filterDaThanhToan_->render(des_);
    }
    
    if (filterDaHoanThanh_) {
        if (currentFilter_ == OrderFilter::DA_HOAN_THANH) {
            SDL_Rect highlightRect = filterDaHoanThanh_->getRect();
            SDL_SetRenderDrawColor(des_, 76, 175, 80, 100);
            SDL_RenderFillRect(des_, &highlightRect);
        }
        filterDaHoanThanh_->render(des_);
    }
    
    if (filterDaHuy_) {
        if (currentFilter_ == OrderFilter::DA_HUY) {
            SDL_Rect highlightRect = filterDaHuy_->getRect();
            SDL_SetRenderDrawColor(des_, 76, 175, 80, 100);
            SDL_RenderFillRect(des_, &highlightRect);
        }
        filterDaHuy_->render(des_);
    }
    
    // Render pagination arrows (only if more than 1 page)
    int totalPages = getTotalPages();
    if (totalPages > 1) {
        if (leftArrow_) {
            if (currentPage_ == 0) {
                SDL_SetRenderDrawColor(des_, 50, 50, 50, 255);
                SDL_Rect disabledRect = leftArrow_->getRect();
                SDL_RenderFillRect(des_, &disabledRect);
            } else {
                leftArrow_->render(des_, clip);
            }
        }
        if (rightArrow_) {
            if (currentPage_ >= totalPages - 1) {
                SDL_SetRenderDrawColor(des_, 50, 50, 50, 255);
                SDL_Rect disabledRect = rightArrow_->getRect();
                SDL_RenderFillRect(des_, &disabledRect);
            } else {
                rightArrow_->render(des_, clip);
            }
        }
    }
    
    // Render order list
    int startIdx = currentPage_ * itemsPerPage_;
    for (int i = 0; i < itemsPerPage_ && (startIdx + i) < (int)filteredOrders_.size(); i++) {
        int yPos = 250 + i * 70; // Same yPos calculation as in updatePageDisplay
        
        // Render background rectangle for order item (like menuTab)
        SDL_Rect orderRect = {50, yPos - 5, 1160, 60}; // Full width box covering the entire order row
        SDL_SetRenderDrawColor(des_, 255, 90, 90, 255);  // #ff5a5a background (255, 90, 90)
        SDL_RenderFillRect(des_, &orderRect);
        SDL_SetRenderDrawColor(des_, 255, 90, 90, 255);  // #ff5a5a border (same color)
        SDL_RenderDrawRect(des_, &orderRect);
        
        // Render order ID
        if (orderIdTexts_[i].getObj()) {
            orderIdTexts_[i].render(des_);
        }
        
        // Render order price
        if (orderPriceTexts_[i].getObj()) {
            orderPriceTexts_[i].render(des_);
        }
        
        // Render order status
        if (orderStatusTexts_[i].getObj()) {
            orderStatusTexts_[i].render(des_);
        }
        
        // Render time (chỉ cho đơn đã hoàn thành)
        if (orderTimeTexts_[i].getObj()) {
            orderTimeTexts_[i].render(des_);
        }
        
        // Render cancel button
        if (orderCancelButtons_[i]) {
            orderCancelButtons_[i]->render(des_);
        }
        
        // Render detail button
        if (orderDetailButtons_[i]) {
            orderDetailButtons_[i]->render(des_);
        }
    }
    
    // Render table selection popup if open (on top of everything)
    if (showTableSelectionPopup_) {
        renderTableSelectionPopup(des_);
    }
    
    // Render order detail popup if open
    if (showOrderDetailPopup_) {
        renderOrderDetailPopup(des_);
    }
}

// Kitchen Tab Implementation
kitchenTab::kitchenTab(OrderService* orderService, MenuService* menuService)
    : orderService_(orderService), menuService_(menuService), currentPage_(0), itemsPerPage_(6),
      showOrderDetailPopup_(false), currentSelectedOrderId_(-1), lastSearchText_("")
{
    if (screen == nullptr) {
        std::cerr << "[kitchenTab] WARNING: screen (renderer) is nullptr!" << std::endl;
        return;
    }
    
    if (!bG_.loadImg("assets/img/BG.png", screen)) {
        std::cerr << "[kitchenTab] Failed to load background: assets/img/BG.png" << std::endl;
    }
    
    // Initialize back button
    backButton_ = std::make_unique<Button>(
        20, 20, 60, 60,
        SDL_Color{183, 28, 28, 255},
        SDL_Color{154, 21, 21, 255},
        "<-",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize search input
    searchInput_ = std::make_unique<TextInput>(
        240, 100, 800, 50,
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Tim kiem theo ID don hang...",
        false
    );
    
    // Initialize pagination arrows
    leftArrow_ = std::make_unique<Button>(
        50, 140, 60, 60,
        SDL_Color{100, 100, 100, 255},
        SDL_Color{150, 150, 150, 255},
        "<",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    rightArrow_ = std::make_unique<Button>(
        1170, 140, 60, 60,
        SDL_Color{100, 100, 100, 255},
        SDL_Color{150, 150, 150, 255},
        ">",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize order display arrays (max 6 items)
    orderIdTexts_.resize(6);
    orderPriceTexts_.resize(6);
    orderStatusTexts_.resize(6);
    orderDetailButtons_.resize(6);
    
    // Initialize order detail popup components
    closeDetailButton_ = std::make_unique<Button>(
        1050, 50, 50, 50,
        SDL_Color{183, 28, 28, 255},
        SDL_Color{154, 21, 21, 255},
        "X",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    completeButton_ = std::make_unique<Button>(
        500, 600, 280, 60,
        SDL_Color{76, 175, 80, 255},
        SDL_Color{56, 142, 60, 255},
        "Hoàn thành",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    detailItemNameTexts_.resize(10);
    detailItemPriceTexts_.resize(10);
    detailItemQuantityTexts_.resize(10);
    
    // Initialize search results (only if orderService is valid)
    if (orderService_) {
        updateSearchResults();
        updatePageDisplay();
    }
}

kitchenTab::~kitchenTab() = default;

void kitchenTab::update()
{
    if (!searchInput_) return;
    
    std::string currentText = searchInput_->getText();
    if (currentText != lastSearchText_) {
        lastSearchText_ = currentText;
        updateSearchResults();
        updatePageDisplay();
    }
}

void kitchenTab::reset()
{
    status_ = DOING;
    currentPage_ = 0;
    showOrderDetailPopup_ = false;
    currentSelectedOrderId_ = -1;
    if (searchInput_) {
        searchInput_->setText("");
    }
    updateSearchResults();
    updatePageDisplay();
}

int kitchenTab::getTotalPages() const
{
    if (filteredOrders_.empty()) return 1;
    return (filteredOrders_.size() + itemsPerPage_ - 1) / itemsPerPage_;
}

void kitchenTab::updateSearchResults()
{
    if (!orderService_) {
        std::cerr << "[kitchenTab] OrderService is nullptr!" << std::endl;
        filteredOrders_.clear();
        return;
    }
    
    try {
        filteredOrders_.clear();
        
        // Get all orders
        auto allOrders = orderService_->getDanhSachDonHang();
    
        // Get search text
        std::string searchText = "";
        if (searchInput_) {
            searchText = searchInput_->getText();
        }
    
        // Filter orders - only show orders that are paid but not completed
        // This includes: "Đã thanh toán", "Da thanh toan", "Đang chuẩn bị", "Dang chuan bi"
        for (const auto& order : allOrders) {
            // Filter by search text (order ID)
            if (!searchText.empty()) {
                std::string orderIdStr = order.getMaDonHang();
                // Extract numeric ID from "DH1" format
                std::string numericId = "";
                for (char c : orderIdStr) {
                    if (c >= '0' && c <= '9') {
                        numericId += c;
                    }
                }
                if (numericId.find(searchText) == std::string::npos) {
                    continue;
                }
            }
        
            // Filter by status - only show orders that are paid but not completed
            std::string trangThai = order.getTrangThai();
            if (trangThai == "Đã hoàn thành" || trangThai == "Da hoan thanh" ||
                trangThai == "Đã hủy" || trangThai == "Da huy" ||
                trangThai == "Chờ thanh toán" || trangThai == "Cho thanh toan" ||
                trangThai == "Chờ xử lý" || trangThai == "Cho xu ly" ||
                trangThai == "Chờ giao đơn" || trangThai == "Cho giao don") {
                continue; // Skip completed, cancelled, unpaid orders, or orders waiting for delivery
            }
            // Accept: "Đã thanh toán", "Da thanh toan", "Đang chuẩn bị", "Dang chuan bi"
        
            filteredOrders_.push_back(order);
        }
    } catch (const std::exception& e) {
        std::cerr << "[kitchenTab] Error in updateSearchResults: " << e.what() << std::endl;
        filteredOrders_.clear();
    }
}

void kitchenTab::updatePageDisplay()
{
    if (!screen || !orderService_) return;
    
    // Clear all text objects first
    for (size_t i = 0; i < 6; i++) {
        orderIdTexts_[i].free();
        orderPriceTexts_[i].free();
        orderStatusTexts_[i].free();
    }
    
    // Calculate start index
    int startIdx = currentPage_ * itemsPerPage_;
    
    // Update text for each order (max 6)
    for (int i = 0; i < itemsPerPage_ && (startIdx + i) < (int)filteredOrders_.size(); i++) {
        int orderIdx = startIdx + i;
        const ::DonHang& order = filteredOrders_[orderIdx];
        int yPos = 250 + i * 70; // Increased spacing to match orderTab (70px instead of 50px)
        
        // Extract numeric ID from "DH1" format
        std::string orderIdStr = order.getMaDonHang();
        std::string numericId = "";
        for (char c : orderIdStr) {
            if (c >= '0' && c <= '9') {
                numericId += c;
            }
        }
        if (numericId.empty()) numericId = orderIdStr;
        
        // Update order ID text (moved down 10px to center vertically in box)
        std::string idText = "Don #" + numericId;
        SDL_Surface* idSurf = TTF_RenderUTF8_Blended(font, idText.c_str(), SDL_Color{0, 0, 0, 255});
        if (idSurf) {
            orderIdTexts_[i].free();
            SDL_Texture* idTex = SDL_CreateTextureFromSurface(screen, idSurf);
            if (idTex) {
                orderIdTexts_[i].setObj(idTex);
                int textW, textH;
                SDL_QueryTexture(idTex, nullptr, nullptr, &textW, &textH);
                orderIdTexts_[i].setRect(100, yPos + 10, textW, textH);
            }
            SDL_FreeSurface(idSurf);
        }
        
        // Update price text (moved down 10px to center vertically in box)
        double price = order.tinhTongTien();
        std::ostringstream priceStream;
        priceStream << std::fixed << std::setprecision(0) << price << "k";
        SDL_Surface* priceSurf = TTF_RenderUTF8_Blended(font, priceStream.str().c_str(), SDL_Color{0, 0, 0, 255});
        if (priceSurf) {
            orderPriceTexts_[i].free();
            SDL_Texture* priceTex = SDL_CreateTextureFromSurface(screen, priceSurf);
            if (priceTex) {
                orderPriceTexts_[i].setObj(priceTex);
                int textW, textH;
                SDL_QueryTexture(priceTex, nullptr, nullptr, &textW, &textH);
                orderPriceTexts_[i].setRect(300, yPos + 10, textW, textH);
            }
            SDL_FreeSurface(priceSurf);
        }
        
        // Update status text (moved down 10px to center vertically in box)
        std::string statusText = order.getTrangThai();
        SDL_Surface* statusSurf = TTF_RenderUTF8_Blended(font, statusText.c_str(), SDL_Color{0, 0, 0, 255});
        if (statusSurf) {
            orderStatusTexts_[i].free();
            SDL_Texture* statusTex = SDL_CreateTextureFromSurface(screen, statusSurf);
            if (statusTex) {
                orderStatusTexts_[i].setObj(statusTex);
                int textW, textH;
                SDL_QueryTexture(statusTex, nullptr, nullptr, &textW, &textH);
                orderStatusTexts_[i].setRect(500, yPos + 10, textW, textH);
            }
            SDL_FreeSurface(statusSurf);
        }
        
        // Update detail button position (moved down 10px to center vertically in box)
        if (i < orderDetailButtons_.size()) {
            orderDetailButtons_[i] = std::make_unique<Button>(
                1100, yPos + 10, 100, 40,  // Moved right to match orderTab layout
                SDL_Color{33, 150, 243, 255},
                SDL_Color{25, 118, 210, 255},
                "Chi tiết",
                SDL_Color{255, 255, 255, 255},
                font,
                true
            );
        }
    }
}

void kitchenTab::updateOrderDetailDisplay()
{
    if (!screen || !orderService_ || currentSelectedOrderId_ <= 0) return;
    
    // Get order details
    ::DonHang order;
    try {
        order = orderService_->layDonHang(currentSelectedOrderId_);
    } catch (const std::exception& e) {
        std::cerr << "[kitchenTab] Error getting order: " << e.what() << std::endl;
        return;
    }
    if (order.getMaDonHang().empty()) return;
    
    // Clear detail texts
    for (size_t i = 0; i < 10; i++) {
        detailItemNameTexts_[i].free();
        detailItemPriceTexts_[i].free();
        detailItemQuantityTexts_[i].free();
    }
    
    // Get order items
    const auto& items = order.getDanhSachMon();
    
    // Update detail texts for each item (max 10)
    for (size_t i = 0; i < items.size() && i < 10; i++) {
        const MonGoi& item = items[i];
        
        // Update name text
        std::string nameText = item.tenMon;
        SDL_Surface* nameSurf = TTF_RenderUTF8_Blended(font, nameText.c_str(), SDL_Color{0, 0, 0, 255});
        if (nameSurf) {
            detailItemNameTexts_[i].free();
            SDL_Texture* nameTex = SDL_CreateTextureFromSurface(screen, nameSurf);
            if (nameTex) {
                detailItemNameTexts_[i].setObj(nameTex);
                int textW, textH;
                SDL_QueryTexture(nameTex, nullptr, nullptr, &textW, &textH);
                detailItemNameTexts_[i].setRect(320, 200 + (int)i * 40, textW, textH);
            }
            SDL_FreeSurface(nameSurf);
        }
        
        // Update price text
        std::ostringstream priceStream;
        priceStream << std::fixed << std::setprecision(0) << item.gia << "k";
        SDL_Surface* priceSurf = TTF_RenderUTF8_Blended(font, priceStream.str().c_str(), SDL_Color{0, 0, 0, 255});
        if (priceSurf) {
            detailItemPriceTexts_[i].free();
            SDL_Texture* priceTex = SDL_CreateTextureFromSurface(screen, priceSurf);
            if (priceTex) {
                detailItemPriceTexts_[i].setObj(priceTex);
                int textW, textH;
                SDL_QueryTexture(priceTex, nullptr, nullptr, &textW, &textH);
                detailItemPriceTexts_[i].setRect(600, 200 + (int)i * 40, textW, textH);
            }
            SDL_FreeSurface(priceSurf);
        }
        
        // Update quantity text
        std::ostringstream qtyStream;
        qtyStream << "x" << item.soLuong;
        SDL_Surface* qtySurf = TTF_RenderUTF8_Blended(font, qtyStream.str().c_str(), SDL_Color{0, 0, 0, 255});
        if (qtySurf) {
            detailItemQuantityTexts_[i].free();
            SDL_Texture* qtyTex = SDL_CreateTextureFromSurface(screen, qtySurf);
            if (qtyTex) {
                detailItemQuantityTexts_[i].setObj(qtyTex);
                int textW, textH;
                SDL_QueryTexture(qtyTex, nullptr, nullptr, &textW, &textH);
                detailItemQuantityTexts_[i].setRect(750, 200 + (int)i * 40, textW, textH);
            }
            SDL_FreeSurface(qtySurf);
        }
    }
    
    // Update total text
    double total = order.tinhTongTien();
    std::ostringstream totalStream;
    totalStream << "Tổng tiền: " << std::fixed << std::setprecision(0) << total << "k";
    SDL_Surface* totalSurf = TTF_RenderUTF8_Blended(font, totalStream.str().c_str(), SDL_Color{0, 0, 0, 255});
    if (totalSurf) {
        detailTotalText_.free();
        SDL_Texture* totalTex = SDL_CreateTextureFromSurface(screen, totalSurf);
        if (totalTex) {
            detailTotalText_.setObj(totalTex);
            int textW, textH;
            SDL_QueryTexture(totalTex, nullptr, nullptr, &textW, &textH);
            detailTotalText_.setRect(500, 550, textW, textH);
        }
        SDL_FreeSurface(totalSurf);
    }
    
    // Update order ID text
    std::string orderIdStr = order.getMaDonHang();
    std::ostringstream orderIdStream;
    orderIdStream << "Ma don hang: " << orderIdStr;
    SDL_Surface* orderIdSurf = TTF_RenderUTF8_Blended(font, orderIdStream.str().c_str(), SDL_Color{0, 0, 0, 255});
    if (orderIdSurf) {
        detailOrderIdText_.free();
        SDL_Texture* orderIdTex = SDL_CreateTextureFromSurface(screen, orderIdSurf);
        if (orderIdTex) {
            detailOrderIdText_.setObj(orderIdTex);
            int textW, textH;
            SDL_QueryTexture(orderIdTex, nullptr, nullptr, &textW, &textH);
            detailOrderIdText_.setRect(500, 140, textW, textH);
        }
        SDL_FreeSurface(orderIdSurf);
    }
}

void kitchenTab::renderOrderDetailPopup(SDL_Renderer* des_)
{
    if (!des_ || !font) return;
    
    // Update detail display before rendering
    updateOrderDetailDisplay();
    
    // Render semi-transparent overlay
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 128);
    SDL_Rect overlay = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
    SDL_RenderFillRect(des_, &overlay);
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_NONE);
    
    // Render popup box (white background)
    SDL_Rect popupRect = {300, 100, 680, 580};
    SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
    SDL_RenderFillRect(des_, &popupRect);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
    SDL_RenderDrawRect(des_, &popupRect);
    
    // Render title - centered
    SDL_Surface* titleSurf = TTF_RenderUTF8_Blended(font, "Chi tiết đơn hàng", SDL_Color{0, 0, 0, 255});
    if (titleSurf) {
        SDL_Texture* titleTex = SDL_CreateTextureFromSurface(des_, titleSurf);
        if (titleTex) {
            int textW, textH;
            SDL_QueryTexture(titleTex, nullptr, nullptr, &textW, &textH);
            // Center: popup is at x=300, width=680, so center is at 300 + 680/2 = 640
            SDL_Rect titleRect = {640 - textW/2, 110, textW, textH};
            SDL_RenderCopy(des_, titleTex, nullptr, &titleRect);
            SDL_DestroyTexture(titleTex);
        }
        SDL_FreeSurface(titleSurf);
    }
    
    // Render order ID - centered, below title
    if (detailOrderIdText_.getObj()) {
        SDL_Rect orderIdRect = detailOrderIdText_.getRect();
        int textW = orderIdRect.w;
        int textH = orderIdRect.h;
        // Center: popup is at x=300, width=680, so center is at 300 + 680/2 = 640
        SDL_Rect centeredRect = {640 - textW/2, 150, textW, textH};
        SDL_RenderCopy(des_, detailOrderIdText_.getObj(), nullptr, &centeredRect);
    }
    
    // Render close button
    if (closeDetailButton_) {
        closeDetailButton_->render(des_);
    }
    
    // Render order items
    if (orderService_ && currentSelectedOrderId_ > 0) {
        ::DonHang order;
        try {
            order = orderService_->layDonHang(currentSelectedOrderId_);
        } catch (const std::exception& e) {
            std::cerr << "[kitchenTab] Error getting order for render: " << e.what() << std::endl;
            return;
        }
        const auto& items = order.getDanhSachMon();
        
        for (size_t i = 0; i < items.size() && i < 10; i++) {
            // Render item name
            if (detailItemNameTexts_[i].getObj()) {
                detailItemNameTexts_[i].render(des_);
            }
            
            // Render item price
            if (detailItemPriceTexts_[i].getObj()) {
                detailItemPriceTexts_[i].render(des_);
            }
            
            // Render item quantity
            if (detailItemQuantityTexts_[i].getObj()) {
                detailItemQuantityTexts_[i].render(des_);
            }
        }
    }
    
    // Render total
    if (detailTotalText_.getObj()) {
        detailTotalText_.render(des_);
    }
    
    // Render complete button (always show for kitchen tab)
    if (completeButton_) {
        completeButton_->render(des_);
    }
}

void kitchenTab::handleEvent(SDL_Event& e)
{
    if (!searchInput_) return;
    
    // Handle pagination arrows FIRST (before other event handlers)
    int totalPages = getTotalPages();
    if (totalPages > 1) {
        if (leftArrow_) {
            leftArrow_->handleEvent(e);
            bool leftClicked = false;
            if (leftArrow_->isClicked(e)) {
                leftClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = leftArrow_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    leftClicked = true;
                }
            }
            if (leftClicked && currentPage_ > 0) {
                currentPage_--;
                updatePageDisplay();
                return;
            }
        }
        if (rightArrow_) {
            rightArrow_->handleEvent(e);
            bool rightClicked = false;
            if (rightArrow_->isClicked(e)) {
                rightClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = rightArrow_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    rightClicked = true;
                }
            }
            if (rightClicked && currentPage_ < totalPages - 1) {
                currentPage_++;
                updatePageDisplay();
                return;
            }
        }
    }
    
    // Handle back button - go back to home tab (index 0)
    if (backButton_ && backButton_->isClicked(e)) {
        targetTabIndex_ = 0; // Go to home tab
        status_ = DONE;
        return;
    }
    
    // Handle search input
    std::string textBefore = searchInput_->getText();
    searchInput_->handleEvent(e);
    std::string textAfter = searchInput_->getText();
    
    // Update search results immediately if text changed
    if (textBefore != textAfter) {
        lastSearchText_ = textAfter;
        updateSearchResults();
        updatePageDisplay();
    }
    
    // Handle order detail popup events first (if popup is open)
    if (showOrderDetailPopup_) {
        // Handle close button
        if (closeDetailButton_) {
            closeDetailButton_->handleEvent(e);
            bool buttonClicked = false;
            if (closeDetailButton_->isClicked(e)) {
                buttonClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = closeDetailButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    buttonClicked = true;
                }
            }
            
            if (buttonClicked) {
                showOrderDetailPopup_ = false;
                currentSelectedOrderId_ = -1;
                return;
            }
        }
        
        // Handle complete button
        if (completeButton_) {
            completeButton_->handleEvent(e);
            bool buttonClicked = false;
            if (completeButton_->isClicked(e)) {
                buttonClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = completeButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    buttonClicked = true;
                }
            }
            
            if (buttonClicked && orderService_ && currentSelectedOrderId_ > 0) {
                // Update status to ChoGiaoDon (Chờ giao đơn) - waitress will mark as completed
                orderService_->capNhatTrangThai(currentSelectedOrderId_, TrangThaiDonHang::ChoGiaoDon);
                std::cout << "[kitchenTab] Order #" << currentSelectedOrderId_ << " marked as 'Chờ giao đơn' (ready for waitress)" << std::endl;
                showOrderDetailPopup_ = false;
                currentSelectedOrderId_ = -1;
                updateSearchResults();
                updatePageDisplay();
                return;
            }
        }
        
        // Close popup if clicking outside
        if (e.type == SDL_MOUSEBUTTONDOWN) {
            SDL_Point p{e.button.x, e.button.y};
            SDL_Rect popupRect{300, 100, 680, 580};
            if (!SDL_PointInRect(&p, &popupRect)) {
                showOrderDetailPopup_ = false;
                currentSelectedOrderId_ = -1;
                return;
            }
        }
        
        // Don't process other events when popup is open
        return;
    }
    
    // Handle detail buttons
    int startIdx = currentPage_ * itemsPerPage_;
    for (int i = 0; i < itemsPerPage_ && (startIdx + i) < (int)filteredOrders_.size(); i++) {
        if (orderDetailButtons_[i] && orderDetailButtons_[i]->isClicked(e)) {
            // Extract order ID from filtered orders
            const ::DonHang& order = filteredOrders_[startIdx + i];
            std::string orderIdStr = order.getMaDonHang();
            // Extract numeric ID
            std::string numericId = "";
            for (char c : orderIdStr) {
                if (c >= '0' && c <= '9') {
                    numericId += c;
                }
            }
            if (!numericId.empty()) {
                try {
                    int orderId = std::stoi(numericId);
                    currentSelectedOrderId_ = orderId;
                    showOrderDetailPopup_ = true;
                    updateOrderDetailDisplay();
                } catch (...) {
                    std::cerr << "[kitchenTab] Invalid order ID: " << numericId << std::endl;
                }
            }
            return;
        }
    }
    
    // Update button hover states (pagination already handled above)
    if (backButton_) backButton_->handleEvent(e);
    for (int i = 0; i < itemsPerPage_ && (startIdx + i) < (int)filteredOrders_.size(); i++) {
        if (orderDetailButtons_[i]) orderDetailButtons_[i]->handleEvent(e);
    }
}

void kitchenTab::render(SDL_Renderer* des_, const SDL_Rect* clip)
{
    if (!des_) return;
    
    // Render background
    bG_.render(des_, clip);
    
    // Render back button
    if (backButton_) {
        backButton_->render(des_, clip);
    }
    
    // Render search input with background
    if (searchInput_) {
        SDL_Rect searchRect = {240, 100, 800, 50};
        SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
        SDL_RenderFillRect(des_, &searchRect);
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
        SDL_RenderDrawRect(des_, &searchRect);
        searchInput_->render(des_);
    }
    
    // Render title
    SDL_Surface* titleSurf = TTF_RenderUTF8_Blended(font, "Lên món", SDL_Color{0, 0, 0, 255});
    if (titleSurf) {
        SDL_Texture* titleTex = SDL_CreateTextureFromSurface(des_, titleSurf);
        if (titleTex) {
            int textW, textH;
            SDL_QueryTexture(titleTex, nullptr, nullptr, &textW, &textH);
            SDL_Rect titleRect = {550, 50, textW, textH};
            SDL_RenderCopy(des_, titleTex, nullptr, &titleRect);
            SDL_DestroyTexture(titleTex);
        }
        SDL_FreeSurface(titleSurf);
    }
    
    // Render pagination arrows (only if more than 1 page)
    int totalPages = getTotalPages();
    if (totalPages > 1) {
        if (leftArrow_) {
            if (currentPage_ == 0) {
                SDL_SetRenderDrawColor(des_, 50, 50, 50, 255);
                SDL_Rect disabledRect = leftArrow_->getRect();
                SDL_RenderFillRect(des_, &disabledRect);
            } else {
                leftArrow_->render(des_, clip);
            }
        }
        if (rightArrow_) {
            if (currentPage_ >= totalPages - 1) {
                SDL_SetRenderDrawColor(des_, 50, 50, 50, 255);
                SDL_Rect disabledRect = rightArrow_->getRect();
                SDL_RenderFillRect(des_, &disabledRect);
            } else {
                rightArrow_->render(des_, clip);
            }
        }
    }
    
    // Render order list
    int startIdx = currentPage_ * itemsPerPage_;
    for (int i = 0; i < itemsPerPage_ && (startIdx + i) < (int)filteredOrders_.size(); i++) {
        int yPos = 250 + i * 70; // Same yPos calculation as in updatePageDisplay
        
        // Render background rectangle for order item (like orderTab)
        SDL_Rect orderRect = {50, yPos - 5, 1160, 60}; // Full width box covering the entire order row
        SDL_SetRenderDrawColor(des_, 255, 90, 90, 255);  // #ff5a5a background (255, 90, 90)
        SDL_RenderFillRect(des_, &orderRect);
        SDL_SetRenderDrawColor(des_, 255, 90, 90, 255);  // #ff5a5a border (same color)
        SDL_RenderDrawRect(des_, &orderRect);
        
        // Render order ID
        if (orderIdTexts_[i].getObj()) {
            orderIdTexts_[i].render(des_);
        }
        
        // Render order price
        if (orderPriceTexts_[i].getObj()) {
            orderPriceTexts_[i].render(des_);
        }
        
        // Render order status
        if (orderStatusTexts_[i].getObj()) {
            orderStatusTexts_[i].render(des_);
        }
        
        // Render detail button
        if (orderDetailButtons_[i]) {
            orderDetailButtons_[i]->render(des_);
        }
    }
    
    // Render order detail popup if open
    if (showOrderDetailPopup_) {
        renderOrderDetailPopup(des_);
    }
}

// Account Management Tab Implementation
accountManagementTab::accountManagementTab(AuthService* authService, Repo::UserRepo* userRepo)
    : authService_(authService), userRepo_(userRepo), currentPage_(0), itemsPerPage_(5),
      showCreateAccountPopup_(false), showViewAccountPopup_(false),
      editMode_(false), currentViewingUser_(nullptr), selectedRole_(1),
      lastSearchText_("")
{
    if (screen == nullptr) {
        std::cerr << "[accountManagementTab] WARNING: screen (renderer) is nullptr!" << std::endl;
        return;
    }
    
    if (!bG_.loadImg("assets/img/BG.png", screen)) {
        std::cerr << "[accountManagementTab] Failed to load background: assets/img/BG.png" << std::endl;
    }
    
    // Back button (red background with "<-" text, top-left)
    backButton_ = std::make_unique<Button>(
        20, 20, 60, 60,
        SDL_Color{183, 28, 28, 255},  // Red background
        SDL_Color{154, 21, 21, 255},  // Darker red on hover
        "<-",
        SDL_Color{255, 255, 255, 255},  // White text
        font,
        true
    );
    
    // Create account button (green plus button, to the left of search bar)
    createAccountButton_ = std::make_unique<Button>(
        240, 100, 60, 60,
        SDL_Color{76, 175, 80, 255},  // Green
        SDL_Color{56, 142, 60, 255},  // Darker green on hover
        "+",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Search input (white, next to create button)
    searchInput_ = std::make_unique<TextInput>(
        310, 100, 800, 50,
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Tìm kiếm theo họ tên, tài khoản, vai trò...",
        false
    );
    
    // Pagination arrows (centered at bottom)
    leftArrow_ = std::make_unique<Button>(
        600, 600, 50, 50,
        SDL_Color{150, 150, 150, 255},
        SDL_Color{120, 120, 120, 255},
        "<",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    rightArrow_ = std::make_unique<Button>(
        650, 600, 50, 50,
        SDL_Color{150, 150, 150, 255},
        SDL_Color{120, 120, 120, 255},
        ">",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize text arrays
    usernameTexts_.resize(itemsPerPage_);
    nameTexts_.resize(itemsPerPage_);
    roleTexts_.resize(itemsPerPage_);
    viewButtons_.resize(itemsPerPage_);
    deleteButtons_.resize(itemsPerPage_);
    
    // Create account popup inputs (moved to the right to avoid overlap with labels)
    createUsernameInput_ = std::make_unique<TextInput>(
        500, 200, 400, 40,
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Tài khoản",
        false
    );
    createPasswordInput_ = std::make_unique<TextInput>(
        500, 260, 400, 40,
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Mật khẩu",
        true
    );
    createHoTenInput_ = std::make_unique<TextInput>(
        500, 320, 400, 40,
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Họ tên",
        false
    );
    createSDTInput_ = std::make_unique<TextInput>(
        500, 380, 400, 40,
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "SDT",
        false
    );
    createGioiTinhInput_ = std::make_unique<TextInput>(
        500, 440, 400, 40,
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Giới tính",
        false
    );
    
    // Role selection buttons (3 separate buttons)
    createRoleCashierButton_ = std::make_unique<Button>(
        500, 500, 150, 40,
        SDL_Color{76, 175, 80, 255},
        SDL_Color{56, 142, 60, 255},
        "Thu ngân",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    createRoleChefButton_ = std::make_unique<Button>(
        660, 500, 150, 40,
        SDL_Color{200, 200, 200, 255},
        SDL_Color{180, 180, 180, 255},
        "NV Bếp",
        SDL_Color{0, 0, 0, 255},
        font,
        true
    );
    createRoleManagerButton_ = std::make_unique<Button>(
        820, 500, 150, 40,
        SDL_Color{200, 200, 200, 255},
        SDL_Color{180, 180, 180, 255},
        "Quản lý",
        SDL_Color{0, 0, 0, 255},
        font,
        true
    );
    
    createConfirmButton_ = std::make_unique<Button>(
        450, 560, 150, 40,  // Increased width from 100 to 150
        SDL_Color{76, 175, 80, 255},
        SDL_Color{56, 142, 60, 255},
        "Xác nhận",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    createCancelButton_ = std::make_unique<Button>(
        650, 560, 100, 40,
        SDL_Color{244, 67, 54, 255},
        SDL_Color{198, 40, 40, 255},
        "Hủy",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // View account popup inputs (moved right to avoid overlap with labels)
    viewUsernameInput_ = std::make_unique<TextInput>(
        500, 200, 400, 40,  // Moved right from 400 to 500
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Tài khoản",
        false
    );
    viewPasswordInput_ = std::make_unique<TextInput>(
        500, 260, 400, 40,  // Moved right from 400 to 500, and changed password mode to false
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Mật khẩu",
        false  // Changed from true to false to show full password instead of "..."
    );
    viewHoTenInput_ = std::make_unique<TextInput>(
        500, 320, 400, 40,  // Moved right from 400 to 500
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Họ tên",
        false
    );
    viewSDTInput_ = std::make_unique<TextInput>(
        500, 380, 400, 40,  // Moved right from 400 to 500
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "SDT",
        false
    );
    viewGioiTinhInput_ = std::make_unique<TextInput>(
        500, 440, 400, 40,  // Moved right from 400 to 500
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Giới tính",
        false
    );
    
    viewEditButton_ = std::make_unique<Button>(
        850, 200, 40, 40,
        SDL_Color{200, 200, 200, 255},
        SDL_Color{180, 180, 180, 255},
        "...",
        SDL_Color{0, 0, 0, 255},
        font,
        true
    );
    
    viewSaveButton_ = std::make_unique<Button>(
        450, 500, 100, 40,
        SDL_Color{76, 175, 80, 255},
        SDL_Color{56, 142, 60, 255},
        "Lưu",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    viewCancelButton_ = std::make_unique<Button>(
        650, 500, 100, 40,
        SDL_Color{244, 67, 54, 255},
        SDL_Color{198, 40, 40, 255},
        "Hủy",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    viewCloseButton_ = std::make_unique<Button>(
        550, 560, 100, 40,
        SDL_Color{150, 150, 150, 255},
        SDL_Color{120, 120, 120, 255},
        "Đóng",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    updateUserList();
}

accountManagementTab::~accountManagementTab() = default;

void accountManagementTab::update()
{
    // Don't call updateUserList() here - it resets currentPage_ to 0
    // Only update if needed (e.g., when users are added/deleted externally)
    // For now, we'll let handleEvent handle updates when needed
}

void accountManagementTab::reset()
{
    status_ = DOING;
    showCreateAccountPopup_ = false;
    showViewAccountPopup_ = false;
    editMode_ = false;
    currentViewingUser_ = nullptr;
    currentPage_ = 0;
    lastSearchText_ = "";
    if (searchInput_) {
        searchInput_->setText("");
    }
    clearCreateAccountInputs();
    clearViewAccountInputs();
    updateUserList();
}

int accountManagementTab::getTotalPages() const
{
    if (itemsPerPage_ <= 0) return 1;
    return (filteredUsers_.size() + itemsPerPage_ - 1) / itemsPerPage_;
}

void accountManagementTab::updateUserList()
{
    if (!authService_) return;
    
    allUsers_ = authService_->getAllUsers();
    updateSearchResults();
    currentPage_ = 0;  // Reset to first page when updating list
    updatePageDisplay();
}

void accountManagementTab::updateSearchResults()
{
    if (!authService_) {
        filteredUsers_.clear();
        return;
    }
    
    std::string searchText = "";
    if (searchInput_) {
        searchText = searchInput_->getText();
    }
    
    filteredUsers_.clear();
    
    // If search text is empty, show all users
    if (searchText.empty()) {
        filteredUsers_ = allUsers_;
        return;
    }
    
    // Convert search text to lowercase for case-insensitive search
    std::string searchLower = searchText;
    std::transform(searchLower.begin(), searchLower.end(), searchLower.begin(), 
                   [](unsigned char c) { return std::tolower(c); });
    
    // Filter users by họ tên, tài khoản, or vai trò
    for (const User* user : allUsers_) {
        if (!user) continue;
        
        // Get user info
        std::string hoTen = user->getHoTen();
        std::string username = user->getUsername();
        
        // Get role string
        std::string roleStr = "Unknown";
        if (dynamic_cast<const QuanLy*>(user)) {
            roleStr = "Quản lý";
        } else if (dynamic_cast<const NhanVienBep*>(user)) {
            roleStr = "NV Bếp";
        } else if (dynamic_cast<const ThuNgan*>(user)) {
            roleStr = "Thu ngân";
        } else if (dynamic_cast<const PhucVu*>(user)) {
            roleStr = "Phục vụ";
        }
        
        // Convert to lowercase for comparison
        std::string hoTenLower = hoTen;
        std::string usernameLower = username;
        std::string roleStrLower = roleStr;
        std::transform(hoTenLower.begin(), hoTenLower.end(), hoTenLower.begin(),
                      [](unsigned char c) { return std::tolower(c); });
        std::transform(usernameLower.begin(), usernameLower.end(), usernameLower.begin(),
                      [](unsigned char c) { return std::tolower(c); });
        std::transform(roleStrLower.begin(), roleStrLower.end(), roleStrLower.begin(),
                      [](unsigned char c) { return std::tolower(c); });
        
        // Check if search text matches any field
        if (hoTenLower.find(searchLower) != std::string::npos ||
            usernameLower.find(searchLower) != std::string::npos ||
            roleStrLower.find(searchLower) != std::string::npos) {
            filteredUsers_.push_back(user);
        }
    }
}

void accountManagementTab::clearCreateAccountInputs()
{
    if (createUsernameInput_) createUsernameInput_->setText("");
    if (createPasswordInput_) createPasswordInput_->setText("");
    if (createHoTenInput_) createHoTenInput_->setText("");
    if (createSDTInput_) createSDTInput_->setText("");
    if (createGioiTinhInput_) createGioiTinhInput_->setText("");
    selectedRole_ = 1; // Default to Cashier
    // Recreate role buttons with default selection (Cashier selected)
    createRoleCashierButton_ = std::make_unique<Button>(
        500, 500, 150, 40,
        SDL_Color{76, 175, 80, 255},
        SDL_Color{56, 142, 60, 255},
        "Thu ngân",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    createRoleChefButton_ = std::make_unique<Button>(
        660, 500, 150, 40,
        SDL_Color{200, 200, 200, 255},
        SDL_Color{180, 180, 180, 255},
        "NV Bếp",
        SDL_Color{0, 0, 0, 255},
        font,
        true
    );
    createRoleManagerButton_ = std::make_unique<Button>(
        820, 500, 150, 40,
        SDL_Color{200, 200, 200, 255},
        SDL_Color{180, 180, 180, 255},
        "Quản lý",
        SDL_Color{0, 0, 0, 255},
        font,
        true
    );
}

void accountManagementTab::clearViewAccountInputs()
{
    if (viewUsernameInput_) viewUsernameInput_->setText("");
    if (viewPasswordInput_) viewPasswordInput_->setText("");
    if (viewHoTenInput_) viewHoTenInput_->setText("");
    if (viewSDTInput_) viewSDTInput_->setText("");
    if (viewGioiTinhInput_) viewGioiTinhInput_->setText("");
}

void accountManagementTab::updatePageDisplay()
{
    if (!screen || !authService_) {
        std::cerr << "[accountManagementTab::updatePageDisplay] screen or authService_ is nullptr!" << std::endl;
        return;
    }
    
    // Clear all text objects first (like menuManagementTab does)
    for (int i = 0; i < itemsPerPage_; i++) {
        usernameTexts_[i].free();
        nameTexts_[i].free();
        roleTexts_[i].free();
        viewButtons_[i].reset();
        deleteButtons_[i].reset();
    }
    
    int startIdx = currentPage_ * itemsPerPage_;
    int yPos = 260;  // Start below headers (headers at y=220, height=30, so start at 220+30+10=260)
    
    for (int i = 0; i < itemsPerPage_; i++) {
        int userIdx = startIdx + i;
        if (userIdx >= (int)filteredUsers_.size()) {
            // Slot is empty, already cleared above
            continue;
        }
        
        const User* user = filteredUsers_[userIdx];
        if (!user) continue;
        
        // Username (aligned with Tài khoản header: x=70, width=200)
        std::string username = user->getUsername();
        SDL_Surface* usernameSurf = TTF_RenderUTF8_Blended(font, username.c_str(), SDL_Color{0, 0, 0, 255});
        if (usernameSurf) {
            usernameTexts_[i].free();
            SDL_Texture* usernameTex = SDL_CreateTextureFromSurface(screen, usernameSurf);
            if (usernameTex) {
                usernameTexts_[i].setObj(usernameTex);
                int textW, textH;
                SDL_QueryTexture(usernameTex, nullptr, nullptr, &textW, &textH);
                usernameTexts_[i].setRect(70, yPos, textW, textH);
            }
            SDL_FreeSurface(usernameSurf);
        }
        
        // Name (aligned with Họ tên header: x=280, width expanded by 80px to 380)
        std::string name = user->getHoTen();
        SDL_Surface* nameSurf = TTF_RenderUTF8_Blended(font, name.c_str(), SDL_Color{0, 0, 0, 255});
        if (nameSurf) {
            nameTexts_[i].free();
            SDL_Texture* nameTex = SDL_CreateTextureFromSurface(screen, nameSurf);
            if (nameTex) {
                nameTexts_[i].setObj(nameTex);
                int textW, textH;
                SDL_QueryTexture(nameTex, nullptr, nullptr, &textW, &textH);
                nameTexts_[i].setRect(280, yPos, textW, textH);
            }
            SDL_FreeSurface(nameSurf);
        }
        
        // Role (moved right by 80px: from x=590 to x=670)
        std::string roleStr = "Unknown";
        if (dynamic_cast<const QuanLy*>(user)) {
            roleStr = "Quản lý";
        } else if (dynamic_cast<const NhanVienBep*>(user)) {
            roleStr = "NV Bếp";
        } else if (dynamic_cast<const ThuNgan*>(user)) {
            roleStr = "Thu ngân";
        } else if (dynamic_cast<const PhucVu*>(user)) {
            roleStr = "Phục vụ";
        }
        
        SDL_Surface* roleSurf = TTF_RenderUTF8_Blended(font, roleStr.c_str(), SDL_Color{0, 0, 0, 255});
        if (roleSurf) {
            roleTexts_[i].free();
            SDL_Texture* roleTex = SDL_CreateTextureFromSurface(screen, roleSurf);
            if (roleTex) {
                roleTexts_[i].setObj(roleTex);
                int textW, textH;
                SDL_QueryTexture(roleTex, nullptr, nullptr, &textW, &textH);
                roleTexts_[i].setRect(670, yPos, textW, textH);  // Moved right by 80px
            }
            SDL_FreeSurface(roleSurf);
        }
        
        // View button (moved right by 80px: from x=850 to x=930)
        viewButtons_[i] = std::make_unique<Button>(
            930, yPos, 70, 40,  // Moved right by 80px
            SDL_Color{76, 175, 80, 255},  // Green
            SDL_Color{56, 142, 60, 255},  // Darker green on hover
            "Xem",
            SDL_Color{255, 255, 255, 255},
            font,
            true
        );
        
        // Delete button (moved right by 80px: from x=940 to x=1020)
        deleteButtons_[i] = std::make_unique<Button>(
            1020, yPos, 40, 40,  // Moved right by 80px
            SDL_Color{244, 67, 54, 255},  // Red
            SDL_Color{198, 40, 40, 255},  // Darker red on hover
            "X",
            SDL_Color{255, 255, 255, 255},
            font,
            true
        );
        
        yPos += 60;
    }
}

void accountManagementTab::handleEvent(SDL_Event& e)
{
    // Handle back button - go back to home tab (index 0)
    if (backButton_ && backButton_->isClicked(e)) {
        targetTabIndex_ = 0; // Go to home tab
        status_ = DONE;
        return;
    }
    
    // Handle pagination arrows FIRST - before everything else to ensure they work
    int totalPages = getTotalPages();
    if (totalPages > 1) {
        // Update hover states first
        if (leftArrow_) leftArrow_->handleEvent(e);
        if (rightArrow_) rightArrow_->handleEvent(e);
        
        // Handle left arrow click (with fallback detection)
        bool leftClicked = false;
        if (leftArrow_) {
            if (leftArrow_->isClicked(e)) {
                leftClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect btnRect = leftArrow_->getRect();
                if (SDL_PointInRect(&p, &btnRect)) {
                    leftClicked = true;
                }
            }
        }
        
        if (leftClicked && currentPage_ > 0) {
            currentPage_--;
            updatePageDisplay();
            return; // Return early to prevent other handlers from processing
        }
        
        // Handle right arrow click (with fallback detection)
        bool rightClicked = false;
        if (rightArrow_) {
            if (rightArrow_->isClicked(e)) {
                rightClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect btnRect = rightArrow_->getRect();
                if (SDL_PointInRect(&p, &btnRect)) {
                    rightClicked = true;
                }
            }
        }
        
        if (rightClicked && currentPage_ < totalPages - 1) {
            currentPage_++;
            updatePageDisplay();
            return; // Return early to prevent other handlers from processing
        }
    }
    
    // Handle search input
    if (searchInput_) {
        std::string textBefore = searchInput_->getText();
        searchInput_->handleEvent(e);
        std::string textAfter = searchInput_->getText();
        
        // Update search results immediately if text changed
        if (textBefore != textAfter) {
            lastSearchText_ = textAfter;
            updateSearchResults();
            currentPage_ = 0; // Reset to first page when searching
            updatePageDisplay();
        }
    }
    
    // Handle create account popup
    if (showCreateAccountPopup_) {
        // Track previous focus state to detect changes
        bool hadFocusedInput = (createUsernameInput_ && createUsernameInput_->isFocused()) ||
                               (createPasswordInput_ && createPasswordInput_->isFocused()) ||
                               (createHoTenInput_ && createHoTenInput_->isFocused()) ||
                               (createSDTInput_ && createSDTInput_->isFocused()) ||
                               (createGioiTinhInput_ && createGioiTinhInput_->isFocused());
        
        // Handle click events first to set focus correctly - only one input can be focused at a time
        if (e.type == SDL_MOUSEBUTTONDOWN) {
            SDL_Point p{e.button.x, e.button.y};
            
            // Check all inputs and set focus accordingly - only one can be focused
            bool usernameFocused = false;
            bool passwordFocused = false;
            bool hoTenFocused = false;
            bool sdtFocused = false;
            bool gioiTinhFocused = false;
            
            if (createUsernameInput_) {
                SDL_Rect rect = createUsernameInput_->getRect();
                usernameFocused = SDL_PointInRect(&p, &rect);
            }
            if (createPasswordInput_) {
                SDL_Rect rect = createPasswordInput_->getRect();
                passwordFocused = SDL_PointInRect(&p, &rect);
            }
            if (createHoTenInput_) {
                SDL_Rect rect = createHoTenInput_->getRect();
                hoTenFocused = SDL_PointInRect(&p, &rect);
            }
            if (createSDTInput_) {
                SDL_Rect rect = createSDTInput_->getRect();
                sdtFocused = SDL_PointInRect(&p, &rect);
            }
            if (createGioiTinhInput_) {
                SDL_Rect rect = createGioiTinhInput_->getRect();
                gioiTinhFocused = SDL_PointInRect(&p, &rect);
            }
            
            // Set focus only on the clicked input, unfocus all others
            if (createUsernameInput_) createUsernameInput_->setFocus(usernameFocused);
            if (createPasswordInput_) createPasswordInput_->setFocus(passwordFocused);
            if (createHoTenInput_) createHoTenInput_->setFocus(hoTenFocused);
            if (createSDTInput_) createSDTInput_->setFocus(sdtFocused);
            if (createGioiTinhInput_) createGioiTinhInput_->setFocus(gioiTinhFocused);
            
            // Manage SDL text input based on focus state
            bool hasFocusedInput = usernameFocused || passwordFocused || hoTenFocused || sdtFocused || gioiTinhFocused;
            if (hasFocusedInput) {
                SDL_StartTextInput();
            } else {
                SDL_StopTextInput();
            }
        }
        
        // Handle events only for the focused input
        if (createUsernameInput_ && createUsernameInput_->isFocused()) {
            createUsernameInput_->handleEvent(e);
        }
        if (createPasswordInput_ && createPasswordInput_->isFocused()) {
            createPasswordInput_->handleEvent(e);
        }
        if (createHoTenInput_ && createHoTenInput_->isFocused()) {
            createHoTenInput_->handleEvent(e);
        }
        if (createSDTInput_ && createSDTInput_->isFocused()) {
            createSDTInput_->handleEvent(e);
        }
        if (createGioiTinhInput_ && createGioiTinhInput_->isFocused()) {
            createGioiTinhInput_->handleEvent(e);
        }
        
        // Ensure SDL text input is active if any input is focused
        // This handles cases where focus might be set programmatically
        bool hasFocusedInput = (createUsernameInput_ && createUsernameInput_->isFocused()) ||
                               (createPasswordInput_ && createPasswordInput_->isFocused()) ||
                               (createHoTenInput_ && createHoTenInput_->isFocused()) ||
                               (createSDTInput_ && createSDTInput_->isFocused()) ||
                               (createGioiTinhInput_ && createGioiTinhInput_->isFocused());
        
        // Only change SDL text input state if it actually changed
        if (hasFocusedInput && !hadFocusedInput) {
            SDL_StartTextInput();
        } else if (!hasFocusedInput && hadFocusedInput) {
            SDL_StopTextInput();
        }
        
        // Update hover states for popup buttons
        if (createRoleCashierButton_) createRoleCashierButton_->handleEvent(e);
        if (createRoleChefButton_) createRoleChefButton_->handleEvent(e);
        if (createRoleManagerButton_) createRoleManagerButton_->handleEvent(e);
        if (createConfirmButton_) createConfirmButton_->handleEvent(e);
        if (createCancelButton_) createCancelButton_->handleEvent(e);
        // Handle role selection buttons first (before inputs to avoid conflicts)
        if (createRoleCashierButton_ && createRoleCashierButton_->isClicked(e)) {
            selectedRole_ = 1;
            // Recreate all role buttons with Cashier selected
            createRoleCashierButton_ = std::make_unique<Button>(
                500, 500, 150, 40,
                SDL_Color{76, 175, 80, 255},
                SDL_Color{56, 142, 60, 255},
                "Thu ngân",
                SDL_Color{255, 255, 255, 255},
                font,
                true
            );
            createRoleChefButton_ = std::make_unique<Button>(
                660, 500, 150, 40,
                SDL_Color{200, 200, 200, 255},
                SDL_Color{180, 180, 180, 255},
                "NV Bếp",
                SDL_Color{0, 0, 0, 255},
                font,
                true
            );
            createRoleManagerButton_ = std::make_unique<Button>(
                820, 500, 150, 40,
                SDL_Color{200, 200, 200, 255},
                SDL_Color{180, 180, 180, 255},
                "Quản lý",
                SDL_Color{0, 0, 0, 255},
                font,
                true
            );
            return;
        }
        if (createRoleChefButton_ && createRoleChefButton_->isClicked(e)) {
            selectedRole_ = 3;
            // Recreate all role buttons with Chef selected
            createRoleCashierButton_ = std::make_unique<Button>(
                500, 500, 150, 40,
                SDL_Color{200, 200, 200, 255},
                SDL_Color{180, 180, 180, 255},
                "Thu ngân",
                SDL_Color{0, 0, 0, 255},
                font,
                true
            );
            createRoleChefButton_ = std::make_unique<Button>(
                660, 500, 150, 40,
                SDL_Color{76, 175, 80, 255},
                SDL_Color{56, 142, 60, 255},
                "NV Bếp",
                SDL_Color{255, 255, 255, 255},
                font,
                true
            );
            createRoleManagerButton_ = std::make_unique<Button>(
                820, 500, 150, 40,
                SDL_Color{200, 200, 200, 255},
                SDL_Color{180, 180, 180, 255},
                "Quản lý",
                SDL_Color{0, 0, 0, 255},
                font,
                true
            );
            return;
        }
        if (createRoleManagerButton_ && createRoleManagerButton_->isClicked(e)) {
            selectedRole_ = 4;
            // Recreate all role buttons with Manager selected
            createRoleCashierButton_ = std::make_unique<Button>(
                500, 500, 150, 40,
                SDL_Color{200, 200, 200, 255},
                SDL_Color{180, 180, 180, 255},
                "Thu ngân",
                SDL_Color{0, 0, 0, 255},
                font,
                true
            );
            createRoleChefButton_ = std::make_unique<Button>(
                660, 500, 150, 40,
                SDL_Color{200, 200, 200, 255},
                SDL_Color{180, 180, 180, 255},
                "NV Bếp",
                SDL_Color{0, 0, 0, 255},
                font,
                true
            );
            createRoleManagerButton_ = std::make_unique<Button>(
                820, 500, 150, 40,
                SDL_Color{76, 175, 80, 255},
                SDL_Color{56, 142, 60, 255},
                "Quản lý",
                SDL_Color{255, 255, 255, 255},
                font,
                true
            );
            return;
        }
        
        // Handle confirm button (with fallback click detection)
        bool confirmClicked = false;
        if (createConfirmButton_) {
            if (createConfirmButton_->isClicked(e)) {
                confirmClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = createConfirmButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    confirmClicked = true;
                }
            }
        }
        
        if (confirmClicked) {
            if (authService_ && createUsernameInput_ && createPasswordInput_ && 
                createHoTenInput_ && createSDTInput_ && createGioiTinhInput_) {
                
                std::string username = createUsernameInput_->getText();
                std::string password = createPasswordInput_->getText();
                std::string hoTen = createHoTenInput_->getText();
                std::string sdt = createSDTInput_->getText();
                std::string gioiTinh = createGioiTinhInput_->getText();
                
                if (!username.empty() && !password.empty() && !hoTen.empty()) {
                    std::unique_ptr<User> newUser;
                    if (selectedRole_ == 1) {
                        newUser = std::make_unique<ThuNgan>(username, password, hoTen, sdt, gioiTinh, "Ca mac dinh", 7000000);
                    } else if (selectedRole_ == 2) {
                        newUser = std::make_unique<PhucVu>(username, password, hoTen, sdt, gioiTinh, "Ca mac dinh", 7000000);
                    } else if (selectedRole_ == 3) {
                        newUser = std::make_unique<NhanVienBep>(username, password, hoTen, sdt, gioiTinh, "Bep Chinh", 9000000);
                    } else if (selectedRole_ == 4) {
                        newUser = std::make_unique<QuanLy>(username, password, hoTen, sdt, gioiTinh, "Ca mac dinh", 12000000);
                    }
                    
                    if (newUser && authService_->registerUser(std::move(newUser))) {
                        std::cout << "[accountManagementTab] Account created successfully" << std::endl;
                        // Save to file if UserRepo is available
                        if (userRepo_) {
                            if (userRepo_->save()) {
                                std::cout << "[accountManagementTab] Saved users to file" << std::endl;
                            } else {
                                std::cerr << "[accountManagementTab] Failed to save users to file" << std::endl;
                            }
                        }
                        clearCreateAccountInputs();
                        showCreateAccountPopup_ = false;
                        updateUserList();
                    } else {
                        std::cerr << "[accountManagementTab] Failed to create account (username may already exist)" << std::endl;
                    }
                }
            }
        }
        
        // Handle cancel button (with fallback click detection)
        bool cancelClicked = false;
        if (createCancelButton_) {
            if (createCancelButton_->isClicked(e)) {
                cancelClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = createCancelButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    cancelClicked = true;
                }
            }
        }
        
        if (cancelClicked) {
            clearCreateAccountInputs();
            showCreateAccountPopup_ = false;
        }
        
        // Close popup if clicking outside (but not on buttons)
        if (e.type == SDL_MOUSEBUTTONDOWN) {
            SDL_Point p{e.button.x, e.button.y};
            SDL_Rect popupRect{300, 100, 680, 580};
            // Check if click is outside popup and not on any button
            bool clickedOnButton = false;
            if (createConfirmButton_) {
                SDL_Rect btnRect = createConfirmButton_->getRect();
                if (SDL_PointInRect(&p, &btnRect)) clickedOnButton = true;
            }
            if (createCancelButton_) {
                SDL_Rect btnRect = createCancelButton_->getRect();
                if (SDL_PointInRect(&p, &btnRect)) clickedOnButton = true;
            }
            if (createRoleCashierButton_) {
                SDL_Rect btnRect = createRoleCashierButton_->getRect();
                if (SDL_PointInRect(&p, &btnRect)) clickedOnButton = true;
            }
            if (createRoleChefButton_) {
                SDL_Rect btnRect = createRoleChefButton_->getRect();
                if (SDL_PointInRect(&p, &btnRect)) clickedOnButton = true;
            }
            if (createRoleManagerButton_) {
                SDL_Rect btnRect = createRoleManagerButton_->getRect();
                if (SDL_PointInRect(&p, &btnRect)) clickedOnButton = true;
            }
            if (!SDL_PointInRect(&p, &popupRect) && !clickedOnButton) {
                showCreateAccountPopup_ = false;
                clearCreateAccountInputs();
            }
        }
        
        return;
    }
    
    // Handle view account popup
    if (showViewAccountPopup_) {
        // Update hover states for popup buttons first
        if (viewEditButton_) viewEditButton_->handleEvent(e);
        if (viewSaveButton_) viewSaveButton_->handleEvent(e);
        if (viewCancelButton_) viewCancelButton_->handleEvent(e);
        if (viewCloseButton_) viewCloseButton_->handleEvent(e);
        
        // Handle edit button ("...") with fallback click detection
        bool editButtonClicked = false;
        if (viewEditButton_ && !editMode_) {
            if (viewEditButton_->isClicked(e)) {
                editButtonClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = viewEditButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    editButtonClicked = true;
                }
            }
        }
        
        if (editButtonClicked) {
            editMode_ = true;
            // Don't set focus automatically - let user click on the field they want to edit
            if (viewUsernameInput_) viewUsernameInput_->setFocus(false);
            if (viewPasswordInput_) viewPasswordInput_->setFocus(false);
            if (viewHoTenInput_) viewHoTenInput_->setFocus(false);
            if (viewSDTInput_) viewSDTInput_->setFocus(false);
            if (viewGioiTinhInput_) viewGioiTinhInput_->setFocus(false);
        }
        
        // Track previous focus state to detect changes
        bool hadFocusedInput = false;
        if (editMode_) {
            hadFocusedInput = (viewUsernameInput_ && viewUsernameInput_->isFocused()) ||
                             (viewPasswordInput_ && viewPasswordInput_->isFocused()) ||
                             (viewHoTenInput_ && viewHoTenInput_->isFocused()) ||
                             (viewSDTInput_ && viewSDTInput_->isFocused()) ||
                             (viewGioiTinhInput_ && viewGioiTinhInput_->isFocused());
        }
        
        // Handle click events to set focus - only one input can be focused at a time
        if (editMode_ && e.type == SDL_MOUSEBUTTONDOWN) {
            SDL_Point p{e.button.x, e.button.y};
            
            // Check all inputs and set focus accordingly - only one can be focused
            bool usernameFocused = false;
            bool passwordFocused = false;
            bool hoTenFocused = false;
            bool sdtFocused = false;
            bool gioiTinhFocused = false;
            
            if (viewUsernameInput_) {
                SDL_Rect rect = viewUsernameInput_->getRect();
                usernameFocused = SDL_PointInRect(&p, &rect);
            }
            if (viewPasswordInput_) {
                SDL_Rect rect = viewPasswordInput_->getRect();
                passwordFocused = SDL_PointInRect(&p, &rect);
            }
            if (viewHoTenInput_) {
                SDL_Rect rect = viewHoTenInput_->getRect();
                hoTenFocused = SDL_PointInRect(&p, &rect);
            }
            if (viewSDTInput_) {
                SDL_Rect rect = viewSDTInput_->getRect();
                sdtFocused = SDL_PointInRect(&p, &rect);
            }
            if (viewGioiTinhInput_) {
                SDL_Rect rect = viewGioiTinhInput_->getRect();
                gioiTinhFocused = SDL_PointInRect(&p, &rect);
            }
            
            // Set focus only on the clicked input, unfocus all others
            if (viewUsernameInput_) viewUsernameInput_->setFocus(usernameFocused);
            if (viewPasswordInput_) viewPasswordInput_->setFocus(passwordFocused);
            if (viewHoTenInput_) viewHoTenInput_->setFocus(hoTenFocused);
            if (viewSDTInput_) viewSDTInput_->setFocus(sdtFocused);
            if (viewGioiTinhInput_) viewGioiTinhInput_->setFocus(gioiTinhFocused);
            
            // Manage SDL text input based on focus state
            bool hasFocusedInput = usernameFocused || passwordFocused || hoTenFocused || sdtFocused || gioiTinhFocused;
            if (hasFocusedInput) {
                SDL_StartTextInput();
            } else {
                SDL_StopTextInput();
            }
        }
        
        // Handle input events (only when in edit mode and input is focused)
        if (editMode_) {
            if (viewUsernameInput_ && viewUsernameInput_->isFocused()) {
                viewUsernameInput_->handleEvent(e);
            }
            if (viewPasswordInput_ && viewPasswordInput_->isFocused()) {
                viewPasswordInput_->handleEvent(e);
            }
            if (viewHoTenInput_ && viewHoTenInput_->isFocused()) {
                viewHoTenInput_->handleEvent(e);
            }
            if (viewSDTInput_ && viewSDTInput_->isFocused()) {
                viewSDTInput_->handleEvent(e);
            }
            if (viewGioiTinhInput_ && viewGioiTinhInput_->isFocused()) {
                viewGioiTinhInput_->handleEvent(e);
            }
        }
        
        // Ensure SDL text input is active if any input is focused (in edit mode)
        // This handles cases where focus might be set programmatically
        bool hasFocusedInput = false;
        if (editMode_) {
            hasFocusedInput = (viewUsernameInput_ && viewUsernameInput_->isFocused()) ||
                             (viewPasswordInput_ && viewPasswordInput_->isFocused()) ||
                             (viewHoTenInput_ && viewHoTenInput_->isFocused()) ||
                             (viewSDTInput_ && viewSDTInput_->isFocused()) ||
                             (viewGioiTinhInput_ && viewGioiTinhInput_->isFocused());
        }
        
        // Only change SDL text input state if it actually changed
        if (hasFocusedInput && !hadFocusedInput) {
            SDL_StartTextInput();
        } else if (!hasFocusedInput && hadFocusedInput) {
            SDL_StopTextInput();
        }
        
        // Handle save button (with fallback click detection)
        bool saveButtonClicked = false;
        if (viewSaveButton_ && currentViewingUser_ && editMode_) {
            if (viewSaveButton_->isClicked(e)) {
                saveButtonClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = viewSaveButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    saveButtonClicked = true;
                }
            }
        }
        
        if (saveButtonClicked) {
            // Note: User class doesn't have setters that work with const User*
            // This would require modifying the User class or using non-const pointer
            // For now, we'll just close the popup
            std::cout << "[accountManagementTab] Save functionality requires User class modification" << std::endl;
            editMode_ = false;
            showViewAccountPopup_ = false;
            currentViewingUser_ = nullptr;
            clearViewAccountInputs();
            return;
        }
        
        // Handle cancel button (with fallback click detection)
        bool cancelButtonClicked = false;
        if (viewCancelButton_) {
            if (viewCancelButton_->isClicked(e)) {
                cancelButtonClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = viewCancelButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    cancelButtonClicked = true;
                }
            }
        }
        
        if (cancelButtonClicked) {
            editMode_ = false;
            if (currentViewingUser_) {
                // Reload user data
                viewUsernameInput_->setText(currentViewingUser_->getUsername());
                viewPasswordInput_->setText(currentViewingUser_->getPassword());
                viewHoTenInput_->setText(currentViewingUser_->getHoTen());
                viewSDTInput_->setText(currentViewingUser_->getSDT());
                viewGioiTinhInput_->setText(currentViewingUser_->getGioiTinh());
            }
            return;
        }
        
        // Handle close button with fallback click detection
        bool closeButtonClicked = false;
        if (viewCloseButton_) {
            viewCloseButton_->handleEvent(e);  // Update hover state
            if (viewCloseButton_->isClicked(e)) {
                closeButtonClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = viewCloseButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    closeButtonClicked = true;
                }
            }
        }
        
        if (closeButtonClicked) {
            editMode_ = false;
            showViewAccountPopup_ = false;
            currentViewingUser_ = nullptr;
            clearViewAccountInputs();
        }
        
        // Close popup if clicking outside
        if (e.type == SDL_MOUSEBUTTONDOWN) {
            SDL_Point p{e.button.x, e.button.y};
            SDL_Rect popupRect{300, 100, 680, 580};
            if (!SDL_PointInRect(&p, &popupRect)) {
                editMode_ = false;
                showViewAccountPopup_ = false;
                currentViewingUser_ = nullptr;
                clearViewAccountInputs();
            }
        }
        
        return;
    }
    
    // Handle create account button
    if (createAccountButton_ && createAccountButton_->isClicked(e)) {
        showCreateAccountPopup_ = true;
        clearCreateAccountInputs();
        // Set focus to first input when popup opens
        if (createUsernameInput_) createUsernameInput_->setFocus(true);
        return;
    }
    
    // Handle view buttons and delete buttons for each user
    for (size_t i = 0; i < viewButtons_.size(); i++) {
        // Handle view button (with fallback click detection)
        bool viewButtonClicked = false;
        if (viewButtons_[i]) {
            if (viewButtons_[i]->isClicked(e)) {
                viewButtonClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                // Fallback: check if click is within button rect
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = viewButtons_[i]->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    viewButtonClicked = true;
                }
            }
        }
        
        if (viewButtonClicked) {
            int userIdx = currentPage_ * itemsPerPage_ + (int)i;
            if (userIdx >= 0 && userIdx < (int)filteredUsers_.size()) {
                currentViewingUser_ = filteredUsers_[userIdx];
                showViewAccountPopup_ = true;
                editMode_ = false;
                
                // Load user data into inputs
                if (viewUsernameInput_) viewUsernameInput_->setText(currentViewingUser_->getUsername());
                if (viewPasswordInput_) viewPasswordInput_->setText(currentViewingUser_->getPassword());
                if (viewHoTenInput_) viewHoTenInput_->setText(currentViewingUser_->getHoTen());
                if (viewSDTInput_) viewSDTInput_->setText(currentViewingUser_->getSDT());
                if (viewGioiTinhInput_) viewGioiTinhInput_->setText(currentViewingUser_->getGioiTinh());
                
                // Disable inputs in view mode
                if (viewUsernameInput_) viewUsernameInput_->setFocus(false);
                if (viewPasswordInput_) viewPasswordInput_->setFocus(false);
                if (viewHoTenInput_) viewHoTenInput_->setFocus(false);
                if (viewSDTInput_) viewSDTInput_->setFocus(false);
                if (viewGioiTinhInput_) viewGioiTinhInput_->setFocus(false);
            }
            return;
        }
        
        // Handle delete button (with fallback click detection)
        bool deleteButtonClicked = false;
        if (deleteButtons_[i]) {
            if (deleteButtons_[i]->isClicked(e)) {
                deleteButtonClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                // Fallback: check if click is within button rect
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = deleteButtons_[i]->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    deleteButtonClicked = true;
                }
            }
        }
        
        if (deleteButtonClicked) {
            int userIdx = currentPage_ * itemsPerPage_ + (int)i;
            if (userIdx >= 0 && userIdx < (int)filteredUsers_.size() && authService_) {
                const User* userToDelete = filteredUsers_[userIdx];
                if (userToDelete) {
                    std::string username = userToDelete->getUsername();
                    if (authService_->deleteUser(username)) {
                        std::cout << "[accountManagementTab] User deleted: " << username << std::endl;
                        updateUserList();
                    } else {
                        std::cerr << "[accountManagementTab] Failed to delete user: " << username << std::endl;
                    }
                }
            }
            return;
        }
    }
    
    // Update button hover states (only if not already handled above)
    if (backButton_) backButton_->handleEvent(e);
    if (createAccountButton_) createAccountButton_->handleEvent(e);
    if (leftArrow_) leftArrow_->handleEvent(e);
    if (rightArrow_) rightArrow_->handleEvent(e);
    for (size_t i = 0; i < viewButtons_.size(); i++) {
        if (viewButtons_[i]) viewButtons_[i]->handleEvent(e);
        if (deleteButtons_[i]) deleteButtons_[i]->handleEvent(e);
    }
}

void accountManagementTab::render(SDL_Renderer* des_, const SDL_Rect* clip)
{
    if (!des_) return;
    
    // Render background
    bG_.render(des_, clip);
    
    // Render back button
    if (backButton_) backButton_->render(des_, clip);
    
    // Render create account button (green plus button)
    if (createAccountButton_) createAccountButton_->render(des_, clip);
    
    // Render search input background (white background with border)
    if (searchInput_) {
        SDL_Rect searchBgRect = {310, 100, 800, 50};
        SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);  // White background
        SDL_RenderFillRect(des_, &searchBgRect);
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
        SDL_RenderDrawRect(des_, &searchBgRect);
        searchInput_->render(des_);
    }
    
    // Render title (centered)
    if (font) {
        SDL_Surface* titleSurf = TTF_RenderUTF8_Blended(font, "QUẢN LÝ TÀI KHOẢN", SDL_Color{0, 0, 0, 255});
        if (titleSurf) {
            SDL_Texture* titleTex = SDL_CreateTextureFromSurface(des_, titleSurf);
            if (titleTex) {
                int textW, textH;
                SDL_QueryTexture(titleTex, nullptr, nullptr, &textW, &textH);
                SDL_Rect titleRect = {640 - textW/2, 50, textW, textH};  // Centered
                SDL_RenderCopy(des_, titleTex, nullptr, &titleRect);
                SDL_DestroyTexture(titleTex);
            }
            SDL_FreeSurface(titleSurf);
        }
    }
    
    // Render red background panel for the table (single layer, no duplicate)
    SDL_Rect tableBgRect = {60, 210, 1100, 400};  // Table background
    SDL_SetRenderDrawColor(des_, 255, 90, 90, 255);  // Red background (255, 90, 90)
    SDL_RenderFillRect(des_, &tableBgRect);
    
    // Render border/frame for the information panel
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
    SDL_RenderDrawRect(des_, &tableBgRect);
    
    // Render column headers with light orange background (moved down)
    if (font) {
        // Header 1: Tài khoản
        SDL_Rect header1Rect = {70, 220, 200, 30};
        SDL_SetRenderDrawColor(des_, 255, 200, 150, 255);  // Light orange
        SDL_RenderFillRect(des_, &header1Rect);
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
        SDL_RenderDrawRect(des_, &header1Rect);
        
        SDL_Surface* header1 = TTF_RenderUTF8_Blended(font, "Tài khoản", SDL_Color{0, 0, 0, 255});
        if (header1) {
            SDL_Texture* tex1 = SDL_CreateTextureFromSurface(des_, header1);
            if (tex1) {
                int w, h;
                SDL_QueryTexture(tex1, nullptr, nullptr, &w, &h);
                SDL_Rect r = {70 + (200 - w)/2, 220 + (30 - h)/2, w, h};  // Centered in header
                SDL_RenderCopy(des_, tex1, nullptr, &r);
                SDL_DestroyTexture(tex1);
            }
            SDL_FreeSurface(header1);
        }
        
        // Header 2: Họ tên (expanded by 80px: width from 300 to 380)
        SDL_Rect header2Rect = {280, 220, 380, 30};  // Expanded width by 80px
        SDL_SetRenderDrawColor(des_, 255, 200, 150, 255);  // Light orange
        SDL_RenderFillRect(des_, &header2Rect);
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
        SDL_RenderDrawRect(des_, &header2Rect);
        
        SDL_Surface* header2 = TTF_RenderUTF8_Blended(font, "Họ tên", SDL_Color{0, 0, 0, 255});
        if (header2) {
            SDL_Texture* tex2 = SDL_CreateTextureFromSurface(des_, header2);
            if (tex2) {
                int w, h;
                SDL_QueryTexture(tex2, nullptr, nullptr, &w, &h);
                SDL_Rect r = {280 + (380 - w)/2, 220 + (30 - h)/2, w, h};  // Centered in expanded header
                SDL_RenderCopy(des_, tex2, nullptr, &r);
                SDL_DestroyTexture(tex2);
            }
            SDL_FreeSurface(header2);
        }
        
        // Header 3: Vai trò (moved right by 80px: from x=590 to x=670)
        SDL_Rect header3Rect = {670, 220, 200, 30};  // Moved right by 80px
        SDL_SetRenderDrawColor(des_, 255, 200, 150, 255);  // Light orange
        SDL_RenderFillRect(des_, &header3Rect);
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
        SDL_RenderDrawRect(des_, &header3Rect);
        
        SDL_Surface* header3 = TTF_RenderUTF8_Blended(font, "Vai trò", SDL_Color{0, 0, 0, 255});
        if (header3) {
            SDL_Texture* tex3 = SDL_CreateTextureFromSurface(des_, header3);
            if (tex3) {
                int w, h;
                SDL_QueryTexture(tex3, nullptr, nullptr, &w, &h);
                SDL_Rect r = {670 + (200 - w)/2, 220 + (30 - h)/2, w, h};  // Centered in moved header
                SDL_RenderCopy(des_, tex3, nullptr, &r);
                SDL_DestroyTexture(tex3);
            }
            SDL_FreeSurface(header3);
        }
    }
    
    // Render user list
    for (int i = 0; i < itemsPerPage_; i++) {
        if (usernameTexts_[i].getObj()) usernameTexts_[i].render(des_, clip);
        if (nameTexts_[i].getObj()) nameTexts_[i].render(des_, clip);
        if (roleTexts_[i].getObj()) roleTexts_[i].render(des_, clip);
        if (viewButtons_[i]) viewButtons_[i]->render(des_, clip);
        if (deleteButtons_[i]) deleteButtons_[i]->render(des_, clip);
    }
    
    // Render popups first (so pagination arrows appear on top)
    if (showCreateAccountPopup_) {
        renderCreateAccountPopup(des_);
    }
    if (showViewAccountPopup_) {
        renderViewAccountPopup(des_);
    }
    
    // Render pagination arrows LAST (so they appear on top of everything, including popups)
    int totalPages = getTotalPages();
    if (totalPages > 1) {
        if (leftArrow_) {
            if (currentPage_ == 0) {
                // Render disabled state
                SDL_SetRenderDrawColor(des_, 50, 50, 50, 255);
                SDL_Rect disabledRect = leftArrow_->getRect();
                SDL_RenderFillRect(des_, &disabledRect);
            } else {
                leftArrow_->render(des_, clip);
            }
        }
        if (rightArrow_) {
            if (currentPage_ >= totalPages - 1) {
                // Render disabled state
                SDL_SetRenderDrawColor(des_, 50, 50, 50, 255);
                SDL_Rect disabledRect = rightArrow_->getRect();
                SDL_RenderFillRect(des_, &disabledRect);
            } else {
                rightArrow_->render(des_, clip);
            }
        }
    }
}

void accountManagementTab::renderCreateAccountPopup(SDL_Renderer* des_)
{
    if (!des_ || !font) return;
    
    // Render semi-transparent overlay
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 128);
    SDL_Rect overlay = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
    SDL_RenderFillRect(des_, &overlay);
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_NONE);
    
    // Render popup box
    SDL_Rect popupRect = {300, 100, 680, 580};
    SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
    SDL_RenderFillRect(des_, &popupRect);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
    SDL_RenderDrawRect(des_, &popupRect);
    
    // Render title
    SDL_Surface* titleSurf = TTF_RenderUTF8_Blended(font, "Tạo tài khoản", SDL_Color{0, 0, 0, 255});
    if (titleSurf) {
        SDL_Texture* titleTex = SDL_CreateTextureFromSurface(des_, titleSurf);
        if (titleTex) {
            int textW, textH;
            SDL_QueryTexture(titleTex, nullptr, nullptr, &textW, &textH);
            SDL_Rect titleRect = {640 - textW/2, 110, textW, textH};
            SDL_RenderCopy(des_, titleTex, nullptr, &titleRect);
            SDL_DestroyTexture(titleTex);
        }
        SDL_FreeSurface(titleSurf);
    }
    
    // Render labels (on the left)
    std::vector<std::pair<std::string, int>> labels = {
        {"Tài khoản:", 200},
        {"Mật khẩu:", 260},
        {"Họ tên:", 320},
        {"SDT:", 380},
        {"Giới tính:", 440},
        {"Vai tro:", 500}
    };
    
    for (const auto& label : labels) {
        SDL_Surface* labelSurf = TTF_RenderUTF8_Blended(font, label.first.c_str(), SDL_Color{0, 0, 0, 255});
        if (labelSurf) {
            SDL_Texture* labelTex = SDL_CreateTextureFromSurface(des_, labelSurf);
            if (labelTex) {
                int textW, textH;
                SDL_QueryTexture(labelTex, nullptr, nullptr, &textW, &textH);
                SDL_Rect labelRect = {320, label.second, textW, textH};
                SDL_RenderCopy(des_, labelTex, nullptr, &labelRect);
                SDL_DestroyTexture(labelTex);
            }
            SDL_FreeSurface(labelSurf);
        }
    }
    
    // Render inputs with borders (on the right, starting at x=500 to avoid overlap with labels)
    // Username input
    if (createUsernameInput_) {
        SDL_Rect inputRect = createUsernameInput_->getRect();
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
        SDL_RenderDrawRect(des_, &inputRect);
        createUsernameInput_->render(des_);
    }
    // Password input
    if (createPasswordInput_) {
        SDL_Rect inputRect = createPasswordInput_->getRect();
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
        SDL_RenderDrawRect(des_, &inputRect);
        createPasswordInput_->render(des_);
    }
    // Ho ten input
    if (createHoTenInput_) {
        SDL_Rect inputRect = createHoTenInput_->getRect();
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
        SDL_RenderDrawRect(des_, &inputRect);
        createHoTenInput_->render(des_);
    }
    // SDT input
    if (createSDTInput_) {
        SDL_Rect inputRect = createSDTInput_->getRect();
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
        SDL_RenderDrawRect(des_, &inputRect);
        createSDTInput_->render(des_);
    }
    // Gioi tinh input
    if (createGioiTinhInput_) {
        SDL_Rect inputRect = createGioiTinhInput_->getRect();
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
        SDL_RenderDrawRect(des_, &inputRect);
        createGioiTinhInput_->render(des_);
    }
    
    // Render role selection buttons (3 separate buttons)
    if (createRoleCashierButton_) createRoleCashierButton_->render(des_);
    if (createRoleChefButton_) createRoleChefButton_->render(des_);
    if (createRoleManagerButton_) createRoleManagerButton_->render(des_);
    
    // Render buttons
    if (createConfirmButton_) createConfirmButton_->render(des_);
    if (createCancelButton_) createCancelButton_->render(des_);
}

void accountManagementTab::renderViewAccountPopup(SDL_Renderer* des_)
{
    if (!des_ || !font || !currentViewingUser_) return;
    
    // Render semi-transparent overlay
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 128);
    SDL_Rect overlay = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
    SDL_RenderFillRect(des_, &overlay);
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_NONE);
    
    // Render popup box
    SDL_Rect popupRect = {300, 100, 680, 580};
    SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
    SDL_RenderFillRect(des_, &popupRect);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
    SDL_RenderDrawRect(des_, &popupRect);
    
    // Render title
    SDL_Surface* titleSurf = TTF_RenderUTF8_Blended(font, "Thông tin tài khoản", SDL_Color{0, 0, 0, 255});
    if (titleSurf) {
        SDL_Texture* titleTex = SDL_CreateTextureFromSurface(des_, titleSurf);
        if (titleTex) {
            int textW, textH;
            SDL_QueryTexture(titleTex, nullptr, nullptr, &textW, &textH);
            SDL_Rect titleRect = {640 - textW/2, 110, textW, textH};
            SDL_RenderCopy(des_, titleTex, nullptr, &titleRect);
            SDL_DestroyTexture(titleTex);
        }
        SDL_FreeSurface(titleSurf);
    }
    
    // Render labels
    std::vector<std::pair<std::string, int>> labels = {
        {"Tài khoản:", 200},
        {"Mật khẩu:", 260},
        {"Họ tên:", 320},
        {"SDT:", 380},
        {"Giới tính:", 440}
    };
    
    for (const auto& label : labels) {
        SDL_Surface* labelSurf = TTF_RenderUTF8_Blended(font, label.first.c_str(), SDL_Color{0, 0, 0, 255});
        if (labelSurf) {
            SDL_Texture* labelTex = SDL_CreateTextureFromSurface(des_, labelSurf);
            if (labelTex) {
                int textW, textH;
                SDL_QueryTexture(labelTex, nullptr, nullptr, &textW, &textH);
                SDL_Rect labelRect = {320, label.second, textW, textH};
                SDL_RenderCopy(des_, labelTex, nullptr, &labelRect);
                SDL_DestroyTexture(labelTex);
            }
            SDL_FreeSurface(labelSurf);
        }
    }
    
    // Render inputs (read-only in view mode, editable in edit mode)
    if (viewUsernameInput_) {
        // Draw input background
        SDL_Rect inputRect = {500, 200, 400, 40};  // Moved right from 400 to 500
        if (editMode_) {
            SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
        } else {
            SDL_SetRenderDrawColor(des_, 240, 240, 240, 255);
        }
        SDL_RenderFillRect(des_, &inputRect);
        SDL_SetRenderDrawColor(des_, 200, 200, 200, 255);
        SDL_RenderDrawRect(des_, &inputRect);
        viewUsernameInput_->render(des_);
    }
    if (viewPasswordInput_) {
        SDL_Rect inputRect = {500, 260, 400, 40};  // Moved right from 400 to 500
        if (editMode_) {
            SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
        } else {
            SDL_SetRenderDrawColor(des_, 240, 240, 240, 255);
        }
        SDL_RenderFillRect(des_, &inputRect);
        SDL_SetRenderDrawColor(des_, 200, 200, 200, 255);
        SDL_RenderDrawRect(des_, &inputRect);
        viewPasswordInput_->render(des_);
    }
    if (viewHoTenInput_) {
        SDL_Rect inputRect = {500, 320, 400, 40};  // Moved right from 400 to 500
        if (editMode_) {
            SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
        } else {
            SDL_SetRenderDrawColor(des_, 240, 240, 240, 255);
        }
        SDL_RenderFillRect(des_, &inputRect);
        SDL_SetRenderDrawColor(des_, 200, 200, 200, 255);
        SDL_RenderDrawRect(des_, &inputRect);
        viewHoTenInput_->render(des_);
    }
    if (viewSDTInput_) {
        SDL_Rect inputRect = {500, 380, 400, 40};  // Moved right from 400 to 500
        if (editMode_) {
            SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
        } else {
            SDL_SetRenderDrawColor(des_, 240, 240, 240, 255);
        }
        SDL_RenderFillRect(des_, &inputRect);
        SDL_SetRenderDrawColor(des_, 200, 200, 200, 255);
        SDL_RenderDrawRect(des_, &inputRect);
        viewSDTInput_->render(des_);
    }
    if (viewGioiTinhInput_) {
        SDL_Rect inputRect = {500, 440, 400, 40};  // Moved right from 400 to 500
        if (editMode_) {
            SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
        } else {
            SDL_SetRenderDrawColor(des_, 240, 240, 240, 255);
        }
        SDL_RenderFillRect(des_, &inputRect);
        SDL_SetRenderDrawColor(des_, 200, 200, 200, 255);
        SDL_RenderDrawRect(des_, &inputRect);
        viewGioiTinhInput_->render(des_);
    }
    
    // Render edit button ("...")
    if (viewEditButton_ && !editMode_) {
        viewEditButton_->render(des_);
    }
    
    // Render save/cancel buttons in edit mode
    if (editMode_) {
        if (viewSaveButton_) viewSaveButton_->render(des_);
        if (viewCancelButton_) viewCancelButton_->render(des_);
    }
    
    // Render close button
    if (viewCloseButton_) viewCloseButton_->render(des_);
}

// Menu Management Tab implementation
menuManagementTab::menuManagementTab(MenuService* menuService, Repo::MenuRepo* menuRepo)
    : menuService_(menuService), menuRepo_(menuRepo), currentPage_(0), itemsPerPage_(5),
      showCreateMenuPopup_(false), showEditMenuPopup_(false), editMode_(false),
      currentEditingMenuId_(-1), lastSearchText_("")
{
    if (screen == nullptr) {
        std::cerr << "[menuManagementTab] WARNING: screen (renderer) is nullptr!" << std::endl;
        return;
    }
    
    if (!bG_.loadImg("assets/img/BG.png", screen)) {
        std::cerr << "[menuManagementTab] Failed to load background: assets/img/BG.png" << std::endl;
    }
    
    // Back button (red background with "<-" text, top-left)
    backButton_ = std::make_unique<Button>(
        20, 20, 60, 60,
        SDL_Color{183, 28, 28, 255},  // Red background
        SDL_Color{154, 21, 21, 255},  // Darker red on hover
        "<-",
        SDL_Color{255, 255, 255, 255},  // White text
        font,
        true
    );
    
    // Add menu button (green plus button, to the left of search bar)
    addMenuButton_ = std::make_unique<Button>(
        240, 100, 60, 60,
        SDL_Color{76, 175, 80, 255},  // Green
        SDL_Color{56, 142, 60, 255},  // Darker green on hover
        "+",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Search input (white, next to add button)
    searchInput_ = std::make_unique<TextInput>(
        310, 100, 800, 50,
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Tìm kiếm món ăn...",
        false
    );
    
    // Pagination arrows (centered at bottom)
    leftArrow_ = std::make_unique<Button>(
        600, 600, 50, 50,
        SDL_Color{150, 150, 150, 255},
        SDL_Color{120, 120, 120, 255},
        "<",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    rightArrow_ = std::make_unique<Button>(
        650, 600, 50, 50,
        SDL_Color{150, 150, 150, 255},
        SDL_Color{120, 120, 120, 255},
        ">",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize text arrays and buttons
    menuNameTexts_.resize(itemsPerPage_);
    menuPriceTexts_.resize(itemsPerPage_);
    editButtons_.resize(itemsPerPage_);
    deleteButtons_.resize(itemsPerPage_);
    
    // Initialize edit and delete buttons for each menu item
    for (int i = 0; i < itemsPerPage_; i++) {
        int yPos = 260 + i * 60;  // Starting at y=260, 60px spacing
        
        // Edit button (...)
        editButtons_[i] = std::make_unique<Button>(
            900, yPos, 50, 40,
            SDL_Color{200, 200, 200, 255},
            SDL_Color{180, 180, 180, 255},
            "...",
            SDL_Color{0, 0, 0, 255},
            font,
            true
        );
        
        // Delete button (X)
        deleteButtons_[i] = std::make_unique<Button>(
            960, yPos, 50, 40,
            SDL_Color{244, 67, 54, 255},
            SDL_Color{198, 40, 40, 255},
            "X",
            SDL_Color{255, 255, 255, 255},
            font,
            true
        );
    }
    
    // Create menu popup inputs
    createNameInput_ = std::make_unique<TextInput>(
        500, 200, 400, 40,
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Ten mon",
        false
    );
    createPriceInput_ = std::make_unique<TextInput>(
        500, 260, 400, 40,
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Gia",
        false
    );
    // Set price input to numeric mode to only accept numbers
    if (createPriceInput_) {
        createPriceInput_->setNumericMode(true);
    }
    createMoTaInput_ = std::make_unique<TextInput>(
        500, 320, 400, 100,
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Mo ta",
        false
    );
    
    createConfirmButton_ = std::make_unique<Button>(
        450, 450, 150, 40,
        SDL_Color{76, 175, 80, 255},
        SDL_Color{56, 142, 60, 255},
        "Xác nhận",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    createCancelButton_ = std::make_unique<Button>(
        650, 450, 100, 40,
        SDL_Color{244, 67, 54, 255},
        SDL_Color{198, 40, 40, 255},
        "Hủy",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Edit menu popup inputs
    editNameInput_ = std::make_unique<TextInput>(
        500, 200, 400, 40,
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Ten mon",
        false
    );
    editPriceInput_ = std::make_unique<TextInput>(
        500, 260, 400, 40,
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Gia",
        false
    );
    // Set edit price input to numeric mode to only accept numbers
    if (editPriceInput_) {
        editPriceInput_->setNumericMode(true);
    }
    editMoTaInput_ = std::make_unique<TextInput>(
        500, 320, 400, 100,
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Mo ta",
        false
    );
    
    editEditButton_ = std::make_unique<Button>(
        850, 200, 40, 40,
        SDL_Color{200, 200, 200, 255},
        SDL_Color{180, 180, 180, 255},
        "...",
        SDL_Color{0, 0, 0, 255},
        font,
        true
    );
    
    editSaveButton_ = std::make_unique<Button>(
        450, 450, 100, 40,
        SDL_Color{76, 175, 80, 255},
        SDL_Color{56, 142, 60, 255},
        "Lưu",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    editCancelButton_ = std::make_unique<Button>(
        650, 450, 100, 40,
        SDL_Color{244, 67, 54, 255},
        SDL_Color{198, 40, 40, 255},
        "Hủy",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    editCloseButton_ = std::make_unique<Button>(
        550, 500, 100, 40,
        SDL_Color{150, 150, 150, 255},
        SDL_Color{120, 120, 120, 255},
        "Đóng",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize menu list
    if (menuService_) {
        allMenuItems_ = menuService_->getDanhSachMon();
    }
    updateSearchResults();
    updatePageDisplay();
}

menuManagementTab::~menuManagementTab() = default;

void menuManagementTab::update()
{
    if (!menuService_) return;
    
    // Update menu list if needed
    std::vector<Mon> currentMenu = menuService_->getDanhSachMon();
    if (currentMenu.size() != allMenuItems_.size()) {
        allMenuItems_ = currentMenu;
        updateSearchResults();
        updatePageDisplay();
    }
}

void menuManagementTab::reset()
{
    status_ = DOING;
    showCreateMenuPopup_ = false;
    showEditMenuPopup_ = false;
    editMode_ = false;
    currentEditingMenuId_ = -1;
    currentPage_ = 0;
    lastSearchText_ = "";
    if (searchInput_) {
        searchInput_->setText("");
    }
    clearCreateMenuInputs();
    clearEditMenuInputs();
    if (menuService_) {
        allMenuItems_ = menuService_->getDanhSachMon();
    }
    updateSearchResults();
    updatePageDisplay();
}

int menuManagementTab::getTotalPages() const
{
    if (itemsPerPage_ <= 0) return 1;
    return (filteredMenuItems_.size() + itemsPerPage_ - 1) / itemsPerPage_;
}

void menuManagementTab::updateSearchResults()
{
    if (!menuService_) {
        filteredMenuItems_.clear();
        return;
    }
    
    std::string searchText = "";
    if (searchInput_) {
        searchText = searchInput_->getText();
    }
    
    filteredMenuItems_.clear();
    
    // If search text is empty, show all menu items
    if (searchText.empty()) {
        filteredMenuItems_ = allMenuItems_;
        return;
    }
    
    // Convert search text to lowercase for case-insensitive search
    std::string searchLower = searchText;
    std::transform(searchLower.begin(), searchLower.end(), searchLower.begin(), ::tolower);
    
    // Filter menu items by name
    for (const auto& mon : allMenuItems_) {
        std::string nameLower = mon.tenMon;
        std::transform(nameLower.begin(), nameLower.end(), nameLower.begin(), ::tolower);
        
        if (nameLower.find(searchLower) != std::string::npos) {
            filteredMenuItems_.push_back(mon);
        }
    }
}

void menuManagementTab::updatePageDisplay()
{
    if (!menuService_ || !font) return;
    
    int startIdx = currentPage_ * itemsPerPage_;
    int totalPages = getTotalPages();
    
    // Clear previous text objects
    for (int i = 0; i < itemsPerPage_; i++) {
        menuNameTexts_[i].free();
        menuPriceTexts_[i].free();
    }
    
    // Display menu items for current page
    for (int i = 0; i < itemsPerPage_; i++) {
        int itemIdx = startIdx + i;
        if (itemIdx >= (int)filteredMenuItems_.size()) break;
        
        const Mon& mon = filteredMenuItems_[itemIdx];
        int yPos = 260 + i * 60;
        
        // Render menu name
        std::string nameText = mon.tenMon;
        SDL_Surface* nameSurf = TTF_RenderUTF8_Blended(font, nameText.c_str(), SDL_Color{0, 0, 0, 255});
        if (nameSurf) {
            SDL_Texture* nameTex = SDL_CreateTextureFromSurface(screen, nameSurf);
            if (nameTex) {
                menuNameTexts_[i].setObj(nameTex);
                menuNameTexts_[i].setRect(300, yPos, nameSurf->w, nameSurf->h);
            }
            SDL_FreeSurface(nameSurf);
        }
        
        // Render menu price (di chuyển sang phải từ x=600 lên x=700)
        std::ostringstream priceStream;
        priceStream << std::fixed << std::setprecision(0) << mon.gia << " VND";
        std::string priceText = priceStream.str();
        SDL_Surface* priceSurf = TTF_RenderUTF8_Blended(font, priceText.c_str(), SDL_Color{0, 0, 0, 255});
        if (priceSurf) {
            SDL_Texture* priceTex = SDL_CreateTextureFromSurface(screen, priceSurf);
            if (priceTex) {
                menuPriceTexts_[i].setObj(priceTex);
                menuPriceTexts_[i].setRect(700, yPos, priceSurf->w, priceSurf->h);
            }
            SDL_FreeSurface(priceSurf);
        }
    }
}

void menuManagementTab::clearCreateMenuInputs()
{
    if (createNameInput_) createNameInput_->setText("");
    if (createPriceInput_) createPriceInput_->setText("");
    if (createMoTaInput_) createMoTaInput_->setText("");
}

void menuManagementTab::clearEditMenuInputs()
{
    if (editNameInput_) editNameInput_->setText("");
    if (editPriceInput_) editPriceInput_->setText("");
    if (editMoTaInput_) editMoTaInput_->setText("");
}

void menuManagementTab::handleEvent(SDL_Event& e)
{
    // Handle back button - go back to home tab (index 0)
    if (backButton_ && backButton_->isClicked(e)) {
        targetTabIndex_ = 0; // Go to home tab
        status_ = DONE;
        return;
    }
    
    // Handle search input
    if (searchInput_) {
        std::string textBefore = searchInput_->getText();
        searchInput_->handleEvent(e);
        std::string textAfter = searchInput_->getText();
        
        // Update search results immediately if text changed
        if (textBefore != textAfter) {
            lastSearchText_ = textAfter;
            updateSearchResults();
            currentPage_ = 0; // Reset to first page when searching
            updatePageDisplay();
        }
    }
    
    // Handle pagination arrows (same as menuTab)
    int totalPages = getTotalPages();
    if (totalPages > 1) {
        if (leftArrow_ && leftArrow_->isClicked(e)) {
            if (currentPage_ > 0) {
                currentPage_--;
                updatePageDisplay();
            }
        }
        if (rightArrow_ && rightArrow_->isClicked(e)) {
            if (currentPage_ < totalPages - 1) {
                currentPage_++;
                updatePageDisplay();
            }
        }
    }
    
    // Handle create menu popup
    if (showCreateMenuPopup_) {
        // Handle mouse clicks to set focus on inputs
        if (e.type == SDL_MOUSEBUTTONDOWN) {
            SDL_Point p{e.button.x, e.button.y};
            bool clickedOnInput = false;
            
            if (createNameInput_) {
                SDL_Rect inputRect = createNameInput_->getRect();
                if (SDL_PointInRect(&p, &inputRect)) {
                    createNameInput_->setFocus(true);
                    if (createPriceInput_) createPriceInput_->setFocus(false);
                    if (createMoTaInput_) createMoTaInput_->setFocus(false);
                    SDL_StartTextInput();
                    clickedOnInput = true;
                }
            }
            if (createPriceInput_) {
                SDL_Rect inputRect = createPriceInput_->getRect();
                if (SDL_PointInRect(&p, &inputRect)) {
                    createPriceInput_->setFocus(true);
                    if (createNameInput_) createNameInput_->setFocus(false);
                    if (createMoTaInput_) createMoTaInput_->setFocus(false);
                    SDL_StartTextInput();
                    clickedOnInput = true;
                }
            }
            if (createMoTaInput_) {
                SDL_Rect inputRect = createMoTaInput_->getRect();
                if (SDL_PointInRect(&p, &inputRect)) {
                    createMoTaInput_->setFocus(true);
                    if (createNameInput_) createNameInput_->setFocus(false);
                    if (createPriceInput_) createPriceInput_->setFocus(false);
                    SDL_StartTextInput();
                    clickedOnInput = true;
                }
            }
            
            // If clicked outside all inputs, stop text input
            if (!clickedOnInput) {
                if (createNameInput_) createNameInput_->setFocus(false);
                if (createPriceInput_) createPriceInput_->setFocus(false);
                if (createMoTaInput_) createMoTaInput_->setFocus(false);
            }
        }
        
        // Handle inputs first to ensure they can receive focus
        if (createNameInput_) createNameInput_->handleEvent(e);
        if (createPriceInput_) createPriceInput_->handleEvent(e);
        if (createMoTaInput_) createMoTaInput_->handleEvent(e);
        
        // Update hover states for popup buttons
        if (createConfirmButton_) createConfirmButton_->handleEvent(e);
        if (createCancelButton_) createCancelButton_->handleEvent(e);
        
        // Handle confirm button (with fallback click detection)
        bool confirmClicked = false;
        if (createConfirmButton_) {
            if (createConfirmButton_->isClicked(e)) {
                confirmClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = createConfirmButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    confirmClicked = true;
                }
            }
        }
        
        if (confirmClicked) {
            if (menuService_ && createNameInput_ && createPriceInput_ && createMoTaInput_) {
                std::string tenMon = createNameInput_->getText();
                std::string giaStr = createPriceInput_->getText();
                std::string moTa = createMoTaInput_->getText();
                
                if (!tenMon.empty() && !giaStr.empty()) {
                    try {
                        double gia = std::stod(giaStr);
                        if (menuService_->themMon(tenMon, gia, moTa)) {
                            std::cout << "[menuManagementTab] Menu item created successfully" << std::endl;
                            // Save to file if MenuRepo is available
                            if (menuRepo_) {
                                if (menuRepo_->save()) {
                                    std::cout << "[menuManagementTab] Saved menu to file" << std::endl;
                                } else {
                                    std::cerr << "[menuManagementTab] Failed to save menu to file" << std::endl;
                                }
                            }
                            // Update menu list
                            allMenuItems_ = menuService_->getDanhSachMon();
                            clearCreateMenuInputs();
                            showCreateMenuPopup_ = false;
                            updateSearchResults();
                            updatePageDisplay();
                        } else {
                            std::cerr << "[menuManagementTab] Failed to create menu item" << std::endl;
                        }
                    } catch (const std::exception& ex) {
                        std::cerr << "[menuManagementTab] Invalid price format: " << ex.what() << std::endl;
                    }
                }
            }
        }
        
        // Handle cancel button (with fallback click detection)
        bool cancelClicked = false;
        if (createCancelButton_) {
            if (createCancelButton_->isClicked(e)) {
                cancelClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = createCancelButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    cancelClicked = true;
                }
            }
        }
        
        if (cancelClicked) {
            clearCreateMenuInputs();
            showCreateMenuPopup_ = false;
        }
        
        // Close popup if clicking outside (but not on buttons)
        if (e.type == SDL_MOUSEBUTTONDOWN) {
            SDL_Point p{e.button.x, e.button.y};
            SDL_Rect popupRect{300, 100, 680, 500};
            // Check if click is outside popup and not on any button
            bool clickedOnButton = false;
            if (createConfirmButton_) {
                SDL_Rect btnRect = createConfirmButton_->getRect();
                if (SDL_PointInRect(&p, &btnRect)) clickedOnButton = true;
            }
            if (createCancelButton_) {
                SDL_Rect btnRect = createCancelButton_->getRect();
                if (SDL_PointInRect(&p, &btnRect)) clickedOnButton = true;
            }
            if (!clickedOnButton && !SDL_PointInRect(&p, &popupRect)) {
                showCreateMenuPopup_ = false;
            }
        }
        
        // Don't process other events when popup is open
        return;
    }
    
    // Handle edit menu popup
    if (showEditMenuPopup_) {
        // Handle inputs first to ensure they can receive focus
        if (editNameInput_) editNameInput_->handleEvent(e);
        if (editPriceInput_) editPriceInput_->handleEvent(e);
        if (editMoTaInput_) editMoTaInput_->handleEvent(e);
        
        // Update hover states for popup buttons
        if (editEditButton_) editEditButton_->handleEvent(e);
        if (editSaveButton_) editSaveButton_->handleEvent(e);
        if (editCancelButton_) editCancelButton_->handleEvent(e);
        if (editCloseButton_) editCloseButton_->handleEvent(e);
        
        // Handle edit button ("..." to enable edit mode)
        if (editEditButton_ && !editMode_ && editEditButton_->isClicked(e)) {
            editMode_ = true;
            // Enable editing for inputs
            if (editNameInput_) editNameInput_->setFocus(true);
            return;
        }
        
        // Handle save button (in edit mode)
        if (editMode_) {
            bool saveClicked = false;
            if (editSaveButton_) {
                if (editSaveButton_->isClicked(e)) {
                    saveClicked = true;
                } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                    SDL_Point p{e.button.x, e.button.y};
                    SDL_Rect buttonRect = editSaveButton_->getRect();
                    if (SDL_PointInRect(&p, &buttonRect)) {
                        saveClicked = true;
                    }
                }
            }
            
            if (saveClicked) {
                if (menuService_ && editNameInput_ && editPriceInput_ && editMoTaInput_ && currentEditingMenuId_ >= 0) {
                    std::string tenMon = editNameInput_->getText();
                    std::string giaStr = editPriceInput_->getText();
                    std::string moTa = editMoTaInput_->getText();
                    
                    if (!tenMon.empty() && !giaStr.empty()) {
                        try {
                            double gia = std::stod(giaStr);
                            if (menuService_->capNhatMon(currentEditingMenuId_, tenMon, gia, moTa)) {
                                std::cout << "[menuManagementTab] Menu item updated successfully" << std::endl;
                                // Save to file if MenuRepo is available
                                if (menuRepo_) {
                                    if (menuRepo_->save()) {
                                        std::cout << "[menuManagementTab] Saved menu to file" << std::endl;
                                    } else {
                                        std::cerr << "[menuManagementTab] Failed to save menu to file" << std::endl;
                                    }
                                }
                                // Update menu list
                                allMenuItems_ = menuService_->getDanhSachMon();
                                editMode_ = false;
                                showEditMenuPopup_ = false;
                                currentEditingMenuId_ = -1;
                                clearEditMenuInputs();
                                updateSearchResults();
                                updatePageDisplay();
                            } else {
                                std::cerr << "[menuManagementTab] Failed to update menu item" << std::endl;
                            }
                        } catch (const std::exception& ex) {
                            std::cerr << "[menuManagementTab] Invalid price format: " << ex.what() << std::endl;
                        }
                    }
                }
            }
            
            // Handle cancel button (in edit mode)
            bool cancelClicked = false;
            if (editCancelButton_) {
                if (editCancelButton_->isClicked(e)) {
                    cancelClicked = true;
                } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                    SDL_Point p{e.button.x, e.button.y};
                    SDL_Rect buttonRect = editCancelButton_->getRect();
                    if (SDL_PointInRect(&p, &buttonRect)) {
                        cancelClicked = true;
                    }
                }
            }
            
            if (cancelClicked) {
                editMode_ = false;
                showEditMenuPopup_ = false;
                currentEditingMenuId_ = -1;
                clearEditMenuInputs();
            }
        }
        
        // Handle close button
        bool closeClicked = false;
        if (editCloseButton_) {
            if (editCloseButton_->isClicked(e)) {
                closeClicked = true;
            } else if (e.type == SDL_MOUSEBUTTONDOWN) {
                SDL_Point p{e.button.x, e.button.y};
                SDL_Rect buttonRect = editCloseButton_->getRect();
                if (SDL_PointInRect(&p, &buttonRect)) {
                    closeClicked = true;
                }
            }
        }
        
        if (closeClicked) {
            editMode_ = false;
            showEditMenuPopup_ = false;
            currentEditingMenuId_ = -1;
            clearEditMenuInputs();
        }
        
        // Close popup if clicking outside (but not on buttons)
        if (e.type == SDL_MOUSEBUTTONDOWN) {
            SDL_Point p{e.button.x, e.button.y};
            SDL_Rect popupRect{300, 100, 680, 500};
            // Check if click is outside popup and not on any button
            bool clickedOnButton = false;
            if (editEditButton_) {
                SDL_Rect btnRect = editEditButton_->getRect();
                if (SDL_PointInRect(&p, &btnRect)) clickedOnButton = true;
            }
            if (editSaveButton_) {
                SDL_Rect btnRect = editSaveButton_->getRect();
                if (SDL_PointInRect(&p, &btnRect)) clickedOnButton = true;
            }
            if (editCancelButton_) {
                SDL_Rect btnRect = editCancelButton_->getRect();
                if (SDL_PointInRect(&p, &btnRect)) clickedOnButton = true;
            }
            if (editCloseButton_) {
                SDL_Rect btnRect = editCloseButton_->getRect();
                if (SDL_PointInRect(&p, &btnRect)) clickedOnButton = true;
            }
            if (!clickedOnButton && !SDL_PointInRect(&p, &popupRect)) {
                editMode_ = false;
                showEditMenuPopup_ = false;
                currentEditingMenuId_ = -1;
                clearEditMenuInputs();
            }
        }
        
        // Don't process other events when popup is open
        return;
    }
    
    // Handle add menu button
    if (addMenuButton_ && addMenuButton_->isClicked(e)) {
        showCreateMenuPopup_ = true;
        clearCreateMenuInputs();
        if (createNameInput_) createNameInput_->setFocus(true);
        return;
    }
    
    // Handle edit and delete buttons for menu items
    int startIdx = currentPage_ * itemsPerPage_;
    for (int i = 0; i < itemsPerPage_; i++) {
        int itemIdx = startIdx + i;
        if (itemIdx >= (int)filteredMenuItems_.size()) break;
        
        const Mon& mon = filteredMenuItems_[itemIdx];
        
        // Handle edit button (...)
        if (editButtons_[i] && editButtons_[i]->isClicked(e)) {
            showEditMenuPopup_ = true;
            editMode_ = false;
            currentEditingMenuId_ = mon.id;
            
            // Load menu item data into edit inputs
            if (editNameInput_) editNameInput_->setText(mon.tenMon);
            if (editPriceInput_) {
                std::ostringstream priceStream;
                priceStream << std::fixed << std::setprecision(0) << mon.gia;
                editPriceInput_->setText(priceStream.str());
            }
            if (editMoTaInput_) editMoTaInput_->setText(mon.moTa);
            
            // Disable editing initially (view mode)
            if (editNameInput_) editNameInput_->setFocus(false);
            if (editPriceInput_) editPriceInput_->setFocus(false);
            if (editMoTaInput_) editMoTaInput_->setFocus(false);
            return;
        }
        
        // Handle delete button (X)
        if (deleteButtons_[i] && deleteButtons_[i]->isClicked(e)) {
            if (menuService_ && menuService_->xoaMon(mon.id)) {
                std::cout << "[menuManagementTab] Menu item deleted successfully" << std::endl;
                // Save to file if MenuRepo is available
                if (menuRepo_) {
                    if (menuRepo_->save()) {
                        std::cout << "[menuManagementTab] Saved menu to file" << std::endl;
                    } else {
                        std::cerr << "[menuManagementTab] Failed to save menu to file" << std::endl;
                    }
                }
                // Update menu list
                allMenuItems_ = menuService_->getDanhSachMon();
                updateSearchResults();
                updatePageDisplay();
            } else {
                std::cerr << "[menuManagementTab] Failed to delete menu item" << std::endl;
            }
            return;
        }
    }
    
    // Update button hover states (only if not already handled above)
    if (backButton_) backButton_->handleEvent(e);
    if (addMenuButton_) addMenuButton_->handleEvent(e);
    if (leftArrow_) leftArrow_->handleEvent(e);
    if (rightArrow_) rightArrow_->handleEvent(e);
    for (size_t i = 0; i < editButtons_.size(); i++) {
        if (editButtons_[i]) editButtons_[i]->handleEvent(e);
        if (deleteButtons_[i]) deleteButtons_[i]->handleEvent(e);
    }
}

void menuManagementTab::render(SDL_Renderer* des_, const SDL_Rect* clip)
{
    if (!des_) return;
    
    // Render background
    bG_.render(des_, clip);
    
    // Render back button
    if (backButton_) backButton_->render(des_, clip);
    
    // Render add menu button (green plus button)
    if (addMenuButton_) addMenuButton_->render(des_, clip);
    
    // Render search input background (white background with border)
    if (searchInput_) {
        SDL_Rect searchBgRect = {310, 100, 800, 50};
        SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);  // White background
        SDL_RenderFillRect(des_, &searchBgRect);
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
        SDL_RenderDrawRect(des_, &searchBgRect);
        searchInput_->render(des_);
    }
    
    // Render title (centered)
    if (font) {
        SDL_Surface* titleSurf = TTF_RenderUTF8_Blended(font, "QUẢN LÝ MENU", SDL_Color{0, 0, 0, 255});
        if (titleSurf) {
            SDL_Texture* titleTex = SDL_CreateTextureFromSurface(des_, titleSurf);
            if (titleTex) {
                int textW, textH;
                SDL_QueryTexture(titleTex, nullptr, nullptr, &textW, &textH);
                SDL_Rect titleRect = {640 - textW/2, 50, textW, textH};  // Centered
                SDL_RenderCopy(des_, titleTex, nullptr, &titleRect);
                SDL_DestroyTexture(titleTex);
            }
            SDL_FreeSurface(titleSurf);
        }
    }
    
    // Render red background panel for the table (single layer, no duplicate)
    SDL_Rect tableBgRect = {60, 210, 1100, 400};
    SDL_SetRenderDrawColor(des_, 255, 90, 90, 255);  // Red background (255, 90, 90)
    SDL_RenderFillRect(des_, &tableBgRect);
    
    // Render border/frame for the information panel
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
    SDL_RenderDrawRect(des_, &tableBgRect);
    
    // Render column headers with light orange background
    if (font) {
        // Header 1: Tên món (mở rộng từ 300px lên 400px)
        SDL_Rect header1Rect = {300, 220, 400, 30};
        SDL_SetRenderDrawColor(des_, 255, 200, 150, 255);  // Light orange
        SDL_RenderFillRect(des_, &header1Rect);
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
        SDL_RenderDrawRect(des_, &header1Rect);
        
        SDL_Surface* header1 = TTF_RenderUTF8_Blended(font, "Tên món", SDL_Color{0, 0, 0, 255});
        if (header1) {
            SDL_Texture* tex1 = SDL_CreateTextureFromSurface(des_, header1);
            if (tex1) {
                int w, h;
                SDL_QueryTexture(tex1, nullptr, nullptr, &w, &h);
                SDL_Rect r = {300 + (400 - w)/2, 220 + (30 - h)/2, w, h};
                SDL_RenderCopy(des_, tex1, nullptr, &r);
                SDL_DestroyTexture(tex1);
            }
            SDL_FreeSurface(header1);
        }
        
        // Header 2: Giá (di chuyển sang phải từ x=600 lên x=700)
        SDL_Rect header2Rect = {700, 220, 300, 30};
        SDL_SetRenderDrawColor(des_, 255, 200, 150, 255);  // Light orange
        SDL_RenderFillRect(des_, &header2Rect);
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
        SDL_RenderDrawRect(des_, &header2Rect);
        
        SDL_Surface* header2 = TTF_RenderUTF8_Blended(font, "Giá", SDL_Color{0, 0, 0, 255});
        if (header2) {
            SDL_Texture* tex2 = SDL_CreateTextureFromSurface(des_, header2);
            if (tex2) {
                int w, h;
                SDL_QueryTexture(tex2, nullptr, nullptr, &w, &h);
                SDL_Rect r = {700 + (300 - w)/2, 220 + (30 - h)/2, w, h};
                SDL_RenderCopy(des_, tex2, nullptr, &r);
                SDL_DestroyTexture(tex2);
            }
            SDL_FreeSurface(header2);
        }
    }
    
    // Render menu list
    for (int i = 0; i < itemsPerPage_; i++) {
        if (menuNameTexts_[i].getObj()) menuNameTexts_[i].render(des_, clip);
        if (menuPriceTexts_[i].getObj()) menuPriceTexts_[i].render(des_, clip);
        if (editButtons_[i]) editButtons_[i]->render(des_, clip);
        if (deleteButtons_[i]) deleteButtons_[i]->render(des_, clip);
    }
    
    // Render pagination arrows (centered at bottom)
    if (leftArrow_) leftArrow_->render(des_, clip);
    if (rightArrow_) rightArrow_->render(des_, clip);
    
    // Render popups
    if (showCreateMenuPopup_) {
        renderCreateMenuPopup(des_);
    }
    if (showEditMenuPopup_) {
        renderEditMenuPopup(des_);
    }
}

void menuManagementTab::renderCreateMenuPopup(SDL_Renderer* des_)
{
    if (!des_ || !font) return;
    
    // Render semi-transparent overlay
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 128);
    SDL_Rect overlay = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
    SDL_RenderFillRect(des_, &overlay);
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_NONE);
    
    // Render popup box
    SDL_Rect popupRect = {300, 100, 680, 500};
    SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
    SDL_RenderFillRect(des_, &popupRect);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
    SDL_RenderDrawRect(des_, &popupRect);
    
    // Render title
    SDL_Surface* titleSurf = TTF_RenderUTF8_Blended(font, "Them mon an", SDL_Color{0, 0, 0, 255});
    if (titleSurf) {
        SDL_Texture* titleTex = SDL_CreateTextureFromSurface(des_, titleSurf);
        if (titleTex) {
            int textW, textH;
            SDL_QueryTexture(titleTex, nullptr, nullptr, &textW, &textH);
            SDL_Rect titleRect = {640 - textW/2, 110, textW, textH};
            SDL_RenderCopy(des_, titleTex, nullptr, &titleRect);
            SDL_DestroyTexture(titleTex);
        }
        SDL_FreeSurface(titleSurf);
    }
    
    // Render labels (on the left)
    std::vector<std::pair<std::string, int>> labels = {
        {"Ten mon:", 200},
        {"Gia:", 260},
        {"Mo ta:", 320}
    };
    
    for (const auto& label : labels) {
        SDL_Surface* labelSurf = TTF_RenderUTF8_Blended(font, label.first.c_str(), SDL_Color{0, 0, 0, 255});
        if (labelSurf) {
            SDL_Texture* labelTex = SDL_CreateTextureFromSurface(des_, labelSurf);
            if (labelTex) {
                int textW, textH;
                SDL_QueryTexture(labelTex, nullptr, nullptr, &textW, &textH);
                SDL_Rect labelRect = {320, label.second, textW, textH};
                SDL_RenderCopy(des_, labelTex, nullptr, &labelRect);
                SDL_DestroyTexture(labelTex);
            }
            SDL_FreeSurface(labelSurf);
        }
    }
    
    // Render inputs with borders
    if (createNameInput_) {
        SDL_Rect inputRect = createNameInput_->getRect();
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
        SDL_RenderDrawRect(des_, &inputRect);
        createNameInput_->render(des_);
    }
    if (createPriceInput_) {
        SDL_Rect inputRect = createPriceInput_->getRect();
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
        SDL_RenderDrawRect(des_, &inputRect);
        createPriceInput_->render(des_);
    }
    if (createMoTaInput_) {
        SDL_Rect inputRect = createMoTaInput_->getRect();
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
        SDL_RenderDrawRect(des_, &inputRect);
        createMoTaInput_->render(des_);
    }
    
    // Render buttons
    if (createConfirmButton_) createConfirmButton_->render(des_);
    if (createCancelButton_) createCancelButton_->render(des_);
}

void menuManagementTab::renderEditMenuPopup(SDL_Renderer* des_)
{
    if (!des_ || !font) return;
    
    // Render semi-transparent overlay
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 128);
    SDL_Rect overlay = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
    SDL_RenderFillRect(des_, &overlay);
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_NONE);
    
    // Render popup box
    SDL_Rect popupRect = {300, 100, 680, 500};
    SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
    SDL_RenderFillRect(des_, &popupRect);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
    SDL_RenderDrawRect(des_, &popupRect);
    
    // Render title
    SDL_Surface* titleSurf = TTF_RenderUTF8_Blended(font, "Chinh sua mon an", SDL_Color{0, 0, 0, 255});
    if (titleSurf) {
        SDL_Texture* titleTex = SDL_CreateTextureFromSurface(des_, titleSurf);
        if (titleTex) {
            int textW, textH;
            SDL_QueryTexture(titleTex, nullptr, nullptr, &textW, &textH);
            SDL_Rect titleRect = {640 - textW/2, 110, textW, textH};
            SDL_RenderCopy(des_, titleTex, nullptr, &titleRect);
            SDL_DestroyTexture(titleTex);
        }
        SDL_FreeSurface(titleSurf);
    }
    
    // Render labels (on the left)
    std::vector<std::pair<std::string, int>> labels = {
        {"Ten mon:", 200},
        {"Gia:", 260},
        {"Mo ta:", 320}
    };
    
    for (const auto& label : labels) {
        SDL_Surface* labelSurf = TTF_RenderUTF8_Blended(font, label.first.c_str(), SDL_Color{0, 0, 0, 255});
        if (labelSurf) {
            SDL_Texture* labelTex = SDL_CreateTextureFromSurface(des_, labelSurf);
            if (labelTex) {
                int textW, textH;
                SDL_QueryTexture(labelTex, nullptr, nullptr, &textW, &textH);
                SDL_Rect labelRect = {320, label.second, textW, textH};
                SDL_RenderCopy(des_, labelTex, nullptr, &labelRect);
                SDL_DestroyTexture(labelTex);
            }
            SDL_FreeSurface(labelSurf);
        }
    }
    
    // Render inputs with borders
    if (editNameInput_) {
        SDL_Rect inputRect = editNameInput_->getRect();
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
        SDL_RenderDrawRect(des_, &inputRect);
        editNameInput_->render(des_);
    }
    if (editPriceInput_) {
        SDL_Rect inputRect = editPriceInput_->getRect();
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
        SDL_RenderDrawRect(des_, &inputRect);
        editPriceInput_->render(des_);
    }
    if (editMoTaInput_) {
        SDL_Rect inputRect = editMoTaInput_->getRect();
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
        SDL_RenderDrawRect(des_, &inputRect);
        editMoTaInput_->render(des_);
    }
    
    // Render edit button ("...") if not in edit mode
    if (editEditButton_ && !editMode_) {
        editEditButton_->render(des_);
    }
    
    // Render save/cancel buttons in edit mode
    if (editMode_) {
        if (editSaveButton_) editSaveButton_->render(des_);
        if (editCancelButton_) editCancelButton_->render(des_);
    }
    
    // Render close button
    if (editCloseButton_) editCloseButton_->render(des_);
}

// Revenue Report Tab implementation
revenueReportTab::revenueReportTab(OrderService* orderService, MenuService* menuService, ReportService* reportService)
    : orderService_(orderService), menuService_(menuService), reportService_(reportService),
      currentPage_(0), itemsPerPage_(5), sortOrder_(SortOrder::ASCENDING),
      lastSearchText_(""), totalRevenue_(0.0), showReportPopup_(false), reportFont36_(nullptr)
{
    if (screen == nullptr) {
        std::cerr << "[revenueReportTab] WARNING: screen (renderer) is nullptr!" << std::endl;
        return;
    }
    
    if (!bG_.loadImg("assets/img/BG.png", screen)) {
        std::cerr << "[revenueReportTab] Failed to load background: assets/img/BG.png" << std::endl;
    }
    
    // Back button (red background with "<-" text, top-left)
    backButton_ = std::make_unique<Button>(
        20, 20, 60, 60,
        SDL_Color{183, 28, 28, 255},  // Red background
        SDL_Color{154, 21, 21, 255},  // Darker red on hover
        "<-",
        SDL_Color{255, 255, 255, 255},  // White text
        font,
        true
    );
    
    // Search input (white, left side)
    searchInput_ = std::make_unique<TextInput>(
        240, 100, 800, 50,
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "Tìm kiếm món ăn...",
        false
    );
    
    // Filter panel buttons (right side) - Layout: Label bên trái, input/button bên phải
    // Sort ascending button (Tăng dần) - green when active (moved right)
    sortAscendingButton_ = std::make_unique<Button>(
        1050, 200, 200, 40,  // Moved right from 950 to 1050
        SDL_Color{76, 175, 80, 255},  // Green (active by default)
        SDL_Color{56, 142, 60, 255},
        "Tăng dần",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    showReport_ = std::make_unique<Button>(
        540, 620, 200, 60,  // Moved to bottom center
        SDL_Color{24, 0, 173, 255},  // Blue background
        SDL_Color{20, 0, 150, 255},  // Darker blue on hover
        "Báo cáo",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Sort descending button (Giảm dần) - red (moved right)
    sortDescendingButton_ = std::make_unique<Button>(
        1050, 250, 200, 40,  // Moved right from 950 to 1050
        SDL_Color{244, 67, 54, 255},  // Red
        SDL_Color{198, 40, 40, 255},
        "Giảm dần",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Date filter inputs (right side, dark red background)
    // Layout: Label bên trái, input bên phải
    filterYearInput_ = std::make_unique<TextInput>(
        1050, 320, 200, 40,  // Moved right from 950 to 1050
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "",
        false
    );
    if (filterYearInput_) {
        filterYearInput_->setNumericMode(true);  // Set numeric mode
        filterYearInput_->setMaxLength(4);  // Year: 4 digits
    }
    
    filterMonthInput_ = std::make_unique<TextInput>(
        1050, 390, 200, 40,  // Moved right from 950 to 1050
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "",
        false
    );
    if (filterMonthInput_) {
        filterMonthInput_->setNumericMode(true);  // Set numeric mode
        filterMonthInput_->setMaxLength(2);  // Month: 2 digits
    }
    
    filterDayInput_ = std::make_unique<TextInput>(
        1050, 460, 200, 40,  // Moved right from 950 to 1050
        SDL_Color{0, 0, 0, 255},
        SDL_Color{128, 128, 128, 255},
        "",
        false
    );
    if (filterDayInput_) {
        filterDayInput_->setNumericMode(true);  // Set numeric mode
        filterDayInput_->setMaxLength(2);  // Day: 2 digits
    }
    
    // Pagination arrows (centered at bottom)
    leftArrow_ = std::make_unique<Button>(
        600, 600, 50, 50,
        SDL_Color{150, 150, 150, 255},
        SDL_Color{120, 120, 120, 255},
        "<",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    rightArrow_ = std::make_unique<Button>(
        650, 600, 50, 50,
        SDL_Color{150, 150, 150, 255},
        SDL_Color{120, 120, 120, 255},
        ">",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize text arrays
    menuNameTexts_.resize(itemsPerPage_);
    quantityTexts_.resize(itemsPerPage_);
    revenueTexts_.resize(itemsPerPage_);
    
    // Initialize report popup
    showReportPopup_ = false;
    
    // Pre-load report template image - use ReportInfo.png
    if (!reportTemplate_.loadImg("assets/img/ReportInfo.png", screen)) {
        std::cerr << "[revenueReportTab] Failed to load report template: assets/img/ReportInfo.png" << std::endl;
    }
    
    // Load font size 36 for report text
    reportFont36_ = TTF_OpenFont("assets/font/Montserrat.ttf", 36);
    if (!reportFont36_) {
        std::cerr << "[revenueReportTab] Failed to load font size 36: " << TTF_GetError() << std::endl;
        reportFont36_ = font;  // Fallback to default font
    }
    
    // Close button for report popup
    closeReportButton_ = std::make_unique<Button>(
        950, 120, 50, 50,
        SDL_Color{183, 28, 28, 255},
        SDL_Color{154, 21, 21, 255},
        "X",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize revenue data
    updateSearchResults();
    updatePageDisplay();
}

revenueReportTab::~revenueReportTab()
{
    if (reportFont36_ && reportFont36_ != font) {
        TTF_CloseFont(reportFont36_);
        reportFont36_ = nullptr;
    }
}

void revenueReportTab::update()
{
    // Update if needed
}

void revenueReportTab::reset()
{
    status_ = DOING;
    currentPage_ = 0;
    lastSearchText_ = "";
    if (searchInput_) {
        searchInput_->setText("");
    }
    if (filterYearInput_) filterYearInput_->setText("");
    if (filterMonthInput_) filterMonthInput_->setText("");
    if (filterDayInput_) filterDayInput_->setText("");
    sortOrder_ = SortOrder::ASCENDING;
    updateSearchResults();
    updatePageDisplay();
}

int revenueReportTab::getTotalPages() const
{
    if (itemsPerPage_ <= 0) return 1;
    return (filteredRevenueItems_.size() + itemsPerPage_ - 1) / itemsPerPage_;
}

bool revenueReportTab::validateAndParseDate(int& year, int& month, int& day) const
{
    year = 0;
    month = 0;
    day = 0;
    
    std::string yearStr = filterYearInput_ ? filterYearInput_->getText() : "";
    std::string monthStr = filterMonthInput_ ? filterMonthInput_->getText() : "";
    std::string dayStr = filterDayInput_ ? filterDayInput_->getText() : "";
    
    // Validate year
    if (!yearStr.empty()) {
        try {
            year = std::stoi(yearStr);
            if (year < 1900 || year > 2100) return false;
        } catch (...) {
            return false;
        }
    }
    
    // Validate month (only if year is provided)
    if (!monthStr.empty()) {
        if (yearStr.empty()) return false;  // Month requires year
        try {
            month = std::stoi(monthStr);
            if (month < 1 || month > 12) return false;
        } catch (...) {
            return false;
        }
    }
    
    // Validate day (only if year and month are provided)
    if (!dayStr.empty()) {
        if (yearStr.empty() || monthStr.empty()) return false;  // Day requires year and month
        try {
            day = std::stoi(dayStr);
            if (day < 1 || day > 31) return false;
            
            // Validate day based on month
            if (month == 2) {
                // February: check for leap year
                bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
                if (isLeap && day > 29) return false;
                if (!isLeap && day > 28) return false;
            } else if (month == 4 || month == 6 || month == 9 || month == 11) {
                // Months with 30 days
                if (day > 30) return false;
            } else {
                // Months with 31 days
                if (day > 31) return false;
            }
        } catch (...) {
            return false;
        }
    }
    
    return true;
}

std::pair<std::chrono::system_clock::time_point, std::chrono::system_clock::time_point> revenueReportTab::getTimeRange() const
{
    // Check if any date field is filled
    std::string yearStr = filterYearInput_ ? filterYearInput_->getText() : "";
    std::string monthStr = filterMonthInput_ ? filterMonthInput_->getText() : "";
    std::string dayStr = filterDayInput_ ? filterDayInput_->getText() : "";
    
    // If all fields are empty, return special marker (startTime == endTime == very old time)
    // This will be detected as "no filter" in updateSearchResults
    if (yearStr.empty() && monthStr.empty() && dayStr.empty()) {
        auto veryOld = std::chrono::system_clock::time_point{} - std::chrono::hours(24 * 365 * 100);
        return {veryOld, veryOld};  // Special marker for "no filter"
    }
    
    int year = 0, month = 0, day = 0;
    
    // Try to parse date
    if (!validateAndParseDate(year, month, day)) {
        // Invalid date, return empty range (will filter nothing - show nothing)
        auto now = std::chrono::system_clock::now();
        return {now, now};
    }
    
    std::tm startTime = {};
    std::tm endTime = {};
    
    if (day > 0 && month > 0 && year > 0) {
        // Full date: specific day
        startTime.tm_year = year - 1900;
        startTime.tm_mon = month - 1;
        startTime.tm_mday = day;
        startTime.tm_hour = 0;
        startTime.tm_min = 0;
        startTime.tm_sec = 0;
        
        endTime = startTime;
        endTime.tm_hour = 23;
        endTime.tm_min = 59;
        endTime.tm_sec = 59;
    } else if (month > 0 && year > 0) {
        // Year + Month: entire month
        startTime.tm_year = year - 1900;
        startTime.tm_mon = month - 1;
        startTime.tm_mday = 1;
        startTime.tm_hour = 0;
        startTime.tm_min = 0;
        startTime.tm_sec = 0;
        
        // Get last day of month
        endTime = startTime;
        int daysInMonth = 31;
        if (month == 2) {
            bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
            daysInMonth = isLeap ? 29 : 28;
        } else if (month == 4 || month == 6 || month == 9 || month == 11) {
            daysInMonth = 30;
        }
        endTime.tm_mday = daysInMonth;
        endTime.tm_hour = 23;
        endTime.tm_min = 59;
        endTime.tm_sec = 59;
    } else if (year > 0) {
        // Year only: entire year
        startTime.tm_year = year - 1900;
        startTime.tm_mon = 0;  // January
        startTime.tm_mday = 1;
        startTime.tm_hour = 0;
        startTime.tm_min = 0;
        startTime.tm_sec = 0;
        
        endTime.tm_year = year - 1900;
        endTime.tm_mon = 11;  // December
        endTime.tm_mday = 31;
        endTime.tm_hour = 23;
        endTime.tm_min = 59;
        endTime.tm_sec = 59;
    } else {
        // No filter: return range that includes all time
        auto now = std::chrono::system_clock::now();
        auto past = now - std::chrono::hours(24 * 365 * 100);  // 100 years ago
        return {past, now};
    }
    
    auto start = std::chrono::system_clock::from_time_t(std::mktime(&startTime));
    auto end = std::chrono::system_clock::from_time_t(std::mktime(&endTime));
    
    return {start, end};
}

void revenueReportTab::updateSearchResults()
{
    if (!orderService_ || !menuService_) {
        filteredRevenueItems_.clear();
        totalRevenue_ = 0.0;
        return;
    }
    
    // Get time range from date filters
    auto [startTime, endTime] = getTimeRange();
    // Check if no filter is applied (special marker: both times are very old and equal)
    auto veryOldMarker = std::chrono::system_clock::time_point{} - std::chrono::hours(24 * 365 * 100);
    bool hasTimeFilter = !(startTime == endTime && startTime == veryOldMarker);
    
    // Get all completed orders within time range
    std::vector<::DonHang> allOrders = orderService_->getDanhSachDonHang();
    std::map<std::string, RevenueItem> revenueMap;  // tenMon -> RevenueItem
    
    for (const auto& order : allOrders) {
        std::string trangThai = order.getTrangThai();
        // Only count completed orders
        if (trangThai != "Đã hoàn thành" && trangThai != "Da hoan thanh") {
            continue;
        }
        
        // Check time range only if filter is applied
        if (hasTimeFilter) {
            try {
                auto ngayThanhToan = order.getNgayThanhToan();
                auto defaultTime = std::chrono::system_clock::time_point{};
                if (ngayThanhToan == defaultTime) {
                    continue;  // No payment time, skip
                }
                
                // Check if order is within time range
                if (ngayThanhToan < startTime || ngayThanhToan > endTime) {
                    continue;
                }
            } catch (...) {
                continue;  // Skip if can't get time
            }
        }
        // If no time filter, include all completed orders
        
        // Aggregate revenue by menu item
        for (const auto& item : order.getDanhSachMon()) {
            if (revenueMap.find(item.tenMon) == revenueMap.end()) {
                revenueMap[item.tenMon] = {item.tenMon, 0, 0.0};
            }
            revenueMap[item.tenMon].soLuong += item.soLuong;
            revenueMap[item.tenMon].doanhThu += item.gia * item.soLuong;
        }
    }
    
    // Convert map to vector
    allRevenueItems_.clear();
    for (const auto& pair : revenueMap) {
        allRevenueItems_.push_back(pair.second);
    }
    
    // Apply search filter
    std::string searchText = searchInput_ ? searchInput_->getText() : "";
    filteredRevenueItems_.clear();
    
    if (searchText.empty()) {
        filteredRevenueItems_ = allRevenueItems_;
    } else {
        // Case-insensitive search with Vietnamese diacritics removal
        // Convert search text to lowercase and remove diacritics
        std::string searchLower = searchText;
        std::transform(searchLower.begin(), searchLower.end(), searchLower.begin(), ::tolower);
        std::string searchNoDiacritics = removeVietnameseDiacritics(searchLower);
        
        for (const auto& item : allRevenueItems_) {
            std::string nameLower = item.tenMon;
            std::transform(nameLower.begin(), nameLower.end(), nameLower.begin(), ::tolower);
            std::string nameNoDiacritics = removeVietnameseDiacritics(nameLower);
            
            // Match if either original or diacritics-removed version contains search text
            if (nameLower.find(searchLower) != std::string::npos || 
                nameNoDiacritics.find(searchNoDiacritics) != std::string::npos) {
                filteredRevenueItems_.push_back(item);
            }
        }
    }
    
    // Sort based on sortOrder_
    if (sortOrder_ == SortOrder::ASCENDING) {
        // Sort by revenue ascending, then by name
        std::sort(filteredRevenueItems_.begin(), filteredRevenueItems_.end(),
                  [](const RevenueItem& a, const RevenueItem& b) {
                      if (a.doanhThu != b.doanhThu) {
                          return a.doanhThu < b.doanhThu;
                      }
                      return a.tenMon < b.tenMon;
                  });
    } else {
        // Sort by revenue descending, then by name
        std::sort(filteredRevenueItems_.begin(), filteredRevenueItems_.end(),
                  [](const RevenueItem& a, const RevenueItem& b) {
                      if (a.doanhThu != b.doanhThu) {
                          return a.doanhThu > b.doanhThu;
                      }
                      return a.tenMon < b.tenMon;
                  });
    }
    
    // Calculate total revenue
    totalRevenue_ = 0.0;
    for (const auto& item : filteredRevenueItems_) {
        totalRevenue_ += item.doanhThu;
    }
}

void revenueReportTab::updatePageDisplay()
{
    if (!menuService_ || !font) return;
    
    int startIdx = currentPage_ * itemsPerPage_;
    
    // Clear previous text objects
    for (int i = 0; i < itemsPerPage_; i++) {
        menuNameTexts_[i].free();
        quantityTexts_[i].free();
        revenueTexts_[i].free();
    }
    
    // Display revenue items for current page
    for (int i = 0; i < itemsPerPage_; i++) {
        int itemIdx = startIdx + i;
        if (itemIdx >= (int)filteredRevenueItems_.size()) break;
        
        const RevenueItem& item = filteredRevenueItems_[itemIdx];
        int yPos = 260 + i * 60;
        
        // Render menu name (aligned with table, x=30)
        std::string nameText = item.tenMon;
        SDL_Surface* nameSurf = TTF_RenderUTF8_Blended(font, nameText.c_str(), SDL_Color{0, 0, 0, 255});
        if (nameSurf) {
            SDL_Texture* nameTex = SDL_CreateTextureFromSurface(screen, nameSurf);
            if (nameTex) {
                menuNameTexts_[i].setObj(nameTex);
                menuNameTexts_[i].setRect(30, yPos, nameSurf->w, nameSurf->h);  // Aligned with table
            }
            SDL_FreeSurface(nameSurf);
        }
        
        // Render quantity
        std::string quantityText = std::to_string(item.soLuong);
        SDL_Surface* quantitySurf = TTF_RenderUTF8_Blended(font, quantityText.c_str(), SDL_Color{0, 0, 0, 255});
        if (quantitySurf) {
            SDL_Texture* quantityTex = SDL_CreateTextureFromSurface(screen, quantitySurf);
            if (quantityTex) {
                quantityTexts_[i].setObj(quantityTex);
                quantityTexts_[i].setRect(330, yPos, quantitySurf->w, quantitySurf->h);  // Aligned with table
            }
            SDL_FreeSurface(quantitySurf);
        }
        
        // Render revenue
        std::ostringstream revenueStream;
        revenueStream << std::fixed << std::setprecision(0) << item.doanhThu;
        std::string revenueText = revenueStream.str();
        SDL_Surface* revenueSurf = TTF_RenderUTF8_Blended(font, revenueText.c_str(), SDL_Color{0, 0, 0, 255});
        if (revenueSurf) {
            SDL_Texture* revenueTex = SDL_CreateTextureFromSurface(screen, revenueSurf);
            if (revenueTex) {
                revenueTexts_[i].setObj(revenueTex);
                revenueTexts_[i].setRect(530, yPos, revenueSurf->w, revenueSurf->h);  // Aligned with table
            }
            SDL_FreeSurface(revenueSurf);
        }
    }
    
    // Update total revenue text
    totalRevenueText_.free();
    std::ostringstream totalStream;
    totalStream << std::fixed << std::setprecision(0) << totalRevenue_;
    std::string totalText = totalStream.str();
    SDL_Surface* totalSurf = TTF_RenderUTF8_Blended(font, totalText.c_str(), SDL_Color{0, 0, 0, 255});
    if (totalSurf) {
        SDL_Texture* totalTex = SDL_CreateTextureFromSurface(screen, totalSurf);
        if (totalTex) {
            totalRevenueText_.setObj(totalTex);
            int textW, textH;
            SDL_QueryTexture(totalTex, nullptr, nullptr, &textW, &textH);
            totalRevenueText_.setRect(1050, 540, textW, textH);  // Aligned with totalRect (moved right)
        }
        SDL_FreeSurface(totalSurf);
    }
}

void revenueReportTab::handleEvent(SDL_Event& e)
{
    // Handle back button - go back to home tab (index 0)
    if (backButton_ && backButton_->isClicked(e)) {
        targetTabIndex_ = 0; // Go to home tab
        status_ = DONE;
        return;
    }
    
    // Handle search input
    if (searchInput_) {
        std::string textBefore = searchInput_->getText();
        searchInput_->handleEvent(e);
        std::string textAfter = searchInput_->getText();
        
        // Update search results immediately if text changed
        if (textBefore != textAfter) {
            lastSearchText_ = textAfter;
            updateSearchResults();
            currentPage_ = 0; // Reset to first page when searching
            updatePageDisplay();
        }
    }
    
    // Handle mouse clicks to set focus on date inputs
    if (e.type == SDL_MOUSEBUTTONDOWN) {
        SDL_Point p{e.button.x, e.button.y};
        bool clickedOnInput = false;
        
        if (filterYearInput_) {
            SDL_Rect inputRect = filterYearInput_->getRect();
            if (SDL_PointInRect(&p, &inputRect)) {
                filterYearInput_->setFocus(true);
                if (filterMonthInput_) filterMonthInput_->setFocus(false);
                if (filterDayInput_) filterDayInput_->setFocus(false);
                SDL_StartTextInput();
                clickedOnInput = true;
            }
        }
        if (filterMonthInput_) {
            SDL_Rect inputRect = filterMonthInput_->getRect();
            if (SDL_PointInRect(&p, &inputRect)) {
                filterMonthInput_->setFocus(true);
                if (filterYearInput_) filterYearInput_->setFocus(false);
                if (filterDayInput_) filterDayInput_->setFocus(false);
                SDL_StartTextInput();
                clickedOnInput = true;
            }
        }
        if (filterDayInput_) {
            SDL_Rect inputRect = filterDayInput_->getRect();
            if (SDL_PointInRect(&p, &inputRect)) {
                filterDayInput_->setFocus(true);
                if (filterYearInput_) filterYearInput_->setFocus(false);
                if (filterMonthInput_) filterMonthInput_->setFocus(false);
                SDL_StartTextInput();
                clickedOnInput = true;
            }
        }
        
        // If clicked outside all inputs, stop text input
        if (!clickedOnInput) {
            if (filterYearInput_) filterYearInput_->setFocus(false);
            if (filterMonthInput_) filterMonthInput_->setFocus(false);
            if (filterDayInput_) filterDayInput_->setFocus(false);
        }
    }
    
    
    // Handle sort buttons
    if (sortAscendingButton_ && sortAscendingButton_->isClicked(e)) {
        sortOrder_ = SortOrder::ASCENDING;
        // Update button colors
        sortAscendingButton_ = std::make_unique<Button>(
            1050, 200, 200, 40,  // Moved right
            SDL_Color{76, 175, 80, 255},  // Green (active)
            SDL_Color{56, 142, 60, 255},
            "Tăng dần",
            SDL_Color{255, 255, 255, 255},
            font,
            true
        );
        sortDescendingButton_ = std::make_unique<Button>(
            1050, 250, 200, 40,  // Moved right
            SDL_Color{200, 200, 200, 255},  // Gray (inactive)
            SDL_Color{180, 180, 180, 255},
            "Giảm dần",
            SDL_Color{0, 0, 0, 255},
            font,
            true
        );
        updateSearchResults();
        updatePageDisplay();
    }
    
    if (sortDescendingButton_ && sortDescendingButton_->isClicked(e)) {
        sortOrder_ = SortOrder::DESCENDING;
        // Update button colors
        sortAscendingButton_ = std::make_unique<Button>(
            1050, 200, 200, 40,  // Moved right
            SDL_Color{200, 200, 200, 255},  // Gray (inactive)
            SDL_Color{180, 180, 180, 255},
            "Tăng dần",
            SDL_Color{0, 0, 0, 255},
            font,
            true
        );
        sortDescendingButton_ = std::make_unique<Button>(
            1050, 250, 200, 40,  // Moved right
            SDL_Color{244, 67, 54, 255},  // Red (active)
            SDL_Color{198, 40, 40, 255},
            "Giảm dần",
            SDL_Color{255, 255, 255, 255},
            font,
            true
        );
        updateSearchResults();
        updatePageDisplay();
    }
    
    // Handle pagination arrows
    int totalPages = getTotalPages();
    if (totalPages > 1) {
        if (leftArrow_ && leftArrow_->isClicked(e)) {
            if (currentPage_ > 0) {
                currentPage_--;
                updatePageDisplay();
            }
        }
        if (rightArrow_ && rightArrow_->isClicked(e)) {
            if (currentPage_ < totalPages - 1) {
                currentPage_++;
                updatePageDisplay();
            }
        }
    }
    
    // Handle date filter inputs FIRST - allow input even when popup is open
    bool dateChanged = false;
    if (filterYearInput_) {
        std::string textBefore = filterYearInput_->getText();
        filterYearInput_->handleEvent(e);
        if (filterYearInput_->getText() != textBefore) {
            dateChanged = true;
        }
    }
    if (filterMonthInput_) {
        std::string textBefore = filterMonthInput_->getText();
        filterMonthInput_->handleEvent(e);
        if (filterMonthInput_->getText() != textBefore) {
            dateChanged = true;
        }
    }
    if (filterDayInput_) {
        std::string textBefore = filterDayInput_->getText();
        filterDayInput_->handleEvent(e);
        if (filterDayInput_->getText() != textBefore) {
            dateChanged = true;
        }
    }
    
    if (dateChanged) {
        updateSearchResults();
        currentPage_ = 0;
        updatePageDisplay();
        // Update report data if popup is open
        if (showReportPopup_) {
            updateReportData();
        }
    }
    
    // Handle report popup
    if (showReportPopup_) {
        if (closeReportButton_) {
            closeReportButton_->handleEvent(e);
            if (closeReportButton_->isClicked(e)) {
                showReportPopup_ = false;
                return;
            }
        }
        // Close popup if clicking outside
        if (e.type == SDL_MOUSEBUTTONDOWN) {
            SDL_Point p{e.button.x, e.button.y};
            SDL_Rect popupRect{200, 50, 880, 620};  // Approximate popup size
            // Check if click is on date inputs (allow them to work)
            bool clickedOnDateInput = false;
            if (filterYearInput_) {
                SDL_Rect yearRect = filterYearInput_->getRect();
                if (SDL_PointInRect(&p, &yearRect)) clickedOnDateInput = true;
            }
            if (filterMonthInput_) {
                SDL_Rect monthRect = filterMonthInput_->getRect();
                if (SDL_PointInRect(&p, &monthRect)) clickedOnDateInput = true;
            }
            if (filterDayInput_) {
                SDL_Rect dayRect = filterDayInput_->getRect();
                if (SDL_PointInRect(&p, &dayRect)) clickedOnDateInput = true;
            }
            
            if (!clickedOnDateInput && !SDL_PointInRect(&p, &popupRect)) {
                // Check if click is not on close button
                if (closeReportButton_) {
                    SDL_Rect closeRect = closeReportButton_->getRect();
                    if (!SDL_PointInRect(&p, &closeRect)) {
                        showReportPopup_ = false;
                        return;
                    }
                } else {
                    showReportPopup_ = false;
                    return;
                }
            }
        }
        // Allow date inputs to continue working
        return;
    }
    
    // Handle report button click
    if (showReport_ && showReport_->isClicked(e)) {
        showReportPopup_ = true;
        updateReportData();
        return;
    }
    
    // Update button hover states
    if (backButton_) backButton_->handleEvent(e);
    if (sortAscendingButton_) sortAscendingButton_->handleEvent(e);
    if (sortDescendingButton_) sortDescendingButton_->handleEvent(e);
    if (showReport_) showReport_->handleEvent(e);
    if (leftArrow_) leftArrow_->handleEvent(e);
    if (rightArrow_) rightArrow_->handleEvent(e);
}

void revenueReportTab::render(SDL_Renderer* des_, const SDL_Rect* clip)
{
    if (!des_) return;
    
    // Always render main UI first (including date inputs)
    
    // Render background
    bG_.render(des_, clip);
    
    // Render back button
    if (backButton_) backButton_->render(des_, clip);
    
    // Render search input with background (white with border)
    if (searchInput_) {
        SDL_Rect searchRect = {240, 100, 800, 50};
        SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);  // White background
        SDL_RenderFillRect(des_, &searchRect);
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
        SDL_RenderDrawRect(des_, &searchRect);
        searchInput_->render(des_);
    }
    
    // Render title (centered)
    if (font) {
        SDL_Surface* titleSurf = TTF_RenderUTF8_Blended(font, "BÁO CÁO DOANH THU", SDL_Color{0, 0, 0, 255});
        if (titleSurf) {
            SDL_Texture* titleTex = SDL_CreateTextureFromSurface(des_, titleSurf);
            if (titleTex) {
                int textW, textH;
                SDL_QueryTexture(titleTex, nullptr, nullptr, &textW, &textH);
                SDL_Rect titleRect = {640 - textW/2, 50, textW, textH};  // Centered
                SDL_RenderCopy(des_, titleTex, nullptr, &titleRect);
                SDL_DestroyTexture(titleTex);
            }
            SDL_FreeSurface(titleSurf);
        }
    }
    
    // Render table background (red border, light pinkish-red background) - moved left
    SDL_Rect tableBgRect = {20, 200, 800, 400};
    SDL_SetRenderDrawColor(des_, 255, 90, 90, 255);  // Red background (255, 90, 90)
    SDL_RenderFillRect(des_, &tableBgRect);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
    SDL_RenderDrawRect(des_, &tableBgRect);
    
    // Render column headers with light orange background (aligned with table)
    if (font) {
        // Header 1: Món ăn (aligned with table left edge + padding)
        SDL_Rect header1Rect = {30, 220, 300, 30};
        SDL_SetRenderDrawColor(des_, 255, 200, 150, 255);  // Light orange
        SDL_RenderFillRect(des_, &header1Rect);
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
        SDL_RenderDrawRect(des_, &header1Rect);
        
        SDL_Surface* header1 = TTF_RenderUTF8_Blended(font, "Món ăn", SDL_Color{0, 0, 0, 255});
        if (header1) {
            SDL_Texture* tex1 = SDL_CreateTextureFromSurface(des_, header1);
            if (tex1) {
                int w, h;
                SDL_QueryTexture(tex1, nullptr, nullptr, &w, &h);
                SDL_Rect r = {30 + (300 - w)/2, 220 + (30 - h)/2, w, h};
                SDL_RenderCopy(des_, tex1, nullptr, &r);
                SDL_DestroyTexture(tex1);
            }
            SDL_FreeSurface(header1);
        }
        
        // Header 2: Số lượng (aligned with table)
        SDL_Rect header2Rect = {330, 220, 200, 30};
        SDL_SetRenderDrawColor(des_, 255, 200, 150, 255);  // Light orange
        SDL_RenderFillRect(des_, &header2Rect);
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
        SDL_RenderDrawRect(des_, &header2Rect);
        
        SDL_Surface* header2 = TTF_RenderUTF8_Blended(font, "Số lượng", SDL_Color{0, 0, 0, 255});
        if (header2) {
            SDL_Texture* tex2 = SDL_CreateTextureFromSurface(des_, header2);
            if (tex2) {
                int w, h;
                SDL_QueryTexture(tex2, nullptr, nullptr, &w, &h);
                SDL_Rect r = {330 + (200 - w)/2, 220 + (30 - h)/2, w, h};
                SDL_RenderCopy(des_, tex2, nullptr, &r);
                SDL_DestroyTexture(tex2);
            }
            SDL_FreeSurface(header2);
        }
        
        // Header 3: Doanh thu (aligned with table)
        SDL_Rect header3Rect = {530, 220, 200, 30};
        SDL_SetRenderDrawColor(des_, 255, 200, 150, 255);  // Light orange
        SDL_RenderFillRect(des_, &header3Rect);
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
        SDL_RenderDrawRect(des_, &header3Rect);
        
        SDL_Surface* header3 = TTF_RenderUTF8_Blended(font, "Doanh Thu", SDL_Color{0, 0, 0, 255});
        if (header3) {
            SDL_Texture* tex3 = SDL_CreateTextureFromSurface(des_, header3);
            if (tex3) {
                int w, h;
                SDL_QueryTexture(tex3, nullptr, nullptr, &w, &h);
                SDL_Rect r = {530 + (200 - w)/2, 220 + (30 - h)/2, w, h};
                SDL_RenderCopy(des_, tex3, nullptr, &r);
                SDL_DestroyTexture(tex3);
            }
            SDL_FreeSurface(header3);
        }
    }
    
    // Render revenue list
    for (int i = 0; i < itemsPerPage_; i++) {
        if (menuNameTexts_[i].getObj()) menuNameTexts_[i].render(des_, clip);
        if (quantityTexts_[i].getObj()) quantityTexts_[i].render(des_, clip);
        if (revenueTexts_[i].getObj()) revenueTexts_[i].render(des_, clip);
    }
    
    // Render pagination arrows (aligned with table, centered at bottom of table)
    if (leftArrow_) leftArrow_->render(des_, clip);
    if (rightArrow_) rightArrow_->render(des_, clip);
    
    // Render filter panel (right side)
    // "Bộ lọc" label
    if (font) {
        SDL_Surface* filterLabelSurf = TTF_RenderUTF8_Blended(font, "Bộ lọc", SDL_Color{0, 0, 0, 255});
        if (filterLabelSurf) {
            SDL_Texture* filterLabelTex = SDL_CreateTextureFromSurface(des_, filterLabelSurf);
            if (filterLabelTex) {
                int textW, textH;
                SDL_QueryTexture(filterLabelTex, nullptr, nullptr, &textW, &textH);
                SDL_Rect labelRect = {950, 150, textW, textH};
                SDL_RenderCopy(des_, filterLabelTex, nullptr, &labelRect);
                SDL_DestroyTexture(filterLabelTex);
            }
            SDL_FreeSurface(filterLabelSurf);
        }
    }
    
    // Render "Sắp xếp" label (bên trái buttons)
    if (font) {
        SDL_Surface* sortLabelSurf = TTF_RenderUTF8_Blended(font, "Sắp xếp", SDL_Color{0, 0, 0, 255});
        if (sortLabelSurf) {
            SDL_Texture* sortLabelTex = SDL_CreateTextureFromSurface(des_, sortLabelSurf);
            if (sortLabelTex) {
                int textW, textH;
                SDL_QueryTexture(sortLabelTex, nullptr, nullptr, &textW, &textH);
                SDL_Rect labelRect = {850, 200 + (40 - textH)/2, textW, textH};  // Moved left from 950 to 850
                SDL_RenderCopy(des_, sortLabelTex, nullptr, &labelRect);
                SDL_DestroyTexture(sortLabelTex);
            }
            SDL_FreeSurface(sortLabelSurf);
        }
    }
    
    // Render sort buttons (Tăng dần, Giảm dần)
    if (sortAscendingButton_) sortAscendingButton_->render(des_, clip);
    if (sortDescendingButton_) sortDescendingButton_->render(des_, clip);
    if (sortDescendingButton_) showReport_->render(des_, clip);
    
    // Render date filter inputs with dark red backgrounds
    if (filterYearInput_) {
        SDL_Rect inputRect = filterYearInput_->getRect();
        SDL_SetRenderDrawColor(des_, 139, 0, 0, 255);  // Dark red background
        SDL_RenderFillRect(des_, &inputRect);
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
        SDL_RenderDrawRect(des_, &inputRect);
        filterYearInput_->render(des_);
        
        // Render "Năm" label (bên trái input)
        if (font) {
            SDL_Surface* labelSurf = TTF_RenderUTF8_Blended(font, "Năm", SDL_Color{0, 0, 0, 255});
            if (labelSurf) {
                SDL_Texture* labelTex = SDL_CreateTextureFromSurface(des_, labelSurf);
                if (labelTex) {
                    int textW, textH;
                    SDL_QueryTexture(labelTex, nullptr, nullptr, &textW, &textH);
                    SDL_Rect labelRect = {850, 320 + (40 - textH)/2, textW, textH};  // Moved left from 950 to 850
                    SDL_RenderCopy(des_, labelTex, nullptr, &labelRect);
                    SDL_DestroyTexture(labelTex);
                }
                SDL_FreeSurface(labelSurf);
            }
        }
    }
    
    if (filterMonthInput_) {
        SDL_Rect inputRect = filterMonthInput_->getRect();
        SDL_SetRenderDrawColor(des_, 139, 0, 0, 255);  // Dark red background
        SDL_RenderFillRect(des_, &inputRect);
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
        SDL_RenderDrawRect(des_, &inputRect);
        filterMonthInput_->render(des_);
        
        // Render "Tháng" label (bên trái input)
        if (font) {
            SDL_Surface* labelSurf = TTF_RenderUTF8_Blended(font, "Tháng", SDL_Color{0, 0, 0, 255});
            if (labelSurf) {
                SDL_Texture* labelTex = SDL_CreateTextureFromSurface(des_, labelSurf);
                if (labelTex) {
                    int textW, textH;
                    SDL_QueryTexture(labelTex, nullptr, nullptr, &textW, &textH);
                    SDL_Rect labelRect = {850, 390 + (40 - textH)/2, textW, textH};  // Moved left from 950 to 850
                    SDL_RenderCopy(des_, labelTex, nullptr, &labelRect);
                    SDL_DestroyTexture(labelTex);
                }
                SDL_FreeSurface(labelSurf);
            }
        }
    }
    
    if (filterDayInput_) {
        SDL_Rect inputRect = filterDayInput_->getRect();
        SDL_SetRenderDrawColor(des_, 139, 0, 0, 255);  // Dark red background
        SDL_RenderFillRect(des_, &inputRect);
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
        SDL_RenderDrawRect(des_, &inputRect);
        filterDayInput_->render(des_);
        
        // Render "Ngày" label (bên trái input)
        if (font) {
            SDL_Surface* labelSurf = TTF_RenderUTF8_Blended(font, "Ngày", SDL_Color{0, 0, 0, 255});
            if (labelSurf) {
                SDL_Texture* labelTex = SDL_CreateTextureFromSurface(des_, labelSurf);
                if (labelTex) {
                    int textW, textH;
                    SDL_QueryTexture(labelTex, nullptr, nullptr, &textW, &textH);
                    SDL_Rect labelRect = {850, 460 + (40 - textH)/2, textW, textH};  // Moved left from 950 to 850
                    SDL_RenderCopy(des_, labelTex, nullptr, &labelRect);
                    SDL_DestroyTexture(labelTex);
                }
                SDL_FreeSurface(labelSurf);
            }
        }
    }
    
    // Render total revenue display (large rounded input field at bottom of filter panel)
    if (font) {
        // "Doanh Thu = " label (bên trái value)
        SDL_Surface* totalLabelSurf = TTF_RenderUTF8_Blended(font, "Doanh Thu =", SDL_Color{0, 0, 0, 255});
        if (totalLabelSurf) {
            SDL_Texture* totalLabelTex = SDL_CreateTextureFromSurface(des_, totalLabelSurf);
            if (totalLabelTex) {
                int textW, textH;
                SDL_QueryTexture(totalLabelTex, nullptr, nullptr, &textW, &textH);
                SDL_Rect labelRect = {850, 540 + (40 - textH)/2, textW, textH};  // Moved left from 950 to 850
                SDL_RenderCopy(des_, totalLabelTex, nullptr, &labelRect);
                SDL_DestroyTexture(totalLabelTex);
            }
            SDL_FreeSurface(totalLabelSurf);
        }
        
        // Total revenue value (large rounded rectangle background) - moved right
        SDL_Rect totalRect = {1050, 540, 200, 40};  // Moved right from 950 to 1050
        SDL_SetRenderDrawColor(des_, 255, 90, 90, 255);  // Light pinkish-red background
        SDL_RenderFillRect(des_, &totalRect);
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);  // Black border
        SDL_RenderDrawRect(des_, &totalRect);
        
        if (totalRevenueText_.getObj()) {
            totalRevenueText_.render(des_, clip);
        }
    }
    
    // Render report popup on top if open
    if (showReportPopup_) {
        renderReportPopup(des_);
    }
}

// Helper function to remove Vietnamese diacritics (convert "gà" to "ga")
std::string revenueReportTab::removeVietnameseDiacritics(const std::string& str)
{
    std::string result = str;
    
    // Use simple string replacement for common Vietnamese characters
    // This approach is more reliable than byte manipulation
    
    // Replace Vietnamese characters with their base forms
    // Note: This uses UTF-8 encoded strings directly
    
    // á, à, ả, ã, ạ, ă, ằ, ẳ, ẵ, ặ, â, ầ, ẩ, ẫ, ậ -> a
    size_t pos = 0;
    while ((pos = result.find("á", pos)) != std::string::npos) { result.replace(pos, 2, "a"); pos += 1; }
    pos = 0; while ((pos = result.find("à", pos)) != std::string::npos) { result.replace(pos, 2, "a"); pos += 1; }
    pos = 0; while ((pos = result.find("ả", pos)) != std::string::npos) { result.replace(pos, 2, "a"); pos += 1; }
    pos = 0; while ((pos = result.find("ã", pos)) != std::string::npos) { result.replace(pos, 2, "a"); pos += 1; }
    pos = 0; while ((pos = result.find("ạ", pos)) != std::string::npos) { result.replace(pos, 2, "a"); pos += 1; }
    pos = 0; while ((pos = result.find("ă", pos)) != std::string::npos) { result.replace(pos, 2, "a"); pos += 1; }
    pos = 0; while ((pos = result.find("ằ", pos)) != std::string::npos) { result.replace(pos, 2, "a"); pos += 1; }
    pos = 0; while ((pos = result.find("ẳ", pos)) != std::string::npos) { result.replace(pos, 2, "a"); pos += 1; }
    pos = 0; while ((pos = result.find("ẵ", pos)) != std::string::npos) { result.replace(pos, 2, "a"); pos += 1; }
    pos = 0; while ((pos = result.find("ặ", pos)) != std::string::npos) { result.replace(pos, 2, "a"); pos += 1; }
    pos = 0; while ((pos = result.find("â", pos)) != std::string::npos) { result.replace(pos, 2, "a"); pos += 1; }
    pos = 0; while ((pos = result.find("ầ", pos)) != std::string::npos) { result.replace(pos, 2, "a"); pos += 1; }
    pos = 0; while ((pos = result.find("ẩ", pos)) != std::string::npos) { result.replace(pos, 2, "a"); pos += 1; }
    pos = 0; while ((pos = result.find("ẫ", pos)) != std::string::npos) { result.replace(pos, 2, "a"); pos += 1; }
    pos = 0; while ((pos = result.find("ậ", pos)) != std::string::npos) { result.replace(pos, 2, "a"); pos += 1; }
    
    // Á, À, Ả, Ã, Ạ, Ă, Ằ, Ẳ, Ẵ, Ặ, Â, Ầ, Ẩ, Ẫ, Ậ -> A
    pos = 0; while ((pos = result.find("Á", pos)) != std::string::npos) { result.replace(pos, 2, "A"); pos += 1; }
    pos = 0; while ((pos = result.find("À", pos)) != std::string::npos) { result.replace(pos, 2, "A"); pos += 1; }
    pos = 0; while ((pos = result.find("Ả", pos)) != std::string::npos) { result.replace(pos, 2, "A"); pos += 1; }
    pos = 0; while ((pos = result.find("Ã", pos)) != std::string::npos) { result.replace(pos, 2, "A"); pos += 1; }
    pos = 0; while ((pos = result.find("Ạ", pos)) != std::string::npos) { result.replace(pos, 2, "A"); pos += 1; }
    pos = 0; while ((pos = result.find("Ă", pos)) != std::string::npos) { result.replace(pos, 2, "A"); pos += 1; }
    pos = 0; while ((pos = result.find("Ằ", pos)) != std::string::npos) { result.replace(pos, 2, "A"); pos += 1; }
    pos = 0; while ((pos = result.find("Ẳ", pos)) != std::string::npos) { result.replace(pos, 2, "A"); pos += 1; }
    pos = 0; while ((pos = result.find("Ẵ", pos)) != std::string::npos) { result.replace(pos, 2, "A"); pos += 1; }
    pos = 0; while ((pos = result.find("Ặ", pos)) != std::string::npos) { result.replace(pos, 2, "A"); pos += 1; }
    pos = 0; while ((pos = result.find("Â", pos)) != std::string::npos) { result.replace(pos, 2, "A"); pos += 1; }
    pos = 0; while ((pos = result.find("Ầ", pos)) != std::string::npos) { result.replace(pos, 2, "A"); pos += 1; }
    pos = 0; while ((pos = result.find("Ẩ", pos)) != std::string::npos) { result.replace(pos, 2, "A"); pos += 1; }
    pos = 0; while ((pos = result.find("Ẫ", pos)) != std::string::npos) { result.replace(pos, 2, "A"); pos += 1; }
    pos = 0; while ((pos = result.find("Ậ", pos)) != std::string::npos) { result.replace(pos, 2, "A"); pos += 1; }
    
    // é, è, ẻ, ẽ, ẹ, ê, ế, ề, ể, ễ, ệ -> e
    pos = 0; while ((pos = result.find("é", pos)) != std::string::npos) { result.replace(pos, 2, "e"); pos += 1; }
    pos = 0; while ((pos = result.find("è", pos)) != std::string::npos) { result.replace(pos, 2, "e"); pos += 1; }
    pos = 0; while ((pos = result.find("ẻ", pos)) != std::string::npos) { result.replace(pos, 2, "e"); pos += 1; }
    pos = 0; while ((pos = result.find("ẽ", pos)) != std::string::npos) { result.replace(pos, 2, "e"); pos += 1; }
    pos = 0; while ((pos = result.find("ẹ", pos)) != std::string::npos) { result.replace(pos, 2, "e"); pos += 1; }
    pos = 0; while ((pos = result.find("ê", pos)) != std::string::npos) { result.replace(pos, 2, "e"); pos += 1; }
    pos = 0; while ((pos = result.find("ế", pos)) != std::string::npos) { result.replace(pos, 2, "e"); pos += 1; }
    pos = 0; while ((pos = result.find("ề", pos)) != std::string::npos) { result.replace(pos, 2, "e"); pos += 1; }
    pos = 0; while ((pos = result.find("ể", pos)) != std::string::npos) { result.replace(pos, 2, "e"); pos += 1; }
    pos = 0; while ((pos = result.find("ễ", pos)) != std::string::npos) { result.replace(pos, 2, "e"); pos += 1; }
    pos = 0; while ((pos = result.find("ệ", pos)) != std::string::npos) { result.replace(pos, 2, "e"); pos += 1; }
    
    // É, È, Ẻ, Ẽ, Ẹ, Ê, Ế, Ề, Ể, Ễ, Ệ -> E
    pos = 0; while ((pos = result.find("É", pos)) != std::string::npos) { result.replace(pos, 2, "E"); pos += 1; }
    pos = 0; while ((pos = result.find("È", pos)) != std::string::npos) { result.replace(pos, 2, "E"); pos += 1; }
    pos = 0; while ((pos = result.find("Ẻ", pos)) != std::string::npos) { result.replace(pos, 2, "E"); pos += 1; }
    pos = 0; while ((pos = result.find("Ẽ", pos)) != std::string::npos) { result.replace(pos, 2, "E"); pos += 1; }
    pos = 0; while ((pos = result.find("Ẹ", pos)) != std::string::npos) { result.replace(pos, 2, "E"); pos += 1; }
    pos = 0; while ((pos = result.find("Ê", pos)) != std::string::npos) { result.replace(pos, 2, "E"); pos += 1; }
    pos = 0; while ((pos = result.find("Ế", pos)) != std::string::npos) { result.replace(pos, 2, "E"); pos += 1; }
    pos = 0; while ((pos = result.find("Ề", pos)) != std::string::npos) { result.replace(pos, 2, "E"); pos += 1; }
    pos = 0; while ((pos = result.find("Ể", pos)) != std::string::npos) { result.replace(pos, 2, "E"); pos += 1; }
    pos = 0; while ((pos = result.find("Ễ", pos)) != std::string::npos) { result.replace(pos, 2, "E"); pos += 1; }
    pos = 0; while ((pos = result.find("Ệ", pos)) != std::string::npos) { result.replace(pos, 2, "E"); pos += 1; }
    
    // í, ì, ỉ, ĩ, ị -> i
    pos = 0; while ((pos = result.find("í", pos)) != std::string::npos) { result.replace(pos, 2, "i"); pos += 1; }
    pos = 0; while ((pos = result.find("ì", pos)) != std::string::npos) { result.replace(pos, 2, "i"); pos += 1; }
    pos = 0; while ((pos = result.find("ỉ", pos)) != std::string::npos) { result.replace(pos, 2, "i"); pos += 1; }
    pos = 0; while ((pos = result.find("ĩ", pos)) != std::string::npos) { result.replace(pos, 2, "i"); pos += 1; }
    pos = 0; while ((pos = result.find("ị", pos)) != std::string::npos) { result.replace(pos, 2, "i"); pos += 1; }
    
    // Í, Ì, Ỉ, Ĩ, Ị -> I
    pos = 0; while ((pos = result.find("Í", pos)) != std::string::npos) { result.replace(pos, 2, "I"); pos += 1; }
    pos = 0; while ((pos = result.find("Ì", pos)) != std::string::npos) { result.replace(pos, 2, "I"); pos += 1; }
    pos = 0; while ((pos = result.find("Ỉ", pos)) != std::string::npos) { result.replace(pos, 2, "I"); pos += 1; }
    pos = 0; while ((pos = result.find("Ĩ", pos)) != std::string::npos) { result.replace(pos, 2, "I"); pos += 1; }
    pos = 0; while ((pos = result.find("Ị", pos)) != std::string::npos) { result.replace(pos, 2, "I"); pos += 1; }
    
    // ó, ò, ỏ, õ, ọ, ô, ố, ồ, ổ, ỗ, ộ, ơ, ớ, ờ, ở, ỡ, ợ -> o
    pos = 0; while ((pos = result.find("ó", pos)) != std::string::npos) { result.replace(pos, 2, "o"); pos += 1; }
    pos = 0; while ((pos = result.find("ò", pos)) != std::string::npos) { result.replace(pos, 2, "o"); pos += 1; }
    pos = 0; while ((pos = result.find("ỏ", pos)) != std::string::npos) { result.replace(pos, 2, "o"); pos += 1; }
    pos = 0; while ((pos = result.find("õ", pos)) != std::string::npos) { result.replace(pos, 2, "o"); pos += 1; }
    pos = 0; while ((pos = result.find("ọ", pos)) != std::string::npos) { result.replace(pos, 2, "o"); pos += 1; }
    pos = 0; while ((pos = result.find("ô", pos)) != std::string::npos) { result.replace(pos, 2, "o"); pos += 1; }
    pos = 0; while ((pos = result.find("ố", pos)) != std::string::npos) { result.replace(pos, 2, "o"); pos += 1; }
    pos = 0; while ((pos = result.find("ồ", pos)) != std::string::npos) { result.replace(pos, 2, "o"); pos += 1; }
    pos = 0; while ((pos = result.find("ổ", pos)) != std::string::npos) { result.replace(pos, 2, "o"); pos += 1; }
    pos = 0; while ((pos = result.find("ỗ", pos)) != std::string::npos) { result.replace(pos, 2, "o"); pos += 1; }
    pos = 0; while ((pos = result.find("ộ", pos)) != std::string::npos) { result.replace(pos, 2, "o"); pos += 1; }
    pos = 0; while ((pos = result.find("ơ", pos)) != std::string::npos) { result.replace(pos, 2, "o"); pos += 1; }
    pos = 0; while ((pos = result.find("ớ", pos)) != std::string::npos) { result.replace(pos, 2, "o"); pos += 1; }
    pos = 0; while ((pos = result.find("ờ", pos)) != std::string::npos) { result.replace(pos, 2, "o"); pos += 1; }
    pos = 0; while ((pos = result.find("ở", pos)) != std::string::npos) { result.replace(pos, 2, "o"); pos += 1; }
    pos = 0; while ((pos = result.find("ỡ", pos)) != std::string::npos) { result.replace(pos, 2, "o"); pos += 1; }
    pos = 0; while ((pos = result.find("ợ", pos)) != std::string::npos) { result.replace(pos, 2, "o"); pos += 1; }
    
    // Ó, Ò, Ỏ, Õ, Ọ, Ô, Ố, Ồ, Ổ, Ỗ, Ộ, Ơ, Ớ, Ờ, Ở, Ỡ, Ợ -> O
    pos = 0; while ((pos = result.find("Ó", pos)) != std::string::npos) { result.replace(pos, 2, "O"); pos += 1; }
    pos = 0; while ((pos = result.find("Ò", pos)) != std::string::npos) { result.replace(pos, 2, "O"); pos += 1; }
    pos = 0; while ((pos = result.find("Ỏ", pos)) != std::string::npos) { result.replace(pos, 2, "O"); pos += 1; }
    pos = 0; while ((pos = result.find("Õ", pos)) != std::string::npos) { result.replace(pos, 2, "O"); pos += 1; }
    pos = 0; while ((pos = result.find("Ọ", pos)) != std::string::npos) { result.replace(pos, 2, "O"); pos += 1; }
    pos = 0; while ((pos = result.find("Ô", pos)) != std::string::npos) { result.replace(pos, 2, "O"); pos += 1; }
    pos = 0; while ((pos = result.find("Ố", pos)) != std::string::npos) { result.replace(pos, 2, "O"); pos += 1; }
    pos = 0; while ((pos = result.find("Ồ", pos)) != std::string::npos) { result.replace(pos, 2, "O"); pos += 1; }
    pos = 0; while ((pos = result.find("Ổ", pos)) != std::string::npos) { result.replace(pos, 2, "O"); pos += 1; }
    pos = 0; while ((pos = result.find("Ỗ", pos)) != std::string::npos) { result.replace(pos, 2, "O"); pos += 1; }
    pos = 0; while ((pos = result.find("Ộ", pos)) != std::string::npos) { result.replace(pos, 2, "O"); pos += 1; }
    pos = 0; while ((pos = result.find("Ơ", pos)) != std::string::npos) { result.replace(pos, 2, "O"); pos += 1; }
    pos = 0; while ((pos = result.find("Ớ", pos)) != std::string::npos) { result.replace(pos, 2, "O"); pos += 1; }
    pos = 0; while ((pos = result.find("Ờ", pos)) != std::string::npos) { result.replace(pos, 2, "O"); pos += 1; }
    pos = 0; while ((pos = result.find("Ở", pos)) != std::string::npos) { result.replace(pos, 2, "O"); pos += 1; }
    pos = 0; while ((pos = result.find("Ỡ", pos)) != std::string::npos) { result.replace(pos, 2, "O"); pos += 1; }
    pos = 0; while ((pos = result.find("Ợ", pos)) != std::string::npos) { result.replace(pos, 2, "O"); pos += 1; }
    
    // ú, ù, ủ, ũ, ụ, ư, ứ, ừ, ử, ữ, ự -> u
    pos = 0; while ((pos = result.find("ú", pos)) != std::string::npos) { result.replace(pos, 2, "u"); pos += 1; }
    pos = 0; while ((pos = result.find("ù", pos)) != std::string::npos) { result.replace(pos, 2, "u"); pos += 1; }
    pos = 0; while ((pos = result.find("ủ", pos)) != std::string::npos) { result.replace(pos, 2, "u"); pos += 1; }
    pos = 0; while ((pos = result.find("ũ", pos)) != std::string::npos) { result.replace(pos, 2, "u"); pos += 1; }
    pos = 0; while ((pos = result.find("ụ", pos)) != std::string::npos) { result.replace(pos, 2, "u"); pos += 1; }
    pos = 0; while ((pos = result.find("ư", pos)) != std::string::npos) { result.replace(pos, 2, "u"); pos += 1; }
    pos = 0; while ((pos = result.find("ứ", pos)) != std::string::npos) { result.replace(pos, 2, "u"); pos += 1; }
    pos = 0; while ((pos = result.find("ừ", pos)) != std::string::npos) { result.replace(pos, 2, "u"); pos += 1; }
    pos = 0; while ((pos = result.find("ử", pos)) != std::string::npos) { result.replace(pos, 2, "u"); pos += 1; }
    pos = 0; while ((pos = result.find("ữ", pos)) != std::string::npos) { result.replace(pos, 2, "u"); pos += 1; }
    pos = 0; while ((pos = result.find("ự", pos)) != std::string::npos) { result.replace(pos, 2, "u"); pos += 1; }
    
    // Ú, Ù, Ủ, Ũ, Ụ, Ư, Ứ, Ừ, Ử, Ữ, Ự -> U
    pos = 0; while ((pos = result.find("Ú", pos)) != std::string::npos) { result.replace(pos, 2, "U"); pos += 1; }
    pos = 0; while ((pos = result.find("Ù", pos)) != std::string::npos) { result.replace(pos, 2, "U"); pos += 1; }
    pos = 0; while ((pos = result.find("Ủ", pos)) != std::string::npos) { result.replace(pos, 2, "U"); pos += 1; }
    pos = 0; while ((pos = result.find("Ũ", pos)) != std::string::npos) { result.replace(pos, 2, "U"); pos += 1; }
    pos = 0; while ((pos = result.find("Ụ", pos)) != std::string::npos) { result.replace(pos, 2, "U"); pos += 1; }
    pos = 0; while ((pos = result.find("Ư", pos)) != std::string::npos) { result.replace(pos, 2, "U"); pos += 1; }
    pos = 0; while ((pos = result.find("Ứ", pos)) != std::string::npos) { result.replace(pos, 2, "U"); pos += 1; }
    pos = 0; while ((pos = result.find("Ừ", pos)) != std::string::npos) { result.replace(pos, 2, "U"); pos += 1; }
    pos = 0; while ((pos = result.find("Ử", pos)) != std::string::npos) { result.replace(pos, 2, "U"); pos += 1; }
    pos = 0; while ((pos = result.find("Ữ", pos)) != std::string::npos) { result.replace(pos, 2, "U"); pos += 1; }
    pos = 0; while ((pos = result.find("Ự", pos)) != std::string::npos) { result.replace(pos, 2, "U"); pos += 1; }
    
    // ý, ỳ, ỷ, ỹ, ỵ -> y
    pos = 0; while ((pos = result.find("ý", pos)) != std::string::npos) { result.replace(pos, 2, "y"); pos += 1; }
    pos = 0; while ((pos = result.find("ỳ", pos)) != std::string::npos) { result.replace(pos, 2, "y"); pos += 1; }
    pos = 0; while ((pos = result.find("ỷ", pos)) != std::string::npos) { result.replace(pos, 2, "y"); pos += 1; }
    pos = 0; while ((pos = result.find("ỹ", pos)) != std::string::npos) { result.replace(pos, 2, "y"); pos += 1; }
    pos = 0; while ((pos = result.find("ỵ", pos)) != std::string::npos) { result.replace(pos, 2, "y"); pos += 1; }
    
    // Ý, Ỳ, Ỷ, Ỹ, Ỵ -> Y
    pos = 0; while ((pos = result.find("Ý", pos)) != std::string::npos) { result.replace(pos, 2, "Y"); pos += 1; }
    pos = 0; while ((pos = result.find("Ỳ", pos)) != std::string::npos) { result.replace(pos, 2, "Y"); pos += 1; }
    pos = 0; while ((pos = result.find("Ỷ", pos)) != std::string::npos) { result.replace(pos, 2, "Y"); pos += 1; }
    pos = 0; while ((pos = result.find("Ỹ", pos)) != std::string::npos) { result.replace(pos, 2, "Y"); pos += 1; }
    pos = 0; while ((pos = result.find("Ỵ", pos)) != std::string::npos) { result.replace(pos, 2, "Y"); pos += 1; }
    
    // đ -> d
    pos = 0; while ((pos = result.find("đ", pos)) != std::string::npos) { result.replace(pos, 2, "d"); pos += 1; }
    // Đ -> D
    pos = 0; while ((pos = result.find("Đ", pos)) != std::string::npos) { result.replace(pos, 2, "D"); pos += 1; }
    
    return result;
}

void revenueReportTab::updateReportData()
{
    if (!screen || !orderService_ || !menuService_) return;
    
    // Get orders filtered by date range
    auto [startTime, endTime] = getTimeRange();
    
    // Get all orders from OrderService
    auto allOrders = orderService_->getDanhSachDonHang();
    
    // Check if no filter (when all inputs are empty)
    bool noFilter = false;
    std::string yearStr = filterYearInput_ ? filterYearInput_->getText() : "";
    std::string monthStr = filterMonthInput_ ? filterMonthInput_->getText() : "";
    std::string dayStr = filterDayInput_ ? filterDayInput_->getText() : "";
    if (yearStr.empty() && monthStr.empty() && dayStr.empty()) {
        noFilter = true;  // Show all reports from beginning to now
    }
    
    // Filter orders by date range and status (only completed orders)
    std::vector<::DonHang> filteredOrders;
    auto defaultTime = std::chrono::system_clock::time_point{};
    
    for (const auto& order : allOrders) {
        std::string status = order.getTrangThai();
        if (status == "Đã hoàn thành" || status == "Da hoan thanh" || status == "Đã thanh toán" || status == "Da thanh toan") {
            if (noFilter) {
                // No filter: include all completed orders
                filteredOrders.push_back(order);
            } else {
                // Filter by date range
                // Use payment date if available, otherwise use creation date
                auto orderDate = order.getNgayThanhToan();
                if (orderDate == defaultTime) {
                    orderDate = order.getNgayTao();  // Fallback to creation date
                }
                
                // Check if order date is within range
                if (orderDate >= startTime && orderDate <= endTime) {
                    filteredOrders.push_back(order);
                }
            }
        }
    }
    
    // Calculate total orders and revenue
    int totalOrders = filteredOrders.size();
    double totalRevenue = 0.0;
    for (const auto& order : filteredOrders) {
        totalRevenue += order.tinhTongTien();
    }
    
    // Calculate growth by period
    // Get previous period for comparison
    auto periodDuration = endTime - startTime;
    auto prevStartTime = startTime - periodDuration;
    auto prevEndTime = startTime;
    
    double prevPeriodRevenue = 0.0;
    for (const auto& order : allOrders) {
        auto orderDate = order.getNgayTao();
        if (orderDate >= prevStartTime && orderDate < prevEndTime) {
            std::string status = order.getTrangThai();
            if (status == "Đã hoàn thành" || status == "Da hoan thanh" || status == "Đã thanh toán" || status == "Da thanh toan") {
                prevPeriodRevenue += order.tinhTongTien();
            }
        }
    }
    
    double growth = totalRevenue - prevPeriodRevenue;
    
    // Calculate top 5 best and least sellers by quantity
    std::map<std::string, int> itemQuantities;  // item name -> total quantity
    for (const auto& order : filteredOrders) {
        for (const auto& item : order.getDanhSachMon()) {
            itemQuantities[item.tenMon] += item.soLuong;
        }
    }
    
    // Convert to vector and sort
    std::vector<std::pair<std::string, int>> items;
    for (const auto& pair : itemQuantities) {
        items.push_back(pair);
    }
    
    // Sort by quantity (descending for best), then by name if same quantity
    std::sort(items.begin(), items.end(), 
        [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b) {
            if (a.second != b.second) {
                return a.second > b.second;  // Sort by quantity descending
            }
            return a.first < b.first;  // If same quantity, sort by name ascending
        });
    
    // Get best seller (only 1 món)
    std::vector<std::pair<std::string, int>> bestSellers;
    if (!items.empty()) {
        bestSellers.push_back(items[0]);  // Only first one (best seller)
    }
    
    // Get least seller (only 1 món, sorted by quantity ascending, then by name)
    std::vector<std::pair<std::string, int>> leastSellers;
    if (!items.empty()) {
        std::sort(items.begin(), items.end(), 
            [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b) {
                if (a.second != b.second) {
                    return a.second < b.second;  // Sort by quantity ascending
                }
                return a.first < b.first;  // If same quantity, sort by name ascending
            });
        leastSellers.push_back(items[0]);  // Only first one (least seller)
    }
    
    // Clear previous report texts
    reportPeriodText_.free();
    reportTotalOrdersLabel_.free();
    reportTotalOrdersValue_.free();
    reportTotalRevenueLabel_.free();
    reportTotalRevenueValue_.free();
    reportBestSellerLabel_.free();
    reportBestSellerValue_.free();
    reportLeastSellerLabel_.free();
    reportLeastSellerValue_.free();
    reportGrowthLabel_.free();
    reportGrowthValue_.free();
    
    if (!reportFont36_) return;  // Can't render without font
    
    // Update period text (first line - time period)
    // Check if no filter
    bool noFilter = false;
    std::string yearStr = filterYearInput_ ? filterYearInput_->getText() : "";
    std::string monthStr = filterMonthInput_ ? filterMonthInput_->getText() : "";
    std::string dayStr = filterDayInput_ ? filterDayInput_->getText() : "";
    if (yearStr.empty() && monthStr.empty() && dayStr.empty()) {
        noFilter = true;
    }
    
    int year = 0, month = 0, day = 0;
    validateAndParseDate(year, month, day);
    std::ostringstream periodStream;
    if (noFilter) {
        // No filter: show "Từ trước tới nay"
        periodStream << "Từ trước tới nay";
    } else if (day > 0 && month > 0 && year > 0) {
        periodStream << "Ngày " << std::setfill('0') << std::setw(2) << day << "/"
                     << std::setw(2) << month << "/" << year;
    } else if (month > 0 && year > 0) {
        periodStream << "Tháng " << std::setfill('0') << std::setw(2) << month << "/" << year;
    } else if (year > 0) {
        periodStream << "Năm " << year;
    }
    std::string periodStr = periodStream.str();
    if (!periodStr.empty()) {
        SDL_Surface* periodSurf = TTF_RenderUTF8_Blended(reportFont36_, periodStr.c_str(), SDL_Color{0, 0, 0, 255});
        if (periodSurf) {
            SDL_Texture* periodTex = SDL_CreateTextureFromSurface(screen, periodSurf);
            if (periodTex) {
                reportPeriodText_.setObj(periodTex);
                int w, h;
                SDL_QueryTexture(periodTex, nullptr, nullptr, &w, &h);
                reportPeriodText_.setRect(200, 150, w, h);  // First line, will be adjusted in render
            }
            SDL_FreeSurface(periodSurf);
        }
    }
    
    // Update total orders (label + value)
    std::string ordersLabel = "Tổng số hóa đơn:";
    SDL_Surface* ordersLabelSurf = TTF_RenderUTF8_Blended(reportFont36_, ordersLabel.c_str(), SDL_Color{0, 0, 0, 255});
    if (ordersLabelSurf) {
        SDL_Texture* ordersLabelTex = SDL_CreateTextureFromSurface(screen, ordersLabelSurf);
        if (ordersLabelTex) {
            reportTotalOrdersLabel_.setObj(ordersLabelTex);
            int w, h;
            SDL_QueryTexture(ordersLabelTex, nullptr, nullptr, &w, &h);
            reportTotalOrdersLabel_.setRect(200, 210, w, h);  // Will be adjusted in render
        }
        SDL_FreeSurface(ordersLabelSurf);
    }
    
    std::ostringstream ordersValueStream;
    ordersValueStream << totalOrders;
    SDL_Surface* ordersValueSurf = TTF_RenderUTF8_Blended(reportFont36_, ordersValueStream.str().c_str(), SDL_Color{0, 0, 0, 255});
    if (ordersValueSurf) {
        SDL_Texture* ordersValueTex = SDL_CreateTextureFromSurface(screen, ordersValueSurf);
        if (ordersValueTex) {
            reportTotalOrdersValue_.setObj(ordersValueTex);
            int w, h;
            SDL_QueryTexture(ordersValueTex, nullptr, nullptr, &w, &h);
            reportTotalOrdersValue_.setRect(600, 210, w, h);  // Right side, will be adjusted in render
        }
        SDL_FreeSurface(ordersValueSurf);
    }
    
    // Update total revenue (label + value)
    std::string revenueLabel = "Tổng số doanh thu:";
    SDL_Surface* revenueLabelSurf = TTF_RenderUTF8_Blended(reportFont36_, revenueLabel.c_str(), SDL_Color{0, 0, 0, 255});
    if (revenueLabelSurf) {
        SDL_Texture* revenueLabelTex = SDL_CreateTextureFromSurface(screen, revenueLabelSurf);
        if (revenueLabelTex) {
            reportTotalRevenueLabel_.setObj(revenueLabelTex);
            int w, h;
            SDL_QueryTexture(revenueLabelTex, nullptr, nullptr, &w, &h);
            reportTotalRevenueLabel_.setRect(200, 270, w, h);  // Will be adjusted in render
        }
        SDL_FreeSurface(revenueLabelSurf);
    }
    
    std::ostringstream revenueValueStream;
    revenueValueStream << std::fixed << std::setprecision(0) << totalRevenue;
    SDL_Surface* revenueValueSurf = TTF_RenderUTF8_Blended(reportFont36_, revenueValueStream.str().c_str(), SDL_Color{0, 0, 0, 255});
    if (revenueValueSurf) {
        SDL_Texture* revenueValueTex = SDL_CreateTextureFromSurface(screen, revenueValueSurf);
        if (revenueValueTex) {
            reportTotalRevenueValue_.setObj(revenueValueTex);
            int w, h;
            SDL_QueryTexture(revenueValueTex, nullptr, nullptr, &w, &h);
            reportTotalRevenueValue_.setRect(600, 270, w, h);  // Right side, will be adjusted in render
        }
        SDL_FreeSurface(revenueValueSurf);
    }
    
    // Update best sellers (label + value - all on one line)
    std::string bestLabel = "Best saler:";
    SDL_Surface* bestLabelSurf = TTF_RenderUTF8_Blended(reportFont36_, bestLabel.c_str(), SDL_Color{0, 0, 0, 255});
    if (bestLabelSurf) {
        SDL_Texture* bestLabelTex = SDL_CreateTextureFromSurface(screen, bestLabelSurf);
        if (bestLabelTex) {
            reportBestSellerLabel_.setObj(bestLabelTex);
            int w, h;
            SDL_QueryTexture(bestLabelTex, nullptr, nullptr, &w, &h);
            reportBestSellerLabel_.setRect(200, 330, w, h);  // Will be adjusted in render
        }
        SDL_FreeSurface(bestLabelSurf);
    }
    
    std::ostringstream bestValueStream;
    if (!bestSellers.empty()) {
        bestValueStream << bestSellers[0].first;  // Only one best seller
    }
    std::string bestValueStr = bestValueStream.str();
    if (!bestValueStr.empty()) {
        SDL_Surface* bestValueSurf = TTF_RenderUTF8_Blended(reportFont36_, bestValueStr.c_str(), SDL_Color{0, 0, 0, 255});
        if (bestValueSurf) {
            SDL_Texture* bestValueTex = SDL_CreateTextureFromSurface(screen, bestValueSurf);
            if (bestValueTex) {
                reportBestSellerValue_.setObj(bestValueTex);
                int w, h;
                SDL_QueryTexture(bestValueTex, nullptr, nullptr, &w, &h);
                reportBestSellerValue_.setRect(600, 330, w, h);  // Right side, will be adjusted in render
            }
            SDL_FreeSurface(bestValueSurf);
        }
    }
    
    // Update least sellers (label + value - all on one line)
    std::string leastLabel = "Least Saler:";
    SDL_Surface* leastLabelSurf = TTF_RenderUTF8_Blended(reportFont36_, leastLabel.c_str(), SDL_Color{0, 0, 0, 255});
    if (leastLabelSurf) {
        SDL_Texture* leastLabelTex = SDL_CreateTextureFromSurface(screen, leastLabelSurf);
        if (leastLabelTex) {
            reportLeastSellerLabel_.setObj(leastLabelTex);
            int w, h;
            SDL_QueryTexture(leastLabelTex, nullptr, nullptr, &w, &h);
            reportLeastSellerLabel_.setRect(200, 390, w, h);  // Will be adjusted in render
        }
        SDL_FreeSurface(leastLabelSurf);
    }
    
    std::ostringstream leastValueStream;
    if (!leastSellers.empty()) {
        leastValueStream << leastSellers[0].first;  // Only one least seller
    }
    std::string leastValueStr = leastValueStream.str();
    if (!leastValueStr.empty()) {
        SDL_Surface* leastValueSurf = TTF_RenderUTF8_Blended(reportFont36_, leastValueStr.c_str(), SDL_Color{0, 0, 0, 255});
        if (leastValueSurf) {
            SDL_Texture* leastValueTex = SDL_CreateTextureFromSurface(screen, leastValueSurf);
            if (leastValueTex) {
                reportLeastSellerValue_.setObj(leastValueTex);
                int w, h;
                SDL_QueryTexture(leastValueTex, nullptr, nullptr, &w, &h);
                reportLeastSellerValue_.setRect(600, 390, w, h);  // Right side, will be adjusted in render
            }
            SDL_FreeSurface(leastValueSurf);
        }
    }
    
    // Update growth (label + value)
    std::string growthLabel = "Tăng trưởng theo kỳ:";
    SDL_Surface* growthLabelSurf = TTF_RenderUTF8_Blended(reportFont36_, growthLabel.c_str(), SDL_Color{0, 0, 0, 255});
    if (growthLabelSurf) {
        SDL_Texture* growthLabelTex = SDL_CreateTextureFromSurface(screen, growthLabelSurf);
        if (growthLabelTex) {
            reportGrowthLabel_.setObj(growthLabelTex);
            int w, h;
            SDL_QueryTexture(growthLabelTex, nullptr, nullptr, &w, &h);
            reportGrowthLabel_.setRect(200, 450, w, h);  // Will be adjusted in render
        }
        SDL_FreeSurface(growthLabelSurf);
    }
    
    std::ostringstream growthValueStream;
    growthValueStream << std::fixed << std::setprecision(0) << growth;
    SDL_Surface* growthValueSurf = TTF_RenderUTF8_Blended(reportFont36_, growthValueStream.str().c_str(), SDL_Color{0, 0, 0, 255});
    if (growthValueSurf) {
        SDL_Texture* growthValueTex = SDL_CreateTextureFromSurface(screen, growthValueSurf);
        if (growthValueTex) {
            reportGrowthValue_.setObj(growthValueTex);
            int w, h;
            SDL_QueryTexture(growthValueTex, nullptr, nullptr, &w, &h);
            reportGrowthValue_.setRect(600, 450, w, h);  // Right side, will be adjusted in render
        }
        SDL_FreeSurface(growthValueSurf);
    }
}

void revenueReportTab::renderReportPopup(SDL_Renderer* des_)
{
    if (!des_ || !reportFont36_) return;
    
    // Render semi-transparent overlay
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 128);
    SDL_Rect overlay = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
    SDL_RenderFillRect(des_, &overlay);
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_NONE);
    
    // Render report template (centered) - use ReportInfo.png
    SDL_Rect templateRect = reportTemplate_.getRect();
    if (templateRect.w == 0 || templateRect.h == 0) {
        // If not loaded, try loading now
        if (!reportTemplate_.loadImg("assets/img/ReportInfo.png", des_)) {
            std::cerr << "[revenueReportTab] Failed to load report template: assets/img/ReportInfo.png" << std::endl;
            // Still render the rest even if image fails - show white box as placeholder
            templateRect = {200, 50, 880, 620};
            SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
            SDL_RenderFillRect(des_, &templateRect);
            SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
            SDL_RenderDrawRect(des_, &templateRect);
        } else {
            templateRect = reportTemplate_.getRect();
        }
    }
    
    int templateX = (SCREEN_WIDTH - templateRect.w) / 2;
    int templateY = (SCREEN_HEIGHT - templateRect.h) / 2;
    reportTemplate_.setRect(templateX, templateY, templateRect.w, templateRect.h);
    reportTemplate_.render(des_);
    
    // Render close button
    if (closeReportButton_) {
        closeReportButton_->render(des_);
    }
    
    // Render text on template with 60px spacing between lines
    // Starting position on template (adjust based on ReportInfo.png layout)
    int startX = templateX + 100;  // Left margin
    int startY = templateY + 150;    // Top margin (first line)
    int lineSpacing = 60;            // 60px between lines
    int rightX = templateX + 600;    // Right side position for values
    
    int currentY = startY;
    
    // Line 1: Time period
    if (reportPeriodText_.getObj()) {
        SDL_Rect rect = reportPeriodText_.getRect();
        rect.x = startX;
        rect.y = currentY;
        SDL_RenderCopy(des_, reportPeriodText_.getObj(), nullptr, &rect);
    }
    currentY += lineSpacing;
    
    // Line 2: Tổng số hóa đơn (label + value)
    if (reportTotalOrdersLabel_.getObj()) {
        SDL_Rect rect = reportTotalOrdersLabel_.getRect();
        rect.x = startX;
        rect.y = currentY;
        SDL_RenderCopy(des_, reportTotalOrdersLabel_.getObj(), nullptr, &rect);
    }
    if (reportTotalOrdersValue_.getObj()) {
        SDL_Rect rect = reportTotalOrdersValue_.getRect();
        rect.x = rightX;
        rect.y = currentY;
        SDL_RenderCopy(des_, reportTotalOrdersValue_.getObj(), nullptr, &rect);
    }
    currentY += lineSpacing;
    
    // Line 3: Tổng số doanh thu (label + value)
    if (reportTotalRevenueLabel_.getObj()) {
        SDL_Rect rect = reportTotalRevenueLabel_.getRect();
        rect.x = startX;
        rect.y = currentY;
        SDL_RenderCopy(des_, reportTotalRevenueLabel_.getObj(), nullptr, &rect);
    }
    if (reportTotalRevenueValue_.getObj()) {
        SDL_Rect rect = reportTotalRevenueValue_.getRect();
        rect.x = rightX;
        rect.y = currentY;
        SDL_RenderCopy(des_, reportTotalRevenueValue_.getObj(), nullptr, &rect);
    }
    currentY += lineSpacing;
    
    // Line 4: Best saler (label + value on right)
    if (reportBestSellerLabel_.getObj()) {
        SDL_Rect rect = reportBestSellerLabel_.getRect();
        rect.x = startX;
        rect.y = currentY;
        SDL_RenderCopy(des_, reportBestSellerLabel_.getObj(), nullptr, &rect);
    }
    if (reportBestSellerValue_.getObj()) {
        SDL_Rect rect = reportBestSellerValue_.getRect();
        rect.x = rightX;
        rect.y = currentY;
        SDL_RenderCopy(des_, reportBestSellerValue_.getObj(), nullptr, &rect);
    }
    currentY += lineSpacing;
    
    // Line 5: Least Saler (label + value on right)
    if (reportLeastSellerLabel_.getObj()) {
        SDL_Rect rect = reportLeastSellerLabel_.getRect();
        rect.x = startX;
        rect.y = currentY;
        SDL_RenderCopy(des_, reportLeastSellerLabel_.getObj(), nullptr, &rect);
    }
    if (reportLeastSellerValue_.getObj()) {
        SDL_Rect rect = reportLeastSellerValue_.getRect();
        rect.x = rightX;
        rect.y = currentY;
        SDL_RenderCopy(des_, reportLeastSellerValue_.getObj(), nullptr, &rect);
    }
    currentY += lineSpacing;
    
    // Line 6: Tăng trưởng theo kỳ (label + value)
    if (reportGrowthLabel_.getObj()) {
        SDL_Rect rect = reportGrowthLabel_.getRect();
        rect.x = startX;
        rect.y = currentY;
        SDL_RenderCopy(des_, reportGrowthLabel_.getObj(), nullptr, &rect);
    }
    if (reportGrowthValue_.getObj()) {
        SDL_Rect rect = reportGrowthValue_.getRect();
        rect.x = rightX;
        rect.y = currentY;
        SDL_RenderCopy(des_, reportGrowthValue_.getObj(), nullptr, &rect);
    }
}

// Waitress Order Tab Implementation
waitressOrderTab::waitressOrderTab(OrderService* orderService, MenuService* menuService)
    : orderService_(orderService), menuService_(menuService), currentPage_(0), itemsPerPage_(5),
      showOrderDetailPopup_(false), currentSelectedOrderId_(-1), lastSearchText_("")
{
    if (screen == nullptr) {
        std::cerr << "[waitressOrderTab] WARNING: screen (renderer) is nullptr!" << std::endl;
        return;
    }
    
    if (!bG_.loadImg("assets/img/BG.png", screen)) {
        std::cerr << "[waitressOrderTab] Failed to load background: assets/img/BG.png" << std::endl;
    }
    
    // Back button (red, top left)
    backButton_ = std::make_unique<Button>(
        20, 20, 60, 50,
        SDL_Color{183, 28, 28, 255},
        SDL_Color{154, 21, 21, 255},
        "<-",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Search input
    searchInput_ = std::make_unique<TextInput>(
        240, 100, 800, 50,
        SDL_Color{255, 255, 255, 255},
        SDL_Color{0, 0, 0, 255},
        "Tìm kiếm đơn",
        font
    );
    
    // Pagination arrows (bottom center)
    leftArrow_ = std::make_unique<Button>(
        580, 650, 60, 60,
        SDL_Color{100, 100, 100, 255},
        SDL_Color{150, 150, 150, 255},
        "<",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    rightArrow_ = std::make_unique<Button>(
        640, 650, 60, 60,
        SDL_Color{100, 100, 100, 255},
        SDL_Color{150, 150, 150, 255},
        ">",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    // Initialize order display arrays (max 5 items per page in 1 column)
    orderIdTexts_.resize(5);
    orderTableTexts_.resize(5);
    orderStatusTexts_.resize(5);
    orderTimeTexts_.resize(5);
    orderDetailButtons_.resize(5);
    orderDoneButtons_.resize(5);
    
    // Initialize order detail popup components
    closeDetailButton_ = std::make_unique<Button>(
        1050, 50, 50, 50,
        SDL_Color{183, 28, 28, 255},
        SDL_Color{154, 21, 21, 255},
        "X",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    doneButton_ = std::make_unique<Button>(
        500, 600, 280, 60,
        SDL_Color{76, 175, 80, 255},
        SDL_Color{56, 142, 60, 255},
        "Done",
        SDL_Color{255, 255, 255, 255},
        font,
        true
    );
    
    detailItemNameTexts_.resize(10);
    detailItemPriceTexts_.resize(10);
    detailItemQuantityTexts_.resize(10);
    
    // Initialize search results
    if (orderService_) {
        updateSearchResults();
        updatePageDisplay();
    }
}

waitressOrderTab::~waitressOrderTab() = default;

void waitressOrderTab::update()
{
    if (!orderService_) return;
    
    // Check if search text has changed
    if (searchInput_) {
        std::string currentText = searchInput_->getText();
        if (currentText != lastSearchText_) {
            lastSearchText_ = currentText;
            updateSearchResults();
            updatePageDisplay();
        }
    }
}

void waitressOrderTab::handleEvent(SDL_Event& e)
{
    if (!orderService_) return;
    
    // Handle search input first
    if (searchInput_) {
        std::string textBefore = searchInput_->getText();
        searchInput_->handleEvent(e);
        std::string textAfter = searchInput_->getText();
        
        // Update search results immediately if text changed
        if (textBefore != textAfter) {
            lastSearchText_ = textAfter;
            updateSearchResults();
            updatePageDisplay();
        }
    }
    
    // Handle back button
    if (backButton_ && backButton_->isClicked(e)) {
        targetTabIndex_ = 0; // Go to home tab
        status_ = DONE;
        return;
    }
    
    // Handle order detail popup
    if (showOrderDetailPopup_) {
        // Update close button position before checking click
        if (closeDetailButton_ && orderService_ && currentSelectedOrderId_ > 0) {
            int itemCount = 0;
            try {
                ::DonHang don = orderService_->layDonHang(currentSelectedOrderId_);
                itemCount = don.getDanhSachMon().size();
            } catch (...) {}
            int popupHeight = 200 + (itemCount * 30) + 50 + 50;
            if (popupHeight < 400) popupHeight = 400;
            if (popupHeight > 650) popupHeight = 650;
            int popupWidth = 880;
            int popupX = (SCREEN_WIDTH - popupWidth) / 2;
            int popupY = (SCREEN_HEIGHT - popupHeight) / 2;
            closeDetailButton_->setRect(popupX + popupWidth - 60, popupY + 10, 50, 50);
            closeDetailButton_->handleEvent(e);
        }
        
        if (closeDetailButton_ && closeDetailButton_->isClicked(e)) {
            showOrderDetailPopup_ = false;
            return;
        }
        
        
        // Close popup if clicking outside (calculate popup rect dynamically)
        if (e.type == SDL_MOUSEBUTTONDOWN) {
            SDL_Point p{e.button.x, e.button.y};
            // Calculate popup size same as in render
            int itemCount = 0;
            if (orderService_ && currentSelectedOrderId_ > 0) {
                try {
                    ::DonHang don = orderService_->layDonHang(currentSelectedOrderId_);
                    itemCount = don.getDanhSachMon().size();
                } catch (...) {}
            }
            int popupHeight = 200 + (itemCount * 30) + 50 + 50;
            if (popupHeight < 400) popupHeight = 400;
            if (popupHeight > 650) popupHeight = 650;
            int popupWidth = 880;
            int popupX = (SCREEN_WIDTH - popupWidth) / 2;
            int popupY = (SCREEN_HEIGHT - popupHeight) / 2;
            SDL_Rect popupRect{popupX, popupY, popupWidth, popupHeight};
            if (!SDL_PointInRect(&p, &popupRect)) {
                showOrderDetailPopup_ = false;
                return;
            }
        }
        return;
    }
    
    // Handle pagination
    int totalPages = getTotalPages();
    if (totalPages > 1) {
        if (leftArrow_ && leftArrow_->isClicked(e)) {
            if (currentPage_ > 0) {
                currentPage_--;
                updatePageDisplay();
            }
        }
        if (rightArrow_ && rightArrow_->isClicked(e)) {
            if (currentPage_ < totalPages - 1) {
                currentPage_++;
                updatePageDisplay();
            }
        }
    }
    
    // Update button hover states first (before checking clicks)
    if (backButton_) backButton_->handleEvent(e);
    if (leftArrow_) leftArrow_->handleEvent(e);
    if (rightArrow_) rightArrow_->handleEvent(e);
    
    // Handle order buttons
    int startIdx = currentPage_ * itemsPerPage_;
    for (int i = 0; i < itemsPerPage_ && (startIdx + i) < (int)filteredOrders_.size(); i++) {
        // Handle events for buttons first
        if (orderDetailButtons_[i]) {
            orderDetailButtons_[i]->handleEvent(e);
        }
        if (orderDoneButtons_[i]) {
            orderDoneButtons_[i]->handleEvent(e);
        }
        
        int orderIdx = startIdx + i;
        const ::DonHang& don = filteredOrders_[orderIdx];
        
        // Extract order ID from maDon (format: "DH123" -> 123)
        int idDon = -1;
        std::string maDon = don.getMaDonHang();
        if (maDon.length() > 2 && maDon.substr(0, 2) == "DH") {
            try {
                idDon = std::stoi(maDon.substr(2));
            } catch (...) {}
        }
        
        if (idDon <= 0) continue;
        
        // Handle detail button ("...")
        if (orderDetailButtons_[i] && orderDetailButtons_[i]->isClicked(e)) {
            currentSelectedOrderId_ = idDon;
            showOrderDetailPopup_ = true;
            updateOrderDetailDisplay();
            return;
        }
        
        // Handle done button
        if (orderDoneButtons_[i] && orderDoneButtons_[i]->isClicked(e)) {
            // Update order status to "Đã hoàn thành"
            orderService_->capNhatTrangThai(idDon, "Đã hoàn thành");
            updateSearchResults();
            updatePageDisplay();
            return;
        }
    }
}

void waitressOrderTab::render(SDL_Renderer* des_, const SDL_Rect* clip)
{
    if (!des_) return;
    
    // Render background
    bG_.render(des_, clip);
    
    // Render back button
    if (backButton_) {
        backButton_->render(des_, clip);
    }
    
    // Render title "PHỤC VỤ ĐƠN HÀNG"
    if (font) {
        SDL_Surface* titleSurf = TTF_RenderUTF8_Blended(font, "PHỤC VỤ ĐƠN HÀNG", SDL_Color{0, 0, 0, 255});
        if (titleSurf) {
            SDL_Texture* titleTex = SDL_CreateTextureFromSurface(des_, titleSurf);
            if (titleTex) {
                int w, h;
                SDL_QueryTexture(titleTex, nullptr, nullptr, &w, &h);
                SDL_Rect titleRect = {SCREEN_WIDTH / 2 - w / 2, 30, w, h};
                SDL_RenderCopy(des_, titleTex, nullptr, &titleRect);
                SDL_DestroyTexture(titleTex);
            }
            SDL_FreeSurface(titleSurf);
        }
    }
    
    // Render search input with background
    if (searchInput_) {
        SDL_Rect searchRect = {240, 100, 800, 50};
        SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
        SDL_RenderFillRect(des_, &searchRect);
        SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
        SDL_RenderDrawRect(des_, &searchRect);
        searchInput_->render(des_);
    }
    
    // Render main panel (red/pink rounded rectangle) - extended down but leave gap at bottom
    SDL_Rect mainPanel = {100, 180, 1080, 500};  // Extended height, leaving ~100px gap from bottom
    SDL_SetRenderDrawColor(des_, 220, 80, 100, 255);  // Red/pink color
    SDL_RenderFillRect(des_, &mainPanel);
    
    // Render order boxes (1 column, 5 rows = 5 orders per page)
    int startIdx = currentPage_ * itemsPerPage_;
    for (int i = 0; i < itemsPerPage_ && (startIdx + i) < (int)filteredOrders_.size(); i++) {
        int x = 120;  // Single column, fixed x position
        int y = 200 + i * 100;   // 5 rows: 200, 300, 400, 500, 600
        
        // Order box (darker red) - full width for single column
        SDL_Rect orderBox = {x, y, 1040, 90};
        SDL_SetRenderDrawColor(des_, 180, 50, 70, 255);  // Darker red
        SDL_RenderFillRect(des_, &orderBox);
        
        // Render order texts
        if (orderIdTexts_[i].getObj()) {
            orderIdTexts_[i].render(des_);
        }
        if (orderTableTexts_[i].getObj()) {
            orderTableTexts_[i].render(des_);
        }
        if (orderStatusTexts_[i].getObj()) {
            orderStatusTexts_[i].render(des_);
        }
        if (orderTimeTexts_[i].getObj()) {
            orderTimeTexts_[i].render(des_);
        }
        
        // Render detail button ("...")
        if (orderDetailButtons_[i]) {
            orderDetailButtons_[i]->render(des_);
        }
        
        // Render done button (only for "Chờ giao đơn" orders)
        if (orderDoneButtons_[i]) {
            orderDoneButtons_[i]->render(des_);
        }
    }
    
    // Render pagination arrows
    int totalPages = getTotalPages();
    if (totalPages > 1) {
        if (leftArrow_) {
            if (currentPage_ == 0) {
                SDL_SetRenderDrawColor(des_, 50, 50, 50, 255);
                SDL_Rect disabledRect = leftArrow_->getRect();
                SDL_RenderFillRect(des_, &disabledRect);
            } else {
                leftArrow_->render(des_, clip);
            }
        }
        if (rightArrow_) {
            if (currentPage_ >= totalPages - 1) {
                SDL_SetRenderDrawColor(des_, 50, 50, 50, 255);
                SDL_Rect disabledRect = rightArrow_->getRect();
                SDL_RenderFillRect(des_, &disabledRect);
            } else {
                rightArrow_->render(des_, clip);
            }
        }
    }
    
    // Render order detail popup if open
    if (showOrderDetailPopup_) {
        renderOrderDetailPopup(des_);
    }
}

void waitressOrderTab::reset()
{
    status_ = DOING;
    showOrderDetailPopup_ = false;
    currentSelectedOrderId_ = -1;
    currentPage_ = 0;
    if (searchInput_) searchInput_->setText("");
    lastSearchText_ = "";
    updateSearchResults();
    updatePageDisplay();
}

void waitressOrderTab::updateSearchResults()
{
    if (!orderService_) return;
    
    filteredOrders_.clear();
    auto allOrders = orderService_->getDanhSachDonHang();
    
    std::string searchLower = lastSearchText_;
    std::transform(searchLower.begin(), searchLower.end(), searchLower.begin(), ::tolower);
    
    for (const auto& don : allOrders) {
        std::string trangThai = don.getTrangThai();
        // Only show orders that are "Chờ giao đơn"
        if (trangThai != "Chờ giao đơn") {
            continue;
        }
        
        // Filter by search text - search in order ID, table, and date
        if (!searchLower.empty()) {
            std::string maDon = don.getMaDonHang();
            std::string maBan = don.getMaBan();
            std::transform(maDon.begin(), maDon.end(), maDon.begin(), ::tolower);
            std::transform(maBan.begin(), maBan.end(), maBan.begin(), ::tolower);
            
            // Format date string for search
            std::string dateStr = "";
            auto ngayTao = don.getNgayTao();
            if (ngayTao.time_since_epoch().count() > 0) {
                auto timeT = std::chrono::system_clock::to_time_t(ngayTao);
                std::tm* localTime = std::localtime(&timeT);
                std::ostringstream oss;
                oss << std::setfill('0') << std::setw(2) << localTime->tm_mday << "/"
                    << std::setw(2) << (localTime->tm_mon + 1) << "/"
                    << (localTime->tm_year + 1900);
                dateStr = oss.str();
                std::transform(dateStr.begin(), dateStr.end(), dateStr.begin(), ::tolower);
            }
            
            // Search in order ID, table, and date
            if (maDon.find(searchLower) == std::string::npos && 
                maBan.find(searchLower) == std::string::npos &&
                dateStr.find(searchLower) == std::string::npos) {
                continue;
            }
        }
        
        filteredOrders_.push_back(don);
    }
    
    // Sort by order ID
    std::sort(filteredOrders_.begin(), filteredOrders_.end(), [](const ::DonHang& a, const ::DonHang& b) {
        return a.getMaDonHang() < b.getMaDonHang();
    });
}

void waitressOrderTab::updatePageDisplay()
{
    if (!screen || !orderService_) return;
    
    int startIdx = currentPage_ * itemsPerPage_;
    
    // Clear all text objects
    for (int i = 0; i < itemsPerPage_; i++) {
        orderIdTexts_[i].free();
        orderTableTexts_[i].free();
        orderStatusTexts_[i].free();
        orderTimeTexts_[i].free();
    }
    
    for (int i = 0; i < itemsPerPage_ && (startIdx + i) < (int)filteredOrders_.size(); i++) {
        int orderIdx = startIdx + i;
        const ::DonHang& don = filteredOrders_[orderIdx];
        
        int x = 120;  // Single column
        int y = 200 + i * 100;  // 5 rows
        
        // Order ID text: "Đơn #1" - horizontal layout
        std::string idText = "Đơn " + don.getMaDonHang();
        SDL_Surface* idSurf = TTF_RenderUTF8_Blended(font, idText.c_str(), SDL_Color{255, 255, 255, 255});
        if (idSurf) {
            SDL_Texture* idTex = SDL_CreateTextureFromSurface(screen, idSurf);
            if (idTex) {
                orderIdTexts_[i].setObj(idTex);
                int w, h;
                SDL_QueryTexture(idTex, nullptr, nullptr, &w, &h);
                orderIdTexts_[i].setRect(x + 20, y + 30, w, h);
            }
            SDL_FreeSurface(idSurf);
        }
        
        // Table text: "Bàn 1" or "TakeAway" - horizontal layout
        std::string tableText = don.getMaBan().empty() ? "TakeAway" : ("Bàn " + don.getMaBan());
        SDL_Surface* tableSurf = TTF_RenderUTF8_Blended(font, tableText.c_str(), SDL_Color{255, 255, 255, 255});
        if (tableSurf) {
            SDL_Texture* tableTex = SDL_CreateTextureFromSurface(screen, tableSurf);
            if (tableTex) {
                orderTableTexts_[i].setObj(tableTex);
                int w, h;
                SDL_QueryTexture(tableTex, nullptr, nullptr, &w, &h);
                orderTableTexts_[i].setRect(x + 200, y + 30, w, h);
            }
            SDL_FreeSurface(tableSurf);
        }
        
        // Status text: "Chờ giao đơn" - horizontal layout
        std::string statusText = don.getTrangThai();
        SDL_Surface* statusSurf = TTF_RenderUTF8_Blended(font, statusText.c_str(), SDL_Color{255, 255, 255, 255});
        if (statusSurf) {
            SDL_Texture* statusTex = SDL_CreateTextureFromSurface(screen, statusSurf);
            if (statusTex) {
                orderStatusTexts_[i].setObj(statusTex);
                int w, h;
                SDL_QueryTexture(statusTex, nullptr, nullptr, &w, &h);
                orderStatusTexts_[i].setRect(x + 400, y + 30, w, h);
            }
            SDL_FreeSurface(statusSurf);
        }
        
        // Time text: "01/10/2025 07:00" - horizontal layout
        std::string timeText = "";
        auto ngayTao = don.getNgayTao();
        if (ngayTao.time_since_epoch().count() > 0) {
            auto timeT = std::chrono::system_clock::to_time_t(ngayTao);
            std::tm* localTime = std::localtime(&timeT);
            std::ostringstream oss;
            oss << std::setfill('0') << std::setw(2) << localTime->tm_mday << "/"
                << std::setw(2) << (localTime->tm_mon + 1) << "/"
                << (localTime->tm_year + 1900) << " "
                << std::setw(2) << localTime->tm_hour << ":"
                << std::setw(2) << localTime->tm_min;
            timeText = oss.str();
        }
        if (!timeText.empty()) {
            SDL_Surface* timeSurf = TTF_RenderUTF8_Blended(font, timeText.c_str(), SDL_Color{255, 255, 255, 255});
            if (timeSurf) {
                SDL_Texture* timeTex = SDL_CreateTextureFromSurface(screen, timeSurf);
                if (timeTex) {
                    orderTimeTexts_[i].setObj(timeTex);
                    int w, h;
                    SDL_QueryTexture(timeTex, nullptr, nullptr, &w, &h);
                    orderTimeTexts_[i].setRect(x + 650, y + 30, w, h);
                }
                SDL_FreeSurface(timeSurf);
            }
        }
        
        // Detail button ("...") - green, top right of order box
        orderDetailButtons_[i] = std::make_unique<Button>(
            x + 1000, y + 10, 30, 30,
            SDL_Color{76, 175, 80, 255},
            SDL_Color{56, 142, 60, 255},
            "...",
            SDL_Color{255, 255, 255, 255},
            font,
            true
        );
        
        // Done button (all orders shown are "Chờ giao đơn") - bottom right
        orderDoneButtons_[i] = std::make_unique<Button>(
            x + 920, y + 50, 100, 30,
            SDL_Color{76, 175, 80, 255},
            SDL_Color{56, 142, 60, 255},
            "Done",
            SDL_Color{255, 255, 255, 255},
            font,
            true
        );
    }
}

void waitressOrderTab::renderOrderDetailPopup(SDL_Renderer* des_)
{
    if (!des_ || !font || currentSelectedOrderId_ <= 0) return;
    
    // Render semi-transparent overlay
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 128);
    SDL_Rect overlay = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
    SDL_RenderFillRect(des_, &overlay);
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_NONE);
    
    // Calculate popup size based on number of items
    int itemCount = 0;
    if (orderService_) {
        try {
            ::DonHang don = orderService_->layDonHang(currentSelectedOrderId_);
            itemCount = don.getDanhSachMon().size();
        } catch (...) {}
    }
    
    // Calculate popup height: header (200px) + items (30px each) + total (50px) + padding (50px)
    int popupHeight = 200 + (itemCount * 30) + 50 + 50;
    if (popupHeight < 400) popupHeight = 400;  // Minimum height
    if (popupHeight > 650) popupHeight = 650;  // Maximum height
    
    // Render popup box (white background) - centered and sized to fit content
    int popupWidth = 880;
    int popupX = (SCREEN_WIDTH - popupWidth) / 2;
    int popupY = (SCREEN_HEIGHT - popupHeight) / 2;
    SDL_Rect popupRect = {popupX, popupY, popupWidth, popupHeight};
    SDL_SetRenderDrawColor(des_, 255, 255, 255, 255);
    SDL_RenderFillRect(des_, &popupRect);
    SDL_SetRenderDrawColor(des_, 0, 0, 0, 255);
    SDL_RenderDrawRect(des_, &popupRect);
    
    // Render close button (positioned at top-right of popup)
    if (closeDetailButton_) {
        // Update close button position to match popup
        SDL_Rect closeBtnRect = {popupX + popupWidth - 60, popupY + 10, 50, 50};
        closeDetailButton_->setRect(closeBtnRect.x, closeBtnRect.y, closeBtnRect.w, closeBtnRect.h);
        closeDetailButton_->render(des_);
    }
    
    // Render order details
    if (detailOrderIdText_.getObj()) {
        detailOrderIdText_.render(des_);
    }
    if (detailTableText_.getObj()) {
        detailTableText_.render(des_);
    }
    
    // Render items
    for (size_t i = 0; i < detailItemNameTexts_.size(); i++) {
        if (detailItemNameTexts_[i].getObj()) {
            detailItemNameTexts_[i].render(des_);
        }
        if (detailItemPriceTexts_[i].getObj()) {
            detailItemPriceTexts_[i].render(des_);
        }
        if (detailItemQuantityTexts_[i].getObj()) {
            detailItemQuantityTexts_[i].render(des_);
        }
    }
    
    // Render total
    if (detailTotalText_.getObj()) {
        detailTotalText_.render(des_);
    }
}

void waitressOrderTab::updateOrderDetailDisplay()
{
    if (!screen || !orderService_ || currentSelectedOrderId_ <= 0) return;
    
    try {
        ::DonHang don = orderService_->layDonHang(currentSelectedOrderId_);
        
        // Clear all detail texts
        detailOrderIdText_.free();
        detailTableText_.free();
        detailTotalText_.free();
        for (size_t i = 0; i < detailItemNameTexts_.size(); i++) {
            detailItemNameTexts_[i].free();
            detailItemPriceTexts_[i].free();
            detailItemQuantityTexts_[i].free();
        }
        
        // Calculate popup position (centered)
        int popupWidth = 880;
        int itemCount = don.getDanhSachMon().size();
        int popupHeight = 200 + (itemCount * 30) + 50 + 50;
        if (popupHeight < 400) popupHeight = 400;
        if (popupHeight > 650) popupHeight = 650;
        int popupX = (SCREEN_WIDTH - popupWidth) / 2;
        int popupY = (SCREEN_HEIGHT - popupHeight) / 2;
        
        // Order ID
        std::string idText = "Đơn: " + don.getMaDonHang();
        SDL_Surface* idSurf = TTF_RenderUTF8_Blended(font, idText.c_str(), SDL_Color{0, 0, 0, 255});
        if (idSurf) {
            SDL_Texture* idTex = SDL_CreateTextureFromSurface(screen, idSurf);
            if (idTex) {
                detailOrderIdText_.setObj(idTex);
                int w, h;
                SDL_QueryTexture(idTex, nullptr, nullptr, &w, &h);
                detailOrderIdText_.setRect(popupX + 20, popupY + 30, w, h);
            }
            SDL_FreeSurface(idSurf);
        }
        
        // Table
        std::string tableText = "Bàn: " + (don.getMaBan().empty() ? "TakeAway" : don.getMaBan());
        SDL_Surface* tableSurf = TTF_RenderUTF8_Blended(font, tableText.c_str(), SDL_Color{0, 0, 0, 255});
        if (tableSurf) {
            SDL_Texture* tableTex = SDL_CreateTextureFromSurface(screen, tableSurf);
            if (tableTex) {
                detailTableText_.setObj(tableTex);
                int w, h;
                SDL_QueryTexture(tableTex, nullptr, nullptr, &w, &h);
                detailTableText_.setRect(popupX + 20, popupY + 60, w, h);
            }
            SDL_FreeSurface(tableSurf);
        }
        
        // Items
        const auto& danhSachMon = don.getDanhSachMon();
        int yPos = popupY + 100;
        for (size_t i = 0; i < danhSachMon.size() && i < detailItemNameTexts_.size(); i++) {
            const auto& mon = danhSachMon[i];
            
            // Name
            std::string nameText = mon.tenMon;
            SDL_Surface* nameSurf = TTF_RenderUTF8_Blended(font, nameText.c_str(), SDL_Color{0, 0, 0, 255});
            if (nameSurf) {
                SDL_Texture* nameTex = SDL_CreateTextureFromSurface(screen, nameSurf);
                if (nameTex) {
                    detailItemNameTexts_[i].setObj(nameTex);
                    int w, h;
                    SDL_QueryTexture(nameTex, nullptr, nullptr, &w, &h);
                    detailItemNameTexts_[i].setRect(popupX + 20, yPos, w, h);
                }
                SDL_FreeSurface(nameSurf);
            }
            
            // Quantity
            std::string qtyText = "x" + std::to_string(mon.soLuong);
            SDL_Surface* qtySurf = TTF_RenderUTF8_Blended(font, qtyText.c_str(), SDL_Color{0, 0, 0, 255});
            if (qtySurf) {
                SDL_Texture* qtyTex = SDL_CreateTextureFromSurface(screen, qtySurf);
                if (qtyTex) {
                    detailItemQuantityTexts_[i].setObj(qtyTex);
                    int w, h;
                    SDL_QueryTexture(qtyTex, nullptr, nullptr, &w, &h);
                    detailItemQuantityTexts_[i].setRect(popupX + 300, yPos, w, h);
                }
                SDL_FreeSurface(qtySurf);
            }
            
            // Price
            std::ostringstream priceStream;
            priceStream << std::fixed << std::setprecision(0) << (mon.gia * mon.soLuong) << " VND";
            SDL_Surface* priceSurf = TTF_RenderUTF8_Blended(font, priceStream.str().c_str(), SDL_Color{0, 0, 0, 255});
            if (priceSurf) {
                SDL_Texture* priceTex = SDL_CreateTextureFromSurface(screen, priceSurf);
                if (priceTex) {
                    detailItemPriceTexts_[i].setObj(priceTex);
                    int w, h;
                    SDL_QueryTexture(priceTex, nullptr, nullptr, &w, &h);
                    detailItemPriceTexts_[i].setRect(popupX + 400, yPos, w, h);
                }
                SDL_FreeSurface(priceSurf);
            }
            
            yPos += 30;
        }
        
        // Total
        std::ostringstream totalStream;
        totalStream << "Tổng: " << std::fixed << std::setprecision(0) << don.tinhTongTien() << " VND";
        SDL_Surface* totalSurf = TTF_RenderUTF8_Blended(font, totalStream.str().c_str(), SDL_Color{0, 0, 0, 255});
        if (totalSurf) {
            SDL_Texture* totalTex = SDL_CreateTextureFromSurface(screen, totalSurf);
            if (totalTex) {
                detailTotalText_.setObj(totalTex);
                int w, h;
                SDL_QueryTexture(totalTex, nullptr, nullptr, &w, &h);
                detailTotalText_.setRect(popupX + 20, yPos + 20, w, h);
            }
            SDL_FreeSurface(totalSurf);
        }
    } catch (const std::exception& e) {
        std::cerr << "[waitressOrderTab] Error updating order detail: " << e.what() << std::endl;
    }
}

int waitressOrderTab::getTotalPages() const
{
    if (filteredOrders_.empty()) return 1;
    return (filteredOrders_.size() + itemsPerPage_ - 1) / itemsPerPage_;
}

void waitressOrderTab::renderColorfulBackground(SDL_Renderer* des_)
{
    // Render colorful splashes background
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_BLEND);
    
    // Yellow splash (right side)
    SDL_SetRenderDrawColor(des_, 255, 235, 59, 200);
    SDL_Rect yellowSplash = {800, 0, 480, 300};
    SDL_RenderFillRect(des_, &yellowSplash);
    
    // Orange splash (top left)
    SDL_SetRenderDrawColor(des_, 255, 152, 0, 200);
    SDL_Rect orangeSplash = {0, 0, 400, 250};
    SDL_RenderFillRect(des_, &orangeSplash);
    
    // Red splash (top right)
    SDL_SetRenderDrawColor(des_, 244, 67, 54, 200);
    SDL_Rect redSplash = {1000, 50, 280, 200};
    SDL_RenderFillRect(des_, &redSplash);
    
    // Green splash (bottom left)
    SDL_SetRenderDrawColor(des_, 76, 175, 80, 200);
    SDL_Rect greenSplash = {0, 500, 350, 220};
    SDL_RenderFillRect(des_, &greenSplash);
    
    SDL_SetRenderDrawBlendMode(des_, SDL_BLENDMODE_NONE);
}

