#include <Arduino.h>
#include "T-Keyboard-S3-Pro_Drive.h"
#include "pin_config.h"
#include "Arduino_GFX_Library.h"
#include "app_icons.h"
#include "USB.h"
#include "USBHIDKeyboard.h"
#include "USBHIDConsumerControl.h"
#include "Arduino_DriveBus_Library.h"

#define IIC_MAIN_DEVICE_ADDRESS 0x01
#define IIC_SLAVE_DEVICE_ADDRESS 0x02
#define IIC_LCD_CS_DEVICE_DELAY 5 // STM32 main loop applies the flushed CS command within this
#define LCD_SPI_SPEED 20000000    // above the 4.5 MHz vendor limit for chained boards; verified clean on 2 boards. Lower on glitches
#define LCD_DISPOFF 0x28          // MIPI DCS, same on GC9107 and ST7735
#define LCD_DISPON 0x29
#define LCD_BL_CHANNEL 1          // LEDC; LCD_BL drives every chained board's backlight
#define DEVICE_PROBE_INTERVAL 1000
#define DEVICE_SETTLE_DELAY 250 // connector bounce; STM32 boots in ms
#define DEVICE_FAIL_LIMIT 3
#define KNOB_KEY 0 // knob push = BOOT button (GPIO0), active low

enum KNOB_State
{
    KNOB_NULL,
    KNOB_INCREMENT,
    KNOB_DECREMENT,
};

int8_t KNOB_Data = 0;
bool KNOB_Trigger_Flag = false;
uint8_t KNOB_State_Flag = KNOB_State::KNOB_NULL;

//  0B000000[KNOB_DATA_A][KNOB_DATA_B]
uint8_t KNOB_Previous_Logical = 0B00000000;

size_t KNOB_CycleTime = 0;
bool KNOB_Key_Prev = HIGH;
bool Backlight_On = false;

struct DeviceState
{
    bool ready; // screens initialized, keys polled
    bool seen;  // answered after being absent; init once settled
    uint8_t fails;
    uint8_t prev;
    uint32_t next_probe;
};

// keys/icons indexed KEY1..KEY5 (trigger bit4..bit0); key 0 = no key (main board has 4), icon nullptr = draw key digit
struct Device
{
    uint8_t id;
    char keys[5];
    const uint16_t *icons[5];
    DeviceState s;
};

Device Devices[] = {
    {IIC_MAIN_DEVICE_ADDRESS, {'1', '2', '3', '4', 0}, {gImage_flag_us, gImage_flag_am, gImage_flag_ru, gImage_claude_duet, nullptr}, {}},
    {IIC_SLAVE_DEVICE_ADDRESS, {'5', '6', '7', '8', '9'}, {gImage_claude, gImage_obsidian, gImage_iterm, gImage_1password, gImage_vscode}, {}},
};

const uint16_t KEY_COLORS[5] = {NAVY, DARKGREEN, MAROON, PURPLE, OLIVE};

std::shared_ptr<Arduino_IIC_DriveBus> IIC_Bus =
    std::make_shared<Arduino_HWIIC>(IIC_SDA, IIC_SCL, &Wire);

USBHIDKeyboard Keyboard;
USBHIDConsumerControl ConsumerControl;

Arduino_DataBus *bus = new Arduino_HWSPI(
    LCD_DC /* DC */, -1 /* CS */, LCD_SCLK /* SCK */, LCD_MOSI /* MOSI */, -1 /* MISO */);

Arduino_GFX *gfx = new T_KEYBOARD_S3_PRO_LCD_CLASS(
    bus, -1 /* RST */, 0 /* rotation */, T_KEYBOARD_S3_PRO_LCD_IPS,
    LCD_WIDTH, LCD_HEIGHT,
    T_KEYBOARD_S3_PRO_LCD_COL_OFFSET_1, T_KEYBOARD_S3_PRO_LCD_ROW_OFFSET_1,
    T_KEYBOARD_S3_PRO_LCD_COL_OFFSET_2, T_KEYBOARD_S3_PRO_LCD_ROW_OFFSET_2);

