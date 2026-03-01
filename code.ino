/*
 * ═══════════════════════════════════════════════════════════════════════
 *                RFID-BASED FUEL PUMP AUTOMATION SYSTEM
 *                        COMPLETE ESP32 CODE
 * ═══════════════════════════════════════════════════════════════════════
 * 
 * Author: Your Name
 * Date: February 2026
 * Version: 1.0
 * 
 * ═══════════════════════════════════════════════════════════════════════
 * HARDWARE CONNECTIONS:
 * ═══════════════════════════════════════════════════════════════════════
 * 
 * ┌─────────────────────────────────────────────────────────────────────┐
 * │ RFID RC522 MODULE                                                   │
 * ├─────────────────────────────────────────────────────────────────────┤
 * │ SDA  → ESP32 D5  (GPIO 5)                                          │
 * │ SCK  → ESP32 D18 (GPIO 18)                                         │
 * │ MOSI → ESP32 D23 (GPIO 23)                                         │
 * │ MISO → ESP32 D19 (GPIO 19)                                         │
 * │ RST  → ESP32 D22 (GPIO 22)                                         │
 * │ 3.3V → ESP32 3V3 ⚠️ IMPORTANT: Use 3.3V, NOT 5V!                   │
 * │ GND  → ESP32 GND                                                    │
 * └─────────────────────────────────────────────────────────────────────┘
 * 
 * ┌─────────────────────────────────────────────────────────────────────┐
 * │ LCD 16×2 I2C DISPLAY                                                │
 * ├─────────────────────────────────────────────────────────────────────┤
 * │ VCC → 5V (External Power Supply)                                    │
 * │ GND → GND (Common Ground)                                           │
 * │ SDA → ESP32 D21 (GPIO 21)                                          │
 * │ SCL → ESP32 D22 (GPIO 22) ⚠️ Shared with RFID RST                  │
 * └─────────────────────────────────────────────────────────────────────┘
 * 
 * ┌─────────────────────────────────────────────────────────────────────┐
 * │ KEYPAD 4×4 MATRIX                                                   │
 * ├─────────────────────────────────────────────────────────────────────┤
 * │ Row 1 → ESP32 D13 (GPIO 13)                                        │
 * │ Row 2 → ESP32 D12 (GPIO 12)                                        │
 * │ Row 3 → ESP32 D14 (GPIO 14)                                        │
 * │ Row 4 → ESP32 D27 (GPIO 27)                                        │
 * │ Col 1 → ESP32 D26 (GPIO 26)                                        │
 * │ Col 2 → ESP32 D25 (GPIO 25)                                        │
 * │ Col 3 → ESP32 D33 (GPIO 33)                                        │
 * │ Col 4 → ESP32 D32 (GPIO 32)                                        │
 * └─────────────────────────────────────────────────────────────────────┘
 * 
 * ┌─────────────────────────────────────────────────────────────────────┐
 * │ FLOW SENSOR YF-S201                                                 │
 * ├─────────────────────────────────────────────────────────────────────┤
 * │ VCC    → 5V (External Power Supply)                                 │
 * │ GND    → GND (Common Ground)                                        │
 * │ Signal → ESP32 D34 (GPIO 34) ⚠️ Input-only pin                      │
 * └─────────────────────────────────────────────────────────────────────┘
 * 
 * ┌─────────────────────────────────────────────────────────────────────┐
 * │ RELAY MODULE (5V)                                                   │
 * ├─────────────────────────────────────────────────────────────────────┤
 * │ VCC → 5V (External Power Supply)                                    │
 * │ GND → GND (Common Ground)                                           │
 * │ IN  → ESP32 D15 (GPIO 15) - Control Signal                         │
 * │                                                                      │
 * │ Pump Connection via Relay:                                          │
 * │ COM → 12V Power Supply (+)                                          │
 * │ NO  → Pump (+)                                                      │
 * │ NC  → Not connected                                                 │
 * │ Pump (-) → 12V Power Supply (-)                                    │
 * └─────────────────────────────────────────────────────────────────────┘
 * 
 * ═══════════════════════════════════════════════════════════════════════
 * BEFORE UPLOADING - CONFIGURE THESE:
 * ═══════════════════════════════════════════════════════════════════════
 * 
 * 1. WiFi Credentials (Line 120-121)
 * 2. Supabase URL and API Key (Line 124-125)
 * 3. LCD I2C Address (Line 128) - Try 0x27 first, if fails try 0x3F
 * 
 * ═══════════════════════════════════════════════════════════════════════
 * REQUIRED LIBRARIES (Install via Arduino Library Manager):
 * ═══════════════════════════════════════════════════════════════════════
 * 
 * 1. MFRC522           by GithubCommunity
 * 2. LiquidCrystal_I2C by Frank de Brabander
 * 3. Keypad            by Mark Stanley, Alexander Brevig
 * 4. ArduinoJson       by Benoit Blanchon (Version 6.x ONLY, NOT 7.x)
 * 5. WiFi              (Built-in ESP32)
 * 6. HTTPClient        (Built-in ESP32)
 * 
 * ═══════════════════════════════════════════════════════════════════════
 */

