# 🏠 THIẾT KẾ HỆ THỐNG CHIẾU SÁNG THÔNG MINH VÀ GIÁM SÁT MÔI TRƯỜNG TRONG NHÀ ỨNG DỤNG IoT

## 📌 1. Đặt bài toán

💡 **Bối cảnh thực tế**

Trong cuộc sống hiện đại, nhu cầu sử dụng các thiết bị điện thông minh trong gia đình ngày càng tăng. Hệ thống chiếu sáng, giám sát nhiệt độ, độ ẩm và cảnh báo khí gas đóng vai trò quan trọng trong việc nâng cao chất lượng cuộc sống, tiết kiệm năng lượng và đảm bảo an toàn cho người sử dụng.

⚠️ **Vấn đề cần giải quyết**

Trong thực tế, các thiết bị chiếu sáng trong gia đình vẫn thường được điều khiển thủ công, tồn tại một số hạn chế:

- 💡 Đèn có thể bị bỏ quên khi không sử dụng, gây lãng phí điện năng.
- 🌙 Hệ thống chiếu sáng chưa tự động thích ứng với ánh sáng môi trường.
- 🏠 Người dùng phải trực tiếp bật hoặc tắt thiết bị tại từng phòng.
- ⚠️ Khó phát hiện kịp thời những dấu hiệu bất thường liên quan đến khí gas trong phòng bếp.
- 📱 Thiếu khả năng giám sát và điều khiển các thiết bị từ xa.

🚀 **Ý tưởng đề xuất**

Xuất phát từ những vấn đề trên, đề tài đề xuất xây dựng một hệ thống chiếu sáng thông minh kết hợp giám sát môi trường trong nhà ứng dụng công nghệ IoT.

Hệ thống sử dụng ESP32 kết hợp với các cảm biến, nút nhấn và đèn LED để xây dựng mô hình nhà thông minh gồm bốn khu vực: phòng khách, phòng ngủ, phòng bếp và hành lang.

Dữ liệu được truyền thông qua giao thức MQTT, cho phép người dùng theo dõi và điều khiển từ xa trên máy tính hoặc điện thoại thông qua Node-RED Dashboard.

## 🎯 2. Mục tiêu đề tài

- 💡 Xây dựng hệ thống chiếu sáng tự động cho các khu vực trong nhà.
- 🚶 Phát hiện người hoặc vật cản bằng cảm biến hồng ngoại FC-51.
- 🌙 Điều khiển đèn dựa trên điều kiện ánh sáng môi trường.
- 🛏️ Điều khiển màu sắc và độ sáng đèn phòng ngủ.
- 🌡️ Giám sát nhiệt độ và độ ẩm bằng cảm biến DHT11.
- 🔔 Phát hiện và cảnh báo khi tín hiệu cảm biến khí MQ-2 vượt ngưỡng.
- ⚙️ Thu thập và xử lý dữ liệu bằng ESP32.
- 🌐 Truyền dữ liệu thông qua giao thức MQTT.
- 📊 Xây dựng giao diện giám sát và điều khiển bằng Node-RED Dashboard.

## 🛠️ 3. Nội dung chính

| STT | Khu vực | Chức năng | Mô tả |
|:---:|---|---|---|
| 01 | Phòng khách | 💡 Chiếu sáng tự động | Bật đèn khi FC-51 phát hiện vật cản |
| 02 | Phòng khách | 🔘 Điều khiển thủ công | Bật hoặc tắt đèn bằng nút nhấn |
| 03 | Phòng khách | 🌡️ Giám sát môi trường | Đo nhiệt độ và độ ẩm bằng DHT11 |
| 04 | Phòng ngủ | 🎨 Đổi chế độ đèn | Chuyển đổi giữa đèn trắng, đèn vàng và tắt |
| 05 | Phòng ngủ | 🔆 Điều chỉnh độ sáng | Nhấn giữ nút để thay đổi độ sáng bằng PWM |
| 06 | Phòng bếp | 💡 Chiếu sáng tự động | Bật đèn khi FC-51 phát hiện vật cản |
| 07 | Phòng bếp | ⚠️ Cảnh báo khí gas | LED đỏ nhấp nháy khi MQ-2 vượt ngưỡng |
| 08 | Hành lang | 🌙 Nhận biết sáng tối | Sử dụng LDR xác định điều kiện ánh sáng |
| 09 | Hành lang | 🚶 Chiếu sáng tuần tự | Hai LED bật lần lượt khi trời tối và có vật cản |
| 10 | Toàn hệ thống | 🖥️ Hiển thị | OLED hiển thị nhiệt độ và trạng thái đèn |
| 11 | Toàn hệ thống | 📡 Truyền thông | Truyền dữ liệu qua Wi-Fi và MQTT |
| 12 | Toàn hệ thống | 📊 Giám sát từ xa | Theo dõi và điều khiển qua Node-RED Dashboard |

## 🔌 4. Phần cứng sử dụng