void KNOB_Logical_Scan_Loop(void)
{
    uint8_t KNOB_Logical_Scan = 0B00000000;

    if (digitalRead(KNOB_DATA_A) == 1)
    {
        KNOB_Logical_Scan |= 0B00000010;
    }
    else
    {
        KNOB_Logical_Scan &= 0B11111101;
    }

    if (digitalRead(KNOB_DATA_B) == 1)
    {
        KNOB_Logical_Scan |= 0B00000001;
    }
    else
    {
        KNOB_Logical_Scan &= 0B11111110;
    }

    if (KNOB_Previous_Logical != KNOB_Logical_Scan)
    {
        if (KNOB_Logical_Scan == 0B00000000 || KNOB_Logical_Scan == 0B00000011)
        {
            KNOB_Previous_Logical = KNOB_Logical_Scan;
            KNOB_Trigger_Flag = true;
        }
        else
        {
            if (KNOB_Logical_Scan == 0B00000010)
            {
                switch (KNOB_Previous_Logical)
                {
                case 0B00000000:
                    KNOB_State_Flag = KNOB_State::KNOB_INCREMENT;
                    break;
                case 0B00000011:
                    KNOB_State_Flag = KNOB_State::KNOB_DECREMENT;
                    break;

                default:
                    break;
                }
            }
            if (KNOB_Logical_Scan == 0B00000001)
            {
                switch (KNOB_Previous_Logical)
                {
                case 0B00000000:
                    KNOB_State_Flag = KNOB_State::KNOB_DECREMENT;
                    break;
                case 0B00000011:
                    KNOB_State_Flag = KNOB_State::KNOB_INCREMENT;
                    break;

                default:
                    break;
                }
            }
        }
        // delay(10);
    }
}

void KNOB_Trigger_Loop(void)
{
    KNOB_Logical_Scan_Loop();

    if (KNOB_Trigger_Flag == true)
    {
        KNOB_Trigger_Flag = false;

        switch (KNOB_State_Flag)
        {
        case KNOB_State::KNOB_INCREMENT:
            KNOB_Data++;
            Serial.printf("\nKNOB_Data: %d\n", KNOB_Data);
            ConsumerControl.press(CONSUMER_CONTROL_VOLUME_INCREMENT);
            ConsumerControl.release();

            delay(50);
            break;
        case KNOB_State::KNOB_DECREMENT:
            KNOB_Data--;
            Serial.printf("\nKNOB_Data: %d\n", KNOB_Data);
            ConsumerControl.press(CONSUMER_CONTROL_VOLUME_DECREMENT);
            ConsumerControl.release();
            delay(50);
            break;

        default:
            break;
        }
    }
    else
    {
        ConsumerControl.release();
    }
}

bool Select_Screens(uint8_t id, uint8_t mask)
{
    bool ok = IIC_Bus->IIC_WriteC8D8(id, T_KEYBOARD_S3_PRO_WR_LCD_CS, mask);
    // STM32 firmware queues a write's bytes only when the next write to it starts; an empty write flushes it
    Wire.beginTransmission(id);
    ok = Wire.endTransmission() == 0 && ok;
    delay(IIC_LCD_CS_DEVICE_DELAY);
    return ok;
}

// Free a bus left stuck mid-byte (e.g. by a magnetic-connector glitch): clock SCL until SDA releases, then restart Wire
void IIC_Bus_Recover(void)
{
    Wire.end();
    pinMode(IIC_SDA, INPUT_PULLUP);
    pinMode(IIC_SCL, OUTPUT_OPEN_DRAIN);
    for (int i = 0; i < 9 && digitalRead(IIC_SDA) == LOW; i++)
    {
        digitalWrite(IIC_SCL, LOW);
        delayMicroseconds(5);
        digitalWrite(IIC_SCL, HIGH);
        delayMicroseconds(5);
    }
    IIC_Bus->begin();
}

bool Read_Keys(uint8_t id, uint8_t *data)
{
    return IIC_Bus->IIC_ReadC8_Data(id, T_KEYBOARD_S3_PRO_RD_KEY_TRIGGER, data, 1);
}

bool Draw_Key(const Device &d, int i)
{
    bool ok = Select_Screens(d.id, 0B00010000 >> i);
    if (ok && d.icons[i])
    {
        gfx->draw16bitRGBBitmap(0, 0, d.icons[i], 128, 128);
    }
    else if (ok)
    {
        gfx->fillScreen(KEY_COLORS[i]);
        gfx->setTextColor(WHITE);
        gfx->setTextSize(10);
        gfx->setCursor(39, 29);
        gfx->print(d.keys[i]);
    }
    return Select_Screens(d.id, 0) && ok;
}

// On failure screens may be half drawn; caller retries the whole init
bool Device_Init(Device &d)
{
    Serial.printf("Init IIC device %#X\n", d.id);

    // All screens of a device must be selected during begin(). begin() turns the display on with
    // random RAM, so blank it (DISPOFF) while drawing; icons cover every pixel, so no clear
    bool ok = Select_Screens(d.id, 0B00011111);
    if (ok)
    {
        gfx->begin(LCD_SPI_SPEED);
        bus->sendCommand(LCD_DISPOFF);
    }
    ok = Select_Screens(d.id, 0) && ok;

    for (int i = 0; i < 5 && ok; i++)
        if (d.keys[i])
            ok = Draw_Key(d, i);

    ok = ok && Select_Screens(d.id, 0B00011111);
    if (ok)
        bus->sendCommand(LCD_DISPON);
    ok = Select_Screens(d.id, 0) && ok;

    // The STM32 latches key state one read late; the first read after other writes is stale
    return ok && Read_Keys(d.id, &d.s.prev) && Read_Keys(d.id, &d.s.prev);
}

