#pragma once

namespace MotorControl {
void begin();
bool available();
void refreshSettings();
void command(float x, float y);
void stop();
void tick();
}
