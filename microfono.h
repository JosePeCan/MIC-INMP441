#pragma once
#include <driver/i2s.h>

#define MIC_BCLK 1
#define MIC_WS   2
#define MIC_DIN  3

void iniciarMicrofono() {
  i2s_config_t config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
    .sample_rate = 16000,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 4,
    .dma_buf_len = 256,
    .use_apll = false
  };
  i2s_pin_config_t pines = {
    .bck_io_num = MIC_BCLK,
    .ws_io_num = MIC_WS,
    .data_out_num = I2S_PIN_NO_CHANGE,
    .data_in_num = MIC_DIN
  };
  i2s_driver_install(I2S_NUM_0, &config, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &pines);
}

// Devuelve cuánto sonido hay ahora mismo (0 = silencio)
int leerVolumen() {
  const int N = 256;
  static int32_t buf[N];
  size_t leidos;
  i2s_read(I2S_NUM_0, buf, sizeof(buf), &leidos, portMAX_DELAY);
  int muestras = leidos / 4;

  long long suma = 0;
  for (int i = 0; i < muestras; i++) suma += buf[i] >> 14;
  long media = suma / muestras;

  long long vol = 0;
  for (int i = 0; i < muestras; i++) vol += abs((buf[i] >> 14) - media);
  return vol / muestras;
}
