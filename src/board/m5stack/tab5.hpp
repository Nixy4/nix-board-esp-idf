#pragma once

#include "core/logger.hpp"
#include "core/i2c.hpp"
#include "core/ledc.hpp"
#include "core/ldo.hpp"
#include "core/display-dsi.hpp"
#include "middleware/touch.hpp"
#include "middleware/audio.hpp"
#include "middleware/lvgl.hpp"
#include "driver/pi4ioe5v6408.hpp"
#include "driver/ili9881c.hpp"
#include "driver/gt911.hpp"
#include "driver/m5stack_tab5_keyboard.hpp"

namespace wrapper
{
class M5StackTab5
{
   private:
    M5StackTab5() = default;
    ~M5StackTab5() = default;

    M5StackTab5(const M5StackTab5&) = delete;
    M5StackTab5& operator=(const M5StackTab5&) = delete;
    M5StackTab5(M5StackTab5&&) = delete;
    M5StackTab5& operator=(M5StackTab5&&) = delete;

   public:
    static M5StackTab5& GetInstance()
    {
        static M5StackTab5 instance;
        return instance;
    }

    bool InitCoreBusAndIoExpander();  ///< I2C0 总线 + IO Expander 实例化
    bool InitDisplay();               ///< LCD_EN/TOUCH_EN 引脚 + 背光 + DSI + 触摸 + LVGL
    bool InitAudio();                 ///< SPEAKER_EN 引脚 + I2S 总线 + AudioCodec
    bool InitKeyboard();              ///< 键盘 I2C1 总线 + 驱动

    I2cBus& GetI2cBus();
    Pi4ioe5v6408& GetIoExpander0();
    Pi4ioe5v6408& GetIoExpander1();
    LedcTimer& GetLedcTimer();
    LedcChannel& GetLedcChannel();
    LdoRegulator& GetDsiPhyLdo();
    DsiBus& GetDsiBus();
    Ili9881c& GetDsiDisplay();
    Gt911& GetGt911Touch();
    I2sBus& GetI2sBus();
    AudioCodec& GetAudioCodec();
    LvglPort& GetLvglPort();

    void SetDisplayBrightness(int percent);
    void SetDisplayBacklight(bool on);
    void SetDisplayPower(bool on);

    M5Tab5Keyboard& GetKeyboard();
    void TestKeyboard();  ///< 键盘完整测试：初始化 + UI + 回调 + 轮询循环（阻塞）
};
}  // namespace wrapper