| Linh kiện | Số lượng | Hình ảnh | Chức năng |
|---|:---:|---|---|
| ESP32 DevKitC | 1 | ![ESP32](images/esp32.jpg) | Vi điều khiển trung tâm |
| Cảm biến FC-51 | 3 | ![FC-51](images/fc51.jpg) | Phát hiện vật cản |
| Cảm biến DHT11 | 1 | ![DHT11](images/dht11.jpg) | Đo nhiệt độ và độ ẩm |
| Cảm biến MQ-2 | 1 | ![MQ-2](images/mq2.jpg) | Phát hiện khí dễ cháy và khói |
| Cảm biến LDR | 1 | ![LDR](images/ldr.jpg) | Nhận biết ánh sáng môi trường |
| Màn hình OLED SSD1306 | 1 | ![OLED](images/oled.jpg) | Hiển thị thông tin hệ thống |
| Đèn LED | 7 | ![LED](images/led.jpg) | Chiếu sáng và cảnh báo |
| Nút nhấn | 2 | ![Button](images/button.jpg) | Điều khiển thiết bị |
| Điện trở | Nhiều | ![Resistor](images/resistor.jpg) | Hạn dòng và chia áp |
| Nguồn điện 5V | 1 | ![Nguồn](images/power.jpg) | Cấp nguồn cho hệ thống |

### 📍 Bảng kết nối chân ESP32

| Khu vực | Linh kiện | GPIO |
|---|---|:---:|
| Phòng khách | LED chiếu sáng | 13 |
| Phòng khách | Nút nhấn | 18 |
| Phòng khách | DHT11 | 23 |
| Phòng khách | FC-51 | 33 |
| Phòng ngủ | LED trắng | 25 |
| Phòng ngủ | LED vàng | 26 |
| Phòng ngủ | Nút nhấn | 27 |
| Phòng bếp | LED chiếu sáng | 4 |
| Phòng bếp | LED đỏ cảnh báo | 19 |
| Phòng bếp | MQ-2 AO qua cầu chia áp | 34 |
| Phòng bếp | FC-51 | 35 |
| Hành lang | LED 1 | 16 |
| Hành lang | LED 2 | 17 |
| Hành lang | FC-51 | 32 |
| Hành lang | LDR DO | 39 |
| OLED | SDA | 21 |
| OLED | SCL | 22 |

## 🧩 5. Sơ đồ khối hệ thống

Hệ thống được chia thành các khối chức năng chính:

**Khối cảm biến:** Thu thập thông tin về vật cản, ánh sáng môi trường, nhiệt độ, độ ẩm và tín hiệu khí gas thông qua các cảm biến FC-51, LDR, DHT11 và MQ-2.

**Khối điều khiển đầu vào:** Sử dụng nút nhấn để điều khiển thủ công đèn phòng khách, lựa chọn màu đèn và điều chỉnh độ sáng phòng ngủ.

**Khối xử lý trung tâm:** ESP32 tiếp nhận, xử lý dữ liệu cảm biến và thực hiện các thuật toán điều khiển chiếu sáng, cảnh báo khí gas.

**Khối thực thi:** Bao gồm các đèn LED chiếu sáng tại từng khu vực và LED đỏ cảnh báo trong phòng bếp.

**Khối hiển thị:** Sử dụng màn hình OLED để hiển thị nhiệt độ, độ ẩm, trạng thái đèn và cảnh báo khí gas.

**Khối truyền thông:** Sử dụng Wi-Fi và giao thức MQTT để trao đổi dữ liệu với broker online.

**Khối giám sát và điều khiển:** Sử dụng Node-RED Dashboard để người dùng theo dõi thông số và điều khiển các thiết bị từ xa.

### Sơ đồ khối hệ thống

```mermaid
flowchart TB
    subgraph SENSOR["KHỐI CẢM BIẾN"]
        A["FC-51"]
        B["DHT11"]
        C["MQ-2"]
        D["LDR"]
    end

    subgraph INPUT["KHỐI ĐẦU VÀO"]
        E["Nút nhấn phòng khách"]
        F["Nút nhấn phòng ngủ"]
    end

    SENSOR --> ESP
    INPUT --> ESP

    ESP["ESP32 DevKitC"]
    ESP --> PROCESS["Xử lý dữ liệu và điều khiển"]

    subgraph OUTPUT["KHỐI THỰC THI"]
        G["LED phòng khách"]
        H["LED trắng và vàng phòng ngủ"]
        I["LED phòng bếp"]
        J["LED đỏ cảnh báo"]
        K["Hai LED hành lang"]
    end

    PROCESS --> OUTPUT
    PROCESS --> OLED["Màn hình OLED"]

    PROCESS <--> WIFI["Wi-Fi"]
    WIFI <--> MQTT["MQTT Broker Online"]
    MQTT <--> NR["Node-RED Dashboard"]
    NR <--> USER["Máy tính / Điện thoại"]
```

