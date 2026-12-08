#include "sprites.h"
#include <stdlib.h>
#include <string.h>

#pragma region StaticSprite

Texture2D SelectSprite(const Image* const atlas, Rectangle selector)
{
	// FIXME Might need to malloc to keep from disappearing when out of scope
	Image frameImg = ImageCopy(*atlas);
	ImageCrop(&frameImg, selector);
	return LoadTextureFromImage(frameImg);
}

void DrawStaticSprite(const Texture2D* const sprite, const Rectangle dest, const Vector2 origin, 
    const float rotation, const Color tint)
{
	const Rectangle source = (Rectangle){ 0, 0, sprite->width, sprite->height };
	DrawTexturePro(*sprite, source, dest, origin, rotation, tint);
}

#pragma endregion


#pragma region SpriteAnimation
SpriteAnimation CreateSpriteAnimation(const Image* const atlas, const int framesPerSecond, 
	const Rectangle frameSelectors[], const int length)
{
    SpriteAnimation spriteAnimation =
	{
		.fps = framesPerSecond,
		.timeStarted = GetTime(),
		.frames = NULL,
		.frameCount = length
	};
	
	spriteAnimation.frames = (Texture2D*)malloc(sizeof(Texture2D) * length);
    // allocation error check
	if (spriteAnimation.frames == NULL)
	{
		TraceLog(LOG_FATAL, "No memory for CreateSpriteAnimation");
		spriteAnimation.frameCount = 0;
		return spriteAnimation;
	}

	// Copy as textures inside animation struct
	Image frameImg;
	for (int i = 0; i < length; ++i)
	{
		// copy atlas and crop
		frameImg = ImageCopy(*atlas);
		ImageCrop(&frameImg, frameSelectors[i]);
		Texture2D frame = LoadTextureFromImage(frameImg);

		// copy crop to animation memory
		memcpy(&(spriteAnimation.frames[i]), &frame, sizeof(Texture2D));
	}

	return spriteAnimation;
}

void DisposeSpriteAnimation(SpriteAnimation* animation)
{
    free(animation->frames);
}

void DrawSpriteAnimationPro(const SpriteAnimation* const animation, const Rectangle dest, const Vector2 origin, 
	const float rotation, const Color tint)
{
	DrawSpriteAnimationProAtTime(animation, animation->timeStarted, dest, origin, rotation, tint);
}

void DrawSpriteAnimationProAtTime(const SpriteAnimation* const animation, const float timeStarted,
	const Rectangle dest, const Vector2 origin, const float rotation, const Color tint)
{
    const int index = (int)((GetTime() - timeStarted) * animation->fps) % animation->frameCount;

	const Rectangle source = (Rectangle){ 0, 0, animation->frames[index].width, animation->frames[index].height };
	DrawTexturePro(animation->frames[index], source, dest, origin, rotation, tint);
}
#pragma endregion