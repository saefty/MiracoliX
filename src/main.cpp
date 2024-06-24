#include <memory>
#include <vector>
// #include <painlessMesh.h>
// #include <TaskSchedulerDeclarations.h>
#include <TaskScheduler.h>
#include <Arduino.h>
#include <stdio.h>
#include <FastLED.h>
#include <OneButton.h>
#include <esp_sleep.h>
#include "service/animation/AnimationDeclarations.h"
#include "service/MiracoliState.h"
// #include "service/mesh/MeshService.h"
#include "service/button/ButtonService.h"

#include "service/sensor/Orientation.h"
#include "service/sensor/DeepSleep.h"
#include "service/ble/BLEController.h"

#ifndef CONFIG_H

// #define BLE_ENABLED
#define NUM_LEDS 62
#define MAX_BRIGHTNESS 51

#endif // CONFIG_H

void sysTick();
void animationCallback();
Scheduler SYSTEM_SCHEDULER;
Scheduler ANIMATION_SCHEDULER;
CRGB leds[1];
CLEDController &onBoardController = FastLED.addLeds<WS2812B, PIN_NEOPIXEL, GRB>(leds, 1);
CRGB strip[NUM_LEDS];
CLEDController &stripController = FastLED.addLeds<WS2812B, GPIO_NUM_5, GRB>(strip, NUM_LEDS);

MiracoliState STATE(strip, NUM_LEDS, onBoardController, stripController);

// MeshService meshService(&SYSTEM_SCHEDULER);
std::unique_ptr<ButtonService> ButtonService::instance_ = nullptr;
ButtonService &buttonService = ButtonService::getInstance(6, 9, 10, STATE);

Orientation bno(STATE);
DeepSleep deepSleep(STATE);

#ifdef BLE_ENABLED
BLEController *bleController;
#endif

void setup()
{
  Serial.begin(115200);
  Serial.println("Starting up...");
  delay(1000);
  EEPROM.begin(512);
  pinMode(LED_BUILTIN, OUTPUT);

  FastLED.setMaxPowerInVoltsAndMilliamps(4, 2000);
  FastLED.setBrightness(MAX_BRIGHTNESS);

  deepSleep.init();
  // meshService.init();
  std::vector<Animation *> animations{
      new LarsonScanner(STATE, 30, RainbowColors_p),
      new LarsonScanner(STATE, 30, neonNightsPal),
      new PulsatingAnimation(STATE, 60, desertOasisPal, 1500),
      new PulsatingAnimation(STATE, 60, desertOasisPal, 4000),
      new PulsatingAnimation(STATE, 60, galaxyPal, 1500),
      new PulsatingAnimation(STATE, 60, galaxyPal, 4000),
      new PulsatingAnimation(STATE, 60, candyLandPal, 1500),
      new PulsatingAnimation(STATE, 60, candyLandPal, 4000),
      new PhysicalAnimation(STATE, 30, CRGB::Blue, CRGB::Black),
      new AccelerationColorAnimation(STATE, 25),
      new AccelerationColorAnimation(STATE, 25, autumnLeavesPalette),
      new AccelerationColorAnimation(STATE, 25, winterMorningPal),
      new AccelerationColorAnimation(STATE, 25, popArtPal),
      new AccelerationColorAnimation(STATE, 25, rainbowDelightPal),
      new StaticMapAnimation(STATE, MESH, 30),
      new StaticMapAnimation(STATE, MANDELBULB, 30),
      new StaticMapAnimation(STATE, MANDELBULB, 30, neonNightsPal),
      new StaticMapAnimation(STATE, MANDELBULB, 30, galaxyPal),
      new SquareRotationAnimation(STATE, 70),
      new FireAnimation(STATE, autumnLeavesPalette),
      new FireAnimation(STATE, beachPal),
      new FireAnimation(STATE, sunsetPal),
      new FireAnimation(STATE, forestPal),
      new FireAnimation(STATE, neonNightsPal),
      new FireAnimation(STATE, candyLandPal),
      new FireAnimation(STATE, galaxyPal),
      new FireAnimation(STATE, galaxyPal, -1),
      new FireAnimation(STATE, cherryBlossomPal),
      new FireAnimation(STATE, cherryBlossomPal, -1),
      new FireAnimation(STATE, HeatColors_p),
      new FireAnimation(STATE, HeatColors_p, -1),
      new FireAnimation(STATE, desertOasisPal),
      new FireAnimation(STATE, desertOasisPal, -1),
      new FireAnimation(STATE, RainbowColors_p),
      new FireAnimation(STATE, RainbowColors_p, -1),
      new FireAnimation(STATE, LavaColors_p),
      new FireAnimation(STATE, LavaColors_p, -1),
      new RainbowAnimation(STATE, 30, 5),
      new PulsatingAnimation(STATE, 60,  CRGBPalette16(CRGB::Blue, CRGB::Purple), 5000, true, 50, 0, 0.05)};
  STATE.init(animations);
  STATE.currentAnimation->init();
  bno.init();
  buttonService.init();
  esp_sleep_enable_ext0_wakeup(GPIO_NUM_6, 0); // 1 = High, 0 = Low

#ifdef BLE_ENABLED

  bleController = new BLEController(STATE);
  bleController->beginBLE();

#endif

  Serial.println("Starting up done");
}

void sysTick()
{
  buttonService.tick();
  bno.tick();
  // meshService.update();
}

void batteryTick()
{
  deepSleep.tick();
}

void eventsTick()
{
  STATE.gEM.processEvent();
}

void animationCallback()
{
  leds[0] = strip[0];
  onBoardController.showColor(strip[0]);
  onBoardController.showLeds(255);
  STATE.currentAnimation->tick();
}

Task sys(TASK_IMMEDIATE, TASK_FOREVER, &sysTick, &SYSTEM_SCHEDULER, true);
Task events(150 * TASK_MILLISECOND, TASK_FOREVER, &eventsTick, &SYSTEM_SCHEDULER, true);
Task batteryTicker(2 * TASK_SECOND, TASK_FOREVER, &batteryTick, &SYSTEM_SCHEDULER, true);

Task animation(TASK_IMMEDIATE, TASK_FOREVER, &animationCallback, &ANIMATION_SCHEDULER, true);

void loop()
{
  // Add entropy to random number generator; we use a lot of it.
  // random16_add_entropy(random());
  SYSTEM_SCHEDULER.execute();
  ANIMATION_SCHEDULER.execute();
}
