# 更新日誌

## v3.0 - 動態配置革命 (2026-02-11) 🎉

### 🚀 重大突破

#### ESPHome 原生動態配置
**終於實現了！** 使用 ESPHome 的 `select` 和 `text` 組件在設備上創建配置界面！

**問題**：
- 每次修改配置都要重新編譯（5-10分鐘）
- 需要電腦才能修改
- 測試新設備很麻煩

**解決方案**：
- 使用 ESPHome 的 `select` 組件選擇模式
- 使用 ESPHome 的 `text` 組件輸入目標
- 配置保存在設備 Flash 中
- **編譯一次，之後在 HA 中隨時修改**

### ✨ 新增功能

#### 1. 動態配置組件

在 HA 中會自動出現：

**Select（下拉選單）**：
- `臥室開關 左鍵模式` - [MQTT] 或 [HA_SERVICE]
- `臥室開關 中鍵模式` - [MQTT] 或 [HA_SERVICE]
- `臥室開關 右鍵模式` - [MQTT] 或 [HA_SERVICE]

**Text（輸入框）**：
- `臥室開關 左鍵目標` - zigbee2mqtt/xxx 或 light.xxx
- `臥室開關 中鍵目標` - zigbee2mqtt/xxx 或 light.xxx
- `臥室開關 右鍵目標` - zigbee2mqtt/xxx 或 light.xxx

#### 2. 智能按鍵處理

按鍵會根據當前配置自動：
- 判斷使用 MQTT 還是 HA 模式
- 讀取對應的目標地址
- 執行正確的控制邏輯

#### 3. 動態 MQTT 訂閱

MQTT 處理器會：
- 動態訂閱目前設定中的 topic（非 wildcard）
- 目標/模式變更時自動退訂舊 topic、訂閱新 topic
- 根據模式決定是否啟用訂閱

### 📁 新增文件

- `m5/library/dynamic_config.yaml` - 動態配置組件定義
- `m5/library/button_dynamic.yaml` - 動態按鍵處理邏輯
- `m5/components/dynamic_mqtt_router/*` - 動態 MQTT 路由外部元件
- `m5/library/mqtt_handler_dynamic.yaml` - 已淘汰（保留相容）
- `m5/packages/dynamic_buttons.yaml` - 動態配置包
- `m5/templates/switch-dynamic.yaml` - 動態配置範本
- `m5/docs/DYNAMIC_CONFIG_GUIDE.md` - 完整使用指南

### 🎯 使用方式

#### 傳統方式（靜態配置）
```yaml
substitutions:
  button_left_mode: "MQTT"
  button_left_target: "zigbee2mqtt/xxx"
  # 修改需要重新編譯
```

#### 動態配置方式
```yaml
# 編譯時只需設定設備名稱
substitutions:
  devicename: "bedroom"
  
packages:
  dynamic: !include m5/packages/dynamic_buttons.yaml

# 之後在 HA 中配置：
# - 選擇模式：MQTT 或 HA_SERVICE
# - 輸入目標：zigbee2mqtt/xxx 或 light.xxx
# - 立即生效，無需重新編譯！
```

### 📊 效能對比

| 項目 | 靜態配置 | 動態配置 |
|------|---------|---------|
| 首次編譯 | 5-10 分鐘 | 5-10 分鐘 |
| 修改配置 | 5-10 分鐘 | **10 秒** ⭐ |
| 需要電腦 | ✅ 是 | ❌ 否 |
| 手機操作 | ❌ 否 | ✅ 是 |
| 配置保存 | 代碼中 | Flash 中 ✅ |
| 重啟恢復 | ✅ 是 | ✅ 是 |

### 💡 使用建議

**選擇動態配置**：
- ✅ 經常更換燈具
- ✅ 需要測試不同設備
- ✅ 希望用手機配置
- ✅ 配置可能變動

**選擇靜態配置**：
- ✅ 配置永遠不變
- ✅ 追求最小體積
- ✅ 不需要靈活性

### 🔄 遷移指南

#### 從靜態配置遷移到動態配置

