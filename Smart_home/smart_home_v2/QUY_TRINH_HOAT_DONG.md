# QUY TRÌNH HOẠT ĐỘNG HỆ THỐNG SMART HOME ESP32

## 📋 TỔNG QUAN HỆ THỐNG

Hệ thống Smart Home ESP32 là một giải pháp IoT tích hợp đa chức năng cho phép:
- Giám sát cảm biến (nhiệt độ, độ ẩm, ánh sáng, khí gas)
- Điều khiển thiết bị (relay) tự động và từ xa
- Giao tiếp qua MQTT, Web, Telegram
- Cập nhật firmware từ xa (OTA)
- Lưu trữ dữ liệu và log

---

## 🔄 QUY TRÌNH KHỞI ĐỘNG HỆ THỐNG

### BƯỚC 1: Power On - Khởi tạo phần cứng
```
ESP32 bật nguồn
    ↓
main.cpp: setup()
    ↓
1. Serial.begin(115200)           → Khởi động Serial Monitor
2. initSystemState()              → Khởi tạo biến toàn cục gState
3. initLogger()                   → Khởi động hệ thống ghi log
4. initStorage()                  → Mount SPIFFS filesystem
5. pinMode(LED_RED/GREEN/RELAY)   → Cấu hình GPIO
```

**Trạng thái LED:**
- LED Xanh: HIGH (sáng)
- LED Đỏ: LOW (tắt)
- Relay: LOW (tắt)

---

### BƯỚC 2: Đọc cấu hình từ bộ nhớ
```
loadConfig()
    ↓
Đọc file /config.json từ SPIFFS
    ↓
    ├─ ✅ Có config → Parse JSON → gConfig (WiFi/MQTT/Telegram...)
    │       ↓
    │   Tiếp tục BƯỚC 3
    │
    └─ ❌ Không có config
            ↓
        startConfigPortal() → VÀO CHẾ ĐỘ AP (Xem phần CONFIG PORTAL)
```

---

### BƯỚC 3: Kết nối WiFi
```
initWiFi()
    ↓
WiFi.mode(WIFI_STA)
WiFi.setHostname(DEVICE_ID)
    ↓
connectWiFi()
    ↓
Thử kết nối đến WiFi (tối đa 10 giây)
    ↓
    ├─ ✅ Thành công
    │       ↓
    │   LED Xanh: ON, LED Đỏ: OFF
    │   gState.wifiConnected = true
    │   Hiển thị IP trên Serial
    │       ↓
    │   Tiếp tục BƯỚC 4
    │
    └─ ❌ Thất bại
            ↓
        LED Đỏ: ON, LED Xanh: OFF
        startConfigPortal() → VÀO CHẾ ĐỘ AP
```

---

### BƯỚC 4: Khởi tạo các dịch vụ
```
Sau khi WiFi kết nối thành công:

1. configTime() → Đồng bộ thời gian NTP
2. initMQTT()   → Kết nối MQTT broker
3. initTelegram() → Cấu hình Telegram bot
4. initHTTPServer() → Bật Web Server (port 80)
5. initOTA()    → Bật OTA update
6. initSensors() → Khởi tạo DHT22, BH1750
7. initRelay()  → Thiết lập relay

✅ Setup hoàn tất!
    ↓
Nháy LED xanh 3 lần
Gửi thông báo boot qua Telegram
```

---

## 🔁 QUY TRÌNH VÒNG LẶP CHÍNH (loop)

### Chu kỳ hoạt động liên tục:

```
┌─────────────────────────────────────┐
│         MAIN LOOP                   │
│  (Chạy liên tục mỗi ~10ms)          │
└─────────────────────────────────────┘
         │
         ├─ [Mỗi 30 giây]
         │   checkWiFiConnection()
         │   → Kiểm tra và tự động kết nối lại WiFi nếu mất
         │
         ├─ [Liên tục]
         │   mqttLoop()
         │   → Duy trì kết nối MQTT, xử lý message
         │
         ├─ [Mỗi 5 giây]
         │   readAllSensors()
         │   → Đọc DHT22 (temp, humidity)
         │   → Đọc BH1750 (light)
         │   → Lưu vào gState.current
         │   evaluateRelayLogic()
         │   → Kiểm tra ngưỡng nhiệt độ → bật/tắt relay
         │
         ├─ [Mỗi 5 giây]
         │   publishSensorData()
         │   → Gửi dữ liệu lên MQTT topic: home/sensors/data
         │
         ├─ [Mỗi 30 giây]
         │   uploadToFirebase()
         │   → Upload dữ liệu lên Firebase (nếu enabled)
         │
         ├─ [Liên tục]
         │   handleHTTPClient()
         │   → Xử lý HTTP request từ web/app
         │
         └─ [Liên tục]
             handleOTA()
             → Lắng nghe OTA update request
```

