# Hệ thống giám sát và điều khiển môi trường STM32 - LoRa - ESP

## Kiến trúc

    Cảm biến --> STM32 (OLED) --LoRa--> ESP Gateway <--> Web
                                            |
                                            +--> Đèn, quạt, động cơ tưới

## Chức năng

### Node cảm biến (STM32, code trong repo này)
- Đọc cảm biến ánh sáng, độ ẩm đất (ADC + DMA) và DHT
- Hiển thị dữ liệu lên OLED
- Gửi dữ liệu tới ESP qua LoRa

### Gateway (ESP)
- Nhận dữ liệu từ STM32 qua LoRa và hiển thị lên web
- Nhận lệnh điều khiển từ web
- Điều chỉnh cường độ sáng đèn
- Điều khiển quạt
- Điều khiển động cơ (mô phỏng tưới cây)


## Tiến độ
- [x] Node cảm biến STM32: đọc cảm biến, hiển thị OLED, gửi LoRa
- [ ] ESP Gateway: nhận dữ liệu LoRa (đang hoàn thành)
- [ ] Giao diện web hiển thị dữ liệu (đang hoàn thành)
- [ ] Điều khiển đèn, quạt, động cơ tưới qua ESP (đang hoàn thành)