// ═══════════════════════════════════════════════════════════════════════
// LIBRARY INCLUDES
// ═══════════════════════════════════════════════════════════════════════

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

// ═══════════════════════════════════════════════════════════════════════
// CONFIGURATION - ⚠️ UPDATE THESE VALUES BEFORE UPLOADING
// ═══════════════════════════════════════════════════════════════════════

// WiFi Credentials
const char* WIFI_SSID = "vivo 1938";          // ⚠️ CHANGE THIS
const char* WIFI_PASSWORD = "123456789";  // ⚠️ CHANGE THIS

// Supabase Configuration
const char* SUPABASE_URL = "https://udboiqbmaioeettqkksu.supabase.co";  // ⚠️ CHANGE THIS
const char* SUPABASE_KEY = "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJpc3MiOiJzdXBhYmFzZSIsInJlZiI6InVkYm9pcWJtYWlvZWV0dHFra3N1Iiwicm9sZSI6ImFub24iLCJpYXQiOjE3NjgyMzI0MjUsImV4cCI6MjA4MzgwODQyNX0.WqgbvIcd-PsZU_T7xBdMbGVpDe8kYrFPzYwnBsS1Uls";  // ⚠️ CHANGE THIS

// LCD I2C Address (Most common: 0x27 or 0x3F)
const uint8_t LCD_I2C_ADDRESS = 0x27;  // ⚠️ Change to 0x3F if LCD doesn't work

// System Configuration
const float DEFAULT_FUEL_PRICE = 100.0;  // Default price per liter (₹)
const int PULSES_PER_LITER = 450;        // YF-S201 Flow sensor calibration
const int RFID_TIMEOUT_MS = 20000;       // RFID card wait timeout (20 seconds)

// ═══════════════════════════════════════════════════════════════════════
// PIN DEFINITIONS
// ═══════════════════════════════════════════════════════════════════════

// RFID RC522 Pins
#define RFID_RST_PIN    22
#define RFID_SS_PIN     5

// Relay Pin (Pump Control)
#define RELAY_PIN       15

// Flow Sensor Pin
#define FLOW_SENSOR_PIN 34

// Keypad Configuration
const byte KEYPAD_ROWS = 4;
const byte KEYPAD_COLS = 4;
byte keypadRowPins[KEYPAD_ROWS] = {13, 12, 14, 27};  // R1, R2, R3, R4
byte keypadColPins[KEYPAD_COLS] = {26, 25, 33, 32};  // C1, C2, C3, C4

// LCD I2C Pins (Hardware I2C)
#define LCD_SDA_PIN     21
#define LCD_SCL_PIN     22

// ═══════════════════════════════════════════════════════════════════════
// HARDWARE OBJECTS INITIALIZATION
// ═══════════════════════════════════════════════════════════════════════

// RFID Reader
MFRC522 rfid(RFID_SS_PIN, RFID_RST_PIN);