---

## 🌐 CHẾ ĐỘ CONFIG PORTAL (AP MODE)

### Khi nào vào chế độ này?
- Lần đầu khởi động (chưa có config)
- Kết nối WiFi thất bại
- Reset config qua web

### Quy trình:
```
startConfigPortal()
    ↓
1. WiFi.mode(WIFI_AP)
2. WiFi.softAP("ESP32_IoT_Setup", "12345678")
3. IP AP: 192.168.4.1
4. Bật Web Server trên port 80
    ↓
LED nhấp nháy luân phiên:
- LED Đỏ ↔ LED Xanh (mỗi 500ms)
→ Báo hiệu đang chờ cấu hình
    ↓
Người dùng:
1. Kết nối WiFi "ESP32_IoT_Setup"
2. Mở http://192.168.4.1
3. Nhập thông tin:
   - WiFi SSID/Password
   - MQTT Server/Port/User/Pass
   - Telegram Bot Token
   - Firebase URL
4. Click "Save & Reboot"
    ↓
Lưu vào /config.json
    ↓
ESP.restart()
    ↓
Khởi động lại với cấu hình mới
```

---

## 📡 QUY TRÌNH GIAO TIẾP MQTT

### Kết nối và Subscribe
```
connectMQTT()
    ↓
1. Kết nối đến broker (TLS)
2. Subscribe các topic:
   - home/relay/control  → Nhận lệnh điều khiển
   - home/config         → Nhận cập nhật cấu hình
3. Publish trạng thái ban đầu
```

### Xử lý Message nhận được
```
mqttCallback(topic, payload)
    ↓
    ├─ Topic: "home/relay/control"
    │   Payload: {"action": "ON"} hoặc {"action": "OFF"}
    │       ↓
    │   setRelay(true/false)
    │   publishRelayStatus()
    │
    └─ Topic: "home/config"
        Payload: "25.5" (ngưỡng nhiệt độ mới)
            ↓
        gConfig.temp_threshold_on = 25.5
        Lưu vào SPIFFS
```

### Publish dữ liệu định kỳ
```
publishSensorData() [mỗi 5 giây]
    ↓
Topic: "home/sensors/data"
Payload: {
  "temperature": 25.5,
  "humidity": 60,
  "light": 300,
  "timestamp": 123456
}
```

---

## 🌍 QUY TRÌNH WEB SERVER

### Các endpoint chính:

#### 🔓 Public (không cần xác thực):
```
GET /                    → index.html (giao diện chính)
GET /api/latest          → Dữ liệu sensor mới nhất
GET /api/logs            → Danh sách log hệ thống
```

#### 🔐 Protected (cần Bearer Token):
```
POST /api/login          → Đăng nhập, nhận token
    Request: {"username": "admin", "password": "1234"}
    Response: {"success": true, "token": "abc123..."}

GET /api/status          → Trạng thái đầy đủ hệ thống
    Header: Authorization: Bearer abc123...

POST /api/relay          → Điều khiển relay
    Header: Authorization: Bearer abc123...
    Request: {"action": "ON"}
```

#### ⚙️ Settings (Basic Auth):
```
GET /settings            → Trang cấu hình
POST /save_config        → Lưu cấu hình mới
```

### Quy trình người dùng tương tác:

```
1. Mở trình duyệt → http://192.168.1.4
        ↓
2. Trang index.html tải xuống
        ↓
3. JavaScript tự động gọi /api/latest (mỗi 5s)
        ↓
4. Hiển thị nhiệt độ, độ ẩm, ánh sáng
        ↓
5. Người dùng muốn điều khiển relay
        ↓
6. Click "Đăng nhập"
   → POST /api/login
   → Nhận token
   → Lưu vào localStorage
        ↓
7. Click "BẬT ĐÈN"
   → POST /api/relay với token
   → ESP32 bật relay
   → Web cập nhật giao diện
```

---

## 🤖 QUY TRÌNH TELEGRAM

