# 完全靈活配置指南

## 🎯 問題解決

### 原始問題
每個設備的三個按鍵可能有不同的控制模式組合：
- 有些按鍵用 MQTT 控制 Zigbee 燈
- 有些按鍵用 HA API 控制智能燈
- 不同設備的組合都不一樣

原來的 `mixed_buttons.yaml` 需要手動註解/取消註解，不夠靈活。

### 新的解決方案
使用 `smart_buttons.yaml` + 主配置文件中的條件式 include，**每個按鍵完全獨立配置**。

## 📋 配置步驟

### 步驟 1: 在 substitutions 中定義每個按鍵

對於每個按鍵（left/middle/right），定義 4 個參數：

```yaml
substitutions:
  # 按鍵配置
  button_X_mode: "MQTT"              # 或 "HA_SERVICE"
  button_X_target: "目標地址"         # MQTT topic 或 HA entity
  button_X_connection: "連線檢查"     # mqtt.connected 或 api.connected
  button_X_gpio: "GPIO編號"
  button_X_ignore_warning: "true/false"
```

### 步驟 2: 引入 smart_buttons 包

```yaml
packages:
  smart: !include m5/packages/smart_buttons.yaml
```

這會自動配置：
- ✓ 全局變量
- ✓ 繼電器
- ✓ 感測器
- ✓ 文字感測器
- ✓ 按鍵邏輯

### 步驟 3: 添加 MQTT handlers（僅 MQTT 模式的按鍵）

```yaml
mqtt:
  on_message:
    # 如果左鍵是 MQTT 模式
    - !include 
        file: m5/library/mqtt_handler_conditional.yaml
        vars:
          key: left
          topic: ${button_left_target}
          targets: "id(brightness_left).publish_state(b);"
    
    # 如果中鍵是 MQTT 模式
    - !include 
        file: m5/library/mqtt_handler_conditional.yaml
        vars:
          key: middle
          topic: ${button_middle_target}
          targets: "id(brightness_middle).publish_state(b);"
    
    # 如果右鍵是 MQTT 模式
    - !include 
        file: m5/library/mqtt_handler_conditional.yaml
        vars:
          key: right
          topic: ${button_right_target}
          targets: "id(brightness_right).publish_state(b);"
```

**重要**：如果某個按鍵是 HA 模式，就註解掉對應的 handler。

### 步驟 4: 添加 HA 同步（僅 HA 模式的按鍵）

```yaml
sensor:
  # 如果左鍵是 HA 模式
  - !include 
      file: m5/library/ha_sync.yaml 
      vars: 
        key: left
        ha_entity: ${button_left_target}
  
  # 如果中鍵是 HA 模式
  - !include 
      file: m5/library/ha_sync.yaml 
      vars: 
        key: middle
        ha_entity: ${button_middle_target}
  
  # 如果右鍵是 HA 模式
  - !include 
      file: m5/library/ha_sync.yaml 
      vars: 
        key: right
        ha_entity: ${button_right_target}
```

**重要**：如果某個按鍵是 MQTT 模式，就註解掉對應的 sync。

## 🎨 配置對照表

### MQTT 模式按鍵配置

| 參數 | 值 |
|------|-----|
| `button_X_mode` | `"MQTT"` |
| `button_X_target` | `"zigbee2mqtt/topic_name"` |
| `button_X_connection` | `"mqtt.connected"` |
| **需要添加** | MQTT handler ✓ |
| **需要添加** | HA sync ✗ |

### HA 模式按鍵配置

| 參數 | 值 |
|------|-----|
| `button_X_mode` | `"HA_SERVICE"` |
| `button_X_target` | `"light.entity_name"` |
| `button_X_connection` | `"api.connected"` |
| **需要添加** | MQTT handler ✗ |
| **需要添加** | HA sync ✓ |

## 📝 實際範例

### 範例 1: 辦公室 (左MQTT、中HA、右MQTT)

```yaml
substitutions:
  devicename: "office"
  friendly_devicename: "辦公室開關"
  
  # 左鍵 - MQTT
  button_left_mode: "MQTT"
  button_left_target: "zigbee2mqtt/office_desk"
  button_left_connection: "mqtt.connected"
  button_left_gpio: "4"
  button_left_ignore_warning: "false"
  
  # 中鍵 - HA
  button_middle_mode: "HA_SERVICE"
  button_middle_target: "light.office_ceiling"
  button_middle_connection: "api.connected"
  button_middle_gpio: "0"
  button_middle_ignore_warning: "true"
  
  # 右鍵 - MQTT
  button_right_mode: "MQTT"
  button_right_target: "zigbee2mqtt/office_window"
  button_right_connection: "mqtt.connected"
  button_right_gpio: "15"
  button_right_ignore_warning: "true"

packages:
  smart: !include m5/packages/smart_buttons.yaml

mqtt:
  on_message:
    - !include { file: m5/library/mqtt_handler_conditional.yaml, vars: { key: left, topic: ${button_left_target}, targets: "id(brightness_left).publish_state(b);" } }
    # 中鍵是 HA - 註解掉
    - !include { file: m5/library/mqtt_handler_conditional.yaml, vars: { key: right, topic: ${button_right_target}, targets: "id(brightness_right).publish_state(b);" } }

sensor:
  # 左鍵是 MQTT - 註解掉
  - !include { file: m5/library/ha_sync.yaml, vars: { key: middle, ha_entity: ${button_middle_target} } }
  # 右鍵是 MQTT - 註解掉
```

### 範例 2: 廚房 (全HA)

