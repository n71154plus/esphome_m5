# Home Assistant 整合指南

## 🎯 目標

在 Home Assistant Dashboard 中創建一個可視化配置界面，讓你可以：
- 用下拉選單選擇按鍵模式（MQTT / HA）
- 用輸入框填寫目標地址
- 自動生成 ESPHome 配置代碼

## 📋 安裝步驟

### 步驟 1: 添加 Input Helpers

在 Home Assistant 的 `configuration.yaml` 中添加：

```yaml
# Input Select Helpers
input_select: !include m5/helpers/button_config_helper.yaml

# Input Text Helpers
input_text: !include m5/helpers/button_target_helper.yaml
```

### 步驟 2: 重啟 Home Assistant

```bash
# 在 HA 中執行
開發者工具 → YAML → 檢查配置
開發者工具 → YAML → 重新啟動
```

### 步驟 3: 創建 Dashboard 卡片

1. 進入 Dashboard 編輯模式
2. 添加新卡片
3. 選擇「手動」類型
4. 複製 `m5/helpers/dashboard_card.yaml` 的內容
5. 貼上並保存

## 🎨 使用方式

### 配置按鍵

在 Dashboard 中你會看到：

```
┌─────────────────────────────────┐
│   M5 開關配置                   │
├─────────────────────────────────┤
│ 左鍵配置                        │
│ 控制模式: [MQTT ▼]              │
│ 目標地址: zigbee2mqtt/example   │
│ 連線檢查: [mqtt.connected ▼]    │
├─────────────────────────────────┤
│ 中鍵配置                        │
│ ...                             │
├─────────────────────────────────┤
│ 右鍵配置                        │
│ ...                             │
├─────────────────────────────────┤
│ [生成配置代碼]                   │
└─────────────────────────────────┘
```

### 生成配置代碼

1. 在 Dashboard 中配置好所有參數
2. 點擊「生成配置代碼」按鈕
3. 會收到一個通知，包含完整的配置代碼
4. 複製代碼到你的 ESPHome 配置文件中

## 🔧 進階：自動化配置

你可以創建自動化來保存配置歷史：

### Automation 1: 保存配置

```yaml
automation:
  - alias: "保存 M5 開關配置"
    trigger:
      - platform: state
        entity_id:
          - input_select.button_left_mode
          - input_text.button_left_target
          # ... 其他 inputs
    action:
      - service: notify.persistent_notification
        data:
          title: "配置已變更"
          message: |
            左鍵: {{ states('input_select.button_left_mode') }}
            目標: {{ states('input_text.button_left_target') }}
```

### Automation 2: 配置預設值

```yaml
automation:
  - alias: "載入預設配置 - 臥室"
    trigger:
      - platform: event
        event_type: load_bedroom_preset
    action:
      - service: input_select.select_option
        data:
          entity_id: input_select.button_left_mode
          option: "MQTT"
      - service: input_text.set_value
        data:
          entity_id: input_text.button_left_target
          value: "zigbee2mqtt/bedroom_main"
      # ... 其他配置
```

## 📱 進階 Dashboard 設計

### 使用 Lovelace Cards

創建更美觀的配置界面：

```yaml
type: vertical-stack
cards:
  # 設備選擇器
  - type: entities
    title: 選擇設備
    entities:
      - entity: input_select.device_selector
        name: 目標設備
  
  # 左鍵配置 - 條件卡片
  - type: conditional
    conditions:
      - entity: input_select.button_left_mode
        state: "MQTT"
    card:
      type: markdown
      content: |
        💡 **MQTT 模式提示**
        請填寫完整的 MQTT topic
        格式: `zigbee2mqtt/device_name`
  
  # 配置卡片
  - type: entities
    entities:
      - input_select.button_left_mode
      - input_text.button_left_target
      - input_select.button_left_connection
```

### 使用 Button Card

```yaml
type: custom:button-card
name: 快速配置 - 全 MQTT
tap_action:
  action: call-service
  service: script.configure_all_mqtt
  service_data:
    left: "zigbee2mqtt/device1"
    middle: "zigbee2mqtt/device2"
    right: "zigbee2mqtt/device3"
```

## 🔄 配置預設組合

### Script 1: 全 MQTT 配置

```yaml
script:
  configure_all_mqtt:
    sequence:
      # 左鍵
      - service: input_select.select_option
        data:
          entity_id: input_select.button_left_mode
          option: "MQTT"
      - service: input_select.select_option
        data:
          entity_id: input_select.button_left_connection
          option: "mqtt.connected"
      
      # 中鍵
      - service: input_select.select_option
        data:
          entity_id: input_select.button_middle_mode
          option: "MQTT"
      - service: input_select.select_option
        data:
          entity_id: input_select.button_middle_connection
          option: "mqtt.connected"
      
      # 右鍵
      - service: input_select.select_option
        data:
          entity_id: input_select.button_right_mode
          option: "MQTT"
      - service: input_select.select_option
        data:
          entity_id: input_select.button_right_connection
          option: "mqtt.connected"
```

