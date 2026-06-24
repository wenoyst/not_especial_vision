//
// Created by wenoysd on 16/06/2026.
//

#include "Camera.h"



String  Camera::takePhoto64()
{
    Serial.println("Capturando foto...");

    // Tirar a foto
    camera_fb_t * fb = esp_camera_fb_get();
    if (!fb) {
        Serial.println("Captura de foto falha");
        return "";
    }

    Serial.printf("Foto tirada! Tamanho: %d bytes\n", fb->len);
    Serial.println("Convertendo para base64...");

    // Calcular quanta memória a string base64 vai utilizar
    size_t outputLength;
    mbedtls_base64_encode(nullptr, 0, &outputLength, fb->buf, fb->len);

    // alocar memória
    unsigned char* encodedBuffer = (unsigned char*)malloc(outputLength);
    if (encodedBuffer == nullptr) {
        Serial.println("Erro: sem memória o suficiente para converter para base64!");
        esp_camera_fb_return(fb); // limpar memória da camera
        return "";
    }

    // Converter
    mbedtls_base64_encode(encodedBuffer, outputLength, &outputLength, fb->buf, fb->len);

    // Converter para uma string
    String result = String((char*)encodedBuffer);

    // limpar a memoria
    free(encodedBuffer);
    esp_camera_fb_return(fb);

    Serial.println("Conversao completa.");
    return result;
}




Camera::Camera() {
    while(!Serial) { delay(10); }
    camera_config_t config;
    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer = LEDC_TIMER_0;
    config.pin_d0 = Y2_GPIO_NUM;
    config.pin_d1 = Y3_GPIO_NUM;
    config.pin_d2 = Y4_GPIO_NUM;
    config.pin_d3 = Y5_GPIO_NUM;
    config.pin_d4 = Y6_GPIO_NUM;
    config.pin_d5 = Y7_GPIO_NUM;
    config.pin_d6 = Y8_GPIO_NUM;
    config.pin_d7 = Y9_GPIO_NUM;
    config.pin_xclk = XCLK_GPIO_NUM;
    config.pin_pclk = PCLK_GPIO_NUM;
    config.pin_vsync = VSYNC_GPIO_NUM;
    config.pin_href = HREF_GPIO_NUM;
    config.pin_sccb_sda = SIOD_GPIO_NUM;
    config.pin_sccb_scl = SIOC_GPIO_NUM;
    config.pin_pwdn = PWDN_GPIO_NUM;
    config.pin_reset = RESET_GPIO_NUM;
    config.xclk_freq_hz = 20000000;

    // JPEG configuration
    config.pixel_format = PIXFORMAT_JPEG;

    // Keep resolution low (QVGA 320x240) to save memory during Base64 conversion
    config.frame_size = FRAMESIZE_QVGA;
    config.jpeg_quality = 12; // Lower number = higher quality (10-63)
    config.fb_count = 1;

    // Initialize the Camera
    esp_err_t err = esp_camera_init(&config);

    Serial.println("Camera inicializada com sucesso.");
}