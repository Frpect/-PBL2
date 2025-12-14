#ifndef LOGIN_STATE_H
#define LOGIN_STATE_H
#include "State.h"
#include "Button.h"
#include"LoginTabs.h"
#include "FunctionTabs.h"

// Forward declaration
class AuthService;

enum LoginRole {// Cac hang so dai dien cho tung phase (renamed to avoid conflict with User::Role)
    GUEST,       // Trang chủ
    STAFF
};

enum NextState {
    STAY_IN_LOGIN,
    GO_TO_FUNCTION
};

class LoginState : public State {
public:
    LoginState();
    LoginState(AuthService* authService);
    virtual ~LoginState();
    virtual void handleEvent(SDL_Event& e) override;
    virtual void update() override;
    virtual void render(SDL_Renderer* des_, const SDL_Rect* clip = nullptr) override; 
    
    static LoginRole identity_;  // Made static so RoleTab can access it
    
    // Transition methods
    bool shouldTransition() const { return nextState_ == GO_TO_FUNCTION; }
    NextState getNextState() const { return nextState_; }
    roleStaff getStaffRole() const { return staffRole_; }
    void resetTransition() { nextState_ = STAY_IN_LOGIN; }
    void setAuthService(AuthService* authService) { authService_ = authService; }
    
    // Reset LoginState to initial state
    void reset();
    
protected:    
    int currentTab_;
    friend class RoleTab;
    std::vector<std::unique_ptr<Tab>> tabs_;
    
    // Transition state
    NextState nextState_;
    roleStaff staffRole_;
    AuthService* authService_;
};
#endif