```yaml
substitutions:
  devicename: "kitchen"
  friendly_devicename: "廚房開關"
  
  # 全部都是 HA 模式
  button_left_mode: "HA_SERVICE"
  button_left_target: "light.kitchen_main"
  button_left_connection: "api.connected"
  
  button_middle_mode: "HA_SERVICE"
  button_middle_target: "light.kitchen_counter"
  button_middle_connection: "api.connected"
  
  button_right_mode: "HA_SERVICE"
  button_right_target: "light.kitchen_dining"
  button_right_connection: "api.connected"

packages:
  smart: !include m5/packages/smart_buttons.yaml

# 全部 HA，不需要 MQTT handlers

sensor:
  - !include { file: m5/library/ha_sync.yaml, vars: { key: left, ha_entity: ${button_left_target} } }
  - !include { file: m5/library/ha_sync.yaml, vars: { key: middle, ha_entity: ${button_middle_target} } }
  - !include { file: m5/library/ha_sync.yaml, vars: { key: right, ha_entity: ${button_right_target} } }
```

### 範例 3: 書房 (全MQTT) - 最簡單

```yaml
substitutions:
  devicename: "studyroom"
  friendly_devicename: "書房開關"
  
  # 全部都是 MQTT 模式
  button_left_mode: "MQTT"
  button_left_target: "zigbee2mqtt/study_main"
  button_left_connection: "mqtt.connected"
  
  button_middle_mode: "MQTT"
  button_middle_target: "zigbee2mqtt/study_desk"
  button_middle_connection: "mqtt.connected"
  
  button_right_mode: "MQTT"
  button_right_target: "zigbee2mqtt/study_shelf"
  button_right_connection: "mqtt.connected"

packages:
  smart: !include m5/packages/smart_buttons.yaml

mqtt:
  on_message:
    - !include { file: m5/library/mqtt_handler_conditional.yaml, vars: { key: left, topic: ${button_left_target}, targets: "id(brightness_left).publish_state(b);" } }
    - !include { file: m5/library/mqtt_handler_conditional.yaml, vars: { key: middle, topic: ${button_middle_target}, targets: "id(brightness_middle).publish_state(b);" } }
    - !include { file: m5/library/mqtt_handler_conditional.yaml, vars: { key: right, topic: ${button_right_target}, targets: "id(brightness_right).publish_state(b);" } }

# 全部 MQTT，不需要 HA sync
```

## 🔍 決策樹

```
每個按鍵配置流程：
┌─────────────────────────┐
│ 這個按鍵控制什麼？      │
└────────┬────────────────┘
         │
    ┌────┴────┐
    │         │
Zigbee燈   HA智能燈
(MQTT)    (HA API)
    │         │
    ↓         ↓
┌───────┐ ┌──────────┐
│MQTT   │ │HA_SERVICE│
│配置   │ │配置      │
└───┬───┘ └────┬─────┘
    │          │
    ↓          ↓
需要MQTT    需要HA
handler     sync
```

## ✅ 檢查清單

配置新設備時，對每個按鍵檢查：

- [ ] 設定 `button_X_mode` (MQTT 或 HA_SERVICE)
- [ ] 設定 `button_X_target` (topic 或 entity)
- [ ] 設定 `button_X_connection` (mqtt.connected 或 api.connected)
- [ ] 設定 `button_X_gpio`
- [ ] 設定 `button_X_ignore_warning`
- [ ] 如果是 MQTT → 添加 MQTT handler
- [ ] 如果是 HA → 添加 HA sync

## 🚀 快速配置工具

### 配置產生器（概念）

```python
# 偽代碼示意
def generate_config(buttons_config):
    """
    buttons_config = {
        'left': {'mode': 'MQTT', 'target': 'zigbee2mqtt/xxx'},
        'middle': {'mode': 'HA', 'target': 'light.xxx'},
        'right': {'mode': 'MQTT', 'target': 'zigbee2mqtt/yyy'}
    }
    """
    mqtt_handlers = []
    ha_syncs = []
    
    for key, config in buttons_config.items():
        if config['mode'] == 'MQTT':
            mqtt_handlers.append(f"handler for {key}")
        else:
            ha_syncs.append(f"sync for {key}")
    
    return mqtt_handlers, ha_syncs
```

## 💡 最佳實踐

### 1. 命名規範

```yaml
# MQTT topic 命名
zigbee2mqtt/{房間}_{位置}
例如: zigbee2mqtt/bedroom_ceiling

# HA entity 命名
light.{房間}_{位置}
例如: light.bedroom_ceiling
```

### 2. 註解管理

在主配置中清楚標註每個按鍵的模式：

```yaml
mqtt:
  on_message:
    # 左鍵: MQTT 模式
    - !include ...
    
    # 中鍵: HA 模式 - 不需要 handler
    # - !include ...
    
    # 右鍵: MQTT 模式
    - !include ...
```

### 3. 使用範本

根據你最常用的組合，創建自己的範本：

```bash
# 如果你的大部分設備都是 2 MQTT + 1 HA
cp switch-template-flexible.yaml my-default-template.yaml
# 預先配置好常用的組合
```

## 🎯 對比總結

| 方案 | 優點 | 缺點 |
|------|------|------|
| 舊方案 (mixed_buttons) | 簡單 | 需手動註解，容易出錯 |
| 新方案 (smart_buttons) | **完全靈活** | 主配置稍長（但清晰） |

新方案雖然主配置文件會比純 MQTT 模式長一些，但：
- ✅ 每個按鍵完全獨立配置
- ✅ 不需要修改 package 文件
- ✅ 配置清晰，一目了然
- ✅ 支援任意組合
- ✅ 易於維護和調試

## 📊 配置行數對比

```
全 MQTT (使用 mqtt_buttons.yaml):     ~31 行
全 HA (使用 smart_buttons.yaml):      ~50 行
混合模式 (使用 smart_buttons.yaml):   ~60-70 行
```

雖然行數增加，但**靈活性大幅提升**，不再需要修改 package 文件！
