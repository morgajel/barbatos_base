#include "ring_animation.h"

RingAnimation::RingAnimation(uint16_t pixelCount, uint8_t pixelPin)
    : PixelCount(pixelCount), PixelPin(pixelPin),
      CylonEyeColor(HtmlColor(0x660000)),
      SleepColor(HtmlColor(0x666600)),
      BlackColor(HtmlColor(0x000000)),
      strip(pixelCount, pixelPin),
      animations(2),
      lastPixel(0),
      moveEase(NeoEase::Linear)
{
}

void RingAnimation::begin() {
    strip.Begin();
    strip.Show();
    SetupAnimations();
}

void RingAnimation::update() {
    animations.UpdateAnimations();
    strip.Show();
}

void RingAnimation::clear() {
    strip.ClearTo(BlackColor);
    strip.Show();
}

void RingAnimation::pulseDimWhite() {
    // Fade in and out continuously for ~4 seconds
    for (int cycle = 0; cycle < 2; cycle++) {
        // Fade in
        for (uint8_t b = 0; b <= 32; b++) {
            RgbColor fadeColor(b, b, b);
            for (uint16_t i = 0; i < PixelCount; i++) {
                strip.SetPixelColor(i, fadeColor);
            }
            strip.Show();
            delay(62);
        }
        // Fade out
        for (uint8_t b = 32; b > 0; b--) {
            RgbColor fadeColor(b, b, b);
            for (uint16_t i = 0; i < PixelCount; i++) {
                strip.SetPixelColor(i, fadeColor);
            }
            strip.Show();
            delay(62);
        }
    }
    strip.ClearTo(BlackColor);
    strip.Show();
}

void RingAnimation::FadeAll(uint8_t darkenBy) {
    RgbColor color;
    for (uint16_t indexPixel = 0; indexPixel < strip.PixelCount(); indexPixel++) {
        color = strip.GetPixelColor<RgbColor>(indexPixel);
        color.Darken(darkenBy);
        strip.SetPixelColor(indexPixel, color);
    }
}

void RingAnimation::FadeAnimUpdate(const AnimationParam& param) {
    if (param.state == AnimationState_Completed) {
        FadeAll(3);
        animations.RestartAnimation(param.index);
    }
}

void RingAnimation::MoveAnimUpdate(const AnimationParam& param) {
    float progress = moveEase(param.progress);
    uint16_t nextPixel;
    nextPixel = progress * PixelCount;

    if (lastPixel != nextPixel) {
        for (uint16_t i = lastPixel + 1; i != nextPixel; i++) {
            strip.SetPixelColor(i, CylonEyeColor);
            strip.SetPixelColor((i * 16) % PixelCount, CylonEyeColor);
            strip.SetPixelColor((i * 12) % PixelCount, CylonEyeColor);
            strip.SetPixelColor((i * 18) % PixelCount, CylonEyeColor);
        }
    }
    strip.SetPixelColor(nextPixel, CylonEyeColor);
    strip.SetPixelColor((nextPixel + 6) % PixelCount, CylonEyeColor);
    strip.SetPixelColor((nextPixel + 12) % PixelCount, CylonEyeColor);
    strip.SetPixelColor((nextPixel + 18) % PixelCount, CylonEyeColor);

    lastPixel = nextPixel;

    if (param.state == AnimationState_Completed) {
        animations.RestartAnimation(param.index);
    }
}

void RingAnimation::SetupAnimations() {
    animations.StartAnimation(0, 20, [this](const AnimationParam& param) { this->FadeAnimUpdate(param); });
    animations.StartAnimation(1, 4000, [this](const AnimationParam& param) { this->MoveAnimUpdate(param); });
}