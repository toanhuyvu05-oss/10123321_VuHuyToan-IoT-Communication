#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 4
#define CS_PIN 10

MD_Parola parola = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

String inputText = "Toan Huy Vu - 10123321";
bool newMessage = false;

// Biến điều khiển mới
uint16_t scrollSpeed = 80;  // Tốc độ mặc định (miligiây/bước). Số càng NHỎ, tốc độ càng NHANH.
textEffect_t scrollDirection = PA_SCROLL_LEFT; // Hướng chạy mặc định (trái)

void setup() {
  Serial.begin(9600);
  parola.begin();
  parola.displayClear();
  
  // Khởi tạo hiển thị lần đầu
  parola.displayText((char*)inputText.c_str(), PA_CENTER, scrollSpeed, 0, scrollDirection, scrollDirection);
  
  Serial.println("San sang nhan lenh:");
  Serial.println("- Nhap chu de hien thi, ket thuc bang Enter.");
  Serial.println("- Nhap 'SPEED=XXX' de thay doi toc do (vd: SPEED=50).");
  Serial.println("- Nhap 'LEFT' hoac 'RIGHT' de thay doi huong chay.");
}

void loop() {
  // Đọc dữ liệu từ Virtual Terminal
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    
    // 1. Xử lý lệnh TỐC ĐỘ (SPEED=XXX)
    if (input.startsWith("SPEED=")) {
      String speedStr = input.substring(6); // Lấy phần số sau "SPEED="
      int newSpeed = speedStr.toInt();
      
      if (newSpeed >= 10 && newSpeed <= 250) { // Giới hạn tốc độ hợp lý
        scrollSpeed = (uint16_t)newSpeed;
        Serial.print("Da thay doi toc do: ");
        Serial.println(scrollSpeed);
        newMessage = true; // Kích hoạt cập nhật hiển thị
      } else {
        Serial.println("Toc do khong hop le. Hay nhap tu 10 den 250.");
      }
    }
    // 2. Xử lý lệnh HƯỚNG CHẠY (LEFT/RIGHT)
    else if (input.equalsIgnoreCase("LEFT")) {
      scrollDirection = PA_SCROLL_LEFT;
      Serial.println("Da thay doi huong chay: TRAI");
      newMessage = true; // Kích hoạt cập nhật hiển thị
    }
    else if (input.equalsIgnoreCase("RIGHT")) {
      scrollDirection = PA_SCROLL_RIGHT;
      Serial.println("Da thay doi huong chay: PHAI");
      newMessage = true; // Kích hoạt cập nhật hiển thị
    }
    // 3. Xử lý TIN NHẮN MỚI
    else {
      inputText = input;
      newMessage = true;
    }
  }

  // Khi có tin nhắn mới hoặc thay đổi thuộc tính → reset và hiển thị dòng mới
  if (newMessage) {
    parola.displayClear();
    parola.displayReset();
    // Sử dụng các biến scrollSpeed và scrollDirection đã cập nhật
    parola.displayText((char*)inputText.c_str(), PA_CENTER, scrollSpeed, 0, scrollDirection, scrollDirection);
    newMessage = false;
  }

  // Cho hiệu ứng chạy liên tục
  if (parola.displayAnimate()) {
    parola.displayReset();
  }
}