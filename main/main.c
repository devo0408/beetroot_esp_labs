#include <driver/gpio.h>
#include <driver/spi_slave.h>
//#include <esp_timer.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#include <esp_log.h>
#include <freertos/FreeRTOS.h>

#define LED_PIN 4

#define MOSI_PIN 11
#define SCLK_PIN 12
#define CS_PIN 10

static const char *TAG = "spi_slave";


void app_main(void) {
	
	uint8_t rx_byte = 0;
	
	// init 
	gpio_reset_pin(LED_PIN);
	gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);

	spi_bus_config_t bus_cfg = {
	    .mosi_io_num   = MOSI_PIN,
		.miso_io_num   = -1,	
	    .sclk_io_num   = SCLK_PIN,
	    .quadwp_io_num = -1,
	    .quadhd_io_num = -1,
	};
	
	spi_slave_interface_config_t slave_config = {
		.spics_io_num 	= CS_PIN,
		.mode			= 0,
		.queue_size 	= 1
		
	};
	
	ESP_ERROR_CHECK(spi_slave_initialize(SPI2_HOST, &bus_cfg, &slave_config, SPI_DMA_DISABLED));
	ESP_LOGI(TAG, "SPI slave ready");
	
	
	// main loop
	while (true) 
	{
		spi_slave_transaction_t transaction = {
			.length = 8,
			.rx_buffer = &rx_byte,
			.tx_buffer = NULL
		};
		
		ESP_ERROR_CHECK(spi_slave_transmit(SPI2_HOST, &transaction, portMAX_DELAY));
		
		if (rx_byte == 0 || rx_byte == 1)
		{
			gpio_set_level(LED_PIN, rx_byte);
		}
		
	}
	
}