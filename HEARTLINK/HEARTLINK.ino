/*
    HEARTLINK - A Retro-Inspired Messaging System
  
    This code implements a retro-inspired messaging system called HEARTLINK.
    It features a retro-style display and user interface.
    The system allows users to send and receive messages in a nostalgic style.
    The interface is designed to evoke the look and feel of classic computer systems.

    - Author: Emma Smith
    - Start Date: 03/09/2026
    - Last Updated: 11/09/2026
    - Version: 0.1
    - License: None (for personal use only)

*/


/*
    SECTIONS
    1: LIBRARIES, DEFINITIONS, AND VARIABLES
    2: RETRO UI HELPER FUNCTIONS
    3: FUNCTIONS
    4: SETUP AND LOOP 
*/

/*
    SECTION 1: LIBRARIES, DEFINITIONS, AND VARIABLES
*/

// -------------------------
// INCLUDE LIBRARIES
// -------------------------

#include <Adafruit_GFX.h> // Core graphics library
#include <SPI.h> // Hardware SPI library
#include <Adafruit_ILI9341.h> // Hardware-specific library for ILI9341

// -------------------------
// PIN DEFINITIONS
// -------------------------

const int LED_PIN = 2; // Onboard LED pin (For notification of new messages)
const int READ_BUTTON = 4; // Pin for the "READ" button
const int CLEAR_BUTTON = 5; // Pin for the "CLEAR" button
const int BUZZER_PIN = 32; // Pin for the buzzer (For notification of new messages)

// -------------------------
// ACTIVITY TIMEOUT VARIABLES
// -------------------------

unsigned long lastActivity = 0; // Timestamp of the last user activity
const unsigned long HOME_TIMEOUT = 20000; // Timeout duration (20 seconds) for returning to the home screen

// -------------------------
// TFT DISPLAY SETUP
// -------------------------

const int TFT_CS = 14; // Chip select pin for the TFT display
const int TFT_DC = 25; // Data/command pin for the TFT display
const int TFT_RST = 26; // Reset pin for the TFT display
const int TFT_BL = 27; // Backlight pin for the TFT display

// -------------------------
// TFT DISPLAY OBJECT
// -------------------------

// Create an instance of the Adafruit_ILI9341 class for the TFT display
Adafruit_ILI9341 tft = Adafruit_ILI9341(
  TFT_CS,
  TFT_DC,
  TFT_RST
);

// -------------------------
// MESSAGE STORAGE
// -------------------------

const int MAX_MESSAGES = 10; // Maximum number of messages that can be stored
String messages[MAX_MESSAGES]; // Array to store messages
bool messageRead[MAX_MESSAGES]; // Array to track whether each message has been read
int messageCount = 0; // Current number of messages stored
int currentMessage = 0; // Index of the currently displayed message
bool messageIsDisplayed = false; // Flag to indicate if a message is currently being displayed

// -------------------------
// MESSAGE PAGE SYSTEM
// -------------------------

const int LINES_PER_PAGE = 3; // Number of lines to display per page
const int MAX_WRAPPED_LINES = 100; // Maximum number of wrapped lines for a message

String wrappedLines[MAX_WRAPPED_LINES]; // Array to store wrapped lines of the current message
int wrappedLineCount = 0; // Number of wrapped lines for the current message
int currentPage = 0; // Index of the currently displayed page of the current message
int totalPages = 1; // Total number of pages for the current message

// -------------------------
// HEARTLINK COLOUR PALETTE
// -------------------------

// Main colours
#define HL_SKY       0x3DBF   // #38B6FF
#define HL_PINK      0xFA16   // #FF41B4
#define HL_WHITE     0xFFFF   // #FFFFFF

// Retro dark outline
#define HL_DARKBLUE  0x218C   // #203060

// Desktop colours 
#define HL_GREEN     0xD7F0   // #D0F0C0
#define HL_YELLOW    0xFFB5   // #FFD700
#define HL_GRID      0xFDB9   // #F5F5DC

/*
    SECTION 2: RETRO UI HELPER FUNCTIONS
*/

// -------------------------
// RETRO UI HELPER FUNCTIONS
// -------------------------

