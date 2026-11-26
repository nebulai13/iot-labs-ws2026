/*
  Blink

  Turns an LED on for one second, then off for one second, repeatedly.

  Most Arduinos have an on-board LED you can control. On the UNO, MEGA and ZERO
  it is attached to digital pin 13, on MKR1000 on pin 6. LED_BUILTIN is set to
  the correct LED pin independent of which board is used.
  If you want to know what pin the on-board LED is connected to on your Arduino
  model, check the Technical Specs of your board at:
  https://docs.arduino.cc/hardware/

  modified 8 May 2014
  by Scott Fitzgerald
  modified 2 Sep 2016
  by Arturo Guadalupi
  modified 8 Sep 2016
  by Colby Newman

  This example code is in the public domain.

  https://docs.arduino.cc/built-in-examples/basics/Blink/
*/

// YR_Blinki – personal sequence: 10x short + 3x long   (Yarah Riedl, 2510475215)
// Board: XIAO_ESP32S3 – user LED = LED_BUILTIN (GPIO21), ACTIVE-LOW
const unsigned long UNIT = 200;              // ms
void ledOn()  { digitalWrite(LED_BUILTIN, LOW);  }
void ledOff() { digitalWrite(LED_BUILTIN, HIGH); }
void flash(unsigned long units) { ledOn(); delay(units * UNIT); ledOff(); delay(UNIT); }
void repeatFlash(int n, unsigned long units) { for (int i = 0; i < n; i++) flash(units); }

// the setup function runs once when you press reset or power the board
void setup() {
    // initialize digital pin LED_BUILTIN as an output.
  pinMode(LED_BUILTIN, OUTPUT);
  ledOff();
  Serial.begin(115200); // open serial connection to computer 115200 baud (bits per second)
}

// the loop function runs over and over again forever
void loop() {
  Serial.println("YR_Blinki (2510475215): 10x short + 3x long");
  repeatFlash(10, 1);      // 10x short (1 unit)
  delay(2 * UNIT);        // gap between groups
  repeatFlash(3, 3);      // 3x long  (3 units)
  delay(9 * UNIT);        // pause before repeat
  //digitalWrite(LED_BUILTIN, HIGH);  // change state of the LED by setting the pin to the HIGH voltage level
  //delay(1000);                      // wait for a second
  //digitalWrite(LED_BUILTIN, LOW);   // change state of the LED by setting the pin to the LOW voltage level
  //delay(1000);                      // wait for a second
}
