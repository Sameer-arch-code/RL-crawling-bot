
#include <Servo.h>

Servo SecondaryServo; 
Servo PrimaryServo;

bool firstRun = true;

// struct stepStruct {
//     int primaryArmMovement;
//     int secondaryArmMovement;
// };

struct stateStruct{
  int primaryArmPosition;
  int secondaryArmPosition;
};

struct stepStruct{
  stateStruct state;
  int reward;
};

stepStruct Step(int action, stateStruct state){     //takes to passed state, and returns next state and reward
  PrimaryServo.write(state.primaryArmPosition);
  SecondaryServo.write(state.secondaryArmPosition);
  
  stepStruct s;
  if (action == 0){
    s.state.primaryArmPosition = 30;
    s.state.secondaryArmPosition = 60;

  };

  if (action ==1){
    s.state.primaryArmPosition = 30;
    s.state.secondaryArmPosition = 60;
  }

  for (int i=0; i<25;i++){
    for (int j = 0; j < 5; j++) {
      
  }
  }
  
  s.reward = 0;
  return s;
}

stateStruct initialState;  //global variable for initial state struct

// stepStruct Step(int action){
//   stepStruct s;

// }



int Act(){  //returns valid action on a state - end states transition to themselves.
  int action = random(0,25);
  return action;
}




// int Act(stateStruct){  //retursn valid action on a state - end states transition to themselves.
//   int action = random(0,9);
//   s stateStruct;

//   if (s.primaryArmPosition== 30) {
//     if (action ==3||){
//       action = 0;
//     }


//   };

//   if (s.primaryArmPosition== 150) {


//   };

//   if (s.secondaryArmPosition== 30) {


//   };

//   if (s.secondaryArmPosition== 150) {


//   };


// }


void setup() {
  Serial.begin(9600);
  randomSeed(analogRead(A0));  // random seeding


  SecondaryServo.attach(5);
  PrimaryServo.attach(4);

  int environment[5][5][2];

  // Starting values
  int start1 = 30;
  int start2 = 30;
  int step = 30; // Increment for each next element

  // Fill the environment

  for (int i=0; i<5;i++){
    for (int j = 0; j < 5; j++) {
      environment[i][j][0] = step + i*step;
      environment[i][j][1] = step + j*step;
  }
  }

  //Print environment
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      Serial.print("environment[");
      Serial.print(i);
      Serial.print("][");
      Serial.print(j);
      Serial.print("] = { ");
      Serial.print(environment[i][j][0]);
      Serial.print(", ");
      Serial.print(environment[i][j][1]);
      Serial.println(" }");
    }
  }


  //i = row, j = column

  int rand_i = random(0, 5);   // returns 0,1,2,3, or 4
  int rand_j = random(0, 5);   // returns 0,1,2,3, or 4
  
  initialState.primaryArmPosition = environment[rand_i][rand_j][0]; // i, primary arm
  initialState.secondaryArmPosition = environment[rand_i][rand_j][1]; // j, seconday arm

  Serial.print("Primary: ");
  Serial.print(initialState.primaryArmPosition);
  Serial.print(", Secondary: ");
  Serial.println(initialState.secondaryArmPosition);

  //action stuff

}

void loop() {

    //  PrimaryServo.write(initialState.primaryArmPosition);
    //  SecondaryServo.write(initialState.secondaryArmPosition);

    // SecondaryServo.write(150);
    // delay(1000);              // wait 0.5 seconds
    delay(1000);
    int action = Act(); 
    // Serial.print(action);

    stepStruct step ;
    if (firstRun == true){
       step = Step(action,initialState);
    }
    else{
      firstRun = false;
       step = Step(action,step.state);
    }
    

    Serial.println(step.reward);
    Serial.print("primary arm position:");
    Serial.print(step.state.primaryArmPosition);
    Serial.print("secondary arm position:");
    Serial.println(step.state.secondaryArmPosition);
    
    // SecondaryServo.write(180);
    // delay(1000); 

    // PrimaryServo.write(0);
    // delay(1000);

    // 
    // SecondaryServo.write(30);
    // delay(1000);


    //  int action = random(0,9); //returns any number - 0 to 8
    //  action = Act(initialState);
    //  Serial.print(action);
 
}