### Gửi cảnh báo tự động:
```
Điều kiện kích hoạt:
- Nhiệt độ > ngưỡng
- Phát hiện chuyển động (PIR)
- Khí gas vượt mức

    ↓
sendTelegramAlert(message)
    ↓
1. Kiểm tra cooldown (60s giữa các tin)
2. Tạo HTTP request đến Telegram API
3. POST https://api.telegram.org/bot{TOKEN}/sendMessage
4. Payload: {
     "chat_id": "...",
     "text": "🚨 Cảnh báo: Nhiệt độ cao 35°C",
     "parse_mode": "HTML"
   }
```

---

## 🔄 QUY TRÌNH OTA UPDATE

### Upload firmware từ xa:

```
1. Developer chạy:
   platformio run -e esp32dev_ota -t upload

2. PlatformIO kết nối:
   → 192.168.4.1:3232
   → Gửi mật khẩu: iot2025

3. ESP32 nhận yêu cầu:
   ArduinoOTA.onStart()
        ↓
   Dừng SPIFFS (nếu update filesystem)
   In progress: 10%... 50%... 100%

4. ArduinoOTA.onEnd()
        ↓
   ESP.restart()
        ↓
   Khởi động với firmware mới
```

---

## 🚨 QUY TRÌNH ĐIỀU KHIỂN RELAY TỰ ĐỘNG

### Logic tự động:

```
evaluateRelayLogic() [chạy mỗi 5 giây]
    ↓
Kiểm tra nhiệt độ hiện tại
    ↓
    ├─ Nhiệt độ > temp_threshold_on (VD: 30°C)
    │       ↓
    │   setRelay(true)
    │   publishRelayStatus()
    │   publishAlert("high_temp", 35.0)
    │   sendTelegramAlert("🔥 Nhiệt độ cao!")
    │
    └─ Nhiệt độ < temp_threshold_off (VD: 25°C)
            ↓
        setRelay(false)
        publishRelayStatus()
```

### Điều khiển thủ công:

```
Cách 1: Qua Web
    POST /api/relay → {"action": "ON"}
        ↓
    handleAPIRelay()
        ↓
    setRelay(true)

Cách 2: Qua MQTT
    Publish → home/relay/control
    Payload → {"action": "OFF"}
        ↓
    mqttCallback()
        ↓
    setRelay(false)
```

---

## 📊 QUY TRÌNH GHI LOG

### Hệ thống log vòng (Circular Buffer):

```
Mỗi sự kiện quan trọng:
    ↓
addLog(level, message)
    ↓
1. Lưu vào gState.logs[logIndex]
   - timestamp: millis()
   - level: "INFO"/"WARN"/"ERROR"
   - message: "WiFi connected"

2. logIndex = (logIndex + 1) % MAX_LOG_ENTRIES
   → Ghi đè log cũ nhất khi đầy

3. In ra Serial:
   [NHATKY] [INFO] WiFi connected
```

### Truy xuất log:

```
GET /api/logs
    ↓
getLogsJSON()
    ↓
Đọc circular buffer
    ↓
Trả về JSON:
{
  "logs": [
    {"time": 100, "level": "INFO", "msg": "WiFi OK"},
    {"time": 200, "level": "ERROR", "msg": "MQTT fail"}
  ]
}
```

---

## 🔧 QUY TRÌNH BẢO TRÌ

### Reset cấu hình về mặc định:

```
Cách 1: Qua Web
http://192.168.4.1/reset_config (nếu đã thêm)
    ↓
Xóa /config.json
    ↓
ESP.restart()
    ↓
Vào AP mode

Cách 2: Xóa SPIFFS thủ công
Upload Filesystem Image
    ↓
Tất cả file trong SPIFFS bị xóa
```

### Kiểm tra trạng thái:

```
Serial Monitor:
- Xem log real-time
- Kiểm tra IP, RSSI WiFi
- Debug sensor values

Web Dashboard:
- http://IP/api/status
- Xem toàn bộ thông tin hệ thống
```

---

## 📈 SƠ ĐỒ LUỒNG DỮ LIỆU

```
┌─────────────┐
│   SENSORS   │ DHT22, BH1750
└──────┬──────┘
       │ [Read every 5s]
       ▼
┌──────────────────────┐
│   gState.current     │ Temperature, Humidity, Light
└──────┬───────────────┘
       │
       ├──► evaluateRelayLogic() → Relay ON/OFF
       │
       ├──► publishSensorData() → MQTT → Cloud/App
       │
       ├──► uploadToFirebase() → Firebase Database
       │
       ├──► appendSensorLog() → SPIFFS (/logs/)
       │
       └──► Web API (/api/latest) → Browser/Mobile App
```

