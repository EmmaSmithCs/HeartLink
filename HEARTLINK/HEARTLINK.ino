#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

const int LED_PIN = 2;
const int READ_BUTTON = 4;
const int CLEAR_BUTTON = 5;
const int BUZZER_PIN = 18;
unsigned long lastActivity = 0;
const unsigned long HOME_TIMEOUT = 20000;


const int MAX_MESSAGES = 10;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Message storage
String messages[MAX_MESSAGES];
bool messageRead[MAX_MESSAGES];
int messageCount = 0;
int currentMessage = 0;
bool messageIsDisplayed = false;



// Show message count

void showMessageCount() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(34, 0);
  display.println("HEARTLINK");

  display.setTextSize(2);
  display.setCursor(0, 20);

  if (messageCount == 1) {
    display.println("1 message");
  } else {
    display.print(messageCount);
    display.println(" messages");
  }

  display.display();
}

// New message notification
void showNewMessage() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(34, 0);
  display.println("HEARTLINK");

  display.setTextSize(2);
  display.setCursor(10, 20);
  display.println("NEW");
  display.setCursor(10, 40);
  display.println("MESSAGE");

  display.display();
}

// Show normal text

void showText(String text) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // HeartLink header
  display.setTextSize(1);
  display.setCursor(34, 0);
  display.println("HEARTLINK");

  // Main text
  display.setTextSize(2);
  display.setCursor(0, 18);

  String currentLine = "";
  String word = "";

  for (int i = 0; i <= text.length(); i++) {

    if (i < text.length() && text[i] != ' ') {
      word += text[i];
    } else {

      String testLine = currentLine;

      if (testLine.length() > 0) {
        testLine += " ";
      }

      testLine += word;

      // At text size 2, use a safe width of 19 characters
      if (testLine.length() > 10 && currentLine.length() > 0) {
        display.println(currentLine);
        currentLine = word;
      } else {
        currentLine = testLine;
      }

      word = "";

      if (display.getCursorY() >= 56) {
        break;
      }
    }
  }

  if (currentLine.length() > 0 && display.getCursorY() < 56) {
    display.println(currentLine);
  }

  display.display();
}

// Show current message
void showMessage() {
  display.clearDisplay();

  // Message number at the top
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);

  display.print("<3 MESSAGE ");
  display.print(currentMessage + 1);
  display.print("/");
  display.println(messageCount);

  // Message text
  display.setCursor(0, 16);

  String messageText = messages[currentMessage];
  String currentLine = "";
  String word = "";

  for (int i = 0; i <= messageText.length(); i++) {

    // Build a word
    if (i < messageText.length() && messageText[i] != ' ') {
      word += messageText[i];
    } 
    
    else {

      // Work out what the line would look like
      String testLine = currentLine;

      if (testLine.length() > 0) {
        testLine += " ";
      }

      testLine += word;

      int16_t x1, y1;
      uint16_t w, h;

      display.getTextBounds(testLine, 0, 0, &x1, &y1, &w, &h);

      // Leave a few pixels of safety space
      if (w > 120 && currentLine.length() > 0) {

        display.println(currentLine);

        currentLine = word;

      } else {

        currentLine = testLine;
      }

      word = "";

      // Stop when there isn't room for another line
      if (display.getCursorY() >= 56) {
        break;
      }
    }
  }

  // Print final line
  if (currentLine.length() > 0 && display.getCursorY() < 56) {
    display.println(currentLine);
  }

  display.display();
}

// Home screen
void showHomeScreen() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  //Header
  display.setTextSize(1);
  display.setCursor(39, 0);
  display.println("HEARTLINK");

  //Heart
  display.setTextSize(2);
  display.setCursor(50,20);
  display.println("<3");

  //Ready message
  display.setTextSize(1);
  display.setCursor(50, 45);
  display.println("READY");

  display.display();
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(READ_BUTTON, INPUT_PULLUP);
  pinMode(CLEAR_BUTTON, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.begin(115200);

  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true);
  }

  digitalWrite(LED_PIN, LOW);

  showHomeScreen();
}

