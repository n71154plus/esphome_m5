# 快速參考指南

## 🎯 5 分鐘上手

### 1️⃣ 新增純 MQTT 設備

```bash
# 複製範本
cp switch-template.yaml switch-bedroom.yaml
```

```yaml
# 只需修改這些參數
substitutions:
  devicename: "bedroom"
  friendly_devicename: "臥室開關"
  
  topic_left: "zigbee2mqtt/bedroom_main"
  topic_middle: "zigbee2mqtt/bedroom_side"
  topic_right: "zigbee2mqtt/bedroom_desk"
  
  # GPIO 根據實際接線修改
  relay_left_gpio: "23"
  relay_middle_gpio: "19"
  relay_right_gpio: "22"
  
  button_left_gpio: "4"
  button_middle_gpio: "0"
  button_right_gpio: "15"
```

### 2️⃣ 新增混合模式設備

```bash
# 複製範本
cp switch-template-mixed.yaml switch-office.yaml
```

```yaml
substitutions:
  devicename: "office"
  friendly_devicename: "辦公室開關"
  
  # 左、中鍵用 MQTT
  topic_left: "zigbee2mqtt/office_desk"
  topic_middle: "zigbee2mqtt/office_ceiling"
  
  # 右鍵用 HA
  ha_entity_right: "light.office_floor_lamp"
  
  # 左鍵設定
  button_left_mode: "MQTT"
  button_left_connection: "mqtt.connected"
  button_left_target: "${topic_left}"
  
  # 中鍵設定
  button_middle_mode: "MQTT"
  button_middle_connection: "mqtt.connected"
  button_middle_target: "${topic_middle}"
  
  # 右鍵設定
  button_right_mode: "HA_SERVICE"
  button_right_connection: "api.connected"
  button_right_target: "${ha_entity_right}"
```

然後編輯 `packages/mixed_buttons.yaml`：
```yaml
# 註解掉左、中鍵的 mqtt handler（因為它們用 MQTT）
# 取消註解右鍵的 ha_sync（因為它用 HA）
```

## 📋 GPIO 對照表（M5Stack Atom）

| 功能 | GPIO | 備註 |
|------|------|------|
| LED | 5 | 狀態指示燈 |
| 按鍵 1 | 4 | 左鍵（可能需要 ignore_warning） |
| 按鍵 2 | 0 | 中鍵（通常需要 ignore_warning） |
| 按鍵 3 | 15 | 右鍵（可能需要 ignore_warning） |
| 繼電器 1 | 23 | 左側輸出 |
| 繼電器 2 | 19 | 中間輸出 |
| 繼電器 3 | 22 | 右側輸出 |

## 🔧 常用配置

### WiFi 設定
編輯 `secrets.yaml`：
```yaml
wifi_ssid: "YourWiFiName"
wifi_password: "YourPassword"
```

### MQTT Broker
編輯 `common/base.yaml`：
```yaml
substitutions:
  mqtt_broker: "192.168.0.2"  # 改成你的 MQTT IP
```

### 繼電器恢復模式
```yaml
relay_restore_mode: "ALWAYS_ON"      # 開機後保持開啟
# relay_restore_mode: "ALWAYS_OFF"   # 開機後保持關閉
# relay_restore_mode: "RESTORE_DEFAULT_OFF"  # 恢復上次狀態，預設關閉
```

## 🎨 按鍵功能

| 操作 | 功能 | 說明 |
|------|------|------|
| **單擊** | 開/關燈 | 切換燈具開關狀態 |
| **雙擊** | 亮度循環 | 在三個預設亮度間循環：暗(10) → 中(129) → 亮(255) |
| **長按 1秒** | 連續調光 🆕 | 持續調整亮度，自動在最暗和最亮之間來回 |

### 長按調光使用方法

1. **按住按鍵超過 1 秒** - 進入連續調光模式
2. **持續按住** - 亮度自動遞增/遞減（每 200ms 變化一次）
3. **到達最亮/最暗** - 自動反轉方向
4. **釋放按鍵** - 停止在當前亮度

💡 **使用技巧**：先用雙擊快速切換到接近的亮度，再用長按微調到理想亮度！

詳細說明請參考：[DIMMING_FEATURE.md](DIMMING_FEATURE.md)

## ⚡ 常見問題

### Q: 編譯錯誤 "can't find file"
A: 檢查 `!include` 路徑是否正確，確保目錄結構完整

### Q: WiFi 連不上
A: 檢查 `secrets.yaml` 中的密碼是否正確

### Q: MQTT 無法控制
A: 
1. 確認 MQTT broker IP 正確
2. 檢查主題名稱是否正確
3. 查看 ESPHome 日誌確認連線狀態

### Q: 按鍵沒反應
A: 檢查 GPIO 腳位是否正確，某些腳位可能需要 `ignore_warning: true`

### Q: 混合模式如何配置？
A: 
1. 使用 `switch-template-mixed.yaml` 範本
2. 在 `packages/mixed_buttons.yaml` 中調整：
   - MQTT 按鍵：保留 mqtt handler
   - HA 按鍵：註解 mqtt handler + 取消註解 ha_sync

## 📊 檔案大小對比

| 類型 | 原始版本 | 優化版本 | 減少 |
|------|---------|---------|------|
| 純 MQTT | 106 行 | 31 行 | 71% ↓ |
| 混合模式 | 102 行 | 44 行 | 57% ↓ |

## 🚀 進階技巧

### 批次部署多個設備
```bash
# 建立多個配置
for device in bedroom kitchen bathroom; do
  cp switch-template.yaml switch-$device.yaml
  # 然後手動編輯各檔案
done
```

### 全局修改按鍵行為
只需修改 `m5/library/button.yaml`，所有設備自動套用！

### 自訂 WiFi 優先順序
編輯 `common/wifi.yaml`：
```yaml
networks:
  - ssid: 'MainWiFi'
    priority: 3.0  # 最優先
  - ssid: 'BackupWiFi'
    priority: 2.0
```

## 📞 獲取幫助

1. 查看詳細文檔：`README.md`
2. 查看升級指南：`UPGRADE_GUIDE.md`
3. 檢查日誌：ESPHome 編譯輸出
4. 驗證配置：`esphome config switch-xxx.yaml`