---

## 🌐 CÁC TẦNG GIAO THỨC KẾT NỐI

### Mô hình OSI và giao thức sử dụng:

```
┌─────────────────────────────────────────────────────────┐
│  TẦNG ỨNG DỤNG (Application Layer)                     │
├─────────────────────────────────────────────────────────┤
│  • HTTP/HTTPS    - Web Server, REST API                │
│  • MQTT          - IoT messaging                        │
│  • mDNS          - Service discovery                    │
│  • NTP           - Time synchronization                 │
│  • Telegram API  - Bot messaging (HTTPS)                │
└─────────────────────────────────────────────────────────┘
         ↓
┌─────────────────────────────────────────────────────────┐
│  TẦNG BẢO MẬT (Security Layer)                         │
├─────────────────────────────────────────────────────────┤
│  • TLS 1.2       - MQTT encryption                      │
│  • Bearer Token  - API authentication                   │
│  • Basic Auth    - Settings page                        │
│  • Password      - OTA update protection                │
└─────────────────────────────────────────────────────────┘
         ↓
┌─────────────────────────────────────────────────────────┐
│  TẦNG VẬN CHUYỂN (Transport Layer)                     │
├─────────────────────────────────────────────────────────┤
│  • TCP           - HTTP, MQTT, OTA                      │
│  • UDP           - mDNS, NTP                            │
└─────────────────────────────────────────────────────────┘
         ↓
┌─────────────────────────────────────────────────────────┐
│  TẦNG MẠNG (Network Layer)                             │
├─────────────────────────────────────────────────────────┤
│  • IPv4          - Địa chỉ IP (192.168.x.x)            │
│  • ICMP          - Ping, network diagnostics            │
│  • DHCP Client   - Tự động nhận IP từ router           │
└─────────────────────────────────────────────────────────┘
         ↓
┌─────────────────────────────────────────────────────────┐
│  TẦNG LIÊN KẾT DỮ LIỆU (Data Link Layer)              │
├─────────────────────────────────────────────────────────┤
│  • WiFi 802.11   - Wireless LAN (2.4GHz)               │
│  • MAC Address   - Địa chỉ vật lý thiết bị             │
└─────────────────────────────────────────────────────────┘
         ↓
┌─────────────────────────────────────────────────────────┐
│  TẦNG VẬT LÝ (Physical Layer)                          │
├─────────────────────────────────────────────────────────┤
│  • ESP32         - Microcontroller (Xtensa dual-core)   │
│  • RF 2.4GHz     - Radio frequency transceiver          │
│  • Antenna       - WiFi antenna (internal/external)     │
│  • DHT22         - Temperature/Humidity sensor          │
│  • BH1750        - Light intensity sensor (I2C)         │
│  • MQ135         - Gas sensor (analog ADC)              │
│  • PIR           - Motion sensor (digital GPIO)         │
│  • Relay         - Switching device (GPIO control)      │
│  • LED (Red/Green) - Status indicators                  │
│  • Buzzer        - Audio alarm                          │
└─────────────────────────────────────────────────────────┘
```

---

## 🔐 CHI TIẾT CÁC GIAO THỨC BẢO MẬT

### 1. WiFi Security (Tầng Data Link)

**Giao thức:** WPA2-PSK (Pre-Shared Key)

```
Quá trình kết nối WiFi:
    ↓
1. ESP32 gửi SSID request
2. Router trả về thông tin mạng
3. 4-way handshake (WPA2):
   ┌─────────────────────────────────┐
   │ ESP32 → Router: ANonce          │
   │ Router → ESP32: SNonce + MIC    │
   │ ESP32 → Router: GTK + MIC       │
   │ Router → ESP32: ACK             │
   └─────────────────────────────────┘
4. Tạo session key (PTK - Pairwise Transient Key)
5. Mã hóa tất cả dữ liệu WiFi với AES-CCMP
```

**Cấu hình trong code:**
```cpp
WiFi.begin(ssid, password);  // WPA2-PSK tự động
WiFi.mode(WIFI_STA);         // Station mode
```

**Bảo mật:**
- ✅ Mã hóa AES 128-bit
- ✅ Bảo vệ khỏi eavesdropping
- ⚠️ PSK phải mạnh (>12 ký tự)

---

### 2. MQTT over TLS (Tầng Application + Security)

