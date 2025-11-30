#include <driver/i2s.h>


#define I2S_SCK 14
#define I2S_WS 25
#define I2S_SD 33


#define SAMPLES 256
#define LIMIAR 3000
#define COOLDOWN 250


unsigned long lastClick = 0;


void setup(){
Serial.begin(115200);
delay(200);


i2s_config_t cfg = {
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


i2s_pin_config_t pins = {
.bck_io_num = I2S_SCK,
.ws_io_num = I2S_WS,
.data_out_num = I2S_PIN_NO_CHANGE,
.data_in_num = I2S_SD
};


i2s_driver_install(I2S_NUM_0, &cfg, 0, NULL);
i2s_set_pin(I2S_NUM_0, &pins);
i2s_zero_dma_buffer(I2S_NUM_0);


Serial.println("Sistema pronto. Monitoração iniciada...");
}


void loop(){
int32_t buf[SAMPLES];
size_t br;


i2s_read(I2S_NUM_0, buf, sizeof(buf), &br, portMAX_DELAY);


int32_t maxv = 0;
for(int i=0;i<(br/4);++i){
int32_t v = abs(buf[i] >> 8);
if(v > maxv) maxv = v;
}


unsigned long now = millis();
if(maxv > LIMIAR && (now - lastClick) > COOLDOWN){
lastClick = now;
Serial.print("PICO: "); Serial.println(maxv);
}
}