#ifndef SPRITES_H
#define SPRITES_H

#include "raylib.h"

#pragma region StaticSprite

Texture2D SelectSprite(const Image* const atlas, Rectangle selector);

void DrawStaticSprite(const Texture2D* const sprite, const Rectangle dest, const Vector2 origin, 
    const float rotation, const Color tint);

#pragma endregion

#pragma region SpriteAnimation
// based on: https://github.com/AndrewHamel111/raylib-sprite-animation/tree/main
typedef struct SpriteAnimation
{
    int fps;
    float timeStarted;

    Texture2D* frames;
    int frameCount;

} SpriteAnimation;

// Load an array of rectangles over the Atlas to make an animation, uses dynamic allocation so don't forget to call DisposeSpriteAnimation
SpriteAnimation CreateSpriteAnimation(const Image* const atlas, const int framesPerSecond, 
    const Rectangle frameSelectors[], const int length);

// Free the dynamically allocated memory from CreateSpriteAnimation
void DisposeSpriteAnimation(SpriteAnimation* animation);

// Draws a frame of an animation at the given destination and origin
void DrawSpriteAnimationPro(const SpriteAnimation* const animation, const Rectangle dest, const Vector2 origin, 
    const float rotation, const Color tint);

// Draws a frame of an animation starting at the given start time, destination and origin
void DrawSpriteAnimationProAtTime(const SpriteAnimation* const animation, const float timeStarted,
    const Rectangle dest, const Vector2 origin, const float rotation, const Color tint);

#pragma endregion

#endif // SPRITES_H