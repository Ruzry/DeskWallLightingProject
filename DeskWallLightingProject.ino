#include <FastLED.h>

//Number of LEDS on each strip
#define NUM_LED_LEFT 87
#define NUM_LED_RIGHT 111
#define NUM_LED_CENTRE 132
//The pin on the arduino each RGB Strip is connected to
#define PIN_LED_LEFT 0 
#define PIN_LED_RIGHT 1
#define PIN_LED_CENTRE 2

CRGB leftStrip[NUM_LED_LEFT];
CRGB rightStrip[NUM_LED_RIGHT];
CRGB centreStrip[NUM_LED_CENTRE];

unsigned long leftMillis;
unsigned long rightMillis;  
unsigned long centreMillis;  

unsigned long currentMillis;
unsigned long leftPeriod = 800;
unsigned long rightPeriod = 900;
unsigned long centrePeriod = 1200;

int animationSpeed = 100;//Lower is faster

CRGB defaultColour = CRGB::Blue;

class LedStrip {
private:
  CRGB* strip;
  int ledNum;
  int ledPin;
  unsigned long timer;
  unsigned long period;
  int animSpeed;
public:
  LedStrip(CRGB* strip, int ledNum, int ledPin, unsigned long timer, unsigned long period, int animSpeed);
  // void init(){
  //   strip = strip_;
  //   ledNum = ledNum_;
  //   ledPin = ledPin_;
  //   timer = timer_;
  //   period = period_;
  //   animSpeed = animSpeed_;
  // }

};

LedStrip leftStrip_(leftStrip, NUM_LED_LEFT, PIN_LED_LEFT, leftMillis, leftPeriod, animationSpeed);
//LedStrip rightStrip_();
//LedStrip centreStrip_();

struct redBox{
  int boxSize = 9;
  CRGB colour0 = CRGB::Red;
};

void animateStrip(CRGB strip[], int ledPin, int ledNum){

}

void timerCheck(CRGB strip[], int ledPin, int ledNum, unsigned long* timer, unsigned long period){
  
  currentMillis = millis();
  if (currentMillis - *timer >= period){
    animateStrip(strip, ledPin, ledNum);
    *timer = currentMillis;
  }
}

void stripSetup(CRGB strip[], int ledPin, int ledNum){
  //FastLED.addLeds<WS2812B, ledPin, GRB>(strip, ledNum);

}

void stripLoop(CRGB strip[], int ledPin, int ledNum, unsigned long* timer, unsigned long period){
  timerCheck(strip, ledPin, ledNum, timer, period);
}


void setup() {

  currentMillis = millis();

  leftMillis = currentMillis;
  rightMillis = currentMillis;
  centreMillis = currentMillis;

  stripSetup(leftStrip, PIN_LED_LEFT, NUM_LED_LEFT);
  stripSetup(rightStrip, PIN_LED_RIGHT, NUM_LED_RIGHT);
  stripSetup(centreStrip, PIN_LED_CENTRE, NUM_LED_CENTRE);

}

void loop() {
  // put your main code here, to run repeatedly:
  
  stripLoop(leftStrip, PIN_LED_LEFT, NUM_LED_LEFT, &leftMillis, leftPeriod);
  stripLoop(rightStrip, PIN_LED_RIGHT, NUM_LED_RIGHT, &rightMillis, rightPeriod);
  stripLoop(centreStrip, PIN_LED_CENTRE, NUM_LED_CENTRE, &centreMillis, centrePeriod);

  
}




