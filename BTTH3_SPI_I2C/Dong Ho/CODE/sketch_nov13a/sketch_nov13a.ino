#include <Wire.h>
#include <RTClib.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
RTC_DS1307 rtc;

// Định nghĩa các chân
#define BUZZER_PIN 12
#define MODE_PIN   11
#define UP_PIN     10
#define DOWN_PIN   9
#define SET_PIN    8

// Biến lưu trữ báo thức
byte alarmHour = 6;
byte alarmMinute = 0;
bool isAlarmOn = false;
bool isAlarmRinging = false;
bool alarmTriggered = false; // THÊM: Cờ để tránh kích hoạt lại trong cùng phút

// Biến cho máy trạng thái
enum Mode {
  DISPLAY_TIME,
  SET_ALARM_HOUR,
  SET_ALARM_MINUTE
};
Mode currentMode = DISPLAY_TIME;
Mode lastMode = (Mode)-1;

// Biến cho xử lý nút nhấn
bool lastModeState = HIGH;
bool lastUpState = HIGH;
bool lastDownState = HIGH;
bool lastSetState = HIGH;

unsigned long lastButtonActionTime = 0;
unsigned long ignoreButtonsUntil = 0;

// Biến hiệu ứng nhấp nháy
bool blinkState = false;
unsigned long lastBlinkTime = 0;

void setup() {
  Serial.begin(9600); // THÊM: Debug qua Serial Monitor
  
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);

  if (!rtc.begin()) {
    lcd.print("RTC not found!");
    Serial.println("RTC not found!");
    while (1);
  }

  if (!rtc.isrunning()) {
    lcd.clear();
    lcd.print("RTC adjust...");
    Serial.println("RTC adjusting...");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    delay(2000);
  }

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW); // LOW = tắt (chuẩn)

  pinMode(MODE_PIN, INPUT_PULLUP);
  pinMode(UP_PIN, INPUT_PULLUP);
  pinMode(DOWN_PIN, INPUT_PULLUP);
  pinMode(SET_PIN, INPUT_PULLUP);

  lcd.clear();
  Serial.println("System Ready!");
  
  // **TEST BUZZER - Kêu 3 lần lúc khởi động**
  for (int i = 0; i < 3; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(200);
    digitalWrite(BUZZER_PIN, LOW);
    delay(200);
  }
  Serial.println("Buzzer test completed!");
}

void loop() {
  handleButtons();
  checkAlarm();
  updateDisplay();
  delay(50); // THÊM: Giảm tải CPU và ổn định vòng lặp
}

void handleButtons() {
  if (millis() < ignoreButtonsUntil) {
    lastModeState = (digitalRead(MODE_PIN) == LOW);
    lastUpState = (digitalRead(UP_PIN) == LOW);
    lastDownState = (digitalRead(DOWN_PIN) == LOW);
    lastSetState = (digitalRead(SET_PIN) == LOW);
    return;
  }

  bool modeState = (digitalRead(MODE_PIN) == LOW);
  bool upState = (digitalRead(UP_PIN) == LOW);
  bool downState = (digitalRead(DOWN_PIN) == LOW);
  bool setState = (digitalRead(SET_PIN) == LOW);

  // 1. Tắt báo thức đang kêu (BẤT KỲ NÚT NÀO)
  if (isAlarmRinging && (modeState || upState || downState || setState)) {
    Serial.println("Alarm stopped by button press");
    isAlarmRinging = false;
    alarmTriggered = false;
    digitalWrite(BUZZER_PIN, LOW); // LOW = tắt
    ignoreButtonsUntil = millis() + 500;
    return;
  }

  // 2. Xử lý nút MODE (chỉ phát hiện sườn xuống - nhấn ngắn)
  if (modeState && !lastModeState) { // Phát hiện nhấn xuống
    Serial.println("MODE button pressed");
    if (currentMode == DISPLAY_TIME) {
      currentMode = SET_ALARM_HOUR;
      Serial.println("Entering SET_ALARM_HOUR mode");
    }
  }

  // 3. Xử lý nút UP
  if (upState && (!lastUpState || (millis() - lastButtonActionTime > 200))) {
    if (currentMode == SET_ALARM_HOUR) {
      alarmHour = (alarmHour + 1) % 24;
      Serial.print("Hour: "); Serial.println(alarmHour);
    } else if (currentMode == SET_ALARM_MINUTE) {
      alarmMinute = (alarmMinute + 1) % 60;
      Serial.print("Minute: "); Serial.println(alarmMinute);
    }
    lastButtonActionTime = millis();
  }

  // 4. Xử lý nút DOWN
  if (downState && (!lastDownState || (millis() - lastButtonActionTime > 200))) {
    if (currentMode == SET_ALARM_HOUR) {
      alarmHour = (alarmHour == 0) ? 23 : alarmHour - 1;
      Serial.print("Hour: "); Serial.println(alarmHour);
    } else if (currentMode == SET_ALARM_MINUTE) {
      alarmMinute = (alarmMinute == 0) ? 59 : alarmMinute - 1;
      Serial.print("Minute: "); Serial.println(alarmMinute);
    }
    lastButtonActionTime = millis();
  }

  // 5. Xử lý nút SET
  if (setState && !lastSetState) {
    Serial.println("SET button pressed");
    if (currentMode == SET_ALARM_HOUR) {
      currentMode = SET_ALARM_MINUTE;
      Serial.println("Entering SET_ALARM_MINUTE mode");
    } else if (currentMode == SET_ALARM_MINUTE) {
      currentMode = DISPLAY_TIME;
      isAlarmOn = true; // TỰ ĐỘNG BẬT báo thức sau khi cài đặt
      Serial.println("Alarm saved and enabled!");
      Serial.print("Alarm set for: ");
      Serial.print(alarmHour);
      Serial.print(":");
      Serial.println(alarmMinute);
    }
  }

  // **THÊM: Tính năng bật/tắt báo thức bằng nút UP trong chế độ DISPLAY_TIME**
  if (currentMode == DISPLAY_TIME && upState && !lastUpState) {
    isAlarmOn = !isAlarmOn;
    Serial.print("Alarm toggled: ");
    Serial.println(isAlarmOn ? "ON" : "OFF");
  }

  lastModeState = modeState;
  lastUpState = upState;
  lastDownState = downState;
  lastSetState = setState;
}

