#ifndef BASE_OBJECT_H_
#define BASE_OBJECT_H_

#include "Common.h"
#include <string>

class BaseObject
{
public:
    BaseObject();
    BaseObject(int x, int y, int w = 0, int h = 0, 
               const std::string& imagePath = "", 
               SDL_Renderer* renderer = nullptr);
    ~BaseObject();
    void setRect(const int& x, const int& y) {rect_.x=x;rect_.y=y;}
    void setRect(int x, int y, int w, int h) {rect_.x=x;rect_.y=y;rect_.w=w;rect_.h=h;}
    SDL_Rect getRect(){return rect_;};
    SDL_Texture* getObj(){return obj_;};
    void setObj(SDL_Texture* tex) { obj_ = tex; }

    bool loadImg(std::string path, SDL_Renderer* screen);
    bool render(SDL_Renderer* des_, const SDL_Rect* clip=nullptr);
    void free();
protected:
    SDL_Texture* obj_;
    SDL_Rect rect_;
};

#endif