**Giao thức:** MQTT v3.1.1 over TLS 1.2

```
Kết nối MQTT an toàn:
    ↓
1. TCP Handshake (port 8883)
   ┌─────────────────────────────────┐
   │ SYN → SYN-ACK → ACK             │
   └─────────────────────────────────┘

2. TLS Handshake:
   ┌─────────────────────────────────────────┐
   │ Client Hello                            │
   │   → Cipher suites supported             │
   │   → TLS version (1.2)                   │
   │                                         │
   │ Server Hello                            │
   │   ← Selected cipher (TLS_RSA_WITH...)  │
   │   ← Server certificate                  │
   │                                         │
   │ [Certificate Verify - SKIPPED]          │
   │   (do setInsecure())                    │
   │                                         │
   │ Change Cipher Spec                      │
   │   → Session key exchange                │
   │                                         │
   │ Encrypted Application Data              │
   │   ↔ MQTT CONNECT packet                 │
   └─────────────────────────────────────────┘

3. MQTT Protocol:
   CONNECT → CONNACK
   SUBSCRIBE → SUBACK
   PUBLISH → (QoS 0: no ack)
```

**Cấu hình trong code:**
```cpp
WiFiClientSecure espClient;
espClient.setInsecure();  // Skip certificate validation
PubSubClient mqttClient(espClient);
mqttClient.setServer(server, 8883);  // TLS port
```

**Bảo mật hiện tại:**
- ✅ Dữ liệu được mã hóa TLS
- ✅ Không thể nghe trộm payload
- ⚠️ Không xác thực server certificate
- ⚠️ Dễ bị Man-in-the-Middle attack

**Nâng cấp khuyến nghị:**
```cpp
const char* ca_cert = R"EOF(
-----BEGIN CERTIFICATE-----
MIIDrzCCApegAwIBAgIQCDvgVpBCRrGhdWrJWZHHSjANBgkqhkiG9w0BAQUFADBh
...
-----END CERTIFICATE-----
)EOF";

espClient.setCACert(ca_cert);  // Thay setInsecure()
```

---

### 3. HTTP/HTTPS Web Server (Tầng Application)

**Giao thức:** HTTP/1.1

```
HTTP Request/Response Flow:
    ↓
┌──────────────────────────────────────┐
│ Client (Browser)                     │
└──────────┬───────────────────────────┘
           │
           │ HTTP GET /api/latest
           │ Host: 192.168.1.4
           │ Connection: keep-alive
           ▼
┌──────────────────────────────────────┐
│ ESP32 Web Server (port 80)           │
│   handleHTTPClient()                 │
└──────────┬───────────────────────────┘
           │
           │ HTTP/1.1 200 OK
           │ Content-Type: application/json
           │ {"temperature": 25.5, ...}
           ▼
┌──────────────────────────────────────┐
│ Browser parses JSON                  │
│ JavaScript updates UI                │
└──────────────────────────────────────┘
```

**HTTP Headers quan trọng:**
```
GET /api/status HTTP/1.1
Host: 192.168.1.4
Authorization: Bearer abc123xyz...  ← Token authentication
Accept: application/json
Connection: keep-alive
```

**Bảo mật HTTP:**
- ⚠️ **Không mã hóa** - plain text
- ✅ Bearer Token bảo vệ API
- ✅ Basic Auth bảo vệ /settings

**Nâng cấp HTTPS (nếu cần):**
```cpp
WebServerSecure server(443);
server.setServerKeyAndCert(server_key, server_cert);
```

---

### 4. Bearer Token Authentication

**Cơ chế:**
```
1. Client đăng nhập:
   POST /api/login
   {"username": "admin", "password": "1234"}
        ↓
2. Server tạo token:
   generateToken() → random 32 chars
   storeToken(token, username, timestamp)
        ↓
3. Server trả về:
   {"success": true, "token": "a8f3k2m..."}
        ↓
4. Client lưu token (localStorage)
        ↓
5. Request tiếp theo:
   GET /api/status
   Authorization: Bearer a8f3k2m...
        ↓
6. Server kiểm tra:
   validateToken(token)
     → check exists in activeTokens[]
     → check not expired (< 24h)
     → return true/false
```

**Code implementation:**
```cpp
struct AuthToken {
  String token;
  String username;
  unsigned long createdAt;
  bool isValid;
};

AuthToken activeTokens[MAX_TOKENS];  // Max 5 concurrent

// Token expires after 24h
#define TOKEN_EXPIRY 86400000
```

