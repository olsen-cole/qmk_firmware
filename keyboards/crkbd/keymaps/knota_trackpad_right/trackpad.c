#include "trackpad.h"

// bool isScrollingMode = false;
bool isScrollMode = false;

void trackpad_init_pins(void) {

    gpio_set_pin_output(TP_RESET);
    gpio_set_pin_output(TP_SHUTDOWN);
    gpio_set_pin_output(TP_CS);
    gpio_set_pin_output(LVL_SHIFT_EN);

    gpio_write_pin_low(LVL_SHIFT_EN);
    wait_ms(100);
    gpio_write_pin_high(LVL_SHIFT_EN);

    gpio_write_pin_high(TP_RESET);
    wait_ms(100);
    gpio_write_pin_low(TP_RESET);

    gpio_write_pin_low(TP_SHUTDOWN);

    gpio_write_pin_high(TP_CS);
}

bool pointing_device_driver_init(void) {
    spi_init();

    trackpad_init_pins();

    return true;
}

uint8_t readRegister(uint8_t address) {
  uint8_t data;

  TP_CS_LO;

  // Read the data
  SPI_TransferByte(address);
  data = SPI_TransferByte(0x00);

  TP_CS_HI;

  return data;
}

bool pointing_device_task(void){
  uint8_t motion = readRegister(0x02);

  // Motion has occurred on the trackpad
  if (motion > 127) {

  int8_t dx, dy;

  if(TRACKPAD_CONNECTOR_VER == 1) {
    dx = readRegister(0x03);
    dy = -readRegister(0x04);
  }
  else {
    dy = -readRegister(0x03);
    dx = -readRegister(0x04);
  }

    report_mouse_t currentReport = pointing_device_get_report();
    if (isScrollMode)
    {
      currentReport.h = -dx/SCROLL_SPEED_DIVIDER;
      currentReport.v = dy/SCROLL_SPEED_DIVIDER;
    }
    else
    {
      currentReport.x = dx * POINTER_SPEED_MULTIPLIER;
      currentReport.y = dy * POINTER_SPEED_MULTIPLIER;
    }

    pointing_device_set_report(currentReport);
    pointing_device_send();
  }
  return true;
}
