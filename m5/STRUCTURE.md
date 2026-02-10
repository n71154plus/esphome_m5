# 目錄結構

```
esphome_optimized/
├── README.md                      # 專案說明
├── QUICK_START.md                 # 5分鐘快速上手
├── UPGRADE_GUIDE.md               # 詳細升級指南
├── CONFIG_REFERENCE.md            # 配置參數對照表
├── secrets.yaml                   # WiFi 密碼配置
│
├── switch-studyroom.yaml          # ✨ 書房開關（31行，純MQTT）
├── switch-livingroom2.yaml        # ✨ 客廳開關（44行，混合模式）
├── switch-template.yaml           # 📋 MQTT模式範本
├── switch-template-mixed.yaml     # 📋 混合模式範本
│
├── common/                        # 通用配置
│   ├── base.yaml                  # ⭐ 基礎配置（新增）
│   ├── wifi.yaml                  # ⭐ WiFi配置（新增）
│   ├── common.yaml                # ESPHome基礎設定
│   └── esp32_ble_tracker.yaml     # BLE追蹤
│
├── packages/                      # ⭐ 功能包（新增）
│   ├── mqtt_buttons.yaml          # 三鍵MQTT完整包
│   └── mixed_buttons.yaml         # 混合模式完整包
│
└── m5/library/                      # M5開關模組
    ├── common.yaml                # M5硬體配置
    ├── button.yaml                # 按鍵邏輯
    ├── switch.yaml                # 繼電器配置
    ├── sensor.yaml                # 感測器配置
    ├── mqtt_handler.yaml          # MQTT處理器
    └── ha_sync.yaml               # HA同步
```

## 文件說明

### 📚 文檔文件
- **README.md**: 專案總覽和架構說明
- **QUICK_START.md**: 快速開始指南，5分鐘上手
- **UPGRADE_GUIDE.md**: 從舊版升級的完整指南
- **CONFIG_REFERENCE.md**: 所有參數的詳細說明

### ⚙️ 主配置文件
- **switch-studyroom.yaml**: 書房開關範例（純MQTT，31行）
- **switch-livingroom2.yaml**: 客廳開關範例（混合模式，44行）
- **switch-template.yaml**: 新設備範本（MQTT模式）
- **switch-template-mixed.yaml**: 新設備範本（混合模式）

### 🔧 配置模組
- **common/**: 所有設備共用的基礎配置
  - `base.yaml`: 整合所有基礎設定
  - `wifi.yaml`: WiFi網路配置
  - `common.yaml`: ESPHome核心設定
  - `esp32_ble_tracker.yaml`: 藍牙追蹤

- **packages/**: 可重用的功能包
  - `mqtt_buttons.yaml`: 三個MQTT按鍵的完整配置
  - `mixed_buttons.yaml`: MQTT+HA混合模式配置

- **m5/library/**: M5開關的底層模組
  - `button.yaml`: 按鍵行為（單擊、雙擊、長按）
  - `switch.yaml`: 繼電器控制
  - `mqtt_handler.yaml`: MQTT訊息處理
  - `ha_sync.yaml`: HomeAssistant同步

## 使用流程

1. **快速開始** → 閱讀 `QUICK_START.md`
2. **複製範本** → `switch-template.yaml` 或 `switch-template-mixed.yaml`
3. **修改參數** → 參考 `CONFIG_REFERENCE.md`
4. **編譯上傳** → 完成！

## 行數對比

| 文件 | 原始版本 | 優化版本 | 減少 |
|------|---------|---------|------|
| switch-studyroom.yaml | 106行 | 31行 | ↓ 71% |
| switch-livingroom2.yaml | 102行 | 44行 | ↓ 57% |

總配置複雜度降低 60-70%！
