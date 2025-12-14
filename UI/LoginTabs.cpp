#include "LoginTabs.h"
#include "TextInput.h"
//HomeTab
HomeTab::HomeTab()//load cac image, bg vao truoc
{
    if (!bG_.loadImg("assets/img/HomeTab.png",screen)) {
        std::cerr << "[HomeTab] Failed to load background image: assets/img/HomeTab.png" << std::endl;
    }
    
    buttons_.push_back(std::make_unique<Button>(
        282,537,210,73,
        SDL_Color{183, 28, 28,255},
        SDL_Color{154, 21, 21,255},
        "Đăng Nhập",
        SDL_Color{(255), (255), (255), (255)},
        font));
}
HomeTab::~HomeTab()=default;
void HomeTab::update()
{

}
void HomeTab::handleEvent(SDL_Event& e) 
{
    for(int i=0;i<buttons_.size();i++)
    {
        buttons_[i]->handleEvent(e);
        if(buttons_[i]->isClicked(e))
        {
            status_=DONE;
        }
    }
}
void HomeTab::render(SDL_Renderer* des_, const SDL_Rect* clip) {
    bG_.render(des_);
    for (auto& btn : buttons_) btn->render(des_);
}
void HomeTab::reset()
{
    status_ = DOING;
}



//ROLETAB
RoleTab::RoleTab()
{
    if (!bG_.loadImg("assets/img/RoleTab.png", screen)) {
        std::cerr << "[RoleTab] Failed to load background image: assets/img/RoleTab.png" << std::endl;
    }

    buttons_.push_back(std::make_unique<Button>(
        450, 450, 160, 110,
        SDL_Color{249, 168, 37, 255},
        SDL_Color{255, 183, 5, 255},
        "Guest",
        SDL_Color{255, 255, 255, 255},
        font));

    buttons_.push_back(std::make_unique<Button>(
        727, 451, 160, 110,
        SDL_Color{249, 168, 37, 255},
        SDL_Color{255, 183, 5, 255},
        "Staff",
        SDL_Color{255, 255, 255, 255},
        font));
 
    auto btn = std::make_unique<Button2>(
    "assets/img/ExitButton.png",
    "assets/img/HExitButton.png",
    screen,
    1170, 625,
    "",
    SDL_Color{255, 255, 255, 255},
    font);

    buttons_.push_back(std::move(btn));     
}//load cac image, bg vao s
RoleTab::~RoleTab()=default;
void RoleTab::render(SDL_Renderer* des_, const SDL_Rect* clip) {
    bG_.render(des_);
    for (auto& btn : buttons_) btn->render(des_);
}
void RoleTab::update()
{

}
void RoleTab::handleEvent(SDL_Event& e) 
{
    for(int i=0;i<buttons_.size();i++)
    {
        buttons_[i]->handleEvent(e);
        if(buttons_[i]->isClicked(e))
        {           
            if(i==0) LoginState::identity_=GUEST;
            else if(i==1) LoginState::identity_=STAFF;
            auto* exitBtn = dynamic_cast<Button2*>(buttons_[i].get());
            if (exitBtn) {
                status_ = BACK;  
                reset();
            } else {
                status_ = DONE;  
            }                 
        }
    }
}
void RoleTab::reset()
{
    LoginState::identity_ = GUEST;    
}

//LoginTab

