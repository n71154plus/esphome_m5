# 動態配置使用指南

> 🎯 編譯一次，之後在 Home Assistant 中隨時修改配置，無需重新編譯！

## 🌟 核心優勢

### 傳統方式 vs 動態配置

| 項目 | 傳統方式 | 動態配置 ✨ |
|------|---------|------------|
| 修改配置 | 編輯 YAML → 編譯 → 上傳 | 在 HA 中點幾下 |
| 時間成本 | 5-10 分鐘 | 10 秒 |
| 需要電腦 | ✅ 是 | ❌ 否（手機即可）|
| 離線修改 | ❌ 否 | ✅ 是 |
| 配置保存 | 在代碼中 | 在設備 Flash 中 |
| 重啟恢復 | ✅ 是 | ✅ 是 |

## 🚀 快速開始

### 步驟 1: 編譯並上傳

```bash
# 複製範本
cp m5/templates/switch-dynamic.yaml switch-bedroom.yaml

# 只需修改設備名稱
substitutions:
  devicename: "bedroom"
  friendly_devicename: "臥室開關"

# 編譯上傳（只需要做一次！）
esphome run switch-bedroom.yaml
```

### 步驟 2: 在 Home Assistant 中配置

上傳完成後，在 HA 中會自動出現以下實體：

#### 📱 Select（選擇器）

```
臥室開關 左鍵模式     [MQTT ▼]
臥室開關 中鍵模式     [MQTT ▼]  
臥室開關 右鍵模式     [HA_SERVICE ▼]
```

#### 📝 Text（輸入框）

```
臥室開關 左鍵目標     zigbee2mqtt/bedroom_main
臥室開關 中鍵目標     zigbee2mqtt/bedroom_desk
臥室開關 右鍵目標     light.bedroom_ceiling
```

### 步驟 3: 配置完成！

點擊保存，**立即生效**，無需重新編譯！

## 📱 在 Home Assistant 中配置

### 方法 1: 使用實體卡片

在 Dashboard 添加：

```yaml
type: entities
title: 臥室開關配置
entities:
  # 左鍵
  - entity: select.bedroom_switch_left_mode
    name: 左鍵模式
  - entity: text.bedroom_switch_left_target
    name: 左鍵目標
  
  # 中鍵
  - entity: select.bedroom_switch_middle_mode
    name: 中鍵模式
  - entity: text.bedroom_switch_middle_target
    name: 中鍵目標
  
  # 右鍵
  - entity: select.bedroom_switch_right_mode
    name: 右鍵模式
  - entity: text.bedroom_switch_right_target
    name: 右鍵目標
```

### 方法 2: 直接在開發者工具修改

```yaml
# 開發者工具 → 服務

# 設定左鍵為 MQTT 模式
service: select.select_option
target:
  entity_id: select.bedroom_switch_left_mode
data:
  option: "MQTT"

# 設定左鍵目標
service: text.set_value
target:
  entity_id: text.bedroom_switch_left_target
data:
  value: "zigbee2mqtt/new_device"
```

## 🎯 實際使用場景

### 場景 1: 更換 Zigbee 燈泡

```
情境：臥室的檯燈壞了，換了新的 Zigbee 燈泡

傳統方式：
1. 打開電腦
2. 編輯 YAML 配置
3. 重新編譯（5-10 分鐘）
4. 上傳到設備

動態配置：
1. 在 HA 中打開臥室開關配置
2. 修改左鍵目標：zigbee2mqtt/bedroom_new_lamp
3. 完成！（10 秒）
```

### 場景 2: 臨時改變按鍵功能

```
情境：假期出門，想讓右鍵臨時控制客廳的燈

動態配置：
1. 右鍵模式：HA_SERVICE
2. 右鍵目標：light.living_room
3. 完成！

回來後再改回來即可
```

### 場景 3: 測試新設備

```
情境：剛買了新的智能燈，想測試開關能否控制

動態配置：
1. 選擇一個按鍵
2. 設定模式和目標
3. 立即測試
4. 如果不滿意，馬上改回來
```

## 📊 配置組合範例

### 組合 1: 全 MQTT（Zigbee 設備）

```yaml
左鍵:
  模式: MQTT
  目標: zigbee2mqtt/bedroom_main

中鍵:
  模式: MQTT
  目標: zigbee2mqtt/bedroom_desk

右鍵:
  模式: MQTT
  目標: zigbee2mqtt/bedroom_floor
```

### 組合 2: 全 HA（智能燈）

```yaml
左鍵:
  模式: HA_SERVICE
  目標: light.bedroom_main

中鍵:
  模式: HA_SERVICE
  目標: light.bedroom_desk

右鍵:
  模式: HA_SERVICE
  目標: light.bedroom_floor
```

### 組合 3: 混合模式

```yaml
左鍵 (Zigbee):
  模式: MQTT
  目標: zigbee2mqtt/bedroom_strip

中鍵 (智能燈):
  模式: HA_SERVICE
  目標: light.bedroom_ceiling

右鍵 (Zigbee):
  模式: MQTT
  目標: zigbee2mqtt/bedroom_night_light
```

## 🔧 進階功能

### 自動化：快速切換配置

創建自動化來一鍵切換配置組合：

```yaml
automation:
  - alias: "臥室開關 - 載入預設1（全Zigbee）"
    trigger:
      - platform: event
        event_type: load_bedroom_preset_1
    action:
      # 左鍵
      - service: select.select_option
        target:
          entity_id: select.bedroom_switch_left_mode
        data:
          option: "MQTT"
      - service: text.set_value
        target:
          entity_id: text.bedroom_switch_left_target
        data:
          value: "zigbee2mqtt/bedroom_main"
      
      # 中鍵
      - service: select.select_option
        target:
          entity_id: select.bedroom_switch_middle_mode
        data:
          option: "MQTT"
      - service: text.set_value
        target:
          entity_id: text.bedroom_switch_middle_target
        data:
          value: "zigbee2mqtt/bedroom_desk"
      
      # 右鍵
      - service: select.select_option
        target:
          entity_id: select.bedroom_switch_right_mode
        data:
          option: "MQTT"
      - service: text.set_value
        target:
          entity_id: text.bedroom_switch_right_target
        data:
          value: "zigbee2mqtt/bedroom_floor"
```

