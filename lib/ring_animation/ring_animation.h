#ifndef RING_ANIMATION_H
#define RING_ANIMATION_H

#include <NeoPixelBus.h>
#include <NeoPixelAnimator.h>

class RingAnimation {
public:
    RingAnimation(uint16_t pixelCount, uint8_t pixelPin);
    void begin();
    void update();
    void clear();
    void pulseDimWhite();

private:
    const uint16_t PixelCount;
    const uint8_t PixelPin;
    const RgbColor CylonEyeColor;
    const RgbColor SleepColor;
    const RgbColor BlackColor;

    NeoPixelBus<NeoGrbFeature, NeoWs2812xMethod> strip;
    NeoPixelAnimator animations; // only ever need 2 animations

    uint16_t lastPixel; // track the eye position
    AnimEaseFunction moveEase;

    void FadeAll(uint8_t darkenBy);
    void FadeAnimUpdate(const AnimationParam& param);
    void MoveAnimUpdate(const AnimationParam& param);
    void SetupAnimations();
};

#endif