1. **備份當前配置**
   ```bash
   cp switch-bedroom.yaml switch-bedroom.yaml.backup
   ```

2. **使用動態範本**
   ```bash
   cp m5/templates/switch-dynamic.yaml switch-bedroom.yaml
   ```

3. **只保留設備資訊**
   ```yaml
   substitutions:
     devicename: "bedroom"
     friendly_devicename: "臥室開關"
     # GPIO 保持不變
   
   packages:
     dynamic: !include m5/packages/dynamic_buttons.yaml
   ```

4. **編譯上傳**
   ```bash
   esphome run switch-bedroom.yaml
   ```

5. **在 HA 中配置**
   - 設定每個按鍵的模式和目標
   - 完成！

### 🎨 Dashboard 範例

```yaml
type: entities
title: 臥室開關動態配置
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

### ⚠️ 技術細節

#### Flash 儲存
- 配置保存在 NVS (Non-Volatile Storage)
- 自動在每次修改時保存
- 重啟後自動恢復
- 預期壽命 > 10 年

#### MQTT 訂閱
- 只訂閱當前配置需要的 topic
- 模式/目標變更時自動同步訂閱清單
- 性能影響微乎其微

#### 記憶體使用
- 每個 select: ~100 bytes
- 每個 text: ~100 bytes + 字串長度
- 總計: ~1KB（可忽略）

---

## v2.1 - 完全靈活配置方案 (2026-02-11)

### 🎯 重大改進

#### 完全靈活的按鍵配置
解決了之前 `mixed_buttons.yaml` 不夠靈活的問題！

**問題**：
- 每個設備的三個按鍵可能有不同的 MQTT/HA 組合
- 原來的 `mixed_buttons.yaml` 需要手動註解/取消註解
- 不同設備無法共用同一個配置包

**解決方案**：
- 新增 `smart_buttons.yaml` 智能配置包
- 每個按鍵完全獨立配置（4個參數）
- 主配置中條件式添加 MQTT handlers 和 HA syncs
- 支援任意 MQTT/HA 組合

#### 新增文件

- `packages/smart_buttons.yaml` - 智能配置包（推薦使用）
- `m5/library/mqtt_handler_conditional.yaml` - 條件式 MQTT 處理器
- `switch-template-flexible.yaml` - 靈活配置範本
- `examples/switch-office.yaml` - 範例：左MQTT、中HA、右MQTT
- `examples/switch-kitchen.yaml` - 範例：全HA
- `examples/switch-bedroom.yaml` - 範例：左HA、中HA、右MQTT
- `switch-studyroom-v2.yaml` - 更新的書房配置
- `switch-livingroom2-v2.yaml` - 更新的客廳配置
- `FLEXIBLE_CONFIG_GUIDE.md` - 完整的靈活配置指南

### 📊 配置對比

#### 舊方案（mixed_buttons.yaml）
```yaml
# 需要手動註解/取消註解 package 文件中的內容
# 不同組合無法共用同一個 package
```

#### 新方案（smart_buttons.yaml）
```yaml
# 主配置文件中清楚定義每個按鍵
substitutions:
  button_left_mode: "MQTT"           # 或 "HA_SERVICE"
  button_left_target: "..."          # topic 或 entity
  button_left_connection: "..."      # 連線檢查
  
# 根據模式添加對應的處理器
mqtt:
  on_message:
    - !include ...  # 只為 MQTT 模式的按鍵

sensor:
  - !include ...  # 只為 HA 模式的按鍵
