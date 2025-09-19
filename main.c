/**
 * @file
 * @brief Main application file for reading temperature and humidity from the AHT10 sensor.
 *
 * This file initializes the I2C communication, reads data from the AHT10 sensor,
 * and prints the temperature, humidity, and dew point values to the console.
 *
 * @author Juliano Oliveira
 * @date 2025-08-10
 */

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "aht10.h"

int main()
{
    stdio_init_all();

    // Aguarde a inicialização serial - CRUCIAL para conexão com terminal
    sleep_ms(2000);
    printf("=== Inicializando Sistema AHT10 ===\n");
    printf("Aguardando conexão serial...\n");

    printf("Inicializando I2C para sensor AHT10...\n");

    // I2C is "open drain", pull ups to keep signal high when no data is being sent
    i2c_init(I2C_PORT, 100 * 1000);
    gpio_set_function(I2C_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA_PIN);
    gpio_pull_up(I2C_SCL_PIN);

    printf("I2C inicializado nos pinos SDA:%d, SCL:%d\n", I2C_SDA_PIN, I2C_SCL_PIN);
    printf("Endereço do sensor: 0x%X\n", ADDR);

    float temperature;
    float humidity;
    float dew;

    sleep_ms(250); // sleep so that data polling and register update don't collide

    printf("=== Iniciando leituras ===\n");

    while (1)
    {
        temperature = GetTemperature();
        humidity = GetHumidity();
        dew = GetDewPoint();

        printf("--------------------------------\n");
        printf("Umidade   = %.2f %%\n", humidity);
        printf("Temperatura = %.2f °C\n", temperature);
        printf("Ponto de Orvalho = %.2f °C\n", dew);
        printf("Tempo: %llu ms\n", time_us_64() / 1000);

        // poll every 2 seconds
        sleep_ms(2000);
    }
}