### Script 2: 混合模式配置

```yaml
script:
  configure_mixed_mode:
    sequence:
      # 左鍵 - MQTT
      - service: input_select.select_option
        data:
          entity_id: input_select.button_left_mode
          option: "MQTT"
      - service: input_select.select_option
        data:
          entity_id: input_select.button_left_connection
          option: "mqtt.connected"
      
      # 中鍵 - MQTT
      - service: input_select.select_option
        data:
          entity_id: input_select.button_middle_mode
          option: "MQTT"
      - service: input_select.select_option
        data:
          entity_id: input_select.button_middle_connection
          option: "mqtt.connected"
      
      # 右鍵 - HA
      - service: input_select.select_option
        data:
          entity_id: input_select.button_right_mode
          option: "HA_SERVICE"
      - service: input_select.select_option
        data:
          entity_id: input_select.button_right_connection
          option: "api.connected"
```

## 📊 配置驗證

創建一個驗證腳本來檢查配置是否正確：

```yaml
script:
  validate_config:
    sequence:
      - service: notify.persistent_notification
        data:
          title: "配置驗證"
          message: |
            {% set errors = [] %}
            
            {# 左鍵驗證 #}
            {% if states('input_select.button_left_mode') == 'MQTT' %}
              {% if not states('input_text.button_left_target').startswith('zigbee2mqtt/') %}
                {% set errors = errors + ['左鍵: MQTT 模式但目標不是 MQTT topic'] %}
              {% endif %}
              {% if states('input_select.button_left_connection') != 'mqtt.connected' %}
                {% set errors = errors + ['左鍵: MQTT 模式但連線檢查不正確'] %}
              {% endif %}
            {% elif states('input_select.button_left_mode') == 'HA_SERVICE' %}
              {% if not states('input_text.button_left_target').startswith('light.') %}
                {% set errors = errors + ['左鍵: HA 模式但目標不是 light entity'] %}
              {% endif %}
              {% if states('input_select.button_left_connection') != 'api.connected' %}
                {% set errors = errors + ['左鍵: HA 模式但連線檢查不正確'] %}
              {% endif %}
            {% endif %}
            
            {# 顯示結果 #}
            {% if errors|length == 0 %}
              ✅ 配置正確！
            {% else %}
              ❌ 發現以下問題：
              {% for error in errors %}
              - {{ error }}
              {% endfor %}
            {% endif %}
```

## 🎯 完整工作流程

1. **在 HA Dashboard 配置**
   - 選擇按鍵模式
   - 填寫目標地址
   - 自動設定連線檢查

2. **驗證配置**
   - 執行驗證腳本
   - 檢查錯誤

3. **生成代碼**
   - 點擊「生成配置代碼」
   - 複製通知中的代碼

4. **應用到 ESPHome**
   - 貼上到 ESPHome 配置文件
   - 手動調整 MQTT handlers 和 HA syncs
   - 編譯上傳

5. **保存預設**
   - 如果配置常用，保存為預設組合
   - 下次直接載入

## 🔮 未來功能

### 自動生成完整配置（需要額外工具）

理想情況下，可以創建一個 Node-RED 流程或 Python 腳本：

1. 讀取 HA 的 input helpers
2. 自動生成完整的 ESPHome YAML
3. 包含正確的 handlers 和 syncs
4. 直接寫入 ESPHome 配置文件

這需要：
- Node-RED 或 Python AppDaemon
- 文件寫入權限
- YAML 模板引擎

## 📝 總結

使用 Home Assistant 整合的優勢：

✅ **視覺化配置** - 不需要手動編輯 YAML  
✅ **避免錯誤** - 下拉選單減少打字錯誤  
✅ **快速切換** - 保存多個預設組合  
✅ **配置驗證** - 自動檢查配置正確性  
✅ **歷史記錄** - 追蹤配置變更  

缺點：

❌ **需要手動複製** - 還是需要手動調整 handlers/syncs  
❌ **初次設定複雜** - 需要創建多個 helpers  
❌ **非即時** - 配置後需要重新編譯 ESPHome  

**建議**：
- 初學者 → 直接編輯 YAML 配置文件（更直觀）
- 進階用戶 → 使用 HA 整合（更方便）
- 多設備管理 → 結合兩者（HA 生成 + YAML 微調）