void checkAlarm() {
  if (isAlarmRinging) {
    // Hiệu ứng còi beep (logic chuẩn)
    if (millis() % 1000 < 200) {
      digitalWrite(BUZZER_PIN, HIGH); // HIGH = bật
    } else {
      digitalWrite(BUZZER_PIN, LOW);  // LOW = tắt
    }
    return;
  }

  if (isAlarmOn && currentMode == DISPLAY_TIME) {
    DateTime now = rtc.now();
    
    // **SỬA: Kiểm tra giờ + phút + giây < 5 để tránh bỏ lỡ**
    if (now.hour() == alarmHour && 
        now.minute() == alarmMinute && 
        now.second() < 5 && 
        !alarmTriggered) {
      
      Serial.println("ALARM TRIGGERED!");
      isAlarmRinging = true;
      alarmTriggered = true; // Đặt cờ để không kích hoạt lại
    }
    
    // Reset cờ khi sang phút khác
    if (now.minute() != alarmMinute) {
      alarmTriggered = false;
    }
  }
}

void updateDisplay() {
  if (millis() - lastBlinkTime > 500) {
    blinkState = !blinkState;
    lastBlinkTime = millis();
  }

  if (currentMode != lastMode) {
    lcd.clear();
    lastMode = currentMode;
  }

  DateTime now = rtc.now();

  switch (currentMode) {
    case DISPLAY_TIME:
      lcd.setCursor(0, 0);
      lcd.print("Time: ");
      if (now.hour() < 10) lcd.print('0');
      lcd.print(now.hour());
      lcd.print(':');
      if (now.minute() < 10) lcd.print('0');
      lcd.print(now.minute());
      lcd.print(':');
      if (now.second() < 10) lcd.print('0');
      lcd.print(now.second());

      lcd.setCursor(0, 1);
      lcd.print("Alarm: ");
      if (alarmHour < 10) lcd.print('0');
      lcd.print(alarmHour);
      lcd.print(':');
      if (alarmMinute < 10) lcd.print('0');
      lcd.print(alarmMinute);
      lcd.print(isAlarmOn ? " ON " : " OFF");
      lcd.print("  ");

      if (isAlarmRinging && blinkState) {
        lcd.setCursor(0, 1);
        lcd.print("*** WAKE UP! ***");
      }
      break;

    case SET_ALARM_HOUR:
      lcd.setCursor(0, 0);
      lcd.print("Set Hour (UP/DN)");
      lcd.setCursor(0, 1);
      
      if (blinkState) {
        lcd.print("  ");
      } else {
        if (alarmHour < 10) lcd.print('0');
        lcd.print(alarmHour);
      }
      lcd.print(":");
      if (alarmMinute < 10) lcd.print('0');
      lcd.print(alarmMinute);
      lcd.print(" SET>Min ");
      break;

    case SET_ALARM_MINUTE:
      lcd.setCursor(0, 0);
      lcd.print("Set Min (UP/DN) ");
      lcd.setCursor(0, 1);
      if (alarmHour < 10) lcd.print('0');
      lcd.print(alarmHour);
      lcd.print(":");

      if (blinkState) {
        lcd.print("  ");
      } else {
        if (alarmMinute < 10) lcd.print('0');
        lcd.print(alarmMinute);
      }
      lcd.print(" SET>Save ");
      break;
  }
}