**Bảo mật:**
- ✅ Token ngẫu nhiên (32 ký tự)
- ✅ Expire tự động (24h)
- ✅ Giới hạn số token đồng thời
- ⚠️ Không mã hóa transmission (cần HTTPS)

---

### 5. Basic Authentication (Settings Page)

**Giao thức:** HTTP Basic Auth (RFC 7617)

```
Flow:
    ↓
1. Client request:
   GET /settings HTTP/1.1
        ↓
2. Server response:
   HTTP/1.1 401 Unauthorized
   WWW-Authenticate: Basic realm="ESP32"
        ↓
3. Browser hiển thị popup login
   User nhập: username / password
        ↓
4. Browser encode:
   Base64("admin:password") = "YWRtaW46cGFzc3dvcmQ="
        ↓
5. Client retry:
   GET /settings HTTP/1.1
   Authorization: Basic YWRtaW46cGFzc3dvcmQ=
        ↓
6. Server decode & verify:
   Base64.decode() → "admin:password"
   Compare with gConfig.web_username/password
        ↓
7. Access granted → Trả về settings page
```

**Code:**
```cpp
bool authenticateBasic() {
  if (!server.authenticate(
        gConfig.web_username.c_str(), 
        gConfig.web_password.c_str())) {
    server.requestAuthentication();
    return false;
  }
  return true;
}
```

**Bảo mật:**
- ⚠️ Base64 không phải mã hóa (dễ decode)
- ⚠️ Cần HTTPS để bảo vệ credentials
- ✅ Đơn giản, được browser hỗ trợ sẵn

---

### 6. OTA (Over-The-Air) Security

**Giao thức:** ESP8266/ESP32 OTA Protocol

```
OTA Update Flow:
    ↓
1. PlatformIO gửi invitation:
   UDP broadcast → port 3232
   "ESP32_HOSTNAME_OTA"
        ↓
2. ESP32 nhận invitation:
   ArduinoOTA.onStart()
        ↓
3. Password challenge:
   Client → Server: "iot2025"
   Server → MD5(password) compare
        ↓
4. Authentication success:
   Client → Firmware.bin (chunks)
        ↓
5. ESP32 nhận từng chunk:
   ArduinoOTA.onProgress(current, total)
   Write to Flash partition
        ↓
6. Verify MD5 checksum:
   Compare uploaded vs expected
        ↓
7. Set boot partition:
   esp_ota_set_boot_partition(new)
        ↓
8. Reboot:
   ESP.restart()
```

**Code:**
```cpp
ArduinoOTA.setHostname(DEVICE_ID);
ArduinoOTA.setPassword("iot2025");  // MD5 hashed
ArduinoOTA.setPort(3232);

ArduinoOTA.onStart([]() {
  // Stop critical services
});

ArduinoOTA.onError([](ota_error_t error) {
  // OTA_AUTH_ERROR, OTA_BEGIN_ERROR, etc.
});
```

**Bảo mật:**
- ✅ Password protection (MD5)
- ✅ Checksum verification
- ✅ Chỉ trong cùng LAN
- ⚠️ Không mã hóa firmware (plain)

---

### 7. NTP (Network Time Protocol)

**Giao thức:** NTP v4 over UDP (port 123)

```
Time Sync:
    ↓
1. ESP32 gửi NTP request:
   UDP → pool.ntp.org:123
   Timestamp: T1 (client send)
        ↓
2. NTP server response:
   T2 (server receive)
   T3 (server send)
        ↓
3. ESP32 nhận:
   T4 (client receive)
        ↓
4. Tính offset:
   offset = ((T2-T1) + (T3-T4)) / 2
        ↓
5. Set system time:
   settimeofday(tv, nullptr)
```

**Code:**
```cpp
configTime(7 * 3600, 0, "pool.ntp.org", "time.nist.gov");
// GMT+7, no DST
```

**Bảo mật:**
- ⚠️ Không mã hóa
- ⚠️ Dễ bị spoofing
- ℹ️ Chỉ dùng cho timestamp, không nhạy cảm

---

### 8. Telegram Bot API

**Giao thức:** HTTPS REST API

```
Send Message Flow:
    ↓
1. Tạo HTTPS connection:
   WiFiClientSecure → api.telegram.org:443
   TLS handshake
        ↓
2. POST request:
   POST /bot{TOKEN}/sendMessage
   Content-Type: application/json
   {
     "chat_id": "123456789",
     "text": "Temperature: 30°C",
     "parse_mode": "HTML"
   }
        ↓
3. Telegram server response:
   {
     "ok": true,
     "result": {
       "message_id": 123,
       ...
     }
   }
```

