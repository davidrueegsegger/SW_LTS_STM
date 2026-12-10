//
// Created by druee on 22.10.2026.
//

#ifndef SW_LTS_STM_EPC901_H
#define SW_LTS_STM_EPC901_H

#include "main.h"
#include <array>
#define NUM_OF_PIX 1024
#define TOP_BOARDER 1600
#define BOTTOM_BOARDER 1400
#define MIN_PEAK_HEIGT 100
#define EPC901_I2C_ADDRESS 0x15<<1
typedef struct
{
    bool valid;
    std::size_t peakIndex;
    uint16_t peakValue;
    double position;
}CentroidPeak;
typedef enum
{
    ACQ_TX_CONF_I2C			= 0x00,
    BW_VIDEO_CONF_I2C		= 0x01,
    MISC_CONF				= 0x02,
    ANA_TEST_MODE_EN_0 		= 0xD0,
    ANA_TEST_MODE_EN_1 		= 0xD1,
    FORCE_ANA_CTRL_SIGS 	= 0xD6,
    CHIP_REV_NO_REG			= 0xFF
}CCD_CONFIG_REG;
class epc901
{
public:
    epc901(I2C_HandleTypeDef* hi2c, UART_HandleTypeDef* huart, ADC_HandleTypeDef* hadc, GPIO_TypeDef* laserPort,
           uint16_t laserPin, double f, double D, double z0);


    void sendPixData();
    double getDistance(size_t average);
    double plotonDisplay(size_t average);

private:
    void init();
    void readData();
    CentroidPeak findCentroid();
    void adjustShutter();


    uint16_t shutterTime=100;
    GPIO_TypeDef *_laserPort;
    uint16_t _laserPin;
    I2C_HandleTypeDef *_hi2c;
    UART_HandleTypeDef *_huart;
    ADC_HandleTypeDef *_hadc;
    std::array<uint16_t,NUM_OF_PIX> _aquisitionData{};
    double _distance=0.0;
    double _f;
    double _D;
    double _z0;
    CentroidPeak _centroidPeak;
    std::size_t radius=40;

};
#endif //SW_LTS_STM_EPC901_H