#include <memory>
#include <painlessmesh.h>
#include <TaskSchedulerDeclarations.h>
#include <Arduino.h>
#include <stdio.h>
#include <FastLED.h>
#include <OneButton.h>
#include <esp_sleep.h>

#include "service/mesh/MeshService.h"
#include "service/button/ButtonService.h"
#include "config.h"
#include "service/state.h"
#include "service/animation/framework/animation.h"


extern const uint8_t gamma8[];

void sysTick();
void animationCallback();
Scheduler SYSTEM_SCHEDULER;
Scheduler ANIMATION_SCHEDULER;
CRGB leds[1];

MiracoliState STATE; // no action when starting

MeshService meshService(&SYSTEM_SCHEDULER);
std::unique_ptr<ButtonService> ButtonService::instance_ = nullptr;
ButtonService &buttonService = ButtonService::getInstance(6, 9, 10, STATE);

void setup()
{
  Serial.begin(115200);
  Serial.println("Starting up...");
  delay(100);
  pinMode(LED_BUILTIN, OUTPUT);
  FastLED.addLeds<WS2812B, PIN_NEOPIXEL, GRB>(leds, 1);
  FastLED.addLeds<WS2812B, GPIO_NUM_5, GRB>(STATE.strip, NUM_LEDS).setCorrection(TypicalLEDStrip);

  FastLED.setBrightness(125);

  // meshService.init();
  STATE.init();
  buttonService.init();
  esp_sleep_enable_ext0_wakeup(GPIO_NUM_6, 0); // 1 = High, 0 = Low
  Serial.println("Starting up done");

  
}

void sysTick()
{
  buttonService.tick();
  // meshService.update();
}

void eventsTick()
{
  STATE.gEM.processEvent();
}

void animationCallback()
{
  STATE.currentAnimation->tick();
}

Task sys(TASK_IMMEDIATE, TASK_FOREVER, &sysTick, &SYSTEM_SCHEDULER, true);
Task events(150 * TASK_MILLISECOND, TASK_FOREVER, &eventsTick, &SYSTEM_SCHEDULER, true);
Task animation(TASK_IMMEDIATE, TASK_FOREVER, &animationCallback, &ANIMATION_SCHEDULER, true);

void loop()
{
  // Add entropy to random number generator; we use a lot of it.
  // random16_add_entropy(random());
  SYSTEM_SCHEDULER.execute();
  ANIMATION_SCHEDULER.execute();
}

const uint8_t PROGMEM gamma8[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2,
    2, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 5, 5, 5,
    5, 6, 6, 6, 6, 7, 7, 7, 7, 8, 8, 8, 9, 9, 9, 10,
    10, 10, 11, 11, 11, 12, 12, 13, 13, 13, 14, 14, 15, 15, 16, 16,
    17, 17, 18, 18, 19, 19, 20, 20, 21, 21, 22, 22, 23, 24, 24, 25,
    25, 26, 27, 27, 28, 29, 29, 30, 31, 32, 32, 33, 34, 35, 35, 36,
    37, 38, 39, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 50,
    51, 52, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 66, 67, 68,
    69, 70, 72, 73, 74, 75, 77, 78, 79, 81, 82, 83, 85, 86, 87, 89,
    90, 92, 93, 95, 96, 98, 99, 101, 102, 104, 105, 107, 109, 110, 112, 114,
    115, 117, 119, 120, 122, 124, 126, 127, 129, 131, 133, 135, 137, 138, 140, 142,
    144, 146, 148, 150, 152, 154, 156, 158, 160, 162, 164, 167, 169, 171, 173, 175,
    177, 180, 182, 184, 186, 189, 191, 193, 196, 198, 200, 203, 205, 208, 210, 213,
    215, 218, 220, 223, 225, 228, 231, 233, 236, 239, 241, 244, 247, 249, 252, 255};