void trackCamera() {
  amg.readPixels(pixels);
  
  float max_temp = -999.0;
  int hot_index = 0;

  for(int i = 0; i < AMG88xx_PIXEL_ARRAY_SIZE; i++){
    if(pixels[i] > max_temp) {
      max_temp = pixels[i];
      hot_index = i;
    }
  }

  int max_pixel_y = hot_index / 8;
  int max_pixel_x = hot_index % 8;

  Serial.print("Hottest Pixel - Temp: ");
  Serial.print(max_temp);
  Serial.print(" °C | X: ");
  Serial.print(max_pixel_x);
  Serial.print(" | Y: ");
  Serial.println(max_pixel_y);
  
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // aici a fost durerea de calibrat
  // de ex, x = 0 -> 45 deg, x = 7 -> 105 deg, in rest interpolare 
  int angle0 = map(max_pixel_x, 0, 7, 45, 105);
  int angle2 = map(max_pixel_x, 0, 7, 125, 75);

  int angle1 = map(max_pixel_y, 0, 7, 180, 135); 
  int angle3 = map(max_pixel_y, 0, 7, 10, 60);   

  // delay pentru ca altfel n-am destula putere
  setServoAngle(0, angle0);
  delay(50);
  setServoAngle(1, angle1);
  delay(50);
  setServoAngle(2, angle2);
  delay(50);
  setServoAngle(3, angle3);
}