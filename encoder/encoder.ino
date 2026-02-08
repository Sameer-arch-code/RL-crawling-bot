const int channelA = 2;  // must be interrupt-capable pin
const int channelB = 3;  // another interrupt-capable pin

volatile long position = 0;     // current encoder position
volatile int direction = 0;     // +1 = CW, -1 = CCW

unsigned long lastSpeedCheck = 0;
long lastPosition = 0;
float speed = 0;   // ticks per second
float rpm = 0;     // revolutions per minute

const int CPR = 75;      // counts per revolution (from datasheet)
const int PPR = CPR * 4; // quadrature decoding gives 4x resolution

void setup() {
  pinMode(channelA, INPUT_PULLUP);
  pinMode(channelB, INPUT_PULLUP);

  Serial.begin(9600);

  // Attach interrupts on both channels
  attachInterrupt(digitalPinToInterrupt(channelA), readEncoder, CHANGE);
  attachInterrupt(digitalPinToInterrupt(channelB), readEncoder, CHANGE);
}

void loop() {
  unsigned long now = millis();

  // Update speed every 200 ms
  if (now - lastSpeedCheck >= 200) {
    long pos = position;
    long delta = pos - lastPosition;

    // ticks per second
    speed = (delta * 1000.0) / (now - lastSpeedCheck);

    // convert ticks/s -> RPM
    rpm = (speed / PPR) * 60.0;

    lastPosition = pos;
    lastSpeedCheck = now;

    // Print values
    Serial.print("Position: ");
    Serial.print(pos);
    Serial.print("  Direction: ");
    if (direction > 0) Serial.print("CW");
    else if (direction < 0) Serial.print("CCW");
    else Serial.print("Stopped");
    Serial.print("  Speed: ");
    Serial.print(speed);
    Serial.print(" ticks/s");
    Serial.print("  RPM: ");
    Serial.println(rpm);
  }
}

// Interrupt service routine (runs when A or B changes)
void readEncoder() {
  int a = digitalRead(channelA);
  int b = digitalRead(channelB);

  if (a == b) {
    position++;
    direction = +1; // CW
  } else {
    position--;
    direction = -1; // CCW
  }
}
