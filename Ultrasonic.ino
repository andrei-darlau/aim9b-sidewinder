// interrupts to get distance
ISR(INT1_vect) {
  if (PIND & (1 << PD3)) { 
    echo_start = micros();
  } else {
    echo_end = micros();
    pulse_duration = echo_end - echo_start;
    new_pulse_available = true; 
  }
}