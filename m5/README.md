# M5 智能開關 ESPHome 配置

> 🎯 模組化、靈活、易配置的 M5 Stack 開關解決方案

## ✨ 特色功能

- 🔌 **完全模組化** - 每個按鍵獨立配置 MQTT 或 HA 模式
- 🎛️ **長按調光** - 持續按住調整亮度，自動循環
- 📱 **HA 整合** - 可選的 Dashboard 可視化配置
- 📝 **超簡易配置** - 只需修改 3 個參數就能配置每個按鍵
- 🎨 **三種模式** - 全MQTT / 全HA / 靈活混合

## 📁 目錄結構

```
m5/
├── 📚 docs/                         # 文檔
│   ├── SIMPLE_CONFIG_GUIDE.md      # ⭐ 超簡易配置指南
│   └── HOME_ASSISTANT_INTEGRATION.md  # HA 整合指南
│
├── 📝 配置文檔
│   ├── README.md                    # 本文件
│   ├── QUICK_START.md              # 快速開始
│   ├── FLEXIBLE_CONFIG_GUIDE.md    # 靈活配置詳解
│   ├── DIMMING_FEATURE.md          # 長按調光說明
│   ├── VISUAL_GUIDE.md             # 視覺化操作指南
│   └── CHANGELOG.md                # 更新日誌
│
├── 📦 packages/                    # 配置包
│   ├── mqtt_buttons.yaml           # 全MQTT包（最簡單）
│   ├── smart_buttons.yaml          # 智能包（推薦）
│   └── mixed_buttons.yaml          # 混合包（已淘汰）
│
├── 🔧 library/                     # 核心模組
│   ├── button.yaml                 # 按鍵邏輯（含長按調光）
│   ├── switch.yaml                 # 繼電器
│   ├── sensor.yaml                 # 亮度感測器
│   ├── mqtt_handler_conditional.yaml  # MQTT處理器
│   ├── ha_sync.yaml                # HA同步
│   └── common.yaml                 # M5硬體配置
│
├── ⚙️ common/                      # 通用配置
│   ├── base.yaml                   # 基礎設定
│   ├── wifi.yaml                   # WiFi配置
│   ├── common.yaml                 # ESPHome設定
│   ├── secrets.yaml                # 密碼配置
│   └── esp32_ble_tracker.yaml      # BLE追蹤
│
├── 📋 templates/                   # 配置範本
│   └── switch-simple.yaml          # ⭐ 超簡易範本
│
└── 🎛️ helpers/                     # HA Dashboard 助手
    ├── button_config_helper.yaml   # 模式選擇器
    ├── button_target_helper.yaml   # 目標輸入框
    └── dashboard_card.yaml         # Dashboard卡片
```

## 🚀 快速開始（3 步驟）

### 💡 新功能：動態配置（推薦）⭐

**編譯一次，之後在 Home Assistant 中隨時修改配置！**

```bash
# 步驟 1: 複製範本
cp m5/templates/switch-dynamic.yaml switch-bedroom.yaml

# 步驟 2: 修改設備名稱
substitutions:
  devicename: "bedroom"
  friendly_devicename: "臥室開關"

# 步驟 3: 編譯上傳（只需一次！）
esphome run switch-bedroom.yaml
```

**之後在 Home Assistant 中**：
- 📱 選擇按鍵模式（MQTT / HA_SERVICE）
- 📝 輸入目標地址（topic / entity）
- ✅ 立即生效，無需重新編譯！

詳見 → [動態配置使用指南](docs/DYNAMIC_CONFIG_GUIDE.md)

---

### 傳統配置方式（靜態）

#### 方法 1: 複製範本

```bash
cp m5/templates/switch-simple.yaml switch-bedroom.yaml
```

#### 方法 2: 修改設備資訊

```yaml
substitutions:
  devicename: "bedroom"          # 改成你的設備名
  friendly_devicename: "臥室開關" # 改成顯示名稱
```

#### 方法 3: 配置每個按鍵

對每個按鍵，只需要改 3 個參數：

```yaml
# 🔴 左鍵
button_left_mode: "MQTT"                      # MQTT 或 HA_SERVICE
button_left_target: "zigbee2mqtt/bedroom"     # topic 或 entity
button_left_connection: "mqtt.connected"      # mqtt.connected 或 api.connected

# 🟡 中鍵（同上）
# 🟢 右鍵（同上）
```

**完成！** 詳細說明請看 → [超簡易配置指南](docs/SIMPLE_CONFIG_GUIDE.md)

## 🎨 按鍵功能

| 操作 | 功能 |
|------|------|
| **單擊** | 開/關燈 |
| **雙擊** | 亮度循環（10 → 129 → 255） |
| **長按 1秒** | 連續調光（持續按住自動調整亮度）|

## 📋 配置模式選擇

### 🆕 模式 0: 動態配置（最推薦）⭐

**特點**：編譯一次，之後在 HA 中配置

```yaml
packages:
  dynamic: !include m5/packages/dynamic_buttons.yaml
```

**優勢**：
- ✅ 無需重新編譯
- ✅ 在 HA 手機 App 即可修改
- ✅ 配置立即生效
- ✅ 自動保存配置

→ [動態配置使用指南](docs/DYNAMIC_CONFIG_GUIDE.md)

---

### 模式 1: 全 MQTT（最簡單，~40行）

適用於：全部使用 Zigbee 設備

```yaml
packages:
  mqtt: !include m5/packages/mqtt_buttons.yaml
```

### 模式 2: 完全靈活（~70行）

適用於：每個按鍵可能不同（MQTT 或 HA）

```yaml
packages:
  smart: !include m5/packages/smart_buttons.yaml
```

## 🎯 配置快速參考

### MQTT 模式

```yaml
button_X_mode: "MQTT"
button_X_target: "zigbee2mqtt/device_name"
button_X_connection: "mqtt.connected"
```

### HA 模式

```yaml
button_X_mode: "HA_SERVICE"
button_X_target: "light.entity_id"
button_X_connection: "api.connected"
```

## 📖 文檔導航

### 初學者 ⭐

1. **[動態配置使用指南](docs/DYNAMIC_CONFIG_GUIDE.md)** - 🆕 最推薦！編譯一次，HA中配置
2. [超簡易配置指南](docs/SIMPLE_CONFIG_GUIDE.md) - 傳統靜態配置
3. [快速開始](QUICK_START.md)
4. [視覺化操作指南](VISUAL_GUIDE.md)

### 進階用戶

1. [靈活配置詳解](FLEXIBLE_CONFIG_GUIDE.md)
2. [長按調光功能](DIMMING_FEATURE.md)
3. ~~[Home Assistant 整合](docs/HOME_ASSISTANT_INTEGRATION.md)~~ (已被動態配置取代)

### 參考資料

1. [配置參數對照表](CONFIG_REFERENCE.md)
2. [目錄結構說明](STRUCTURE.md)
3. [更新日誌](CHANGELOG.md)

## ⚙️ GPIO 腳位參考（M5 Atom）

| 功能 | GPIO | 備註 |
|------|------|------|
| LED | 5 | 狀態指示 |
| 按鍵1 | 4 | 左鍵 |
| 按鍵2 | 0 | 中鍵 |
| 按鍵3 | 15 | 右鍵 |
| 繼電器1 | 23 | 左側輸出 |
| 繼電器2 | 19 | 中間輸出 |
| 繼電器3 | 22 | 右側輸出 |

---

**立即開始**：複製 `m5/templates/switch-simple.yaml` 並按照 [超簡易配置指南](docs/SIMPLE_CONFIG_GUIDE.md) 操作！
