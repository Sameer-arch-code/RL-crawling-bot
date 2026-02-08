/*
 
 Servo Back and Forth code
 
 Sends the servo horn back and forth from 0 degrees to 180 degrees
 
*/

// Include the Servo library
// This is needed to send the Arduino servo-specific commands
#include <Servo.h>

// Let the Arduino know that there is a standard servo connected.
Servo servo1; 
Servo servo2;
// Create a variable for storing the servo position
int servoPosition = 0;


void setup() {

  // Tell the Arduino that the standard servo is connected to pin 9
  servo1.attach(3);  
  servo2.attach(4); 
   

}

void loop() {

  // This is a 'for loop'. The code contained within the brackets repeats over and over
  // until the value of servoPosition is greater than 180 degrees.
  // Basically, it increments the variable servoPosition by 1 from 0 to 180 degrees.
  for (servoPosition = 0; servoPosition <= 90; servoPosition += 1){

    //Moves the servo to the value of the variable servoPosition
    //In other words, as the variable increases by 1, the position of the servo increases by 1 
    servo1.write(servoPosition);
    delay(5);
    servo2.write(90-servoPosition);             

    //Wait a tiny bit for the servo to move into place
    delay(5);                       
  }

  // Does the same thing as the last 'for loop,' but in the opposite direction.
  // This decreases the value of servoPosition from 180 degrees to 0.
//   for (servoPosition = 180; servoPosition >= 0; servoPosition -= 1) { 
//    servo2.write(servoPosition); 
//    delay(5); 
//  }
  //servo.write(45);
  
}