// Function to draw a sparkle effect  
void drawSparkle(int x, int y, int size, uint16_t colour) {
    /*
        Function: drawSparkle
        Description: Draws a sparkle effect on the TFT display at the specified coordinates (x, y) with the given size and colour.
        Parameters:
            - x: The x-coordinate of the center of the sparkle.
            - y: The y-coordinate of the center of the sparkle.
            - size: The size of the sparkle (1 or 2).
            - colour: The colour of the sparkle (16-bit colour value).
    */

    // Draw vertical line of the sparkle
    tft.drawFastVLine(
        x,
        y - size,
        size * 2 + 1,
        colour
    );

    // Draw horizontal line of the sparkle
    tft.drawFastHLine(
        x - size,
        y,
        size * 2 + 1,
        colour
    );

    // Draw diagonal lines of the sparkle if size is 2
    if (size >= 2) {
        tft.drawPixel(x - 1, y - 1, colour);
        tft.drawPixel(x + 1, y - 1, colour);
        tft.drawPixel(x - 1, y + 1, colour);
        tft.drawPixel(x + 1, y + 1, colour);
    }
}

// Draw a pixel art heart
void drawPixelHeart(int x, int y, int scale) {
    /*
        Function: drawPixelHeart
        Description: Draws a pixel art heart on the TFT display at the specified coordinates (x, y) with the given scale.
        Parameters:
            - x: The x-coordinate of the top-left corner of the heart.
            - y: The y-coordinate of the top-left corner of the heart.
            - scale: The scale of the heart (size of each pixel).
    */

    // Define the pixel art heart pattern using a 2D array
    const int heart[5][7] = {

        {0, 1, 1, 0, 1, 1, 0},
        {1, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 1, 1, 1, 1},
        {0, 1, 1, 1, 1, 1, 0},
        {0, 0, 1, 1, 1, 0, 0}

    };

    // Loop through the heart pattern and draw filled rectangles for each pixel
    for (int row = 0; row < 5; row++) {

        // Loop through each column of the heart pattern
        for (int col = 0; col < 7; col++) {

            // If the current pixel is part of the heart (value 1), draw a filled rectangle at the corresponding position
            if (heart[row][col] == 1) {

                tft.fillRect(
                x + (col * scale),
                y + (row * scale),
                scale,
                scale,
                HL_PINK
                );
            }
        }
    }
}

// Draw a retro-style window with a title bar and controls
void drawWindow(
    int x, 
    int y, 
    int w, 
    int h,
    uint16_t titleColour 
    ) {

    /*
        Function: drawWindow
        Description: Draws a retro-style window on the TFT display at the specified coordinates (x, y) with the given width (w), height (h), and title bar colour.
        Parameters:
            - x: The x-coordinate of the top-left corner of the window.
            - y: The y-coordinate of the top-left corner of the window.
            - w: The width of the window.
            - h: The height of the window.
            - titleColour: The colour of the title bar (16-bit colour value).
    */
        
    // Dark blue outer window
    tft.fillRect(
        x,
        y,
        w,
        h,
        HL_DARKBLUE
    );

    // White inner window
    tft.fillRect(
        x + 2,
        y + 2,
        w - 4,
        h - 4,
        HL_WHITE
    );

    // Title bar
    tft.fillRect(
        x + 3,
        y + 3,
        w - 6,
        16,
        titleColour
    );

    // Little retro window controls (three small squares)
    tft.drawRect(
        x + w - 48,
        y + 6,
        8,
        8,
        HL_WHITE
    );

    tft.drawRect(
        x + w - 35,
        y + 6,
        8,
        8,
        HL_WHITE
    );

    tft.drawRect(
        x + w - 22,
        y + 6,
        8,
        8,
        HL_WHITE
    );
}

// Draw a retro-style button with a label
void drawButton(
    int x, 
    int y, 
    int w,
    int h,
    uint16_t colour,
    String label
) {

    /*
        Function: drawButton
        Description: Draws a retro-style button on the TFT display at the specified coordinates (x, y) with the given width (w), height (h), colour, and label.
        Parameters:
            - x: The x-coordinate of the top-left corner of the button.
            - y: The y-coordinate of the top-left corner of the button.
            - w: The width of the button.
            - h: The height of the button.
            - colour: The colour of the button face (16-bit colour value).
            - label: The text label to display on the button.
    */

    // Dark blue button border
    tft.fillRect(
        x,
        y,
        w,
        h,
        HL_DARKBLUE
    );

    // White button face
    tft.fillRect(
        x + 2,
        y + 2,
        w - 4,
        h - 4,
        colour
    );

    // Inner white highlight line
    tft.drawFastHLine(
        x + 4,
        y + 4,
        w - 8,
        HL_WHITE
    );

    // Draw the button label centered on the button
    tft.setTextColor(HL_WHITE);
    tft.setTextSize(1);

    int16_t x1, y1;
    uint16_t textW, textH;

    // Get the bounding box of the label text
    tft.getTextBounds(
        label,
        0,
        0,
        &x1,
        &y1,
        &textW,
        &textH
    );

    int textX = x + (w - textW) / 2;
    int textY = y + (h - textH) / 2;

    tft.setCursor(
        textX,
        textY
    );

    tft.print(label);
}

