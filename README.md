# nix-board-esp-idf

[`nix-wrapper-esp-idf`](https://github.com/Nixy4/nix-wrapper-esp-idf) 的板级支持包（BSP / 设备编排器）。

把各开发板的总线、IO 扩展、显示、触摸、音频、键盘、电源等初始化收敛到单一 board 单例，
应用层直接调用 `Xxx::GetInstance()` 即可拿到已初始化的外设对象，不必再重复填写
`xxx_config_t`。

## 支持的开发板

通过 `menuconfig` → `Nix-Board-ESP32` → `Select Nix-Board-ESP32 board` 选择：

| 板卡 | Kconfig | 目标 |
| --- | --- | --- |
| M5Stack Core S3 | `CONFIG_NIX_BOARD_ESP32_BOARD_M5STACK_CORE_S3` | esp32s3 |
| M5Stack Cardputer | `CONFIG_NIX_BOARD_ESP32_BOARD_M5STACK_CARDPUTER` | esp32s3 |
| LilyGo T-LoraPager | `CONFIG_NIX_BOARD_ESP32_BOARD_LILYGO_T_LORA_PAGER` | esp32s3 |
| M5Stack Tab5 | `CONFIG_NIX_BOARD_ESP32_BOARD_M5STACK_TAB5` | esp32p4 |
| M5Stack PowerHub | `CONFIG_NIX_BOARD_ESP32_BOARD_M5STACK_POWERHUB` | esp32s3 |

> PowerHub 的板级实现尚不完善，默认不参与编译。

## 使用

```bash
idf.py add-dependency "nixy4/nix-board-esp-idf^0.1.1"
```

```cpp
#include "board/lilygo/t-lora-pager.hpp"

using namespace wrapper;

extern "C" void app_main()
{
    auto& board = LilyGoLoraPager::GetInstance();
    if (!board.InitBootButton()) { /* ... */ }
    if (!board.InitCoreBusAndIoExpander()) { /* ... */ }
    if (!board.InitDisplay()) { /* ... */ }
    if (!board.InitAudio()) { /* ... */ }
    if (!board.InitKeyboard()) { /* ... */ }
    if (!board.InitEncoder()) { /* ... */ }
    if (!board.InitSdCard()) { /* ... */ }

    board.GetLvglPort().Lock();
    // ... LVGL UI ...
    board.GetLvglPort().Unlock();
}
```

板的初始化按顺序执行即可，每个 `InitXxx()` 只依赖前序步骤建立的总线/设备。

## 依赖

- ESP-IDF >= 5.5.4
- `nix-wrapper-esp-idf ^0.2.1`（core / middleware / driver 封装层，随本组件自动拉取）

## License

GPL-3.0-only，与 `nix-wrapper-esp-idf` 保持一致。详见 [LICENSE](LICENSE)。
