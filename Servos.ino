ISR(TIMER1_COMPA_vect) {
  static byte state = 0;
  static unsigned int total_ticks = 0;

  switch(state) {
    case 0:
      PORTD |= (1 << PD4);
      OCR1A = servo_ticks[0];
      total_ticks = servo_ticks[0];
      state = 1;
      break;
    case 1:
      PORTD &= ~(1 << PD4);
      PORTD |= (1 << PD5);
      OCR1A = servo_ticks[1];
      total_ticks += servo_ticks[1];
      state = 2;
      break;
    case 2:
      PORTD &= ~(1 << PD5);
      PORTD |= (1 << PD6);
      OCR1A = servo_ticks[2];
      total_ticks += servo_ticks[2];
      state = 3;
      break;
    case 3:
      PORTD &= ~(1 << PD6);
      PORTD |= (1 << PD7);
      OCR1A = servo_ticks[3];
      total_ticks += servo_ticks[3];
      state = 4;
      break;
    case 4:
      PORTD &= ~(1 << PD7);
      OCR1A = 40000 - total_ticks;
      state = 0;
      break;
  }
}

void setServoAngle(int index, int angle) {
  // mult trial and error sa dau unghiul bun in ticks
  // initial faceam cu Servo.h, dar am zis sa fiu nebun
  // 1088 = 0.5ms, 4800 = 2.4ms
  unsigned int ticks = map(angle, 0, 180, 1088, 4800);
  noInterrupts();
  servo_ticks[index] = ticks;
  interrupts();
}

void pauseServos() {
  // mult trial and error si aici, pentru "m am jucat" cu unele
  // servouri fara sa stiu ca le pot fute si li s-au stricat unghiurile
  // (se invart, dar unghiul 0 deg nu e la fel pt toate)
  setServoAngle(0, 80);
  setServoAngle(1, 157);
  setServoAngle(2, 95);
  setServoAngle(3, 35);
}