// LCD Display (16 columns, 2 rows)
LiquidCrystal_I2C lcd(LCD_I2C_ADDRESS, 16, 2);

// Keypad Layout
char keypadKeys[KEYPAD_ROWS][KEYPAD_COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};
Keypad keypad = Keypad(makeKeymap(keypadKeys), keypadRowPins, keypadColPins, KEYPAD_ROWS, KEYPAD_COLS);

// ═══════════════════════════════════════════════════════════════════════
// GLOBAL VARIABLES
// ═══════════════════════════════════════════════════════════════════════

// Transaction Data
String amountEntered = "";
String scannedCardUID = "";
float userBalance = 0.0;
float fuelPricePerLiter = DEFAULT_FUEL_PRICE;

// Flow Sensor
volatile unsigned long flowPulseCount = 0;
float totalLitersDispensed = 0.0;

// System Status
bool systemReady = false;

// ═══════════════════════════════════════════════════════════════════════
// INTERRUPT SERVICE ROUTINE - Flow Sensor Pulse Counter
// ═══════════════════════════════════════════════════════════════════════

void IRAM_ATTR flowSensorISR() {
  flowPulseCount++;
}

// ═══════════════════════════════════════════════════════════════════════
// SETUP FUNCTION - Runs once at startup
// ═══════════════════════════════════════════════════════════════════════

void setup() {
  // Initialize Serial Communication for debugging
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n\n");
  Serial.println("═══════════════════════════════════════════════════════");
  Serial.println("    RFID-BASED FUEL PUMP AUTOMATION SYSTEM");
  Serial.println("           College IoT Project - 2026");
  Serial.println("═══════════════════════════════════════════════════════\n");
  
  // ─────────────────────────────────────────────────────────────────────
  // Initialize LCD Display
  // ─────────────────────────────────────────────────────────────────────
  Wire.begin(LCD_SDA_PIN, LCD_SCL_PIN);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  
  lcd.setCursor(0, 0);
  lcd.print("RFID Fuel Pump");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  
  Serial.println("[✓] LCD Display initialized");
  
  // ─────────────────────────────────────────────────────────────────────
  // Initialize SPI and RFID Module
  // ─────────────────────────────────────────────────────────────────────
  SPI.begin();
  rfid.PCD_Init();
  
  // Check RFID module
  byte version = rfid.PCD_ReadRegister(rfid.VersionReg);
  if (version == 0x00 || version == 0xFF) {
    Serial.println("[✗] RFID module not detected! Check connections.");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("RFID ERROR!");
    lcd.setCursor(0, 1);
    lcd.print("Check Wiring");
    while(1) { delay(1000); }  // Halt system
  }
  
  Serial.print("[✓] RFID Module initialized (Version: 0x");
  Serial.print(version, HEX);
  Serial.println(")");
  
  // ─────────────────────────────────────────────────────────────────────
  // Initialize GPIO Pins
  // ─────────────────────────────────────────────────────────────────────
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);  // Ensure pump is OFF
  
  pinMode(FLOW_SENSOR_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(FLOW_SENSOR_PIN), flowSensorISR, FALLING);
  
  Serial.println("[✓] Relay and Flow Sensor configured");
  
  // ─────────────────────────────────────────────────────────────────────
  // Connect to WiFi
  // ─────────────────────────────────────────────────────────────────────
  connectToWiFi();
  
  // ─────────────────────────────────────────────────────────────────────
  // Fetch Fuel Price from Database
  // ─────────────────────────────────────────────────────────────────────
  getFuelPriceFromDatabase();
  
  // ─────────────────────────────────────────────────────────────────────
  // System Ready
  // ─────────────────────────────────────────────────────────────────────
  systemReady = true;
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enter Amount:");
  lcd.setCursor(0, 1);
  lcd.print("Rs: ");
  
  Serial.println("\n═══════════════════════════════════════════════════════");
  Serial.println("              ✅ SYSTEM READY FOR USE");
  Serial.println("═══════════════════════════════════════════════════════\n");
  Serial.println("Waiting for user input...\n");
}

