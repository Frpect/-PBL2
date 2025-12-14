#include "BaseObject.h"

BaseObject::BaseObject()
{
    obj_=nullptr;
    rect_.x=0;
    rect_.y=0;
    rect_.w=0;
    rect_.h=0;    
}

BaseObject::BaseObject(int x, int y, int w, int h, 
                       const std::string& imagePath, 
                       SDL_Renderer* renderer)
{
    obj_ = nullptr;
    rect_.x = x;
    rect_.y = y;
    rect_.w = w;
    rect_.h = h;
    
    // Nếu có đường dẫn ảnh và renderer, load ảnh ngay
    if (!imagePath.empty() && renderer != nullptr) {
        if (!loadImg(imagePath, renderer)) {
            std::cerr << "[BaseObject] Constructor: Failed to load image: " << imagePath << std::endl;
        }
    }
}

BaseObject::~BaseObject()
{
    free();
}
bool BaseObject::loadImg(std::string path, SDL_Renderer* screen)
{
    if (screen == nullptr) {
        std::cerr << "[BaseObject::loadImg] Error: Renderer is nullptr. Cannot load: " << path << std::endl;
        return false;
    }
    
    SDL_Texture* new_texture = nullptr;
    
    SDL_Surface* new_surface = IMG_Load(path.c_str());    
    if (new_surface == nullptr) {
        std::cerr << "[BaseObject::loadImg] Error: Unable to load image file: " << path << std::endl;
        std::cerr << "  SDL_image error: " << IMG_GetError() << std::endl;
        return false;
    }
    
    SDL_SetColorKey(new_surface, SDL_TRUE, SDL_MapRGB(new_surface->format, COLOR_KEY_R, COLOR_KEY_G, COLOR_KEY_B));
    new_texture = SDL_CreateTextureFromSurface(screen, new_surface);
    
    if (new_texture == nullptr) {
        std::cerr << "[BaseObject::loadImg] Error: Failed to create texture from surface: " << path << std::endl;
        std::cerr << "  SDL error: " << SDL_GetError() << std::endl;
        SDL_FreeSurface(new_surface);
        return false;
    }
    
    rect_.w = new_surface->w;
    rect_.h = new_surface->h;
    SDL_FreeSurface(new_surface);
    
    // Giải phóng texture cũ nếu có
    if (obj_ != nullptr) {
        SDL_DestroyTexture(obj_);
    }
    
    obj_ = new_texture;
    return true;
}
bool BaseObject::render(SDL_Renderer* des_,const SDL_Rect* clip)
{
     if (obj_ != nullptr)
    {
        SDL_Rect renderQuad = { rect_.x, rect_.y, rect_.w, rect_.h };
        SDL_RenderCopy(des_, obj_, clip, &renderQuad);
        return true;
    }
    else return false;
    
}
void BaseObject::free()
{
    if(obj_!=nullptr)
    {
        SDL_DestroyTexture(obj_);
        obj_=nullptr;
        rect_.w=0;
        rect_.h=0;
    }
    
}