// Draw a retro-style background with a pixel grid
void drawRetroBackground(uint16_t bgColor) {

    /*
        Function: drawRetroBackground
        Description: Draws a retro-style background on the TFT display with a pixel grid pattern and the specified background colour.
        Parameters:
            - bgColor: The background colour (16-bit colour value).
    */

    // Fill the entire screen with the specified background colour
    tft.fillScreen(bgColor);

    // Faint pink pixel grid 
    for (int x = 0; x < 320; x += 16) {

        tft.drawFastVLine(
        x,
        0,
        240,
        HL_GRID
        );
    }

    for (int y = 0; y < 240; y += 16) {

        tft.drawFastHLine(
        0,
        y,
        320,
        HL_GRID
        );
    }
}

/*
    SECTION 3: FUNCTIONS
*/

// -------------------------
// MESSAGE FUNCTIONS
// -------------------------

// Show the number of messages waiting in the inbox
void showMessageCount() {

    // Draw the retro background in green
    drawRetroBackground(HL_GREEN);

    // Draw yellow status bar at the top
    tft.fillRect(
        0,
        0,
        320,
        45,
        HL_YELLOW
    );

    // Draw the main retro window in sky blue
    drawWindow(
        30,
        35,
        260,
        170,
        HL_SKY
    );

    // Display the "HEARTLINK - INBOX" title in white
    tft.setTextColor(HL_WHITE);
    tft.setTextSize(1);
    tft.setCursor(40, 40);
    tft.println("HEARTLINK - INBOX");

    // Draw a small decorative heart in pink
    drawSparkle(
        252,
        57,
        2,
        HL_PINK
    );

    // Draw the envelope icon in pink
    int envelopeX = 58;
    int envelopeY = 75;

    tft.drawRect(
        envelopeX,
        envelopeY,
        32,
        22,
        HL_PINK
    );

    tft.drawLine(
        envelopeX + 1,
        envelopeY + 1,
        envelopeX + 16,
        envelopeY + 12,
        HL_PINK
    );

    tft.drawLine(
        envelopeX + 30,
        envelopeY + 1,
        envelopeX + 16,
        envelopeY + 12,
        HL_PINK
    );

    // Display the number of messages in dark blue
    tft.setTextColor(HL_DARKBLUE);
    tft.setTextSize(2);
    tft.setCursor(105, 76);

    // Show singular or plural message text based on the message count
    if (messageCount == 1) {
        tft.println("1 MESSAGE");
    } else {
        tft.print(messageCount);
        tft.println(" MESSAGES");
    }

    // Display the "WAITING FOR YOU <3" text in pink
    tft.setTextColor(HL_PINK);
    tft.setTextSize(1);
    tft.setCursor(108, 105);
    tft.println("WAITING FOR YOU <3");

    // Draw a large decorative heart in pink
    drawPixelHeart(
        145,
        125,
        5
    );

    // Draw the "PRESS READ" button in pink
    drawButton(
        88,
        160,
        145,
        30,
        HL_PINK,
        "PRESS READ"
    );
}

