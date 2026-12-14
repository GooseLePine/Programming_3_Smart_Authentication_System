#include "i2c_devices.h"
#include "io_hal.h"
#include "HD44780.h"
#include <stdio.h>
#include <inttypes.h>
#include "freertos/FreeRTOS.h"  
#include "freertos/task.h"      
#include "driver/gpio.h"     
#include "driver/i2c.h" 
#include "esp_log.h"
#include "string.h"

//declare keypad pins and keys
uint8_t KEY_ROW[ROW] = {15, 16, 17, 18};
uint8_t KEY_COL[COL] = {11, 12, 13, 14};
char KEY_GRID[ROW][COL] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

void app_main(void)
{
    //define RGB pins
    gpio_set_direction(LED_R, GPIO_MODE_OUTPUT);
    gpio_set_direction(LED_B, GPIO_MODE_OUTPUT);
    gpio_set_direction(LED_G, GPIO_MODE_OUTPUT);
    
    for (int i = 0; i < COL; i++)
    {
        //define keypad pins
        gpio_set_direction(KEY_COL[i], GPIO_MODE_INPUT);
        gpio_set_direction(KEY_ROW[i], GPIO_MODE_OUTPUT);
        gpio_set_pull_mode(KEY_COL[i], GPIO_PULLUP_ONLY);
        
    }

    //setup LCD
    lcd_setup();
    vTaskDelay(pdMS_TO_TICKS(500));

    //setup mpu6050
    //ESP_ERROR_CHECK(i2c_master_init());
    uint8_t buf[2] = {MPU6050_PWR_MGMT_1, 0x00};
    //clear sleep bit
    ESP_ERROR_CHECK(i2c_send_data_block(MPU6050_ADDR, buf, sizeof(buf)));

    //setup keypad
    char currentKey = '\0';
    char lastKey = '\0';
    char secret[PASS_LGTH + 1] = "1234\0"; //Password
    char entered[PASS_LGTH + 1] = "";
    int index = 0;

    //initialize idle mode 
    setLED(0,0,1);
    lcd_clear();
    lcd_write("Enter Key Code:", 0, 0);
    
    while(1)
    {

        //return currently pressed key and store in currenKey
        currentKey = readKeyPadSingleScan(KEY_GRID, KEY_COL, KEY_ROW);

        //check if currentKey is different to the last key pressed and that it is not null
        if (currentKey != lastKey && currentKey != '\0')
        {
            //check if the pressed key is an asterix, if so, clear screen, if not, add current key to the entered array that stores entered keys
            if (currentKey == '*')
            {
                    lcd_clear();
                    lcd_write("Cleared!", 0, 0); 
                    vTaskDelay(pdMS_TO_TICKS(1000));   
                    reset(&entered, &currentKey, &lastKey, &index);
                    lcd_clear();
                    lcd_write("Enter Key Code:", 0, 0);                
            }
            else
            {
                entered[index] = currentKey;
                lcd_write("*", index, 1);
                index ++;
            }

            //check if the entered password is as long as the given password
            if (index == PASS_LGTH)
            {
                //add null terminator
                entered[index] = '\0';

                //compare entered password and actual password
                if (strcmp(entered, secret) == 0)
                {
                    //access granted notification
                    printf("Access Granted!\n");
                    setLED(0,1,0);
                    lcd_clear();
                    lcd_write("Access Granted!",0,0);

                    vTaskDelay(pdMS_TO_TICKS(2000));
                    
                    char out[17];
                    
                    //print acceleration values
                    float x = return_mpu6050(0);
                    float y = return_mpu6050(1);
                    float z = return_mpu6050(2);

                    lcd_clear();  
                    snprintf(out, sizeof(out), "ACC: X=%.1lf Y=%.1lf", x, y);  
                    printf("%s", out);
                    lcd_write(out,0,0);
                    snprintf(out, sizeof(out), " Z=%.1lf", z);  
                    printf("%s\n", out);
                    lcd_write(out,0,1);

                    vTaskDelay(pdMS_TO_TICKS(2000));

                    //print gyroscope values
                    x = return_mpu6050(3);
                    y = return_mpu6050(4);
                    z = return_mpu6050(5);

                    lcd_clear();  
                    snprintf(out, sizeof(out), "GYR: X=%.1lf Y=%.1lf", x, y);  
                    printf("%s", out);
                    lcd_write(out,0,0);
                    snprintf(out, sizeof(out), " Z=%.1lf", z);  
                    printf("%s\n", out);
                    lcd_write(out,0,1);

                    vTaskDelay(pdMS_TO_TICKS(2000));

                    //print temp values
                    float tmp = return_mpu6050(6);

                    lcd_clear();
                    snprintf(out, sizeof(out), "TMP: %.1lf", tmp);
                    printf("%s\n", out);   
                    lcd_write(out,0,0);

                    vTaskDelay(pdMS_TO_TICKS(2000));

                    //reset LCD
                    reset(&entered, &currentKey, &lastKey, &index);
                    lcd_clear();
                    lcd_write("Enter Key Code:", 0, 0);
                }
                else
                {
                    printf("Access Denied!\n");
                    setLED(1,0,0);
                    lcd_clear();
                    lcd_write("Access Denied!",0,0);

                    vTaskDelay(pdMS_TO_TICKS(2000));

                    reset(&entered, &currentKey, &lastKey, &index);
                    lcd_clear();
                    lcd_write("Enter Key Code:", 0, 0);

                }
            }
        }

        //set the last pressed key to be the current key
        lastKey = currentKey;

        //proof of non-blocking
        printf("System running...\n");

        //delay to prevent rapid polling
        vTaskDelay(pdMS_TO_TICKS(20));

    }
}
