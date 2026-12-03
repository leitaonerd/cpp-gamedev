#pragma once
#include <memory>
#include <string>
#include <SDL3/SDL.h>
#include "Vec2.h"

class Sprite{
    private:
        std::shared_ptr<SDL_Texture> texture;
        float width;
        float height;
        SDL_FRect clipRect;

        int frameCountW;
        int frameCountH;

        Vec2 scale; 
        SDL_FlipMode flip;

        bool cameraFollower;

    public:
        Sprite();
        Sprite(std::string file, int frameCountW = 1, int frameCountH = 1);
        ~Sprite();

        void Open(std::string file);
        void SetClip(int x, int y, int w, int h);
        void Render(float x, float y, float w, float h, double angle = 0);

        float GetWidth();
        float GetHeight();
        bool IsOpen();

        void SetFrame(int frame);
        void SetFrameCount(int frameCountW, int frameCountH);

        void SetScale(float scaleX, float scaleY);
        Vec2 GetScale();
        void SetFlip(SDL_FlipMode flip);

        void SetCameraFollower(bool follow);

};