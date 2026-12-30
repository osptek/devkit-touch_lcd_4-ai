#pragma once
#include "esp_log.h"
#include "esp_heap_caps.h"
#include "driver/i2c.h"
#include "driver/spi_master.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_io_additions.h"
#include "esp_lcd_st7701.h"
#include "esp_err.h"
#include "driver/gpio.h"

// LCD分辨率定义
#define LCD_H_RES (480)                                                                  // 水平分辨率
#define LCD_V_RES (480)                                                                  // 垂直分辨率
#define LCD_BIT_PER_PIXEL (18)                                                           // 每像素位数
#define RGB_BIT_PER_PIXEL (16)                                                           // RGB每像素位数
#define RGB_DATA_WIDTH (16)                                                              // RGB数据宽度
#define RGB_BOUNCE_BUFFER_SIZE (LCD_H_RES * 10) // RGB反弹缓冲区大小

// RGB接口引脚定义
#define LCD_IO_RGB_DISP (-1)           // RGB显示引脚，未使用
#define LCD_IO_RGB_VSYNC (GPIO_NUM_21) // RGB垂直同步信号引脚
#define LCD_IO_RGB_HSYNC (GPIO_NUM_14) // RGB水平同步信号引脚
#define LCD_IO_RGB_DE (GPIO_NUM_47)    // RGB数据使能引脚
#define LCD_IO_RGB_PCLK (GPIO_NUM_48)  // RGB像素时钟引脚
// RGB数据引脚定义，从DB0到DB15
#define LCD_IO_RGB_DATA0 (GPIO_NUM_0)
#define LCD_IO_RGB_DATA1 (GPIO_NUM_12)
#define LCD_IO_RGB_DATA2 (GPIO_NUM_11)
#define LCD_IO_RGB_DATA3 (GPIO_NUM_10)
#define LCD_IO_RGB_DATA4 (GPIO_NUM_9)
#define LCD_IO_RGB_DATA5 (GPIO_NUM_46)
#define LCD_IO_RGB_DATA6 (GPIO_NUM_3)
#define LCD_IO_RGB_DATA7 (GPIO_NUM_20)
#define LCD_IO_RGB_DATA8 (GPIO_NUM_19)
#define LCD_IO_RGB_DATA9 (GPIO_NUM_8)
#define LCD_IO_RGB_DATA10 (GPIO_NUM_18)
#define LCD_IO_RGB_DATA11 (GPIO_NUM_17)
#define LCD_IO_RGB_DATA12 (GPIO_NUM_16)
#define LCD_IO_RGB_DATA13 (GPIO_NUM_15)
#define LCD_IO_RGB_DATA14 (GPIO_NUM_7)
#define LCD_IO_RGB_DATA15 (GPIO_NUM_6)

// SPI接口引脚定义
#define LCD_IO_SPI_CS (GPIO_NUM_45)  // SPI片选引脚
#define LCD_IO_SPI_SCL (GPIO_NUM_38) // SPI时钟引脚
#define LCD_IO_SPI_SDA (GPIO_NUM_39) // SPI数据引脚
#define LCD_IO_RST (-1)              // 复位引脚，未使用

// 背光控制引脚定义
#define PIN_NUM_BK_LIGHT (GPIO_NUM_13)                // 背光控制引脚
#define LCD_BK_LIGHT_ON_LEVEL (1)                     // 背光开启电平
#define LCD_BK_LIGHT_OFF_LEVEL !LCD_BK_LIGHT_ON_LEVEL // 背光关闭电平

// 在适当位置添加颜色反转配置
#define LCD_COLOR_INV_ON_LEVEL 1  // 颜色反转开启电平
#define LCD_COLOR_INV_OFF_LEVEL 0 // 颜色反转关闭电平

extern esp_lcd_panel_io_handle_t io_handle; // LCD IO句柄
extern esp_lcd_panel_handle_t lcd_handle;// LCD句柄

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief 初始化LCD和触摸屏
     * @return
     *     - ESP_OK 成功
     *     - ESP_FAIL 失败
     */
    esp_err_t lcd_st7701_init(void);

    /**
     * @brief 打开LCD背光
     * @return
     *     - ESP_OK 成功
     *     - ESP_FAIL 失败
     */
    esp_err_t lcd_st7701_backlight_on(void);

    /**
     * @brief 关闭LCD背光
     * @return
     *     - ESP_OK 成功
     *     - ESP_FAIL 失败
     */
    esp_err_t lcd_st7701_backlight_off(void);

    /**
     * @brief 开启LCD颜色反转
     * @return
     *     - ESP_OK 成功
     *     - ESP_FAIL 失败
     */
    esp_err_t lcd_st7701_inversion_on(void);

    /**
     * @brief 关闭LCD颜色反转
     * @return
     *     - ESP_OK 成功
     *     - ESP_FAIL 失败
     */
    esp_err_t lcd_st7701_inversion_off(void);

#ifdef __cplusplus
}
#endif
