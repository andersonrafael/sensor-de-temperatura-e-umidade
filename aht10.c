/**
 * @file
 * @brief Implementation of functions to communicate with the AHT10 humidity and temperature sensor.
 *
 * This file contains the implementation of functions to read temperature, humidity, and dew point values from the AHT10 sensor.
 * It uses I2C communication to interact with the sensor and provides a simple API for sensor data retrieval.
 *
 * @author Juliano Oliveira
 * @date 2025-08-10
 */

#include "aht10.h"
#include "pico/stdlib.h"
#include <stdio.h>

// Definições das variáveis (removido o 'extern' aqui)
Sensor_CMD eSensorCalibrateCmd[3] = {0xE1, 0x08, 0x00};
Sensor_CMD eSensorNormalCmd[3] = {0xA8, 0x00, 0x00};
Sensor_CMD eSensorMeasureCmd[3] = {0xAC, 0x33, 0x00};
Sensor_CMD eSensorResetCmd = 0xBA;
bool GetRHumidityCmd = true;
bool GetTempCmd = false;

unsigned long readSensor(bool GetDataCmd)
{
    unsigned long result = 0;
    unsigned char temp[6] = {0};

    // Verifique se o sensor está respondendo
    int ret = i2c_write_blocking(I2C_PORT, ADDR, eSensorMeasureCmd, 3, true);
    if (ret < 0)
    {
        printf("ERRO: Falha na escrita I2C (código: %d)\n", ret);
        return 0;
    }

    // Pequena pausa para o sensor processar
    sleep_ms(10);

    ret = i2c_read_blocking(I2C_PORT, ADDR, temp, 6, false);
    if (ret < 0)
    {
        printf("ERRO: Falha na leitura I2C (código: %d)\n", ret);
        return 0;
    }

    if (GetDataCmd)
    {
        result = ((((unsigned long)temp[1] << 16)) | (((unsigned long)temp[2]) << 8) | ((unsigned long)temp[3])) >> 4;
    }
    else
    {
        result = ((((unsigned long)temp[3]) & 0x0F) << 16) | (((unsigned long)temp[4]) << 8) | ((unsigned long)temp[5]);
    }

    return result;
}

float GetTemperature(void)
{
    unsigned long value = readSensor(GetTempCmd);
    if (value == 0)
    {
        printf("AVISO: Leitura de temperatura falhou\n");
        return -999.0f;
    }
    return ((200 * value) / 1048576.0f) - 50.0f;
}

float GetHumidity(void)
{
    unsigned long value = readSensor(GetRHumidityCmd);
    if (value == 0)
    {
        printf("AVISO: Leitura de umidade falhou\n");
        return -999.0f;
    }
    return value * 100.0f / 1048576.0f;
}

float GetDewPoint(void)
{
    float humidity = GetHumidity();
    float temperature = GetTemperature();

    // Verifique se as leituras são válidas
    if (humidity < 0 || temperature < -40)
    {
        printf("AVISO: Dados inválidos para cálculo do ponto de orvalho\n");
        return -999.0f;
    }

    // Calculate the intermediate value 'gamma'
    float gamma = logf(humidity / 100.0f) + WATER_VAPOR * temperature / (BAROMETRIC_PRESSURE + temperature);
    // Calculate dew point in Celsius
    float dewPoint = BAROMETRIC_PRESSURE * gamma / (WATER_VAPOR - gamma);

    return dewPoint;
}