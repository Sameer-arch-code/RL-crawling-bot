#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>

// Create sensor object
Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

 float g;

void setup() {
  Serial.begin(9600);
  // Initialize sensor
  if(!accel.begin()) {
    Serial.println("No ADXL345 detected!");
    while(1);
  }

  // Set measurement range (optional)
  accel.setRange(ADXL345_RANGE_16_G);

  Serial.println("ADXL345 Accelerometer Test");



}

void loop() {
  sensors_event_t event; 
  accel.getEvent(&event);
  float y = event.acceleration.y;
  float z = event.acceleration.z;

  //calculating g

  unsigned long t = millis();   // time in milliseconds since start
  if (t < 5000) {
    g = sqrt(y*y + z*z);
  } 
  else {
    g=g;
  } 

  Serial.print(g); Serial.print("g, ");

  Serial.print(event.acceleration.x);   Serial.print("X, ");
  Serial.print(y); Serial.print("Y, ");
  Serial.print(z); Serial.print("Z, ");

  //calculatin y (with no 'g' component) 
  float useLessComponentG = sqrt(max(0.0, (g)*(g) - (z)*(z)));

  Serial.print("useLessComponentG: "); 
  Serial.println(useLessComponentG);

  if (y < 0.0) {
    y += useLessComponentG;
  }
  else{
    y -= useLessComponentG;
  }
  Serial.print("Y without g: "); 
  Serial.println(y);
  
  

  // Convert to g
  float Ax = event.acceleration.x / 9.80665;
  float Ay = event.acceleration.y / 9.80665;
  float Az = event.acceleration.z / 9.80665;

  // Calculate angles
  float pitch = atan2(-Ax, sqrt(Ay*Ay + Az*Az)) * 180.0 / PI;
  float roll  = atan2(Ay, Az) * 180.0 / PI;
  float rollRad = atan2(Ay, Az);

  Serial.print("Pitch: "); Serial.print(pitch, 2); Serial.print("°  ");
  Serial.print("Roll: ");  Serial.print(roll, 2);  Serial.println("°");

  // float newY = event.acceleration.y - g*sin(roll);
  // Serial.print("newY: "); Serial.println(newY);

  // float zWithGAndRoll = g*cos(roll);
  // Serial.print("zWithg: "); Serial.println(zWithGAndRoll);

  float Ar = Az*sin(roll) - Ay*cos(roll);
  Serial.print("Ar: "); Serial.println(Ar);
  float Ar2 = event.acceleration.z*sin(rollRad) - event.acceleration.y*cos(rollRad);
  Serial.print("Ar2: "); Serial.println(Ar2);



  delay(500);
}
