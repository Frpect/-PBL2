#ifndef TEXT_INPUT_H
#define TEXT_INPUT_H

#include "BaseObject.h"
#include <string>

class TextInput : public BaseObject
{
public:
    TextInput(int x, int y, int w, int h,
              SDL_Color text, SDL_Color placeHolder,
              const std::string& placeholder = "",
              bool passwordMode = false);
    ~TextInput();

    void handleEvent(SDL_Event& e);
    void render(SDL_Renderer* des_);

    void setFocus(bool focused);
    bool isFocused() const { return focused_; }

    void setText(const std::string& text);
    const std::string& getText() const { return text_; }

    void setPlaceholder(const std::string& text);//Cai chu nhap mo truoc khi nhap ND vao
    void setPasswordMode(bool enabled);
    void setNumericMode(bool enabled) { numericMode_ = enabled; }
    void setMaxLength(size_t len) { maxLength_ = len; }
    bool isValidPhoneNumber() const; // Check if text is exactly 10 digits

private:
    void rebuildTexture(SDL_Renderer* des_);
    std::string getDisplayText() const;

private:
    std::string text_;
    std::string placeholder_;
    bool focused_;
    bool passwordMode_;//Password mode dang loi
    bool numericMode_; // Numeric-only mode
    size_t maxLength_;
    int padding_;

    SDL_Texture* textTexture_;
    int textW_;
    int textH_;

    SDL_Color textColor_;
    SDL_Color placeholderColor_;
    
    // Cursor blink effect
    Uint32 cursorBlinkStartTime_;
    static const Uint32 CURSOR_BLINK_INTERVAL_MS = 500;  // 500ms on, 500ms off
};

#endif

