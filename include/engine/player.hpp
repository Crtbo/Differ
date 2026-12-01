#pragma once
#include "entity.hpp"
#include "tile.hpp"
#include "animation.hpp"
#include "../other/const.hpp"
#include <vector>

class Player : public Entity
{
    private:
        SDL_FRect mCurrentFrame;
        SDL_FlipMode mFlipped;
        Animation mIdleAnimation;
        Animation mWalkingAnimation;
        Animation mRunningAnimation;
        Frame mAirFrame = {32, 0, kTileSize, kTileSize * 2};
        Frame mSlideFrame = {48, 0, kTileSize, kTileSize * 2};
        int mModifier;
        bool mOnGround;
        bool mOnWall;
        int mCoyoteTimer;
        int mJumpTimer;

        const int kJump = -250;
        const int kJumpBuffer = 6;
        const int kCoyote = 10;
        const int kGravity = 10;
        const int kMaxPull = 200;
        const int kSpeed = 100;
        const int kWallSlideSpeed = 5;
        const int kMaxWallSlideSpeed = 50;
        const int kWallPushBack = 40;

    public:
        Player();
        void handleEvent(SDL_Event &);
        void logic(std::vector <Tile> &);
        void render(SDL_FRect &, Texture &);
        void move(std::vector <Tile> &);
        void jump();
        void slide();
        void animate();
        void setCamera(SDL_FRect &, int, int);
        void setPos(float, float) override;
        void setVel(float, float) override;
        void setBoxSize(float, float) override;
        void setBoxPos() override;
};