// ═══════════════════════════════════════════════════════════════════════
// MAIN LOOP - Runs continuously
// ═══════════════════════════════════════════════════════════════════════

void loop() {
  if (!systemReady) return;
  
  // Read keypad input
  char key = keypad.getKey();
  
  if (key) {
    handleKeypadInput(key);
  }
}

// ═══════════════════════════════════════════════════════════════════════
// FUNCTION: Connect to WiFi Network
// ═══════════════════════════════════════════════════════════════════════

void connectToWiFi() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Connecting WiFi");
  
  Serial.print("[i] Connecting to WiFi: ");
  Serial.println(WIFI_SSID);
  
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    
    lcd.setCursor(attempts % 16, 1);
    lcd.print(".");
    
    attempts++;
  }
  
  Serial.println();
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("[✓] WiFi Connected Successfully!");
    Serial.print("    IP Address: ");
    Serial.println(WiFi.localIP());
    Serial.print("    Signal Strength: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("WiFi Connected");
    lcd.setCursor(0, 1);
    lcd.print(WiFi.localIP());
    delay(2000);
  } else {
    Serial.println("[✗] WiFi Connection FAILED!");
    Serial.println("    Please check:");
    Serial.println("    1. WiFi SSID is correct");
    Serial.println("    2. WiFi password is correct");
    Serial.println("    3. Router is powered on");
    Serial.println("    4. Using 2.4GHz network (not 5GHz)");
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("WiFi Failed!");
    lcd.setCursor(0, 1);
    lcd.print("Check Settings");
    
    while(1) { 
      delay(1000); 
      Serial.println("[!] System halted. Fix WiFi and restart.");
    }
  }
}

// ═══════════════════════════════════════════════════════════════════════
// FUNCTION: Get Current Fuel Price from Database
// ═══════════════════════════════════════════════════════════════════════

void getFuelPriceFromDatabase() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[!] Cannot fetch fuel price - No WiFi connection");
    return;
  }
  
  Serial.println("[i] Fetching fuel price from database...");
  
  HTTPClient http;
  String url = String(SUPABASE_URL) + "/rest/v1/system_config?select=fuel_price_per_liter";
  
  http.begin(url);
  http.addHeader("apikey", SUPABASE_KEY);
  http.addHeader("Authorization", "Bearer " + String(SUPABASE_KEY));
  
  int httpCode = http.GET();
  
  if (httpCode == 200) {
    String payload = http.getString();
    
    StaticJsonDocument<256> doc;
    DeserializationError error = deserializeJson(doc, payload);
    
    if (!error && doc.size() > 0) {
      fuelPricePerLiter = doc[0]["fuel_price_per_liter"];
      Serial.print("[✓] Fuel Price: ₹");
      Serial.print(fuelPricePerLiter, 2);
      Serial.println(" per liter");
    } else {
      Serial.println("[!] Using default fuel price");
    }
  } else {
    Serial.print("[!] HTTP Error ");
    Serial.print(httpCode);
    Serial.println(" - Using default fuel price");
  }
  
  http.end();
}

// ═══════════════════════════════════════════════════════════════════════
// FUNCTION: Handle Keypad Input
// ═══════════════════════════════════════════════════════════════════════

void handleKeypadInput(char key) {
  Serial.print("[Keypad] Key pressed: ");
  Serial.println(key);
  
  // Number keys (0-9) - Enter amount
  if (key >= '0' && key <= '9') {
    if (amountEntered.length() < 6) {  // Limit to 6 digits (max ₹999999)
      amountEntered += key;
      
      lcd.setCursor(4, 1);
      lcd.print(amountEntered);
      lcd.print("   ");
      
      Serial.print("Amount so far: ₹");
      Serial.println(amountEntered);
    } else {
      Serial.println("[!] Maximum amount length reached");
    }
  }
  
  // Clear key (*) - Reset amount
  else if (key == '*') {
    amountEntered = "";
    
    lcd.setCursor(4, 1);
    lcd.print("        ");
    
    Serial.println("[i] Amount cleared");
  }
  
  // Confirm key (#) - Proceed to RFID scanning
  else if (key == '#') {
    if (amountEntered.length() > 0) {
      float amount = amountEntered.toFloat();
      
      if (amount > 0 && amount <= 10000) {  // Reasonable amount check
        Serial.print("[✓] Amount confirmed: ₹");
        Serial.println(amount, 2);
        
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Tap RFID Card");
        lcd.setCursor(0, 1);
        lcd.print("Amt: Rs ");
        lcd.print(amount, 0);
        
        waitForRFIDCard();
      } else {
        Serial.println("[✗] Invalid amount!");
        
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Invalid Amount!");
        delay(2000);
        resetSystem();
      }
    } else {
      Serial.println("[!] No amount entered");
    }
  }
}

