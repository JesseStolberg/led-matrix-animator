#include <stdio.h>

#include <string.h>

#include "freertos/FreeRTOS.h"

#include "freertos/task.h"

#include "driver/spi_common.h"

#include "driver/spi_master.h"
#include "expressions.h"

#define PIN_NUM_MOSI 38
#define PIN_NUM_CLK 48
#define PIN_NUM_CSR 21
#define PIN_NUM_CSL 18

#define NUM_PANNELS 7
#define BRIGHTNESS 0x0a0f
#define SPI_CLOCK_SPEED 1000 * 1000 * 8


void Reverse_Endian(uint16_t * arr, uint8_t size) {
  uint8_t * data = (uint8_t * ) arr;
  size = size * 2 - 1;
  for (int8_t i = size / 2; i >= 0; i--) {
    uint8_t move = data[i];
    data[i] = data[size - i];
    data[size - i] = move;
  }
}
void update_panel_row(uint8_t panel, uint8_t row, uint8_t data, spi_device_handle_t * device) {
  spi_transaction_t t;
  memset( & t, 0, sizeof(t));
  t.length = 16 * NUM_PANNELS;
  uint16_t frame[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0
  };
  frame[panel] = data + (row << 8);
  Reverse_Endian(frame, NUM_PANNELS);
  t.tx_buffer = frame;
  spi_device_transmit( * device, & t);
}
void update_flip_panel(uint8_t panel, uint8_t data[], spi_device_handle_t * device) {
  spi_transaction_t t;
  memset( & t, 0, sizeof(t));
  t.length = 16 * NUM_PANNELS;
  for (uint8_t i = 0; i < 8; i++) {
    update_panel_row(panel, (i + 1), data[7 - i], device);
  }
}
void update_panel(uint8_t panel, uint8_t data[], spi_device_handle_t * device) {
  spi_transaction_t t;
  memset( & t, 0, sizeof(t));
  t.length = 16 * NUM_PANNELS;
  for (uint8_t i = 0; i < 8; i++) {
    update_panel_row(panel, (i + 1), data[i], device);
  }
}

void app_main(void) {

  spi_bus_config_t spi = {
    .miso_io_num = -1,
    .mosi_io_num = PIN_NUM_MOSI,
    .sclk_io_num = PIN_NUM_CLK,
    .quadhd_io_num = -1,
    .quadwp_io_num = -1,
    .max_transfer_sz = 2
  };
  spi_bus_initialize(SPI2_HOST, & spi, SPI_DMA_DISABLED);
  spi_device_interface_config_t devConf;
  memset( & devConf, 0, sizeof(devConf));
  devConf.spics_io_num = PIN_NUM_CSR;
  devConf.clock_speed_hz = SPI_CLOCK_SPEED;
  devConf.mode = 0;
  devConf.queue_size = 1;
  devConf.flags = SPI_DEVICE_NO_DUMMY;
  spi_device_handle_t dispR;
  spi_bus_add_device(SPI2_HOST, & devConf, & dispR);
  devConf.spics_io_num = PIN_NUM_CSL;
  spi_device_handle_t dispL;
  spi_bus_add_device(SPI2_HOST, & devConf, & dispL);

  spi_transaction_t t;
  memset( & t, 0, sizeof(t));
  t.length = 16 * NUM_PANNELS;
  uint16_t startup_commands[13] = {
    0x0f00,
    0x0900,
    BRIGHTNESS,
    0x0c01,
    0x0b07,
    0x0100,
    0x0200,
    0x0300,
    0x0400,
    0x0500,
    0x0600,
    0x0700,
    0x0800
  };
  uint16_t frame[NUM_PANNELS];

  for (uint8_t i = 0; i < 13; i++) {
    for (uint8_t j = 0; j < NUM_PANNELS; j++) {
      frame[j] = startup_commands[i];
    }
    Reverse_Endian(frame, NUM_PANNELS);
    t.tx_buffer = frame;
    spi_device_transmit(dispR, & t);
    spi_device_transmit(dispL, & t);
  }


  update_panel(0, noseLeft, & dispL);
  update_flip_panel(1, icon04, & dispL);
  update_flip_panel(2, icon03, & dispL);
  update_flip_panel(3, icon02, & dispL);
  update_flip_panel(4, icon01, & dispL);
  update_panel(6, Eye02L, & dispL);
  update_panel(5, Eye01L, & dispL);
  update_panel(6, noseRight, & dispR);
  update_flip_panel(5, icon04L, & dispR);
  update_flip_panel(4, icon03L, & dispR);
  update_flip_panel(3, icon02L, & dispR);
  update_flip_panel(2, icon01L, & dispR);
  update_panel(0, Eye02, & dispR);
  update_panel(1, Eye01, & dispR);

  while (true) {
    update_panel(6, Eye02L, & dispL);
    update_panel(5, Eye01L, & dispL);
    update_panel(0, Eye02, & dispR);
    update_panel(1, Eye01, & dispR);
    update_panel(0, noseLeft, & dispL);
    update_flip_panel(1, icon04, & dispL);
    update_flip_panel(2, icon03, & dispL);
    update_flip_panel(3, icon02, & dispL);
    update_flip_panel(4, icon01, & dispL);
    update_panel(6, noseRight, & dispR);
    update_flip_panel(5, icon04L, & dispR);
    update_flip_panel(4, icon03L, & dispR);
    update_flip_panel(3, icon02L, & dispR);
    update_flip_panel(2, icon01L, & dispR);
    vTaskDelay(7500 / portTICK_PERIOD_MS);
    uint8_t row_top = 9;
    uint8_t row_bottom = 1;
    for (int i = 0; i < 4; i++) {
      row_bottom += 1;
      row_top -= 1;
      update_panel_row(0, row_bottom, 0, & dispR);
      update_panel_row(1, row_bottom, 0, & dispR);
      update_panel_row(5, row_bottom, 0, & dispL);
      update_panel_row(6, row_bottom, 0, & dispL);
      update_panel_row(0, row_top, 0, & dispR);
      update_panel_row(1, row_top, 0, & dispR);
      update_panel_row(5, row_top, 0, & dispL);
      update_panel_row(6, row_top, 0, & dispL);
      vTaskDelay(18 / portTICK_PERIOD_MS);
    }
    
  }

}