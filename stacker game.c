const int BUTTON = A5;

const int DEBOUNCE_DELAY = 75; 

const byte ANODE_PINS[8] =  {6,7,8,9,10,11,12,13};

const byte CATHODE_PINS[8] = {A3,A2,A1,A0,5,4,3,2};

enum states {Level0, LevelsEasy, LevelsMed, LevelsHard, WINNER, YOU_LOSS};

states state = Level0;

int col_last_state[3] = {0,0,0};

int lights_on[3] = {0,0,0};

int num_light = 3;

int contCols[64];

int sizeCols = 0;

int contRows[64];

int sizeRows = 0;

int num_light_on = 0;

int level = 0;

bool pattern[8][8] = {false};

int buttonState;           

int lastButtonState = HIGH; 
unsigned long lastDebounceTime = 0; 

unsigned long debounceDelay = 50; 

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  for (byte i = 0; i < 8; i++) {
    pinMode(ANODE_PINS[i], OUTPUT);
    pinMode(CATHODE_PINS[i], OUTPUT);
  }

  for (byte i = 0; i < 8; i++) {
    digitalWrite(ANODE_PINS[i], HIGH);
    digitalWrite(CATHODE_PINS[i], HIGH);
  }
  Serial.begin(115200);
  Serial.setTimeout(100);
}

void prevLightChecker() {
  num_light_on = 0;

  for (int i = 0; i < 3; i++) {
    if (lights_on[i] == -1) {
      continue;
    }

    if (level > 0 && pattern[level - 1][lights_on[i]] == true) {
      pattern[level][lights_on[i]] = true;  
      num_light_on += 1;
    } else {
      pattern[level][lights_on[i]] = false; 
      lights_on[i] = -1;  
    }
  }
  
 
  num_light = num_light_on;
  
  if (num_light == 0) {
    state = YOU_LOSS;
  }
}

void display(bool pattern[8][8]) {
  for (byte i = 0; i < 8; i++) {          
    for (byte j = 0; j < 8; j++) {        
      if (pattern[i][j]) {
        digitalWrite(CATHODE_PINS[j], LOW);   
      } else {
        digitalWrite(CATHODE_PINS[j], HIGH); 
      }
    }

    digitalWrite(ANODE_PINS[i], LOW);     
    delayMicroseconds(200);              
    digitalWrite(ANODE_PINS[i], HIGH);  

    for (byte j = 0; j < 8; j++) {
      digitalWrite(CATHODE_PINS[j], HIGH);
    }
  }
}

bool buttonPressed() {
  int reading = digitalRead(BUTTON);

  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;

      if (buttonState == LOW) {
        lastButtonState = reading;
        return true;
      }
    }
  }

  lastButtonState = reading;
  return false;
}

void BacknForwd(int speed) {
    while (true) {
        for (byte j = 0; j <= 8 - num_light; j++) {
            
            unsigned long startTime = millis();
            while (millis() - startTime < speed) {
                
                display(pattern);
                
              
                for (int i = level + 1; i < 8; i++) {
                    digitalWrite(ANODE_PINS[i], HIGH);
                }
                digitalWrite(ANODE_PINS[level], LOW);
                
                digitalWrite(CATHODE_PINS[j], LOW);
                if (j+1 < 8 && num_light >= 2) {
                    digitalWrite(CATHODE_PINS[j+1], LOW);
                }
                if (j+2 < 8 && num_light >= 3) {
                    digitalWrite(CATHODE_PINS[j+2], LOW);
                }
                
                delayMicroseconds(200); 
                
          
                digitalWrite(CATHODE_PINS[j], HIGH);
                if (j+1 < 8) digitalWrite(CATHODE_PINS[j+1], HIGH);
                if (j+2 < 8) digitalWrite(CATHODE_PINS[j+2], HIGH);
                digitalWrite(ANODE_PINS[level], HIGH);
                
            
                if (buttonPressed()) {
                    lights_on[0] = j;
                    if (num_light >= 2) {
                        lights_on[1] = j + 1;
                    } else {
                        lights_on[1] = -1;
                    }
                    if (num_light >= 3) {
                        lights_on[2] = j + 2;
                    } else {
                        lights_on[2] = -1;
                    }
                    
              
                    for (int i = 0; i < num_light; i++) {
                        if (lights_on[i] != -1) {
                            pattern[level][lights_on[i]] = true;
                        }
                    }
                    return;
                }
            }
        }
        
        for (int j = 8 - num_light; j >= 0; j--) {
            unsigned long startTime = millis();
            while (millis() - startTime < speed) {
   
                display(pattern);
                
                for (int i = level + 1; i < 8; i++) {
                    digitalWrite(ANODE_PINS[i], HIGH);
                }
                digitalWrite(ANODE_PINS[level], LOW);
                
                digitalWrite(CATHODE_PINS[j], LOW);
                if (j - 1 >= 0 && num_light >= 2) {
                    digitalWrite(CATHODE_PINS[j-1], LOW);
                }
                if (j - 2 >= 0 && num_light >= 3) {
                    digitalWrite(CATHODE_PINS[j-2], LOW);
                }
                
                delayMicroseconds(200);
                
                digitalWrite(CATHODE_PINS[j], HIGH);
                if (j - 1 >= 0) digitalWrite(CATHODE_PINS[j-1], HIGH);
                if (j - 2 >= 0) digitalWrite(CATHODE_PINS[j-2], HIGH);
                digitalWrite(ANODE_PINS[level], HIGH);
                
                if (buttonPressed()) {
                    lights_on[0] = j;
                    if (num_light >= 2) {
                        lights_on[1] = j - 1;
                    } else {
                        lights_on[1] = -1;
                    }
                    if (num_light >= 3) {
                        lights_on[2] = j - 2;
                    } else {
                        lights_on[2] = -1;
                    }
                    
                    for (int i = 0; i < num_light; i++) {
                        if (lights_on[i] != -1) {
                            pattern[level][lights_on[i]] = true;
                        }
                    }
                    return;
                }
            }
        }
    }
}