// ═══════════════════════════════════════════════════════════════════════
// FUNCTION: Wait for RFID Card Scan
// ═══════════════════════════════════════════════════════════════════════

void waitForRFIDCard() {
  unsigned long startTime = millis();
  
  Serial.println("[i] Waiting for RFID card...");
  Serial.println("    (20 second timeout)");
  
  while (millis() - startTime < RFID_TIMEOUT_MS) {
    // Check if card is present
    if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
      
      // Read UID from card
      scannedCardUID = "";
      for (byte i = 0; i < rfid.uid.size; i++) {
        if (rfid.uid.uidByte[i] < 0x10) {
          scannedCardUID += "0";
        }
        scannedCardUID += String(rfid.uid.uidByte[i], HEX);
      }
      scannedCardUID.toUpperCase();
      
      Serial.print("[✓] Card detected! UID: ");
      Serial.println(scannedCardUID);
      
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Card Detected");
      lcd.setCursor(0, 1);
      lcd.print(scannedCardUID);
      delay(1500);
      
      // Verify balance and dispense fuel
      if (checkUserBalance()) {
        startFuelDispensing();
      } else {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Low Balance!");
        lcd.setCursor(0, 1);
        lcd.print("Bal: Rs ");
        lcd.print(userBalance, 0);
        delay(3000);
        resetSystem();
      }
      
      // Stop RFID reading
      rfid.PICC_HaltA();
      rfid.PCD_StopCrypto1();
      return;
    }
    
    delay(100);
  }
  
  // Timeout - No card detected
  Serial.println("[!] Timeout - No card detected");
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Timeout!");
  lcd.setCursor(0, 1);
  lcd.print("No Card Tapped");
  delay(2000);
  
  resetSystem();
}

// ═══════════════════════════════════════════════════════════════════════
// FUNCTION: Check User Balance in Database
// ═══════════════════════════════════════════════════════════════════════

bool checkUserBalance() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[✗] No internet connection");
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("No Internet!");
    delay(2000);
    
    return false;
  }
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Checking...");
  
  Serial.println("[i] Checking user balance...");
  
  HTTPClient http;
  String url = String(SUPABASE_URL) + "/rest/v1/users?rfid_uid=eq." + scannedCardUID + "&select=wallet_balance,name";
  
  http.begin(url);
  http.addHeader("apikey", SUPABASE_KEY);
  http.addHeader("Authorization", "Bearer " + String(SUPABASE_KEY));
  
  int httpCode = http.GET();
  
  if (httpCode == 200) {
    String payload = http.getString();
    Serial.println("[i] Database response received");
    
    StaticJsonDocument<512> doc;
    DeserializationError error = deserializeJson(doc, payload);
    
    if (error) {
      Serial.print("[✗] JSON parsing error: ");
      Serial.println(error.c_str());
      http.end();
      return false;
    }
    
    if (doc.size() == 0) {
      Serial.println("[✗] Card not registered in database!");
      
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Card Not Found!");
      lcd.setCursor(0, 1);
      lcd.print("Register First");
      delay(3000);
      
      http.end();
      return false;
    }
    
    // Extract user data
    userBalance = doc[0]["wallet_balance"];
    String userName = doc[0]["name"];
    float requiredAmount = amountEntered.toFloat();
    
    Serial.print("[i] User: ");
    Serial.println(userName);
    Serial.print("    Current Balance: ₹");
    Serial.println(userBalance, 2);
    Serial.print("    Required Amount: ₹");
    Serial.println(requiredAmount, 2);
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(userName);
    lcd.setCursor(0, 1);
    lcd.print("Bal:");
    lcd.print(userBalance, 0);
    lcd.print(" Req:");
    lcd.print(requiredAmount, 0);
    delay(2000);
    
    http.end();
    
    // Check if sufficient balance
    if (userBalance >= requiredAmount) {
      Serial.println("[✓] Sufficient balance - Proceeding");
      return true;
    } else {
      Serial.println("[✗] Insufficient balance!");
      return false;
    }
    
  } else {
    Serial.print("[✗] HTTP Error: ");
    Serial.println(httpCode);
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Server Error!");
    lcd.setCursor(0, 1);
    lcd.print("HTTP: ");
    lcd.print(httpCode);
    delay(2000);
    
    http.end();
    return false;
  }
}