**Bảo mật:**
- ✅ HTTPS (TLS 1.2+)
- ✅ Token authentication
- ✅ Telegram server verified
- ⚠️ Token phải giữ bí mật

---

## 🛡️ TỔNG KẾT BẢO MẬT THEO TẦNG

### Bảng tổng hợp:

| Giao thức | Port | Mã hóa | Xác thực | Mức độ an toàn |
|-----------|------|--------|----------|----------------|
| **WiFi (WPA2)** | - | ✅ AES | ✅ PSK | 🟢 Cao |
| **MQTT/TLS** | 8883 | ✅ TLS 1.2 | ⚠️ No cert verify | 🟡 Trung bình |
| **HTTP** | 80 | ❌ Plain | ✅ Bearer Token | 🟠 Thấp |
| **OTA** | 3232 | ❌ Plain | ✅ Password | 🟡 Trung bình |
| **NTP** | 123 | ❌ Plain | ❌ None | 🔴 Rất thấp |
| **Telegram** | 443 | ✅ HTTPS | ✅ Token | 🟢 Cao |

### Điểm yếu chính:
1. **HTTP không mã hóa** → Bearer token có thể bị sniff
2. **MQTT setInsecure** → Dễ bị MITM
3. **NTP không xác thực** → Thời gian có thể bị giả mạo
4. **OTA không mã hóa firmware** → Có thể reverse engineer

### Khuyến nghị nâng cấp bảo mật:

```cpp
// 1. MQTT với certificate đầy đủ
const char* mqtt_ca = "-----BEGIN CERTIFICATE-----...";
espClient.setCACert(mqtt_ca);

// 2. HTTPS cho web server
WebServerSecure server(443);
server.setServerKeyAndCert(server_key, server_cert);

// 3. Encrypted OTA
ArduinoOTA.setPasswordHash(md5("your_strong_password"));

// 4. Rate limiting
unsigned long lastAPICall = 0;
if (millis() - lastAPICall < 1000) {
  server.send(429, "text/plain", "Too many requests");
  return;
}

// 5. Password complexity
bool validatePassword(String pass) {
  return (pass.length() >= 12 && 
          hasUpperCase(pass) && 
          hasLowerCase(pass) && 
          hasDigit(pass));
}
```

---

## 🔒 BẢO MẬT THEO KỊCH BẢN TẤN CÔNG

### Kịch bản 1: Man-in-the-Middle (MITM)

**Mục tiêu:** Nghe lén/thay đổi dữ liệu MQTT

**Phòng thủ hiện tại:**
```
Attacker ← WiFi WPA2 → ESP32 ← TLS (setInsecure) → MQTT Broker
   ❌         ✅              ⚠️
```

**Khuyến nghị:**
```cpp
// Thêm certificate pinning
espClient.setCACert(broker_ca);
espClient.setCertificate(client_cert);
espClient.setPrivateKey(client_key);
```

---

### Kịch bản 2: Brute Force Attack

**Mục tiêu:** Thử đoán mật khẩu web/OTA

**Phòng thủ hiện tại:**
- ❌ Không giới hạn login attempts
- ❌ Không có delay sau sai password

**Khuyến nghị:**
```cpp
// Rate limiting
struct LoginAttempt {
  String ip;
  unsigned long timestamp;
  int count;
};

bool checkRateLimit(String ip) {
  // Block sau 5 lần sai trong 5 phút
  if (attempts[ip].count > 5) {
    if (millis() - attempts[ip].timestamp < 300000) {
      return false;  // Blocked
    }
    attempts[ip].count = 0;  // Reset
  }
  return true;
}
```

---

### Kịch bản 3: Replay Attack

**Mục tiêu:** Gửi lại token/command cũ

**Phòng thủ hiện tại:**
- ✅ Token có expire time (24h)
- ❌ Không có nonce/timestamp trong request

**Khuyến nghị:**
```cpp
// Thêm timestamp vào mỗi request
struct Request {
  String token;
  unsigned long timestamp;
  String nonce;
};

bool validateRequest(Request req) {
  if (abs(millis() - req.timestamp) > 60000) {
    return false;  // Timeout 1 phút
  }
  if (usedNonces.contains(req.nonce)) {
    return false;  // Replay detected
  }
  return true;
}
```