### ⚙️ Nguyên lý hoạt động

**Phòng khách**

- Cảm biến FC-51 phát hiện vật cản và tự động bật đèn.
- Khi không còn phát hiện vật cản, đèn tắt sau 5 giây.
- Người dùng có thể bật hoặc tắt đèn bằng nút nhấn.
- DHT11 đo nhiệt độ và độ ẩm môi trường.

**Phòng ngủ**

- Nhấn nút lần thứ nhất: bật đèn trắng.
- Nhấn nút lần thứ hai: chuyển sang đèn vàng.
- Nhấn nút lần thứ ba: tắt đèn.
- Nhấn giữ khi đèn đang bật: độ sáng thay đổi liên tục từ sáng đến tối rồi sáng trở lại.
- Khi thả nút, hệ thống giữ nguyên độ sáng hiện tại.

**Phòng bếp**

- FC-51 phát hiện vật cản và tự động bật đèn chiếu sáng.
- MQ-2 liên tục thu thập giá trị ADC.
- Khi giá trị ADC vượt ngưỡng đã thiết lập, LED đỏ nhấp nháy để cảnh báo.

**Hành lang**

- LDR xác định điều kiện ánh sáng môi trường.
- Khi trời tối và FC-51 phát hiện vật cản, hai LED sẽ sáng lần lượt.
- Khi không còn phát hiện vật cản trong 5 giây, hai LED tắt lần lượt.
- Khi môi trường đủ sáng, đèn không tự động bật.

## 💻 6. Công nghệ sử dụng

| Công nghệ | Chức năng |
|---|---|
| Arduino IDE | Viết mã, biên dịch và nạp chương trình |
| C/C++ | Ngôn ngữ lập trình ESP32 |
| PWM | Điều chỉnh độ sáng đèn LED |
| ADC | Đọc tín hiệu tương tự từ MQ-2 |
| I2C | Giao tiếp với màn hình OLED |
| Wi-Fi | Kết nối Internet |
| MQTT | Trao đổi dữ liệu giữa ESP32 và broker |
| Node-RED | Xử lý dữ liệu và xây dựng hệ thống giám sát |
| Dashboard | Hiển thị dữ liệu và điều khiển từ xa |
| GitHub | Lưu trữ mã nguồn và tài liệu đồ án |

## 📈 7. Kết quả dự kiến

Sau khi hoàn thành, hệ thống dự kiến đạt được:

**✅ Điều khiển chiếu sáng thông minh tại bốn khu vực trong nhà.**

**✅ Tự động bật, tắt đèn dựa trên cảm biến hồng ngoại và ánh sáng môi trường.**

**✅ Thay đổi màu sắc và điều chỉnh độ sáng đèn phòng ngủ bằng nút nhấn.**

**✅ Đo và giám sát nhiệt độ, độ ẩm môi trường.**

**✅ Cảnh báo bằng LED đỏ khi tín hiệu cảm biến MQ-2 vượt ngưỡng cài đặt.**

**✅ Hiển thị thông tin và trạng thái thiết bị trên màn hình OLED.**

**✅ Truyền dữ liệu và nhận lệnh điều khiển thông qua MQTT Broker.**

**✅ Giám sát và điều khiển các thiết bị trên máy tính hoặc điện thoại thông qua Node-RED Dashboard.**

**✅ Duy trì các chức năng điều khiển tại chỗ khi mất kết nối Internet.**

## ⚠️ 8. Hạn chế và hướng phát triển

### Hạn chế

- FC-51 có khoảng cách phát hiện ngắn và chưa xác định được chính xác số người trong phòng.
- MQ-2 cần được hiệu chỉnh ngưỡng theo điều kiện môi trường thực tế.
- Hệ thống hiện tại sử dụng mô hình LED công suất nhỏ.
- Khả năng điều khiển từ xa phụ thuộc vào kết nối mạng.

Đây là mô hình thử nghiệm phục vụ học tập, không thay thế thiết bị báo khí gas hoặc báo cháy đạt chuẩn an toàn.

### Hướng phát triển

- Bổ sung cảm biến hiện diện và chức năng đếm người.
- Tích hợp cảnh báo qua điện thoại.
- Lưu trữ dữ liệu môi trường để thống kê và phân tích.
- Bổ sung chức năng đo và thống kê điện năng tiêu thụ.
- Mở rộng điều khiển quạt, điều hòa và các thiết bị điện khác.

## 📚 9. Tài liệu tham khảo

1. [Tài liệu ESP32 – Espressif Systems](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/)
2. [Trang chủ Arduino](https://www.arduino.cc/)
3. [Tài liệu Node-RED](https://nodered.org/docs/)
4. [Trang chủ giao thức MQTT](https://mqtt.org/)
5. [FlowFuse Dashboard](https://dashboard.flowfuse.com/)
6. [Tài liệu cảm biến MQ-2](https://www.winsen-sensor.com/sensors/combustible-sensor/mq2.html)