### 場景：一鍵恢復配置

```yaml
scene:
  - name: 臥室開關 - 預設配置
    entities:
      select.bedroom_switch_left_mode: "MQTT"
      text.bedroom_switch_left_target: "zigbee2mqtt/bedroom_main"
      select.bedroom_switch_middle_mode: "MQTT"
      text.bedroom_switch_middle_target: "zigbee2mqtt/bedroom_desk"
      select.bedroom_switch_right_mode: "HA_SERVICE"
      text.bedroom_switch_right_target: "light.bedroom_ceiling"
```

### Script：批次配置

```yaml
script:
  configure_bedroom_switch:
    fields:
      left_mode:
        description: "左鍵模式"
        example: "MQTT"
      left_target:
        description: "左鍵目標"
        example: "zigbee2mqtt/bedroom_main"
      # ... 其他參數
    sequence:
      - service: select.select_option
        target:
          entity_id: select.bedroom_switch_left_mode
        data:
          option: "{{ left_mode }}"
      - service: text.set_value
        target:
          entity_id: text.bedroom_switch_left_target
        data:
          value: "{{ left_target }}"
      # ... 其他按鍵
```

## ⚠️ 注意事項

### 1. MQTT 訂閱

動態配置使用 `dynamic_mqtt_router` 元件做**精準動態訂閱**：
- 只會訂閱目前為 `MQTT` 模式且有填入目標的 topic
- 當目標或模式改變時，會自動退訂舊 topic、訂閱新 topic
- 不需要再用 `#` wildcard

**建議**：
- 使用 QoS 0 減少負載
- 如果 MQTT broker 流量大，可能需要優化

### 2. 配置保存

配置保存在設備的 Flash 中：
- ✅ 重啟後自動恢復
- ✅ 斷電也不會丟失
- ⚠️ 但是 OTA 更新會保留配置

### 3. 首次配置

首次上傳後，所有按鍵都有預設值：
- 模式：MQTT
- 目標：zigbee2mqtt/example 或 light.example

**記得**：上傳後立即在 HA 中修改為實際值！

### 4. 模式切換

當你在 HA 中切換模式時（MQTT ↔ HA）：
- ✅ 立即生效
- ✅ 不需要重啟
- ⚠️ 但記得也要修改目標地址

## 🎨 Dashboard 美化

### 精美配置卡片

```yaml
type: vertical-stack
title: 臥室開關動態配置
cards:
  # 說明卡片
  - type: markdown
    content: |
      💡 **動態配置**
      修改後立即生效，無需重新編譯！
      
      **MQTT模式**: 控制 Zigbee 設備
      **HA模式**: 控制 Home Assistant 燈光
  
  # 左鍵配置
  - type: entities
    title: 🔴 左鍵
    entities:
      - entity: select.bedroom_switch_left_mode
        name: 模式
      - entity: text.bedroom_switch_left_target
        name: 目標
    state_color: true
  
  # 中鍵配置
  - type: entities
    title: 🟡 中鍵
    entities:
      - entity: select.bedroom_switch_middle_mode
        name: 模式
      - entity: text.bedroom_switch_middle_target
        name: 目標
    state_color: true
  
  # 右鍵配置
  - type: entities
    title: 🟢 右鍵
    entities:
      - entity: select.bedroom_switch_right_mode
        name: 模式
      - entity: text.bedroom_switch_right_target
        name: 目標
    state_color: true
  
  # 快速預設按鈕
  - type: horizontal-stack
    cards:
      - type: button
        name: 預設1
        icon: mdi:numeric-1-box
        tap_action:
          action: call-service
          service: scene.turn_on
          service_data:
            entity_id: scene.bedroom_switch_preset_1
      
      - type: button
        name: 預設2
        icon: mdi:numeric-2-box
        tap_action:
          action: call-service
          service: scene.turn_on
          service_data:
            entity_id: scene.bedroom_switch_preset_2
```

## 📈 效能影響

### 記憶體使用

- Select 組件：每個 ~100 bytes
- Text 組件：每個 ~100 bytes + 字串長度
- 總計：約 1KB（可忽略）

### MQTT 流量

- 只接收當前按鍵實際需要的 topic 訊息
- 配置變更時會自動重新同步訂閱清單
- 實際影響：**很小**

### Flash 磨損

- 每次修改配置都會寫入 Flash
- 但 ESPHome 有防護機制
- 預期壽命：仍然 > 10 年

## 🎓 總結

### 動態配置的優勢

✅ **極致靈活** - 隨時修改，立即生效  
✅ **節省時間** - 無需重新編譯  
✅ **方便測試** - 快速切換配置  
✅ **手機操作** - 不需要電腦  
✅ **配置保存** - 重啟後自動恢復  

### 適用場景

- ✅ 經常更換燈具
- ✅ 需要靈活切換控制對象
- ✅ 測試新設備
- ✅ 多個設備需要統一管理

### 不適用場景

- ❌ 配置永遠不變（傳統方式更簡潔）
- ❌ MQTT broker 流量極大（性能考量）
- ❌ 對 Flash 壽命極度敏感（罕見）

---

**立即開始**：複製 `m5/templates/switch-dynamic.yaml`，編譯一次，之後在 HA 中隨心配置！
