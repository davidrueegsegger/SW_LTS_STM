
#include "epc901.h"
#include "delay.h"
#include "i2c.h"
#include <cstdio>
#include "main.h"
#include <algorithm>
#include <cstddef>
#include "ssd1306.h"







epc901::epc901(I2C_HandleTypeDef* hi2c, UART_HandleTypeDef* huart, ADC_HandleTypeDef* hadc,GPIO_TypeDef *laserPort, uint16_t laserPin, double f,double D, double z0)
{
    _hi2c=hi2c;
    _huart=huart;
    _hadc=hadc;
    _laserPort=laserPort;
    _laserPin=laserPin;
    _f=f;
    _D=D;
    _z0=z0;

    init();

}

void epc901::init()
{
    uint8_t readByte =0; //contains value of the read register

    printf("Initialization of the epc901\r\n");
    printf("---------------------------------\r\n");

    //SW reset of the epc901
    printf("\nReset the epc901:\r\n");
    I2C_Reset_epc901();

    // Read some Registers
    printf("\nRead some registers:\r\n");

    readByte = I2C_Read_Register(EPC901_I2C_ADDRESS, CHIP_REV_NO_REG);
    printf("CHIP_REV_NO_REG	 Register = 0x%x\r\n",readByte);

    readByte = I2C_Read_Register(EPC901_I2C_ADDRESS, ACQ_TX_CONF_I2C);
    printf("ACQ_TX_CONF_I2C	 Register = 0x%x\r\n",readByte);

    readByte = I2C_Read_Register(EPC901_I2C_ADDRESS, MISC_CONF);
    printf("MISC_CONF Register = 0x%x\r\n",readByte);

    readByte = I2C_Read_Register(EPC901_I2C_ADDRESS, BW_VIDEO_CONF_I2C);
    printf("BW_VIDEO_CONF_I2C = 0x%x\r\n",readByte);

    readByte = I2C_Read_Register(EPC901_I2C_ADDRESS, FORCE_ANA_CTRL_SIGS);
    printf("FORCE_ANA_CTRL_SIGS = 0x%x\r\n",readByte);

    // Write some Registers
    printf("\nWrite some registers:\r\n");

    // enter the test mode
    I2C_Write_Register(EPC901_I2C_ADDRESS, ANA_TEST_MODE_EN_0, 0x4A);
    I2C_Write_Register(EPC901_I2C_ADDRESS, ANA_TEST_MODE_EN_1, 0x66);

    // turn off charge pump
    I2C_Write_Register(EPC901_I2C_ADDRESS, FORCE_ANA_CTRL_SIGS, 0x03);

    // Read the new value of the register
    readByte = I2C_Read_Register(EPC901_I2C_ADDRESS, FORCE_ANA_CTRL_SIGS);
    printf("FORCE_ANA_CTRL_SIGS = 0x%x\r\n",readByte);

    // Check if charge pump is off
    if (readByte == 0x03)
    {
        printf("Charge pump is switched off!!:\r\n");
    }
    else
    {
        printf("Error switching off the charge pump!!:\r\n");
    }

    // Use the programmed configuration bits and not the pins
    I2C_Write_Register(EPC901_I2C_ADDRESS, MISC_CONF, 0x19);
    readByte = I2C_Read_Register(EPC901_I2C_ADDRESS, MISC_CONF);
    printf("MISC_CONF Register = 0x%x\r\n",readByte);

    // Set the read Direction
    I2C_Write_Register(EPC901_I2C_ADDRESS, ACQ_TX_CONF_I2C, 0x15);
    readByte = I2C_Read_Register(EPC901_I2C_ADDRESS, ACQ_TX_CONF_I2C);
    printf("ACQ_TX_CONF_I2C	 Register = 0x%x\r\n",readByte);

    printf("\nInitialization of the epc901 done.\r\n\n");
}

void epc901::readData()
{


    // Clear pixels from electrons
    //printf("clr pix\n\r");
    for(int i = 0; i < 3; i++) {
        HAL_GPIO_WritePin(GPIOB, CLR_PIX_Pin, GPIO_PIN_SET);
        usDelay(1);
        HAL_GPIO_WritePin(GPIOB, CLR_PIX_Pin, GPIO_PIN_RESET);
        usDelay(1);
    }

    // Open shutter
    //printf("open shutter\n\r");
    HAL_GPIO_WritePin(GPIOB, SHUTTER_Pin, GPIO_PIN_SET);
    usDelay(shutterTime);
    HAL_GPIO_WritePin(GPIOB, SHUTTER_Pin, GPIO_PIN_RESET);

    // Wait until data is ready
    //printf("wait for data\n\r");
    while (!HAL_GPIO_ReadPin(DATA_RDY_GPIO_Port, DATA_RDY_Pin))
    {
    }
    //printf("Data_RDY is set!:\r\n"); // Only for debugging.

    // first pulse on READ to start conversion
    HAL_GPIO_WritePin(GPIOB, READ_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, READ_Pin, GPIO_PIN_RESET);
    usDelay(1); // delay TCD

    // Preload the pipeline
    for (int i = 0; i < 3; i++) {
        HAL_GPIO_WritePin(GPIOB, READ_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOB, READ_Pin, GPIO_PIN_RESET);
    }

    for (int i = 0; i < NUM_OF_PIX; i++) {
        HAL_GPIO_WritePin(GPIOB, READ_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOB, READ_Pin, GPIO_PIN_RESET);

        // Get ADC value
        HAL_ADC_Start(_hadc);
        HAL_ADC_PollForConversion(_hadc, HAL_MAX_DELAY);
        _aquisitionData.at(i) = HAL_ADC_GetValue(_hadc);


    }
}

