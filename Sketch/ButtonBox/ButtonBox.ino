#include <Joystick.h>

Joystick_ Joystick(
  JOYSTICK_DEFAULT_REPORT_ID,
  JOYSTICK_TYPE_GAMEPAD,
  12,
  0,
  false, false, false,
  false, false, false,
  false, false, false,
  false, false
);

#define DIGITAL_INPUT_PINS 12


void setup() {
  // Initilise all Pins from Pin 2 to Pin 13. Not Using Pin 0/1 as they are Serial Debug Ports
  for (uint8_t i = 2; i <= DIGITAL_INPUT_PINS + 1 ; i++){
    pinMode(i, INPUT_PULLUP);
  }
  //Starting Joystick
  Joystick.begin();
}
int lastButtonState[12] = { 0 }; //Array of All Button States

void loop() {
  //Loop through all buttons from Input Pins 2-13
  for (uint8_t i = 2; i <= DIGITAL_INPUT_PINS + 1; i++){
    //Read Current Button State
    uint8_t currentButtonState = !digitalRead(i);

    //If Current Button State is not the Same as the Last Button state set the button and activate it.
    if (currentButtonState != lastButtonState[i-2]){
      Joystick.setButton(i - 2, currentButtonState);
      lastButtonState[i-2] = currentButtonState;
    }
  } 
delay(50);
}