void loop() {
  switch (state) { 
  case Level0:
      BacknForwd(300);
      for (int i = 0; i < 3; i++) {
          col_last_state[i] = lights_on[i];
          contCols[sizeCols] = lights_on[i];
          contRows[sizeRows] = level;
          sizeCols++;
          sizeRows++;
      }
      level += 1;
      state = LevelsEasy;
      break;

  case LevelsEasy:
    while (state == LevelsEasy) {
      BacknForwd(200);
      prevLightChecker();
      
      if (state == YOU_LOSS) break;  
      
      for (int i = 0; i < 3; i++) {
        col_last_state[i] = lights_on[i];
      }
      
      for (int i = 0; i < 3; i++) {
        if (col_last_state[i] != -1) {
          contCols[sizeCols] = col_last_state[i];
          contRows[sizeRows] = level;
          sizeCols++;
          sizeRows++;
        }
      }
      level += 1;

      if (num_light == 0) state = YOU_LOSS;

      if (level == 4) state = LevelsMed;
    }
    break;

  case LevelsMed:
    while (state == LevelsMed) {
      if (num_light == 3) num_light = 2;
      BacknForwd(150);
      prevLightChecker();
      
      if (state == YOU_LOSS) break;  
      
      for (int i = 0; i < 3; i++) {
        col_last_state[i] = lights_on[i];
      }

      for (int i = 0; i < 3; i++) {
        if (col_last_state[i] != -1) {
          contCols[sizeCols] = col_last_state[i];
          contRows[sizeRows] = level;
          sizeCols++;
          sizeRows++;
        }
      }
      level += 1;
      
      if (num_light == 0) state = YOU_LOSS;

      if (level == 5) state = LevelsHard;
    }
    break;

  case LevelsHard:
    while (state == LevelsHard) {
      if (num_light == 2) num_light = 1;

      BacknForwd(75);
      prevLightChecker();
      
      if (state == YOU_LOSS) break;  
      
      for (int i = 0; i < 3; i++) {
        col_last_state[i] = lights_on[i];
      }
      
      for (int i = 0; i < 3; i++) {
        if (col_last_state[i] != -1) {
          contCols[sizeCols] = col_last_state[i];
          contRows[sizeRows] = level;
          sizeCols++;
          sizeRows++;
        }
      }
      level += 1;
      
      if (num_light == 0) state = YOU_LOSS;

      if (level == 8) state = WINNER;
    }
    break;
case WINNER:
Serial.println("YOU WIN");
  bool winner[8][8] = {false};
  
  for (byte r = 0; r < 8; r++) {
    if (r == 1 || r == 2) continue;  
    
    for (byte c = 3; c < 5; c++) {  
      winner[r][c] = true;
    }
  }
  
  while (true) {
    display(winner);
  }
  break;
}
}