void epc901::sendPixData()
{
    uint8_t buffer[2];
    printf("START DATA\r\n");//Start of Frame
    for (int i=NUM_OF_PIX-1;i>=0;i--)
    {
        buffer[0]=_aquisitionData.at(i)>>4;
        HAL_UART_Transmit(_huart,&buffer[0],1,HAL_MAX_DELAY);//send Data over UART
    }
    uint16_t test=static_cast<uint16_t>(1024-_centroidPeak.position);
    buffer[0]=(test&0x00ff);
    buffer[1]=(test>>8)&0x00ff;
    HAL_UART_Transmit(_huart,&buffer[0],2,HAL_MAX_DELAY);

    printf("\r\nEND DATA\r\n");//end of frame


}

double epc901::getDistance(size_t average)
{
    _distance=0.0;
    double pixelPos=0;
    for (size_t i=0;i<average;i++)
    {
        HAL_GPIO_WritePin(_laserPort,_laserPin,GPIO_PIN_RESET);
        readData();
        HAL_GPIO_WritePin(_laserPort,_laserPin,GPIO_PIN_SET);
        _centroidPeak=findCentroid();

        if (!_centroidPeak.valid)
        {
            _distance=-1.0;
            return -1.0;
        }
        adjustShutter();
        pixelPos+=_centroidPeak.position;

    }
    pixelPos/=average;
    pixelPos=NUM_OF_PIX-pixelPos;
    _distance=  _D * (
        (_z0 / _D + (0.00768 / _f) * (pixelPos / 1023.0 - 0.5))
        /
        (1.0 - (0.00768 * _z0 / (_D * _f)) * (pixelPos / 1023.0 - 0.5))
    );
    _distance*=1000.0;
    return _distance;

}

CentroidPeak epc901::findCentroid()
{

    auto [minIt, maxIt] = std::minmax_element(
        _aquisitionData.begin(),
        _aquisitionData.end()
    );

    const std::size_t minIndex = minIt - _aquisitionData.begin();
    const std::size_t maxIndex = maxIt - _aquisitionData.begin();
    //fenster um den peak bestimmen

    const std::size_t left=(maxIndex>radius)? maxIndex-radius:0;
    const std::size_t right=std::min(maxIndex+radius,_aquisitionData.size()-1);



    //hintergrund anhand der fenster-rönder schätzen
    const double baseline=(static_cast<double>(_aquisitionData.at(left))+_aquisitionData.at(right))/2.0;

    //schwerpunkt berechen
    double weightedSum=0.0;
    double weightSum=0.0;

    for (std::size_t i=left;i<=right;i++)
    {
        const double weight=std::max(0.0,static_cast<double>(_aquisitionData.at(i))-baseline);
        weightedSum+=static_cast<double>(i)*weight;
        weightSum+=weight;
    }

    //prüfen ob ein gültiger schwerpunkt exisitiert

    if ((weightSum<=0.0)||((_aquisitionData.at(maxIndex)-_aquisitionData.at(minIndex))<MIN_PEAK_HEIGT))
    {
        return{false,maxIndex,_aquisitionData.at(maxIndex),static_cast<double>(maxIndex)};
    }

    const double position = weightedSum/weightSum;
    return{true,maxIndex,_aquisitionData.at(maxIndex),position};
}

double epc901::plotonDisplay(size_t average)
{
    char dpStr[15]={};
    getDistance(average);
    //SSD1306_Clear();
    SSD1306_GotoXY(0,5);
    SSD1306_Puts((char*)"PLOT:",&Font_11x18,SSD1306_COLOR_WHITE);
    SSD1306_DrawFilledRectangle(0,20,128,44,SSD1306_COLOR_BLACK);
    if (_centroidPeak.valid)
    {
        sprintf(dpStr,"%.2f mm     ",_distance);
        SSD1306_GotoXY(55,12);
        SSD1306_Puts(dpStr,&Font_7x10,SSD1306_COLOR_WHITE);
        uint16_t line=_centroidPeak.position*128/1024;
        SSD1306_DrawLine(128-line,21,128-line,64,SSD1306_COLOR_WHITE);


    }
    else
    {
        SSD1306_GotoXY(55,12);
        SSD1306_Puts((char*)"O.O.R.      ",&Font_7x10,SSD1306_COLOR_WHITE);

    }


    for (size_t i=0;i<NUM_OF_PIX;i+=8)
    {
        uint16_t mappedValue=_aquisitionData.at(i)*44/2000;
        SSD1306_DrawPixel((128-(i/8)),64-mappedValue,SSD1306_COLOR_WHITE);

    }

    SSD1306_UpdateScreen();
    return _distance;
}

void epc901::adjustShutter()
{
    if ((_centroidPeak.peakValue>TOP_BOARDER)&&(shutterTime>21))
    {
        shutterTime-=20;
    }
    if ((_centroidPeak.peakValue<BOTTOM_BOARDER)&&(shutterTime<1000))
    {
        shutterTime+=20;
    }
}


