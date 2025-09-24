#include <Arduino.h>

// void setup()
// {
//   Serial.begin(115200);

//   pinMode(15, INPUT_PULLUP);

  
// }

// void loop()
// {
//   int triggerLine = digitalRead(15);
//   Serial.println(triggerLine);

//   delay(500);
// }

const int BUTTON_PIN = 15;
const int OUT_RELAY_PICO_DMX = 12;
const int OUT_RELAY_PICO_AC = 13;

void SetPicobooAC(bool on)
{
  uint8_t relayState = on ? HIGH : LOW;
  digitalWrite(OUT_RELAY_PICO_AC, relayState);
  Serial.println(on);
}

void SetPicobooDMX(bool on)
{
  uint8_t relayState = on ? HIGH : LOW;
  digitalWrite(OUT_RELAY_PICO_DMX, relayState);
  Serial.println(on);
}

#include <AceButton.h>
using namespace ace_button;

// Automatically uses the default ButtonConfig. We will configure this later
// using AceButton::init() method in setup() below.
AceButton button;

// Forward reference to prevent Arduino compiler becoming confused.
void handleEvent(AceButton*, uint8_t, uint8_t);

void setup() 
{
  delay(1000); // some microcontrollers reboot twice
  Serial.begin(115200);
  while (! Serial); // Wait until Serial is ready - Leonardo/Micro
  Serial.println(F("setup(): begin"));

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  pinMode(OUT_RELAY_PICO_DMX, OUTPUT | PULLUP);
  SetPicobooDMX(false);

  pinMode(OUT_RELAY_PICO_AC, OUTPUT | PULLUP);
  SetPicobooAC(false);

  // We use the AceButton::init() method here instead of using the constructor
  // to show an alternative. Using init() allows the configuration of the
  // hardware pin and the button to be placed closer to each other.
  button.init(BUTTON_PIN, HIGH);

  // Configure the ButtonConfig with the event handler, and enable the LongPress
  // and RepeatPress events which are turned off by default.
  ButtonConfig* buttonConfig = button.getButtonConfig();
  buttonConfig->setEventHandler(handleEvent);
  //buttonConfig->setFeature(ButtonConfig::kFeatureClick);
  //buttonConfig->setFeature(ButtonConfig::kFeatureDoubleClick);
  
  buttonConfig->setFeature(ButtonConfig::kFeatureLongPress);
  buttonConfig->setLongPressDelay(500);

  //buttonConfig->setFeature(ButtonConfig::kFeatureRepeatPress);

  Serial.println(F("setup(): ready"));
}

void loop() {
  // Should be called every 4-5ms or faster, for the default debouncing time
  // of ~20ms.
  button.check();
}

// The event handler for the button.
void handleEvent(AceButton* /* button */, uint8_t eventType,
    uint8_t buttonState) {

  // Print out a message for all events.
  Serial.print(F("handleEvent(): eventType: "));
  Serial.print(AceButton::eventName(eventType));
  Serial.print(F("; buttonState: "));
  Serial.println(buttonState);

  // Control the LED only for the Pressed and Released events.
  // Notice that if the MCU is rebooted while the button is pressed down, no
  // event is triggered and the LED remains off.
  switch (eventType) {
    case AceButton::kEventReleased:
      
      break;
    case AceButton::kEventPressed:
      SetPicobooAC(true);
      SetPicobooDMX(true);
      delay(100);
      SetPicobooAC(false);
      SetPicobooDMX(false);
      break;
  }
}