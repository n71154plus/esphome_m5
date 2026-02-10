# 超簡易配置指南

## 🎯 三步驟完成配置

### 步驟 1: 複製範本

```bash
cp m5/templates/switch-simple.yaml switch-bedroom.yaml
```

### 步驟 2: 修改基本資訊

打開 `switch-bedroom.yaml`，找到這個區塊：

```yaml
substitutions:
  devicename: "example"              # 改成 "bedroom"
  friendly_devicename: "範例開關"     # 改成 "臥室開關"
```

### 步驟 3: 配置每個按鍵

對每個按鍵，只需要改 3 個參數：

#### 🔴 配置左鍵

```yaml
# 1. 選擇模式
button_left_mode: "MQTT"              # 選 MQTT 或 HA_SERVICE

# 2. 填寫目標
button_left_target: "zigbee2mqtt/xxx" # MQTT topic 或 light.xxx

# 3. 選擇連線檢查
button_left_connection: "mqtt.connected"  # mqtt.connected 或 api.connected
```

#### 🟡 配置中鍵（同上）
#### 🟢 配置右鍵（同上）

### 步驟 4: 根據模式調整處理器

**如果按鍵是 MQTT 模式**：
- ✅ 保留對應的 MQTT handler（在 `mqtt:` 區塊）
- ❌ 註解對應的 HA sync（在 `sensor:` 區塊，加 `#` 號）

**如果按鍵是 HA 模式**：
- ❌ 註解對應的 MQTT handler（在 `mqtt:` 區塊，加 `#` 號）
- ✅ 保留對應的 HA sync（在 `sensor:` 區塊）

## 📋 快速參考表

### MQTT 模式配置

| 參數 | 值 | 說明 |
|------|-----|------|
| `button_X_mode` | `"MQTT"` | 固定值 |
| `button_X_target` | `"zigbee2mqtt/topic"` | Zigbee 設備的 MQTT 主題 |
| `button_X_connection` | `"mqtt.connected"` | 固定值 |
| MQTT handler | ✅ 保留 | 不要註解 |
| HA sync | ❌ 註解 | 加 # 號 |

### HA 模式配置

| 參數 | 值 | 說明 |
|------|-----|------|
| `button_X_mode` | `"HA_SERVICE"` | 固定值 |
| `button_X_target` | `"light.entity_id"` | HA 燈光實體 ID |
| `button_X_connection` | `"api.connected"` | 固定值 |
| MQTT handler | ❌ 註解 | 加 # 號 |
| HA sync | ✅ 保留 | 不要註解 |

## 🎨 實際範例

### 範例 1: 全 MQTT

```yaml
substitutions:
  devicename: "studyroom"
  friendly_devicename: "書房開關"
  
  # 左鍵 - MQTT
  button_left_mode: "MQTT"
  button_left_target: "zigbee2mqtt/study_desk"
  button_left_connection: "mqtt.connected"
  
  # 中鍵 - MQTT
  button_middle_mode: "MQTT"
  button_middle_target: "zigbee2mqtt/study_shelf"
  button_middle_connection: "mqtt.connected"
  
  # 右鍵 - MQTT
  button_right_mode: "MQTT"
  button_right_target: "zigbee2mqtt/study_floor"
  button_right_connection: "mqtt.connected"

# MQTT 處理器 - 全部保留
mqtt:
  on_message:
    - !include { ... key: left ... }    # ✅ 保留
    - !include { ... key: middle ... }  # ✅ 保留
    - !include { ... key: right ... }   # ✅ 保留

# HA 同步 - 全部註解
sensor:
  # - !include { ... key: left ... }    # ❌ 註解
  # - !include { ... key: middle ... }  # ❌ 註解
  # - !include { ... key: right ... }   # ❌ 註解
```

### 範例 2: 混合模式（左MQTT、中MQTT、右HA）

