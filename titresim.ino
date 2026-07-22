#include <TinyWireM.h>
#include <EEPROM.h>

#define MPU_ADDR 0x68
#define BUTTON_PIN 3 // PB3 (Fiziksel Pin 2)
#define MOTOR_PIN 4  // PB4 (Fiziksel Pin 3)

unsigned long buttonPressTime = 0;
unsigned long lastTapTime = 0;
int tapCount = 0;
bool isPressing = false;
bool longPressHandled = false;

int refAngleX = 0;
int currentAx = 0;
int hassasiyet = 4000;

unsigned long outOfPositionTime = 0;
bool isOutOfPosition = false;

// Titreşim aralığı değişkenleri
unsigned long previousMotorPulse = 0;
bool motorPulseState = false;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(MOTOR_PIN, OUTPUT);
  digitalWrite(MOTOR_PIN, LOW);
  
  TinyWireM.begin();
  TinyWireM.beginTransmission(MPU_ADDR);
  TinyWireM.write(0x6B);
  TinyWireM.write(0x00);
  TinyWireM.endTransmission();
  
  EEPROM.get(0, refAngleX);
  
  // EEPROM güvenli kontrol
  if(refAngleX < -32000 || refAngleX > 32000) {
    refAngleX = 0;
  }

  digitalWrite(MOTOR_PIN, HIGH); delay(50); digitalWrite(MOTOR_PIN, LOW);
}

void loop() {
  unsigned long currentMillis = millis();

  // 1. SENSÖR OKUMA (Ham X İvmesi - İlk Prototip İçin)
  TinyWireM.beginTransmission(MPU_ADDR);
  TinyWireM.write(0x3B); 
  TinyWireM.endTransmission();
  
  TinyWireM.requestFrom(MPU_ADDR, 2);
  if (TinyWireM.available() == 2) {
    byte xh = TinyWireM.read();
    byte xl = TinyWireM.read();
    currentAx = (xh << 8) | xl;
  }

  // 2. BUTON MANTIĞI
  bool btnState = !digitalRead(BUTTON_PIN); 

  if (btnState && !isPressing) {
    isPressing = true;
    buttonPressTime = currentMillis;
    longPressHandled = false;
  } 
  else if (!btnState && isPressing) {
    isPressing = false;
    unsigned long pressDuration = currentMillis - buttonPressTime;
    
    if (!longPressHandled && pressDuration > 50) {
      tapCount++;
      lastTapTime = currentMillis;
    }
  }

  // Fabrika Ayarı (5 Sn Uzun Basım)
  if (isPressing && !longPressHandled) {
    if (currentMillis - buttonPressTime >= 5000) {
      refAngleX = 0; 
      EEPROM.put(0, refAngleX);
      longPressHandled = true; 
      tapCount = 0; 
      
      digitalWrite(MOTOR_PIN, HIGH); delay(150); digitalWrite(MOTOR_PIN, LOW); delay(150);
      digitalWrite(MOTOR_PIN, HIGH); delay(150); digitalWrite(MOTOR_PIN, LOW);
    }
  }

  // Kalibrasyon (3 Tık)
  if (!isPressing && tapCount > 0) {
    if (currentMillis - lastTapTime > 1000) {
      if (tapCount >= 3) {
        refAngleX = currentAx;
        EEPROM.put(0, refAngleX);
        
        digitalWrite(MOTOR_PIN, HIGH); delay(500); digitalWrite(MOTOR_PIN, LOW);
      }
      tapCount = 0; 
    }
  }

  // 3. MOTOR TETİKLEME (Aralıklı Titreşim + 5 Sn Bekleme)
  int fark = currentAx - refAngleX;
  
  if (abs(fark) > hassasiyet) {
    if (!isOutOfPosition) {
      isOutOfPosition = true;
      outOfPositionTime = currentMillis;
      motorPulseState = false; // Pulse döngüsünü sıfırla
    } 
    else if (currentMillis - outOfPositionTime >= 5000) {
      // 200ms ON, 800ms OFF döngüsü
      if (currentMillis - previousMotorPulse >= (motorPulseState ? 200 : 800)) {
        previousMotorPulse = currentMillis;
        motorPulseState = !motorPulseState;
        digitalWrite(MOTOR_PIN, motorPulseState ? HIGH : LOW);
      }
    }
  } 
  else {
    isOutOfPosition = false;
    digitalWrite(MOTOR_PIN, LOW);
    motorPulseState = false;
  }

  delay(10);
}