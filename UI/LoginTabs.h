#ifndef LOGIN_TAB_H
#define LOGIN_TAB_H

#include"Tab.h"
#include"BaseObject.h"
#include"Button.h"
#include"LoginState.h"
#include<vector>
class TextInput;



class HomeTab : public Tab
{
public:
    HomeTab();//load cac image, bg vao truoc
    ~HomeTab();
    void handleEvent(SDL_Event& e);//Handle event cua button
    void update() override;
    void render(SDL_Renderer* des_, const SDL_Rect* clip = nullptr) override;//Render het ra - truyen tham so vi tri
    void reset(); // Reset tab state
protected:            
};

class RoleTab : public Tab
{
public:
    RoleTab();//load cac image, bg vao truoc
    ~RoleTab();
    void handleEvent(SDL_Event& e) override;//Handle event cua button
    void update() override;
    void render(SDL_Renderer* des_, const SDL_Rect* clip = nullptr) override;//Render het ra - truyen tham so vi tri
    void reset(); // Reset identity and tab state
protected:    
      
    
};
class LoginTab : public Tab
{
public:
    LoginTab();//load cac image, bg vao truoc
    ~LoginTab();
    void handleEvent(SDL_Event& e) override;//Handle event cua button
    void update() override;
    void render(SDL_Renderer* des_, const SDL_Rect* clip = nullptr) override;//Render het ra - truyen tham so vi tri
    void reset(); // Reset text inputs and tab state
    friend class LoginState;  // Allow LoginState to access protected members
protected:            
    std::unique_ptr<TextInput> usernameInput_;  // For Staff
    std::unique_ptr<TextInput> passwordInput_;   // For Staff
    std::unique_ptr<TextInput> phoneInput_;      // For Guest
    BaseObject guestBG_;  // Background for Guest login
};
#endif
