# SMART SHOE — Direct Bluetooth Browser Dashboard

The dashboard supports **both Bluetooth Low Energy (BLE GATT)** and **Bluetooth Classic SPP** directly from the browser. Both transports use the same CSV packet and dashboard processing. **No Python bridge, local relay server, CMD window, Firebase, or cloud database is required.**

## Connect directly

1. Upload the updated `SMART_SHOE_CLASSIC.ino` to an original ESP32 board (ESP32-WROOM / ESP32-D0WD-V3; not ESP32-S3).
2. Open the GitHub Pages dashboard in desktop Chrome or Edge over HTTPS: `https://sukritmodak.github.io/SMART_SHOE/`
3. For **BLE**, click **Connect BLE** and select **SmartShoe** in the browser chooser.
4. For **Bluetooth Classic SPP**, pair **SmartShoe** in Windows, ensure its outgoing SPP COM port exists, click **Connect Classic Bluetooth**, and select that outgoing COM port.
5. Both transports use the same `front,left,right,lower\n` CSV packets and the existing dashboard.
6. Click **Disconnect** when finished.

## Browser requirements and limitations

- Use desktop Chrome or Edge with Web Serial support. The feature requires a secure context such as GitHub Pages HTTPS or localhost.
- Pair the ESP32 in Windows first. Select the outgoing SPP COM port, not the incoming port.
- Keep the dashboard tab open while monitoring. Browser serial permission is granted by the user through the browser chooser.
- Close Arduino Serial Monitor or any other application using the same COM port.
- Some browser/OS combinations may not expose Bluetooth SPP ports to Web Serial. If the ESP32 COM port does not appear in the chooser, direct browser connection is not supported on that setup; do not use Web Bluetooth because this firmware uses Classic SPP, not BLE GATT.
- Internet is required for OpenStreetMap tiles. Browser geolocation maps the phone/laptop, not the shoe itself.

## Sensor packet and alerts

Current firmware sends four comma-separated ultrasonic distances: `front,left,right,lower\n`. The dashboard processes the raw values locally and shows the four sensor cards, directional obstacle radar, nearest obstacle, and alert severity. Visual/audio alert levels: below 20 cm warning, 10 cm or less danger, 5 cm or less critical. The ESP32 buzzer is configured to activate below 20 cm.

The current firmware has no GPS receiver. For an independent shoe geographic marker, add a GPS module and send `front,left,right,lower,latitude,longitude\n`.

## ESP32 hardware configuration

For original ESP32-D0WD-V3:

- Board: ESP32 Dev Module
- Flash Size: 4MB (32Mb)
- Flash Mode: DIO
- Flash Frequency: 40MHz
- Partition Scheme: Default 4MB with spiffs
- Upload Speed: 115200

HC-SR04 ECHO outputs must be reduced to 3.3 V with voltage dividers; share common ground.

This is an academic prototype, not a certified safety or emergency-response system.
