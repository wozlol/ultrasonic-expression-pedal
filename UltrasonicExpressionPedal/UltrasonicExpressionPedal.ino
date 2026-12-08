// ultrasonic distance sensor to pwm an led at an ldr to vary resistance attached to a pot in a foot controller for a musical effect
// http://woz.lol
// toggle switch changes brightness at boot, and
// switches to another mode where a reed relay shorts the the bypass pedal of the effect when you get in a certain distance range

#include <Adafruit_NeoPixel.h>// add these libraries by going to
#include <NewPing.h>         // Skethch > Include Library > Manage Librarys > Search
#define MaxBri 255          // **Calibrate max brightness of opto isolator
#define MinBri 64          // **Calibrate min brightness
#define stomp 8           // this is the pin for the reed relay that stomps a pedal
#define pwmled 3         // the ldr led
#define neopin 10       // neopixel out
#define swpin 12       // toggle switch to ground
#define btnpin 11     // momentary button to ground
#define pingPin 7    // ultrasonic send pin (Trig)
#define inPin 5     // ultrasonic recieve pin (Echo)
NewPing sonar(pingPin, inPin, 200); // NewPing setup of pins and maximum distance.
Adafruit_NeoPixel strip = Adafruit_NeoPixel(2, neopin, NEO_RGB + NEO_KHZ800);
// LED #0 is on effects unit case, LED #1 is on sensor
// one 2-way toggle switch to ground, one momentary button to ground
// HC-SR04 ultrasonic distance sensor

int maxdist = 180;
int cm_new;
int cm_old;
byte mode = 2;

void setup() {
  //  Serial.begin(9600);
  strip.begin();
  strip.show(); // Initialize all pixels to 'off'
  pinMode(pingPin, OUTPUT);
  pinMode(inPin, INPUT);
  pinMode(stomp, OUTPUT);
  pinMode(pwmled, OUTPUT);
  pinMode(swpin, INPUT_PULLUP);
  pinMode(btnpin, INPUT_PULLUP);
  digitalWrite(stomp, LOW);
  if (digitalRead(swpin)) {
    strip.setBrightness(255);
  } else {
    strip.setBrightness(32);
  }
  strip.setPixelColor(0, strip.Color(128, 25, 25));
  strip.setPixelColor(1, strip.Color(128, 25, 25));
  analogWrite(pwmled, 244);
  strip.show();
  delay(1000);    //  boot test lights up everything for a sec
}

void loop() {
  sense();   // why didn't I just put this whole function in the loop? well i left you some activity space to grow and put your own sub in there to play
}

void sense() {

  cm_new = sonar.ping_cm();

  if (!digitalRead(btnpin)) {    // 3 modes, sensitivty high, low, and off
    mode++;
    if (mode > 2) mode = 0;
    if (mode == 1) {
      maxdist = 180;
      cm_new = maxdist;
      cm_old = maxdist;
      strip.setPixelColor(0, strip.Color(32, 0, 0));
    } else if (mode == 2) {
      maxdist = 90;
      cm_new = maxdist;
      cm_old = maxdist;
      strip.setPixelColor(0, strip.Color(0, 0, 32));
    } else if (! mode) {
      strip.setPixelColor(0, strip.Color(48, 12, 0));
    }
    strip.show();
    delay(400);
    while (!digitalRead(btnpin)) {}  // can't forget that debounce ;)
  }
  if (!mode) {
    strip.setPixelColor(1, strip.Color(0, 0, 0));
    strip.setPixelColor(0, strip.Color(48, 12, 0));
    analogWrite(pwmled, 0);
    strip.show();
  } else {

    int r;
    int g;
    int b;

    if (digitalRead(swpin)) {  //
      if (cm_new == 0) cm_new = maxdist;
      if (cm_new > maxdist) cm_new = maxdist;
      if (cm_new < 24) cm_new = 24;

      if (cm_new - cm_old > 10) {
        cm_new = cm_old + 10;
      }
      if (cm_new - cm_old < -10) {
        cm_new = cm_old - 10;
      }

      int cm = map(cm_new, 24, maxdist, 255, 0);
      int out = map(cm_new, 24, maxdist, MaxBri, MinBri); //adjust this at the top of the code to calibrate to your led/photoresitor action
      analogWrite(pwmled, out);   // where the magic happens

      if (cm_new != cm_old) {
        int d;
        r = cm * 3;
        g = cm * 3 - 255;
        b = cm * 3 - 510;
        if (r > 255)r = 255;
        if (r < 0)r = 0;
        if (g > 255)g = 255;
        if (g < 0)g = 0;
        if (b > 255)b = 255;
        if (b < 0)b = 0;
        strip.setPixelColor(1, strip.Color(r, g, b));
        if (mode == 1) {
          strip.setPixelColor(0, strip.Color(32, 0, cm));
        }
        if (mode == 2) {
          strip.setPixelColor(0, strip.Color(cm, 0, 32));
        }
        if (cm < 96 && cm > 88) strip.setPixelColor(0, strip.Color(0, 128, 0));
        cm_old = cm_new;
      }
      strip.show();
      delay(25);
    } else {
      strip.setPixelColor(1, strip.Color(128, 25, 25));
      if (mode == 1) {
        strip.setPixelColor(0, strip.Color(32, 0, 0));
      }
      if (mode == 2) {
        strip.setPixelColor(0, strip.Color(0, 0, 32));
      }
      if (cm_new != 0 && cm_new > maxdist / 3 && cm_new < maxdist / 2) {
        digitalWrite(stomp, HIGH);
        strip.setPixelColor(1, strip.Color(0, 128, 0));
        strip.setPixelColor(0, strip.Color(0, 128, 0));
        strip.show();
        delay(100);
        digitalWrite(stomp, LOW);
        delay(400);
        while (sonar.ping_cm() > maxdist / 3 && cm_new < maxdist / 2) {
          if (!digitalRead(btnpin)) {
            break;
          }
        }
        delay(200);
      }
      strip.show();
      delay(30);
    }
  }
}