---

*Tài liệu bảo mật và giao thức - Smart Home ESP32 v1.0*

---

## 📱 TÍCH HỢP BÊN NGOÀI

### MQTT Topics Structure:

```
home/
├── sensors/data         (publish) - Dữ liệu cảm biến
├── relay/control        (subscribe) - Nhận lệnh điều khiển
├── relay/status         (publish) - Trạng thái relay
├── config               (subscribe) - Cập nhật cấu hình
└── alert                (publish) - Cảnh báo
```

### API Endpoints Summary:

| Endpoint | Method | Auth | Mô tả |
|----------|--------|------|-------|
| / | GET | None | Giao diện web |
| /api/latest | GET | None | Dữ liệu sensor |
| /api/login | POST | None | Đăng nhập |
| /api/status | GET | Token | Trạng thái đầy đủ |
| /api/relay | POST | Token | Điều khiển relay |
| /api/logs | GET | None | Log hệ thống |
| /settings | GET | Basic | Trang cấu hình |

---

## 🎯 KỊCH BẢN SỬ DỤNG THỰC TẾ

### Kịch bản 1: Lắp đặt lần đầu
```
1. Nạp firmware + filesystem qua USB
2. ESP khởi động → AP mode (LED nháy đỏ/xanh)
3. Kết nối WiFi "ESP32_IoT_Setup"
4. Mở http://192.168.4.1
5. Nhập WiFi nhà, MQTT server, Telegram token
6. Save → ESP reboot
7. Kết nối WiFi nhà thành công → LED xanh sáng
8. Truy cập http://[IP]/
9. Giám sát sensor, điều khiển relay
```

### Kịch bản 2: Sử dụng hàng ngày
```
1. ESP chạy liên tục, tự động:
   - Đọc sensor mỗi 5s
   - Gửi MQTT
   - Bật relay khi nóng
   - Gửi cảnh báo Telegram

2. Người dùng kiểm tra:
   - Mở app/web → xem dữ liệu real-time
   - Điều khiển relay thủ công nếu cần

3. Mất điện → Bật lại:
   - Tự động kết nối WiFi
   - Tiếp tục hoạt động bình thường
```

### Kịch bản 3: Cập nhật firmware
```
1. Sửa code trên máy tính
2. ESP đang chạy, kết nối cùng mạng
3. platformio run -e esp32dev_ota -t upload
4. ESP tự động nhận firmware mới
5. Reboot → Chạy code mới
6. Không cần tháo thiết bị
```

---

## 🆘 XỬ LÝ SỰ CỐ

### WiFi mất kết nối:
```
checkWiFiConnection() phát hiện
    ↓
LED Đỏ: ON, LED Xanh: OFF
    ↓
Tự động reconnect (mỗi 5s)
    ↓
Kết nối lại thành công
    ↓
LED Xanh: ON, LED Đỏ: OFF
```

### MQTT mất kết nối:
```
mqttLoop() phát hiện
    ↓
reconnectMQTT() (mỗi 5s)
    ↓
Kết nối lại thành công
    ↓
Subscribe lại các topic
```

### Sensor đọc lỗi:
```
readAllSensors() → NaN
    ↓
Thử lại 3 lần (SENSOR_READ_RETRIES)
    ↓
Vẫn lỗi → Giữ giá trị cũ
    ↓
Log warning
```

---

## 📝 TỔNG KẾT

Hệ thống hoạt động theo mô hình:
1. **Khởi tạo**: Load config → Kết nối WiFi → Bật dịch vụ
2. **Vòng lặp**: Đọc sensor → Xử lý logic → Giao tiếp IoT
3. **Phục hồi**: Tự động reconnect khi mất kết nối
4. **Bảo trì**: OTA update, config portal, log system

**Tính năng chính:**
- ✅ Giám sát đa cảm biến
- ✅ Điều khiển tự động + thủ công
- ✅ Giao tiếp đa kênh (MQTT/Web/Telegram)
- ✅ Cập nhật từ xa (OTA)
- ✅ Dễ cấu hình (AP mode)
- ✅ Tự phục hồi khi lỗi

**Phù hợp cho:**
- Smart home cá nhân
- Giám sát môi trường
- Tự động hóa dựa trên cảm biến
- Học tập IoT/ESP32

---

*Tài liệu này mô tả chi tiết quy trình hoạt động của hệ thống Smart Home ESP32 v1.0*
*Cập nhật: December 2025*