// Prepare the message text for display by wrapping it into lines and calculating the number of pages
void prepareMessagePages(String text) {
    /*
        Function: prepareMessagePages
        Description: Prepares the message text for display by wrapping it into lines that fit within the message box and calculating the total number of pages needed to display the message.
        Parameters:
            - text: The message text to be prepared for display.
    */

    // Reset wrapped line count
    wrappedLineCount = 0;

    // Set text properties for measuring text width
    tft.setTextSize(2);
    tft.setTextWrap(false);

    // Maximum width for text wrapping (in pixels)
    int maxWidth = 240;

    // Initialize variables for building lines and words
    String currentLine = "";
    String word = "";

    // Iterate through each character in the text
    for (int i = 0; i <= text.length(); i++) {

        // Get the current character or a space if at the end of the text
        char c;

        // Check if the current index is within the bounds of the text length
        if (i < text.length()) {
            // If within bounds, get the character at the current index
            c = text[i];
        } else {
            // If at the end of the text, set the character to a space to trigger line wrapping
            c = ' ';
        }

        // Check if the current character is a space or newline, indicating the end of a word
        if (c == ' ' || c == '\n') {

            // If the current word is not empty, attempt to add it to the current line
            if (word.length() > 0) {

                // Check if the current line is empty and prepare a test line with the new word
                String testLine = currentLine;

                if (testLine.length() > 0) {
                    testLine += " ";
                }

                // Add the current word to the test line
                testLine += word;

                // Get the bounding box of the test line to check its width
                int16_t x1, y1;
                uint16_t textW, textH;

                tft.getTextBounds(
                    testLine,
                    0,
                    0,
                    &x1,
                    &y1,
                    &textW,
                    &textH
                );

                // LINE FITS WITHIN MAX WIDTH
                // If the test line fits within the maximum width, update the current line to the test line
                if (textW <= maxWidth) {
                    currentLine = testLine;
                } else {

                    // LINE EXCEEDS MAX WIDTH

                    // Save current line first
                    if (currentLine.length() > 0) {

                        // If the current line exceeds the maximum width, save it as a wrapped line and start a new line
                        if (wrappedLineCount < MAX_WRAPPED_LINES) {
                            wrappedLines[wrappedLineCount] = currentLine;
                            wrappedLineCount++;
                        }

                        // Reset current line for the next iteration
                        currentLine = "";
                    }

                    // LINE STILL TOO LONG, NEED TO WRAP WORDS
                    while (word.length() > 0) {

                        // Try to fit as much of the word as possible into a chunk that fits within the maximum width
                        String chunk = "";

                        // Iterate through each character in the word to build a chunk that fits within the maximum width
                        for (int j = 0; j < word.length(); j++) {

                            // Create a test chunk by adding the next character to the current chunk
                            String testChunk = chunk;
                            testChunk += word[j];

                            // Get the bounding box of the test chunk to check its width
                            int16_t tx1, ty1;
                            uint16_t tw, th;

                            tft.getTextBounds(
                                testChunk,
                                0,
                                0,
                                &tx1,
                                &ty1,
                                &tw,
                                &th
                            );

                            // If the test chunk exceeds the maximum width, break the loop to finalize the current chunk
                            if (tw > maxWidth) {
                                break;
                            }

                            chunk = testChunk;
                        }

                        // Safety check
                        if (chunk.length() == 0) {
                            break;
                        }

                        // If the entire word fits after all, keep it as the current line
                        if (chunk.length() == word.length()) {

                            currentLine = chunk;
                            word = "";

                        } else {

                            // Save the chunk as its own line
                            if (wrappedLineCount < MAX_WRAPPED_LINES) {
                                wrappedLines[wrappedLineCount] = chunk;
                                wrappedLineCount++;
                            }

                            word.remove(0, chunk.length());
                        }
                    }
                }

                // Reset the current word for the next iteration
                word = "";
            }

            // Handle newline character to save the current line and start a new line
            if (c == '\n') {

                // If there's a current line, save it
                if (currentLine.length() > 0) {

                // Save the current line as a wrapped line and reset the current line for the next iteration
                if (wrappedLineCount < MAX_WRAPPED_LINES) {
                    wrappedLines[wrappedLineCount] = currentLine;
                    wrappedLineCount++;
                }

                // Reset current line for the next iteration
                currentLine = "";
                }
            }
        } else {
            // If the current character is not a space or newline, add it to the current word
            word += c;
        }
    }

    // Save any remaining text in the current line after processing all characters
    if (currentLine.length() > 0) {

        // Save the current line as a wrapped line and reset the current line for the next iteration
        if (wrappedLineCount < MAX_WRAPPED_LINES) {
            wrappedLines[wrappedLineCount] = currentLine;
            wrappedLineCount++;
        }
    }

    // Calculate the total number of pages needed to display the wrapped lines based on the number of lines per page
    if (wrappedLineCount == 0) {
        // If there are no wrapped lines, set totalPages to 1 to avoid division by zero
        totalPages = 1;
    } else {
        // Calculate total pages based on the number of wrapped lines and lines per page
        totalPages =
        (wrappedLineCount + LINES_PER_PAGE - 1)
        / LINES_PER_PAGE;
    }
}

