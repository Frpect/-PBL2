#ifndef FUNCTION_STATE_H
#define FUNCTION_STATE_H

#include"State.h"
#include"FunctionTabs.h"
#include"BaseObject.h"

class MenuService;
class OrderService;
class AuthService;
class ReportService;
class TableService;

namespace Repo {
    class UserRepo;
    class MenuRepo;
}

class FunctionState : public State {
public:
    FunctionState(MenuService* menuService = nullptr, OrderService* orderService = nullptr, AuthService* authService = nullptr, roleStaff initialRole = Cashier, Repo::UserRepo* userRepo = nullptr, Repo::MenuRepo* menuRepo = nullptr, ReportService* reportService = nullptr, TableService* tableService = nullptr);
    virtual ~FunctionState();
    virtual void handleEvent(SDL_Event& e) override;
    virtual void update() override;
    virtual void render(SDL_Renderer* des_, const SDL_Rect* clip = nullptr) override;
    
    // Transition methods
    bool shouldReturnToLogin() const { return shouldReturnToLogin_; }
    void resetReturnFlag() { shouldReturnToLogin_ = false; }
    
protected:    
    roleStaff identity_;
    MenuService* menuService_;
    OrderService* orderService_;
    AuthService* authService_;
    Repo::UserRepo* userRepo_;
    Repo::MenuRepo* menuRepo_;
    ReportService* reportService_;
    TableService* tableService_;
    bool shouldReturnToLogin_;
    
    // Personal info display
    void renderPersonalInfo(SDL_Renderer* des_);
    BaseObject infoTemplate_;  // InfoS.png or InfoG.png template
};
#endif