#include "LoginState.h"
#include "AuthService.h"
#include "User.h"
#include "ThuNgan.h"
#include "PhucVu.h"
#include "NhanVienBep.h"
#include "QuanLy.h"
#include "TextInput.h"

// Define static member
LoginRole LoginState::identity_ = GUEST;

// Helper function to map User type to roleStaff enum
// Role mapping: 0=Guest, 1=Cashier, 2=Waitress, 3=Chef, 4=Manager
static roleStaff mapUserToRoleStaff(User* user) {
    if(!user) return Guest; // Default to Guest if no user
    
    QuanLy* quanLy = dynamic_cast<QuanLy*>(user);
    if(quanLy) {
        return Maneger;  // 4 = Manager
    }
    
    NhanVienBep* nhanVienBep = dynamic_cast<NhanVienBep*>(user);
    if(nhanVienBep) {
        return Chef;  // 3 = Chef
    }
    
    ThuNgan* thuNgan = dynamic_cast<ThuNgan*>(user);
    if(thuNgan) {
        return Cashier;  // 1 = Cashier (ThuNgan)
    }
    
    PhucVu* phucVu = dynamic_cast<PhucVu*>(user);
    if(phucVu) {
        return Waitress;  // 2 = Waitress (PhucVu)
    }
    
    // Default to Guest if type unknown
    return Guest;
}

LoginState::LoginState() : nextState_(STAY_IN_LOGIN), staffRole_(Guest), authService_(nullptr)
{
    tabs_.push_back(std::make_unique<HomeTab>());   // 0
    tabs_.push_back(std::make_unique<RoleTab>());   // 1
    tabs_.push_back(std::make_unique<LoginTab>());  // 2
    currentTab_=0;
}

LoginState::LoginState(AuthService* authService) : nextState_(STAY_IN_LOGIN), staffRole_(Guest), authService_(authService)
{
    tabs_.push_back(std::make_unique<HomeTab>());   // 0
    tabs_.push_back(std::make_unique<RoleTab>());   // 1
    tabs_.push_back(std::make_unique<LoginTab>());  // 2
    currentTab_=0;
}

LoginState::~LoginState()=default;

void LoginState::handleEvent(SDL_Event& e)
{
    if(currentTab_==0)
    {
        tabs_[currentTab_]->handleEvent(e);
        if(tabs_[currentTab_]->status_==DONE) currentTab_++;               
    }
    else if(currentTab_==1)
    {        
        tabs_[currentTab_]->handleEvent(e);
        if(tabs_[currentTab_]->buttons_[0]->isClicked(e)) {
            identity_=GUEST;
            // Guest selected - go to LoginTab (not directly to FunctionState)
        }
        else if(tabs_[currentTab_]->buttons_[1]->isClicked(e)) {
            identity_=STAFF;
        }            
        if(tabs_[currentTab_]->status_==DONE) {
            // Both Guest and Staff go to LoginTab
            currentTab_++;
        }
        else if(tabs_[currentTab_]->status_==BACK)
        {   
            tabs_[currentTab_]->status_=DOING;
            currentTab_--;   
            tabs_[currentTab_]->status_=DOING;
        }
    }
    else  // currentTab_ == 2 (LoginTab)
    {
        tabs_[currentTab_]->handleEvent(e);
        
        // Check if LOGIN button was clicked
        if(tabs_[currentTab_]->status_==DONE) {
            LoginTab* loginTab = dynamic_cast<LoginTab*>(tabs_[currentTab_].get());
            
            if(identity_ == STAFF && authService_) {
                // Staff login: username + password
                if(loginTab && loginTab->usernameInput_ && loginTab->passwordInput_) {
                    std::string username = loginTab->usernameInput_->getText();
                    std::string password = loginTab->passwordInput_->getText();
                    
                    User* user = authService_->login(username, password);
                    if(user) {
                        // Login successful - determine roleStaff using helper function
                        staffRole_ = mapUserToRoleStaff(user);
                        
                        nextState_ = GO_TO_FUNCTION;
                        // Don't advance tab, let main loop handle transition
                    } else {
                        // Login failed - reset status to allow retry
                        tabs_[currentTab_]->status_ = DOING;
                        // TODO: Could add error message display here
                        std::cerr << "[LoginState] Login failed for username: " << username << std::endl;
                    }
                }
            } else if(identity_ == GUEST && authService_) {
                // Guest login: phone number only
                if(loginTab && loginTab->phoneInput_) {
                    std::string phone = loginTab->phoneInput_->getText();
                    
                    // Validate phone number: must be exactly 10 digits
                    if (!loginTab->phoneInput_->isValidPhoneNumber()) {
                        // Invalid phone number - reset status to allow retry
                        tabs_[currentTab_]->status_ = DOING;
                        std::cerr << "[LoginState] Invalid phone number (must be exactly 10 digits): " << phone << std::endl;
                        return; // Don't proceed with login
                    }
                    
                    User* user = authService_->loginByPhone(phone);
                    if(user) {
                        // Login successful - Guest role
                        staffRole_ = Guest;
                        nextState_ = GO_TO_FUNCTION;
                        // Don't advance tab, let main loop handle transition
                    } else {
                        // Login failed - reset status to allow retry
                        tabs_[currentTab_]->status_ = DOING;
                        std::cerr << "[LoginState] Login failed for phone: " << phone << std::endl;
                    }
                }
            }
        }
        else if(tabs_[currentTab_]->status_==BACK)
        {   
            tabs_[currentTab_]->status_=DOING;
            currentTab_--;   
            tabs_[currentTab_]->status_=DOING;
        }
    }
}

void LoginState::update()
{

};
void LoginState::render(SDL_Renderer* des_,const SDL_Rect* clip)
{
    tabs_[currentTab_]->render(des_);
};

void LoginState::reset()
{
    // Reset to initial state
    currentTab_ = 0;
    nextState_ = STAY_IN_LOGIN;
    staffRole_ = Cashier;
    identity_ = GUEST;
    
    // Reset all tabs
    for(auto& tab : tabs_) {
        if(tab) {
            tab->status_ = DOING;
            // Call reset on tabs that have it
            HomeTab* homeTab = dynamic_cast<HomeTab*>(tab.get());
            if(homeTab) homeTab->reset();
            
            RoleTab* roleTab = dynamic_cast<RoleTab*>(tab.get());
            if(roleTab) roleTab->reset();
            
            LoginTab* loginTab = dynamic_cast<LoginTab*>(tab.get());
            if(loginTab) loginTab->reset();
        }
    }
}
