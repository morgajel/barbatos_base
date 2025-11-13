// #include <Arduino.h>
#include <NeoPixelBus.h>
#include <NeoPixelAnimator.h>

const uint16_t switchPin = 1; // GPIO pin connected to the switch
const uint16_t PixelCount = 24; // make sure to set this to the number of pixels in your strip
const uint8_t PixelPin = 0;  // make sure to set this to the correct pin, ignored for Esp8266
const RgbColor CylonEyeColor(HtmlColor(0x660000));
const RgbColor SleepColor(HtmlColor(0x666600));
const RgbColor BlackColor(HtmlColor(0x000000));

NeoPixelBus<NeoGrbFeature, NeoWs2812xMethod> strip(PixelCount, PixelPin);
NeoPixelAnimator animations(2); // only ever need 2 animations

uint16_t lastPixel = 0; // track the eye position

AnimEaseFunction moveEase = NeoEase::Linear;

void FadeAll(uint8_t darkenBy){
    RgbColor color;
    for (uint16_t indexPixel = 0; indexPixel < strip.PixelCount(); indexPixel++){
        color = strip.GetPixelColor<RgbColor>(indexPixel);
        color.Darken(darkenBy);
        strip.SetPixelColor(indexPixel, color);
    }
}

void FadeAnimUpdate(const AnimationParam& param){
    if (param.state == AnimationState_Completed){
        FadeAll(3);
        animations.RestartAnimation(param.index);
    }
}

void MoveAnimUpdate(const AnimationParam& param){

    float progress = moveEase(param.progress);
    uint16_t nextPixel;
    nextPixel = progress * PixelCount;
 
    if (lastPixel != nextPixel){
        for (uint16_t i = lastPixel + 1; i != nextPixel; i++){
            strip.SetPixelColor(i, CylonEyeColor);
            strip.SetPixelColor((i*16)%24, CylonEyeColor);
            strip.SetPixelColor((i*12)%24, CylonEyeColor);
            strip.SetPixelColor((i*18)%24, CylonEyeColor);
        }
    }
    strip.SetPixelColor(nextPixel, CylonEyeColor);
    strip.SetPixelColor((nextPixel+6)%24, CylonEyeColor);
    strip.SetPixelColor((nextPixel+12)%24, CylonEyeColor);
    strip.SetPixelColor((nextPixel+18)%24, CylonEyeColor);

    lastPixel = nextPixel;

    if (param.state == AnimationState_Completed){
        animations.RestartAnimation(param.index);
    }
}

void SetupAnimations(){
    animations.StartAnimation(0, 20, FadeAnimUpdate);
    animations.StartAnimation(1, 4000, MoveAnimUpdate);
}

void setup(){
    delay(100);
    Serial.begin(115200);
    pinMode(switchPin, INPUT_PULLUP);
    gpio_wakeup_enable((gpio_num_t)switchPin, GPIO_INTR_LOW_LEVEL);
    gpio_deep_sleep_wakeup_enable((gpio_num_t)switchPin, GPIO_INTR_LOW_LEVEL);
    esp_sleep_enable_gpio_wakeup();
    Serial.println("Switch is OFF. Entering deep sleep.");

    strip.Begin();
    strip.Show();

    SetupAnimations();
    printf("Cylon Eye with NeoPixelBus\n");

}

void loop(){
    if (digitalRead(switchPin) == HIGH) {
        Serial.println("Switch is OFF. Entering deep sleep.");
        strip.ClearTo(BlackColor);
        strip.Show();
        delay(100);
        esp_deep_sleep_start();

    } else {
        Serial.println("Switch is ON. Staying awake."); 
        animations.UpdateAnimations();
        strip.Show();
    }

}