// Show the current message on the screen with pagination and action buttons
void showMessage() {

    /* 
        Function: showMessage
        Description: Displays the current message on the TFT display with pagination, action buttons, and decorative elements.
        This function prepares the message for display, draws the message window, and handles pagination and user interaction.
    */

    // Draw the retro background in green
    drawRetroBackground(HL_GREEN);

    // Prepare wrapped lines for this message
    prepareMessagePages(messages[currentMessage]);

    // Main message window
    drawWindow(
        12,
        12,
        296,
        216,
        HL_SKY
    );

    // -------------------------
    // WINDOW TITLE
    // -------------------------

    // Display the "HEARTLINK - INBOX" title in white
    tft.setTextColor(HL_WHITE);
    tft.setTextSize(1);
    tft.setCursor(22, 17);

    // Show the current message number and total message count
    tft.print("MESSAGE ");
    tft.print(currentMessage + 1);
    tft.print("/");
    tft.print(messageCount);

    // Show the current page number and total page count
    tft.print("  PAGE ");
    tft.print(currentPage + 1);
    tft.print("/");
    tft.print(totalPages);

    // Little heart in title
    drawPixelHeart(
        270,
        25,
        3
    );

    // -------------------------
    // MESSAGE BOX
    // -------------------------

    // Define the position and size of the message box
    int boxX = 30;
    int boxY = 48;
    int boxW = 260;
    int boxH = 105;

    // Draw the message box background in white
    tft.fillRect(
        boxX,
        boxY,
        boxW,
        boxH,
        HL_WHITE
    );

    // Draw the dark blue border around the message box
    tft.drawRect(
        boxX,
        boxY,
        boxW,
        boxH,
        HL_DARKBLUE
    );

    // Draw the inner white border of the message box
    tft.drawRect(
        boxX + 2,
        boxY + 2,
        boxW - 4,
        boxH - 4,
        HL_WHITE
    );

    // Draw the pink title bar of the message box
    tft.fillRect(
        boxX + 3,
        boxY + 3,
        boxW - 6,
        14,
        HL_PINK
    );

    // Display the "NEW MESSAGE" text in white on the title bar
    tft.setTextColor(HL_WHITE);
    tft.setTextSize(1);
    tft.setCursor(
        boxX + 8,
        boxY + 6
    );

    tft.println("NEW MESSAGE");

    // -------------------------
    // DRAW CURRENT PAGE
    // -------------------------

    // Set text properties for displaying the message content
    tft.setTextColor(HL_DARKBLUE);
    tft.setTextSize(2);
    tft.setTextWrap(false);

    // Define the starting position for displaying the message content
    int messageX = boxX + 10;
    int messageY = boxY + 27;
    int lineHeight = 18;

    // Calculate the range of lines to display for the current page
    int firstLine =
        currentPage * LINES_PER_PAGE;

    int lastLine =
        firstLine + LINES_PER_PAGE;

    if (lastLine > wrappedLineCount) {
        lastLine = wrappedLineCount;
    }

    // Loop through the wrapped lines for the current page and display them on the screen
    for (int i = firstLine; i < lastLine; i++) {

        tft.setCursor(
            messageX,
            messageY
        );

        tft.print(wrappedLines[i]);

        messageY += lineHeight;
    }

    // -------------------------
    // PAGE INDICATOR
    // -------------------------

    // If there are multiple pages, display the current page number and total pages in pink at the bottom of the message box
    if (totalPages > 1) {

        tft.setTextColor(HL_PINK);
        tft.setTextSize(1);

        tft.setCursor(
            135,
            158
        );

        tft.print(currentPage + 1);
        tft.print("/");
        tft.print(totalPages);

    }

    // -------------------------
    // DECORATIONS
    // -------------------------

    // Draw decorative sparkles in pink at the bottom corners of the message box
    drawSparkle(
        20,
        165,
        2,
        HL_PINK
    );

    drawSparkle(
        285,
        165,
        2,
        HL_PINK
    );

    // -------------------------
    // ACTION BUTTONS
    // -------------------------

    // Draw the "CLEAR" button in pink on the left side of the screen
    drawButton(
        45,
        177,
        100,
        30,
        HL_PINK,
        "CLEAR"
    );

    // Draw the "NEXT" button in sky blue on the right side of the screen
    drawButton(
        175,
        177,
        100,
        30,
        HL_SKY,
        "NEXT"
    );
}

// -------------------------
// GENERAL TEXT DISPLAY FUNCTION
// -------------------------