LoginTab::LoginTab()
{
    // Load background for Staff
    if (!bG_.loadImg("assets/img/LoginTab.png",screen)) {
        std::cerr << "[LoginTab] Failed to load background image: assets/img/LoginTab.png" << std::endl;
    }
    // Load background for Guest
    if (!guestBG_.loadImg("assets/img/GLoginTab.png",screen)) {
        std::cerr << "[LoginTab] Failed to load background image: assets/img/GLoginTab.png" << std::endl;
    }
    // Inputs for Staff (username + password)
    usernameInput_ = std::make_unique<TextInput>(460, 365, 380, 48, SDL_Color{0,0,0,255}, SDL_Color{0,0,0,255}, "Tên đăng nhập", false);
    passwordInput_ = std::make_unique<TextInput>(460, 490, 380, 48, SDL_Color{0,0,0,255}, SDL_Color{0,0,0,255},"Mật khẩu", false);
    
    // Input for Guest (phone number only, positioned at 481, 422 to align with white bar)
    phoneInput_ = std::make_unique<TextInput>(481, 415, 380, 48, SDL_Color{0,0,0,255}, SDL_Color{0,0,0,255}, "Số Điện Thoại", false);
    // Set phone input to numeric mode with max length 10
    if (phoneInput_) {
        phoneInput_->setNumericMode(true);
        phoneInput_->setMaxLength(10);
    }
    
    auto btn = std::make_unique<Button2>(
    "assets/img/ExitButton.png",
    "assets/img/HExitButton.png",
    screen,
    1170, 625,
    "",
    SDL_Color{0,0,0,255},
    font);  
    buttons_.push_back(std::move(btn)); 
    buttons_.push_back(std::make_unique<Button>(
        430, 550, 470, 70,
        SDL_Color{249, 168, 37, 255},
        SDL_Color{255, 183, 5, 255},
        "LOGIN",
        SDL_Color{255, 255, 255, 255},
        font)); 

}//load cac image, bg vao truoc
LoginTab::~LoginTab()=default;
void LoginTab::render(SDL_Renderer* des_, const SDL_Rect* clip) {
    // Render background based on identity (Guest or Staff)
    if (LoginState::identity_ == GUEST) {
        guestBG_.render(des_);
    } else {
        bG_.render(des_);
    }
    
    // Render inputs based on identity (Guest or Staff)
    if (LoginState::identity_ == GUEST) {
        // Guest: only show phone input
        if (phoneInput_) phoneInput_->render(des_);
    } else {
        // Staff: show username and password inputs
        if (usernameInput_) usernameInput_->render(des_);
        if (passwordInput_) passwordInput_->render(des_);
    }
    
    for (auto& btn : buttons_) btn->render(des_);
}
void LoginTab::update()
{

}
void LoginTab::handleEvent(SDL_Event& e) 
{
    // Track previous focus state to detect changes
    bool hadFocusedInput = false;
    if (LoginState::identity_ == GUEST) {
        hadFocusedInput = phoneInput_ && phoneInput_->isFocused();
    } else {
        hadFocusedInput = (usernameInput_ && usernameInput_->isFocused()) ||
                          (passwordInput_ && passwordInput_->isFocused());
    }
    
    // Handle inputs based on identity
    // Only handle click events first to set focus correctly
    if (e.type == SDL_MOUSEBUTTONDOWN) {
        SDL_Point p{e.button.x, e.button.y};
        
        if (LoginState::identity_ == GUEST) {
            // Guest: only handle phone input
            if (phoneInput_) {
                SDL_Rect phoneRect = phoneInput_->getRect();
                bool phoneFocused = SDL_PointInRect(&p, &phoneRect);
                phoneInput_->setFocus(phoneFocused);
                
                // Manage SDL text input based on focus state
                if (phoneFocused) {
                    SDL_StartTextInput();
                } else {
                    SDL_StopTextInput();
                }
            }
        } else {
            // Staff: handle username and password inputs - only one can be focused at a time
            if (usernameInput_ && passwordInput_) {
                SDL_Rect userRect = usernameInput_->getRect();
                SDL_Rect passRect = passwordInput_->getRect();
                bool userFocused = SDL_PointInRect(&p, &userRect);
                bool passFocused = SDL_PointInRect(&p, &passRect);
                
                // Only one can be focused at a time
                if (userFocused) {
                    usernameInput_->setFocus(true);
                    passwordInput_->setFocus(false);
                    SDL_StartTextInput();  // Start text input when an input gets focus
                } else if (passFocused) {
                    usernameInput_->setFocus(false);
                    passwordInput_->setFocus(true);
                    SDL_StartTextInput();  // Start text input when an input gets focus
                } else {
                    // Clicked outside both inputs - unfocus both
                    usernameInput_->setFocus(false);
                    passwordInput_->setFocus(false);
                    SDL_StopTextInput();  // Stop text input when no input is focused
                }
            }
        }
    }
    
    // Then handle events for focused inputs
    if (LoginState::identity_ == GUEST) {
        // Guest: only handle phone input
        if (phoneInput_ && phoneInput_->isFocused()) {
            phoneInput_->handleEvent(e);
        }
    } else {
        // Staff: handle username and password inputs - only process events for the focused one
        if (usernameInput_ && usernameInput_->isFocused()) {
            usernameInput_->handleEvent(e);
        }
        if (passwordInput_ && passwordInput_->isFocused()) {
            passwordInput_->handleEvent(e);
        }
    }
    
    // Ensure SDL text input is active if any input is focused
    // This handles cases where focus might be set programmatically
    bool hasFocusedInput = false;
    if (LoginState::identity_ == GUEST) {
        hasFocusedInput = phoneInput_ && phoneInput_->isFocused();
    } else {
        hasFocusedInput = (usernameInput_ && usernameInput_->isFocused()) ||
                          (passwordInput_ && passwordInput_->isFocused());
    }
    
    // Only change SDL text input state if it actually changed
    if (hasFocusedInput && !hadFocusedInput) {
        SDL_StartTextInput();
    } else if (!hasFocusedInput && hadFocusedInput) {
        SDL_StopTextInput();
    }

    if (e.type == SDL_KEYDOWN)
    {
        if (e.key.keysym.sym == SDLK_RETURN)
        {
            // For Guest login, validate phone number before allowing submit
            if (LoginState::identity_ == GUEST && phoneInput_) {
                if (!phoneInput_->isValidPhoneNumber()) {
                    // Invalid phone - don't allow submit
                    return;
                }
            }
            status_ = DONE;
        }
        else if (e.key.keysym.sym == SDLK_ESCAPE)
        {
            status_ = BACK;
        }
    }
    for(int i=0;i<buttons_.size();i++)
    {
        buttons_[i]->handleEvent(e);
        if(buttons_[i]->isClicked(e))
        {                        
            auto* exitBtn = dynamic_cast<Button2*>(buttons_[i].get());
            if (exitBtn) {
                status_ = BACK;  
                reset();
            } else {
                // Login button clicked - validate phone for Guest before allowing submit
                if (LoginState::identity_ == GUEST && phoneInput_) {
                    if (!phoneInput_->isValidPhoneNumber()) {
                        // Invalid phone - don't allow submit
                        return;
                    }
                }
                status_ = DONE;  
            }                 
        }
    }
    
}
void LoginTab::reset()
{
    if (usernameInput_) {
        usernameInput_->setText("");
        usernameInput_->setFocus(false);
    }
    if (passwordInput_) {
        passwordInput_->setText("");
        passwordInput_->setFocus(false);
    }
    if (phoneInput_) {
        phoneInput_->setText("");
        phoneInput_->setFocus(false);
    }    
}


// Reset functions

