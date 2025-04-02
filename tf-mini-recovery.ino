/***
 * This Project is licensed under the GNU General Public License v2.0.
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
 
 * Lead Developer:
    - Mauricio Diaz
    ** Developers:   
      - Mauricio Diaz (mauricio.diaz9036@gmail.com)
 * Lead Tester:   
    - Mauricio Diaz
    ** Testers:   
      - Mauricio Diaz (mauricio.diaz9036@gmail.com)

  Created: 04/02/2025
  Description: script for restoring TF-MINI to its factory settings through I2C
***/


#include <Wire.h>
#include "led.h"

#define SDA_PIN 45
#define SCL_PIN 46

bool done = false;

void setup() {
  //I2C Communication begins, we're using a ESP32-S3-MINI-1U
  Wire.begin(SDA_PIN, SCL_PIN);
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  Serial.println("********************");
  Serial.println("TF-MINI Recover tool");
  Serial.println("********************");
  Serial.println("");
  updateLed(Led::LedState::INIT);
}

void loop() {
  if (done==false) {
    bool has_error = false;
    byte address;
    int nDevices;
    Serial.println("Scanning...");
    nDevices = 0;
    for (address = 1; address < 127; address++) { /*for loop to check number of devices on 127 address, 0x01 to 0xFF*/
      Wire.beginTransmission(address);
      byte error = Wire.endTransmission();
      if (error == 0) { /*if I2C device found*/
        nDevices++;
        Serial.print("I2C device found at address 0x");
        if (address < 16) {
          Serial.print("0");
        }
        Serial.println(address, HEX);
        Serial.println("Reverting device to its factory settings, please do not disconnect it...");
        uint8_t commandBuffer[4] = { 0x5A, 0x04, 0x10, 0x6E };  //Restore factory settings command
        uint8_t commandBuffer_2[4] = { 0x5A, 0x04, 0x11, 0x6F };
        //Send the command
        int step = 0;
        has_error = sendData(address, commandBuffer, error, step);
        if(!has_error){
          step++;
        }
        delay(2000);
        has_error = has_error || sendData(address, commandBuffer_2, error, step);
        delay(1000);

        Serial.println("Script finished\n");
        if (has_error) {
          updateLed(Led::LedState::ERROR);
          Serial.println("Error\n");
        } else {
          updateLed(Led::LedState::DONE);
          Serial.println("Success\n");
        }
        done = true;
        delay(3000);
      } else if (error == 4) {
        Serial.print("Unknown error at address 0x");
        if (address < 16) {
          Serial.print("0");
        }
        Serial.print(address, HEX);
        Serial.print(", nothing has been changed");
        has_error = true;
      }
    }
    if (nDevices == 0) {
      Serial.println("No I2C devices found\n");
      updateLed(Led::LedState::INIT);
    }
  };
  delay(5000);
}

bool sendData(byte address, uint8_t commandBuffer[4], byte error, int step) {
  bool has_error = false;
  Wire.beginTransmission(address);
  for (int i = 0; i < 4; i++) {
    Wire.write(commandBuffer[i]);
  }
  byte error_tx = Wire.endTransmission();
  if (error_tx == 0) {
    if (step == 1) {
      Serial.print("Device 0x");
      Serial.print(address, HEX);
      Serial.println(" has been restored to its factory settings succesfully");
    } else {
      Serial.print("Step ");
      Serial.print(step);
      Serial.println(" completed succesfully");
    }

    delay(50);
    Wire.requestFrom(address, (uint8_t)5);

    if (Wire.available() == 5) {
      Serial.print("Response: ");
      for (int i = 0; i < 5; i++) {
        uint8_t byteReceived = Wire.read();
        Serial.print("0x");
        if (byteReceived < 0x10) Serial.print("0");
        Serial.print(byteReceived, HEX);
        Serial.print(" ");
      }
      Serial.println();
    } else {
      Serial.println("Failed to read 5 bytes from device.");
      has_error = true;
    }
  } else {
    Serial.print("Error when restoring device: ");
    Serial.println(error);
    has_error = true;
  }

  return has_error;
}

void updateLed(Led::LedState state) {
  led.set_state(state);
  led.update();
  delay(100);
}