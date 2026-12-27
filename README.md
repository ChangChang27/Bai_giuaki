<div align="center">

# 🏠 SMART HOME IoT

## THIẾT KẾ HỆ THỐNG CHIẾU SÁNG THÔNG MINH VÀ GIÁM SÁT MÔI TRƯỜNG TRONG NHÀ ỨNG DỤNG IoT

*IoT-Based Smart Lighting and Indoor Environmental Monitoring System*

![ESP32](https://img.shields.io/badge/Hardware-ESP32-blue?style=for-the-badge)
![Arduino](https://img.shields.io/badge/Platform-Arduino-00979D?style=for-the-badge)
![MQTT](https://img.shields.io/badge/Protocol-MQTT-660066?style=for-the-badge)
![NodeRED](https://img.shields.io/badge/Dashboard-Node--RED-red?style=for-the-badge)

**Chiếu sáng tự động • Giám sát môi trường • Cảnh báo khí gas • Điều khiển từ xa**

</div>

---

## 📑 Mục lục

- [1. Đặt bài toán](#1-đặt-bài-toán)
- [2. Mục tiêu đề tài](#2-mục-tiêu-đề-tài)
- [3. Thiết kế chức năng](#3-thiết-kế-chức-năng)
- [4. Thiết kế phần cứng](#4-thiết-kế-phần-cứng)
- [5. Kiến trúc hệ thống](#5-kiến-trúc-hệ-thống)
- [6. Kết quả dự kiến](#6-kết-quả-dự-kiến)
- [7. Hạn chế và hướng phát triển](#7-hạn-chế-và-hướng-phát-triển)
- [8. Tài liệu tham khảo](#8-tài-liệu-tham-khảo)

---

## 1. Đặt bài toán

### 🌍 1.1. Bối cảnh thực tế

Cùng với sự phát triển của Internet vạn vật (Internet of Things – IoT), các hệ thống nhà thông minh đang trở thành một xu hướng ứng dụng công nghệ trong đời sống hiện đại.

Việc tích hợp cảm biến, vi điều khiển và công nghệ truyền thông không dây cho phép các thiết bị trong gia đình tự động thu thập thông tin, xử lý dữ liệu và phản hồi theo điều kiện môi trường thực tế.

Trong đó, hệ thống chiếu sáng thông minh kết hợp giám sát môi trường là một ứng dụng có tính thực tiễn cao, góp phần nâng cao sự tiện nghi, tối ưu hóa năng lượng tiêu thụ và hỗ trợ đảm bảo an toàn trong sinh hoạt.

### ⚠️ 1.2. Vấn đề cần giải quyết

Các hệ thống điện và chiếu sáng truyền thống trong gia đình còn tồn tại những hạn chế sau:

| Vấn đề | Ảnh hưởng |
|---|---|
| Điều khiển chiếu sáng thủ công | Người dùng phải trực tiếp thao tác tại từng khu vực |
| Quên tắt đèn khi không sử dụng | Gây lãng phí điện năng |
| Chiếu sáng chưa thích ứng với môi trường | Đèn có thể hoạt động khi ánh sáng tự nhiên đã đủ |
| Thiếu khả năng giám sát môi trường | Khó theo dõi nhiệt độ và độ ẩm trong nhà |
| Thiếu cảnh báo khí gas | Khó nhận biết sớm các dấu hiệu bất thường tại phòng bếp |
| Hạn chế trong điều khiển từ xa | Giảm tính tiện lợi và khả năng quản lý thiết bị |

### 💡 1.3. Giải pháp đề xuất

Đề tài đề xuất xây dựng hệ thống chiếu sáng thông minh và giám sát môi trường trong nhà dựa trên nền tảng IoT, sử dụng ESP32 làm bộ xử lý trung tâm.

Hệ thống được triển khai trên mô hình nhà gồm bốn khu vực chức năng:

- 🛋️ Phòng khách.
- 🛏️ Phòng ngủ.
- 🍳 Phòng bếp.
- 🚶 Hành lang.

Mỗi khu vực được thiết kế với các chức năng phù hợp với nhu cầu sử dụng thực tế. ESP32 tiếp nhận dữ liệu cảm biến, xử lý thông tin và tự động điều khiển các thiết bị theo những điều kiện đã được thiết lập.

Thông qua kết nối Wi-Fi và giao thức MQTT, hệ thống có khả năng trao đổi dữ liệu với máy chủ và cung cấp giao diện giám sát, điều khiển trên Node-RED Dashboard.

Giải pháp hướng tới ba giá trị chính:

> **Tiện nghi – Tiết kiệm năng lượng – Giám sát và hỗ trợ an toàn.**

---

## 2. Mục tiêu đề tài

### 🎯 2.1. Mục tiêu tổng quát

Thiết kế và xây dựng mô hình nhà thông minh có khả năng tự động điều khiển hệ thống chiếu sáng, giám sát các thông số môi trường và cảnh báo bất thường, đồng thời hỗ trợ theo dõi và điều khiển từ xa thông qua công nghệ IoT.

### 📋 2.2. Mục tiêu cụ thể

- Xây dựng mô hình phần cứng sử dụng ESP32 và các cảm biến thực tế.
- Tự động hóa hệ thống chiếu sáng tại bốn khu vực trong nhà.
- Điều chỉnh hoạt động của đèn dựa trên tín hiệu cảm biến hồng ngoại và ánh sáng môi trường.
- Điều khiển chế độ màu và độ sáng đèn bằng kỹ thuật PWM.
- Thu thập dữ liệu nhiệt độ, độ ẩm và tín hiệu cảm biến khí gas.
- Hiển thị thông tin và trạng thái thiết bị trên màn hình OLED.
- Xây dựng hệ thống truyền thông MQTT qua broker online.
- Thiết kế giao diện Node-RED Dashboard trên máy tính và điện thoại.
- Duy trì khả năng điều khiển tại chỗ khi hệ thống mất kết nối Internet.

---

## 3. Thiết kế chức năng

### 3.1. Tổng quan chức năng

| STT | Khu vực | Chức năng | Giải pháp thực hiện |
|:---:|---|---|---|
| 01 | Phòng khách | Chiếu sáng tự động | Cảm biến FC-51 |
| 02 | Phòng khách | Điều khiển thủ công | Nút nhấn |
| 03 | Phòng khách | Giám sát nhiệt độ, độ ẩm | DHT11 |
| 04 | Phòng ngủ | Chuyển đổi màu đèn | LED trắng và LED vàng |
| 05 | Phòng ngủ | Điều chỉnh độ sáng | PWM và nút nhấn |
| 06 | Phòng bếp | Chiếu sáng tự động | FC-51 |
| 07 | Phòng bếp | Cảnh báo khí gas | MQ-2 và LED đỏ |
| 08 | Hành lang | Nhận biết sáng tối | LDR |
| 09 | Hành lang | Chiếu sáng tuần tự | FC-51 và hai LED |
| 10 | Toàn hệ thống | Hiển thị thông tin | OLED SSD1306 |
| 11 | Toàn hệ thống | Truyền thông IoT | Wi-Fi và MQTT |
| 12 | Toàn hệ thống | Giám sát và điều khiển | Node-RED Dashboard |

### 🛋️ 3.2. Phòng khách – Chiếu sáng và giám sát môi trường

Phòng khách được thiết kế với hai phương thức điều khiển đèn, gồm điều khiển tự động thông qua cảm biến và điều khiển thủ công bằng nút nhấn.

Khi FC-51 phát hiện vật cản trong vùng nhận biết, ESP32 tự động bật đèn. Sau khi cảm biến không còn phát hiện vật cản trong 5 giây, hệ thống tự động tắt đèn nhằm hạn chế lãng phí điện năng.

Người dùng cũng có thể thay đổi trạng thái đèn trực tiếp thông qua nút nhấn.

Cảm biến DHT11 được sử dụng để đo nhiệt độ và độ ẩm tại phòng khách. Các thông số được hiển thị trên OLED và truyền đến hệ thống giám sát.

### 🛏️ 3.3. Phòng ngủ – Điều khiển ánh sáng linh hoạt

Phòng ngủ được trang bị hai loại đèn có màu sắc khác nhau nhằm đáp ứng các nhu cầu sử dụng.

| Trạng thái | Mô tả |
|:---:|---|
| 0 | Tắt toàn bộ đèn |
| 1 | Bật đèn trắng |
| 2 | Bật đèn vàng |

Mỗi lần nhấn ngắn nút nhấn, hệ thống chuyển sang trạng thái tiếp theo theo chu trình:

```mermaid
flowchart LR
    A["TẮT"] -->|"Nhấn nút"| B["ĐÈN TRẮNG"]
    B -->|"Nhấn nút"| C["ĐÈN VÀNG"]
    C -->|"Nhấn nút"| A

    style A fill:#e2e8f0,stroke:#64748b,color:#334155
    style B fill:#ffffff,stroke:#94a3b8,color:#334155
    style C fill:#fef3c7,stroke:#d97706,color:#92400e
```

Khi người dùng nhấn giữ nút, ESP32 sử dụng kỹ thuật điều chế độ rộng xung (PWM) để điều chỉnh độ sáng theo chu trình tăng và giảm liên tục.

Khi thả nút, độ sáng hiện tại được giữ nguyên.

### 🍳 3.4. Phòng bếp – Chiếu sáng và cảnh báo khí gas

Phòng bếp tích hợp chức năng chiếu sáng tự động và giám sát tín hiệu khí gas.

Cảm biến FC-51 hỗ trợ điều khiển đèn chiếu sáng dựa trên sự xuất hiện của vật cản.

Cảm biến MQ-2 thu thập giá trị tín hiệu tương tự. ESP32 đọc giá trị ADC và so sánh với ngưỡng cảnh báo đã được thiết lập.

| Điều kiện | Trạng thái |
|---|---|
| Cảm biến đang ổn định | Chờ đo |
| Giá trị ADC dưới ngưỡng | Hoạt động bình thường |
| Giá trị ADC vượt ngưỡng | LED đỏ nhấp nháy |

Hệ thống cung cấp cảnh báo trực quan tại thiết bị và có thể hiển thị trạng thái cảnh báo trên Node-RED Dashboard.

### 🚶 3.5. Hành lang – Chiếu sáng thích ứng với môi trường

Hành lang sử dụng kết hợp cảm biến LDR và FC-51 để xác định điều kiện chiếu sáng.

Hệ thống chỉ tự động bật đèn khi đáp ứng đồng thời hai điều kiện:

- Ánh sáng môi trường ở mức thấp.
- FC-51 phát hiện vật cản.

Hai đèn LED được điều khiển theo trình tự, tạo hiệu ứng chiếu sáng tự động khi di chuyển qua hành lang.

Khi không còn phát hiện vật cản trong 5 giây, hai đèn lần lượt tắt.

Giải pháp giúp giảm thời gian hoạt động không cần thiết của đèn và nâng cao tính tự động hóa của hệ thống.

---

## 4. Thiết kế phần cứng

### 🔌 4.1. Danh sách linh kiện

| Linh kiện | Hình ảnh | Số lượng | Chức năng |
|---|:---:|:---:|---|
| ESP32 DevKit | <img src="esp.png" width="100"> | 1 | Xử lý và điều khiển trung tâm |
| FC-51 | <img src="Screenshot 2026-12-27 092418.png" width="100"> | 3 | Phát hiện vật cản bằng hồng ngoại |
| DHT11 | <img src="Screenshot 2026-12-27 093704.png" width="100"> | 1 | Đo nhiệt độ và độ ẩm |
| MQ-2 | <img src="Screenshot 2026-12-27 094753.png" width="100"> | 1 | Phát hiện khí dễ cháy và khói |
| LDR | <img src="Screenshot 2026-12-27 095804.png" width="100"> | 1 | Nhận biết ánh sáng môi trường |
| LED | <img src="Screenshot 2026-12-27 095835.png" width="100"> | 7 | Chiếu sáng và cảnh báo |
| Nút nhấn | <img src="Screenshot 2026-12-27 095913.png" width="100"> | 2 | Điều khiển thủ công |
| Điện trở | <img src="Screenshot 2026-12-27 100109.png" width="100"> | Nhiều | Hạn dòng và chia áp |

### 📍 4.2. Phân bố chân GPIO

| Khu vực | Linh kiện | Chân ESP32 | Kiểu tín hiệu |
|---|---|:---:|---|
| Phòng khách | LED | GPIO13 | Digital Output |
| Phòng khách | Nút nhấn | GPIO18 | Digital Input |
| Phòng khách | DHT11 | GPIO23 | Digital |
| Phòng khách | FC-51 | GPIO33 | Digital Input |
| Phòng ngủ | LED trắng | GPIO25 | PWM |
| Phòng ngủ | LED vàng | GPIO26 | PWM |
| Phòng ngủ | Nút nhấn | GPIO27 | Digital Input |
| Phòng bếp | LED chiếu sáng | GPIO4 | Digital Output |
| Phòng bếp | LED cảnh báo | GPIO19 | Digital Output |
| Phòng bếp | MQ-2 AO qua cầu chia áp | GPIO34 | ADC |
| Phòng bếp | FC-51 | GPIO35 | Digital Input |
| Hành lang | LED 1 | GPIO16 | Digital Output |
| Hành lang | LED 2 | GPIO17 | Digital Output |
| Hành lang | FC-51 | GPIO32 | Digital Input |
| Hành lang | LDR DO | GPIO39 | Digital Input |
### 📐 4.3. Thiết kế sơ đồ nguyên lý (Schematic)

Sơ đồ nguyên lý được xây dựng nhằm mô tả toàn bộ kết nối điện giữa ESP32 và các linh kiện trong hệ thống nhà thông minh.

Việc thiết kế sơ đồ nguyên lý giúp xác định cách phân bố chân GPIO, tổ chức các đường nguồn, kiểm tra tính tương thích của tín hiệu và hạn chế sai sót trong quá trình lắp ráp phần cứng.

Sơ đồ bao gồm các khối chức năng:

- Khối nguồn cung cấp điện áp 3,3V và 5V.
- Khối xử lý trung tâm ESP32.
- Khối cảm biến FC-51, DHT11, MQ-2 và LDR.
- Khối điều khiển chiếu sáng tại các phòng.
- Khối nút nhấn điều khiển thủ công.
- Khối cảnh báo khí gas.
- Khối hiển thị OLED thông qua giao tiếp I2C.
- Mạch điện trở hạn dòng LED và cầu chia áp MQ-2.

<div align="center">
  <img src="images/schematic.png" width="900">
  <p><i>Hình 1. Sơ đồ nguyên lý hệ thống nhà thông minh sử dụng ESP32.</i></p>
</div>

Sơ đồ nguyên lý là cơ sở để triển khai lắp ráp phần cứng, kiểm tra kết nối, xử lý sự cố và phát triển hệ thống trong tương lai.

### 🏠 4.4. Mô hình phần cứng thực tế

<div align="center">

<img src="mohinh.jpg" width="650">

*Hình 1. Mô hình được triển khai trên phần cứng thực tế.*

</div>

---

## 5. Kiến trúc hệ thống

### 🧩 5.1. Sơ đồ khối tổng thể

```mermaid
flowchart TB

    subgraph INPUT["01 · KHỐI CẢM BIẾN VÀ ĐẦU VÀO"]
        direction LR
        FC["FC-51 ×3<br/>Phát hiện vật cản"]
        DHT["DHT11<br/>Nhiệt độ · Độ ẩm"]
        MQ["MQ-2<br/>Tín hiệu khí gas"]
        LDR["LDR<br/>Ánh sáng"]
        BTN["Nút nhấn ×2<br/>Điều khiển tay"]
    end

    FC --> ESP
    DHT --> ESP
    MQ --> ESP
    LDR --> ESP
    BTN --> ESP

    subgraph CONTROL["02 · KHỐI XỬ LÝ TRUNG TÂM"]
        ESP["ESP32 DevKitC<br/>Arduino Framework"]
        LOGIC["Thu thập dữ liệu<br/>Xử lý logic · ADC · PWM"]
        ESP --> LOGIC
    end

    subgraph ACTUATOR["03 · KHỐI THỰC THI"]
        direction TB
        LR["Phòng khách<br/>LED chiếu sáng"]
        BR["Phòng ngủ<br/>LED trắng · LED vàng"]
        KT["Phòng bếp<br/>LED chiếu sáng · LED cảnh báo"]
        HL["Hành lang<br/>LED 1 · LED 2"]
    end

    subgraph DISPLAY["04 · KHỐI HIỂN THỊ"]
        OLED["OLED SSD1306<br/>Nhiệt độ và trạng thái"]
    end

    subgraph NETWORK["05 · KHỐI TRUYỀN THÔNG"]
        WIFI["Wi-Fi / Internet"]
        BROKER["MQTT Broker Online<br/>Trao đổi dữ liệu qua TLS"]
        WIFI <-->|"MQTT"| BROKER
    end

    subgraph MONITOR["06 · KHỐI GIÁM SÁT VÀ ĐIỀU KHIỂN"]
        NR["Node-RED<br/>Xử lý dữ liệu MQTT"]
        DASH["Dashboard<br/>Biểu đồ · Trạng thái · Nút điều khiển"]
        USER["Máy tính / Điện thoại"]
        NR <--> DASH
        DASH <--> USER
    end

    LOGIC --> LR
    LOGIC --> BR
    LOGIC --> KT
    LOGIC --> HL
    LOGIC --> OLED
    LOGIC <-->|"Dữ liệu và lệnh"| WIFI
    BROKER <--> NR

    classDef sensor fill:#e8f1fc,stroke:#2563eb,color:#1e3a5f
    classDef core fill:#173a63,stroke:#102b46,color:#ffffff
    classDef actuator fill:#eaf7ee,stroke:#16a34a,color:#14532d
    classDef display fill:#f3edff,stroke:#8b5cf6,color:#4c1d95
    classDef network fill:#fff3df,stroke:#ea580c,color:#9a3412
    classDef monitor fill:#e0f4f1,stroke:#0f766e,color:#134e4a

    class FC,DHT,MQ,LDR,BTN sensor
    class ESP,LOGIC core
    class LR,BR,KT,HL actuator
    class OLED display
    class WIFI,BROKER network
    class NR,DASH,USER monitor
```

### 🔄 5.2. Luồng xử lý của hệ thống

```mermaid
flowchart TD
    START(["Khởi động hệ thống"])
    INIT["Khởi tạo GPIO, cảm biến, OLED và Wi-Fi"]
    READ["Đọc dữ liệu cảm biến và nút nhấn"]
    CHECK["Xử lý điều kiện và trạng thái các phòng"]
    OUT["Điều khiển LED và cập nhật OLED"]
    NET{"MQTT đã kết nối?"}
    SEND["Gửi dữ liệu lên broker<br/>Tiếp nhận lệnh điều khiển"]
    LOCAL["Duy trì điều khiển tại chỗ"]

    START --> INIT --> READ --> CHECK --> OUT --> NET
    NET -->|"Có"| SEND
    NET -->|"Không"| LOCAL
    SEND --> READ
    LOCAL --> READ

    style START fill:#173a63,color:#ffffff,stroke:#173a63
    style NET fill:#fff3df,color:#92400e,stroke:#d97706
    style SEND fill:#e0f4f1,color:#134e4a,stroke:#0f766e
    style LOCAL fill:#e8f1fc,color:#1e3a5f,stroke:#2563eb
```

### 🌐 5.3. Giao thức truyền thông MQTT

MQTT được lựa chọn làm giao thức truyền thông nhờ mô hình Publish/Subscribe và khả năng trao đổi dữ liệu phù hợp với các thiết bị IoT.

ESP32 thực hiện gửi dữ liệu cảm biến và trạng thái thiết bị lên MQTT Broker. Node-RED đăng ký nhận các bản tin tương ứng để xử lý và hiển thị dữ liệu.

Khi người dùng thao tác trên Dashboard, Node-RED gửi lệnh điều khiển về ESP32 thông qua MQTT.

| MQTT Topic | Chức năng |
|---|---|
| `trangntt/home01/state` | Dữ liệu cảm biến và trạng thái thiết bị |
| `trangntt/home01/availability` | Trạng thái kết nối |
| `trangntt/home01/cmd/living` | Điều khiển phòng khách |
| `trangntt/home01/cmd/bed` | Chọn chế độ đèn phòng ngủ |
| `trangntt/home01/cmd/level` | Điều chỉnh độ sáng |
| `trangntt/home01/cmd/kitchen` | Điều khiển đèn phòng bếp |
| `trangntt/home01/cmd/hall` | Điều khiển hành lang |

### 💻 5.4. Công nghệ phát triển

| Công nghệ | Vai trò |
|---|---|
| Arduino IDE | Lập trình và nạp chương trình cho ESP32 |
| C/C++ | Xây dựng thuật toán xử lý và điều khiển |
| ADC | Thu thập tín hiệu tương tự |
| PWM | Điều chỉnh độ sáng đèn |
| I2C | Giao tiếp màn hình OLED |
| Wi-Fi | Kết nối mạng |
| MQTT | Truyền và nhận dữ liệu IoT |
| Node-RED | Xây dựng hệ thống xử lý và điều khiển |
| Dashboard | Giám sát trực quan và tương tác người dùng |
| GitHub | Quản lý mã nguồn và tài liệu |

---

## 6. Kết quả dự kiến

Sau khi hoàn thiện toàn bộ hệ thống, đề tài hướng tới các kết quả sau:

| Nội dung | Kết quả mong đợi |
|---|---|
| Chiếu sáng tự động | Điều khiển đèn theo tín hiệu cảm biến |
| Tiết kiệm năng lượng | Giảm thời gian bật đèn không cần thiết |
| Điều khiển phòng ngủ | Chuyển màu và điều chỉnh độ sáng linh hoạt |
| Giám sát môi trường | Thu thập nhiệt độ, độ ẩm và tín hiệu MQ-2 |
| Cảnh báo | Phát hiện tín hiệu khí gas vượt ngưỡng |
| Hiển thị tại chỗ | Theo dõi thông tin trên OLED |
| Giám sát từ xa | Theo dõi dữ liệu trên Node-RED Dashboard |
| Điều khiển từ xa | Thay đổi trạng thái đèn qua MQTT |
| Khả năng vận hành độc lập | Duy trì điều khiển tại chỗ khi mất mạng |

### 📊 Giao diện giám sát

<div align="center">

<img src="Screenshot 2026-12-27 103512.png" width="800">

*Hình 2. Giao diện giám sát và điều khiển hệ thống.*

</div>

### 🌱 Giá trị ứng dụng

Hệ thống minh họa khả năng kết hợp công nghệ IoT với các nhu cầu thực tế trong sinh hoạt gia đình.

Việc tự động hóa chiếu sáng góp phần hạn chế lãng phí năng lượng. Khả năng giám sát môi trường và cảnh báo tại chỗ hỗ trợ người dùng nhận biết những thay đổi bất thường.

Kiến trúc hệ thống có khả năng mở rộng để tích hợp thêm cảm biến và thiết bị điều khiển trong tương lai.

---

## 7. Hạn chế và hướng phát triển

### 7.1. Hạn chế

- Phạm vi phát hiện của FC-51 còn giới hạn.
- Hệ thống chưa có khả năng đếm và xác định chính xác số người.
- Cảm biến MQ-2 cần được ổn định và hiệu chỉnh theo môi trường thực tế.
- Mô hình đang sử dụng đèn LED công suất nhỏ.
- Chức năng điều khiển từ xa phụ thuộc vào kết nối mạng.

### 7.2. Hướng phát triển

- Tích hợp cảm biến hiện diện và đếm người.
- Bổ sung chức năng cảnh báo trên điện thoại.
- Lưu trữ dữ liệu môi trường theo thời gian.
- Giám sát và thống kê điện năng tiêu thụ.
- Tích hợp thêm quạt, điều hòa và thiết bị điện gia dụng.
- Nghiên cứu các thuật toán tối ưu hóa hoạt động chiếu sáng.

> **Lưu ý:** Hệ thống là mô hình nghiên cứu và học tập. Chức năng cảnh báo MQ-2 không thay thế thiết bị báo khí gas hoặc báo cháy chuyên dụng được chứng nhận.

---
## 💻 Mã nguồn chương trình

Chương trình được phát triển bằng ngôn ngữ C/C++ trên Arduino IDE.

📂 [Xem mã nguồn ESP32](SmartHome_Arduino/SmartHome_Arduino.ino)
https://github.com/ChangChang27/Bai_giuaki/blob/main/smart.ino
## 8. Tài liệu tham khảo

1. [ESP32 Technical Documentation – Espressif Systems](https://docs.espressif.com/)
2. [Arduino Documentation](https://docs.arduino.cc/)
3. [MQTT Protocol](https://mqtt.org/)
4. [Node-RED Documentation](https://nodered.org/docs/)
5. [FlowFuse Dashboard](https://dashboard.flowfuse.com/)
6. [MQ-2 Gas Sensor – Winsen](https://www.winsen-sensor.com/sensors/combustible-sensor/mq2.html)

---

<div align="center">
---
---

## 🎬 Video trình diễn thực tế

Video giới thiệu tổng quan mô hình nhà thông minh và trình diễn các chức năng:

- Chiếu sáng tự động tại các khu vực trong nhà.
- Chuyển đổi màu sắc và điều chỉnh độ sáng đèn.
- Giám sát nhiệt độ, độ ẩm và cảnh báo khí gas.
- Giám sát và điều khiển thiết bị thông qua công nghệ IoT.

<div align="center">

### 🏠 SMART HOME IoT – DEMONSTRATION

[![Xem video](https://img.shields.io/badge/▶_XEM_VIDEO_TRÌNH_DIỄN-4285F4?style=for-the-badge)][(https://drive.google.com/drive/folders/1mtDZww9G2sl2zOtXY16IGDV_Yi3M38Tu?usp=drive_link)](https://drive.google.com/drive/folders/1mtDZww9G2sI2zOtXY16IGDV_Yi3M38Tu?usp=drive_link)

*Video trình diễn hoạt động của mô hình trên phần cứng thực tế.*

</div>

---
<h2>🤝 Ý kiến đóng góp</h2>

<p align="justify">
Đề tài được thực hiện với mục đích nghiên cứu, học tập và ứng dụng công nghệ IoT vào thực tiễn. Trong quá trình thiết kế và triển khai, hệ thống khó tránh khỏi những hạn chế và thiếu sót cần tiếp tục hoàn thiện.
</p>

<p align="justify">
Em rất mong nhận được những ý kiến đóng góp, nhận xét và đề xuất từ quý thầy cô cùng các bạn để cải thiện chất lượng và nâng cao tính ứng dụng của đề tài.
</p>

<p align="justify">
Mọi ý kiến đóng góp vui lòng gửi tại 
<a href="https://github.com/ChangChang27/Bai_giuaki/issues">GitHub Issues</a>.
</p>

<p align="center">
<strong>Em xin chân thành cảm ơn! ❤️</strong>
</p>

---

<div align="center">

<h3>THANK YOU FOR YOUR ATTENTION!</h3>

<strong>🏠 SMART HOME IoT – ESP32</strong>

<p><i>Ứng dụng công nghệ IoT hướng tới không gian sống thông minh, tiện nghi và tiết kiệm năng lượng.</i></p>

</div>