// Show a general text message on the screen
void showText(String text) {

    /*
        Function: showText
        Description: Displays a general text message on the TFT display in a retro-style window.
        Parameters:
            - text: The text message to display.
    */

    // Draw the retro background in green
    drawRetroBackground(HL_GREEN);

    // Draw the main retro window in pink
    drawWindow(
        20,
        18,
        280,
        190,
        HL_PINK
    );

    // Display the "HEARTLINK" title in white
    tft.setTextColor(HL_WHITE);
    tft.setTextSize(1);
    tft.setCursor(30, 23);
    tft.println("HEARTLINK");

    // Draw a small decorative heart in pink
    drawPixelHeart(
        260,
        43,
        3
    );

    // Display the provided text message in dark blue
    int textX = 40;
    int textY = 62;

    tft.setTextColor(HL_DARKBLUE);
    tft.setTextSize(2);
    tft.setCursor(textX, textY);

    // Split the text into words and wrap it to fit within the window
    String currentLine = "";
    String word = "";

    // Loop through each character in the text
    for (int i = 0; i <= text.length(); i++) {

        // Check if the current character is a space or newline
        if (i < text.length() && text[i] != ' ') {
            // If it's not a space, add the character to the current word
            word += text[i];
        } else {
            // If it's a space or newline, check if the current word is not empty
            String testLine = currentLine;

            // If the current line is not empty, add a space before adding the new word
            if (testLine.length() > 0) {
                testLine += " ";
            }

            // Add the current word to the test line
            testLine += word;

            // Get the bounding box of the test line to check its width
            int16_t x1, y1;
            uint16_t w, h;

            tft.getTextBounds(
                testLine,
                0,
                0,
                &x1,
                &y1,
                &w,
                &h
            );

            // Keep text inside window 
            if (w > 235 && currentLine.length() > 0) {
                // If the test line exceeds the maximum width, print the current line and start a new line
                tft.println(currentLine);
                currentLine = word;

            } else {
                // If the test line fits within the maximum width, update the current line to the test line
                currentLine = testLine;
            }

            // Reset the current word for the next iteration
            word = "";

            // Check if the cursor has reached the bottom of the window (y >= 145)
            if (tft.getCursorY() >= 145) {
                break;
            }
        }
    }

    if ( currentLine.length() > 0 && tft.getCursorY() < 145) {
        // Print any remaining text in the current line
        tft.println(currentLine);
    }

    // Draw decorative sparkles in pink and sky blue
    drawSparkle(
        43,
        158,
        2,
        HL_PINK
    );

    drawSparkle(
        265,
        158,
        2,
        HL_SKY
    );

    // Draw the "OK" button in yellow
    drawButton(
        130,
        165,
        60,
        25,
        HL_YELLOW,
        "OK"
    );
}

// -------------------------
// SCREEN FUNCTIONS 
// -------------------------

