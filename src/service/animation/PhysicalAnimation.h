#pragma once
#include "Animation.h"
#include "../MiracoliState.h"

#ifndef PhysicalAnimation_h
#define PhysicalAnimation_h
class PhysicalAnimation : public Animation
{
private:
    CRGBPalette256 colorPalette = RainbowColors_p; // Use any built-in palette or define your ow
    const int particleCount = 20;                                                                     // Number of particles in the simulation
    struct Particle
    {
        float positionZ = random(0, 50);
        float weight = random(60, 160);
        float friction = random(0.1, 0.2);
        float velocityZ = 10;
    } particles[20];

public:
    PhysicalAnimation(MiracoliState &state, int numLeds, int frameRate, CRGB colorOn, CRGB colorOff)
        : Animation(state, numLeds, frameRate)
    {
    }

    void tick() override
    {

        // Clear all LEDs
        fill_solid(state.leds, numLeds, CRGB::Black);
        // Check for collisions with other particles
        for (int i = 0; i < particleCount; i++)
        {
            // Acceleration affects velocity
            particles[i].velocityZ += state.gravitationAcceleration.x / particles[i].weight;

            for (int j = i + 1; j < particleCount; j++) // Avoid redundant checks and self-collisions
            {
                float distance = sqrt(pow(particles[i].positionZ - particles[j].positionZ, 2));
                if (distance < 1.1) // If particles are very close, simulate a collision
                {
                    float temp = particles[i].velocityZ;
                    particles[i].velocityZ = particles[j].velocityZ;
                    particles[j].velocityZ = temp;
                }
            }
            // Velocity affects position
            particles[i].positionZ += particles[i].velocityZ;
            // friction
            particles[i].velocityZ *= particles[i].friction;

            particles[i].positionZ = constrain(particles[i].positionZ, 0, numLeds / 2);

            float magnitute = sqrt(state.acceleration.x * state.acceleration.x + state.acceleration.y * state.acceleration.y + state.acceleration.z * state.acceleration.z);

            // map magnitute to color
            CRGB clr = ColorFromPalette(colorPalette, map(magnitute, 0, 50, 0, 255), 255, NOBLEND);
            mutateBothSides(numLeds, static_cast<int>(particles[i].positionZ), clr);
        }
        for (int i = 0; i < particleCount; i++)
        {
            
        }

        FastLED.show();
    }
};
#endif