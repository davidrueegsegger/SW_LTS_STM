#include "main.h"
#include "app_LTS.h"
#include "esp32.h"
#include "epc901.h"
#include "ssd1306.h"
#include <iostream>
#include <cstddef>
#include "keys.h"
#include "neopixel.h"

extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;
extern I2C_HandleTypeDef hi2c1;
extern ADC_HandleTypeDef hadc1;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
extern neopixel_t neopixel;
static key button(SWITCH_GPIO_Port,SWITCH_Pin);
static const double RGB_BRIGHTNESS=0.3;
static const neopixel_color_t RGB_COLOR_RED={
    .green=static_cast<uint8_t>(0*RGB_BRIGHTNESS),
    .red=static_cast<uint8_t>(255*RGB_BRIGHTNESS),
    .blue=static_cast<uint8_t>(0*RGB_BRIGHTNESS)
};
static const neopixel_color_t RGB_COLOR_GREEN={
    .green=static_cast<uint8_t>(204*RGB_BRIGHTNESS),
    .red=static_cast<uint8_t>(0*RGB_BRIGHTNESS),
    .blue=static_cast<uint8_t>(0*RGB_BRIGHTNESS)
};
static const neopixel_color_t RGB_COLOR_ORANGE={
    .green=static_cast<uint8_t>(64*RGB_BRIGHTNESS),
    .red=static_cast<uint8_t>(127*RGB_BRIGHTNESS),
    .blue=static_cast<uint8_t>(0*RGB_BRIGHTNESS)
};

typedef enum
{
    ENTRY,
    EXIT
} statePhase_t;
typedef enum
{
    IDLE,
    MEASURE,
    PLOT,
    USB_ONLY
}state_t;

bool hasStateChanged(state_t* currentState, statePhase_t statePhase);
void initSystems();

