/***
 * LED Handler Header File
 * This file is based on parts of https://github.com/ArduPilot/ArduRemoteID/blob/master/RemoteIDModule/led.h,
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

#pragma once

#include <stdint.h>
#include <Adafruit_NeoPixel.h>

#define LED_PIN 48

class Led {
public:
    enum class LedState {
        INIT=0,
        DEVICE_FOUND,
        NO_DEVICE_FOUND,
        DONE,
        ERROR
    };

    void set_state(LedState _state) {
        state = _state;
    }
    void update(void);

private:
    void init(void);
    bool done_init;
    LedState state;

    uint32_t last_led_strip_ms;
    Adafruit_NeoPixel ledStrip{1, LED_PIN, NEO_GRB + NEO_KHZ800};
};

extern Led led;