// LCD_BL drives a P-MOSFET gate: low = lit
void Backlight(uint8_t level)
{
    ledcWrite(LCD_BL_CHANNEL, 255 - level);
}

void Backlight_Fade_In(void)
{
    const int steps = 40; // x 10 ms; squared for perceptually even brightness
    for (int i = 1; i <= steps; i++)
    {
        Backlight(255 * i * i / (steps * steps));
        delay(10);
    }
}

void Send_Hotkey(char key)
{
    Keyboard.press(KEY_LEFT_CTRL);
    Keyboard.press(KEY_LEFT_SHIFT);
    Keyboard.press(key);
    delay(20);
    Keyboard.releaseAll();
    delay(80);
}

void Device_Loop(Device &d)
{
    DeviceState &s = d.s;
    if (!s.ready && (int32_t)(millis() - s.next_probe) < 0)
        return;

    uint8_t data;
    if (!Read_Keys(d.id, &data))
    {
        if (s.ready && ++s.fails < DEVICE_FAIL_LIMIT)
            return;
        if (d.id == IIC_MAIN_DEVICE_ADDRESS) // the main board never leaves; its silence means a stuck bus
            IIC_Bus_Recover();
        s = {};
        s.next_probe = millis() + DEVICE_PROBE_INTERVAL;
        return;
    }
    s.fails = 0;

    if (!s.ready)
    {
        // Boot or hot-plug: let the device settle before init, without blocking other devices
        if (!s.seen)
        {
            s.seen = true;
            s.next_probe = millis() + DEVICE_SETTLE_DELAY;
            return;
        }
        s.ready = Device_Init(d);
        s.next_probe = millis() + DEVICE_PROBE_INTERVAL;
        return;
    }

    uint8_t pressed = data & ~s.prev;
    s.prev = data;
    for (int i = 0; i < 5; i++)
        if ((pressed & (0B00010000 >> i)) && d.keys[i])
            Send_Hotkey(d.keys[i]);
}

void KNOB_Key_Loop(void)
{
    bool key = digitalRead(KNOB_KEY);
    if (KNOB_Key_Prev == HIGH && key == LOW)
    {
        ConsumerControl.press(CONSUMER_CONTROL_MUTE);
        ConsumerControl.release();
    }
    KNOB_Key_Prev = key;
}

void KNOB_Interrupt_Handler()
{
    KNOB_Logical_Scan_Loop();
}

void setup()
{
    ledcSetup(LCD_BL_CHANNEL, 2000, 8);
    ledcAttachPin(LCD_BL, LCD_BL_CHANNEL);
    Backlight(0); // dark until the first icons are drawn

    Serial.begin(115200);
    Serial.printf("Ciallo");

    pinMode(KNOB_DATA_A, INPUT_PULLUP);
    pinMode(KNOB_DATA_B, INPUT_PULLUP);
    pinMode(KNOB_KEY, INPUT_PULLUP);

    while (IIC_Bus->begin() == false)
    {
        Serial.println("IIC_Bus initialization fail");
        delay(2000);
    }
    Serial.println("IIC_Bus initialization successfully");

    // Attach interrupts to the knob pins
    attachInterrupt(digitalPinToInterrupt(KNOB_DATA_A), KNOB_Interrupt_Handler, CHANGE);
    attachInterrupt(digitalPinToInterrupt(KNOB_DATA_B), KNOB_Interrupt_Handler, CHANGE);

    Keyboard.begin();
    ConsumerControl.begin();
    USB.begin();

    /*LCD*/
    // GC9107 reset: >= 10 us low; its 120 ms recovery elapses during DEVICE_SETTLE_DELAY
    pinMode(LCD_RST, OUTPUT);
    digitalWrite(LCD_RST, LOW);
    delay(1);
    digitalWrite(LCD_RST, HIGH);

    // Screens may still be selected from before an ESP32-only reset
    for (auto &d : Devices)
        Select_Screens(d.id, 0);
}

void loop()
{
    for (auto &d : Devices)
        Device_Loop(d);
    // Boards present at boot initialize in the same pass, so they all fade in together
    if (!Backlight_On && Devices[0].s.ready)
    {
        Backlight_Fade_In();
        Backlight_On = true;
    }
    if (millis() > KNOB_CycleTime)
    {
        KNOB_Logical_Scan_Loop();
        KNOB_Key_Loop(); // 10 ms sampling also debounces
        KNOB_CycleTime = millis() + 10;
    }
    KNOB_Trigger_Loop();
}