// ═══════════════════════════════════════════════════════════════════════
// FUNCTION: Start Fuel Dispensing Process
// ═══════════════════════════════════════════════════════════════════════

void startFuelDispensing() {
  float requestedAmount = amountEntered.toFloat();
  float litersToDispense = requestedAmount / fuelPricePerLiter;
  
  Serial.println("\n═══════════════════════════════════════════════════════");
  Serial.println("                 ⛽ FUEL DISPENSING STARTED");
  Serial.println("═══════════════════════════════════════════════════════");
  Serial.print("  Amount Paid: ₹");
  Serial.println(requestedAmount, 2);
  Serial.print("  Liters to Dispense: ");
  Serial.print(litersToDispense, 2);
  Serial.println(" L");
  Serial.print("  Price per Liter: ₹");
  Serial.println(fuelPricePerLiter, 2);
  Serial.println("═══════════════════════════════════════════════════════\n");
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Dispensing...");
  lcd.setCursor(0, 1);
  lcd.print("Liters: 0.00");
  
  // Reset flow sensor counters
  flowPulseCount = 0;
  totalLitersDispensed = 0.0;
  
  // Start pump via relay
  digitalWrite(RELAY_PIN, HIGH);
  Serial.println("[⛽] Pump STARTED");
  
  unsigned long startTime = millis();
  unsigned long lastDisplayUpdate = millis();
  
  // Dispense fuel until target reached or timeout (2 minutes)
  while (totalLitersDispensed < litersToDispense && (millis() - startTime) < 120000) {
    
    // Calculate liters from pulse count
    totalLitersDispensed = (float)flowPulseCount / (float)PULSES_PER_LITER;
    
    // Update display every 500ms
    if (millis() - lastDisplayUpdate > 500) {
      lcd.setCursor(8, 1);
      lcd.print(totalLitersDispensed, 2);
      lcd.print("  ");
      
      Serial.print("[⛽] Dispensed: ");
      Serial.print(totalLitersDispensed, 3);
      Serial.print(" L (");
      Serial.print((totalLitersDispensed / litersToDispense) * 100, 1);
      Serial.println("%)");
      
      lastDisplayUpdate = millis();
    }
    
    delay(50);
  }
  
  // Stop pump
  digitalWrite(RELAY_PIN, LOW);
  Serial.println("[⛽] Pump STOPPED");
  
  // Calculate actual cost based on dispensed amount
  float actualCost = totalLitersDispensed * fuelPricePerLiter;
  
  Serial.println("\n═══════════════════════════════════════════════════════");
  Serial.println("              ✅ DISPENSING COMPLETE");
  Serial.println("═══════════════════════════════════════════════════════");
  Serial.print("  Total Liters: ");
  Serial.print(totalLitersDispensed, 3);
  Serial.println(" L");
  Serial.print("  Actual Cost: ₹");
  Serial.println(actualCost, 2);
  Serial.println("═══════════════════════════════════════════════════════\n");
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Complete!");
  lcd.setCursor(0, 1);
  lcd.print("Rs: ");
  lcd.print(actualCost, 2);
  delay(2000);
  
  // Update database
  updateDatabaseAfterTransaction(actualCost, totalLitersDispensed);
  
  delay(3000);
  resetSystem();
}

