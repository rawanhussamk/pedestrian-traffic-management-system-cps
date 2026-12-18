
// ==========================================
// Pedestrian Traffic Management System
// Arduino Uno R3
// ==========================================

// Car traffic LEDs
const int CAR_RED = 2;
const int CAR_YELLOW = 3;
const int CAR_GREEN = 4;

// Pedestrian traffic LEDs
const int PED_RED = 5;
const int PED_GREEN = 6;

// Inputs
const int BUTTON_PIN = 7;
const int IR_ENTRY = 8;
const int IR_EXIT = 9;

// Timing (milliseconds)
const unsigned long WARNING_TIME = 3000;
const unsigned long CROSSING_TIME = 7000;
const unsigned long CLEARANCE_TIME = 2000;
const unsigned long MAX_CROSSING_TIME = 15000;

// Emergency mode duration
const unsigned long EMERGENCY_TIME = 5000;

// Sensor settings
const int MAX_PEDESTRIANS = 5;
const unsigned long SENSOR_COOLDOWN = 300;
const unsigned long BUTTON_DEBOUNCE = 250;

// Traffic states
enum TrafficState {
  NORMAL,
  WARNING,
  CROSSING,
  CLEARANCE,
  SAFETY
};

TrafficState currentState = NORMAL;

// System variables
int pedestrianCount = 0;
bool crossingRequested = false;

unsigned long stateStartTime = 0;

// Emergency detection
bool emergencyDetected = false;
bool emergencyDuringGreen = false;

// Sensor detection memory
bool previousEntry = HIGH;
bool previousExit = HIGH;

// Sensor cooldown variables
unsigned long lastEntryTime = 0;
unsigned long lastExitTime = 0;

// Button debounce variables
bool previousButtonState = HIGH;
unsigned long lastButtonTime = 0;


// ==========================================
// Setup
// ==========================================

void setup() {

  pinMode(CAR_RED, OUTPUT);
  pinMode(CAR_YELLOW, OUTPUT);
  pinMode(CAR_GREEN, OUTPUT);

  pinMode(PED_RED, OUTPUT);
  pinMode(PED_GREEN, OUTPUT);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  pinMode(IR_ENTRY, INPUT);
  pinMode(IR_EXIT, INPUT);

  Serial.begin(9600);

  Serial.println("Pedestrian Traffic System Started");
  Serial.println("NORMAL");

  setLights();
}


// ==========================================
// Main loop
// ==========================================

void loop() {

  readInputs();

  updateTrafficState();

  setLights();
}


// ==========================================
// Read button and IR sensors
// ==========================================

void readInputs() {

  unsigned long currentTime = millis();

  // ---------- Button Reading ----------

  bool buttonNow = digitalRead(BUTTON_PIN);

  if (buttonNow == LOW &&
      previousButtonState == HIGH &&
      currentTime - lastButtonTime >= BUTTON_DEBOUNCE) {

    lastButtonTime = currentTime;

    if (currentState == NORMAL) {

      crossingRequested = true;

      Serial.println("Pedestrian crossing requested");

    }
  }

  previousButtonState = buttonNow;


  // ---------- IR Entry Sensor ----------

  bool entryNow = digitalRead(IR_ENTRY);

  if (previousEntry == HIGH && entryNow == LOW &&
      currentTime - lastEntryTime >= SENSOR_COOLDOWN) {

    if (pedestrianCount < MAX_PEDESTRIANS) {

      pedestrianCount++;

      Serial.print("Pedestrian entered. Count: ");
      Serial.println(pedestrianCount);

    }

    lastEntryTime = currentTime;
  }


  // ---------- IR Exit Sensor ----------

  bool exitNow = digitalRead(IR_EXIT);

  if (previousExit == HIGH && exitNow == LOW &&
      currentTime - lastExitTime >= SENSOR_COOLDOWN) {

    // Unexpected exit detection during car green
    if (currentState == NORMAL) {

      emergencyDetected = true;

    }

    if (pedestrianCount > 0) {

      pedestrianCount--;

      Serial.print("Pedestrian left. Count: ");
      Serial.println(pedestrianCount);

    }
    else {

      Serial.println("Exit detected. Count is already zero");

    }

    lastExitTime = currentTime;
  }

  previousEntry = entryNow;
  previousExit = exitNow;
}


