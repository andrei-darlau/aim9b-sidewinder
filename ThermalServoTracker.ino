#include <Wire.h>
#include <Adafruit_AMG88xx.h>

Adafruit_AMG88xx amg;

const int NUM_SERVOS = 4;
const int PAUSE_DISTANCE = 30;

float pixels[AMG88xx_PIXEL_ARRAY_SIZE];

volatile long echo_start = 0;
volatile long echo_end = 0;
volatile long pulse_duration = 0;       
volatile bool new_pulse_available = false; 

int distance = 999;
bool object_detected = false;

unsigned long lastCameraUpdate = 0;
unsigned long lastTrigger = 0;

volatile unsigned int servo_ticks[NUM_SERVOS];

void setup() {
  Serial.begin(9600);
  DDRB |= (1 << PB0);   // HC TRIG
  DDRD &= ~(1 << PD3);  // HC ECHO
  DDRB |= (1 << PB4);   // Buzzer

  // servos
  DDRD |= (1 << PD4) | (1 << PD5) | (1 << PD6) | (1 << PD7);

  // interrupts
  EICRA |= (1 << ISC10);
  EICRA &= ~(1 << ISC11); 
  EIMSK |= (1 << INT1);
  
  // setup timer -- no interrupts pentru a nu avea race condition
  noInterrupts();
  TCCR1A = 0;
  TCCR1B = (1 << WGM12) | (1 << CS11); // prescaler 8
  OCR1A = 40000; // 20ms
  TIMSK1 |= (1 << OCIE1A);
  interrupts();

  // thermal camera
  if (!amg.begin()) {
      Serial.println("Error: AMG88xx sensor not found!");
      while (1);
  }
  
  delay(100);
  
  pauseServos();
}

void loop() {
  // scan every 60ms for ultrasonic sig
  if (millis() - lastTrigger >= 60) {
    PORTB &= ~(1 << PB0);
    delayMicroseconds(2);
    PORTB |= (1 << PB0);
    delayMicroseconds(10);
    PORTB &= ~(1 << PB0);
    lastTrigger = millis();
  }

  // check if new sig received
  if (new_pulse_available) {
    noInterrupts();
    long current_duration = pulse_duration;
    new_pulse_available = false;
    interrupts();

    distance = current_duration * 0.034 / 2;
    
    if (distance > 0 && distance < PAUSE_DISTANCE) {
      object_detected = true;
      PORTB |= (1 << PB4);
    } else {
      object_detected = false;
      PORTB &= ~(1 << PB4);
    }
  }

  // make servos idle
  if (object_detected) {
    pauseServos();
  }
  // is no need for proxy fuse, update servos
  else {
    if (millis() - lastCameraUpdate >= 100) {
      trackCamera();
      lastCameraUpdate = millis();
    }
  }
}