void loop() {

  // -------------------------
  // RECEIVE A NEW MESSAGE
  // -------------------------

    if (Serial.available()) {

    String newMessage = Serial.readStringUntil('\n');
    newMessage.trim();

    if (newMessage.length() > 0) {

      if (messageCount < MAX_MESSAGES) {

        messageRead[messageCount] = false;
        messages[messageCount] = newMessage;
        messageCount++;

        // Start reading from the first message
        currentMessage = 0;
        messageIsDisplayed = false;

        digitalWrite(LED_PIN, HIGH);
        tone(BUZZER_PIN, 1700, 70);
        delay(90);

        digitalWrite(LED_PIN, LOW);
        tone(BUZZER_PIN, 2000, 70);
        delay(90);

        digitalWrite(LED_PIN, HIGH);
        tone(BUZZER_PIN, 2300, 100);
        delay(90);

        digitalWrite(LED_PIN,LOW);
        delay(90);

        digitalWrite(LED_PIN, HIGH);

        // Show number of messages waiting
        showNewMessage();
        delay(2000);
        showMessageCount();
      } else {

        digitalWrite(LED_PIN, HIGH);
        tone(BUZZER_PIN, 1800, 70);
        delay(90);

        digitalWrite(LED_PIN, LOW);
        tone(BUZZER_PIN, 1300, 70);
        delay(90);

        digitalWrite(LED_PIN, HIGH);
        tone(BUZZER_PIN, 900, 100);
        delay(90);

        digitalWrite(LED_PIN,LOW);
        delay(90);

        digitalWrite(LED_PIN, HIGH);

        showText("Someone Tried To Message You");
        delay(2000);

        showText("But Your Box Is Full");
        delay(2000);
        showMessageCount();
      }
    }
  }


  // -------------------------
  // READ BUTTON
  // -------------------------

  if (digitalRead(READ_BUTTON) == LOW && messageCount == 0) { 
    showText("No Messages"); 
    delay(3000); 
    showHomeScreen(); 
  } 

  if (digitalRead(READ_BUTTON) == LOW && messageCount > 0) { 

    lastActivity = millis(); 

    // If this is the first read, show current message
    if (!messageIsDisplayed) {  
      showMessage();  
      messageIsDisplayed = true; 
    } else { 
      // Move to the next message
      currentMessage++; 

      if (currentMessage >= messageCount) { 
        currentMessage = 0; 
      } 

      showMessage(); 
    } 

    // Mark the current message as read
    messageRead[currentMessage] = true; 

    // Check if all messages have been read
    bool allRead = true; 

    for (int i = 0; i < messageCount; i++) { 
      if (!messageRead[i]) { 
        allRead = false; 
        break; 
      } 
    } 

    if (allRead) { 
      digitalWrite(LED_PIN, LOW); 
    } 

    // Wait for button release
    while (digitalRead(READ_BUTTON) == LOW) { 
      delay(10); 
    } 

    delay(100); 
  }
  // -------------------------
  // CLEAR BUTTON
  // -------------------------

  if (digitalRead(CLEAR_BUTTON) == LOW && messageCount > 0) {

    lastActivity = millis();

    // Only clear a message that has been read
    if (messageIsDisplayed) {
      // Remove the current message
      for (int i = currentMessage; i < messageCount - 1; i++) {
        messages[i] = messages[i + 1];
      }

      messageCount--;

      // Current position now contains next Message
      messageIsDisplayed = false;

      if (messageCount == 0) {
        currentMessage = 0;
        digitalWrite(LED_PIN, LOW);

        // Show confirmation
        showText("Message Cleared");
        delay(1000);

        showText("No Messages");
        delay(3000);
        
        showHomeScreen();
      } else {
        if (currentMessage >= messageCount) {
          currentMessage = 0;
        }

        // Show confirmation
        showText("Message Cleared");
        delay(1000);

        showMessageCount();
      }
    } else {
      // No accidental unread message deletion
      showText("Read Message First");
      delay(1500);
      showMessageCount();
    }

    // Wait for button release
    while (digitalRead(CLEAR_BUTTON) == LOW) {
      delay(10);
    }

    delay(100);
  }

  if (millis() - lastActivity >= HOME_TIMEOUT) {
    showHomeScreen();
    lastActivity = millis();
  }
}