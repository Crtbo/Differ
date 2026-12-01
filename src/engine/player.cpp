#include "../../include/engine/player.hpp"
#include "../../include/other/detect.hpp"
#include "../../include/other/global.hpp"
#include <algorithm>

Player::Player() {
    mModifier = 1;
    mOnGround = false;
    mOnWall = false;
    mCoyoteTimer = 0;
    mJumpTimer = 0;
    mIdleAnimation.setFrames(0, 0, kTileSize, kTileSize * 2, 2, 30);
    mWalkingAnimation.setFrames(0, 32, kTileSize, kTileSize * 2, 4, 10);
    mRunningAnimation.setFrames(0, 64, kTileSize, kTileSize * 2, 4, 7);
    mFlipped = SDL_FLIP_NONE;
}

void Player::handleEvent(SDL_Event &event) {
    const bool *keyStates = SDL_GetKeyboardState(nullptr);
    mModifier = keyStates[SDL_SCANCODE_LSHIFT] ? 2 : 1;

    if ((keyStates[SDL_SCANCODE_RIGHT] || keyStates[SDL_SCANCODE_D]) && (keyStates[SDL_SCANCODE_LEFT] || keyStates[SDL_SCANCODE_A]))
        mVel.x = 0;
    else if (keyStates[SDL_SCANCODE_LEFT] || keyStates[SDL_SCANCODE_A]) {
        mVel.x = -kSpeed;
        mFlipped = SDL_FLIP_NONE;
    } else if (keyStates[SDL_SCANCODE_RIGHT] || keyStates[SDL_SCANCODE_D]) {
        mVel.x = kSpeed;
        mFlipped = SDL_FLIP_HORIZONTAL;
    } else
        mVel.x = 0;

    if (event.type == SDL_EVENT_KEY_DOWN && event.key.repeat == 0) {
        switch (event.key.key) {
            case SDLK_SPACE:
                mJumpTimer = kJumpBuffer;

        }
    } else if (event.type == SDL_EVENT_KEY_UP && event.key.repeat == 0) {
        switch (event.key.key) {
            case SDLK_SPACE:
                if (!mOnGround && mVel.y <= -kGravity)
                    mVel.y = mVel.y * 0.5;
                mCoyoteTimer = 0;
        }
    }
}

void Player::logic(std::vector <Tile> &tiles) {
    move(tiles);
    jump();
    slide();
    animate();
    SDL_Log("Velocity x: %d y: %d; walled: %d, grounded: %d", mVel.x, mVel.y, mOnWall, mOnGround);
}

void Player::render(SDL_FRect &camera, Texture &texture) {
    texture.render((int)mPos.x - camera.x, (int)mPos.y - camera.y, &mCurrentFrame, mFlipped);
    // SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0x00, 0x00);
    // SDL_FRect temp = {(int)mHitBox.x - camera.x, (int)mHitBox.y - camera.y, mHitBox.w, mHitBox.h};
    // SDL_RenderRect(gRenderer, &temp);
}

void Player::move(std::vector <Tile> &tiles) {
    int tileInd;

    mPos.x += mVel.x * mModifier * gDeltaTime;
    setBoxPos();
    tileInd = checkSurface(mHitBox, tiles);
    if (tileInd != -1) {
        mOnWall = true;
        mCoyoteTimer = kJumpBuffer;
        if (tiles[tileInd].getBox().x < mHitBox.x)
            mPos.x = tiles[tileInd].getBox().x + tiles[tileInd].getBox().w;
        else
            mPos.x = tiles[tileInd].getBox().x - mHitBox.w;
        setBoxPos();
    } else 
        mOnWall = false;

    mPos.y += mVel.y * gDeltaTime;
    setBoxPos();
    tileInd = checkSurface(mHitBox, tiles);
    if (tileInd != -1) {
        if (tiles[tileInd].getBox().y > mHitBox.y) {
            mPos.y = tiles[tileInd].getBox().y - mHitBox.h;
            mOnGround = true;
        } else {
            mPos.y = tiles[tileInd].getBox().y + tiles[tileInd].getBox().h;
            mVel.y = 0;   
        }
        setBoxPos();
    } else
        mOnGround = false;
}

void Player::jump() {
    const bool *keyStates = SDL_GetKeyboardState(nullptr);

    if (mOnGround)
        mCoyoteTimer = kCoyote;
    else if (mCoyoteTimer > 0)
        mCoyoteTimer--;

    if (mJumpTimer > 0 && mCoyoteTimer > 0) {
        mOnGround = false;
        mVel.y = kJump;
        if (mOnWall && (keyStates[SDL_SCANCODE_RIGHT] || keyStates[SDL_SCANCODE_D]))
            mVel.x = -kWallPushBack;
        else if (mOnWall && (keyStates[SDL_SCANCODE_LEFT] || keyStates[SDL_SCANCODE_A]))
            mVel.x = kWallPushBack;
        mJumpTimer = 0;
        mCoyoteTimer = 0;
    }
    if (mJumpTimer > 0)
        mJumpTimer--;
}

void Player::slide() {
    const bool *keyStates = SDL_GetKeyboardState(nullptr);

    if (mOnWall && (keyStates[SDL_SCANCODE_RIGHT] || keyStates[SDL_SCANCODE_LEFT] || keyStates[SDL_SCANCODE_A] || keyStates[SDL_SCANCODE_D])) {
        mCoyoteTimer = kJumpBuffer;

        if (mVel.y >= 0)
            mVel.y = std::min(int(mVel.y + kWallSlideSpeed), kMaxWallSlideSpeed);
        else
            mVel.y += kGravity;
    } else {
        mVel.y += kGravity;

        if (mVel.y > kMaxPull)
            mVel.y = kMaxPull;
    }
}

void Player::animate() {
    if (mVel.x != 0 && mModifier == 1) {
        mWalkingAnimation.loop();
        mCurrentFrame = mWalkingAnimation.getFrame();
    } else if (mVel.x != 0 && mModifier == 2) {
        mRunningAnimation.loop();
        mCurrentFrame = mRunningAnimation.getFrame();
    } else {
        mIdleAnimation.loop();
        mCurrentFrame = mIdleAnimation.getFrame();
    }  
    if (!mOnGround) mCurrentFrame = mAirFrame.mSrc;
    if (mOnWall && !mOnGround) mCurrentFrame = mSlideFrame.mSrc;
}

void Player::setCamera(SDL_FRect &camera, int width, int height) {
    camera.x = (int)(mPos.x - (kScreenWidth - mHitBox.w) / 2);
	camera.y = (int)(mPos.y - (kScreenHeight - mHitBox.h) / 2);

    if (camera.x < 0)
        camera.x = 0;
    if (camera.y < 0)
        camera.y = 0;
    if (camera.x + camera.w > width)
        camera.x = width - camera.w;
    if (camera.y + camera.h > height)
        camera.y = height - camera.h;
}

void Player::setPos(float x, float y) {
    mPos.x = x;
    mPos.y = y;
    setBoxPos();
}

void Player::setVel(float x, float y) {
    mVel.x = x;
    mVel.y = y;
    setBoxPos();
}

void Player::setBoxSize(float w, float h) {
    mHitBox.w = w / 4;
    mHitBox.h = h / 3;
    setBoxPos();
}

void Player::setBoxPos() {
    mHitBox.x = mPos.x;
    mHitBox.y = mPos.y;
}