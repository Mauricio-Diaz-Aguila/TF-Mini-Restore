/***
 * LED Handler Source File
 * This file is based on parts of https://github.com/ArduPilot/ArduRemoteID/blob/master/RemoteIDModule/led.cpp,
 * 
 * This file is licensed under the GNU General Public License v2.0.
 * You may redistribute and/or modify it under the terms of the GPL v2.0
 * as published by the Free Software Foundation.
 * 
 * This file is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 * 
 * You should have received a copy of the GNU General Public License
 * along with this file. If not, see <https://www.gnu.org/licenses/>.
 * 
 * Author: Mauricio Diaz (mauricio.diaz9036@gmail.com)
 * Created: 03/31/2025
 ***/

#include <Arduino.h>
#include "led.h"

Led led;

void Led::init(void)
{
    if (done_init) {
        return;
    }
    done_init = true;
    pinMode(LED_PIN, OUTPUT);
    ledStrip.begin();
}

void Led::update(void)
{
    init();

    const uint32_t now_ms = millis();

    ledStrip.clear();

    switch (state) {
    case LedState::DONE:
        ledStrip.setPixelColor(0, ledStrip.Color(0, 255, 0));
        break;
    case LedState::INIT:
        ledStrip.setPixelColor(0, ledStrip.Color(0, 0, 255));
        break;
    case LedState::NO_DEVICE_FOUND:
        ledStrip.setPixelColor(0, ledStrip.Color(255, 255, 0));
        break;
    case LedState::DEVICE_FOUND:
        ledStrip.setPixelColor(0, ledStrip.Color(0, 255, 255));
        break;
    default:
        ledStrip.setPixelColor(0, ledStrip.Color(255, 0, 0));
        break;
    }
    if (now_ms - last_led_strip_ms >= 200) {
        last_led_strip_ms = now_ms;
        ledStrip.show();
    }
}
