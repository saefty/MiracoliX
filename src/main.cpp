#include <memory>
#include <vector>
#include <painlessMesh.h>
#include <TaskSchedulerDeclarations.h>
#include <Arduino.h>
#include <stdio.h>
#include <FastLED.h>
#include <OneButton.h>
#include <esp_sleep.h>
#include "service/animation/AnimationDeclarations.h"
#include "service/MiracoliState.h"
#include "service/mesh/MeshService.h"
#include "service/button/ButtonService.h"

#include "service/sensor/Orientation.h"
#include "service/sensor/BatteryStatus.h"

#define NUM_LEDS 35 * 2
#define LED_OFFSET = 2
#define LENGTH = 20

void sysTick();
void animationCallback();
Scheduler SYSTEM_SCHEDULER;
Scheduler ANIMATION_SCHEDULER;
CRGB leds[1];

CRGB strip[NUM_LEDS];
MiracoliState STATE;

MeshService meshService(&SYSTEM_SCHEDULER);
std::unique_ptr<ButtonService> ButtonService::instance_ = nullptr;
ButtonService &buttonService = ButtonService::getInstance(6, 9, 10, STATE);

Orientation bno(STATE);
CLEDController &ledController = FastLED.addLeds<WS2812B, PIN_NEOPIXEL, GRB>(leds, 1);
void setup()
{
  Serial.begin(115200);
  Serial.println("Starting up...");
  delay(1000);
  EEPROM.begin(512);
  pinMode(LED_BUILTIN, OUTPUT);
  FastLED.addLeds<WS2812B, GPIO_NUM_5, GRB>(strip, NUM_LEDS).setCorrection(TypicalLEDStrip);

  FastLED.setMaxPowerInVoltsAndMilliamps(4, 2000);
  FastLED.setBrightness(50);

  float batteryPercent = printBattery();

  // set 0 to numLeds based on percent to green
  int numLeds = floor(NUM_LEDS / 2 * batteryPercent / 100.0f);

  fill_solid(STATE.leds, numLeds, CRGB::Green);
  // set onboard led to hue from green to red based on percent
  fill_solid(leds, 1, CHSV(map(batteryPercent, 0, 100, 120, 0), 255, 255));
  FastLED.show();
  delay(1000);
  FastLED.clear();
  FastLED.show();
  // meshService.init();
  std::vector<Animation *> animations{
      new LarsonScanner(STATE, NUM_LEDS, 30, CRGB::Red, CRGB::Black),
      new AccelerationColorAnimation(STATE, NUM_LEDS, 25),
      new StaticMapAnimation(STATE, MESH, NUM_LEDS, 30),
      new StaticMapAnimation(STATE, MANDELBULB, NUM_LEDS, 30),
      new SquareRotationAnimation(STATE, NUM_LEDS, 70),
      new FireAnimation(STATE, NUM_LEDS, 30, CRGBPalette16(CRGB::Blue, CRGB::Purple, CRGB::Black)),
      new FireAnimation(STATE, NUM_LEDS, 30, CRGBPalette16(CRGB::Blue, CRGB::Purple, CRGB::Black), -1),
      new FireAnimation(STATE, NUM_LEDS, 30, HeatColors_p),
      new FireAnimation(STATE, NUM_LEDS, 30, HeatColors_p, -1),
      new FireAnimation(STATE, NUM_LEDS, 30, RainbowColors_p),
      new FireAnimation(STATE, NUM_LEDS, 30, RainbowColors_p, -1),
      new FireAnimation(STATE, NUM_LEDS, 30, LavaColors_p),
      new FireAnimation(STATE, NUM_LEDS, 30, LavaColors_p, -1),
      new RainbowAnimation(STATE, NUM_LEDS, 30, 5),
      new BlinkAnimation(STATE, NUM_LEDS, 30, CRGB::Red, CRGB::Black, 500, 500),
      new RainbowAnimation(STATE, NUM_LEDS, 30, 2),
      new BlinkAnimation(STATE, NUM_LEDS, 1, CRGB::Blue, CRGB::Black, 100, 200)};
  STATE.init(animations, strip);
  STATE.currentAnimation->init();
  buttonService.init();
  esp_sleep_enable_ext0_wakeup(GPIO_NUM_6, 0); // 1 = High, 0 = Low

  bno.init();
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
  float batteryPercent = getBattery();
  float rate = chargeRate();

  ledController.clearLeds(1);
  // set onboard led to hue from green to red based on percent
  fill_solid(leds, 1, CHSV(map(batteryPercent, 0, 100, 0, 120), 255, 100));
  ledController.showLeds();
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
Task batteryTicker(500 * TASK_MILLISECOND, TASK_FOREVER, &batteryTick, &SYSTEM_SCHEDULER, true);

Task animation(TASK_IMMEDIATE, TASK_FOREVER, &animationCallback, &ANIMATION_SCHEDULER, true);

void loop()
{
  // Add entropy to random number generator; we use a lot of it.
  // random16_add_entropy(random());
  SYSTEM_SCHEDULER.execute();
  ANIMATION_SCHEDULER.execute();
}
