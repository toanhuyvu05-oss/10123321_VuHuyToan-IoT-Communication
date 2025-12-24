void setup() {
  Serial.begin(9600);       // Khởi tạo UART tốc độ 9600 bps
}

void loop() {
  Serial.println("Toan IoT!"); // Gửi chuỗi ký tự qua UART
  delay(1000);                  // Dừng 1 giây
}