```

### ✨ 優勢

| 項目 | 舊方案 | 新方案 |
|------|--------|--------|
| 靈活性 | 中等 | ⭐⭐⭐⭐⭐ |
| 配置清晰度 | 需註解管理 | 一目了然 |
| Package 修改 | 需要 | 不需要 |
| 支援組合 | 有限 | 任意組合 |
| 主配置行數 | ~44 行 | ~60-70 行 |

### 🔄 遷移指南

如果你正在使用 `mixed_buttons.yaml`：

1. 將 `packages` 改為：
   ```yaml
   packages:
     smart: !include m5/packages/smart_buttons.yaml
   ```

2. 在 `substitutions` 中為每個按鍵定義 4 個參數

3. 添加條件式的 MQTT handlers 和 HA syncs

4. 參考 `FLEXIBLE_CONFIG_GUIDE.md` 獲取詳細說明

### 📝 使用建議

**選擇配置包**：

- 全部 MQTT → 使用 `mqtt_buttons.yaml`（最簡單，31行）
- 任意組合 → 使用 `smart_buttons.yaml`（靈活，60-70行）
- ~~混合模式 → `mixed_buttons.yaml`（已淘汰）~~

---

## v2.0 - 長按連續調光功能 (2026-02-11)

### 🆕 新增功能

#### 長按連續調光
- **長按 1 秒**啟動連續調光模式
- 亮度在 10-255 之間**自動遞增/遞減**
- **每 200ms 調整一次**，步長 ±15
- 到達邊界**自動反轉**方向
- **釋放按鍵即停止**在當前亮度

#### 技術實現
- 新增 6 個全局變量（每個按鍵 2 個）
  - `long_press_active_{key}`: 追蹤長按狀態
  - `dimming_direction_{key}`: 追蹤調光方向
- 使用 `while` 循環實現連續調光
- 支援 MQTT 和 HA 兩種模式

### 📝 修改文件

- `m5/library/button.yaml` - 重寫按鍵邏輯，添加長按調光
- `packages/mqtt_buttons.yaml` - 添加全局變量
- `packages/mixed_buttons.yaml` - 添加全局變量
- 新增 `DIMMING_FEATURE.md` - 詳細功能說明

### 🔄 功能對比

| 版本 | 單擊 | 雙擊 | 長按 1秒 |
|------|------|------|---------|
| v1.0 | 開關 | 循環 3 檔 | 強制切換繼電器 |
| v2.0 | 開關 | 循環 3 檔 | **連續調光** ✨ |

### ⚙️ 可自訂參數

在 `m5/library/button.yaml` 中可調整：

```yaml
# 調光速度
delay: 200ms  # 改為 100ms (更快) 或 300ms (更慢)

# 調光步長
int new_b = current_b + (direction * 15);  # 15 改為 5-30

# 亮度範圍
if (new_b >= 255) { ... }      # 最大值
else if (new_b <= 10) { ... }  # 最小值
```

### 📊 效能影響

- 記憶體：每個按鍵增加 2 個全局變量
- CPU：長按時每 200ms 執行一次運算（輕量）
- 網路：長按時每 200ms 發送一次命令
- **結論**：影響微乎其微 ✓

### 🎯 使用建議

**最佳實踐**：
1. 日常快速切換 → 使用**雙擊**（3 檔循環）
2. 精確亮度控制 → 使用**長按**（連續調光）
3. 組合使用 → 先雙擊到接近檔位，再長按微調

### 🔧 升級方式

如果你已經在使用 v1.0：

1. 下載新版配置包
2. 替換以下文件：
   - `m5/library/button.yaml`
   - `m5/packages/mqtt_buttons.yaml`
   - `m5/packages/mixed_buttons.yaml`
3. 重新編譯並上傳到設備
4. 完成！

**注意**：主配置文件 (`switch-xxx.yaml`) **不需要修改**

### 📖 相關文檔

- [DIMMING_FEATURE.md](DIMMING_FEATURE.md) - 長按調光詳細說明
- [QUICK_START.md](QUICK_START.md) - 快速開始指南
- [README.md](README.md) - 專案總覽

---

## v1.0 - 模組化重構 (2026-02-10)

### 🎯 核心改進

- 配置簡化 60-70%（106 行 → 31 行）
- 引入 `packages/` 功能包架構
- 支援純 MQTT 和混合模式
- 新增範本文件

### 📁 目錄結構

```
m5/
├── packages/           # 功能包
├── common/            # 通用配置
├── library/          # 底層模組
└── switch-*.yaml      # 主配置文件
```

### ✨ 主要功能

- 單擊開關
- 雙擊循環亮度（3 檔）
- WiFi 多網路支援
- MQTT 雙向控制
- Home Assistant 整合
- OTA 無線更新