// Show the home screen with the main interface and message count
void showHomeScreen() {

    /*
        Function: showHomeScreen
        Description: Displays the home screen of the HEARTLINK interface with the main window, message count, and decorative elements.
    */

    // -------------------------
    // RETRO DESKTOP BACKGROUND
    // -------------------------

    // Draw the retro background in green
    drawRetroBackground(HL_GREEN);

    // Soft pastel desktop strips
    tft.fillRect(0, 0, 320, 28, HL_YELLOW);
    tft.fillRect(0, 28, 320, 2, HL_PINK);

    // Tiny desktop decorations
    drawSparkle(12, 8, 2, HL_PINK);
    drawSparkle(300, 8, 2, HL_SKY);


    // -------------------------
    // MAIN HEARTLINK WINDOW
    // -------------------------

    // Draw the main HEARTLINK window in sky blue
    drawWindow(12, 38, 296, 190, HL_SKY);

    // Window title
    tft.setTextColor(HL_WHITE);
    tft.setTextSize(1);
    tft.setCursor(25, 43);
    tft.print("HEARTLINK");


    // -------------------------
    // HEART + WELCOME TEXT
    // -------------------------

    // Draw a large decorative heart in pink at the center of the screen
    drawPixelHeart(160, 76, 4);

    // Display the "HEARTLINK" text in pink below the heart
    tft.setTextColor(HL_PINK);
    tft.setTextSize(2);
    tft.setCursor(111, 105);
    tft.print("HEARTLINK");

    // Display the "CONNECTED & READY" text in dark blue below the HEARTLINK text
    tft.setTextColor(HL_DARKBLUE);
    tft.setTextSize(1);
    tft.setCursor(106, 125);
    tft.print("CONNECTED & READY");


    // Decorative sparkles around the heart
    drawSparkle(70, 100, 3, HL_PINK);
    drawSparkle(244, 101, 3, HL_SKY);
    drawSparkle(82, 136, 2, HL_YELLOW);
    drawSparkle(234, 136, 2, HL_PINK);


    // -------------------------
    // INBOX WINDOW
    // -------------------------

    // Draw the inbox window in pink below the main HEARTLINK window
    drawWindow(40, 145, 240, 58, HL_PINK);

    // Display the "INBOX" text in dark blue on the inbox window
    tft.setTextColor(HL_DARKBLUE);
    tft.setTextSize(1);
    tft.setCursor(53, 150);
    tft.print("INBOX");


    // -------------------------
    // ENVELOPE ICON
    // -------------------------

    // Draw the envelope icon in dark blue on the inbox window
    tft.drawRect(55, 169, 24, 15, HL_DARKBLUE);
    tft.drawLine(55, 169, 67, 179, HL_DARKBLUE);
    tft.drawLine(79, 169, 67, 179, HL_DARKBLUE);


    // -------------------------
    // MESSAGE COUNT
    // -------------------------

    // Display the number of new messages in dark blue on the inbox window
    tft.setTextColor(HL_DARKBLUE);
    tft.setTextSize(1);

    // Show singular or plural message text based on the message count
    // If there are no new messages, display "NO NEW MESSAGES"
    if (messageCount == 0) {

        tft.setCursor(90, 169);
        tft.print("NO NEW MESSAGES");

    }
    // If there is one new message, display "1 NEW MESSAGE <3"
    else if (messageCount == 1) {

        tft.setCursor(90, 169);
        tft.print("1 NEW MESSAGE <3");

    }
    // If there are multiple new messages, display the count followed by "NEW MESSAGES <3"
    else {

        tft.setCursor(90, 169);
        tft.print(messageCount);
        tft.print(" NEW MESSAGES <3");

    }


    // -------------------------
    // STATUS BAR
    // -------------------------

    // Display the system status in dark blue at the bottom of the screen
    tft.setTextColor(HL_DARKBLUE);
    tft.setTextSize(1);

    // Show "SYSTEM STATUS: ONLINE" if there are no new messages, otherwise show "YOU HAVE MAIL! <3"
    if (messageCount == 0) {

        tft.setCursor(49, 210);
        tft.print("SYSTEM STATUS: ONLINE");

    }
    // If there are new messages, display "YOU HAVE MAIL! <3"
    else {

        tft.setCursor(49, 210);
        tft.print("YOU HAVE MAIL! <3");

    }

    // -------------------------
    // FOOTER DECORATION
    // -------------------------

    // Draw a decorative footer text in pink at the bottom of the screen
    tft.setTextColor(HL_PINK);
    tft.setTextSize(1);
    tft.setCursor(138, 220);
    tft.print("* * <3 * *");
}

/*
    SECTION 4: SETUP AND LOOP
*/

// Arduino setup function to initialize pins, serial communication, and the TFT display
void setup() {

    /*
        Function: setup
        Description: Initializes the Arduino pins, serial communication, and the TFT display.
        This function sets up the necessary pin modes, starts serial communication, initializes the TFT display, and shows the home screen.
    */

    // Initialize pin modes for LED, buttons, buzzer, and TFT backlight
    pinMode(LED_PIN, OUTPUT);
    pinMode(READ_BUTTON, INPUT_PULLUP);
    pinMode(CLEAR_BUTTON, INPUT_PULLUP);
    pinMode(BUZZER_PIN, OUTPUT);
    pinMode(TFT_BL, OUTPUT);

    // Start serial communication at a baud rate of 115200
    Serial.begin(115200);

    // Turn off the LED and turn on the TFT backlight
    digitalWrite(LED_PIN, LOW);
    digitalWrite(TFT_BL, HIGH);

    // Initialize the TFT display with the specified pins and settings
    SPI.begin(18, 19, 23, TFT_CS);
    tft.begin();
    tft.setRotation(1);
    tft.fillScreen(ILI9341_BLACK);

    // Show the home screen on the TFT display
    showHomeScreen();
}