// ═══════════════════════════════════════════════════════════════════════
// FUNCTION: Update Database After Transaction
// ═══════════════════════════════════════════════════════════════════════

void updateDatabaseAfterTransaction(float cost, float liters) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[✗] Cannot save transaction - No internet");
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Save Failed!");
    lcd.setCursor(0, 1);
    lcd.print("No Internet");
    delay(2000);
    
    return;
  }
  
  Serial.println("[i] Updating database...");
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Saving Data...");
  
  HTTPClient http;
  
  // ─────────────────────────────────────────────────────────────────────
  // STEP 1: Update user wallet balance
  // ─────────────────────────────────────────────────────────────────────
  float newBalance = userBalance - cost;
  
  String updateUrl = String(SUPABASE_URL) + "/rest/v1/users?rfid_uid=eq." + scannedCardUID;
  
  http.begin(updateUrl);
  http.addHeader("apikey", SUPABASE_KEY);
  http.addHeader("Authorization", "Bearer " + String(SUPABASE_KEY));
  http.addHeader("Content-Type", "application/json");
  http.addHeader("Prefer", "return=minimal");
  
  String updateBody = "{\"wallet_balance\":" + String(newBalance, 2) + "}";
  int updateCode = http.PATCH(updateBody);
  
  Serial.print("[i] Balance update: HTTP ");
  Serial.println(updateCode);
  
  if (updateCode == 200 || updateCode == 204) {
    Serial.print("[✓] Balance updated: ₹");
    Serial.print(userBalance, 2);
    Serial.print(" → ₹");
    Serial.println(newBalance, 2);
  } else {
    Serial.println("[✗] Balance update failed!");
  }
  
  http.end();
  delay(100);
  
  // ─────────────────────────────────────────────────────────────────────
  // STEP 2: Save transaction record
  // ─────────────────────────────────────────────────────────────────────
  String transUrl = String(SUPABASE_URL) + "/rest/v1/transactions";
  
  http.begin(transUrl);
  http.addHeader("apikey", SUPABASE_KEY);
  http.addHeader("Authorization", "Bearer " + String(SUPABASE_KEY));
  http.addHeader("Content-Type", "application/json");
  http.addHeader("Prefer", "return=minimal");
  
  String transBody = "{\"rfid_uid\":\"" + scannedCardUID + 
                     "\",\"fuel_amount\":" + String(liters, 2) + 
                     ",\"cost\":" + String(cost, 2) + "}";
  int transCode = http.POST(transBody);
  
  Serial.print("[i] Transaction save: HTTP ");
  Serial.println(transCode);
  
  if (transCode == 200 || transCode == 201 || transCode == 204) {
    Serial.println("[✓] Transaction saved successfully!");
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Data Saved!");
    lcd.setCursor(0, 1);
    lcd.print("New Bal: Rs ");
    lcd.print(newBalance, 0);
    delay(2000);
  } else {
    Serial.println("[✗] Transaction save failed!");
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Save Failed!");
    lcd.setCursor(0, 1);
    lcd.print("Check DB");
    delay(2000);
  }
  
  http.end();
}

// ═══════════════════════════════════════════════════════════════════════
// FUNCTION: Reset System for Next Transaction
// ═══════════════════════════════════════════════════════════════════════

void resetSystem() {
  Serial.println("\n[🔄] System reset - Ready for next transaction\n");
  
  // Clear all transaction data
  amountEntered = "";
  scannedCardUID = "";
  userBalance = 0.0;
  totalLitersDispensed = 0.0;
  flowPulseCount = 0;
  
  // Ensure pump is off
  digitalWrite(RELAY_PIN, LOW);
  
  // Reset display
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enter Amount:");
  lcd.setCursor(0, 1);
  lcd.print("Rs: ");
}

// ═══════════════════════════════════════════════════════════════════════
// END OF CODE
// ═══════════════════════════════════════════════════════════════════════