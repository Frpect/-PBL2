#include "TextInput.h"
#include "Common.h"

TextInput::TextInput(int x, int y, int w, int h,
                     SDL_Color text, 
                     SDL_Color placeHolder,
                     const std::string& placeholder,                     
                     bool passwordMode)
{
    rect_.x = x;
    rect_.y = y;
    rect_.w = w;
    rect_.h = h;

    placeholder_ = placeholder;
    passwordMode_ = passwordMode;
    numericMode_ = false;
    focused_ = false;
    maxLength_ = 64;
    padding_ = 10;

    textTexture_ = nullptr;
    textW_ = 0;
    textH_ = 0;

    textColor_ = text;
    placeholderColor_ = placeHolder;
    
    cursorBlinkStartTime_ = SDL_GetTicks();
}

TextInput::~TextInput()
{
    if (textTexture_)
    {
        SDL_DestroyTexture(textTexture_);
        textTexture_ = nullptr;
    }
}

void TextInput::setFocus(bool focused)
{
    if (focused_ == focused) return;
    focused_ = focused;
    if (focused_) {
        // Don't call SDL_StartTextInput() here - let parent manage it
        // This prevents conflicts when switching between multiple TextInputs
        cursorBlinkStartTime_ = SDL_GetTicks();  // Reset blink timer when focused
    }
    // Don't call SDL_StopTextInput() here - let parent manage it
}

void TextInput::setText(const std::string& text)
{
    text_ = text;
}

void TextInput::setPlaceholder(const std::string& text)
{
    placeholder_ = text;
}

void TextInput::setPasswordMode(bool enabled)
{
    passwordMode_ = enabled;
}

bool TextInput::isValidPhoneNumber() const
{
    // Check if text is exactly 10 digits
    if (text_.length() != 10) return false;
    
    for (char c : text_)
    {
        if (c < '0' || c > '9') return false;
    }
    
    return true;
}

std::string TextInput::getDisplayText() const
{
    // Don't show placeholder when focused (even if text is empty)
    if (focused_ && text_.empty())
    {
        return "";
    }
    
    if (!text_.empty())
    {
        if (passwordMode_)
        {
            return std::string(text_.size(), '*');
        }
        return text_;
    }
    return placeholder_;
}

void TextInput::rebuildTexture(SDL_Renderer* des_)
{
    if (!font) return;

    if (textTexture_)
    {
        SDL_DestroyTexture(textTexture_);
        textTexture_ = nullptr;
    }

    std::string display = getDisplayText();
    
    // If display text is empty or only whitespace, don't render (or render placeholder)
    if (display.empty())
    {
        textW_ = 0;
        textH_ = 0;
        return;
    }
    
    SDL_Color color = text_.empty() ? placeholderColor_ : textColor_;

    // Use TTF_RenderUTF8_Blended for proper UTF-8 support (including Vietnamese characters)
    SDL_Surface* surface = TTF_RenderUTF8_Blended(font, display.c_str(), color);
    if (!surface)
    {
        // Check if it's just a "zero width" warning (can happen with empty/whitespace strings)
        std::string error = TTF_GetError();
        if (error.find("zero width") != std::string::npos || error.find("Text has zero width") != std::string::npos)
        {
            // This is expected for empty strings, just set dimensions to 0
            textW_ = 0;
            textH_ = 0;
            return;
        }
        // For other errors, log but don't crash
        std::cerr << "[TextInput] Failed to render text: " << error << std::endl;
        textW_ = 0;
        textH_ = 0;
        return;
    }

    textTexture_ = SDL_CreateTextureFromSurface(des_, surface);
    if (!textTexture_)
    {
        std::cerr << "[TextInput] Failed to create texture: " << SDL_GetError() << std::endl;
        SDL_FreeSurface(surface);
        textW_ = 0;
        textH_ = 0;
        return;
    }
    
    textW_ = surface->w;
    textH_ = surface->h;
    SDL_FreeSurface(surface);
}

void TextInput::handleEvent(SDL_Event& e)
{
    // Don't handle click events here - let parent handle focus management
    // This prevents conflicts when multiple TextInputs are managed together
    // The parent will call setFocus() explicitly based on click position
    
    if (!focused_) return;

    if (e.type == SDL_TEXTINPUT)
    {
        if (text_.size() < maxLength_)
        {
            std::string input = e.text.text;
            
            // If numeric mode is enabled, filter to only allow digits 0-9
            if (numericMode_)
            {
                // Check if all characters in input are digits
                bool allDigits = true;
                for (char c : input)
                {
                    if (c < '0' || c > '9')
                    {
                        allDigits = false;
                        break;
                    }
                }
                // Only add if all characters are digits
                if (allDigits)
                {
                    text_ += input;
                }
            }
            else
            {
                // Normal mode: accept all input
                text_ += input;
            }
            
            // Force texture rebuild on next render
            if (textTexture_) {
                SDL_DestroyTexture(textTexture_);
                textTexture_ = nullptr;
            }
        }
    }
    else if (e.type == SDL_KEYDOWN)
    {
        if (e.key.keysym.sym == SDLK_BACKSPACE)
        {
            if (!text_.empty()) {
                text_.pop_back();
                // Force texture rebuild on next render
                if (textTexture_) {
                    SDL_DestroyTexture(textTexture_);
                    textTexture_ = nullptr;
                }
            }
        }
    }
}

void TextInput::render(SDL_Renderer* des_)
{
    rebuildTexture(des_);
    if (textTexture_ && textW_ > 0 && textH_ > 0)
    {
        SDL_Rect dst{ rect_.x + padding_, rect_.y + (rect_.h - textH_) / 2, textW_, textH_ };
        SDL_RenderCopy(des_, textTexture_, nullptr, &dst);
    }
    
    // Render blinking cursor when focused
    if (focused_)
    {
        Uint32 currentTime = SDL_GetTicks();
        Uint32 elapsedTime = currentTime - cursorBlinkStartTime_;
        
        // Blink: show cursor for first half of interval, hide for second half
        bool showCursor = (elapsedTime % (CURSOR_BLINK_INTERVAL_MS * 2)) < CURSOR_BLINK_INTERVAL_MS;
        
        if (showCursor)
        {
            // Calculate cursor position (at end of text, or at start if text is empty)
            int cursorX = rect_.x + padding_;
            if (textTexture_ && textW_ > 0)
            {
                cursorX += textW_;
            }
            
            // Draw cursor as a vertical line
            int cursorHeight = textH_ > 0 ? textH_ : static_cast<int>(rect_.h * 0.6);  // Use text height, or 60% of input height
            int cursorY = rect_.y + (rect_.h - cursorHeight) / 2;
            
            SDL_SetRenderDrawColor(des_, textColor_.r, textColor_.g, textColor_.b, textColor_.a);
            SDL_RenderDrawLine(des_, cursorX, cursorY, cursorX, cursorY + cursorHeight);
            // Draw a thicker line by drawing adjacent pixels
            SDL_RenderDrawLine(des_, cursorX + 1, cursorY, cursorX + 1, cursorY + cursorHeight);
        }
    }
}