// Arduino loop function to handle incoming messages, button presses, and display updates
void loop() {

    /*
        Function: loop
        Description: Main loop function that continuously checks for incoming messages, button presses, and updates the display accordingly.
        This function handles receiving new messages via serial communication, reading button inputs for message navigation and clearing, and managing the display of messages and the home screen.
    */

    // -------------------------
    // RECEIVE A NEW MESSAGE
    // -------------------------

    // Check if there is data available on the serial port
    if (Serial.available()) {

        // Read the incoming message from the serial port until a newline character is encountered
        String newMessage = Serial.readStringUntil('\n');
        newMessage.trim();

        // If the new message is not empty, process it
        if (newMessage.length() > 0) {

            // If there is space in the message inbox, add the new message
            if (messageCount < MAX_MESSAGES) {

                // Add the new message to the messages array and mark it as unread
                messageRead[messageCount] = false;
                messages[messageCount] = newMessage;
                messageCount++;

                // Start reading from the first message
                currentMessage = 0;
                messageIsDisplayed = false;

                // Show number of messages waiting
                showMessageCount();

                // Play a notification sound and flash the LED to indicate a new message has been received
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

            } else {

                // If the inbox is full, show a message indicating that the box is full and play a different notification sound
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

    // Check if the READ button is pressed and there are no messages in the inbox 
    if (digitalRead(READ_BUTTON) == LOW && messageCount == 0) {

        // Show a message indicating that there are no messages to read and return to the home screen after a delay
        showText("No Messages");
        delay(3000);
        showHomeScreen();

    }

    // Check if the READ button is pressed and there are messages in the inbox
    if (digitalRead(READ_BUTTON) == LOW && messageCount > 0) {

        // Update the last activity timestamp to prevent the home screen from appearing due to inactivity
        lastActivity = millis();

        // -------------------------
        // FIRST READ
        // -------------------------

        // If this is the first time reading a message, show the first page of the current message and mark it as displayed
        if (!messageIsDisplayed) {
            currentPage = 0;
            showMessage();
            messageIsDisplayed = true;
        }

        // -------------------------
        // NEXT PAGE
        // -------------------------

        // If the current page is not the last page, show the next page of the current message
        else if (currentPage < totalPages - 1) {
            currentPage++;
            showMessage();
        }

        // -------------------------
        // NEXT MESSAGE
        // -------------------------

        // If the current page is the last page, move to the next message in the inbox and show it
        else {
            currentMessage++;

            if (currentMessage >= messageCount) {
                currentMessage = 0;
            }

            currentPage = 0;
            showMessage();
        }

        // -------------------------
        // MARK MESSAGE AS READ
        // -------------------------

        // Mark the current message as read and check if all messages have been read. 
        // If all messages are read, turn off the LED indicator.
        messageRead[currentMessage] = true;

        bool allRead = true;

        // Check if all messages have been read by iterating through the messageRead array
        for (int i = 0; i < messageCount; i++) {
            // If any message is found to be unread, set allRead to false and break the loop
            if (!messageRead[i]) {
                allRead = false;
                break;
            }
        }

        // If all messages have been read, turn off the LED indicator to indicate that there are no new messages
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

    // Check if the CLEAR button is pressed and there are messages in the inbox
    if (digitalRead(CLEAR_BUTTON) == LOW && messageCount > 0) {

        // Update the last activity timestamp to prevent the home screen from appearing due to inactivity
        lastActivity = millis();

        // Only clear a message that has been read
        if (messageIsDisplayed) {

            // Remove the current message
            for (int i = currentMessage; i < messageCount - 1; i++) {
                messages[i] = messages[i + 1];
                messageRead[i] = messageRead[i + 1];
            }

            messageCount--;
            currentPage = 0;

            // No messages left
            if (messageCount == 0) {

                currentMessage = 0;
                messageIsDisplayed = false;
                digitalWrite(LED_PIN, LOW);

                showText("Message Cleared");
                delay(1000);

                showText("No Messages");
                delay(3000);

                showHomeScreen();

            } else {

                // If we deleted the last message,
                // move back to the new last message
                if (currentMessage >= messageCount) {
                currentMessage = messageCount - 1;
                }

                // Stay in message-reading mode
                messageIsDisplayed = true;

                showText("Message Cleared");
                delay(1000);

                // Show the next available message
                showMessage();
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

    // -------------------------
    // INACTIVITY TIMEOUT
    // -------------------------

    if (millis() - lastActivity >= HOME_TIMEOUT) {
        showHomeScreen();
        lastActivity = millis();
    }
}

// End of HEARTLINK.ino