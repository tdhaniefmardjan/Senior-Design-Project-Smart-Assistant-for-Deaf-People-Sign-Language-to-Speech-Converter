#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

SoftwareSerial mySoftwareSerial(11, 10); // RX, TX
DFRobotDFPlayerMini myDFPlayer;

const int flexPins[8] = {A0, A1, A2, A3, A4, A5, A6, A7};

// Flex threshold for each finger based on the provided table
const int thresholds[8] = {
  920, // Right index
  920, // Right middle
  880, // Right ring
  870, // Right pinky
  950, // Left index
  920, // Left middle
  920, // Left ring
  901  // Left pinky
};

const String WORDS[20] = {
  "Hello", "Thank you", "Please", "Yes", "No",
  "I need water", "I need food", "I'm tired", 
  "I'm happy", "I'm sad", "Help", "Toilet",
  "Pain", "Goodbye", "Here you go", "Urgent", "Wait",
  "Where?", "Keep it", "Emergency"
};

const byte GESTURES[20][8] = {
  {1,0,0,0, 1,0,0,0}, // 1. Hello
  {0,1,0,0, 0,1,0,0}, // 2. Thank you
  {0,0,1,0, 0,0,1,0}, // 3. Please
  {1,1,0,0, 1,0,0,0}, // 4. Yes
  {0,0,0,1, 0,0,0,1}, // 5. No
  {1,0,0,1, 1,0,0,0}, // 6. I need water
  {0,1,1,0, 0,1,0,0}, // 7. I need food
  {1,0,0,0, 0,1,1,0}, // 8. I'm tired
  {1,1,1,1, 0,0,1,1}, // 9. I'm happy
  {0,0,1,1, 1,1,1,1}, // 10. I'm sad
  {1,1,0,0, 1,1,0,0}, // 11. Help
  {0,1,0,1, 0,1,0,1}, // 12. Toilet
  {1,0,1,0, 1,0,1,0}, // 13. Pain
  {1,0,0,1, 0,1,1,0}, // 14. Goodbye
  {0,1,1,0, 1,0,0,1}, // 15. Here you go
  {1,1,1,0, 1,1,1,0}, // 16. Urgent
  {0,0,0,1, 1,1,1,1}, // 17. Wait
  {1,0,1,0, 0,1,0,1}, // 18. Where?
  {0,1,0,1, 1,0,1,0}, // 19. Keep it
  {1,1,1,1, 1,1,1,1}  // 20. Emergency
};

void setup() {
  Serial.begin(9600);
  mySoftwareSerial.begin(9600);

  if (!myDFPlayer.begin(mySoftwareSerial)) {
    Serial.println("DFPlayer connection error!");
    while(true);
  }

  myDFPlayer.volume(1023);
  Serial.println("System is ready!");
  delay(1000);
}

void loop() {
  byte currentGesture[8];

  for (int i = 0; i < 8; i++) {
    int flexValue = analogRead(flexPins[i]);
    currentGesture[i] = (flexValue >= thresholds[i]) ? 1 : 0;

    String finger = getFingerName(i);
    Serial.print(finger);
    Serial.print(": ");
    Serial.print(flexValue);
    Serial.print("  |  ");
    Serial.println(currentGesture[i] ? "Bent" : "Not bent");
  }

  for (int i = 0; i < 20; i++) {
    bool match = true;
    for (int j = 0; j < 8; j++) {
      if (currentGesture[j] != GESTURES[i][j]) {
        match = false;
        break;
      }
    }

    if (match) {
      Serial.print("Detected word: ");
      Serial.println(WORDS[i]);
      myDFPlayer.play(i + 1);
      delay(1000);
      break;
    }
  }

  delay(100);
}

String getFingerName(int index) {
  switch (index) {
    case 0: return "Right Index";
    case 1: return "Right Middle";
    case 2: return "Right Ring";
    case 3: return "Right Pinky";
    case 4: return "Left Index";
    case 5: return "Left Middle";
    case 6: return "Left Ring";
    case 7: return "Left Pinky";
    default: return "Unknown";
  }
}