// ==========================================
// Finite State Machine
// ==========================================

void updateTrafficState() {

  unsigned long currentTime = millis();


  // ---------- Emergency Detection ----------
  // This has priority over normal operation.

  if (emergencyDetected && currentState == NORMAL) {

    currentState = SAFETY;

    stateStartTime = currentTime;

    emergencyDuringGreen = true;

    emergencyDetected = false;

    Serial.println("EMERGENCY: Pedestrian detected during CAR GREEN!");

    return;
  }


  switch (currentState) {


    // ---------- NORMAL ----------

    case NORMAL:

      if (crossingRequested) {

        currentState = WARNING;

        stateStartTime = currentTime;

        Serial.println("WARNING");

      }

      break;


    // ---------- WARNING ----------

    case WARNING:

      if (currentTime - stateStartTime >= WARNING_TIME) {

        currentState = CROSSING;

        stateStartTime = currentTime;

        Serial.println("PEDESTRIAN CROSSING");

      }

      break;


    // ---------- CROSSING ----------

    case CROSSING:

      // Safety timeout
      if (currentTime - stateStartTime >= MAX_CROSSING_TIME &&
          pedestrianCount > 0) {

        currentState = SAFETY;

        stateStartTime = currentTime;

        emergencyDuringGreen = false;

        Serial.println("SAFETY WARNING: Check pedestrian crossing!");

      }

      // Normal crossing completion
      else if (currentTime - stateStartTime >= CROSSING_TIME &&
               pedestrianCount == 0) {

        currentState = CLEARANCE;

        stateStartTime = currentTime;

        Serial.println("CLEARANCE");

      }

      break;


    // ---------- CLEARANCE ----------

    case CLEARANCE:

      if (currentTime - stateStartTime >= CLEARANCE_TIME) {

        currentState = NORMAL;

        crossingRequested = false;

        emergencyDuringGreen = false;

        Serial.println("NORMAL");

      }

      break;


    // ---------- SAFETY ----------

    case SAFETY:

      // Emergency during car green:
      // Return to NORMAL after 5 seconds.

      if (emergencyDuringGreen) {

        if (currentTime - stateStartTime >= EMERGENCY_TIME) {

          currentState = NORMAL;

          crossingRequested = false;

          emergencyDuringGreen = false;

          Serial.println("Emergency period ended. Returning to NORMAL");

        }

      }

      // Safety timeout during normal crossing:
      // Wait until pedestrian count becomes zero.

      else {

        if (pedestrianCount == 0) {

          currentState = CLEARANCE;

          stateStartTime = currentTime;

          Serial.println("CLEARANCE");

        }

      }

      break;

  }
}


// ==========================================
// Control traffic lights
// ==========================================

void setLights() {

  // Turn all LEDs off first

  digitalWrite(CAR_RED, LOW);
  digitalWrite(CAR_YELLOW, LOW);
  digitalWrite(CAR_GREEN, LOW);

  digitalWrite(PED_RED, LOW);
  digitalWrite(PED_GREEN, LOW);


  switch (currentState) {


    // ---------- NORMAL ----------

    case NORMAL:

      digitalWrite(CAR_GREEN, HIGH);
      digitalWrite(PED_RED, HIGH);

      break;


    // ---------- WARNING ----------

    case WARNING:

      digitalWrite(CAR_YELLOW, HIGH);
      digitalWrite(PED_RED, HIGH);

      break;


    // ---------- CROSSING ----------

    case CROSSING:

      digitalWrite(CAR_RED, HIGH);
      digitalWrite(PED_GREEN, HIGH);

      break;


    // ---------- CLEARANCE ----------

    case CLEARANCE:

      digitalWrite(CAR_RED, HIGH);
      digitalWrite(PED_RED, HIGH);

      break;


    // ---------- SAFETY ----------

    case SAFETY:

      digitalWrite(CAR_RED, HIGH);
      digitalWrite(PED_RED, HIGH);

      break;

  }
}
