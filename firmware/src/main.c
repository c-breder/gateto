#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c_master.h"
#include "driver/touch_sens.h"

#define PINO_SDA 21
#define PINO_SCL 22
#define ENDERECO 0x3C
#define LARGURA 128
#define ALTURA 64
#define ACESO 1

static i2c_master_dev_handle_t tela;
static uint8_t quadro[1 + LARGURA * ALTURA / 8];

static void mostrar(void);

static void comando(uint8_t c)
{
    uint8_t pacote[2] = {0x00, c};
    ESP_ERROR_CHECK(i2c_master_transmit(tela, pacote, 2, 100));
}

static void iniciar_tela(void)
{
    i2c_master_bus_config_t config_fio = {
        .i2c_port = I2C_NUM_0,
        .sda_io_num = PINO_SDA,
        .scl_io_num = PINO_SCL,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    i2c_master_bus_handle_t fio;
    ESP_ERROR_CHECK(i2c_new_master_bus(&config_fio, &fio));
    ESP_ERROR_CHECK(i2c_master_probe(fio, ENDERECO, 100));

    i2c_device_config_t config_tela = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = ENDERECO,
        .scl_speed_hz = 400000,
    };
    ESP_ERROR_CHECK(i2c_master_bus_add_device(fio, &config_tela, &tela));

    comando(0xAE);                  // desliga enquanto configura
    comando(0x8D); comando(0x14);   // liga a bomba de carga
    comando(0x20); comando(0x00);   // enderecamento horizontal
    comando(0xA1);                  // espelha as colunas
    comando(0xC8);                  // espelha as linhas
    mostrar();                      // manda a tela preta antes
    comando(0xAF);                  // liga a tela
}

static void mostrar(void)
{
    comando(0x21); comando(0); comando(127);  // colunas 0 a 127
    comando(0x22); comando(0); comando(7);    // paginas 0 a 7
    quadro[0] = 0x40;                         // avisa que vem imagem
    ESP_ERROR_CHECK(i2c_master_transmit(tela, quadro, sizeof(quadro), 100));
}

static void pixel(int x, int y, int cor)
{
    if (x < 0 || x >= LARGURA || y < 0 || y >= ALTURA) return;
    int posicao = 1 + x + (y / 8) * LARGURA;
    uint8_t bit = 1 << (y % 8);
    if (cor) quadro[posicao] |= bit;
    else     quadro[posicao] &= ~bit;
}

static void bloco(int x, int y, int largura, int altura)
{
    for (int i = 0; i < largura; i++)
        for (int j = 0; j < altura; j++)
            pixel(x + i, y + j, ACESO);
}

static void limpar(void)
{
    memset(quadro + 1, 0x00, sizeof(quadro) - 1);
}

static void olho(int x, int y, int largura, int altura)
{
    bloco(x + 2, y, largura - 4, altura);
    bloco(x, y + 2, largura, altura - 4);
    bloco(x + 1, y + 1, largura - 2, altura - 2);
}

static void olhos_abertos(void)
{
    limpar();
    olho(32, 22, 16, 20);
    olho(80, 22, 16, 20);
    mostrar();
}

static void olhos_fechados(void)
{
    limpar();
    bloco(30, 32, 20, 4);
    bloco(78, 32, 20, 4);
    mostrar();
}

// um olho em forma de chapeuzinho ^ feito de quadradinhos
static void chapeu(int x, int y)
{
    bloco(x + 8,  y,     4, 4);    // ponta
    bloco(x + 4,  y + 4, 4, 4);
    bloco(x + 12, y + 4, 4, 4);
    bloco(x,      y + 8, 4, 4);    // pes
    bloco(x + 16, y + 8, 4, 4);
}

static void olhos_felizes(void)
{
    limpar();
    chapeu(30, 26);
    chapeu(78, 26);
    mostrar();
}

static void esperar(int ms)
{
    vTaskDelay(pdMS_TO_TICKS(ms));
}

static void piscar(void)
{
    olhos_fechados();
    esperar(150);
    olhos_abertos();
}

static touch_channel_handle_t canal_toque;
static uint32_t toque_normal;

static uint32_t ler_toque(void)
{
    uint32_t valor[1];
    ESP_ERROR_CHECK(touch_channel_read_data(
        canal_toque, TOUCH_CHAN_DATA_TYPE_SMOOTH, valor));
    return valor[0];
}

static void iniciar_toque(void)
{
    touch_sensor_sample_config_t amostra[1] = {
        TOUCH_SENSOR_V1_DEFAULT_SAMPLE_CONFIG(
            5.0, TOUCH_VOLT_LIM_L_0V5, TOUCH_VOLT_LIM_H_1V7)
    };
    touch_sensor_config_t config_sensor =
        TOUCH_SENSOR_DEFAULT_BASIC_CONFIG(1, amostra);
    touch_sensor_handle_t sensor;
    ESP_ERROR_CHECK(
        touch_sensor_new_controller(&config_sensor, &sensor));

    touch_channel_config_t config_canal = {
        .abs_active_thresh = {1000},
        .charge_speed = TOUCH_CHARGE_SPEED_7,
        .init_charge_volt = TOUCH_INIT_CHARGE_VOLT_DEFAULT,
        .group = TOUCH_CHAN_TRIG_GROUP_BOTH,
    };
    ESP_ERROR_CHECK(touch_sensor_new_channel(
        sensor, 0, &config_canal, &canal_toque));  // canal 0 = D4

    touch_sensor_filter_config_t filtro =
        TOUCH_SENSOR_DEFAULT_FILTER_CONFIG();
    ESP_ERROR_CHECK(touch_sensor_config_filter(sensor, &filtro));

    ESP_ERROR_CHECK(touch_sensor_enable(sensor));
    ESP_ERROR_CHECK(
        touch_sensor_start_continuous_scanning(sensor));

    esperar(500);
    toque_normal = ler_toque();   // valor sem ninguem tocando
}

// so vale como cafune se o toque durar 3 leituras seguidas
static int tem_cafune(void)
{
    static int seguidas = 0;
    static int contador = 0;
    uint32_t agora = ler_toque();

    if (++contador >= 10) {        // escreve no monitor 2x por segundo
        printf("normal %u, agora %u\n",
               (unsigned)toque_normal, (unsigned)agora);
        contador = 0;
    }

    if (agora < toque_normal * 8 / 10) {
        if (seguidas < 3) seguidas++;
    } else {
        seguidas = 0;
    }
    return seguidas >= 3;
}

void app_main(void)
{
    iniciar_tela();
    iniciar_toque();
    int tempo = 0;                 // tempo desde a ultima piscada

    while (1) {
        if (tem_cafune()) {
            olhos_felizes();
        } else if (tempo >= 3000) {
            piscar();
            tempo = 0;
        } else {
            olhos_abertos();
            tempo += 50;
        }
        esperar(50);
    }
}