void app_LTS_loop()
{
  HAL_Delay(1500);

    const double focalLength=50e-3;
    const double distanceLaserLense=60e-3;
    const double z0=0.45;
    double distance=0.0;
    char dpStr[15]={};
    const uint8_t measureAverage=3;
    state_t state=IDLE;


    epc901 epc(&hi2c1,&huart1,&hadc1,LED_STM_GPIO_Port,LED_STM_Pin,focalLength,distanceLaserLense,z0);
    esp32 esp(&huart1);


    initSystems();

    SSD1306_Clear();
    SSD1306_GotoXY(0,5);
    SSD1306_Puts((char*)"INIT DONE",&Font_11x18,SSD1306_COLOR_WHITE);
    SSD1306_UpdateScreen();



    HAL_Delay(500);



    while (true)
    {


        if ((HAL_GetTick()%1)==0)//legt fest mit welcher periode der loop ausgeführt wird (tick=1khz)
        {

            button.serviceKey();
            switch (state)
            {
            case IDLE:
                if (hasStateChanged(&state,ENTRY))
                {
                    neopixel_set_color(&neopixel, 0, RGB_COLOR_ORANGE, true);

                    SSD1306_Clear();
                    SSD1306_GotoXY(68,5);
                    SSD1306_Puts((char*)"IDLE:",&Font_11x18,SSD1306_COLOR_WHITE);
                    SSD1306_GotoXY(68,25);
                    SSD1306_Puts((char*)"Wifi on:",&Font_7x10,SSD1306_COLOR_WHITE);
                    SSD1306_GotoXY(68,37);
                    SSD1306_Puts((char*)"168.192",&Font_7x10,SSD1306_COLOR_WHITE);
                    SSD1306_GotoXY(68,49);
                    SSD1306_Puts((char*)".4.1",&Font_7x10,SSD1306_COLOR_WHITE);
                    SSD1306_ShowQRCode();
                    SSD1306_UpdateScreen();

                }
                if (button.hasTriggered(FALLING))
                {
                    state=MEASURE;

                }
                //esp.sendDouble(0.0,static_cast<uint8_t>(state));


                break;

            case MEASURE:
                if (hasStateChanged(&state,ENTRY))
                {
                    SSD1306_Clear();
                    SSD1306_GotoXY(0,5);
                    SSD1306_Puts((char*)"MEASURE",&Font_11x18,SSD1306_COLOR_WHITE);
                    SSD1306_UpdateScreen();


                }
                if (button.hasTriggered(FALLING))
                {
                    state=PLOT;
                }

                distance=epc.getDistance(measureAverage);
                if (distance>0.0)
                {
                    sprintf(dpStr,"%.2f mm     ",distance);
                    SSD1306_GotoXY(0,30);
                    SSD1306_Puts(dpStr,&Font_11x18,SSD1306_COLOR_WHITE);
                    SSD1306_UpdateScreen();

                    neopixel_set_color(&neopixel, 0,RGB_COLOR_GREEN, true);



                }
                else
                {
                    SSD1306_GotoXY(0,30);
                    SSD1306_Puts((char*)"O.O.R.      ",&Font_11x18,SSD1306_COLOR_WHITE);
                    SSD1306_UpdateScreen();
                    neopixel_set_color(&neopixel, 0,RGB_COLOR_RED, true);
                }
                epc.sendPixData();
                esp.sendDouble(distance,static_cast<uint8_t>(state));


                break;
            case PLOT:
                if (hasStateChanged(&state,ENTRY))
                {
                    SSD1306_Clear();
                    SSD1306_GotoXY(0,5);
                    SSD1306_Puts((char*)"PLOT",&Font_11x18,SSD1306_COLOR_WHITE);
                    SSD1306_UpdateScreen();

                }
                if (button.hasTriggered(FALLING))
                {
                    state=USB_ONLY;
                }
                distance=epc.plotonDisplay(measureAverage);
                esp.sendDouble(distance,static_cast<uint8_t>(state));
                if (distance>=0.0)
                {
                    neopixel_set_color(&neopixel, 0,RGB_COLOR_GREEN, true);
                }
                else
                {
                    neopixel_set_color(&neopixel, 0, RGB_COLOR_RED, true);
                }


                break;
            case USB_ONLY:
                if (hasStateChanged(&state,ENTRY))
                {
                    SSD1306_Clear();
                    SSD1306_GotoXY(0,5);
                    SSD1306_Puts((char*)"USB Only",&Font_11x18,SSD1306_COLOR_WHITE);
                    SSD1306_UpdateScreen();

                }
                if (button.hasTriggered(FALLING))
                {
                    state=IDLE;
                }

                distance=epc.getDistance(measureAverage);
                esp.sendDouble(distance,static_cast<uint8_t>(state));
                if (distance>=0.0)
                {
                    neopixel_set_color(&neopixel, 0,RGB_COLOR_GREEN, true);
                }
                else
                {
                    neopixel_set_color(&neopixel, 0, RGB_COLOR_RED, true);
                }
                char buffer[40];
                unsigned int len=std::snprintf(buffer,sizeof(buffer),"%.2f\r\n",distance);
                if (len>0&&len<sizeof(buffer))
                {
                    HAL_UART_Transmit(&huart2,reinterpret_cast<uint8_t*>(buffer),static_cast<uint16_t>(len),HAL_MAX_DELAY);
                }


                break;
            }




        }


    }




}
void initSystems()
{
    HAL_TIM_Base_Start(&htim3);

    neopixel_init(&neopixel,&htim2,TIM_CHANNEL_1,1);
    neopixel_set_color(&neopixel, 0,RGB_COLOR_RED, true);
    HAL_Delay(100);
    button.init();
    SSD1306_Init();
    SSD1306_Clear();
    SSD1306_GotoXY(0,5);
    SSD1306_Puts((char*)"INIT LTS",&Font_11x18,SSD1306_COLOR_WHITE);
    SSD1306_UpdateScreen();
    SSD1306_DrawRectangle(0,36,80,9,SSD1306_COLOR_WHITE);
    SSD1306_UpdateScreen();
    for (unsigned int i=0;i<75;i++)
    {
        SSD1306_DrawLine(i,36,i,45,SSD1306_COLOR_WHITE);
        SSD1306_UpdateScreen();

    }

}

bool hasStateChanged(state_t* currentState, statePhase_t statePhase)
{
    static auto lastState=(state_t)1;
    bool stateHasChanged=false;
    if (lastState!= *currentState)
    {
        stateHasChanged=true;
        if (statePhase==ENTRY)
        {
            lastState=*currentState;
        }
    }
    return stateHasChanged;

}
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim) {
    neopixel_dma_finished(&neopixel, htim);
}
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == SWITCH_Pin)
    {
        button.interrupt();
    }
}