```yaml
substitutions:
  devicename: "livingroom"
  friendly_devicename: "客廳開關"
  
  # 左鍵 - MQTT
  button_left_mode: "MQTT"
  button_left_target: "zigbee2mqtt/living_back"
  button_left_connection: "mqtt.connected"
  
  # 中鍵 - MQTT
  button_middle_mode: "MQTT"
  button_middle_target: "zigbee2mqtt/living_front"
  button_middle_connection: "mqtt.connected"
  
  # 右鍵 - HA
  button_right_mode: "HA_SERVICE"
  button_right_target: "light.living_ceiling"
  button_right_connection: "api.connected"

# MQTT 處理器 - 保留左、中，註解右
mqtt:
  on_message:
    - !include { ... key: left ... }     # ✅ 保留（MQTT）
    - !include { ... key: middle ... }   # ✅ 保留（MQTT）
    # - !include { ... key: right ... }  # ❌ 註解（HA）

# HA 同步 - 註解左、中，保留右
sensor:
  # - !include { ... key: left ... }    # ❌ 註解（MQTT）
  # - !include { ... key: middle ... }  # ❌ 註解（MQTT）
  - !include { ... key: right ... }     # ✅ 保留（HA）
```

### 範例 3: 全 HA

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

# MQTT 處理器 - 全部註解
mqtt:
  on_message:
    # - !include { ... key: left ... }    # ❌ 註解
    # - !include { ... key: middle ... }  # ❌ 註解
    # - !include { ... key: right ... }   # ❌ 註解

# HA 同步 - 全部保留
sensor:
  - !include { ... key: left ... }     # ✅ 保留
  - !include { ... key: middle ... }   # ✅ 保留
  - !include { ... key: right ... }    # ✅ 保留
```

## 🔍 檢查清單

配置完成後，檢查以下項目：

### 左鍵檢查

- [ ] `button_left_mode` 已設定（MQTT 或 HA_SERVICE）
- [ ] `button_left_target` 已填寫正確的地址
- [ ] `button_left_connection` 與模式匹配
- [ ] MQTT 模式 → MQTT handler 保留 + HA sync 註解
- [ ] HA 模式 → MQTT handler 註解 + HA sync 保留

### 中鍵檢查（同上）
### 右鍵檢查（同上）

## ⚠️ 常見錯誤

### 錯誤 1: 模式與連線檢查不匹配

```yaml
# ❌ 錯誤
button_left_mode: "MQTT"
button_left_connection: "api.connected"  # 應該是 mqtt.connected

# ✅ 正確
button_left_mode: "MQTT"
button_left_connection: "mqtt.connected"
```

### 錯誤 2: handler 和 sync 不匹配

```yaml
# ❌ 錯誤 - MQTT 模式但沒有 handler
button_left_mode: "MQTT"

mqtt:
  on_message:
    # - !include { ... key: left ... }  # 不應該註解！

# ✅ 正確
mqtt:
  on_message:
    - !include { ... key: left ... }    # MQTT 模式要保留
```

### 錯誤 3: 目標地址格式錯誤

```yaml
# ❌ 錯誤 - MQTT 模式用了 HA 格式
button_left_mode: "MQTT"
button_left_target: "light.bedroom"  # 應該是 zigbee2mqtt/xxx

# ✅ 正確
button_left_mode: "MQTT"
button_left_target: "zigbee2mqtt/bedroom"
```

## 💡 小技巧

### 技巧 1: 使用註解標記

在每個按鍵配置旁邊加註解，方便記憶：

```yaml
# 左鍵 - 控制檯燈（Zigbee）
button_left_mode: "MQTT"
button_left_target: "zigbee2mqtt/desk_lamp"
button_left_connection: "mqtt.connected"

# 中鍵 - 控制吊燈（HA 智能燈）
button_middle_mode: "HA_SERVICE"
button_middle_target: "light.ceiling"
button_middle_connection: "api.connected"
```

### 技巧 2: 範本檔案

為常用的組合創建範本：

```bash
# 全 MQTT 範本
cp m5/templates/switch-simple.yaml templates/my-mqtt-template.yaml

# 混合模式範本
cp m5/templates/switch-simple.yaml templates/my-mixed-template.yaml
```

### 技巧 3: 批次修改

如果多個設備使用相同的配置模式，可以：

```bash
# 創建第一個
vim switch-bedroom.yaml

# 複製並修改設備名稱
cp switch-bedroom.yaml switch-bathroom.yaml
# 只需改 devicename 和各按鍵的 target
```

## 🎓 進階：整合 Home Assistant

如果你想在 HA Dashboard 中配置，請參考：
- `m5/helpers/button_config_helper.yaml`
- `m5/helpers/button_target_helper.yaml`
- `m5/helpers/dashboard_card.yaml`

詳細說明見 `HOME_ASSISTANT_INTEGRATION.md`
