# 配置參數對照表

## 🎛️ 必要參數（所有設備都需要）

| 參數名稱 | 說明 | 範例值 | 備註 |
|---------|------|--------|------|
| `devicename` | 設備名稱（英文） | `studyroom`, `bedroom` | 用於 mDNS 和內部 ID |
| `friendly_devicename` | 友善名稱（中文） | `書房開關`, `臥室開關` | 顯示在 HA 介面 |
| `relay_left_gpio` | 左繼電器 GPIO | `23` | 控制左側燈具輸出 |
| `relay_middle_gpio` | 中繼電器 GPIO | `19` | 控制中間燈具輸出 |
| `relay_right_gpio` | 右繼電器 GPIO | `22` | 控制右側燈具輸出 |
| `button_left_gpio` | 左按鍵 GPIO | `4` | 左按鍵輸入腳位 |
| `button_middle_gpio` | 中按鍵 GPIO | `0` | 中按鍵輸入腳位 |
| `button_right_gpio` | 右按鍵 GPIO | `15` | 右按鍵輸入腳位 |

## 📡 MQTT 模式參數

| 參數名稱 | 說明 | 範例值 |
|---------|------|--------|
| `topic_left` | 左鍵 MQTT 主題 | `zigbee2mqtt/bedroom_main` |
| `topic_middle` | 中鍵 MQTT 主題 | `zigbee2mqtt/bedroom_side` |
| `topic_right` | 右鍵 MQTT 主題 | `zigbee2mqtt/bedroom_desk` |

## 🏠 HA 模式參數

| 參數名稱 | 說明 | 範例值 |
|---------|------|--------|
| `ha_entity_left` | 左鍵 HA 實體 | `light.bedroom_main` |
| `ha_entity_middle` | 中鍵 HA 實體 | `light.bedroom_side` |
| `ha_entity_right` | 右鍵 HA 實體 | `light.bedroom_desk` |

## 🔀 混合模式額外參數

每個按鍵需要三個參數：

| 參數模式 | mode 值 | connection 值 | target 值 |
|---------|---------|--------------|-----------|
| **MQTT** | `MQTT` | `mqtt.connected` | `${topic_X}` |
| **HA** | `HA_SERVICE` | `api.connected` | `${ha_entity_X}` |

範例：
```yaml
# 左鍵用 MQTT
button_left_mode: "MQTT"
button_left_connection: "mqtt.connected"
button_left_target: "${topic_left}"

# 右鍵用 HA
button_right_mode: "HA_SERVICE"
button_right_connection: "api.connected"
button_right_target: "${ha_entity_right}"
```

## ⚙️ 可選參數

| 參數名稱 | 預設值 | 可選值 | 說明 |
|---------|--------|--------|------|
| `relay_restore_mode` | `ALWAYS_ON` | `ALWAYS_ON`<br>`ALWAYS_OFF`<br>`RESTORE_DEFAULT_OFF` | 重啟後繼電器狀態 |
| `button_left_ignore_warning` | `false` | `true` / `false` | 是否忽略 GPIO 警告 |
| `button_middle_ignore_warning` | `true` | `true` / `false` | 同上 |
| `button_right_ignore_warning` | `true` | `true` / `false` | 同上 |
| `wifi_fallback_password` | `oR9bAOI9J7P8` | 任意字串 | AP 模式密碼 |
| `mqtt_broker` | `192.168.0.2` | IP 地址 | MQTT Broker IP |

## 🗺️ GPIO 映射參考

### 標準 M5Stack Atom 配置

```
┌────────────────────────────────┐
│  [Left]  [Middle]  [Right]     │  ← 實體按鍵
│   GPIO4   GPIO0    GPIO15      │
│                                │
│         M5 Atom                │
│         (ESP32)                │
│                                │
│  [Relay] [Relay]  [Relay]      │  ← 繼電器輸出
│   GPIO23  GPIO19   GPIO22      │
└────────────────────────────────┘
```

### 客廳開關特殊配置（左右對調）

```yaml
relay_left_gpio: "22"    # 實際控制右側
relay_middle_gpio: "19"  # 保持不變
relay_right_gpio: "23"   # 實際控制左側
```

## 📝 配置範例對照

### 範例 1：書房（全 MQTT）

```yaml
substitutions:
  devicename: "studyroom"
  friendly_devicename: "書房開關"
  
  topic_left: "zigbee2mqtt/studyroom"
  topic_middle: "zigbee2mqtt/studyroom"
  topic_right: "zigbee2mqtt/toilet"
  
  relay_left_gpio: "23"
  relay_middle_gpio: "19"
  relay_right_gpio: "22"
  
  button_left_gpio: "4"
  button_middle_gpio: "0"
  button_right_gpio: "15"
  
  button_left_ignore_warning: "false"
  button_middle_ignore_warning: "true"
  button_right_ignore_warning: "true"

packages:
  mqtt_triple: !include m5/packages/mqtt_buttons.yaml
```

### 範例 2：客廳（混合模式）

```yaml
substitutions:
  devicename: "livingroom2"
  friendly_devicename: "客廳開關2"
  
  topic_left: "zigbee2mqtt/livingroom_back"
  topic_middle: "zigbee2mqtt/livingroom_front"
  ha_entity_right: "light.livingroom_ceiling_all"
  
  relay_left_gpio: "22"    # 注意對調
  relay_middle_gpio: "19"
  relay_right_gpio: "23"   # 注意對調
  
  button_left_gpio: "15"
  button_left_mode: "MQTT"
  button_left_connection: "mqtt.connected"
  button_left_target: "${topic_left}"
  
  button_middle_gpio: "0"
  button_middle_mode: "MQTT"
  button_middle_connection: "mqtt.connected"
  button_middle_target: "${topic_middle}"
  
  button_right_gpio: "4"
  button_right_mode: "HA_SERVICE"
  button_right_connection: "api.connected"
  button_right_target: "${ha_entity_right}"

packages:
  mixed_triple: !include m5/packages/mixed_buttons.yaml
```

## ⚠️ 常見錯誤

### 錯誤 1：GPIO 衝突
```
❌ relay_left_gpio: "4"
   button_left_gpio: "4"
```
**原因**：同一個 GPIO 不能同時用於輸入和輸出

### 錯誤 2：忘記引號
```
❌ button_left_gpio: 4
✅ button_left_gpio: "4"
```
**原因**：GPIO 編號必須用引號

### 錯誤 3：mode 與 connection 不匹配
```
❌ button_left_mode: "MQTT"
   button_left_connection: "api.connected"
   
✅ button_left_mode: "MQTT"
   button_left_connection: "mqtt.connected"
```

### 錯誤 4：target 類型錯誤
```
❌ button_left_mode: "MQTT"
   button_left_target: "light.bedroom"  # HA 實體格式
   
✅ button_left_mode: "MQTT"
   button_left_target: "zigbee2mqtt/bedroom"  # MQTT 主題格式
```

## 🎯 檢查清單

新增設備前，確認以下項目：

- [ ] `devicename` 是唯一的（網路上沒有重複）
- [ ] 所有 GPIO 腳位沒有衝突
- [ ] MQTT 主題或 HA 實體名稱正確
- [ ] 混合模式的 mode、connection、target 三者匹配
- [ ] `secrets.yaml` 已配置
- [ ] Package 路徑正確（mqtt_buttons 或 mixed_buttons）
- [ ] 編譯測試通過：`esphome config switch-xxx.yaml`
